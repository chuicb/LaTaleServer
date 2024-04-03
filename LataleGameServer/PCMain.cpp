// PCMain.cpp

#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"

#include "Monster.h"
#include "GeoObject.h"

#include "pcmain.h"
#include "BattleSystem.h"
#include "MapManager.h"

#include "SPFXDEF.h"
#include "../LataleGameLogic/MobManager2.h"

#include "../LataleGameLogic/EventManager.h"
#include "../LataleGameLogic/KnockBack.h"
#include "TimerQueue.h"
#include "TimerQueue64.h"

#include "../LataleBattleSystem/SPMonsterModelUnitDef.h"

#include "../LataleGameLogic/TeamManager.h"
#include "../LataleGameLogic/CashJobManager.h"

#include "ConnectorGS2MS.h"
#include "ConnectorGS2BS.h"
#include "../LataleGameLogic/GlobalSys.h"

#include "../LataleGameLogic/IndunManager.h"
#include "../LataleGameLogic/RecallInfoList.h"
#include "../LataleGameLogic/PVPIndunManager.h"
#include "../LataleGameLogic/GlobalEventApplyManager.h"
#include "../LataleGameLogic/petlevelmanager.h"
#include "../LataleGameLogic/WeddingLevel.h"

#include "WeddingManager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern WORLD_ID g_WorldID;
extern CConnectorGS2MS g_Connector2MS;
extern CConnectorGS2BS g_Connector2BS;
extern int g_iServerType;
extern SERVER_ID g_ServerID;

CPCMain::CPCMain(void)
{
}

CPCMain::~CPCMain(void)
{
}

//#ifdef _USING_SENDQUEUE_2
//bool CPCMain::MakePacket2(CCharacter* pChar, PACKETID packetID,CPacketComposer2& packet)
//{
//	if(!pChar) return false;
//
//	//packet.Init(packetID);
//
//	if(packetID == NAV_SC_INSIGHT)
//	{
//		LT_POSITION			posInfo = {0,};
//
//		if(!pChar->GetPosInfo(&posInfo))
//			return false;
//
//		if(pChar->IsPC())
//		{
//			CHARACTER_INFO2		charInfo2 ={0,};
//			if(!pChar->GetCharInfo2(&charInfo2)) return false;
//			{
//				CPC* pPC = static_cast< CPC* >(pChar);
//
//				// 기본정보
//				packet << pChar->GetGUID();
//				packet.PushBack((BYTE*)&charInfo2,sizeof(CHARACTER_INFO2));
//
//				// Action
//				unsigned int uiSeqIndex = 0;
//				if( pPC )
//					uiSeqIndex = (unsigned int)pPC->GetCurSeqIndex();
//
//				packet << pChar->GetCurAction();
//				packet << uiSeqIndex;
//				packet.PushBack((BYTE*)&posInfo,sizeof(LT_POSITION));
//
//				// Item
//				MakeFigurePacket((CPC*)pChar, packet);
//
//				// Effect
//				MakeEffectPacket((CPC*)pChar, packet);
//
//				// 개인상점을 오픈한 상태이면 상점명을 송신
//				MakeFreeMarketPacket((CPC*)pChar, packet);
//			}
//		}
//		else
//		{
//			MONSTER_INFO monsterInfo ={0,};
//			if(!((CMonster*)pChar)->GetMonsterInfo(&monsterInfo))
//			{
//				return false;
//			}
//			else
//			{
//				packet << pChar->GetGUID();
//				packet.PushBack((BYTE*)&monsterInfo,sizeof(MONSTER_INFO));
//
//				// Action
//				packet << pChar->GetCurAction();
//				packet << (unsigned int)0; // Seq
//				packet.PushBack((BYTE*)&posInfo,sizeof(LT_POSITION));
//			}
//		}
//	}
//	else if(packetID == NAV_SC_OUTOFSIGHT)
//	{
//		packet << pChar->GetGUID();
//	}
//	else if(packetID == ITEM_SC_FIGURE_INFOS)
//	{
//		if(pChar->IsPC())
//		{
//			packet.PushBack(pChar->GetGUID());
//			MakeFigurePacket((CPC*)pChar, packet);
//		}
//		else
//		{
//			//assert(false);
//			return false;
//		}
//	}
//	else if(packetID == ACTION_SC_COMMAND)
//	{
//		RESULTCODE		resultCode = LT_NO_ERROR;
//		UINT64			commandBuf;
//		unsigned int	uiSeqIndex = 0;
//		LT_POSITION	posInfo = {0,};
//		if(!pChar->GetPosInfo(&posInfo))
//		{
//			return false;
//		}
//		else
//		{
//			commandBuf = pChar->GetCurAction();
//			packet << resultCode;
//			packet << pChar->GetGUID();
//			packet << pChar->GetCurAction();
//			packet << uiSeqIndex;
//			packet.PushBack((BYTE*)&posInfo,sizeof(LT_POSITION));
//		}
//	}
//	else return false;
//
//	return true;
//}
//#else
bool CPCMain::MakePacket2(CCharacter* pChar, PACKETID packetID,CPacketComposer& packet)
{
	if(!pChar) return false;

	packet.Init(packetID);

	if(packetID == NAV_SC_INSIGHT)
	{
		LT_POSITION			posInfo = {0,};

		if(!pChar->GetPosInfo(&posInfo))
			return false;

		if(pChar->IsPC())
		{
			CHARACTER_INFO2		charInfo2 ={0,};
			if(!pChar->GetCharInfo2(&charInfo2)) return false;
			{
				CPC* pPC = static_cast< CPC* >(pChar);

				// 기본정보
				packet << pChar->GetGUID();
				packet.PushBack(&charInfo2,sizeof(CHARACTER_INFO2));
				
				// Action
				unsigned int uiSeqIndex = 0;
				if( pPC )
					uiSeqIndex = (unsigned int)pPC->GetCurSeqIndex();

				packet << pChar->GetCurAction();
				packet << uiSeqIndex;
				packet.PushBack(&posInfo,sizeof(LT_POSITION));
				
				// Item
				MakeFigurePacket((CPC*)pChar, packet);
				
				// Effect
				MakeEffectPacket((CPC*)pChar, packet);

				// 개인상점을 오픈한 상태이면 상점명을 송신
				MakeFreeMarketPacket((CPC*)pChar, packet);
#ifdef __ADD_GUILD			
				// 길드정보
				MakeGuildPacket((CPC*)pChar, packet);
#endif
#ifdef __ADD_PVP
				packet << pPC->GetPVPStat().iLv;
#endif
				//	警속녘膠斤口
				MakePetPacket((CPC*)pChar, packet);

				//	警속써삯돨斤口
#ifdef __ADD_WEDDING
				MakeMarriageInfo((CPC*)pChar, packet);
#endif
#ifdef _ADD_WEDDING
				MakeWeddingInfo((CPC*)pChar, packet);
#endif
			}
		}
		else
		{
			MONSTER_INFO monsterInfo ={0,};
			if(!((CMonster*)pChar)->GetMonsterInfo(&monsterInfo))
			{
				return false;
			}
			else
			{
				packet << pChar->GetGUID();
				packet.PushBack(&monsterInfo,sizeof(MONSTER_INFO));

				// Action
				packet << pChar->GetCurAction();
				packet << (unsigned int)0; // Seq
				packet.PushBack(&posInfo,sizeof(LT_POSITION));
			}
		}
	}
	else if(packetID == NAV_SC_OUTOFSIGHT)
	{
		packet << pChar->GetGUID();
	}
	else if(packetID == ITEM_SC_FIGURE_INFOS)
	{
		if(pChar->IsPC())
		{
			packet.PushBack(pChar->GetGUID());
			MakeFigurePacket((CPC*)pChar, packet);
		}
		else
		{
			//assert(false);
			return false;
		}
	}
	else if(packetID == ACTION_SC_COMMAND)
	{
		RESULTCODE		resultCode = LT_NO_ERROR;
		UINT64			commandBuf;
		unsigned int	uiSeqIndex = 0;
		LT_POSITION	posInfo = {0,};
		if(!pChar->GetPosInfo(&posInfo))
		{
			return false;
		}
		else
		{
			commandBuf = pChar->GetCurAction();
			packet << resultCode;
			packet << pChar->GetGUID();
			packet << pChar->GetCurAction();
			packet << uiSeqIndex;
			packet.PushBack(&posInfo,sizeof(LT_POSITION));
		}
	}
	else return false;

	return true;
}
//#endif		 //_USING_SENDQUEUE_2

bool CPCMain::MakePacketForMapEvent(CEvent* pEvent,PACKETID packetID,CPacketComposer& packet)
{
	if(!pEvent) return false;

	packet.Init(packetID);
	if(packetID == NAV_SC_INSIGHT)
	{
		EVENT_INFO Info;
		Info.id			= pEvent->m_iEventID;
		Info.mapInfo	= pEvent->m_MapInfo;
		Info.posX		= pEvent->m_PosX;
		Info.posY		= pEvent->m_PosY;
		packet.PushBack(&Info,sizeof(EVENT_INFO));
	}
	else if(packetID == NAV_SC_OUTOFSIGHT)
	{
	}
	else return false;

	return true;
}

// 현재 region 주위의 PC들에게 packet 전송.
// 자신에게 패킷이 전송되지 않을시 false
bool CPCMain::SendPacketToAroundRegions(CCharacter* pPC,const CPacketComposer& packet,CHARID uiExceptedObject/* = 0*/)
{
	if(!pPC) return false;

	CCharacter* pTarget = NULL;
	UINT32 targetID = 0;
	UINT32 instanceID = pPC->GetID();
	bool bSelfSend = false;

	CSynchMap* pSynchMap = NULL;
	pSynchMap = GetSynchManager()->GetSynchMap(pPC->GetStageID(),pPC->GetMapGroupID(), pPC->GetIndunID());
	if( pSynchMap == NULL )
		return false;

	UINT uiCurRegionID = pPC->GetRegionID();
	SynchRegionSet aroundRegions;
	OBJECT_LIST	vObjects = {0,};
	UINT16 pos = 0;
	CSessionContext* pSessionContext = NULL;
	GU_ID guid = 0;

	pSynchMap->CalcAroundRegions(uiCurRegionID,aroundRegions,true);
	for(register int i=0;i<9;++i)
	{
		pSynchMap->GetBelongedObjects(aroundRegions.elements[i],CLASS_ID_AVATAR,vObjects);
		for(pos = vObjects.begin();pos < vObjects.end();++pos)
		{
			targetID = vObjects.uiObjectList[pos];

			if(targetID == uiExceptedObject || targetID < 1) continue;
			pTarget = GetPCMgr()->Find(targetID);
			CLTAutoPtr<CCharacter> apPC2(pTarget);
			if(pTarget)
			{
				pSessionContext = pTarget->GetSocketContext();
				if(pSessionContext && pSessionContext->IsValidSocketHandle())
				{
					SENDPACKET2(pTarget,packet);
					if( instanceID == targetID )
						bSelfSend = true;
				}
				else
				{
					guid = GetGlobalID(CLASS_ID_AVATAR,targetID);
					pSynchMap->Delete(aroundRegions.elements[i],guid);

					//GetPCMgr()->Logout(targetID);
				}
			}
			else
			{
				guid = GetGlobalID(CLASS_ID_AVATAR,targetID);
				pSynchMap->Delete(aroundRegions.elements[i],guid);
			}
		}
		vObjects.clear();
	}

	return bSelfSend;
}

//////////////////////////////////////////////////////////////////////////
int CPCMain::SendPacketToAroundRegions1(CCharacter* pPC,const CPacketComposer& packet,CHARID uiExceptedObject/* = 0*/)
{
	if(!pPC) return false;

	int nCount = 0;
	CCharacter* pTarget = NULL;
	UINT32 targetID = 0;
	UINT32 instanceID = pPC->GetID();
	bool bSelfSend = false;

	CSynchMap* pSynchMap = NULL;
	pSynchMap = GetSynchManager()->GetSynchMap(pPC->GetStageID(),pPC->GetMapGroupID(), pPC->GetIndunID());
	if( pSynchMap == NULL )
		return false;

	UINT uiCurRegionID = pPC->GetRegionID();
	SynchRegionSet aroundRegions;
	OBJECT_LIST	vObjects = {0,};
	UINT16 pos = 0;
	CSessionContext* pSessionContext = NULL;
	GU_ID guid = 0;

	pSynchMap->CalcAroundRegions(uiCurRegionID,aroundRegions,true);
	for(register int i=0;i<9;++i)
	{
		pSynchMap->GetBelongedObjects(aroundRegions.elements[i],CLASS_ID_AVATAR,vObjects);
		for(pos = vObjects.begin();pos < vObjects.end();++pos)
		{
			targetID = vObjects.uiObjectList[pos];

			if(targetID == uiExceptedObject || targetID < 1) continue;
			pTarget = GetPCMgr()->Find(targetID);
			CLTAutoPtr<CCharacter> apPC2(pTarget);
			if(pTarget)
			{
				pSessionContext = pTarget->GetSocketContext();
				if(pSessionContext && pSessionContext->IsValidSocketHandle())
				{
					SENDPACKET2(pTarget,packet);
					if( instanceID != targetID )
						nCount++;
				}
				else
				{
					guid = GetGlobalID(CLASS_ID_AVATAR,targetID);
					pSynchMap->Delete(aroundRegions.elements[i],guid);

					//GetPCMgr()->Logout(targetID);
				}
			}
			else
			{
				guid = GetGlobalID(CLASS_ID_AVATAR,targetID);
				pSynchMap->Delete(aroundRegions.elements[i],guid);
			}
		}
		vObjects.clear();
	}

	return nCount;
}

// 2007.05.28 dhpark 
// 현재 region 주위의 PC들에게 packet 전송.
// 맵이벤트가 동적으로 생성되었을때 주변에 브로드캐스트
bool CPCMain::SendPacketToAroundRegions(CEvent* pEvent,const CPacketComposer& packet)
{
	if(!pEvent) return false;

	CCharacter* pTarget = NULL;
	UINT32 targetID = 0;
	UINT32 instanceID = pEvent->GetID();

	CSynchMap* pSynchMap = NULL;
	pSynchMap = GetSynchManager()->GetSynchMap(pEvent->GetStageID(), pEvent->GetMapGroupID(), pEvent->GetIndunID());
	if( pSynchMap == NULL )
		return false;

	UINT uiCurRegionID = pSynchMap->CalcRegion(pEvent->GetPosX(), pEvent->GetPosY());

	SynchRegionSet aroundRegions;
	OBJECT_LIST	vObjects = {0,};
	UINT16 pos = 0;
	CSessionContext* pSessionContext = NULL;
	GU_ID guid = 0;

	pSynchMap->CalcAroundRegions(uiCurRegionID,aroundRegions,true);
	for(register int i=0;i<9;++i)
	{
		pSynchMap->GetBelongedObjects(aroundRegions.elements[i],CLASS_ID_AVATAR,vObjects);
		for(pos = vObjects.begin();pos < vObjects.end();++pos)
		{
			targetID = vObjects.uiObjectList[pos];

			if(targetID < 1) continue;
			pTarget = GetPCMgr()->Find(targetID);
			CLTAutoPtr<CCharacter> apEvent2(pTarget);
			if(pTarget)
			{
				pSessionContext = pTarget->GetSocketContext();
				if(pSessionContext && pSessionContext->IsValidSocketHandle())
				{
					SENDPACKET2(pTarget,packet);
				}
				else
				{
					guid = GetGlobalID(CLASS_ID_AVATAR,targetID);
					pSynchMap->Delete(aroundRegions.elements[i],guid);
				}
			}
			else
			{
				guid = GetGlobalID(CLASS_ID_AVATAR,targetID);
				pSynchMap->Delete(aroundRegions.elements[i],guid);
			}
		}
		vObjects.clear();
	}

	return true;
}

bool CPCMain::SendPacketToAroundRegions(UINT uiStageID, UINT uiMapGroupID, UINT32 uiIndunID, UINT uiX, UINT uiY, const CPacketComposer& packet)
{
	CCharacter* pTarget = NULL;
	UINT32 targetID = 0;

	CSynchMap* pSynchMap = NULL;
	pSynchMap = GetSynchManager()->GetSynchMap(uiStageID, uiMapGroupID, uiIndunID);
	if( pSynchMap == NULL )
		return false;

	UINT uiCurRegionID = pSynchMap->CalcRegion(uiX, uiY);

	SynchRegionSet aroundRegions;
	OBJECT_LIST	vObjects = {0,};
	UINT16 pos = 0;
	CSessionContext* pSessionContext = NULL;
	GU_ID guid = 0;

	pSynchMap->CalcAroundRegions(uiCurRegionID,aroundRegions,true);

	return true;
}

//// 현재 region 주위의 PC들의 정보를 수신. PCmain::MakePacket2() 이용.  자신의 정보는 제외됨
//void CPCMain::RecvPacketFromAroundPCs(CCharacter* pPC,const PACKETID& packetID,bool bIncludeMOB /* = false*/)
//{
//	if(!pPC) return;
//
//	CCharacter* pOther = NULL;
//	UINT32 otherID = 0;
//	UINT32 instanceID = pPC->GetID();
//
//	CSynchMap* pSynchMap = NULL;
//
//	CPacketComposer packet(packetID);
//
//	pSynchMap = GetSynchManager()->GetSynchMap(pPC->GetStageID(),pPC->GetMapGroupID());
//	if(pSynchMap)
//	{
//		UINT uiCurRegionID = pPC->GetRegionID();
//		SynchRegionSet aroundRegions;
//		OBJECT_LIST vObjects = {0,};
//		UINT16 pos = 0;
//
//		pSynchMap->CalcAroundRegions(uiCurRegionID,aroundRegions,true);
//		for(register int i=0;i<9;++i)
//		{
//			pSynchMap->GetBelongedObjects(aroundRegions.elements[i],CLASS_ID_AVATAR,vObjects);
//			pSynchMap->GetBelongedObjects(aroundRegions.elements[i],CLASS_ID_MOB_FIRST,vObjects);
//			pSynchMap->GetBelongedObjects(aroundRegions.elements[i],CLASS_ID_MAPEVENT_FIRST,vObjects);
//			pSynchMap->GetBelongedObjects(aroundRegions.elements[i],CLASS_ID_LOOTING_BAG,vObjects);
//			//{
//				for(pos = vObjects.begin();pos < vObjects.end();++pos)
//				{
//					otherID = vObjects.uiObjectList[pos];
//					if(instanceID == otherID) continue;								// 자신의 정보는 제외됨
//
//					pOther = GetPCMgr()->Find(otherID);
//					CLTAutoPtr<CCharacter> apPC2(pOther);
//					if(pOther)
//					{
//						if(MakePacket2(pOther,packetID,packet))
//							SENDPACKET2(pPC,packet);
//					}
//					else if(bIncludeMOB)	// MOB
//					{
//						pOther = (CCharacter*)GetMobManager2()->Find(otherID);
//						//CLTAutoPtr<CCharacter> apPC2(pOther);
//						if(pOther)
//						{
//							if(MakePacket2(pOther,packetID,packet))
//								SENDPACKET2(pPC,packet);
//						}
//						else
//						{
//							// MapEvent (NPC/SAVEPOINT/PORTAL)
//							CEvent* pEventInfo = GetEventManager()->GetMapEventInfo(otherID);
//							if(pEventInfo)
//							{
//								if(MakePacketForMapEvent(pEventInfo,packetID,packet))
//									SENDPACKET2(pPC,packet);
//							}
//						}
//					}
//				}
//				vObjects.clear();
//			//}
//		}
//	}
//}

// vObjects 목록내의 PC들에게 packet를 전송
void CPCMain::SendPacketToPCs(const CPacketComposer& packet,const vector<CHARID>& vObjects)
{
	CCharacter* pTarget = NULL;
	vector<CHARID>::const_iterator pos;

	for(pos = vObjects.begin();pos!=vObjects.end();++pos)
	{
		pTarget = GetPCMgr()->Find(*pos);
		CLTAutoPtr<CCharacter> apPC2(pTarget);
		if(pTarget)
			SENDPACKET2(pTarget,packet);
	}
}

bool CPCMain::IsInAttackRange(CCharacter* pPC, CCharacter* pTarget, int& iBeAttackedType)
{
	if( !pPC )
		return false;

	if( pTarget->IsDead() || pTarget->IsInvincible() )
		return false;

	// trap check
	if( !pTarget->IsPC() )
	{
		CMonster* pkMonster = (CMonster*)pTarget;
		if( pkMonster && pkMonster->GetType() > 100 )
			return false;
	}

	POINT ptAttackerPos,ptAttackeePos;
	RECT rtAttackee = {0,};
	iBeAttackedType = 0;

	ptAttackerPos.x = (LONG)pPC->GetPosX();
	ptAttackerPos.y = (LONG)pPC->GetPosY();
	ptAttackeePos.x = (LONG)pTarget->GetPosX();
	ptAttackeePos.y = (LONG)pTarget->GetPosY();

	//2. 충돌 검사
	unsigned int uiTargetAniIndex, uiAttackerAniIndex;
	uiTargetAniIndex = pTarget->GetCurAnimationIndex();
	uiAttackerAniIndex = pPC->GetCurAnimationIndex();

	float fTime = pTarget->GetCurFrameTickTime(); 
	if( pTarget->IsPC() )
	{
		if(!GetBattleSystem()->GetCollisionBoxForPC(uiTargetAniIndex,fTime,rtAttackee, iBeAttackedType))
		{
			return false;
		}
	}
	else
	{
		if(!GetBattleSystem()->GetCollisionBoxForMOB((ANIMATION_INDEX)uiTargetAniIndex,fTime,rtAttackee, pTarget->GetClassID(), iBeAttackedType))
		{
			return false;
		}
	}

	return false;
}

UINT64 CPCMain::CaluDemageMotion(int iDemage, CCharacter* pPC, int iAttackType, CCharacter* pTarget,
	int iBeAttackedType, KNOCKBACK_INFO& KnockBackInfo)
{
	UINT64 uiAction = 0;

	int iMaxHP = pTarget->GetMaxHP();
	if( iMaxHP == 0 )
		iMaxHP = 1;

	iDemage += pTarget->GetAccmulateDemage();
	float fRadioHP = ((float)iDemage / (float)iMaxHP) * 100.0f;
	if( fRadioHP > 100.0f )
		fRadioHP = 100.0f;

	int iKeyValue = iBeAttackedType;
	if( !pTarget->IsDead() )
		iKeyValue += iAttackType * 1000;

	ZeroMemory(&KnockBackInfo, sizeof(KNOCKBACK_INFO));

	KNOCK_MOTION* pKnockMotion = CKnockBack::GetInstance()->GetKnockMotion(iKeyValue, fRadioHP);
	if( pKnockMotion == NULL )
		return uiAction;

	if( pKnockMotion->fKnockVelocityX || pKnockMotion->fKnockVelocityY )
	{
		KnockBackInfo.bKnockBack = true;
		KnockBackInfo.fKnockBackVelocityX = pKnockMotion->fKnockVelocityX;
		KnockBackInfo.fKnockBackVelocityY = pKnockMotion->fKnockVelocityY;
		KnockBackInfo.fKnockBackTime = pKnockMotion->fKnockTime;

		//if( pPC->GetFacing() == FACING_LEFT )
		if( pPC->GetPosX() > pTarget->GetPosX() )
			KnockBackInfo.fKnockBackVelocityX *= -1.0f;

		KnockBackInfo.fDelayTime = pKnockMotion->fDelay;
		KnockBackInfo.bDelay = true;
	}
	
	uiAction = pKnockMotion->uiMotionType;
	return uiAction;
}

// 공격박스 보정 : 좌우방향(+ MOB의 최대  피격박스 폭 /2), 아래방향(+ MOB의 최대 피격박스 높이), 위 방향(NONE)
void CPCMain::ReviseAttackBoundary(enum FACING efaceing,RECT& rtAttackBoundary)
{
	const int dx = MON_BIG * RECT_SIZE / 2;		
	const int dy = MON_BIG * RECT_SIZE;

	if(efaceing == FACING_RIGHT)
	{
		rtAttackBoundary.right += dx;
	}
	else
	{
		rtAttackBoundary.left -= dx;
		rtAttackBoundary.left = max(0,rtAttackBoundary.left);
	}
	rtAttackBoundary.bottom += dy;
}

// 주위 8방향 region내의 캐릭터 검색후 fn 실행
//void CPCMain::FindTargetAndDoSomething(CCharacter* pPC,FN_CALLBACK fn)
//{
//	//1. pPC 주위의 사정거리내의 캐릭터 검색
//	//2. 각 캐릭터별로 충돌검사
//	//3. 충돌시 공격 성공 패킷 전송
//
//	if(!pPC) return;
//
//	CCharacter* pTarget = NULL;
//	CHARID targetID = 0;
//
//	CSynchMap* pSynchMap = NULL;
//	pSynchMap = GetSynchManager()->GetSynchMap(pPC->GetStageID(),pPC->GetMapGroupID());
//	if(pSynchMap)
//	{
//		OBJECT_LIST vObjects = {0,};
//		UINT16 pos = 0;
//
//		// 공격 Boundary에 걸치는 주위 1~4 SynchRegion 구함
//		// Scan Area 설정
//		//{
//			RECT rtAttackBoundary;
//			int iAttackType = 0;
//			// PC/몹의 공격 범위 
//			if(!GetBattleSystem()->GetAttackBoundary((ANIMATION_INDEX)pPC->GetCurAnimationIndex(),rtAttackBoundary,pPC->GetFacing(),pPC->GetClassID(), iAttackType))
//				return;
//
//			rtAttackBoundary.top += pPC->GetPosY();
//			rtAttackBoundary.bottom += pPC->GetPosY();
//			rtAttackBoundary.left += pPC->GetPosX();
//			rtAttackBoundary.right += pPC->GetPosX();
//
//			// 공격 박스 보정
//			ReviseAttackBoundary(pPC->GetFacing(),rtAttackBoundary);
//		//}
//
//		UINT resultSet[4] = {INVALID_REGIONID,};
//
//		// rtAttackBoundary가 걸쳐있는 Regsion 목록 얻기(최대 4개)
//		pSynchMap->CalcAroundRegions(rtAttackBoundary,(UINT*)&resultSet);
//		for(register int i=0;i<4;++i)
//		{
//			if(resultSet[i] == INVALID_REGIONID) continue;
//			pSynchMap->GetBelongedObjects(resultSet[i],CLASS_ID_AVATAR,vObjects);
//			pSynchMap->GetBelongedObjects(resultSet[i],CLASS_ID_MOB_FIRST,vObjects);
//
//			for(pos = vObjects.begin();pos < vObjects.end();++pos)
//			{
//				targetID = vObjects.uiObjectList[pos];
//				if(targetID == pPC->GetID()) continue;
//
//				// 공격 가능 경우의 수
//				// PC ==> MOB (O)
//				// PC ==> PC (BattleZone only)
//				// MOB ==> PC (O)
//				// MOB ==> MOB (X)
//				
//				if(pPC->IsPC())		// PC
//				{
//					pTarget = (CCharacter*)GetMobManager2()->Find(targetID);
//					CLTAutoPtr<CCharacter> apPC2(pTarget);
//					if(pTarget)
//					{
//						fn(this,pPC,pTarget);
//					}
//					else if(pSynchMap->IsMapGroupType(GROUP_TYPE_PVP))		// Battle Zone
//					{
//						pTarget = GetPCMgr()->Find(targetID);
//						CLTAutoPtr<CCharacter> apPC2(pTarget);
//						if(pTarget)
//						{
//							fn(this,pPC,pTarget);
//						}
//					}
//				}
//				else				// MOB
//				{
//					pTarget = GetPCMgr()->Find(targetID);
//					CLTAutoPtr<CCharacter> apPC2(pTarget);
//					if(pTarget)
//					{
//						fn(this,pPC,pTarget);
//					}
//				}
//			}
//			vObjects.clear();
//		}
//	}
//}

bool g_fnBattle(CPCMain* /*pMain*/,CCharacter* /*pPC*/,CCharacter* /*pTarget*/)
{
	//if(pMain && pPC && pTarget)
	//	return pMain->Attack(pPC,pTarget,0,0,ATK_HEAVY);
	return false;
}

//// 현재 자신의 주위 캐릭터에 대한 범위 공격
//bool CPCMain::AttackRange(CCharacter* pPC)
//{
//	if(!pPC /*|| pPC->Attackable()*/) return false;
//
//	// 주위 캐릭터 검색후 처리
//	FindTargetAndDoSomething(pPC,(FN_CALLBACK)g_fnBattle);
//
//	return true;
//}

// 게임 시작 시점
void CPCMain::EnterGameWorld(CPC* /*pPC*/)
{

}

void CPCMain::LeaveGameWorld(CPC* pPC, UINT32 uiSessionID, bool bReturnPacket/* = true*/)
{
	// 2007.11.27 dhpark PVP서버에서 종료시 PVP인던의 상태정보 제거(로그인상태여도 제거해야함)
	if(PEERTYPE_SERVER_PS == g_iServerType)
	{
		CPVPIndun* pPVPIndun = GetPVPIndunMgr()->Find(pPC->GetIndunID());
		if(pPVPIndun) 
		{
			pPVPIndun->DelReserveMember(pPC->GetCharID());
			pPVPIndun->DelStatus(pPC->GetCharID());
		}
	}

	if(!pPC->CheckDoing(DOING_LOGIN)) // 게임진입완료후 정상 플레이 상태
	{
		// ----------------------------------------------------------------------------------
		//  Team
		// 2005.11.16 dhpark 팀에 속해있었으면 로그아웃시 팀탈퇴처리
		// 2006.03.09 dhpark 팀원중 유령으로 존재하는 팀원이 생겨서 CharID가 없어도 팀탈퇴를 수행하게 변경합니다.
#ifdef __ADD_WORLDTEAM
		// 2007.07.13 dhpark 팀원이 나갈때 팀정보를 검사하여 채널에 존재하는 팀원이 1명도 없으면 삭제합니다.
		if(0 < pPC->GetTeamID()) 
		{
			CheckDeleteTeam(pPC);
		}
#else
		// 2007.06.27 dhpark 종료시 탈퇴처리는 MS에서 하도록 변경합니다.(팀월드화)
		if(0 < pPC->GetTeamID()) 
		{
			Proc_TEAM_CS_SECEDE(pPC);
		}
#endif
#ifdef _ADD_WEDDING
		//팀 탈퇴시 효과 지우기

		if(pPC->GetWedding()->GetStatus() != WEDDING_STATUS_NONE)
		{
			CPC* pPartPC = GetPCMgr()->FindByCharID(pPC->GetWedding()->GetPartCharID());
			CLTAutoPtr<CPC> apPartPC(pPartPC);
			if(pPartPC)
			{
				CTeam* pActTeam = GetTeamMgr()->Find(pPC->GetTeamID());
				if(pActTeam) 
				{
					if(pActTeam->FindMember(pPC->GetWedding()->GetPartCharID()))
					{
						pPC->OffWeddingEffect();
						pPartPC->OffWeddingEffect();
					}
				}
			}

			CPCMain::SendPacket_WEDDING_SD_UPDATE_LP(pPC);
			//CPCMain::SendPacket_WEDDING_SD_LEVELUP(pPC);

			//mijin 결혼식일때 나가면 채널의 결혼식 셋팅을 해제한다
			if(pPC->CheckDoing(DOING_WEDDING))
			{
				 //if(GetWeddingManager()->GetWeddingStep() == WEDDING_STEP_CHAT)
				 //{
					GetWeddingManager()->SetWedding(false);

					if(pPartPC)
					{
						if(pPC->GetWedding()->GetChat())
							pPartPC->GetWedding()->SetChat(true);

						CPCMain::Proc_WEDDING_SC_WEDDING_CANCEL(pPartPC);
						CPCMain::SendPacket_WEDDING_SC_WEDDING_CANCEL(pPartPC);
					}
				 //}
				 //else if(GetWeddingManager()->GetWeddingStep() > WEDDING_STEP_CHAT)
				 //{
					//if(!pPartPC)
					//{//둘다 로그오프일경우
					//	GetWeddingManager()->SetWedding(false);
					//}
				 //}
			}

		}
#endif
		// ----------------------------------------------------------------------------------
		// 해당 PC에게 WORLD_SC_LEAVE 전송
		CPacketComposer packet(WORLD_SC_LEAVE);
		if(bReturnPacket)
		{
			packet << (RESULTCODE)LT_NO_ERROR;

			// Deleted by hoshim at 2005/11/27 : 이전에 이미 SocketContext == NULL
			//SENDPACKET2(pPC,packet);
		}

		//// 주위 PC들에 OUTOFSIGHT 전송 --> OnDisconnect 내로 옮김.. 2007.08.13
		//if(MakePacket2(pPC,NAV_SC_OUTOFSIGHT,packet))
		//	SendPacketToAroundRegions(pPC,packet,pPC->GetID());

		// ----------------------------------------------------------------------------------
		// 캐쉬샵 관련한 행위를 하다가 말았는지 체크
		GetCashJobManager()->FreeCashJobByCharID(pPC->GetCharID());
	}

	if(PEERTYPE_SERVER_IDS == g_iServerType) // 인던서버인 경우
	{
		// 로그아웃시 인던에 있는 유저를 삭제합니다.
		CIndun* pIndun = GetIndunMgr()->Find(pPC->GetIndunID());
		if(pIndun)
		{
#ifdef __ADD_CHATROOM
			INDUNIN *pIndunIn = pIndun->GetIndunIn();
			if(pIndunIn)
			{
				if(pIndunIn->byType == INDUN_TYPE_CHATROOM)	// 이미 아웃 처리된 캐릭터일수도 있으나 강제 종료등의 경우를 위함.
				{
#ifdef __TEST_CASTING
					CChatRoomIndun *pChatRoomIndun = dynamic_cast<CChatRoomIndun*>(pIndun);
#else
					CChatRoomIndun *pChatRoomIndun = static_cast<CChatRoomIndun*>(pIndun);
#endif
					if(pChatRoomIndun)
					{
						if(pChatRoomIndun->FindRoomMember(pPC->GetCharID()))
						{
							CHATROOM_Out_Processing(pPC, 0, pIndun);
							/*CHATROOM_INFO *pChatRoomInfo = pChatRoomIndun->GetChatRoomInfo();
							if(pChatRoomInfo)
							{
								SendPacket_CHATROOM_GR_OUT(pPC, pIndun->GetID(), pChatRoomInfo->iCategory, 0);
							}*/
						}
					}
				}
			}
#endif

			pIndun->DelMember(pPC->GetCharID());
		}
	}

	if(PEERTYPE_SERVER_PS == g_iServerType) // PVP인던서버인 경우
	{
		// 로그아웃시 PVP인던에 있는 유저를 삭제합니다.
		CPVPIndun* pPVPIndun = GetPVPIndunMgr()->Find(pPC->GetIndunID());
		if(pPVPIndun)
		{
			pPVPIndun->DelMember(pPC->GetCharID());

			// 2007.11.27 dhpark PVP서버에서 나갈때 PVP종료상태가 아니면 탈영병버프부여
			if(PVP_STATUS_FINISH != pPVPIndun->GetStatus())
			{
				INT32 iEffectID = GET_GLOBAL_VALUE(LOGIC_VALUE_PVP_ESCAPE);
				if(0 != iEffectID)
				{
					int arrEffectList[1] = {0,};
					arrEffectList[0] = iEffectID;
					Effect(pPC, pPC, 1, arrEffectList, 0, 1);
				}
			}

			// 2007.12.21 dhpark PVP에서 나가는 유저는 HP,MP를 꽉채워줍니다.
			pPC->SetHP(pPC->GetMaxHP());
			pPC->SetSP(pPC->GetMaxSP());
		}
	}

	// ----------------------------------------------------------------------------------
	// Auction 캐싱 정보 초기화
	CPacketComposer AuctionPacket(AUCTION_GB_CACHE_CLEAR);
	AuctionPacket << pPC->GetCharID();
	g_Connector2BS.SendBufferEx(AuctionPacket.GetBuffer(),AuctionPacket.GetLength())  ;


	// ----------------------------------------------------------------------------------
	// DB 저장 ( 내부에서 로그인 상태검사)
	// PC Logout 처리( MServer 의 PC 삭제 지표임)
	//DebugPrint("CPCMain::LeaveGameWorld -- %d %s\n",pPC->GetID(), pPC->GetName());
	SaveLogoutInfo(pPC, uiSessionID);
}

#if 1
// 레벨업을 했을때 갱신되어야 하는 정보들을 날려줌.
void CPCMain::AddMoney(CPC *pPC, __int64 iMoney)
{
	
	if(pPC->AddMoney(iMoney))
	{
		//for testing
		//{
		//	TCHAR szBuf[100];
		//	_stprintf(szBuf,"Ely [%d]를 획득했습니다",iMoney);
		//	Chatting(pPC,SCOPE_CHANNEL,0,szBuf,(int)_tcslen(szBuf)+1,"",0);
		//}

		// money 획득 동기화
		STATUS_CHANGE_EX tStatPack = {STATUS_EX_ELY,pPC->GetMoney()};
		SendUpdateStatEx(pPC,1,&tStatPack);
	}
}

//20080312 mijin 캐쉬동기화
void CPCMain::AddOz(CPC *pPC, int iCash)
{
	pPC->SetOz(iCash);

	STATUS_CHANGE tStat = {STATUS_CASH,		pPC->GetCash()};
	SendUpdateStat (pPC, 1, &tStat,false);
}

void CPCMain::AddMile(CPC *pPC, int iMile)
{
	pPC->SetMile(iMile);

	STATUS_CHANGE tStat = {STATUS_MILE,		pPC->GetMile()};
	SendUpdateStat (pPC, 1, &tStat,false);
}

void CPCMain::AddCash(CPC *pPC, int iCash, int iMile)
{
	pPC->SetCash(iCash, iMile);

	//캐쉬 동기화
	STATUS_CHANGE tStat[2] = {
		{STATUS_CASH,		pPC->GetCash()},
		{STATUS_MILE,		pPC->GetMile()},
	};
	SendUpdateStat (pPC, 2, tStat,false);
}


// 레벨업을 했을때 갱신되어야 하는 정보들을 날려줌.
void CPCMain::AddExp(CPC *pPC, EXP iExp)
{
	// 2006.02.21 dhpark 경험치 패널티가 필요해서 죽은상태검사를 로직에서 하기로 경정되어서 주석처리합니다.
	// 2006.01.02 dhpark 죽은상태에서는 경험치를 받지 못하게 처리합니다.
	//if(pPC->IsDead()) return;

	PC_STAT tBaseStat;
	if(pPC->AddExp(iExp))
	{
		// 경험치 획득 동기화
		STATUS_CHANGE_EX tStatPack = {STATUS_EX_EXP,pPC->GetCurrExp()};
		SendUpdateStatEx(pPC,1,&tStatPack);

		// 렙다상황있을수 없음
		if(pPC->GetCurrExp() < pPC->GetBaseExp()) return ;

		// case level Up 
		bool bLevelUpDown = false;
		while(pPC->GetCurrExp() >= pPC->GetNextExp())//레벨업 체크 
		{
			if(pPC->LevelUp())
			{
				bLevelUpDown = true;
			}
		}


		// 변화가 있을때 한번만 반영하자.
		if(bLevelUpDown)
		{
			pPC->SetBasicValue(ABILITY_REQ_LV, pPC->GetLevel());
			if(GetLevelUpMgr()->GetData(pPC->GetLevel(),pPC->GetClass(), tBaseStat))
			{
				// 능력치
				if(pPC->RefreshLevelStat(tBaseStat))
				{
					SendLevelUp(pPC); // 렙벨업에 의한 스탯 수정사항 동기화	
				}

				// Effect
				Effect(pPC,pPC,2,tBaseStat.aryEffectID, 1, 1);
			}

			// 2005.09.30 dhpark PC정보의 실시간 저장
			// 레벨업/다운시에 경험치, 레벨, 스킬포인트롤 저장합니다.
			SendPacket_PCSTATUS_SD_LEVELUPDOWN(pPC, pPC->GetCurrExp(), pPC->GetLevel(), pPC->GetSkillPoint()); // Send To DB

			// 2005.11.16 dhpark 팀에 속해있으면 레벨업시 팀원들에게 자신의 정보를 송신합니다.
			if(0 < pPC->GetTeamID()) UpdateMemberForTeam(pPC);


			// appended by hoshim at 2006/05/15
			// 캐릭터 LevelUP시마다 dbAccount::CharInfo 내용 갱신
			SendPacket_PCSTATUS_SD_CHARINFO_LEVELUP(g_WorldID,pPC->GetName(), pPC->GetClass(), pPC->GetLevel(),pPC->GetMoney(),pPC->GetStorageMoney(),pPC->GetCurrExp(), pPC->GetPVPStat());

			// 유저의 레벨업 정보 로그
			CPCMain::Log_Char_Etc(pPC,COSPPacket4Log::LOG_CHAR_ETC::LEVELUP,NULL,0);

			// 캐릭터 레벨 정보를 MS에 즉시 반영
			if(pPC)
			{
				pPC->UpdateUserInfo();

				CPacketComposer packet(USER_GM_UPDATE_LEVELUP);
				packet << pPC->GetUserID();
				packet.PushBack(pPC->GetUser(), sizeof(ONLINE_USER_INFO));
				g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());

#ifdef __ADD_CHATROOM		// 2008.04.15 Hoony		(대화방 서버에 캐릭터의 레벨 정보 갱신)
				SendPacket_CHATROOM_GR_PCINFO_MODIFY(pPC);
#endif
			}
		}
	}
}

void CPCMain::SendLevelUp(CPC *pPC)
{
	if(!pPC) return;

	const UINT8 iNumOfLevelUpChange = 18;

	STATUS_CHANGE tStatPack[iNumOfLevelUpChange]=
	{
		{STATUS_LV, pPC->GetLevel()},
		{STATUS_REQ_LV, pPC->GetCurrentValue(ABILITY_REQ_LV)},
		{STATUS_LUK_BASE, pPC->GetBasicValue(ABILITY_LUK)},
		{STATUS_ATK_BASE, pPC->GetBasicValue(ABILITY_ATK)},
		{STATUS_DEF_BASE, pPC->GetBasicValue(ABILITY_DEF)},
		{STATUS_ELE_BASE, pPC->GetBasicValue(ABILITY_ELE)},
		{STATUS_MHP_BASE, pPC->GetBasicValue(ABILITY_MHP)},
		{STATUS_MSP_BASE, pPC->GetBasicValue(ABILITY_MSP)},
		{STATUS_LUK, pPC->GetCurrentValue(ABILITY_LUK)},
		{STATUS_ATK, pPC->GetCurrentValue(ABILITY_ATK)},
		{STATUS_DEF, pPC->GetCurrentValue(ABILITY_DEF)},
		{STATUS_ELE, pPC->GetCurrentValue(ABILITY_ELE)},
		{STATUS_MHP, pPC->GetCurrentValue(ABILITY_MHP)},
		{STATUS_MSP, pPC->GetCurrentValue(ABILITY_MSP)},
		{STATUS_SKILL_POINT, pPC->GetSkillPoint()},
		{STATUS_HP, pPC->GetHP()},
		{STATUS_SP, pPC->GetSP()},
		{STATUS_AMOR, pPC->GetCurrentValue(ABILITY_AMOR)},
	};

	//pPC->MakeStatusPack(tStatPack);


	CPacketComposer packet(STAT_SC_LEVEL_UP);
	packet << pPC->GetGUID();
	packet << pPC->GetBaseExp();
	packet << pPC->GetNextExp();
	packet << iNumOfLevelUpChange;
	packet.PushBack(&tStatPack, sizeof(STATUS_CHANGE)*iNumOfLevelUpChange);

	SENDPACKET2(pPC,packet);	

#define NUM_LVUPPACK	5

	// BroadCasting 할 데이타 구성
	STATUS_CHANGE tLvUpPack[NUM_LVUPPACK]={
		{STATUS_LV, pPC->GetLevel()},
		{STATUS_HP, pPC->GetHP()},
		{STATUS_MHP, pPC->GetMaxHP()},
		{STATUS_SP, pPC->GetSP()},
		{STATUS_MSP, pPC->GetMaxSP()}
	};

	CPacketComposer packet2(STAT_SC_LEVEL_UP);
	packet2 << pPC->GetGUID();
	packet2 << pPC->GetBaseExp();
	packet2 << pPC->GetNextExp();
	packet2 << (UINT8)NUM_LVUPPACK;
	packet2.PushBack(&tLvUpPack, sizeof(STATUS_CHANGE)*NUM_LVUPPACK);
	SendPacketToAroundRegions(pPC,packet2,pPC->GetID());	
}



void CPCMain::SendRefreshStat(CCharacter *pPC)
{
	if(!pPC) return;

	if(!pPC->IsPC())  return;

	STATUS_INFO statusInfo ={0,};
	pPC->GetCharStatInfo(&statusInfo); // rowid

	CPacketComposer packet(CHAR_SC_STATUSINFO);
	packet.PushBack(pPC->GetGUID()); // rowid
	packet.PushBack(&statusInfo,sizeof(statusInfo));
	SENDPACKET2(pPC,packet);
}

void CPCMain::SendMovingStat(CCharacter *pChar)
{
	if(!pChar) return;

	MOVING_STATUS statusInfo ={0,};
	pChar->GetMovingInfo(statusInfo);
	
	CPacketComposer packet(CHAR_SC_MOVING_STATUS_INFO);
	packet.PushBack(pChar->GetGUID()); // rowid
	packet.PushBack(&statusInfo,sizeof(statusInfo));
	SENDPACKET2(pChar,packet);
}


// status type 에 해당 하는 패킷 pc,mon,npc의 스탯 
void CPCMain::SendUpdateStat (CCharacter *pChar, UINT8 iNumOfStatInfo, STATUS_CHANGE tChangeInfo[], bool bBroadCasting )
{
	if(!pChar) return;

	CPacketComposer packet(STAT_SC_CHANGE);
	packet << pChar->GetGUID();
	packet << iNumOfStatInfo;

	for(UINT8 i= 0 ; iNumOfStatInfo > i ; ++i)
	{
		packet << tChangeInfo[i].eType;
		packet << tChangeInfo[i].uiValue;
	}

	if(bBroadCasting)
	{
		SendPacketToAroundRegions(pChar,packet/*, pChar->GetID()*/);	
	}
	else
	{
		// pc 인경우만 해당.
		SENDPACKET2(pChar,packet);	
	}
}

// 경험치및 돈등의 8byte 단위의 갱신 패킷 
void CPCMain::SendUpdateStatEx (CCharacter *pChar, UINT8 iNumOfStatInfo, STATUS_CHANGE_EX tChangeInfo[], bool bBroadCasting )		// 경험치획득 : only pc
{
	if(!pChar) return;

	CPacketComposer packet(STAT_SC_CHANGE_EX);
	packet << pChar->GetGUID();
	packet << iNumOfStatInfo;

	for(UINT8 i= 0 ; iNumOfStatInfo > i ; ++i)
	{
		packet << tChangeInfo[i].eType;
		packet << tChangeInfo[i].uiValue;
	}

	if(bBroadCasting)
	{
		SendPacketToAroundRegions(pChar,packet,pChar->GetID());	
	}
	else
	{
		// pc 인경우만 해당.
		SENDPACKET2(pChar,packet)	;
	}
}

/************************************************************************/
/* iHP : 증가/감소량을 넣는다.                                            */
/******************F******************************************************/

void CPCMain::AddHP(CCharacter *pChar, int iHPOffset) 
{
	if(pChar && pChar->AddHP(iHPOffset))
	{
		// 피 동기화
		STATUS_CHANGE tStat = {STATUS_HP,pChar->GetHP()};
		SendUpdateStat (pChar, 1, &tStat,true);
	}
}
void CPCMain::AddSP(CCharacter *pChar, int iHPOffset) 
{
	if(pChar && pChar->AddSP(iHPOffset))
	{
		
		STATUS_CHANGE tStat = {STATUS_SP,pChar->GetSP()};
		SendUpdateStat (pChar, 1, &tStat,true);
	}
}

// 부활시 캐릭터 스탯 회복 : HP = MaxHP/2 , SP = MaxSP/2
void CPCMain::UpdateStatWhenRevival(CPC* pChar, bool bPenalty)
{
	if(!pChar || !pChar->IsPC()) return ;

	int iFameOffSet = 0;
	__int64 iElyOffSet = 0;

	if(bPenalty)
	{
		// 10 렙이상 패널티 받는 맵 만 패털티가 있음
		CSynchMap* pSynchMap = GetSynchManager()->GetSynchMap(pChar->GetStageID(),pChar->GetMapGroupID(), pChar->GetIndunID());
		if(pChar->GetLevel() <= 10 || ( pSynchMap && (!pSynchMap->IsMapGroupType(GROUP_TYPE_EXP))))
		{
			bPenalty = false;
		}

		if(bPenalty)
		{
			CPC *pPC = (CPC *)pChar;
			// 레벨당 경험치
			EXP iLvExp = pPC->GetNextExp() - pPC->GetBaseExp();

			// 레벨당 경험치의 1%
			EXP iExp2 = static_cast<EXP>(iLvExp * GET_GLOBAL_VALUE(LOGIC_VALUE_DEATH_PENALTY_EXP) * 0.01);		

			// 최종 가감해야할 경험치
			EXP iAddtionExp = iExp2;

			if(pPC->GetCurrExp() < (pPC->GetBaseExp() + iExp2))
			{
				iAddtionExp = pPC->GetCurrExp() - pPC->GetBaseExp();
			}

			AddExp(pPC,-iAddtionExp);

			// Ely
			iElyOffSet = static_cast<__int64>(pChar->GetMoney()*GET_GLOBAL_VALUE(LOGIC_VALUE_DEATH_PENALTY_ELY)*0.01);
			if(pChar->GetMoney() <iElyOffSet) iElyOffSet = pChar->GetMoney();
			if(pChar->GetMoney() && iElyOffSet )
			{
				pChar->AddMoney(-iElyOffSet);
				STATUS_CHANGE_EX tStatPack = {STATUS_EX_ELY,pChar->GetMoney()};
				SendUpdateStatEx(pChar,1,&tStatPack);
			}


			// Fame 
			iFameOffSet = static_cast<int>(pChar->GetBasicFame()*GET_GLOBAL_VALUE(LOGIC_VALUE_DEATH_PENALTY_FAME)*0.01);
			if(pChar->GetBasicFame() < iFameOffSet) iFameOffSet = pChar->GetBasicFame();
			pChar->AddBasicFame(-iFameOffSet);
			SendPacket_PCSTATUS_SD_FAME((CPC*)pChar, static_cast<short>(pChar->GetBasicFame()));

		}
	}

	// hp/sp/fame
	int iHP = pChar->GetMaxHP()/2;
	int iSP = 0;
	
	pChar->SetHP(iHP);
	pChar->SetSP(iSP);

	// 클라이언트 패킷 동기화
	STATUS_CHANGE tStat[4] = {
		{STATUS_HP,			pChar->GetHP()},
		{STATUS_SP,			pChar->GetSP()},
		{STATUS_FAME_BASE,	pChar->GetBasicFame()},
		{STATUS_FAME,		pChar->GetFame()},
	};
	SendUpdateStat (pChar, 4, tStat,true);
}

bool CPCMain::OnLoot(CMonster *pMob)
{
	if(!pMob) return false;
	CLoot *pLootInfo  = pMob->GetLootInfo();
	if(!pLootInfo) return false;

	EXP MonsterExp		= pLootInfo->GetExp();			// 그몬스터가 주어야할 기본경험치.
	INT64 iMonsterMoney	= pLootInfo->GetLootingMoney();	// 그몬스터가 주는 기본 돈의 양. 

	// 경험치 나누기. 적리스트를 돌면서 데미지에 따른 경험치를 줍니다.
	STL_EnemyList* pEnemyList = pMob->GetEnemyHandler()->GetEnemyList();
	for(STL_EnemyList_i it = pEnemyList->begin(); it != pEnemyList->end(); ++it)
	{
		CPC* pPC = GetPCMgr()->Find(GetGUID2InstanceID(((*it).second).ObjectGUID));
		CLTAutoPtr<CPC> apPC(pPC);
		if(!pPC) continue;

		CTeam* pTeam = GetTeamMgr()->Find(pPC->GetTeamID());
		if(!pTeam) // 팀원이 아닐경우
		{
			EXP Exp = CalcLootExp(pPC, pMob, pMob->GetLevel(), pPC->GetLevel(), 1, pPC->GetLevel(), ((*it).second).iDamage, pMob->GetMaxHP(), MonsterExp, pPC->GetLevel());
			// 2006.02.21 dhpark 경험치 패널티가 필요해서 죽은상태검사를 로직에서 하기로 경정되어서 추가합니다.
			if(!pPC->IsDead())
			{
				AddExp(pPC, Exp);
				AddItemExp(pPC, Exp);
			}
		}
		else // 팀원일 경우
		{
			// 유효한 팀원을 선별합니다.
			VALID_MEMBER stValid_Member = {0,};
			GetValidMembers(pPC, pTeam, &stValid_Member);

			// 유효한 팀원들에게 경험치를 분배합니다.
			for(int i=0; i<stValid_Member.iCnt; i++)
			{
				CPC* pTeamPC = GetPCMgr()->FindByCharID(stValid_Member.arrCharID[i]);
				CLTAutoPtr<CPC> apTeamPC(pTeamPC);
				if(!pTeamPC) continue;
				
				EXP Exp = CalcLootExp(pTeamPC, pMob, pMob->GetLevel(), pTeamPC->GetLevel(), stValid_Member.iCnt, stValid_Member.iTeamLv, ((*it).second).iDamage, pMob->GetMaxHP(), MonsterExp, stValid_Member.iMaxLv);
				Exp = Exp * pTeamPC->GetFetigue() * 0.01;
				// 2006.02.21 dhpark 경험치 패널티가 필요해서 죽은상태검사를 로직에서 하기로 경정되어서 추가합니다.
				if(!pTeamPC->IsDead())
				{
					AddExp(pTeamPC, Exp);
					AddItemExp(pTeamPC, Exp);
#ifdef _ADD_WEDDING
					//애정도관련
					//같은채널에서만 lp가 올라간다
					CPC* pPartPC = GetPCMgr()->FindByCharID(pTeamPC->GetWedding()->GetPartCharID());
					CLTAutoPtr<CPC> apPartPC(pPartPC);
					if(pPartPC)
					{
						if(pTeam->FindMember(pTeamPC->GetWedding()->GetPartCharID()))
						{//결혼(교제)상대자가 같은 파티에 있을경우

							if(MonsterExp > 0)
							{
								int iExpRatio = Exp * 100 / MonsterExp;
								int iLP = GetWeddingLevel()->GetLPoint(iExpRatio);

								AddLovePoint(pTeamPC, iLP);
								AddLovePoint(pPartPC, iLP);
							}

						}
					}
#endif
				}
			}
		}
	}
	
	// 돈 / 아이템 나누기 / 미션완료 적용
	GU_ID HeroGUID = pMob->GetEnemyHandler()->GetHero();	// 기여도가 가장 큰 PC를 가져옵니다.
	CPC* pHeroPC = GetPCMgr()->Find(GetGUID2InstanceID(HeroGUID));
	CLTAutoPtr<CPC> apHeroPC(pHeroPC);
	if(!pHeroPC) return false;

	// 2007.07.04 dhpark 인던미션추가
	ApplyIndunMission(pHeroPC, INDUNMISSION_TYPE_MOBCNT, pMob->GetClassID());

	VALID_MEMBER stValid_Member = {0,};
	CTeam* pTeam = GetTeamMgr()->Find(pHeroPC->GetTeamID());
	if(!pTeam) // 팀원이 아닐경우
	{
		// 돈관련
		INT64 iMoney = CalcLootMoney(pHeroPC, pMob, pMob->GetLevel(), pHeroPC->GetLevel(), 1, iMonsterMoney);
		AddMoney(pHeroPC, iMoney);

		// 미션관련
		MISSION* pMission = pHeroPC->GetMissionList()->Find(MISSION_TYPE_MONSTER, pMob->GetClassID());
		if(pMission)
		{
			if(pMission->iFinishValue > pMission->iCurValue)
			{
				pMission->iCurValue++;
				SendPacket_MISSION_SD_UPDATE(pHeroPC, pMission);	// Send To DB
				SendPacket_MISSION_SC_UPDATE(pHeroPC, pMission);	// Send To Client
			}
		}

		// 퀘스트드랍아이템
		pMob->MakeQuestLootingBag(pHeroPC);
	}
	else // 팀원일 경우
	{
		// 유효한 팀원을 선별합니다.
		GetValidMembers(pHeroPC, pTeam, &stValid_Member);

		// 돈 / 미션 관련
		for(int i=0; i<stValid_Member.iCnt; i++)
		{
			CPC* pTeamPC = GetPCMgr()->FindByCharID(stValid_Member.arrCharID[i]);
			CLTAutoPtr<CPC> apPC(pTeamPC);
			if(!pTeamPC) continue;

			// 돈관련
			INT64 iMoney = CalcLootMoney(pTeamPC, pMob, pMob->GetLevel(), pTeamPC->GetLevel(), stValid_Member.iCnt, iMonsterMoney);
			iMoney = iMoney * pTeamPC->GetFetigue() * 0.01;
			AddMoney(pTeamPC, iMoney);

			// 미션관련
			MISSION* pMission = pTeamPC->GetMissionList()->Find(MISSION_TYPE_MONSTER, pMob->GetClassID());
			if(pMission)
			{
				if(pMission->iFinishValue > pMission->iCurValue)
				{
					pMission->iCurValue++;
					SendPacket_MISSION_SD_UPDATE(pTeamPC, pMission);	// Send To DB
					SendPacket_MISSION_SC_UPDATE(pTeamPC, pMission);	// Send To Client
				}
			}

			// 퀘스트드랍아이템
			pMob->MakeQuestLootingBag(pTeamPC);
		}
	}

	// 2008.03.20 dhpark 전역이벤트추가에 따른 공식변경. PC의 추가율 + 전역이벤트값
	CLootingBag *pLootingBag = pMob->MakeLootingBag(pHeroPC->GetCurrentValue(ABILITY_LOOTING_ITEM) + GetGlobalEventApplyMgr()->GetItemDropRate(), pHeroPC->GetFetigue(),pHeroPC->GetCurrentValue(ABILITY_LOOTING_RARE) + GetGlobalEventApplyMgr()->GetItemRareRate());
	CLTAutoPtr<CLootingBag> apBag(pLootingBag);
	if(pLootingBag) // 루팅백이 생겼으니 루터를 결정합니다.
	{
		pLootingBag->SetPublic(false);
		// 쇱꿴寧苟角뤠角홍애관륵
		if (GetMapManager()->GetItemPublicFlag(pLootingBag->GetStageID(), pLootingBag->GetMapGroupID()))
		{
			// 무묾돛야
			pLootingBag->SetPublic(true);
		}
		

		// 루터결정
		CHARID arrCharID[TEAM_MAX_MEMBER] = {0,};
		if(!pTeam) // 팀원이 아닐경우
		{
			arrCharID[0] = pHeroPC->GetCharID();
		}
		else
		{
			// 팀의 루팅룰에 따라 아이템오너를 결정합니다.
			GetLootItemOwner(pTeam, &stValid_Member, arrCharID);
		}

		// 루팅백에 루터설정
		GU_ID arrOwnerGUID[TEAM_MAX_MEMBER] = {0,};
		for(int i=0; i<TEAM_MAX_MEMBER; i++)
		{
			arrOwnerGUID[i] = GetGlobalID(CLASS_ID_AVATAR, arrCharID[i]);
		}
		pLootingBag->SetOwner(arrOwnerGUID);

		// 루팅백을 맵에 뿌림
		pLootingBag->EnterMap(pLootingBag->GetStageID(),pLootingBag->GetMapGroupID(),(UINT)pLootingBag->GetPosX(),(UINT)pLootingBag->GetPosY(), pLootingBag->GetIndunID());
	}

	return true;
}

// 5) 가드율
int CPCMain::GetGuard(CCharacter *pDefenser)
{
	int iGuardPer = pDefenser->GetGuard();
	
	if(iGuardPer < 1 ) iGuardPer = 0;
	if(iGuardPer > 90 ) iGuardPer = 90;
	return iGuardPer;
}

// 물리 공격 및 마법 공격 관련된 공격
int CPCMain::OnAttack(CCharacter *pAttacker, CCharacter *pDefenser, CEffectInfo *pInfo, int iEffectLv, int iTargetCount, bool& bCritical)
{
	if(!pAttacker || !pDefenser) return 0;

	int iDamage = 0;
	int iMode  = 0;


	// 물리공격
	if(pInfo->m_EffectType == EFFECT_TYPE_AP)
	{
		iDamage = GetPhysicalAttackDamage(pAttacker, pDefenser,pInfo, iEffectLv, iTargetCount, iMode);			// HPoffset == iDamage
	}
	else // 마법 공격
	{
		// 수정 요망
		iDamage = GetMagicalAttackDamage(pAttacker, pDefenser,pInfo, iEffectLv, iTargetCount, iMode);			// HPoffset == iDamage
	}

	UINT8 iHitCount = 0;

	if(iDamage > 0 )
	{
		iHitCount = pAttacker->SetHitCount();
	}
	CPacketComposer packet(BATTLE_SC_ATTACKED);
	packet << (RESULTCODE)LT_NO_ERROR;
	packet << pDefenser->GetGUID();
	packet << iDamage;
	packet << iMode;
	packet << pInfo->m_EffectSubType;
	packet << pAttacker->GetGUID();
	packet << iHitCount;

	SendPacketToAroundRegions(pAttacker,packet);

	if(iMode == 1 ) bCritical = true;
	return iDamage;
}


int CPCMain::OnAttacked(CCharacter *pAttacker, CCharacter *pDefenser, CEffectInfo *pInfo, int iDamage, int iBeAttackedType, const bool& /*bCritical*/)
{
	if(iDamage <= MAX_DAMAGE) pDefenser->SetAccmulateDemage(0);

	// 방어자가 몹인 경우
	if(!pDefenser->IsPC())
	{
		int iTempDamage = iDamage;
		if(iDamage > pDefenser->GetHP()) iTempDamage = pDefenser->GetHP();

#if 0
		//remove by zjp 2008-12-30
		// 2008.07.17 dhpark pAttacker가 PC와 몹인 경우를 구분하여 팀아이디를 설정합니다.
		if(pAttacker && pAttacker->IsPC())
		{
			if(pDefenser->GetEnemyHandler()->AddEnemy(pAttacker->GetGUID(), iTempDamage, ((CPC*)pAttacker)->GetTeamID())) // 최초이면 true
				pAttacker->SetCounter(MASK(BATTLE));
		}
		else // pAttacker에 대한 검사는 상위함수에서 처리합니다. ^^;
		{
			if(pDefenser->GetEnemyHandler()->AddEnemy(pAttacker->GetGUID(), iTempDamage, 0)) // 최초이면 true
				pAttacker->SetCounter(MASK(BATTLE));
		}
#else
		// add by zjp 2008-12-30 for _MOB_RECALL
		GU_ID iAttackerGuID = pAttacker->GetGUID();
		UINT32 iTeamID = 0;

		if(pAttacker->IsPC())
		{
			iTeamID = ((CPC*)pAttacker)->GetTeamID();
		}
		else
		{
			if(((CMonster*)pAttacker)->GetOwnerID())
			 iAttackerGuID = GetGlobalID(((CMonster*)pAttacker)->GetOwnerClassID(), ((CMonster*)pAttacker)->GetOwnerID());
		}

		if(pDefenser->GetEnemyHandler()->AddEnemy(iAttackerGuID, iTempDamage, iTeamID)) // 최초이면 true
			pAttacker->SetCounter(MASK(BATTLE));
#endif
	}

	AddHP(pDefenser, -iDamage);

	// KnockBackInfo에 대한 초기화는 CaluDemageMotion()내에서 이루어짐.
	KNOCKBACK_INFO KnockBackInfo;

	// 2007.11.26 dhpark PVP서버인 경우 처리
	if(PEERTYPE_SERVER_PS == g_iServerType)
	{
		if(pAttacker && pAttacker->IsPC())
		{
			AddPVPDamage((CPC*)pAttacker, iDamage);
		}
	}

	if(pDefenser->CheckDead()) // 죽은경우
	{
		if( pDefenser->IsPC() )
		{
			CaluDemageMotion(pDefenser->GetMaxHP(), pAttacker, pInfo->m_iAttackType, pDefenser,1, KnockBackInfo);
			// 2007.11.26 dhpark PVP서버인 경우 처리
			if(PEERTYPE_SERVER_PS == g_iServerType)
			{
				if(pAttacker && pAttacker->IsPC())
				{
					AddPVPKillCnt((CPC*)pAttacker);
					AddPVPDeathCnt((CPC*)pDefenser);
				}
			}
		}
		else
			ZeroMemory(&KnockBackInfo, sizeof(KNOCKBACK_INFO));

		pDefenser->OnDead(KnockBackInfo);
	}
	else // 죽지않은 경우
	{
		UINT64 uiDemageAction;
		uiDemageAction = CaluDemageMotion(iDamage, pAttacker, pInfo->m_iAttackType, pDefenser, iBeAttackedType, KnockBackInfo);
		pDefenser->OnKnockBack(iDamage, uiDemageAction, KnockBackInfo);
	}

	return iDamage;
}

void CPCMain::SendQuickSlotInfo(CPC *pPC)
{

	if(!pPC->IsPC()) return ;

	CPacketComposer packet(CHAR_SC_QUICK_SLOT);

	MakeQuickSlotInfo(pPC, packet);
	SENDPACKET2(pPC, packet);

}

//	侊價츰警속 2008-8-20  랙箇GM榴檄
void CPCMain::SendGMStatus(CPC *pPC)
{
	if (pPC == NULL) return;
	if(!pPC->IsPC()) return ;
	CPacketComposer packet(CHAR_SC_GM_STATUS);

	int nPermission = pPC->GetPermission();
	GU_ID ObjectID	= pPC->GetGUID();
	packet << ObjectID;
    packet << nPermission;
	SENDPACKET2(pPC, packet);
}
void CPCMain::MakeQuickSlotInfo(CPC *pPC, CPacketComposer &packet)
{

	// DATA MAKE

	UINT8		iNumOfSlot = 0;
	QUICK_SLOT tQuickSlot[MAX_QUICK_SLOT] ={0,};
	for(int i = 0; i < MAX_QUICK_SLOT ; ++i)
	{
		if(pPC->GetQuickSlotInfo().GetSlotData(i,tQuickSlot[iNumOfSlot].LinkedData))
		{
			if(tQuickSlot[iNumOfSlot].LinkedData.iFlag != QUIKC_LINK_FLAG_INVALID)
			{
				tQuickSlot[iNumOfSlot].iSlotIndex = i;
				++iNumOfSlot;

			}
		}
	}

	packet << pPC->GetGUID();
	packet << iNumOfSlot;
	packet.PushBack(tQuickSlot, sizeof(QUICK_SLOT)*iNumOfSlot);
}

bool CPCMain::ExtendedContainer(CPC *pPC, CONTAINER_TYPE ContainerType, int  iOptionalSlotCnt)
{
	if(!pPC) return false;
	
	CContainer *pContainer = pPC->GetContainer(ContainerType);

	if(!pContainer) return false;
	if(!iOptionalSlotCnt) return false ;

	if(!pContainer->ExtendSlot(iOptionalSlotCnt)) return false;

	if(pContainer->m_ContainerType == STORAGE)
		UpdateExtendCountForStorage(pPC);
	else
		UpdateExtendCountExceptionStorage(pPC);


	CONTAINER_SLOT_INFO tInfo ;
	pContainer->MakeInfo(tInfo);
		
	// 패킷 전송
	CPacketComposer packet(CHAR_SC_CONTAINER_INFOS);
	packet << pPC->GetGUID();
	packet << (UINT8) 1;
	packet.PushBack(&tInfo,sizeof(CONTAINER_SLOT_INFO));

	SENDPACKET2(pPC, packet);
	return true;
}

void CPCMain::SendExtendedContainer(CPC *pPC)
{
	if(!pPC) return;
	UINT8 iNumOfInfo = 0;
	CContainer *pContainer = NULL;
	
	CONTAINER_SLOT_INFO ContainerSlotInfo[CONTAINER_MAX] ;

	int ContainerType = INVENTORY_EQUIP;
	for( ;ContainerType < FIGURE_EQUIP ; ++ContainerType)
	{
		pContainer = pPC->GetContainer((CONTAINER_TYPE)ContainerType);

		if(!pContainer) return;
		
		if(pContainer->CheckExtendedFlag())
		{
			// 확장이 되었는지 여부를 체크. 총갯수 - 기본갯수 하서 == 0 이면 슬롯확장에 변화가 없는것으로 간주.
			if(pContainer->GetTotalSlot() - ContainerInfo[ContainerType].iSlotCount > 0)
			{
				ContainerSlotInfo[iNumOfInfo].ContainerType = (CONTAINER_TYPE)ContainerType;
				ContainerSlotInfo[iNumOfInfo].iContainerSlot = pContainer->GetTotalSlot();;
				ContainerSlotInfo[iNumOfInfo].iOptionalSlot = (pContainer->GetTotalSlot() - ContainerInfo[ContainerType].iSlotCount);

				iNumOfInfo ++;
			}
		}

	}

	// 창고
	ContainerType = STORAGE;
	pContainer = pPC->GetContainer((CONTAINER_TYPE)ContainerType);
	if(!pContainer) return;
	if(pContainer->CheckExtendedFlag())
	{
		if(pContainer->GetTotalSlot() - ContainerInfo[STORAGE].iSlotCount > 0)
		{
			ContainerSlotInfo[iNumOfInfo].ContainerType = STORAGE;
			ContainerSlotInfo[iNumOfInfo].iContainerSlot = pContainer->GetTotalSlot();;
			ContainerSlotInfo[iNumOfInfo].iOptionalSlot = (pContainer->GetTotalSlot() - ContainerInfo[ContainerType].iSlotCount);

			iNumOfInfo ++;
		}
	}


	if(iNumOfInfo > 0)
	{
		// 패킷 전송
		CPacketComposer packet(CHAR_SC_CONTAINER_INFOS);
		packet << pPC->GetGUID();
		packet << (UINT8) iNumOfInfo;
		packet.PushBack(ContainerSlotInfo,sizeof(CONTAINER_SLOT_INFO)*iNumOfInfo);

		SENDPACKET2(pPC, packet);

	}

}


#endif


//
// 창고를 제외한 컨테이너 확장 정보 디비 갱신시에 이용.
//
bool CPCMain::UpdateExtendCountForStorage(CPC *pPC)
{

	CONTAINER_SLOT_INFO tInfo = {CONTAINER_TYPE_INVALID,0,0};
	CContainer *pContainer = pPC->GetContainer(STORAGE);

	if(pContainer)
	{
		if(pContainer->CheckExtendedFlag()) // 확장 가능한 컨테이너인 경우.
		{
			pContainer->MakeInfo(tInfo);

			CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
			if(!pMsg) return false;

			pMsg->Init(PCSTATUS_SD_STORAGE_EXTEND);
			*pMsg << pPC->GetUserID();
			pMsg->PushBack(&tInfo, sizeof(CONTAINER_SLOT_INFO));

			if(!GetDBJobQueueEx()->AddDBJob(pMsg))
			{
				GetDBJobQueueEx()->Free(pMsg);
				return false;

			}

		}
	}

	return true;
	
}


bool CPCMain::UpdateExtendCountExceptionStorage(CPC *pPC)
{
	CONTAINER_SLOT_INFO tInfo[DB_MAX_EXTEND_CONTANER_INFO] = {CONTAINER_TYPE_INVALID, 0,0,};
	
	ZeroMemory(tInfo, sizeof(CONTAINER_SLOT_INFO)*DB_MAX_EXTEND_CONTANER_INFO);
	
	CContainer *pContainer = NULL;
	for(int i = 0; i < FIGURE_EQUIP; ++i)
	{
		pContainer = pPC->GetContainer((CONTAINER_TYPE)i);
		if(pContainer)
		{
			if(pContainer->CheckExtendedFlag()) // 확장 가능한 컨테이너인 경우.
			{
				if(pContainer->m_ContainerType != STORAGE )
				{
					pContainer->MakeInfo(tInfo[i]);
				}
			}
		}
	}

	//if(iNum> 0)
	//{
		CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(!pMsg) return false;

		pMsg->Init(PCSTATUS_SD_CONTAINER_EXTEND);
		*pMsg << pPC->GetCharID();
		pMsg->PushBack(tInfo, sizeof(CONTAINER_SLOT_INFO)*DB_MAX_EXTEND_CONTANER_INFO);

		if(!GetDBJobQueueEx()->AddDBJob(pMsg))
		{
			GetDBJobQueueEx()->Free(pMsg);
			return false;

		}
	//}
	return true;
}


bool CPCMain::Speedup(CPC *pPC, int xDelta, int yDelta) 
{
	if(!pPC)
	{
		return false;
	}

	STATUS_CMD tStatusCommand[2] = {0,};

	tStatusCommand[0].CommandID = COMMAND_RATIO_SPEED_X;
	tStatusCommand[0].Param.iValue[0] =	xDelta;
	tStatusCommand[1].CommandID = COMMAND_RATIO_SPEED_Y;
	tStatusCommand[1].Param.iValue[0] =	yDelta;

	return pPC->EffectStatus(tStatusCommand, 2);
}

extern	__int64	g_RunCounts;		// add by zjp 2008-08-25

// Buff 적용
bool CPCMain::ApplyBuff(CCharacter *pChar, int iEffectLv, int iNumOfEffect,EFFECT_DATA EffectData[])
{
	for(int i= 0; i <iNumOfEffect; ++i)
	{
		CEffectInfo *pInfo = GetEffectManager()->GetInfo(EffectData[i].iEffectID);

		if(pInfo)
		{
			if(pChar->GetEffectHandler().CheckBuff(pInfo->m_CheckBuff.iBuffID, pInfo->m_CheckBuff.iBuffLv + iEffectLv *  pInfo->m_CheckBuff.iBuffELv ))
			{
				// Remove Effect
				int iEffectID = pChar->GetEffectHandler().GetEffectIDByBuffID(pInfo->m_ApplyBuff.iBuffID);
				//RemoveEffectByEffectID(pChar, iEffectID);
				RemoveEffectByEffectID(pChar,1 ,&iEffectID);

				if(pInfo->m_ApplyBuff.iBuffID && EffectData[i].iEffectID)
				{
					CHAR_BUFF tCharBuff= {
						pInfo->m_ApplyBuff.iBuffID,	
							pInfo->m_ApplyBuff.iBuffLv + iEffectLv *  pInfo->m_ApplyBuff.iBuffELv,
							EffectData[i].iInstanceID,
							EffectData[i].iEffectID,	

					};
					// add by zjp 2008-08-25
					//if (pInfo->m_EffectID == 43005001)
					//{
					//	DebugPrint("(%I64u Add buff\r\n", g_RunCounts);
					//}
					pChar->GetEffectHandler().ApplyBuff(&tCharBuff);
				};

			}
		
		}
	}
	return true;
}

// Buff 체크 
bool CPCMain::CheckBuff(CCharacter *pChar, bool bBuffCheck, int iEffectLv, int iNumOfEffect,int iEffectID[])
{
	if(bBuffCheck)
	{
		for(int i= 0; i <iNumOfEffect; ++i)
		{
			CEffectInfo *pInfo = GetEffectManager()->GetInfo(iEffectID[i]);

			if(pInfo)
			{
				if(!pChar->GetEffectHandler().CheckBuff(pInfo->m_CheckBuff.iBuffID, pInfo->m_CheckBuff.iBuffLv + iEffectLv *  pInfo->m_CheckBuff.iBuffELv ))
					return false;

			}

		}
	}

	return true;
}

// 각종 이팩트와 패시브 스킬 발동
bool CPCMain::LoadChar(CPC *pPC)
{
	pPC->SetUpdateDBTime(GetTickCount() + UPDATE_DB_INTERVAL*1000);
	//if(ErrNoError != pPC->LoadComplete()) return false;

	// Login Event
#ifdef __USE_FESTIVAL
	OnLoginEvent(pPC);
#endif
	return true;
}

bool CPCMain::UpdateDB(CPC* pPC)
{
	pPC->SetUpdateDBTime(GetTickCount() + UPDATE_DB_INTERVAL*1000);
	SendPacket_PCSTATUS_SD_LEVELUPDOWN(pPC, pPC->GetCurrExp(), pPC->GetLevel(), pPC->GetSkillPoint());
	SendPacket_PCSTATUS_SD_MONEY(pPC, pPC->GetMoney());
	SaveEquipPetItemExp(pPC);
#ifdef _ADD_WEDDING
	SendPacket_WEDDING_SD_LEVELUP(pPC);
#endif
	return true;
}

void CPCMain::OnClearEnemy(CMonster* pMon)
{
	if(!pMon) return;

	STL_EnemyList* pEnemyList = pMon->GetEnemyHandler()->GetEnemyList();
	if(!pEnemyList->empty()) 
	{
		STL_EnemyList_i it = pEnemyList->begin();
		while(it != pEnemyList->end())
		{
			CPC* pTarget = GetPCMgr()->Find(GetGUID2InstanceID(((*it).second).ObjectGUID));
			CLTAutoPtr<CPC> apTarget(pTarget);
			if(!pTarget)
			{
				pEnemyList->erase(it++);
				continue;
			}
			pTarget->UnsetCounter(MASK(BATTLE));
			pEnemyList->erase(it++);
		}

	}

}

bool CPCMain::InitStatPoint(CPC *pPC)
{
	if(!pPC || !pPC->IsPC()) return false;
	if(pPC->GetLevel()<=1) return false;
	
	// 초기화
	DBDataPC tCharInfo={0,};
	int iError = GetCreateAvatarInfoManager()->GetCharInfo(pPC->GetClass(), pPC->GetGender(), &tCharInfo);

	if(iError==0)
	{
		pPC->SetBasicValue(ABILITY_ATK,tCharInfo.Stat[STAT_ATK]);
		pPC->SetLUKBasic((int)tCharInfo.Stat[STAT_LUK]);
		pPC->SetDEFBasic((int)tCharInfo.Stat[STAT_DEF]);
		pPC->SetELEBasic((int)tCharInfo.Stat[STAT_ELE]);
	}

	// 재분배
	short iStatPoint = GetLevelUpMgr()->GetAccStatPoint(pPC->GetLevel(), pPC->GetClass());
	pPC->SetStatPoint(iStatPoint);

	// Statlevel.ldt 에 1레벨레코드는 존재하지 않는다.

	SendRefreshStat(pPC);
	return true;
}
//void CPCMain::ClearEnemy(CMonster *pMon)
//{
//	if(!pMon) return;
//
//	pMon->GetEnemyHandler()->
//
//}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2006.11.14 dhpark 
// Note		: 장착된 아이템들을 검사하여 경험치를 줍니다. 현재는 펫만 적용합니다.
//			: *** 주의 -- 아이템에 대한 작업은 블록검사해야 하지만 PC경험치
//			: 획득에 의한 아이템경험치획득은 예외적으로 블록검사를 하지않고 
//			: 적용합니다. 현재 로직상 영향을 줄수없다고 판단되어 블록검사패스함.
//			: 새로운 로직구현시 영향을 받는지 고려해야할대상입니다.
///////////////////////////////////////////////////////////////////////////////
void CPCMain::AddItemExp(CPC *pPC, EXP iExp)
{
	for (int nIndex = PET_SLOT_EQUIP; nIndex < PET_SLOT_MAX; ++nIndex)
	{
		CItem* pItem = pPC->GetItem(FIGURE_PET, nIndex);
		if(!pItem) 
		{
			continue;
		}

		CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(pItem->GetItemID());
		if(!pItemInfo)
		{
			continue;
		}
		if (pItemInfo->m_uIsOldPet == 0)	//	일녘膠
		{
			if(0 >= iExp) continue;
			if(pItem->GetItemExp() >= pItemInfo->m_iMaxExp) continue;		// 최대경험치만큼 경험치를 가지고 있는지 검사

			if(0 < pItemInfo->m_iTimeType && 0 >= pItem->GetLifeTime()) continue; // 유효기간 검사

			EXP iAddExp = (pItemInfo->m_iLimitExp < iExp) ? pItemInfo->m_iLimitExp : iExp;	// 한계경험치를 넘으면 한계경험치까지로 제한

			if(pItem->GetItemExp() + iAddExp > pItemInfo->m_iMaxExp)	// 기존 경험치와 합해서 최대경험치를 넘으면 경험치를 줄여서 최대경험치에 맞춤
			{
				iAddExp = pItemInfo->m_iMaxExp - pItem->GetItemExp();
			}

			pItem->AddItemExp(iAddExp);

			// 2006.12.22 dhpark DB저장을 최소화하기 위하여 10분마다 한번씩 장착하고 있는 펫아이템의 경험치를 저장하고 
			//					 로그아웃시에 모든 펫아이템의 경험치를 저장하도록 변경합니다.
			// DB에 저장
			//SendPacket_ITEM_SD_ITEMEXP(pItem->GetItemNo(), pItem->GetItemExp());

			// 클라이언트에게 송신
			ITEM_EXP stItemExp;
			stItemExp.stSlotInfo.ContainerType = (CONTAINER_TYPE)pItem->GetPosContainer();
			stItemExp.stSlotInfo.SlotIndex = (SLOT_INDEX)pItem->GetPosSlot();
			stItemExp.iItemExp = pItem->GetItemExp();
			SendPacket_ITEM_SC_ITEMEXP(pPC, &stItemExp);
		}
		else		//	劤녘膠
		{
			ITEMNO itemNo = pItem->GetItemNo();
			CPet *pPet = pPC->GetPetManager().GetPet(itemNo);
			if (pPet == NULL)
			{
				continue;
			}			
			t_Pet_Attr petAttr = pPet->GetPetAttr();
			if (petAttr.m_ePetStatus != enum_pet_playing)	//	怜唐녘膠瞳踏狗榴檄苟꼽속쒔駱令
			{
				continue;
			}
			int nNeedExp = CPetLevelManager::Instance()->GetPetLevelUpgradeNeedExp(petAttr.m_nLevel);
			int nMaxExpToAdd = CPetLevelManager::Instance()->GetPetMaxExpToAdd(petAttr.m_nLevel);
			if (nMaxExpToAdd == 0)		//	녘膠綠쒔댐돕離댕된섬，꼇狼돤돕쒔駱 薨뗍?
			{
				continue;
			}
			if (nNeedExp == 0)
			{
				continue;
			}
			if (iExp > nMaxExpToAdd)
			{
				iExp = nMaxExpToAdd;
			}
	
			int nOldLevel = petAttr.m_nLevel;
			petAttr.m_nExp = petAttr.m_nExp + iExp;
			//	털뙤녘膠角꼇角矜狼 薨?
			pPet->SetPetAttr(petAttr);		

			while (petAttr.m_nExp > nNeedExp)
			{
				petAttr.m_nLevel = petAttr.m_nLevel + 1;
				petAttr.m_nExp = petAttr.m_nExp - nNeedExp;
				nNeedExp = CPetLevelManager::Instance()->GetPetLevelUpgradeNeedExp(petAttr.m_nLevel);
				if (nNeedExp == 0)
				{
					break;
				}
			}
			pPet->SetPetAttr(petAttr);

			//	괏닸녘膠돨斤口돕鑒앴욋
			CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
			if(!pMsg)
			{
				continue ;
			}
			pMsg->Init(ITEM_SD_PET_SET_LEVEL_EXP);
			*pMsg << itemNo;
			*pMsg << petAttr.m_nLevel;
			*pMsg << petAttr.m_nExp;
			if(!GetDBJobQueueEx()->AddDBJob(pMsg))
			{
				GetDBJobQueueEx()->Free(pMsg);
				//	尻뒵꼇냥묘
				continue ;
			}	

			//	흔벎 薨땃?桭轢壟褓㏏蠅Ⅳ琬呈筐Ц캇莪캅?
			if (nOldLevel != petAttr.m_nLevel)
			{
				CPacketComposer packetPetAttrToClient(PET_SC_PET_ATTR_CHANGE);
				packetPetAttrToClient << pPC->GetGUID();
				packetPetAttrToClient << (UINT8)petAttr.m_nSlotIndex;
				packetPetAttrToClient << petAttr.m_ItemNo;
				t_PetAttr_Info petAttrInfoToclient;
				memset(&petAttrInfoToclient, 0, sizeof(petAttrInfoToclient));
				petAttrInfoToclient.exp = petAttr.m_nExp;
				petAttrInfoToclient.hp  = petAttr.m_nHp;
				petAttrInfoToclient.lv	= petAttr.m_nLevel;
				petAttrInfoToclient.sp	= petAttr.m_nSp;
				petAttrInfoToclient.ssp	= petAttr.m_nSSp;
				memcpy(petAttrInfoToclient.szPetName, petAttr.m_szName, LEN_NAME);
				petAttrInfoToclient.uPetStatus = petAttr.m_ePetStatus;
				petAttrInfoToclient.uStayServerID = petAttr.m_nShopInServerID;
				packetPetAttrToClient.PushBack(&petAttrInfoToclient, sizeof(petAttrInfoToclient));

				CPCMain::BroadCastPacket(pPC, packetPetAttrToClient);				
			}
			else
			{
				//	怜랙箇못鯤소
				CPacketComposer packetPetAttrToClient(PET_SC_PET_ATTR_CHANGE);
				packetPetAttrToClient << pPC->GetGUID();
				packetPetAttrToClient << (UINT8)petAttr.m_nSlotIndex;
				packetPetAttrToClient << petAttr.m_ItemNo;
				t_PetAttr_Info petAttrInfoToclient;
				memset(&petAttrInfoToclient, 0, sizeof(petAttrInfoToclient));
				petAttrInfoToclient.exp = petAttr.m_nExp;
				petAttrInfoToclient.hp  = petAttr.m_nHp;
				petAttrInfoToclient.lv	= petAttr.m_nLevel;
				petAttrInfoToclient.sp	= petAttr.m_nSp;
				petAttrInfoToclient.ssp	= petAttr.m_nSSp;
				memcpy(petAttrInfoToclient.szPetName, petAttr.m_szName, LEN_NAME);
				petAttrInfoToclient.uPetStatus = petAttr.m_ePetStatus;
				petAttrInfoToclient.uStayServerID = petAttr.m_nShopInServerID;
				packetPetAttrToClient.PushBack(&petAttrInfoToclient, sizeof(petAttrInfoToclient));
				SENDPACKET2(pPC, packetPetAttrToClient);
			}
		}
	}
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2006.12.22 dhpark 
// Note		: 로그아웃시 유저의 모든 펫아이템의 경험치를 저장합니다.
///////////////////////////////////////////////////////////////////////////////
void CPCMain::SavePetItemExp(CPC *pPC)
{
	// 펫인벤의 모든 아이템
	CContainer* pContainer = pPC->GetContainer(INVENTORY_PET);
	if(pContainer)
	{
		for(UINT8 iSlot=SLOT_START_INDEX; iSlot<=pContainer->GetMaxSlot(); iSlot++)
		{
			CItem* pItem = pContainer->GetSlotItem(iSlot);
			if(pItem)
			{
				SendPacket_ITEM_SD_ITEMEXP(pItem->GetItemNo(), pItem->GetItemExp());
			}
		}
	}

	// 장착된 펫아이템
	pContainer = pPC->GetContainer(FIGURE_PET);
	if(pContainer)
	{
		for (UINT8 iSlot=SLOT_START_INDEX; iSlot<=pContainer->GetMaxSlot(); iSlot++)
		{
			CItem* pItem = pContainer->GetSlotItem(iSlot);
			if(pItem)
			{
				SendPacket_ITEM_SD_ITEMEXP(pItem->GetItemNo(), pItem->GetItemExp());
			}
		}
	}
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2006.12.22 dhpark 
// Note		: 10분마다 저장시 장착된 펫아이템의 경험치를 저장합니다.
///////////////////////////////////////////////////////////////////////////////
void CPCMain::SaveEquipPetItemExp(CPC *pPC)
{
	// 장착된 펫아이템
	CItem* pItem = pPC->GetItem(FIGURE_PET, PET_SLOT_EQUIP);
	if(pItem)
	{
		SendPacket_ITEM_SD_ITEMEXP(pItem->GetItemNo(), pItem->GetItemExp());
	}
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2006.12.22 rowid 
// Note		: 종료시 Effect 의 남은 시간을 저장함.
///////////////////////////////////////////////////////////////////////////////
void CPCMain::SaveEffectRemainTime(CPC *pPC)
{
	CHAR_EFFECT_LIST::iterator itrEffect = pPC->GetEffectHandler().m_EffectList.begin();
	while(itrEffect != pPC->GetEffectHandler().m_EffectList.end())
	{
		EFFECT *pEffect = (*itrEffect).second;

		if(pEffect)
		{
			CEffectInfo *pEffectInfo = GetEffectManager()->GetEffectInfo(pEffect->iEffectID);
			if(pEffectInfo->m_bKeep && !pEffect->iAura && (pEffectInfo->m_iApplyTime > 0 || pEffectInfo->m_iApplyTimeElv > 0 ) )
			{
				time_t CurrTime = time(NULL)*10;
				time_t iUseSec = CurrTime - pEffect->iStartTime ;
				if(pEffect->iLifeTime > iUseSec )
				{
					EFFECT_DATA EffectData = {0, pEffect->iEffectID, pEffect->iEffectLv, pEffect->iLifeTime - iUseSec ,0 };
					SendPacket_EFFECT_SD_SET(pPC, 1, &EffectData );
				}
				else
				{
					SendPacket_EFFECT_SD_DEL(pPC, 1, pEffect);
				}
			}

		}
		++itrEffect;
	}
}


///////////////////////////////////////////////////////////////////////////////
// Create	: 2006.12.22 rowid 
// Note		: 종료시 Item 의 남은 시간을 저장 및 Item Manager 에서 제거 함.
///////////////////////////////////////////////////////////////////////////////
void CPCMain::SaveAndReleaseItem(CPC *pPC)
{
	// 2. 아이템 정보 갱신
	// 2.1 타이머에서 제거
	// 2.2 아이템매니저에서 제거
	// 2.2 제거되는 아이템중 정량제 아이템에 대해서 사용시간을 계산해서 디비 갱신.
	{
		DBPCItem tDBPCItem[DB_MAX_ITEM_UPDATE_LIFETIME] = {0,};
		DBPCItem tmpDBPCItem = {0,};
		CItemInfo *pItemInfo = NULL;
		int  i = 0;
		size_t sizeDBPCItem = sizeof(DBPCItem);

		for( UINT8 tContainerType = INVENTORY_EQUIP; tContainerType < CONTAINER_MAX ; ++tContainerType)
		{
			CContainer *pContainer = pPC->GetContainer((CONTAINER_TYPE)tContainerType);
			if(pContainer)
			{
				for(UINT8 iSlot = SLOT_START_INDEX; iSlot <= pContainer->GetMaxSlot(); ++iSlot )
				{
					ZeroMemory(&tmpDBPCItem,sizeDBPCItem);
					CItem* pItem = pPC->GetItem((CONTAINER_TYPE)tContainerType, iSlot);
					if(pItem)
					{
						tmpDBPCItem.ContainerInfo.ContainerType = (CONTAINER_TYPE)tContainerType;
						tmpDBPCItem.ContainerInfo.SlotIndex = iSlot;
						pItem->MakeDBData(&tmpDBPCItem.ItemData);

						pItemInfo = GetItemInfoManager()->GetInfo(tmpDBPCItem.ItemData.iItemID);
						if(pItemInfo)
						{
							// -------------------------------------------------------------------------
							// Timer 에서 아이템 소멸 예약작업 제거
							// 2006.10.27 dhpark 
							if(pItemInfo->m_iTimeType > 0 && 0 < pItem->GetLifeTime())
								GetTimerQueue64()->KillTimer((UINT64)tmpDBPCItem.ItemData.iItemNo);

							//-------------------------------------------------------------------------
							// 정량제 아이템 디비 갱신용 데이타 만들기 : 게임 진입해서 정상 플레이 상태일 경우만 
							if(!pPC->CheckDoing(DOING_LOGIN))
							{
								if(tmpDBPCItem.ItemData.iItemNo && pItemInfo->m_iTimeType == 2 && pItemInfo->GetStackMax() == 1 && 0 < pItem->GetLifeTime())
								{
									tDBPCItem[i] = tmpDBPCItem;					
									++i;
								}

								if(i == DB_MAX_ITEM_UPDATE_LIFETIME)
								{
									SendPacket_ITEM_SD_UPDATE_LIFETIME(pPC, i, tDBPCItem);
									ZeroMemory(tDBPCItem,sizeDBPCItem*DB_MAX_ITEM_UPDATE_LIFETIME);
									i=0;
								}
							}
						}
						pItem = NULL;

						// -------------------------------------------------------------------------
						// ItemManager에서 제거
						GetItemManager()->Release(tmpDBPCItem.ItemData.iItemNo);
					}
				}
			}
		}

		if(i>0 && i<DB_MAX_ITEM_UPDATE_LIFETIME)
			SendPacket_ITEM_SD_UPDATE_LIFETIME(pPC, i, tDBPCItem);
	}
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2006.12.22 rowid 
// Note		: 종료시 PC의 능력치 최종 정보갱신.
///////////////////////////////////////////////////////////////////////////////
void CPCMain::SavePCLogout(CPC *pPC, UINT32 uiSessionID)
{
	DBDataPC dbData4PC = {0,};
	pPC->GetBasicInfo(dbData4PC);
	CPCMain::SendPacket_PCSTATUS_SD_LOGOUT(pPC,&dbData4PC,uiSessionID,pPC->GetStorageMoney(), pPC->GetPVPStat());
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2006.12.22 rowid 
// Note		: 종료시 PC의 소유의 오브젝트및 기타정보 최종 디비갱신 및 로그아웃 처리
///////////////////////////////////////////////////////////////////////////////
void CPCMain::SaveLogoutInfo(CPC *pPC, UINT32 uiSessionID)
{
	if(!pPC->CheckDoing(DOING_LOGIN))
	{
		// ----------------------------------------------------------------------------------
		// QuickSlot 저장
		UpdateDBQuickSlot(pPC);

		// ----------------------------------------------------------------------------------
		// 펫아이템경험치 저장
		SavePetItemExp(pPC);

		// ----------------------------------------------------------------------------------
		// Effect Remain Time 저장
		SaveEffectRemainTime(pPC); 
	}

	//-----------------------------------------------------------------------------------
	// 아이템 관리( Release 관련 부분도 있으므로 로그인 상태와 상관없이 처리)
	SaveAndReleaseItem(pPC); 

	// ----------------------------------------------------------------------------------
	// 로그아웃에 의한 PC 정보 갱신 : 
	// 주의 : MServer 에게 캐릭삭제를 요청하는 지표이므로 반드시 마지막에 해야함
	SavePCLogout(pPC,uiSessionID);
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.07.09 dhpark
// Note		: 몹이 죽을때 몹소환
///////////////////////////////////////////////////////////////////////////////
void CPCMain::RecallMob(CMonster *pMob)
{
	if(!pMob) return;
	if(0 == pMob->GetRecallID()) return;

	INT32 iRecallMob = 0;
	RECALL_MOB arrRecallMob[RECALL_MAX_MOB];
	memset(arrRecallMob, 0, sizeof(RECALL_MOB)*RECALL_MAX_MOB);

	GetRecallInfoList()->GetRecallMob(pMob->GetRecallID(), arrRecallMob, iRecallMob);

	if(1 > iRecallMob || RECALL_MAX_MOB < iRecallMob) return;

	for(int i=0; i<iRecallMob; i++)
	{
		for(int j=0; j<arrRecallMob[i].iMobCnt; j++)
		{
			GetMobManager2()->RecallMOB(arrRecallMob[i].uiMobID, pMob);
		}
	}
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.09.03 dhpark
// Note		: 묘목을 수확했을때 몹소환(묘목을 수확한 PC의 위치에 소환합니다.)
///////////////////////////////////////////////////////////////////////////////
void CPCMain::RecallMob(CPC* pActPC, UINT32 uiRecallID)
{
	if(!pActPC) return;
	if(0 == uiRecallID) return;

	INT32 iRecallMob = 0;
	RECALL_MOB arrRecallMob[RECALL_MAX_MOB];
	memset(arrRecallMob, 0, sizeof(RECALL_MOB)*RECALL_MAX_MOB);

	GetRecallInfoList()->GetRecallMob(uiRecallID, arrRecallMob, iRecallMob);

	if(1 > iRecallMob || RECALL_MAX_MOB < iRecallMob) return;

	for(int i=0; i<iRecallMob; i++)
	{
		for(int j=0; j<arrRecallMob[i].iMobCnt; j++)
		{
			GetMobManager2()->RecallMOB(arrRecallMob[i].uiMobID, pActPC);
		}
	}
}


///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11 9
// Note		: 전직이벤트 처리
///////////////////////////////////////////////////////////////////////////////

bool CPCMain::ChangeClass(CPC* pPC, CLASS_TYPE eClassType)
{
	if(!pPC) return false;

	PC_STAT tBaseStat;

	// 능력치 변경
	if(!GetLevelUpMgr()->GetData(pPC->GetLevel(),pPC->GetClass(), tBaseStat)) return false;
	if(!pPC->RefreshLevelStat(tBaseStat)) return false;

	// 스킬초기화
	if(!InitSkillPoint(pPC)) return false;

	// 클래스변경
	pPC->SetClass(eClassType);

	return true;
}

// 서버시간/정보 송신(MAX_LEN_ID, LEN_IP는 널포함 길이입니다.)
//SERVERTIME_SC_INFO,
// GU_ID			ObjectGUID;					// 게임오브젝트아이디
// SYSTEMTIME		stServerTime;				// 서버시간
// WORLD_ID			wWorldID;					// 월드아이디
// SERVER_ID		wServerID;					// 서버아이디
// TCHAR			szAccountID[MAX_LEN_ID];	// 계정아이디
// TCHAR			szClientIP[LEN_IP];			// 클라이언트아이피
// TCHAR			szName[LEN_NAME+1];			// 캐릭터명
// UINT				uiStageID;					// 스테이지아이디
// UINT				uiMapGroupID;				// 맵그룹아이디
// UINT				uiPosX;						// X좌표
// UINT				uiPosY;						// Y좌표
void CPCMain::SendPacket_SERVERTIME_SC_INFO(CPC* pPC, SYSTEMTIME* pServerTime)
{
	if(!pServerTime) return;

	CPacketComposer objPacket(SERVERTIME_SC_INFO);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(pServerTime, sizeof(SYSTEMTIME));
	objPacket.PushBack((WORLD_ID)g_WorldID);
	objPacket.PushBack((SERVER_ID)g_ServerID);
	objPacket.PushBack(pPC->GetLoginID(), MAX_LEN_ID);
	objPacket.PushBack(pPC->GetPeerIPAddress(), LEN_IP);
	objPacket.PushBack(pPC->GetName(), LEN_NAME+1);
	objPacket.PushBack((UINT)pPC->GetStageID());
	objPacket.PushBack((UINT)pPC->GetMapGroupID());
	objPacket.PushBack((UINT)pPC->GetPosX());
	objPacket.PushBack((UINT)pPC->GetPosY());
	SENDPACKET2(pPC, objPacket);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.04 dhpark
// Note		: 서버시간/정보 요청
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_SERVERTIME_CS_INFO(CPC *pPC)
{
	SYSTEMTIME stServerTime = {0,};
	GetLocalTime(&stServerTime);

	// 성공송신
	SendPacket_SERVERTIME_SC_INFO(pPC, &stServerTime);
}


////////////////////////////////////////////////////////////////////////////////
// Create	: mijin
// Note		: 저장형 쿨타임 디비저장
////////////////////////////////////////////////////////////////////////////////
void CPCMain::SendPacket_COOLTIME_SD_SET(CPC* pPC, int iCoolTimeID, int iApplyCoolTime)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(COOLTIME_SD_SET);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(iCoolTimeID);
	pMsg->PushBack(iApplyCoolTime);

	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) 
	{
		GetDBJobQueueEx()->Free(pMsg);
	}
}


////////////////////////////////////////////////////////////////////////////////
// Create	: mijin
// Note		: 디비에있는 저장형 쿨타임 클라이언트로 보냄
////////////////////////////////////////////////////////////////////////////////
void CPCMain::SendPacket_COOLTIME_SC_INFO(CPC* pPC)
{
	if(!pPC) return;

	CPacketComposer packet(COOLTIME_SC_INFOS);
	packet.Init(COOLTIME_SC_INFOS);

	packet << pPC->GetGUID();
	
	if(pPC->SendCoolTimeInfos(packet) <= 0) return;

	SENDPACKET2(pPC,packet);
}

// 潼흙뎠품陋구돨녘膠돨圈玖斤口
void CPCMain::SendPacket_PET_SD_LoadActivePet(CPC* pPC)
{
	//	속潼뒤寧몸녘膠
	CItem* pItem1 = pPC->GetItem(FIGURE_PET, PET_SLOT_EQUIP);
	if(pItem1)
	{
		CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pItem1->GetItemID());
		if (pItemInfo == NULL)
		{
			return ;
		}
		if (pItemInfo->m_uIsOldPet == 0)		//	흔벎角일녘膠，컸척殮쌈닒LDT쟁충뗍혤녘膠斤口
		{
			CPCMain::AddPetFromLDT(pPC, pItem1, PET_SLOT_EQUIP);
		}
		else
		{
			CDBJobMsg* pMsg1 = GetDBJobQueueEx()->AllocDBJobMsg();
			if(!pMsg1) return;
			pMsg1->Init(ITEM_SD_GET_PET_DETAIL);
			pMsg1->PushBack(pItem1->GetItemNo());
			pMsg1->PushBack(pPC->GetUserID());
			pMsg1->PushBack(pPC->GetCharID());
			UINT8 uSlotIndex = (UINT8)PET_SLOT_EQUIP;
			*pMsg1 << uSlotIndex;
			*pMsg1 << pItemInfo->m_iItemID;
			if(!GetDBJobQueueEx()->AddDBJob(pMsg1))
			{
				GetDBJobQueueEx()->Free(pMsg1);
			}
		}
	}

	//	속潼뒤랗몸녘膠
	CItem* pItem2 = pPC->GetItem(FIGURE_PET, PET_SLOT_EQUIP_SECOND);
	if(pItem2)
	{
		CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pItem2->GetItemID());
		if (pItemInfo == NULL)
		{
			return ;
		}
		if (pItemInfo->m_uIsOldPet == 0)		//	흔벎角일녘膠，컸척殮쌈닒LDT쟁충뗍혤녘膠斤口
		{
			CPCMain::AddPetFromLDT(pPC, pItem2, PET_SLOT_EQUIP_SECOND);
		}
		else
		{
			CDBJobMsg* pMsg2 = GetDBJobQueueEx()->AllocDBJobMsg();
			if(!pMsg2) return;
			pMsg2->Init(ITEM_SD_GET_PET_DETAIL);
			pMsg2->PushBack(pItem2->GetItemNo());
			pMsg2->PushBack(pPC->GetUserID());
			pMsg2->PushBack(pPC->GetCharID());
			UINT8 uSlotIndex = (UINT8)PET_SLOT_EQUIP_SECOND;
			*pMsg2 << uSlotIndex;
			*pMsg2 << pItemInfo->m_iItemID;
			if(!GetDBJobQueueEx()->AddDBJob(pMsg2)) 
			{
				GetDBJobQueueEx()->Free(pMsg2);
			}
		}
	}
	//	속潼뒤힛몸녘膠
	CItem* pItem3 = pPC->GetItem(FIGURE_PET, PET_SLOT_EQUIP_THIRD);
	if(pItem3)
	{
		CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pItem3->GetItemID());
		if (pItemInfo == NULL)
		{
			return ;
		}
		if (pItemInfo->m_uIsOldPet == 0)		//	흔벎角일녘膠，컸척殮쌈닒LDT쟁충뗍혤녘膠斤口
		{
			CPCMain::AddPetFromLDT(pPC, pItem3, PET_SLOT_EQUIP_THIRD);
		}
		else
		{
			CDBJobMsg* pMsg3 = GetDBJobQueueEx()->AllocDBJobMsg();
			if(!pMsg3) return;
			pMsg3->Init(ITEM_SD_GET_PET_DETAIL);
			pMsg3->PushBack(pItem3->GetItemNo());
			pMsg3->PushBack(pPC->GetUserID());
			pMsg3->PushBack(pPC->GetCharID());
			UINT8 uSlotIndex = (UINT8)PET_SLOT_EQUIP_THIRD;
			*pMsg3 << uSlotIndex;
			*pMsg3 << pItemInfo->m_iItemID;
			if(!GetDBJobQueueEx()->AddDBJob(pMsg3))
			{
				GetDBJobQueueEx()->Free(pMsg3);
			}
		}
	}
}

void CPCMain::AddLovePoint(CPC *pPC, int iLP)
{
	if(pPC->AddLovePoint(iLP))
	{
		// LP 동기화
		STATUS_CHANGE tStat = {STATUS_LOVE_POINT, pPC->GetWedding()->GetLP()};
		SendUpdateStat (pPC, 1, &tStat, false);
	}
}

//레벨업 했을때 true 리턴
bool CPCMain::AddLovePointMax(CPC *pPC, int iLPM, bool bDBUpdate, bool bLPMUpdateTime)
{
	bool bLevelUpDown = false;

	if(pPC->AddLovePointMax(iLPM))
	{
		CPC* pPartPC = GetPCMgr()->FindByCharID(pPC->GetWedding()->GetPartCharID());
		CLTAutoPtr<CPC> apPartPC(pPartPC);

		// LPM 동기화
		STATUS_CHANGE tStat = {STATUS_LOVE_POINT_MAX, pPC->GetWedding()->GetLPM()};
		SendUpdateStat (pPC, 1, &tStat, false);

		if(pPartPC)
		{
			//상대방 LPM도 동기화
			pPartPC->GetWedding()->SetLPM(pPC->GetWedding()->GetLPM());

			// LPM 동기화
			STATUS_CHANGE tStat = {STATUS_LOVE_POINT_MAX, pPC->GetWedding()->GetLPM()};
			SendUpdateStat (pPartPC, 1, &tStat, false);
		}

		if(bDBUpdate)
			SendPacket_WEDDING_SD_UPDATE_LPM(pPC, bLPMUpdateTime);

		// case level Up 
		while(pPC->GetWedding()->GetLv() < WEDDING_MAX_LEVEL && GetWeddingLevel()->GetMaxLPM(pPC->GetWedding()->GetLv()) <= pPC->GetWedding()->GetLPM() )//레벨업 체크 
		{
			bLevelUpDown = true;
			pPC->LoveLevelUp();

			if(pPartPC)
				pPartPC->GetWedding()->SetLv(pPC->GetWedding()->GetLv());
		}

		if(bLevelUpDown)
		{
			SendPacket_WEDDING_SD_LEVELUP(pPC);

			STATUS_CHANGE tStat = {STATUS_LOVE_LV, pPC->GetWedding()->GetLv()};
			SendUpdateStat (pPC, 1, &tStat, false);

			if(pPartPC)
			{
				STATUS_CHANGE tStat = {STATUS_LOVE_LV, pPartPC->GetWedding()->GetLv()};
				SendUpdateStat (pPartPC, 1, &tStat, false);
			}
		}

		if(!pPartPC)
		{
			if(bDBUpdate)
				SendPacket_WEDDING_GM_UPDATE_LPM(pPC->GetWedding()->GetID(), pPC, pPC->GetWedding()->GetPartCharID(), pPC->GetWedding()->GetLv(), pPC->GetWedding()->GetLPM());
		}
	}

	return bLevelUpDown;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.12.05 dhpark
// Note		: ServerID로 게임서버인지 검사하는 함수. 로그인/로그아웃 로그를 위해서 사용.
//			: *** 주의 : 게임서버타입이 아닌 번호로 검사하는 것이므로 신뢰도가 약함.
///////////////////////////////////////////////////////////////////////////////
bool CPCMain::IsGameServer(UINT16 wServerID)
{
	// 100(로비), 101 ~ 120(채널), 151 ~ 180(인던), 181~199(PVP)인 현재의 경우에 맞는 검증방법임.
	// *** 주의 : 구조변경시 꼭 수정요망.
	if(100 < wServerID && 0 < (wServerID % 100)) return true;
	return false;
}

