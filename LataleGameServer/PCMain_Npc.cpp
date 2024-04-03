#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"
#include "pcmain.h"
#include "NPCManager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// NPC 대화창 열기(컷인상태) 결과
// CUTIN_SC_OPEN,
void CPCMain::SendPacket_CUTIN_SC_OPEN(CPC* pPC)
{
	CPacketComposer objPacket(CUTIN_SC_OPEN);
	objPacket.PushBack(pPC->GetGUID());
	SENDPACKET2(pPC, objPacket);
}

// NPC 대화창 닫기(컷인상태해제) 결과
// CUTIN_SC_CLOSE,
void CPCMain::SendPacket_CUTIN_SC_CLOSE(CPC* pPC)
{
	CPacketComposer objPacket(CUTIN_SC_CLOSE);
	objPacket.PushBack(pPC->GetGUID());
	SENDPACKET2(pPC, objPacket);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.11.01 dhpark
// Note		: NPC 대화창 열기(컷인상태)
// Update	: 2005.11.04 dhpark
// Note		: 이벤트도 컷인효과를 줘야하기 때문에 NPC검사를 제거합니다.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_CUTIN_CS_OPEN(CPC *pPC, int iNpcID)
{
	UNREFERENCED_PARAMETER(iNpcID);

	// 상태 검사
	if(!pPC->CheckDoing(DOING_PLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CUTIN_CS_OPEN() -- if(!pPC->CheckDoing(DOING_PLAY))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 블록중인지 검사
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CUTIN_CS_OPEN() -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 죽었는지 검사
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CUTIN_CS_OPEN() -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 상태설정
	pPC->SetDoing(DOING_CUTIN);

	SendPacket_CUTIN_SC_OPEN(pPC);	// Send To Client
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.11.01 dhpark
// Note		: NPC 대화창 닫기(컷인상태해제)
// Update	: 2005.11.04 dhpark
// Note		: 이벤트도 컷인효과를 줘야하기 때문에 NPC검사를 제거합니다.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_CUTIN_CS_CLOSE(CPC *pPC, int iNpcID)
{
	UNREFERENCED_PARAMETER(iNpcID);
	// 상태 검사
	if(!pPC->CheckDoing(DOING_CUTIN))
	{
		//// 2005.11.25 dhpark CUTIN_CS_CLOSE은 CUTIN_CS_OPNE보다 많이 옵니다. 그래서 로그를 제거합니다.
		//char szError[512] = {0,};
		//sprintf(szError, "Proc_CUTIN_CS_CLOSE() -- if(!pPC->CheckDoing(DOING_CUTIN))\n");
		//SC_ERROR(szError);
		//sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		//SC_ERROR(szError);
		return;
	}

	// 상태해제
	pPC->SetDoing(DOING_PLAY);

	SendPacket_CUTIN_SC_CLOSE(pPC);	// Send To Client
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.8.1 rowid
// Note		: NPC 에의해서 포탈
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::Proc_NPC_CS_PORTAL(CPC *pPC, int iNpcID, int iNpcPortalGroupID, int iPortalIndex,int iPortalID, TRASH_ITEM& tTrashItem, ITEMNO iUsingItemNo, int iUsingEly)
{
	UNREFERENCED_PARAMETER(iNpcID);

	// 상태 검사
	if(!pPC->CheckDoing(DOING_CUTIN)|| pPC->IsBlock() || pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_NPC_CS_PORTAL() -- Check PC Status\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d, IsBlock() = %d, IsDead() = %d \n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing(), pPC->IsBlock(), pPC->IsDead());
		SC_ERROR(szError);
		return false;
	}

	CNPC* pNpc = GetNPCMgr()->GetNPCInfo(iNpcID);
	if(!pNpc) return false;

	if(iPortalID != GetNPCMgr()->GetPortalID(pNpc->GetPortalGroupID(iNpcPortalGroupID), iPortalIndex)) return false;
	PORTAL_INFO* pPortalInfo = GetPortalInfoManager()->GetPortalInfo(iPortalID);
	if(!pPortalInfo) return false;

	// npc 거리체크
	if(!pNpc->CheckPosition((UINT16)pPC->GetMapGroupID(), (UINT16)pPC->GetStageID(), pPC->GetPosX(), pPC->GetPosY(), DISTANCE2_WHEN_NPC_TRADE)) return false;
		
	// 제한사항 체크
	if( pPC->CheckRequire(pPortalInfo->stReqCmd, pPortalInfo->iReqCount) < LT_COMMAND_NO_ERR )
	{
		return false;
	}

	if(iUsingEly != pPortalInfo->iConsumeEly) 
	{
		SC_ERROR("iUsingEly != pPortalInfo->iConsumeEly\n");
		return false;
	}
	// 돈체크 
#ifdef __USE_SAFE_ELY
	if(UNSAFE_ELY(iUsingEly) || pPC->GetMoney() < iUsingEly)
#else
	if(pPC->GetMoney() < iUsingEly)
#endif
	{
		return false;		// 잔고 부족
	}

	DBPCItem stDBPCItem = { 0, };
	CItemInfo* pItemInfo = NULL;
	if(pPortalInfo->iConsumeItemID)
	{
		tTrashItem.iCount = 1;

		// 아이템아이디 체크 
		// -- 클라이언트에서 아이템위치/아이디를 안받으므로 서버에서 포지션정보를 아이템을 찾아내서 비교.
		CONTAINER_ITEM tSrcItem = {CONTAINER_TYPE_INVALID,0,0,};

		// Item 검증
		if(!pPC->MakeContainerItem(tTrashItem.iContainerSlot.ContainerType, tTrashItem.iContainerSlot.SlotIndex,&tSrcItem)) return false;		// 우표아이템이 잘못되었습니다.
		if(tSrcItem.Item.iStackCount<=0 || tSrcItem.Item.iItemNo == 0 || tSrcItem.Item.iItemNo != iUsingItemNo) return false;		// 우표아이템이 잘못되었습니다.
		
		if(pPC->MakeContainerSlotItemForTrash(1, &tTrashItem, &stDBPCItem) <= 0) return false; 
		pItemInfo = GetItemInfoManager()->GetInfo(tSrcItem.Item.iItemID) ;
		if(!pItemInfo) return false;
	}

	if(EventPortalByPortalInfo(pPC, pPortalInfo->iDestSpotID))
	{
		// 돈제거
		pPC->SetMoney(pPC->GetMoney() - iUsingEly);

		// 실제 삭제 행위
		if(pPortalInfo->iConsumeItemID && pPC->TrashItem(tTrashItem.iContainerSlot.ContainerType, tTrashItem.iContainerSlot.SlotIndex, tTrashItem.iCount)> 0)
		{
			if(pItemInfo->m_bCash) 
				Logging_CashItem(pPC, &stDBPCItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE,tTrashItem.iCount, 0,0, NULL);	
			else if(pItemInfo->m_bLog) // 일반아이템인 경우는 로그를 기록 해야 하는 경우만 true 로 넘어옴
				Logging_Item(pPC, &stDBPCItem.ItemData, COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM, tTrashItem.iCount, NULL);
		}

		CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(!pMsg) return false;

		pMsg->Init(ITEM_SD_USE);
		*pMsg << pPC->GetCharID();
		*pMsg << pPC->GetMoney();
		pMsg->PushBack(&stDBPCItem,sizeof(DBPCItem));
		if(!GetDBJobQueueEx()->AddDBJob(pMsg))
		{
			GetDBJobQueueEx()->Free(pMsg);
			return false;
		}

	}

	CPacketComposer packet(NPC_SC_PORTAL);
	packet << pPC->GetGUID();
	packet << (GLOBAL_STRING_ID) 0;
	packet << pPC->GetMoney();
	packet.PushBack(&tTrashItem, sizeof(tTrashItem));
	SENDPACKET2(pPC, packet);

	return true;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.8.1 rowid
// Note		: NPC 로 이벤트들에 대한 보상시스템

////////////////////////////////////////////////////////////////////////////////
bool CPCMain::Proc_NPC_CS_REWARD(CPC *pPC, int iNpcID, int iNpcRewardGroupID,  int iRewardIndex ,int iNumOfReqItem, TRASH_ITEM tTrashItem[], ITEMNO iUsingItemNo[], int iUsingEly, int iUsingPVPPoint)
{
	UNREFERENCED_PARAMETER(iNpcID);

	// 상태 검사
	if(!pPC->CheckDoing(DOING_CUTIN)|| pPC->IsBlock() || pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_NPC_CS_REWARD() -- Check PC Status\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d, IsBlock() = %d, IsDead() = %d \n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing(), pPC->IsBlock(), pPC->IsDead());
		SC_ERROR(szError);
		return false;
	}

	CNPC* pNpc = GetNPCMgr()->GetNPCInfo(iNpcID);
	if(!pNpc) return false;
	if(!pNpc->CheckPosition((UINT16)pPC->GetMapGroupID(), (UINT16)pPC->GetStageID(), pPC->GetPosX(), pPC->GetPosY(), DISTANCE2_WHEN_NPC_TRADE)) return false;
	//mijin 필요없는부분이 됨(NPC_EVENT_LIST.LDT 생기면서 NPC.LDT에 있는 GroupID가 아니라 NPC_EVENT_LIST.LDT의 이벤트ID가 들어오게됨)
	//if(!pNpc->CheckRewardGroup(iNpcRewardGroupID)) return false;

	CNPCRewardGroup* pNpcRewardGroup = GetNPCMgr()->GetRewardGroup(iNpcRewardGroupID);
	if(!pNpcRewardGroup) return false;


	int iReqEly = pNpcRewardGroup->m_iReqEly;
#ifdef __ADD_PVP
	int	iReqPpt = pNpcRewardGroup->m_iReqPpt; // 20071122 mijin 소비pvp포인트 추가
#endif
	int iReqCount = pNpcRewardGroup->m_iReqCount;
	int iReqItemCount = pNpcRewardGroup->m_iReqItemCount;
	REQUIRE_CMD stReqCmd[MAX_NPC_REWARD_REQ_TOT] = {0,};
	CONSUME_ITEM stReqItem[MAX_NPC_REWARD_REQITEM_TOT] = {0,};

	memcpy(stReqCmd, pNpcRewardGroup->m_stReqCmd, sizeof(REQUIRE_CMD)*pNpcRewardGroup->m_iReqCount);
	memcpy(stReqItem, pNpcRewardGroup->m_stReqItem, sizeof(CONSUME_ITEM)*pNpcRewardGroup->m_iReqItemCount);

	int arrResRewardInfoID[MAX_NPC_REWARD_ITEM] ={0, };

	int iResRewardInfoCnt = pNpcRewardGroup->GetRewardInfoID(arrResRewardInfoID, iRewardIndex);
	if(!iResRewardInfoCnt) return false;
	__int64 iRewardEly = 0;
	int iRewardItemCount = 0;
	ITEM	 stResultItem[MAX_NPC_REWARD_ITEM] = {0, };
	DBPCItem stRewardItem[MAX_NPC_REWARD_ITEM] = {0, };

	for(int i = 0; i< iResRewardInfoCnt; ++i)
	{
		NPC_REWARD_INFO* pRewardInfo = GetNPCMgr()->GetRewardInfo(arrResRewardInfoID[i]);
		if(pRewardInfo)
		{
			if(pNpcRewardGroup->m_iRewardGroupType == REWARD_GROUP_TYPE_SELECT)
			{
				// 제약 사항 
				memcpy(&stReqCmd[iReqCount], pRewardInfo->stReqCmd, sizeof(REQUIRE_CMD)*pRewardInfo->iReqCount);
				iReqCount += pRewardInfo->iReqCount;
			
				memcpy(&stReqItem[iReqItemCount], pRewardInfo->stReqItem, sizeof(CONSUME_ITEM)*pRewardInfo->iReqItemCount);
				iReqItemCount += pRewardInfo->iReqItemCount;

				iReqEly += pRewardInfo->iReqEly ;
#ifdef __ADD_PVP
				iReqPpt += pRewardInfo->iReqPpt; // 20071122 mijin 소비pvp포인트 추가
#endif
			}

			//----------------------------------------------------------------------------
			//	결과 Item 에 관한 사전작업
			//

			if(pRewardInfo->stRewardItem.iItemID > 0)
			{
				stResultItem[iRewardItemCount] = pRewardInfo->stRewardItem;
				CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(stResultItem[iRewardItemCount].iItemID);
				if(!pItemInfo) return false;
				stResultItem[iRewardItemCount].iOptPoint = pItemInfo->GetOptPoint();
				MakeItemOption(stResultItem[iRewardItemCount].iItemID, stResultItem[iRewardItemCount].iRare, stResultItem, pItemInfo);
				iRewardItemCount ++;
			}

			if(pRewardInfo->iRewardEly > 0)
			{
				iRewardEly += pRewardInfo->iRewardEly;
			}
		}
	}

	//  보상아이템 데이타 만들기
	if(pPC->ReserveContainerSlotItem(iRewardItemCount, stResultItem, stRewardItem) <= 0)
	{
		return false;
	}

	//20071129 mijin ely 체크
	if(iUsingEly != iReqEly)
	{
		SC_ERROR("iUsingEly != iReqEly\n");
		return false;
	}

		//20071129 mijin pvpPoint 체크
#ifdef __ADD_PVP
	if(iUsingPVPPoint != iReqPpt)
	{
		SC_ERROR("iUsingPVPPoint != piReqPpt\n");
		return false;
	}
#endif

	// 제약사항체크
	if( pPC->CheckRequire(stReqCmd, iReqCount) < LT_COMMAND_NO_ERR ) return false;

	// 돈 체크
#ifdef __USE_SAFE_ELY
	if(UNSAFE_ELY(iReqEly) || pPC->GetMoney() < iReqEly) return false;
#else
	if( pPC->GetMoney() < iReqEly) return false;
#endif

	// 아이템 체크
	if(iNumOfReqItem != iReqItemCount ) return false;

#ifdef __ADD_PVP
	 //PVP포인트 체크 20071122 mijin
	 if( pPC->GetPVPPoint() < iReqPpt) return false;
#endif
	//----------------------------------------------------------------------------
	//	Material Item 에 관한 작업.
	//

	ITEM MaterialItem[MAX_NPC_REWARD_REQITEM_TOT] = {0,};
	CItemInfo *pMaterialItemInfo[MAX_NPC_REWARD_REQITEM_TOT]	= {0,}; // 소모아이템
	DBPCItem	tNewMaterial[MAX_NPC_REWARD_REQITEM_TOT] = {0,	}; // 소모아이템

	for(int i=0; i <iReqItemCount; ++i)
	{
		// 1. Material Item 가져오기
		pPC->MakeItem(tTrashItem[i].iContainerSlot.ContainerType, tTrashItem[i].iContainerSlot.SlotIndex, MaterialItem[i]);

		// 2. Material Item 조건 체크
		if( stReqItem[i].iItemID != MaterialItem[i].iItemID ) return false;
		if( stReqItem[i].iItemCount > MaterialItem[i].iStackCount ) return false;
		if( MaterialItem[i].iItemNo == 0 || MaterialItem[i].iItemID == 0 || MaterialItem[i].iStackCount <= 0 ) return false;
		pMaterialItemInfo[i] = GetItemInfoManager()->GetInfo(MaterialItem[i].iItemID);
		if(!pMaterialItemInfo[i]) return DEFAULT_ERROR_ID;
		if(0 < pMaterialItemInfo[i]->m_iTimeType && 0 >= MaterialItem[i].iLifeTime) return false;
		if(!pPC->MakeContainerSlotItemForTrash(1, &tTrashItem[i], &tNewMaterial[i]))	return false;
	}


	__int64 iResultGMoney = pPC->GetMoney() + iRewardEly - iReqEly;
#ifdef __USE_SAFE_ELY
	if(UNSAFE_ELY(iResultGMoney))
#else
	if( iResultGMoney > MAX_MONEY)
#endif
	{
		return false;
	}
#ifdef __ADD_PVP
	__int64 iResultGPpt = pPC->GetPVPPoint() - iReqPpt; // 20071122 mijin 소비pvp포인트 추가
#endif

	//// DB Sending
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return false;

	pMsg->Init(NPC_SD_REWARD);
	*pMsg << pPC->GetUserID();
	*pMsg << pPC->GetCharID();
	*pMsg << iResultGMoney;
	*pMsg << iRewardItemCount;
	pMsg->PushBack(stRewardItem, sizeof(DBPCItem)*iRewardItemCount);
	*pMsg << iReqItemCount;
	pMsg->PushBack(tTrashItem,sizeof(TRASH_ITEM)*iReqItemCount);
	pMsg->PushBack(tNewMaterial,sizeof(DBPCItem)*iReqItemCount);
#ifdef __ADD_PVP
	*pMsg << iResultGPpt; // 20071122 mijin 소비pvp포인트 추가
#endif
	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		return false;
	}
	pPC->SetBlock();

	return true;
}

void CPCMain::Proc_NPC_DS_REWARD(CPC* pPC, __int64 iGMoney, int NumOfItem, DBPCItem tDBPCItem[], int iNumOfTrash, DBPCItem DBTrashItem[], TRASH_ITEM tTrashItem[], int iPVPPoint)
{
	CONTAINER_ITEM		tContainerItem[4];
	ZeroMemory(tContainerItem, sizeof(CONTAINER_ITEM)*4);

	// 아이템 주기
	for(int i = 0; i< NumOfItem ; ++i)
	{
		int iCreateCount = tDBPCItem[i].ItemData.iStackCount;

		CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(tDBPCItem[i].ItemData.iItemID);
		if(pItemInfo)
		{
			CItem *pItem = pPC->GetItem((CONTAINER_TYPE)tDBPCItem[i].ContainerInfo.ContainerType, (UINT8)tDBPCItem[i].ContainerInfo.SlotIndex);
			if(pItem)
			{
				// 갱신.
				if(pItem->GetItemNo() == tDBPCItem[i].ItemData.iItemNo)
				{	
					iCreateCount = iCreateCount - pItem->GetStackNow();
				}
#ifdef __EVENT_LOG
				Logging_Event(pPC, &pItemInfo->m_EventCheck, iCreateCount);
#endif
			}

			if(pPC->SetItemInfo(&tDBPCItem[i]))
			{
				if(pItemInfo->m_bCash)
				{
					LoggingUpgradeItem(pPC, & tDBPCItem[i].ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_NPC_REWARD_CREATE, iCreateCount, NULL, true, false, true);
				}
				else
				{
					LoggingUpgradeItem(pPC, &tDBPCItem[i].ItemData, COSPPacket4Log::LOGTYPE_ITEM::NPC_REWARD_CREATE, iCreateCount, NULL,true, false, false);
				}
			}
		}
		pPC->MakeContainerItem((CONTAINER_TYPE)tDBPCItem[i].ContainerInfo.ContainerType, (UINT8)tDBPCItem[i].ContainerInfo.SlotIndex, &tContainerItem[i]);
	}

	// 돈 처리
	pPC->SetMoney(iGMoney);

#ifdef __ADD_PVP
	// 20071128 mijin pvp포인트 처리
	pPC->SetPVPPoint(iPVPPoint);
#endif
	
	// 소모마이템 삭제 행위
	for(int i = 0; i < iNumOfTrash; ++i )
	{
		CItemInfo *pUseItemInfo = GetItemInfoManager()->GetInfo(DBTrashItem[i].ItemData.iItemID);
		if(!pUseItemInfo) return ;

		if(pPC->TrashItem(tTrashItem[i].iContainerSlot.ContainerType,tTrashItem[i].iContainerSlot.SlotIndex,tTrashItem[i].iCount))
		{
			// 캐쉬아이템 파괴 가능하도록 설정 2007/01/16
			if(pUseItemInfo->m_bCash)
				LoggingUpgradeItem(pPC, &DBTrashItem[i].ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_NPC_REWARD_MATERIAL, tTrashItem[i].iCount, NULL, true, true, true);
			else
				LoggingUpgradeItem(pPC, &DBTrashItem[i].ItemData, COSPPacket4Log::LOGTYPE_ITEM::NPC_REWARD_MATERIAL,tTrashItem[i].iCount, NULL, true, true, false);
		}
	}

	CPacketComposer packet(NPC_SC_REWARD);
	packet << pPC->GetGUID();
	packet << (GLOBAL_STRING_ID)0;
	packet << iGMoney;
	packet << (UINT8)iNumOfTrash;
	packet.PushBack(tTrashItem, sizeof(TRASH_ITEM)*iNumOfTrash);
	packet << (UINT8)NumOfItem;
	packet.PushBack(tContainerItem, sizeof(CONTAINER_ITEM)*NumOfItem);
	packet << iPVPPoint; // 20071128 mijin current pvp포인트
	SENDPACKET2(pPC, packet);
}