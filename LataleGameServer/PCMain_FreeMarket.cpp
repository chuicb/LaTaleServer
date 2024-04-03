//PCMain_FreeMarket.cpp

#include "StdAfx.h"
#include "pcmain.h"
#include "../LataleGameLogic/EventManager.h"

#include "PC.h"
#include "PCManager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern int g_iServerType;

// 개인상점 열기
//FREEMARKET_SC_OPEN,		// 주변에 브로드캐스트해야함
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;		// 에러아이디(0이면 에러없음)
// UINT8			byType;			// 상점타입
// char				szFMName[FM_MAX_NAME+1]; // 상점명
void CPCMain::SendPacket_FREEMARKET_SC_OPEN(CPC* pPC, GLOBAL_STRING_ID ErrorID, UINT8 byType, char* pszFMName)
{
	CPacketComposer objPacket(FREEMARKET_SC_OPEN);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(ErrorID);
	if(0 == ErrorID)	// 성공이면 주변에 브로드캐스팅합니다.
	{
		objPacket.PushBack(byType);
		if(pszFMName) objPacket.PushBack(pszFMName, FM_MAX_NAME+1);
		SendPacketToAroundRegions(pPC, objPacket);
	}
	else				// 실패면 본인에게만 송신합니다.
	{
		SENDPACKET2(pPC, objPacket);
	}
}

// 개인상점 닫기
//FREEMARKET_SC_CLOSE,	// 주변에 브로드캐스트해야함
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;		// 에러아이디(0이면 에러없음)
void CPCMain::SendPacket_FREEMARKET_SC_CLOSE(CPC* pPC, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer objPacket(FREEMARKET_SC_CLOSE);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(ErrorID);
	if(0 == ErrorID)	// 성공이면 주변에 브로드캐스팅합니다.
	{
		SendPacketToAroundRegions(pPC, objPacket);
	}
	else				// 실패면 본인에게만 송신합니다.
	{
		SENDPACKET2(pPC, objPacket);
	}
}

// 개인상점에 들어가기
//FREEMARKET_SC_IN,
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;		// 에러아이디(0이면 에러없음)
// int				iCnt;			// 판매아이템 개수
// FM_VIEWITEM		stFM_ViewItem;	// 판매아이템 정보
// ...								// 판매아이템 개수만큼
void CPCMain::SendPacket_FREEMARKET_SC_IN(CPC* pPC, GLOBAL_STRING_ID ErrorID, int iCnt, FM_VIEWITEM arrFM_ViewItem[])
{
	CPacketComposer objPacket(FREEMARKET_SC_IN);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(ErrorID);
	if(0 == ErrorID)
	{
		objPacket.PushBack(iCnt);
		for(int i=0; i<iCnt; i++)
			objPacket.PushBack(&arrFM_ViewItem[i], sizeof(FM_VIEWITEM));
	}
	SENDPACKET2(pPC, objPacket);
}

// 개인상점에서 나가기
//FREEMARKET_SC_OUT,
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
void CPCMain::SendPacket_FREEMARKET_SC_OUT(CPC* pPC)
{
	CPacketComposer objPacket(FREEMARKET_SC_OUT);
	objPacket.PushBack(pPC->GetGUID());
	SENDPACKET2(pPC, objPacket);
}

// 개인상점에서 물건 사기
//FREEMARKET_SC_BUY,	// 에러일때는 당사자에게만 보내고 성공일때는 손님들 모두에게 보내서 판매아이템목록을 갱신하게 합니다.
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;		// 에러아이디(0이면 에러없음)
// FM_ITEM			stFM_Item;		// 판매된 아이템 정보
void CPCMain::SendPacket_FREEMARKET_SC_BUY(CPC* pPC, GU_ID BuyerGUID, GLOBAL_STRING_ID ErrorID, FM_ITEM* pFM_Item)
{
	CPacketComposer objPacket(FREEMARKET_SC_BUY);
	objPacket.PushBack(BuyerGUID);
	objPacket.PushBack(BuyerGUID);
	objPacket.PushBack(ErrorID);
	if(0 == ErrorID)
	{
		objPacket.PushBack(pFM_Item, sizeof(FM_ITEM));
	}
	SENDPACKET2(pPC, objPacket);
}

// 개인상점에서 물건 사기(DB)
//FREEMARKET_SD_BUY = 871,
// USERID			ActUserID;		// Buyer User의 DB키
// CHARID			ActCharID;		// Buyer PC의 DB키
// UINT64			uiActMoney;		// Buyer PC의 Money(변경후)
// DBPCItem			stActDBPCItem;	// Buyer PC의 DB저장용아이템 정보
// USERID			RcvUserID;		// Seller User의 DB키
// CHARID			RcvCharID;		// Seller PC의 DB키
// UINT64			uiRcvMoney;		// Seller PC의 Money(변경후)
void CPCMain::SendPacket_FREEMARKET_SD_BUY(CPC* pActPC, UINT64 uiActMoney, DBPCItem* pActDBPCItem, CPC* pRcvPC, UINT64 uiRcvMoney)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(FREEMARKET_SD_BUY);
	pMsg->PushBack(pActPC->GetUserID());
	pMsg->PushBack(pActPC->GetCharID());
	pMsg->PushBack(uiActMoney);
	pMsg->PushBack(pActDBPCItem, sizeof(DBPCItem));
	pMsg->PushBack(pRcvPC->GetUserID());
	pMsg->PushBack(pRcvPC->GetCharID());
	pMsg->PushBack(uiRcvMoney);
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.05.16 dhpark
// Note		: 개인상점 열기
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_FREEMARKET_CS_OPEN(CPC* pPC, UINT8 byType, char* pszFMName, int iCnt, FM_SELLITEM arrFM_SellItem[])
{
	// 상태 검사
	if(!pPC->CheckDoing(DOING_PLAY))
	{
		//char szError[512] = {0,};
		//sprintf(szError, "Proc_FREEMARKET_CS_OPEN() -- if(!pPC->CheckDoing(DOING_PLAY))\n");
		//SC_ERROR(szError);
		//sprintf(szError, "    Name = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		//SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_OPEN(pPC, DEFAULT_ERROR_ID, 0, NULL);
		return;
	}

	// 맵속성으로 막힘.
	//// 2007.12.11 dhpark 자신이 PVP서버에 있는지 검사
	//if(PEERTYPE_SERVER_PS == g_iServerType)
	//{
	//	// GLOBAL_STRING_ID 51000021 : 격투장에 있는 캐릭터들은 사용할 수 없습니다.
	//	SendPacket_FREEMARKET_SC_OPEN(pPC, 51000021, 0, NULL); // 요청자에게 송신
	//	return;
	//}

	// 죽었는지 검사
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_OPEN() -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_OPEN(pPC, DEFAULT_ERROR_ID, 0, NULL);
		return;
	}

	// 액션 상태 검사
	UINT64 uiAction = ACTION_USERSHOP;
	if(!pPC->GetCoordPhysics()->IsActionChange(uiAction))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_OPEN() -- if(!pPC->GetCoordPhysics()->IsActionChange(ACTION_USERSHOP)) \n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d] \n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_OPEN(pPC, DEFAULT_ERROR_ID, 0, NULL);
		return;
	}

	FMINFO* pFMInfo = GetFreeMarketInfoList()->Find(byType);
	if(!pFMInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_OPEN() -- if(!pFMInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d], byType = %d \n", pPC->GetName(), pPC->GetCharID(), byType);
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_OPEN(pPC, DEFAULT_ERROR_ID, 0, NULL);
		return;
	}

	// FreeMarket Require 검사
	// 2006.11.09 dhpark LDT에서 로딩할때 REQUIRE_CMD 형태로 로딩하여 직접 사용하게 수정합니다.
	if(pPC->CheckRequire(pFMInfo->arrRequire, pFMInfo->iTotalCnt_Require) < LT_COMMAND_NO_ERR)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_OPEN() -- if(pPC->CheckRequire(pFMInfo->arrRequire, pFMInfo->iTotalCnt_Require) < LT_COMMAND_NO_ERR) \n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d], byType = %d \n", pPC->GetName(), pPC->GetCharID(), byType);
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_OPEN(pPC, DEFAULT_ERROR_ID, 0, NULL);
		return;
	}

	// (2008-06-02) - hoony 클라이언트에서만 검사해도 동시 생성의 경우 외엔 겹치지 않을 것으로 예상되어 삭제합니다. - Complain 시 복구될 수 있음.
	// 다른 개인상점과의 거리검사(거리가 너무 가까우면 에러)
	//if(!CheckOtherFM(pPC, pFMInfo))
	//{
	//	char szError[512] = {0,};
	//	sprintf(szError, "Proc_FREEMARKET_CS_OPEN() -- if(!CheckOtherFM(pPC, pFMInfo)) \n");
	//	SC_ERROR(szError);
	//	sprintf(szError, "    Name = %s[%d] \n", pPC->GetName(), pPC->GetCharID());
	//	SC_ERROR(szError);

	//	// 다른 개인 상점과 너무 가까운 곳에는 개설하실 수 없습니다.
	//	SendPacket_FREEMARKET_SC_OPEN(pPC, 12000008, 0, NULL);
	//	return;
	//}

	CFreeMarket* pFM = pPC->GetFreeMarket();
	if(!pFM)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_OPEN() -- if(!pFM) \n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_OPEN(pPC, DEFAULT_ERROR_ID, 0, NULL);
		return;
	}

	// 개인상점 초기화
	pFM->Init(byType, pFMInfo->byPageCnt*FM_BASE_SELLITEM);

	// 상점명의 길이검사
	pszFMName[FM_MAX_NAME] = 0;
	if(FM_MIN_NAME > strlen(pszFMName))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_OPEN() -- if(FM_MIN_NAME > strlen(pszFMName)) \n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d], pszFMName = %s\n", pPC->GetName(), pPC->GetCharID(), pszFMName);
		SC_ERROR(szError);

		// 간판의 문장 길이가 너무 짧습니다.
		SendPacket_FREEMARKET_SC_OPEN(pPC, 12000002, 0, NULL);
		return;
	}

	// 상점명 저장
	pFM->SetName(pszFMName);

	// 올린 아이템 수 검사
	if(0 >= iCnt || pFM->GetMaxSlotCnt() < iCnt)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_OPEN() -- if(0 >= iCnt || pFM->GetMaxSlotCnt() < iCnt))\n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d], iCnt = %d, iMaxSlotCnt = %d\n", pPC->GetName(), pPC->GetCharID(), iCnt, pFM->GetMaxSlotCnt());
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_OPEN(pPC, DEFAULT_ERROR_ID, 0, NULL);
		return;
	}

	// 올린 아이템을 하나씩 검사하고 개인상점에 추가
	for(int i=0; i<iCnt; i++)
	{
		// 올린 슬롯이 비어있는지 검사
		if(!pFM->CheckBlankSlot(arrFM_SellItem[i].stFM_Item.bySlot))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_FREEMARKET_CS_OPEN() -- if(!pFM->CheckBlankSlot())\n");
			SC_ERROR(szError);
			sprintf(szError, "    Name = %s[%d], bySlot = %d\n", pPC->GetName(), pPC->GetCharID(), arrFM_SellItem[i].stFM_Item.bySlot);
			SC_ERROR(szError);

			SendPacket_FREEMARKET_SC_OPEN(pPC, DEFAULT_ERROR_ID, 0, NULL);
			return;
		}

		// 이미 올린 아이템을 또 올렸는지 검사
		if(pFM->CheckUsedInven(arrFM_SellItem[i].stInvenSlotInfo))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_FREEMARKET_CS_OPEN() -- if(!pFM->CheckUsedInven())\n");
			SC_ERROR(szError);
			sprintf(szError, "    Name = %s[%d], ContainerType = %d, SlotIndex = %d\n", pPC->GetName(), pPC->GetCharID(), arrFM_SellItem[i].stInvenSlotInfo.ContainerType, arrFM_SellItem[i].stInvenSlotInfo.SlotIndex);
			SC_ERROR(szError);

			SendPacket_FREEMARKET_SC_OPEN(pPC, DEFAULT_ERROR_ID, 0, NULL);
			return;
		}

		// 돈 검사
		if(FM_MIN_PRICE > arrFM_SellItem[i].stFM_Item.uiPrice
			|| MAX_MONEY < arrFM_SellItem[i].stFM_Item.uiPrice)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_FREEMARKET_CS_OPEN() -- if(FM_MIN_PRICE > arrFM_SellItem[i].stFM_Item.uiPrice...\n");
			SC_ERROR(szError);
			sprintf(szError, "    Name = %s[%d], uiPrice = %I64u\n", pPC->GetName(), pPC->GetCharID(), arrFM_SellItem[i].stFM_Item.uiPrice);
			SC_ERROR(szError);

			SendPacket_FREEMARKET_SC_OPEN(pPC, DEFAULT_ERROR_ID, 0, NULL);
			return;
		}

		// 아이템클래스 검사
		ITEM stItem = {0,};
		CItem* pItem = pPC->GetItem(arrFM_SellItem[i].stInvenSlotInfo.ContainerType, arrFM_SellItem[i].stInvenSlotInfo.SlotIndex);
		if(!pItem)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_FREEMARKET_CS_OPEN() -- if(!pItem)\n");
			SC_ERROR(szError);
			sprintf(szError, "    Name = %s[%d], ContainerType = %d, SlotIndex = %d\n", pPC->GetName(), pPC->GetCharID(), arrFM_SellItem[i].stInvenSlotInfo.ContainerType, arrFM_SellItem[i].stInvenSlotInfo.SlotIndex);
			SC_ERROR(szError);

			SendPacket_FREEMARKET_SC_OPEN(pPC, DEFAULT_ERROR_ID, 0, NULL);
			return;
		}

		// 아이템구조체 가져오기
		if(!pItem->MakeITEM(&stItem))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_FREEMARKET_CS_OPEN() -- if(!pItem->MakeITEM(&stItem))\n");
			SC_ERROR(szError);
			sprintf(szError, "    Name = %s[%d], ContainerType = %d, SlotIndex = %d\n", pPC->GetName(), pPC->GetCharID(), arrFM_SellItem[i].stInvenSlotInfo.ContainerType, arrFM_SellItem[i].stInvenSlotInfo.SlotIndex);
			SC_ERROR(szError);

			SendPacket_FREEMARKET_SC_OPEN(pPC, DEFAULT_ERROR_ID, 0, NULL);
			return;
		}

		// 올린 아이템정보와 인벤의 아이템정보가 같은지 검사
		if(stItem.iItemID != arrFM_SellItem[i].stFM_Item.uiItemID)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_FREEMARKET_CS_OPEN() -- if(stItem.iItemID != arrFM_SellItem[i].stFM_Item.uiItemID)\n");
			SC_ERROR(szError);
			sprintf(szError, "    Name = %s[%d], iInvenItemID = %u, uiSellItemID = %u\n", pPC->GetName(), pPC->GetCharID(), stItem.iItemID, arrFM_SellItem[i].stFM_Item.uiItemID);
			SC_ERROR(szError);

			SendPacket_FREEMARKET_SC_OPEN(pPC, DEFAULT_ERROR_ID, 0, NULL);
			return;
		}

		// 아이템정보 검사
		CItemInfo *pInfo = GetItemInfoManager()->GetInfo(pItem->GetItemID());
		if(!pInfo)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_FREEMARKET_CS_OPEN() -- if(!pInfo)\n");
			SC_ERROR(szError);
			sprintf(szError, "    Name = %s[%d], ItemID = %d\n", pPC->GetName(), pPC->GetCharID(), pItem->GetItemID());
			SC_ERROR(szError);

			SendPacket_FREEMARKET_SC_OPEN(pPC, DEFAULT_ERROR_ID, 0, NULL);
			return;
		}

		// 아이템검사(트레이드가능여부검사)
		if(!pInfo->CheckAvailable(ITEM_AVAILABLE_TRADE))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_FREEMARKET_CS_OPEN() -- if(!pInfo->CheckAvailable(ITEM_AVAILABLE_TRADE))\n");
			SC_ERROR(szError);
			sprintf(szError, "    Name = %s[%d], ItemID = %d\n", pPC->GetName(), pPC->GetCharID(), pItem->GetItemID());
			SC_ERROR(szError);

			SendPacket_FREEMARKET_SC_OPEN(pPC, DEFAULT_ERROR_ID, 0, NULL);
			return;
		}

		// 아이템검사(시간제아이템거래불가)
		if(pInfo->m_iTimeType > 0)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_FREEMARKET_CS_OPEN() -- if(pInfo->m_iTimeType > 0) \n");
			SC_ERROR(szError);
			sprintf(szError, "    Name = %s[%d], ItemID = %d, m_iTimeType = %d \n", pPC->GetName(), pPC->GetCharID(), pItem->GetItemID(), pInfo->m_iTimeType);
			SC_ERROR(szError);

			SendPacket_FREEMARKET_SC_OPEN(pPC, DEFAULT_ERROR_ID, 0, NULL);
			return;
		}

		// 컨테이너정보 검사
		CContainer* pContainer = pPC->GetContainer(arrFM_SellItem[i].stInvenSlotInfo.ContainerType);
		if(!pContainer)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_FREEMARKET_CS_OPEN() -- if(!pContainer)\n");
			SC_ERROR(szError);
			sprintf(szError, "    Name = %s[%d], ContainerType = %d\n", pPC->GetName(), pPC->GetCharID(), arrFM_SellItem[i].stInvenSlotInfo.ContainerType);
			SC_ERROR(szError);

			SendPacket_FREEMARKET_SC_OPEN(pPC, DEFAULT_ERROR_ID, 0, NULL);
			return;
		}

		// 트레이드가능한 컨테이너인지 검사
		if(!pContainer->CheckAvailable(CONTAINER_AVAILABLE_TRADE))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_FREEMARKET_CS_OPEN() -- if(!pContainer->CheckAvailable(CONTAINER_AVAILABLE_TRADE))\n");
			SC_ERROR(szError);
			sprintf(szError, "    Name = %s[%d], ContainerType = %d\n", pPC->GetName(), pPC->GetCharID(), arrFM_SellItem[i].stInvenSlotInfo.ContainerType);
			SC_ERROR(szError);

			SendPacket_FREEMARKET_SC_OPEN(pPC, DEFAULT_ERROR_ID, 0, NULL);
			return;
		}

		// 개인상점에 추가
		FM_CHECKITEM stFM_CheckItem = {0,};
		memcpy(&stFM_CheckItem.stFM_Item, &arrFM_SellItem[i].stFM_Item, sizeof(FM_ITEM));
		memcpy(&stFM_CheckItem.stInvenSlotInfo, &arrFM_SellItem[i].stInvenSlotInfo, sizeof(CONTAINER_SLOT));
		memcpy(&stFM_CheckItem.stItem, &stItem, sizeof(ITEM));
		pPC->MakeContainerDBItem(arrFM_SellItem[i].stInvenSlotInfo.ContainerType, arrFM_SellItem[i].stInvenSlotInfo.SlotIndex, &stFM_CheckItem.stDBPCItem);

		if(!pFM->SetItem(&stFM_CheckItem))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_FREEMARKET_CS_OPEN() -- if(!pFM->SetItem())\n");
			SC_ERROR(szError);
			sprintf(szError, "    Name = %s[%d], bySlot = %d\n", pPC->GetName(), pPC->GetCharID(), stFM_CheckItem.stFM_Item.bySlot);
			SC_ERROR(szError);

			SendPacket_FREEMARKET_SC_OPEN(pPC, DEFAULT_ERROR_ID, 0, NULL);
			return;
		}
	}

	// 상태설정
	pPC->SetDoing(DOING_FMOPEN);

	// 액션 상태 설정
	pPC->SetRevAttackIndex(pFMInfo->byMotion);
	pPC->SetAction(ACTION_USERSHOP);

	// 성공패킷송신
	SendPacket_FREEMARKET_SC_OPEN(pPC, 0, byType, pszFMName);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.05.16 dhpark
// Note		: 개인상점 닫기
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_FREEMARKET_CS_CLOSE(CPC* pPC)
{
	// 상태 검사
	if(!pPC->CheckDoing(DOING_FMOPEN))
	{
		//char szError[512] = {0,};
		//sprintf(szError, "Proc_FREEMARKET_CS_CLOSE() -- if(!pPC->CheckDoing(DOING_FMOPEN))\n");
		//SC_ERROR(szError);
		//sprintf(szError, "    Name = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		//SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_CLOSE(pPC, DEFAULT_ERROR_ID);
		return;
	}

	// 액션 상태 해제
	pPC->SetAction(ACTION_STOP);

	// 상태 해제
	pPC->SetDoing(DOING_PLAY);

	SendPacket_FREEMARKET_SC_CLOSE(pPC, 0);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.05.16 dhpark
// Note		: 개인상점에 들어가기
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_FREEMARKET_CS_IN(CPC* pPC, GU_ID FMGUID)
{
	// 손님 검사
	// 상태 검사
	if(!pPC->CheckDoing(DOING_PLAY))
	{
		//char szError[512] = {0,};
		//sprintf(szError, "Proc_FREEMARKET_CS_IN() -- if(!pPC->CheckDoing(DOING_PLAY))\n");
		//SC_ERROR(szError);
		//sprintf(szError, "    Name = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		//SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_IN(pPC, DEFAULT_ERROR_ID, 0, NULL);
		return;
	}

	// 죽었는지 검사
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_IN() -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_IN(pPC, DEFAULT_ERROR_ID, 0, NULL);
		return;
	}

	// 상점주인 검사
	CPC* pFMPC = GetPCMgr()->Find(GetGUID2InstanceID(FMGUID));
	CLTAutoPtr<CPC> apFMPC(pFMPC);
	if(!pFMPC) // 상점주인 상태검사 : 로그아웃
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_IN() -- if(!pFMPC)\n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_IN(pPC, DEFAULT_ERROR_ID, 0, NULL);
		return;
	}

	// 상태 검사
	if(!pFMPC->CheckDoing(DOING_FMOPEN))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_IN() -- if(!pFMPC->CheckDoing(DOING_FMOPEN))\n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d], FMName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pFMPC->GetName(), pFMPC->GetCharID(), pFMPC->GetDoing());
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_IN(pPC, DEFAULT_ERROR_ID, 0, NULL);
		return;
	}

	// 죽었는지 검사
	if(pFMPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_IN() -- if(pFMPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d], FMName = %s[%d]\n", pPC->GetName(), pPC->GetCharID(), pFMPC->GetName(), pFMPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_IN(pPC, DEFAULT_ERROR_ID, 0, NULL);
		return;
	}

	// 개인상점과의 거리 검사
	if(!CheckInterval(pFMPC, pPC))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_IN() -- if(!CheckInterval()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d], FMName = %s[%d]\n", pPC->GetName(), pPC->GetCharID(), pFMPC->GetName(), pFMPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_IN(pPC, DEFAULT_ERROR_ID, 0, NULL);
		return;
	}

	CFreeMarket* pFM = pFMPC->GetFreeMarket();
	if(!pFM)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_IN() -- if(!pFM) \n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d], FMName = %s[%d]\n", pPC->GetName(), pPC->GetCharID(), pFMPC->GetName(), pFMPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_IN(pPC, DEFAULT_ERROR_ID, 0, NULL);
		return;
	}

	// 개인상점에 손님으로 등록
	if(!pFM->AddBuyer(pPC->GetID()))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_IN() -- if(!pFM->AddBuyer())\n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d], FMName = %s[%d]\n", pPC->GetName(), pPC->GetCharID(), pFMPC->GetName(), pFMPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_IN(pPC, DEFAULT_ERROR_ID, 0, NULL);
		return;
	}

	// 판매목록 가져오기
	FM_VIEWITEM arrFM_ViewItem[FM_MAX_SELLITEM] = {0,};
	int iCnt = pFM->GetViewItemList(arrFM_ViewItem);

	// 상태 설정
	pPC->SetDoing(DOING_FMIN);

	// 성공패킷송신
	SendPacket_FREEMARKET_SC_IN(pPC, 0, iCnt, arrFM_ViewItem);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.05.16 dhpark
// Note		: 개인상점에서 나가기
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_FREEMARKET_CS_OUT(CPC* pPC, GU_ID FMGUID)
{
	// 상태 검사
	if(!pPC->CheckDoing(DOING_FMIN))
	{
		//char szError[512] = {0,};
		//sprintf(szError, "Proc_FREEMARKET_CS_OUT() -- if(!pPC->CheckDoing(DOING_FMIN))\n");
		//SC_ERROR(szError);
		//sprintf(szError, "    Name = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		//SC_ERROR(szError);
		return;
	}

	// 상점주인이 상점을 닫았을때나 로그아웃을 했을때 클라이언트에서 감지하여 OUT패킷을 보내므로
	// 손님목록제거와 무관하게 상태를 변경해야합니다.
	// 상태 해제
	pPC->SetDoing(DOING_PLAY);

	// 상점주인 가져오기
	CPC* pFMPC = GetPCMgr()->Find(GetGUID2InstanceID(FMGUID));
	CLTAutoPtr<CPC> apFMPC(pFMPC);
	if(!pFMPC) return;

	// 상태 검사
	if(!pFMPC->CheckDoing(DOING_FMOPEN))
	{
		//char szError[512] = {0,};
		//sprintf(szError, "Proc_FREEMARKET_CS_OUT() -- if(!pFMPC->CheckDoing(DOING_FMOPEN))\n");
		//SC_ERROR(szError);
		//sprintf(szError, "    Name = %s[%d], FMName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pFMPC->GetName(), pFMPC->GetCharID(), pFMPC->GetDoing());
		//SC_ERROR(szError);
		return;
	}

	CFreeMarket* pFM = pFMPC->GetFreeMarket();
	if(!pFM)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_OUT() -- if(!pFM) \n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d], FMName = %s[%d]\n", pPC->GetName(), pPC->GetCharID(), pFMPC->GetName(), pFMPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 개인상점 손님목록에서 제거
	if(!pFM->DelBuyer(pPC->GetID()))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_OUT() -- if(!pFM->DelBuyer())\n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d], FMName = %s[%d]\n", pPC->GetName(), pPC->GetCharID(), pFMPC->GetName(), pFMPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 성공패킷송신
	SendPacket_FREEMARKET_SC_OUT(pPC);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.05.16 dhpark
// Note		: 개인상점에서 물건 사기
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_FREEMARKET_CS_BUY(CPC* pPC, GU_ID FMGUID, FM_ITEM* pFM_Item)
{
	// 손님 검사
	// 상태 검사
	if(!pPC->CheckDoing(DOING_FMIN))
	{
		//char szError[512] = {0,};
		//sprintf(szError, "Proc_FREEMARKET_CS_BUY() -- if(!pPC->CheckDoing(DOING_FMIN))\n");
		//SC_ERROR(szError);
		//sprintf(szError, "    Name = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		//SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_IN(pPC, DEFAULT_ERROR_ID, 0, NULL);
		return;
	}

	// 블록중인지 검사
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_BUY() -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_IN(pPC, DEFAULT_ERROR_ID, 0, NULL);
		return;
	}

	// 죽었는지 검사
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_BUY() -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_IN(pPC, DEFAULT_ERROR_ID, 0, NULL);
		return;
	}

	// 상점주인 검사
	CPC* pFMPC = GetPCMgr()->Find(GetGUID2InstanceID(FMGUID));
	CLTAutoPtr<CPC> apFMPC(pFMPC);
	if(!pFMPC) // 상점주인 상태검사 : 로그아웃
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_BUY() -- if(!pFMPC)\n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_BUY(pPC, pPC->GetGUID(), DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 상태 검사
	if(!pFMPC->CheckDoing(DOING_FMOPEN))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_BUY() -- if(!pFMPC->CheckDoing(DOING_FMOPEN))\n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d], FMName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pFMPC->GetName(), pFMPC->GetCharID(), pFMPC->GetDoing());
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_BUY(pPC, pPC->GetGUID(), DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 블록중인지 검사
	if(pFMPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_BUY() -- if(pFMPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d], FMName = %s[%d]\n", pPC->GetName(), pPC->GetCharID(), pFMPC->GetName(), pFMPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_IN(pPC, DEFAULT_ERROR_ID, 0, NULL);
		return;
	}

	// 죽었는지 검사
	if(pFMPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_BUY() -- if(pFMPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d], FMName = %s[%d]\n", pPC->GetName(), pPC->GetCharID(), pFMPC->GetName(), pFMPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_BUY(pPC, pPC->GetGUID(), DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 개인상점과의 거리 검사
	if(!CheckInterval(pFMPC, pPC))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_BUY() -- if(!CheckInterval()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d], FMName = %s[%d]\n", pPC->GetName(), pPC->GetCharID(), pFMPC->GetName(), pFMPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_BUY(pPC, pPC->GetGUID(), DEFAULT_ERROR_ID, NULL);
		return;
	}

	CFreeMarket* pFM = pFMPC->GetFreeMarket();
	if(!pFM)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_BUY() -- if(!pFM) \n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d], FMName = %s[%d]\n", pPC->GetName(), pPC->GetCharID(), pFMPC->GetName(), pFMPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_BUY(pPC, pPC->GetGUID(), DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 개인상점의 손님목록에 본인이 있는지 검사
	if(!pFM->FindBuyer(pPC->GetID()))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_BUY() -- if(!pFM->FindBuyer())\n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d], FMName = %s[%d]\n", pPC->GetName(), pPC->GetCharID(), pFMPC->GetName(), pFMPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_BUY(pPC, pPC->GetGUID(), DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 판매목록에 있는지 검사
	FM_CHECKITEM* pFM_CheckItem = pFM->GetItem(pFM_Item->bySlot);
	if(!pFM_CheckItem)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_BUY() -- if(!pFM_CheckItem)\n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d], FMName = %s[%d], bySlot = %d\n", pPC->GetName(), pPC->GetCharID(), pFMPC->GetName(), pFMPC->GetCharID(), pFM_Item->bySlot);
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_BUY(pPC, pPC->GetGUID(), DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 동일 아이템인지 검사
	if(pFM_CheckItem->stFM_Item.bySlot != pFM_Item->bySlot
		|| pFM_CheckItem->stFM_Item.byStackCount != pFM_Item->byStackCount
		|| pFM_CheckItem->stFM_Item.uiItemID != pFM_Item->uiItemID
		|| pFM_CheckItem->stFM_Item.uiPrice != pFM_Item->uiPrice)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_BUY() -- if(pFM_CheckItem->stFM_Item.bySlot != pFM_Item->bySlot ...\n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d], FMName = %s[%d], bySlot = %d\n", pPC->GetName(), pPC->GetCharID(), pFMPC->GetName(), pFMPC->GetCharID(), pFM_Item->bySlot);
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_BUY(pPC, pPC->GetGUID(), DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 돈 검사
	if(pPC->GetMoney() < pFM_CheckItem->stFM_Item.uiPrice
		|| pFMPC->GetMoney() > pFMPC->GetMoney() + pFM_CheckItem->stFM_Item.uiPrice
		|| MAX_MONEY < pFMPC->GetMoney() + pFM_CheckItem->stFM_Item.uiPrice)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_BUY() -- if(pPC->GetMoney() < pFM_CheckItem->stFM_Item.uiPrice ...\n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d], FMName = %s[%d], uiPrice = %I64u\n", pPC->GetName(), pPC->GetCharID(), pFMPC->GetName(), pFMPC->GetCharID(), pFM_CheckItem->stFM_Item.uiPrice);
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_BUY(pPC, pPC->GetGUID(), DEFAULT_ERROR_ID, NULL);
		return;
	}

	// DB용 데이터 가져오기
	DBPCItem arrDBPCItem[1] = {0,};
	memcpy(&arrDBPCItem[0], &pFM_CheckItem->stDBPCItem, sizeof(DBPCItem));

	// 여유슬롯검사 / 인벤의 아이템이 올린 아이템과 동일한지 검사
	if(!AvailableMoveItemsToOtherPlayer(pFMPC, 1, arrDBPCItem, pPC))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_CS_BUY() -- if(!AvailableMoveItemsToOtherPlayer())\n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d], FMName = %s[%d]\n", pPC->GetName(), pPC->GetCharID(), pFMPC->GetName(), pFMPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_FREEMARKET_SC_BUY(pPC, pPC->GetGUID(), DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 돈교환함수 호출
	if(0 < pFM_CheckItem->stFM_Item.uiPrice)
	{
		AddMoney(pPC, -pFM_CheckItem->stFM_Item.uiPrice);
		AddMoney(pFMPC, pFM_CheckItem->stFM_Item.uiPrice);
	}

	// Ely 거래 로그
	// 손님이 물건값으로 얼마를 상점주인에게 주었다는 식의 로그입니다.
	Log_Ely(pPC,COSPPacket4Log::LOGTYPE_ITEM::SELL_MARKET,pFM_CheckItem->stFM_Item.uiPrice,pFMPC);

	// *** 아이템교환을 하기전에 로그를 보내야합니다. 로그함수가 CItem*형을 원하므로 실제 변경한후에 로그를 남길수없습니다.
	// 아이템 로그
	CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(pFM_CheckItem->stFM_Item.uiItemID);
	if(pItemInfo && pItemInfo->m_bCash) 
		Logging_CashItem(pFMPC, &pFM_CheckItem->stItem, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_SELL_MARKET, pFM_CheckItem->stItem.iStackCount, 0,0, pPC->GetName());
	else
		Logging_Item(pFMPC, &pFM_CheckItem->stItem, COSPPacket4Log::LOGTYPE_ITEM::SELL_MARKET, pFM_CheckItem->stItem.iStackCount, pPC);

	// 아이템교환함수 호출
	MoveItemsToEmptySlot(pFMPC, 1, arrDBPCItem, pPC);

	// 판매된 물품을 목록에서 제거
	pFM->ClearItem(pFM_Item->bySlot);

	// DB저장
	// *** 주의 *** DB저장시는 교환이 완료된 상태의 데이터를 매개변수로 입력해야합니다.
	SendPacket_FREEMARKET_SD_BUY(pPC, pPC->GetMoney(), &arrDBPCItem[0], pFMPC, pFMPC->GetMoney());	// Send To DB

	// 성공패킷송신(상점주인과 손님들에게만 송신)
	SendPacket_FREEMARKET_SC_BUY(pFMPC, pPC->GetGUID(), 0, pFM_Item);	// 상점주인

	STL_BuyerList* pSTL = pFM->GetBuyerSTL();
	if(!pSTL) return;	// 있을수없는일
	for(STL_BuyerList_i it = pSTL->begin(); it != pSTL->end(); ++it)
	{
		UINT32 uiID = (*it);
		CPC* pSendPC = GetPCMgr()->Find(uiID);
		CLTAutoPtr<CPC> apSendPC(pSendPC);
		if(pSendPC)
		{
			SendPacket_FREEMARKET_SC_BUY(pSendPC, pPC->GetGUID(), 0, pFM_Item);	// 손님들(본인포함)
		}
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.05.16 dhpark
// Note		: 개인상점에서 물건 사기(DB)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_FREEMARKET_SD_BUY(USERID ActUserID, CHARID ActCharID, UINT64 uiActMoney, DBPCItem* pActDBPCItem, USERID RcvUserID, CHARID RcvCharID, UINT64 uiRcvMoney)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_SD_BUY() -- if(!pGameDB)\n");
		SC_ERROR(szError);
		assert(pGameDB);
		return;
	}

	if(!pGameDB->Ex_FreeMarket_Buy(ActUserID, ActCharID, uiActMoney, pActDBPCItem, RcvUserID, RcvCharID, uiRcvMoney))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_FREEMARKET_SD_BUY() -- if(!pGameDB->Ex_FreeMarket_Buy())\n");
		SC_ERROR(szError);
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.05.18 dhpark
// Note		: 개인상점 개설시 다른 개인상점과의 거리 검사
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckOtherFM(CPC* pPC, FMINFO* pFMInfo)
{
	if(!pPC) return false;
	int iSrcX, iSrcY, iSrcX1, iSrcY1, iSrcX2, iSrcY2;

	if(pFMInfo)
	{
		CPC* pTarget = NULL;
		UINT32 targetID = 0;
		UINT32 instanceID = pPC->GetID();
		UINT uiSrcStageID = pPC->GetStageID();
		UINT uiSrcMapGroupID = pPC->GetMapGroupID();
		iSrcX = my_ftol(pPC->GetPosX());
		iSrcY = my_ftol(pPC->GetPosY());
		iSrcX1 = (iSrcX + pFMInfo->iArea_Left < 0) ? 0 : iSrcX + pFMInfo->iArea_Left;
		iSrcY1 = (iSrcY + pFMInfo->iArea_Top < 0) ? 0 : iSrcY + pFMInfo->iArea_Top;
		iSrcX2 = (iSrcX + pFMInfo->iArea_Right < 0) ? 0 : iSrcX + pFMInfo->iArea_Right;
		iSrcY2 = (iSrcY + pFMInfo->iArea_Bottom < 0) ? 0 : iSrcY + pFMInfo->iArea_Bottom;

		CSynchMap* pSynchMap = NULL;
		pSynchMap = GetSynchManager()->GetSynchMap(pPC->GetStageID(),pPC->GetMapGroupID(),pPC->GetIndunID());
		if( pSynchMap == NULL )
			return false;

		UINT uiCurRegionID = pPC->GetRegionID();
		SynchRegionSet aroundRegions;
		OBJECT_LIST	vObjects = {0,};
		UINT16 pos = 0;

		pSynchMap->CalcAroundRegions(uiCurRegionID,aroundRegions,true);
		for(register int i=0;i<9;++i)
		{
			pSynchMap->GetBelongedObjects(aroundRegions.elements[i],CLASS_ID_AVATAR,vObjects);
			for(pos = vObjects.begin();pos < vObjects.end();++pos)
			{
				targetID = vObjects.uiObjectList[pos];

				if(targetID < 1 || instanceID == targetID) continue;
				pTarget = GetPCMgr()->Find(targetID);
				CLTAutoPtr<CPC> apPC2(pTarget);
				if(pTarget)
				{
					// 개인상점을 열고있는 중인지 검사
					if(!pTarget->CheckDoing(DOING_FMOPEN)) continue;

					// 개인상점 타입에 따른 개인상점 정보를 가져옵니다.
					FMINFO* pTargetFMInfo = GetFreeMarketInfoList()->Find(pTarget->GetFreeMarket()->GetType());
					if(!pTargetFMInfo) continue;

					// 거리계산
					UINT uiDstStageID = pTarget->GetStageID();
					UINT uiDstMapGroupID = pTarget->GetMapGroupID();
					if(uiSrcStageID == uiDstStageID && uiSrcMapGroupID == uiDstMapGroupID)
					{
						int iDstX = my_ftol(pTarget->GetPosX());
						int iDstY = my_ftol(pTarget->GetPosY());
						int iDstX1 = (iDstX + pTargetFMInfo->iArea_Left < 0) ? 0 : iDstX + pTargetFMInfo->iArea_Left;
						int iDstY1 = (iDstY + pTargetFMInfo->iArea_Top < 0) ? 0 : iDstY + pTargetFMInfo->iArea_Top;
						int iDstX2 = (iDstX + pTargetFMInfo->iArea_Right < 0) ? 0 : iDstX + pTargetFMInfo->iArea_Right;
						int iDstY2 = (iDstY + pTargetFMInfo->iArea_Bottom < 0) ? 0 : iDstY + pTargetFMInfo->iArea_Bottom;

						if(!(iSrcX1 >= iDstX2 || iSrcX2 <= iDstX1 || iSrcY1 >= iDstY2 || iSrcY2 <= iDstY1))
						{
							return false;
						}
					}
				}
			}
			vObjects.clear();
		}

//#ifdef __ADD_CHATROOM
//		for(register int i=0;i<9;++i)
//		{
//			pSynchMap->GetBelongedObjects(aroundRegions.elements[i],CLASS_ID_CHATROOM_OBJECT,vObjects);
//			for(pos = vObjects.begin();pos < vObjects.end();++pos)
//			{
//				targetID = vObjects.uiObjectList[pos];
//
//				if(targetID < 1) continue;
//				CChatRoom_Object *pTarget = (CChatRoom_Object*)GetDynamicObjectManager()->Find(targetID);
//				CLTAutoPtr<CChatRoom_Object> apTarget(pTarget);
//				if(pTarget)
//				{
//					// 거리계산
//					UINT uiDstStageID = pTarget->GetStageID();
//					UINT uiDstMapGroupID = pTarget->GetMapGroupID();
//					if(uiSrcStageID == uiDstStageID && uiSrcMapGroupID == uiDstMapGroupID)
//					{
//						int iDstX = my_ftol(pTarget->GetPosX());
//						int iDstY = my_ftol(pTarget->GetPosY());
//						int iDstX1 = (iDstX + pTarget->Get_Left() < 0) ? 0 : iDstX + pTarget->Get_Left();
//						int iDstY1 = (iDstY + pTarget->Get_Top() < 0) ? 0 : iDstY + pTarget->Get_Top();
//						int iDstX2 = (iDstX + pTarget->Get_Right() < 0) ? 0 : iDstX + pTarget->Get_Right();
//						int iDstY2 = (iDstY + pTarget->Get_Bottom() < 0) ? 0 : iDstY + pTarget->Get_Bottom();
//
//						if(!(iSrcX1 >= iDstX2 || iSrcX2 <= iDstX1 || iSrcY1 >= iDstY2 || iSrcY2 <= iDstY1))
//						{
//							return false;
//						}
//					}
//				}
//			}
//			vObjects.clear();
//		}
//#endif
	}

	return true;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.05.22 dhpark
// Note		: 개인상점을 오픈한 상태이면 상점명을 송신
//			: 로직상태를 안쓰고 액션으로 검사하는 이유는 클라이언트에서도 
//			: 액션으로 검사하여 상점명을 가져오기 때문입니다.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::MakeFreeMarketPacket(CCharacter *pChar, CPacketComposer &packet)
{
	CPC* pPC = (CPC*)pChar;
	if(!pPC) return;

	// 개인상점오픈액션 상태인지 검사.
	if(ACTION_USERSHOP != pPC->GetCurAction()) return;
	
	packet.PushBack(pPC->GetFreeMarket()->GetType());
	packet.PushBack(pPC->GetFreeMarket()->GetName(), sizeof(char)*(FM_MAX_NAME+1));
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.06.01 dhpark
// Note		: 맵그룹의 타입 검사
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckMapGroupType(UINT uiStageID, UINT uiMapGroupID, int iMapGroupType, UINT32 uiIndunID)
{
	CSynchMap* pSynchMap = GetSynchManager()->GetSynchMap(uiStageID, uiMapGroupID, uiIndunID);
	if(!pSynchMap || !pSynchMap->IsMapGroupType(iMapGroupType))
	{
		return false;
	}
	return true;
}
