// GeoObject.cpp

#include "StdAfx.h"
#include "GeoObject.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

bool CLootingBag::Init(void)
{
	if( !m_pkCoordPhysics )
		m_pkCoordPhysics = new SPPlayerCoordPhysics(NULL);

	if(!CMovingObject::Init()) return false;

	m_dwExpireTime = 0;

	memset(m_arrOwner, 0, sizeof(GU_ID)*TEAM_MAX_MEMBER);

	for(int i=0; i < MAX_MOB_LOOT_ITEM; ++i)
	{
		m_GiveItem[i].Reset();
	}

	SetClassID(CLASS_ID_LOOTING_BAG);
	SetAction(ACTION_STOP);
	SetTotalItem(0);
	return true;
}

void CLootingBag::Process(const float& fElapsedTime)	// unit = second
{
	UNREFERENCED_PARAMETER(fElapsedTime);

	if(GetState() < GOB_STATE_IDLE) return;

	if(m_dwExpireTime > 0 && m_dwExpireTime < GetTickCount())
	{
		GetDynamicObjectManager()->Release(this);
		LeaveMap(GetStageID(),GetMapGroupID(),(UINT)GetPosX(),(UINT)GetPosY(),GetIndunID());
		SetExpireTime(0);
	}
}

void CLootingBag::SendSynchPacket(CSessionContext* pSessionContext,const PACKETID& packetID)
{
	if(!pSessionContext) return;

	SENDPACKET_WITH_SENDQUEUE_BEGIN(packetID)
		if(!MakePacket(packetID,packet))
			return ;
	SENDPACKET_WITH_SENDQUEUE_END(pSessionContext)
}

bool CLootingBag::MakePacket(PACKETID packetID,CPacketComposer& packet)
{
	if(packetID == ITEM_SC_LOOTING_LIST)
	{
		packet << GetGUID();
		packet << GetOwner(0); // 2005.11.17 dhpark 팀추가에 따른 오너의 복수화작업. 클라이언트에서 사용하지 않는 내용입니다. 

		LT_POSITION	posInfo = {0,};
		ITEM_DATA tItem;

		if(!GetPosInfo(&posInfo))
			return false;

		packet.PushBack((BYTE*)&posInfo, sizeof(LT_POSITION));	
		// 아이템 정보

		UINT8 iTotalItem = GetTotalItem();

		packet << iTotalItem;
		for(UINT8 i= 0; i < MAX_MOB_LOOT_ITEM; ++i)
		{
			if(GetGiveItem(tItem, i))
			{
				packet.PushBack(i);
				packet.PushBack((BYTE*)&tItem, sizeof(ITEM));
			}
		}
	}
	else if(packetID == NAV_SC_OUTOFSIGHT)
	{
		packet << GetGUID();
	}
	else return false;

	return true;
}

// 객체 생성으로 처음 해당 맵에 등장
void CLootingBag::EnterMap(UINT uiStageID,UINT uiMapGroupID,UINT uiPosX,UINT uiPosY,UINT32 uiIndunID)
{
	// SynchManager에 등록
	CSynchMap* pSynchMapGroup = GetSynchManager()->GetSynchMap(uiStageID,uiMapGroupID, uiIndunID);
	if(pSynchMapGroup)
	{
		UINT32 uiNewRegionID = pSynchMapGroup->CalcRegion(uiPosX,uiPosY);
		if(uiNewRegionID > 0)
		{
			pSynchMapGroup->Insert(uiNewRegionID,GetGUID());
			SetRegionID(uiNewRegionID);
		}
	}

#if 1
	// add by zjp 2008-11-19 public looting bag
	if (m_bPublic)
	{
		// 밤꺄못杰唐콘였돤돕돨鯤소
		CPacketComposer packet;
		packet.Init(ITEM_SC_LOOTING_LIST);
		if (MakePacket(ITEM_SC_LOOTING_LIST, packet))
		{
			CPCMain::SendPacketToAroundRegions(uiStageID, uiMapGroupID, uiIndunID, uiPosX, uiPosY, packet);
		}
	}
	else
	{
		// Owner에게만 보여짐
		// 2005.11.17 dhpark 팀이 추가되면서 복수의 Owner기능 추가
		for(int i=0; i<TEAM_MAX_MEMBER; i++)
		{
			UINT32 uiOwnerCharID = (INSTANCE_ID)(GetGUID2InstanceID(GetOwner(i)));	// Owner의 lower 4byte == charID
			if(0 == uiOwnerCharID) continue;
			CPC* pPC = GetPCMgr()->FindByCharID(uiOwnerCharID); 
			CLTAutoPtr<CPC> apTarget(pPC);
			if(!pPC) continue;

			SendSynchPacket(pPC->GetSocketContext(),ITEM_SC_LOOTING_LIST);
		}
	}
#else
	// Owner에게만 보여짐
	// 2005.11.17 dhpark 팀이 추가되면서 복수의 Owner기능 추가
	for(int i=0; i<TEAM_MAX_MEMBER; i++)
	{
		UINT32 uiOwnerCharID = (INSTANCE_ID)(GetGUID2InstanceID(GetOwner(i)));	// Owner의 lower 4byte == charID
		if(0 == uiOwnerCharID) continue;
		CPC* pPC = GetPCMgr()->FindByCharID(uiOwnerCharID); 
		CLTAutoPtr<CPC> apTarget(pPC);
		if(!pPC) continue;

		SendSynchPacket(pPC->GetSocketContext(),ITEM_SC_LOOTING_LIST);
	}
#endif
}

// 객체 소멸로 해당 맵에서 퇴장
void CLootingBag::LeaveMap(UINT uiStageID,UINT uiMapGroupID,UINT uiPosX,UINT uiPosY, UINT32 uiIndunID)
{
	CSynchMap* pSynchMapGroup = GetSynchManager()->GetSynchMap(uiStageID,uiMapGroupID, uiIndunID);
	if(pSynchMapGroup)
	{
		UINT32 uiRegionID = GetRegionID();
		if(uiRegionID > 0)
		{
			pSynchMapGroup->Delete(uiRegionID,GetGUID());
			SetRegionID(INVALID_REGIONID);

#if 1
			// add by zjp 2008-11-19 public looting bag
			if (m_bPublic)
			{
				// 밤꺄못杰唐콘였돤돕돨鯤소
				CPacketComposer packet;
				packet.Init(NAV_SC_OUTOFSIGHT);
				if (MakePacket(NAV_SC_OUTOFSIGHT, packet))
				{
					CPCMain::SendPacketToAroundRegions(uiStageID, uiMapGroupID, uiIndunID, uiPosX, uiPosY, packet);
				}
			}
			else
			{
				// Owner 시야에서 사라짐.
				// 2005.11.17 dhpark 팀이 추가되면서 복수의 Owner기능 추가
				for(int i=0; i<TEAM_MAX_MEMBER; i++)
				{
					UINT32 uiCharID = GetGUID2InstanceID(GetOwner(i));
					CPC* pPC = GetPCMgr()->FindByCharID(uiCharID);
					CLTAutoPtr<CPC> apTarget(pPC);
					if(!pPC) continue;

					SendSynchPacket(pPC->GetSocketContext(),NAV_SC_OUTOFSIGHT);
				}
			}
#else
			// Owner 시야에서 사라짐.
			// 2005.11.17 dhpark 팀이 추가되면서 복수의 Owner기능 추가
			for(int i=0; i<TEAM_MAX_MEMBER; i++)
			{
				UINT32 uiCharID = GetGUID2InstanceID(GetOwner(i));
				CPC* pPC = GetPCMgr()->FindByCharID(uiCharID);
				CLTAutoPtr<CPC> apTarget(pPC);
				if(!pPC) continue;

				SendSynchPacket(pPC->GetSocketContext(),NAV_SC_OUTOFSIGHT);
			}
#endif
		}
	}
}
