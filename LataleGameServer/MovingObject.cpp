#include "StdAfx.h"

#include "Location.h"
#include "movingobject.h"

#include <cmath>

#include "Monster.h"

#include "PC.h"
#include "PCmanager.h"

#include "BattleSystem.h"
#include "SPGameObjectDEF.h"

#include "../LataleGameLogic/SynchRegion.h"


#include "GeoObject.h"
#include "ChatRoom_Object.h"
#include "MsgBoard.h"
#include ".\petshop.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

CMovingObject::CMovingObject(void) : 
	CBaseEntity(), 
	m_uiRegionID(0),
	m_State(GOB_STATE_NULL),
	m_pkCoordPhysics(NULL),
	m_pSocketContext(NULL),
	m_uiIndunID(0)
{
}

CMovingObject::~CMovingObject(void)
{
	if( m_pkCoordPhysics )
		delete m_pkCoordPhysics;
}

DISTANCE CMovingObject::GetDistance(CMovingObject* pPC)
{
	if(pPC == NULL) return 0;
	
	return (float)sqrt(pPC->GetPosX() * pPC->GetPosX() + pPC->GetPosY() * pPC->GetPosY());
}

void CMovingObject::InitCounter(int iCounterMaskingType)
{
	m_CounterStatus.Init(iCounterMaskingType);
}
void CMovingObject::SetCounter(int iCounterMaskingType)
{
	m_CounterStatus.Set(iCounterMaskingType);
}

void CMovingObject::UnsetCounter(int iCounterMaskingType)
{
	m_CounterStatus.Unset(iCounterMaskingType);
}

bool CMovingObject::IsSetCounter(int iCounterMaskingType)
{
	return m_CounterStatus.IsSet(iCounterMaskingType);
}

int CMovingObject::GetCounter(COUNTER ePos)
{
	return m_CounterStatus.Get(ePos);
}

bool CMovingObject::Init(void)
{
	m_uiRegionID  = 0;				//regionID(1..), 0(INVALID_REGIONID)

	if( m_pkCoordPhysics )
	{
		m_pkCoordPhysics->Init();
		m_pkCoordPhysics->SetStandLayer(BG_ID_LAYER_NULL);
	}

	// Ä«¿îÅÍ 
	m_CounterStatus.Reset();

	// 2007.05.22 dhpark ÀÎ´ø¾ÆÀÌµðÃÊ±âÈ­
	m_uiIndunID = 0;

	//SetAction(ACTION_NULL);
	return true;
}

bool CMovingObject::GetPosInfo(LT_POSITION* pPosInfo)
{
	if(pPosInfo == NULL || !m_pkCoordPhysics) return false;

	pPosInfo->fPosX			= m_pkCoordPhysics->GetPosX();				
	pPosInfo->fPosY			= m_pkCoordPhysics->GetPosY();			
	pPosInfo->fVelocityX	= m_pkCoordPhysics->GetCurVelocityX();					
	pPosInfo->fVelocityY	= m_pkCoordPhysics->GetCurVelocityY();
	pPosInfo->fAccelX		= m_pkCoordPhysics->GetAccelX();			
	pPosInfo->fAccelY		= m_pkCoordPhysics->GetAccelY();			
	pPosInfo->eFacing		= m_pkCoordPhysics->GetDirection();
	pPosInfo->bgStandLayer	= m_pkCoordPhysics->GetStandLayer();	

	KNOCKBACK_INFO* pKnockBackInfo = m_pkCoordPhysics->GetKnockBack();
	pPosInfo->bKnockBack = pKnockBackInfo->bKnockBack;
	pPosInfo->fKnockTime = pKnockBackInfo->fKnockBackTime;
	pPosInfo->fKnockVelocityX = pKnockBackInfo->fKnockBackVelocityX;
	pPosInfo->fKnockVelocityY = pKnockBackInfo->fKnockBackVelocityY;

	pPosInfo->fDelayTime = pKnockBackInfo->fDelayTime;
	pPosInfo->bDelay = pKnockBackInfo->bDelay;

	return true;
}

void CMovingObject::SetPosInfo(const LT_POSITION& posInfo)
{
	if(!m_pkCoordPhysics) return;

	m_pkCoordPhysics->SetPos(posInfo.fPosX, posInfo.fPosY);				
	m_pkCoordPhysics->SetCurVelocity(posInfo.fVelocityX,posInfo.fVelocityY);
	m_pkCoordPhysics->SetAccel(posInfo.fAccelX, posInfo.fAccelY);			
	m_pkCoordPhysics->SetDirection((enum FACING)posInfo.eFacing);
	m_pkCoordPhysics->SetStandLayer((BG_ID)posInfo.bgStandLayer);	
}

void CMovingObject::Process(const float& fElapsedTime)		// unit = second
{
	// CPCManager::Process()¿¡¼­ State¸¦ Ã¼Å©ÇÔ. NULL »óÅÂ´Â ÃÊ±âÈ­ÁßÀÌ¹Ç·Î Process() ½ÇÇà ºÒÇãµÊ.
	assert(GOB_STATE_NULL != GetState());

	if(m_pkCoordPhysics)
	{
		m_pkCoordPhysics->Process(fElapsedTime);
		//if( m_pkCoordPhysics->ReCalKineticEnergy() )
		{
			unsigned int iPosX = m_pkCoordPhysics->GetPosX();
			unsigned int iPosY = m_pkCoordPhysics->GetPosY(); 

			//SetFacing(m_pkCoordPhysics->GetDirection());

		//if(IsMoving()) 
			Synch(iPosX, iPosY);
//#ifdef _DEBUG
//			if(IsPC() && GetState() == GOB_STATE_DROP )
//			{
//				//TCHAR szError[1000] = {0,};
//				DebugPrint("ET(%f) PosX(%f) PosY(%f)\n",fElapsedTime, m_pkCoordPhysics->GetPosX(), m_pkCoordPhysics->GetPosY());
//			}
//#endif
		}
	}
}

// MovingObjectÀÇ ÀÌµ¿¿¡ µû¸¥ InSingt & OutOfSight ÆÐÅ¶ ¼Û¼ö½Å
void CMovingObject::Synch(UINT uiPosX,UINT uiPosY,bool bMapGroupChanged /* = false*/)
{
	UINT32 uiInstanceID = GetID();
	CSynchMap* pSynchMapGroup = GetSynchManager()->GetSynchMap(GetStageID(),GetMapGroupID(),GetIndunID());
	if(pSynchMapGroup)
	{
		UINT uiOldRegionID = GetRegionID();
		UINT uiNewRegionID = pSynchMapGroup->CalcRegion(uiPosX,uiPosY);
		if(bMapGroupChanged || (uiOldRegionID != uiNewRegionID && uiNewRegionID > 0) )
		{
			pSynchMapGroup->MoveRegion(uiOldRegionID,uiNewRegionID,GetGUID());
			SetRegionID(uiNewRegionID);

			SynchRegionSet OldSet,newSet,insight,outofsight;

			pSynchMapGroup->CalcAroundRegions(uiOldRegionID,OldSet,false);
			pSynchMapGroup->CalcAroundRegions(uiNewRegionID,newSet,false);

			outofsight = OldSet-newSet;
			insight = newSet-OldSet;

			//vector<UINT32> vTemp;
			OBJECT_LIST	vTemp = {0,};
			bool bIsPC = IsPC();
			register int i;

			for( i = 0; i < 9; ++i )
			{
				// me == NAV_SC_OUTOFSIGHT==> aroundObjects
				if( outofsight.elements[i]==0 ) 
					continue;
				
				pSynchMapGroup->GetBelongedObjects(outofsight.elements[i],CLASS_ID_AVATAR,vTemp);
				if( bIsPC )
				{
					pSynchMapGroup->GetBelongedObjects(outofsight.elements[i],CLASS_ID_MOB_FIRST,vTemp);
					pSynchMapGroup->GetBelongedObjects(outofsight.elements[i],CLASS_ID_MAPEVENT_FIRST,vTemp);
					pSynchMapGroup->GetBelongedObjects(outofsight.elements[i],CLASS_ID_LOOTING_BAG,vTemp);
#ifdef __ADD_CHATROOM
					pSynchMapGroup->GetBelongedObjects(outofsight.elements[i],CLASS_ID_CHATROOM_OBJECT,vTemp);
#endif
					pSynchMapGroup->GetBelongedObjects(outofsight.elements[i],CLASS_ID_MSGBOARD_OBJECT,vTemp);
					pSynchMapGroup->GetBelongedObjects(outofsight.elements[i],CLASS_ID_PET_SHOP_OBJECT,vTemp);
				}
			}

			if(!vTemp.empty())
			{
				SendOutofsightPacket(GetSocketContext(),vTemp,uiInstanceID);
				vTemp.clear();

				// ÆÄÆ¼¿ø ¿À¶ó »èÁ¦
				if(IsPC()) ((CPC*)this)->RemoveAura(outofsight);
			}

			// me == NAV_SC_INSIGHT==> aroundObjects
			for( i = 0; i < 9; ++i )
			{
				if( insight.elements[i]==0 )
					continue;
				
				pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_AVATAR,vTemp);
				if( bIsPC )
				{
					pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_MOB_FIRST,vTemp);
					pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_MAPEVENT_FIRST,vTemp);
					pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_LOOTING_BAG,vTemp);
#ifdef __ADD_CHATROOM
					pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_CHATROOM_OBJECT,vTemp);
#endif
					pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_MSGBOARD_OBJECT,vTemp);
					pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_PET_SHOP_OBJECT,vTemp);
				}
			}

			if(!vTemp.empty())
			{
				SendInsightPacket2(GetSocketContext(),vTemp,uiInstanceID);
				vTemp.clear();

				// ÆÄÆ¼¿ø ¿À¶ó ÁÖ±â¹Þ±â
				if(IsPC()) ((CPC*)this)->GiveAura(insight);
			}

		}
	}
}

// PortalÀÌ³ª °´Ã¼ »ý¼ºÀ¸·Î Ã³À½ ÇØ´ç ¸Ê¿¡ µîÀå
// 2007.07.18 dhpark ½ÌÅ©¸Ê¿¡ ³Ö´Â ¿ªÈ°¸¸ ÇÏµµ·Ï º¯°æ. ºê·ÎµåÄ³½ºÆÃÀº µû·Î BroadCastInsight()¸¦ È£ÃâÇØ¾ßÇÔ
void CMovingObject::EnterMap(UINT uiStageID,UINT uiMapGroupID,UINT uiPosX,UINT uiPosY, UINT32 uiIndunID)
{
	CSynchMap* pSynchMapGroup = GetSynchManager()->GetSynchMap(uiStageID,uiMapGroupID,uiIndunID);
	if(pSynchMapGroup)
	{
		UINT32 uiNewRegionID = pSynchMapGroup->CalcRegion(uiPosX,uiPosY);
		if(uiNewRegionID > 0)
		{
			pSynchMapGroup->Insert(uiNewRegionID,GetGUID());
			SetRegionID(uiNewRegionID);

			// ÆÄÆ¼¿ø ¿À¶ó ÁÖ±â¹Þ±â
			if(IsPC())
			{
				SynchRegionSet insight;
				pSynchMapGroup->CalcAroundRegions(GetRegionID(),insight,false);
				((CPC*)this)->GiveAura(insight);
			}
//#if _DEBUG
//			static int iEnter = 10;
//			if(iEnter)
//				GetSynchManager()->Dump(uiStageID);
//#endif
		}
	}
	else
	{
		assert(false && "pSynchMapGroup == NULL");
	}
}

// 2007.07.18 dhpark InsightÆÐÅ¶À» ºê·ÎµåÄ³½ºÆÃÇÏ´Â ÇÔ¼ö. ½ÌÅ©¸Ê¿¡ ³Ö´Â ÇÔ¼ö´Â EnterMap()ÀÌ ´ã´çÇÕ´Ï´Ù.
void CMovingObject::BroadCastInsight(UINT uiStageID,UINT uiMapGroupID,UINT32 uiRegionID,UINT32 uiIndunID)
{
	UINT32 uiInstanceID = GetID();
	
	CSynchMap* pSynchMapGroup = GetSynchManager()->GetSynchMap(uiStageID,uiMapGroupID,uiIndunID);
	if(pSynchMapGroup)
	{
		SynchRegionSet insight;
		pSynchMapGroup->CalcAroundRegions(uiRegionID,insight,true);

		//vector<UINT32> vTemp;
		OBJECT_LIST	vTemp = {0,};

		for(register int i=0;i<9;++i) 
		{
			// me == NAV_SC_INSIGHT==> aroundObjects
			if(insight.elements[i]>0)
			{
				pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_AVATAR,vTemp);
				pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_MOB_FIRST,vTemp);
				pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_MAPEVENT_FIRST,vTemp);
				pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_LOOTING_BAG,vTemp);
#ifdef __ADD_CHATROOM
				pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_CHATROOM_OBJECT,vTemp);
#endif
				pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_MSGBOARD_OBJECT,vTemp);
				pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_PET_SHOP_OBJECT,vTemp);

				if(!vTemp.empty())
				{
					SendInsightPacket2(GetSocketContext(),vTemp,uiInstanceID);
					vTemp.clear();
				}
			}
		}
	}
	else
	{
		assert(false && "pSynchMapGroup == NULL");
	}
}


// PortalÀÌ³ª °´Ã¼ ¼Ò¸ê·Î ÇØ´ç ¸Ê¿¡¼­ ÅðÀå
void CMovingObject::LeaveMap(UINT uiStageID,UINT uiMapGroupID,UINT uiPosX,UINT uiPosY, UINT32 uiIndunID)
{
	UINT32 uiInstanceID = GetID();
	CSynchMap* pSynchMapGroup = GetSynchManager()->GetSynchMap(uiStageID,uiMapGroupID, uiIndunID);
	if(pSynchMapGroup)
	{
		// 2006.1.26 Æ÷Å»½Ã ÀÌÀü¸®Àü¿¡ ³²¾ÆÀÖ´Â ¹®Á¦ ¼öÁ¤.
		//  Çö»ó : ÀÌÀü¸®Àü¿¡ ÀÖ´Â ¸÷/pc µîÀÇ ¿ÀºêÁ§Æ®°¡ º¸ÀÓ.

		//UINT32 uiRegionID = pSynchMapGroup->CalcRegion(uiPosX,uiPosY);
		UINT32 uiRegionID = GetRegionID();
		if(uiRegionID > 0)
		{
			pSynchMapGroup->Delete(uiRegionID,GetGUID());

			SynchRegionSet outofsight;
			pSynchMapGroup->CalcAroundRegions(uiRegionID,outofsight,true);

			//vector<UINT32> vTemp;
			OBJECT_LIST	vTemp = {0,};

			for(register int i=0;i<9;++i) 
			{
				// me == NAV_SC_OUTOFSIGHT==> aroundObjects
				if(outofsight.elements[i]>0)
				{
					pSynchMapGroup->GetBelongedObjects(outofsight.elements[i],CLASS_ID_AVATAR,vTemp);
					pSynchMapGroup->GetBelongedObjects(outofsight.elements[i],CLASS_ID_MOB_FIRST,vTemp);
					pSynchMapGroup->GetBelongedObjects(outofsight.elements[i],CLASS_ID_MAPEVENT_FIRST,vTemp);
					pSynchMapGroup->GetBelongedObjects(outofsight.elements[i],CLASS_ID_LOOTING_BAG,vTemp);
#ifdef __ADD_CHATROOM
					pSynchMapGroup->GetBelongedObjects(outofsight.elements[i],CLASS_ID_CHATROOM_OBJECT,vTemp);
#endif
					pSynchMapGroup->GetBelongedObjects(outofsight.elements[i],CLASS_ID_MSGBOARD_OBJECT,vTemp);
					pSynchMapGroup->GetBelongedObjects(outofsight.elements[i],CLASS_ID_PET_SHOP_OBJECT,vTemp);

					if(!vTemp.empty())
					{
						SendOutofsightPacket(GetSocketContext(),vTemp,uiInstanceID);
						vTemp.clear();
					}
				}
			}
			// ÆÄÆ¼¿ø ¿À¶ó »èÁ¦
			if(IsPC())
			{
				SynchRegionSet outofsight2;
				pSynchMapGroup->CalcAroundRegions(uiRegionID,outofsight2,false);
				((CPC*)this)->RemoveAura(outofsight2);
			}
		}
		else
		{
			SC_ERROR("CMovingObject::LeaveMap...Invalid ResionID \n");
		}
	}
	else
	{
		// 2007.09.04 dhpark ÀÎ´ø¿¡¼­ Æ÷Å»À» ÀÌ¿ëÇÑ ÀÎ´ø¾Æ¿ô½Ã ÀúÀåµÈ À§Ä¡¸¦ ±âÁØÀ¸·Î LeaveMap()ÇÏ´Â°ÍÀº Á¤»óÀûÀÌ¹Ç·Î ÁÖ¼®Ã³¸®ÇÕ´Ï´Ù.
		//assert(false && "pSynchMapGroup == NULL");
	}
}

//////////////////////////////////////////////////////////////////////////
// 
// Insight packet
//	1. ³ªÀÇ Á¤º¸¸¦ ÁÖº¯ PC µé¿¡°Ô º¸³»ÁØ´Ù.
//  2. ´Ù¸¥ Object(Mob/PC/LootingBag)µéÀÇ Á¤º¸¸¦ ³»°¡ ¹Þ´Â´Ù.
// 

void CMovingObject::SendInsightPacket2(CSessionContext* pSessionContext,OBJECT_LIST& vTemp,UINT32 uiExcludeID)
{
	//vector<UINT32>::iterator pos;
	UINT16 pos;

	UINT32 targetID;

	//	2008-9-10 ·ÖÅú·¢ËÍÍæ¼ÒÐÅÏ¢£¬ÎÂÊ¤Ãû
	BYTE   targetIDCollection[1024];
	memset(targetIDCollection, 0, sizeof(targetIDCollection));
	UINT8  targetIDCount = 0;

	for(pos = vTemp.begin();pos!=vTemp.end();++pos)
	{
		//targetID = *pos;
		targetID = vTemp.uiObjectList[pos];
		if(targetID == uiExcludeID) continue;

		CPC* pTarget = GetPCMgr()->Find(targetID);									// PC ¸ñ·Ï °ü¸®
		CLTAutoPtr<CPC> apPC2(pTarget);
		if(pTarget)																	
		{																			
			if(!IsSetCounter(MASK(INVISIBLE))) 
				SendSynchPacket(pTarget->GetSocketContext(),NAV_SC_INSIGHT);			// ME ==INSIGHT==> TARGET	

			if(!pTarget->IsSetCounter(MASK(INVISIBLE))) 
			{
				//	pTarget->SendSynchPacket(pSessionContext,NAV_SC_INSIGHT);				// TARGET ==INSIGHT==> ME	
				if (targetIDCount < 200)
				{
					memcpy(targetIDCollection + targetIDCount * sizeof(UINT32), &targetID, sizeof(UINT32));
					targetIDCount++;
				}
				else
				{
					//ÂúÁ½°ÙÈË£¬ÄÇÃ´½«ID·¢ËÍ³öÈ¥
					CPacketComposer packet(NAV_SC_INSIGHT_GUID);
					packet<<targetIDCount;
					packet.PushBack(targetIDCollection, targetIDCount * sizeof(UINT32));
					//	·¢ËÍID
					SENDPACKET_GS(packet.GetBuffer(), packet.GetLength());
					//	½«µ±Ç°µÄID¿½±´µ½ÇåÀí¹ýµÄ»º³åtargetIDCollectionÖÐ
					targetIDCount = 0;
					memset(targetIDCollection, 0, sizeof(targetIDCollection));
					// ¿½±´Êý¾Ý
					memcpy(targetIDCollection + targetIDCount * sizeof(UINT32), &targetID, sizeof(UINT32));
					targetIDCount++;
				}
			}

		}
#if 0
		// {{{ add by zjp 2008-09-09£¬Ê¹ÒþÉíµÄÍæ¼Ò¿ÉÒÔ¿´µ½´«ËÍµãºÍÆäËû
		else if(this->IsPC() && !IsSetCounter(MASK(INVISIBLE)))		// this(PC)ÀÌ¸é, MOBÀÇ ÀÌµ¿ Á¤º¸ ¼ö½Å
#else
		else if(this->IsPC())
		// }}} add by zjp 2009-09-09
#endif
		{
			CMonster* pMOB = GetMobManager2()->Find(targetID);
			if(pMOB)
			{
				pMOB->SendSynchPacket(pSessionContext,NAV_SC_INSIGHT);				// MOB ==INSIGHT==> ME
			}
			else
			{
				// MapEvent (NPC/SAVEPOINT/PORTAL)
				CEvent* pEventInfo = GetEventManager()->GetMapEventInfo(targetID);
				if(pEventInfo)
				{
					EVENT_INFO Info;
					Info.id			= pEventInfo->m_iEventID;
					Info.mapInfo	= pEventInfo->m_MapInfo;
					Info.posX		= pEventInfo->m_PosX;
					Info.posY		= pEventInfo->m_PosY;

					CPacketComposer packet(NAV_SC_INSIGHT);
					packet << pEventInfo->GetGUID();
					packet.PushBack(&Info,sizeof(EVENT_INFO));
					SENDPACKET_GS(packet.GetBuffer(),packet.GetLength());

				}
				else
				{
//#ifdef __ADD_CHATROOM
					CBaseEntity* pObject = (CBaseEntity*)GetDynamicObjectManager()->Find(targetID);

					if(pObject)
					{
						switch(pObject->GetClassID())
						{
						case CLASS_ID_LOOTING_BAG:
							{
	#ifdef __TEST_CASTING
								CLootingBag *pLootingBag = dynamic_cast<CLootingBag*>(pObject);
	#else
								CLootingBag *pLootingBag = (CLootingBag*)pObject;
	#endif
								if(pLootingBag->CheckOwner(((CPC*)this)->GetCharID())) 
									pLootingBag->SendSynchPacket(pSessionContext,ITEM_SC_LOOTING_LIST);
							}
							break;
						case CLASS_ID_CHATROOM_OBJECT:
							{
	#ifdef __TEST_CASTING
								CChatRoom_Object *pChatRoomObj = dynamic_cast<CChatRoom_Object*>(pObject);
	#else
								CChatRoom_Object *pChatRoomObj = (CChatRoom_Object*)pObject;
	#endif
								pChatRoomObj->SendSynchPacket(pSessionContext,NAV_SC_INSIGHT);
							}
							break;
						case CLASS_ID_MSGBOARD_OBJECT:
							{
#ifdef __TEST_CASTING
								CMsgBoardObject *pMsgBoardObj = dynamic_cast<CMsgBoardObject*>pObject;
#else
								CMsgBoardObject *pMsgBoardObj = (CMsgBoardObject*)pObject;
#endif
								pMsgBoardObj->SendSynchPacket(pSessionContext,NAV_SC_INSIGHT);
							}
							break;
						case CLASS_ID_PET_SHOP_OBJECT:
							{
#ifdef __TEST_CASTING
								CPetShop *pPetShop = dynamic_cast<CPetShop*>pObject;
#else
								CPetShop *pPetShop = (CPetShop*)pObject;
#endif
								pPetShop->SendSynchPacket(pSessionContext,NAV_SC_INSIGHT);
							}
							break;
						default:
							break;
						}
					}
//#else
//					CLootingBag* pObject = (CLootingBag*)GetDynamicObjectManager()->Find(targetID);
//					if(pObject) 
//					{
//						if(pObject->CheckOwner(((CPC*)this)->GetCharID())) 
//							pObject->SendSynchPacket(pSessionContext,ITEM_SC_LOOTING_LIST);
//					}
//#endif
				}
			}
		}
	}
	//	·¢ËÍ²»ÂúÁ½°Ù¸öµÄÊý¾Ý
	if (targetIDCount > 0)
	{
		CPacketComposer packet(NAV_SC_INSIGHT_GUID);
		packet<<targetIDCount;
		packet.PushBack(targetIDCollection, targetIDCount * sizeof(UINT32));
		//	·¢ËÍID
		SENDPACKET_GS(packet.GetBuffer(), packet.GetLength());
	}
}

void CMovingObject::SendOutofsightPacket(CSessionContext* pSessionContext,OBJECT_LIST& vTemp,UINT32 uiExcludeID)
{
	//vector<UINT32>::iterator pos;
	UINT16 pos;

	UINT32 targetID;

	for(pos = vTemp.begin();pos!=vTemp.end();++pos)
	{
		//targetID = *pos;
		targetID = vTemp.uiObjectList[pos];
		if(targetID == uiExcludeID) continue; 

		CPC* pTarget = GetPCMgr()->Find(targetID);								// PC ¸ñ·Ï °ü¸®
		CLTAutoPtr<CPC> apPC2(pTarget);
		if(pTarget)
		{
			SendSynchPacket(pTarget->GetSocketContext(),NAV_SC_OUTOFSIGHT);			// ME ==OUTOFSIGHT==> TARGET
			pTarget->SendSynchPacket(pSessionContext,NAV_SC_OUTOFSIGHT);			// TARGET ==OUTOFSIGHT==> ME
		}
		else if(this->IsPC())		// this(PC)ÀÌ¸é, MOBÀÇ ÀÌµ¿ Á¤º¸ ¼ö½Å
		{
			CMonster* pMOB = GetMobManager2()->Find(targetID);
			if(pMOB)
			{
				pMOB->SendSynchPacket(pSessionContext,NAV_SC_OUTOFSIGHT);			// MOB ==OUTOFSIGHT==> ME
			}
			else
			{
				// MapEvent (NPC/SAVEPOINT/PORTAL)
				CEvent* pEventInfo = GetEventManager()->GetMapEventInfo(targetID);
				if(pEventInfo)
				{
					CPacketComposer packet(NAV_SC_OUTOFSIGHT);
					//packet << GetGlobalID((CLASS_ID)pEventInfo->classID,targetID);
					packet << pEventInfo->GetGUID();
					SENDPACKET_GS(packet.GetBuffer(),packet.GetLength());

				}
				else
				{
//#ifdef __ADD_CHATROOM
					CBaseEntity* pObject = (CBaseEntity*)GetDynamicObjectManager()->Find(targetID);

					if(pObject)
					{
						switch(pObject->GetClassID())
						{
						case CLASS_ID_LOOTING_BAG:
							{
	#ifdef __TEST_CASTING
								CLootingBag *pLootingBag = dynamic_cast<CLootingBag*>(pObject);
	#else
								CLootingBag *pLootingBag = (CLootingBag*)pObject;
	#endif
								if(pLootingBag->CheckOwner(((CPC*)this)->GetCharID())) 
									pLootingBag->SendSynchPacket(pSessionContext,NAV_SC_OUTOFSIGHT);
							}
							break;
						case CLASS_ID_CHATROOM_OBJECT:
							{
	#ifdef __TEST_CASTING
								CChatRoom_Object *pChatRoomObj = dynamic_cast<CChatRoom_Object*>(pObject);
	#else
								CChatRoom_Object *pChatRoomObj = (CChatRoom_Object*)pObject;
	#endif
								pChatRoomObj->SendSynchPacket(pSessionContext,NAV_SC_OUTOFSIGHT);
							}
							break;
						case CLASS_ID_MSGBOARD_OBJECT:
							{

#ifdef __TEST_CASTING
								CMsgBoardObject *pMsgBoardObj = dynamic_cast<CMsgBoardObject*>pObject;
#else
								CMsgBoardObject *pMsgBoardObj = (CMsgBoardObject*)pObject;
#endif
								pMsgBoardObj->SendSynchPacket(pSessionContext,NAV_SC_OUTOFSIGHT);
							}
							break;
						case CLASS_ID_PET_SHOP_OBJECT:
							{
#ifdef __TEST_CASTING
								CPetShop *pPetShop = dynamic_cast<CPetShop*>pObject;
#else
								CPetShop *pPetShop = (CPetShop*)pObject;
#endif
								pPetShop->SendSynchPacket(pSessionContext,NAV_SC_OUTOFSIGHT);
							}
							break;
						default:
							break;
						}
					}
//#else
//					CLootingBag* pObject = (CLootingBag*)GetDynamicObjectManager()->Find(targetID);
//					if(pObject)
//					{
//						if(pObject->CheckOwner(((CPC*)this)->GetCharID())) 
//							pObject->SendSynchPacket(pSessionContext,NAV_SC_OUTOFSIGHT);
//					}
//#endif
				}
			}
		}
	}
}

