// GeoObject.cpp

#include "StdAfx.h"
#include "ChatRoom_Object.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

//inline int FloatFISTPToInt(float _f)
//{
//	int _i;
//	__asm 
//	{
//		FLD     _f
//		FISTP   _i
//	}
//
//	return _i;
//}

bool CChatRoom_Object::Initialize(CHATROOM_INFO *_pChatRoom_Info, int iLayer)
{
	if(!_pChatRoom_Info)
	{
		return false;
	}
//	if( !m_pkCoordPhysics )
//		m_pkCoordPhysics = new SPPlayerCoordPhysics(NULL);

//	if(!CMovingObject::Init()) return false;

	m_dwExpireTime = 0;

//	memset(m_arrOwner, 0, sizeof(GU_ID)*TEAM_MAX_MEMBER);

//	for(int i=0; i < MAX_MOB_LOOT_ITEM; ++i)
//	{
//		m_GiveItem[i].Reset();
//	}

	m_iLayer = iLayer;

	if(_pChatRoom_Info)
	{
		m_stObject_Info.uiID = _pChatRoom_Info->uiID;
		m_stObject_Info.uiRoomNo = _pChatRoom_Info->uiRoomNo;
		m_stObject_Info.iPassword = (UINT8)_tcslen(_pChatRoom_Info->szPassword);
		m_stObject_Info.iCategory = _pChatRoom_Info->iCategory;
		_tcscpy(m_stObject_Info.szTitle, _pChatRoom_Info->szTitle);
		m_stObject_Info.iLimitNum = _pChatRoom_Info->iLimitNum;
		m_stObject_Info.iNowPCNum = 1;		// 초기화는 방 생성시 호출되므로 방생성자 1명!
	}
	else
		ZeroMemory(&m_stObject_Info, sizeof(CHATROOM_OBJECT_INFO));

	SetClassID(CLASS_ID_CHATROOM_OBJECT);
//	SetAction(ACTION_STOP);
//	SetTotalItem(0);
	return true;
}

void CChatRoom_Object::Process(const float& fElapsedTime)	// unit = second
{
	UNREFERENCED_PARAMETER(fElapsedTime);

//	if(GetState() < GOB_STATE_IDLE) return;

	/*if(m_dwExpireTime > 0 && m_dwExpireTime < GetTickCount())
	{
		GetDynamicObjectManager()->Release(this);
		LeaveMap();
		SetExpireTime(0);
	}*/
}

void CChatRoom_Object::SendSynchPacket(CSessionContext* pSessionContext,const PACKETID& packetID)
{
	if(!pSessionContext) return;

	SENDPACKET_WITH_SENDQUEUE_BEGIN(packetID)
		if(!MakePacket(packetID,packet))
			return ;
	SENDPACKET_WITH_SENDQUEUE_END(pSessionContext)
}

bool CChatRoom_Object::MakePacket(PACKETID packetID,CPacketComposer& packet)
{
	if(packetID == NAV_SC_INSIGHT)
	{
		packet << GetGUID();
		
		//UINT32		id; // EventID
		//UINT16		uiStageID;			// 스테이지 ID
		//UINT16		uiMapGroupID;		// 맵그룹 ID
		//UINT16		uiMapID;			// 맵 ID
		//float		posX;
		//float		posY;
		//packet << m_iStageID;
		//packet << m_iMapGroupID;
		packet << m_iLayer;
		//packet << m_iIndunID;
		packet << m_PosX;
		packet << m_PosY;

		// 대화방 정보
		packet.PushBack((BYTE*)&m_stObject_Info, sizeof(CHATROOM_OBJECT_INFO));
	}
	else if(packetID == NAV_SC_OUTOFSIGHT)
	{
		packet << GetGUID();
	}
	else return false;

	return true;
}

void CChatRoom_Object::ShowOnMap(bool bFirst)
{
	// SynchManager에 등록
	CSynchMap* pSynchMap = GetSynchManager()->GetSynchMap(m_iStageID, m_iMapGroupID, m_iIndunID);
	if(pSynchMap)
	{
		m_uiRegionID = pSynchMap->CalcRegion(m_PosX, m_PosY);
		if(m_uiRegionID > 0)
		{
			CCharacter* pTarget = NULL;
			UINT32 targetID = 0;

			//UINT uiCurRegionID = pSynchMap->CalcRegion(m_PosX, m_PosY);

			SynchRegionSet aroundRegions;
			OBJECT_LIST	vObjects = {0,};
			UINT16 pos = 0;
			CSessionContext* pSessionContext = NULL;
			GU_ID guid = 0;

			pSynchMap->CalcAroundRegions(m_uiRegionID,aroundRegions,true);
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
							//SENDPACKET2(pTarget,packet);
							SendSynchPacket(pTarget->GetSocketContext(), NAV_SC_INSIGHT);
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

			if(bFirst)
				pSynchMap->Insert(m_uiRegionID,GetGUID());
		}
	}
}

// 객체 생성으로 처음 해당 맵에 등장
void CChatRoom_Object::EnterMap(CPC *_pPC)
{
#ifdef _DEBUG
	assert(_pPC);
#else
	if(!_pPC)
	{
		return;
	}
#endif
	float fPosX = _pPC->GetPosX(), fPosY = _pPC->GetPosY();
	m_PosX = my_ftol(fPosX);
	m_PosY = my_ftol(fPosY);

	m_iStageID = _pPC->GetStageID();
	m_iMapGroupID = _pPC->GetMapGroupID();
	m_iIndunID = _pPC->GetIndunID();

	ShowOnMap(true);
	
	//// SynchManager에 등록
	//CSynchMap* pSynchMap = GetSynchManager()->GetSynchMap(m_iStageID, m_iMapGroupID, m_iIndunID);
	//if(pSynchMap)
	//{
	//	m_uiRegionID = pSynchMap->CalcRegion(m_PosX, m_PosY);
	//	if(m_uiRegionID > 0)
	//	{
	//		CCharacter* pTarget = NULL;
	//		UINT32 targetID = 0;

	//		//UINT uiCurRegionID = pSynchMap->CalcRegion(m_PosX, m_PosY);

	//		SynchRegionSet aroundRegions;
	//		OBJECT_LIST	vObjects = {0,};
	//		UINT16 pos = 0;
	//		CSessionContext* pSessionContext = NULL;
	//		GU_ID guid = 0;

	//		pSynchMap->CalcAroundRegions(m_uiRegionID,aroundRegions,true);
	//		for(register int i=0;i<9;++i)
	//		{
	//			pSynchMap->GetBelongedObjects(aroundRegions.elements[i],CLASS_ID_AVATAR,vObjects);
	//			for(pos = vObjects.begin();pos < vObjects.end();++pos)
	//			{
	//				targetID = vObjects.uiObjectList[pos];

	//				if(targetID < 1) continue;
	//				pTarget = GetPCMgr()->Find(targetID);
	//				CLTAutoPtr<CCharacter> apEvent2(pTarget);
	//				if(pTarget)
	//				{
	//					pSessionContext = pTarget->GetSocketContext();
	//					if(pSessionContext && pSessionContext->IsValidSocketHandle())
	//					{
	//						//SENDPACKET2(pTarget,packet);
	//						SendSynchPacket(pTarget->GetSocketContext(), NAV_SC_INSIGHT);
	//					}
	//					else
	//					{
	//						guid = GetGlobalID(CLASS_ID_AVATAR,targetID);
	//						pSynchMap->Delete(aroundRegions.elements[i],guid);
	//					}
	//				}
	//				else
	//				{
	//					guid = GetGlobalID(CLASS_ID_AVATAR,targetID);
	//					pSynchMap->Delete(aroundRegions.elements[i],guid);
	//				}
	//			}
	//			vObjects.clear();
	//		}

	//		pSynchMap->Insert(m_uiRegionID,GetGUID());
	//	}
	//}

}

// 객체 소멸로 해당 맵에서 퇴장
void CChatRoom_Object::LeaveMap()
{
	CSynchMap* pSynchMap = GetSynchManager()->GetSynchMap(m_iStageID, m_iMapGroupID, m_iIndunID);
	if(pSynchMap)
	{
		if(m_uiRegionID > 0)
		{
			CCharacter* pTarget = NULL;
			UINT32 targetID = 0;

			//UINT uiCurRegionID = pSynchMap->CalcRegion(m_PosX, m_PosY);

			SynchRegionSet aroundRegions;
			OBJECT_LIST	vObjects = {0,};
			UINT16 pos = 0;
			CSessionContext* pSessionContext = NULL;
			GU_ID guid = 0;

			pSynchMap->CalcAroundRegions(m_uiRegionID,aroundRegions,true);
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
							//SENDPACKET2(pTarget,packet);
							SendSynchPacket(pTarget->GetSocketContext(), NAV_SC_OUTOFSIGHT);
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

			pSynchMap->Delete(m_uiRegionID,GetGUID());
			m_uiRegionID = INVALID_REGIONID;
		}
	}
}

void CChatRoom_Object::SetInfo(CHATROOM_INFO *_pChatRoom_Info, UINT8 _iNowPCNum)
{
	if(_pChatRoom_Info)
	{
		m_stObject_Info.uiID = _pChatRoom_Info->uiID;
		m_stObject_Info.uiRoomNo = _pChatRoom_Info->uiRoomNo;
		m_stObject_Info.iPassword = (UINT8)_tcslen(_pChatRoom_Info->szPassword);
		m_stObject_Info.iCategory = _pChatRoom_Info->iCategory;
		_tcscpy(m_stObject_Info.szTitle, _pChatRoom_Info->szTitle);
		m_stObject_Info.iLimitNum = _pChatRoom_Info->iLimitNum;
		m_stObject_Info.iNowPCNum = _iNowPCNum;
	}
	else
		ZeroMemory(&m_stObject_Info, sizeof(CHATROOM_OBJECT_INFO));
}

void CChatRoom_Object::SetNowNum(UINT8 _iNowPCNum)
{
	m_stObject_Info.iNowPCNum = _iNowPCNum;
}