#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"
#include "pcmain.h"

#include "../LataleGameLogic/Localize.h"
#include "../LataleGameLogic/GlobalSys.h"
#include "../LataleGameLogic/LotteryManager.h"

#include "Thread_DynamicLoading.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern CThread_DynamicLoading* g_pThread_DynamicLoading;

void CPCMain::ProcessLottery()
{
	// 거의 다른 명령어에 의해서 스레드가 이용중인 상태...  
	if(g_pThread_DynamicLoading)
	{
		TCHAR szError[1000];
		sprintf(szError, "CLotteryManager::Process() g_pThread_DynamicLoading (true)\n" );
		SC_ERROR(szError);

		//assert(false && "Already the thread was created.");
		return ;
	}

	g_pThread_DynamicLoading = new CThread_DynamicLoading;
	if(!g_pThread_DynamicLoading)
	{
		TCHAR szError[1000];
		sprintf(szError, "CLotteryManager::Process() g_pThread_DynamicLoading (NULL)");
		SC_ERROR(szError);

		assert(false && "g_pThread_DynamicLoading == NULL");
		return ;
	}

	CDynamicLoadingJobMsg* pMsg = g_pThread_DynamicLoading->GetJobMsg();
	pMsg->Init(2); // 1: Cashshop 2: 뽑기

	if(!g_pThread_DynamicLoading->Create())
	{
		Log_WriteToFile(CLogManager2::LOG_START,"CThread_DynamicLoading::Create(LOTTERY) : %s",STRING_FAILED);
		assert(false && "g_pThread_DynamicLoading->Create() was failed.");
		return ;
	}
	else
		Log_WriteToFile(CLogManager2::LOG_START,"CThread_DynamicLoading::Create(%d,LOTTERY) : %s",g_pThread_DynamicLoading->GetThreadID(),STRING_OK);

	g_pThread_DynamicLoading->Run();
}

// 업데이트 버튼
int CPCMain::Proc_LOTTERY_CS_UPDATE(CPC* pPC, UINT32 iVer)
{
	if(!pPC) return ErrFatalError;

	GLOBAL_STRING_ID iErrorMsg = 0;

	// 상태/블록/죽음 검사
	if(!pPC->CheckDoing(DOING_PLAY) || pPC->IsBlock() || pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_LOTTERY_CS_UPDATE-- if(!pPC->CheckDoing(DOING_PLAY | DOING_RCVTRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d, IsBlock() = %d, IsDead() = %d  \n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing(), pPC->IsBlock(), pPC->IsDead());
		SC_ERROR(szError);
		iErrorMsg = DEFAULT_ERROR_ID;
	}
	else if( GetLocalizationManager()->GetFlag(LOCAL_DEFINE_LOTTERY_DISABLE))
	{
		iErrorMsg = DEFAULT_ERROR_ID;
	}
	else if(GetLotteryManager()->GetStatus() == 0)	// 데이타 로딩중
	{
		iErrorMsg = 13001005;
	}
	else if(GetLotteryManager()->GetStatus() == 2) // 게임 종료
	{
		iErrorMsg = 13001006;
	}


	SendPacket_LOTTERY_SC_UPDATE(pPC, iErrorMsg, iVer);

	return 0;
}

void CPCMain::SendPacket_LOTTERY_SC_UPDATE(CPC* pPC, GLOBAL_STRING_ID iErrorMsg, UINT32 iOldVer)
{
	// GU_ID			ObjectGUID;							// 게임오브젝트아이디
	// GLOBAL_STRING_ID	ErrorID;							// 에러아이디
	// UINT32			iVer;								// ErrorID가 0 경우만 전송
	// UINT16			iLotteryCount;						// ErrorID가 0 경우만 전송
	// UINT8			iNumOfLotteryBoard;					// ErrorID가 0 경우만 전송
	// UINT32			iLotteryBoard[iNumOfLotteryBoard];					// ErrorID가 0 경우만 전송
	// UINT8			iNumOfRewardInfo;
	// LOTTERY_REWARD	RewardInfo[iNumOfRewardInfo];	

	CPacketComposer packet(LOTTERY_SC_UPDATE);
	packet << pPC->GetGUID();
	packet << iErrorMsg;
	if(!iErrorMsg)
	{
		packet << GetLotteryManager()->GetVersion();
		packet << GetLotteryManager()->GetLotteryCount();
		packet << GetLotteryManager()->GetBoardLength();
		packet.PushBack(GetLotteryManager()->GetBoard(), GetLotteryManager()->GetBoardLength()*sizeof(UINT32)) ;
		if(iOldVer != GetLotteryManager()->GetVersion())
		{
			packet << GetLotteryManager()->GetRankCount();
			packet.PushBack(GetLotteryManager()->GetReward(), GetLotteryManager()->GetRankCount()*sizeof(LOTTERY_REWARD));
		}
		else
		{
			packet << (UINT8)0;
		}
	}
	SENDPACKET2(pPC, packet);
}

// 뽑기
GLOBAL_STRING_ID CPCMain::Proc_LOTTERY_CS_CHOICE(CPC* pPC, UINT32 iVer, UINT16 iIndex, TRASH_ITEM& tTrashItem, ITEMNO iUsingItemNo, int iUsingEly)
{
	if(!pPC) return ErrFatalError;

	GLOBAL_STRING_ID iErrorMsg = 0;

	if( GetLocalizationManager()->GetFlag(LOCAL_DEFINE_LOTTERY_DISABLE)) return DEFAULT_ERROR_ID;

	// PC 상태
	if(!pPC->CheckDoing(DOING_PLAY) || pPC->IsBlock() || pPC->IsDead()) return DEFAULT_ERROR_ID;

	// 인벤별 빈칸없으면 실패
	if(!pPC->CheckEmptySlotInInventory(1)) 
	{
		SC_ERROR("There is no EmptySlot In Some Inventory\n");
		return DEFAULT_ERROR_ID;
	}
	// 이미 뽑힌경우
	if( GetLotteryManager()->CheckChoice(iIndex))  return 13001004;

	// 돈소모 관련 돈부족 체크
	if( GET_GLOBAL_VALUE(LOGIC_VALUE_LOTTERY_ELY) != iUsingEly ) return 13001003; 

	if( pPC->GetMoney() < iUsingEly ) return 13001003;

	// 아이템 소모 관련
	bool bUseItem = false;
	CONTAINER_ITEM tSrcItem = {CONTAINER_TYPE_INVALID,0,0,};
	if(GET_GLOBAL_VALUE(LOGIC_VALUE_LOTTERY_ITEM))
	{
		tTrashItem.iCount = 1;
		// 들어온데이타 검증
		if(!iUsingItemNo) return 13001002;		// 우표아이템이 잘못되었습니다..

		// Item 검증
		if(!pPC->MakeContainerItem(tTrashItem.iContainerSlot.ContainerType, tTrashItem.iContainerSlot.SlotIndex,&tSrcItem)) return 13001002;		// 우표아이템이 잘못되었습니다.
		if(tSrcItem.Item.iStackCount<=0 || tSrcItem.Item.iItemNo == 0 || tSrcItem.Item.iItemNo != iUsingItemNo) return 13001002;		// 우표아이템이 잘못되었습니다.
		if(tSrcItem.Item.iItemID != GET_GLOBAL_VALUE(LOGIC_VALUE_LOTTERY_ITEM))  return 5007015;		// 우표아이템이 잘못되었습니다.

		bUseItem = true;
	}

	// 해당 번호에 걸린 등수및 상품
	UINT8 iRank = GetLotteryManager()->GetRank(iIndex);
	if(iRank == 0 || iRank > GetLotteryManager()->GetRankCount() ) return 13001001;
	
	LOTTERY_REWARD* pReward = GetLotteryManager()->GetReward(iRank-1);
	if(!pReward) return DEFAULT_ERROR_ID;

	LOTTERY_REWARD_INFO* pRewardInfo = GetLotteryManager()->GetRewardInfo(iRank-1, pReward->iRewardID);
	if(!pRewardInfo) return DEFAULT_ERROR_ID;

	// 인벤 
	int iItemLotteryCnt = 0;
	bool bMoneyChange = false;
	ITEM tLotteryItem = {0,};
	DBPCItem DBItem = {0,};

	if(pRewardInfo->stItem.iItemID)
	{
		CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pRewardInfo->stItem.iItemID);
		if(!pItemInfo) return DEFAULT_ERROR_ID;
		
		// 옵션 붙이기
		tLotteryItem = pRewardInfo->stItem;
		tLotteryItem.iOptPoint = pItemInfo->GetOptPoint();
		MakeItemOption(tLotteryItem.iItemID,tLotteryItem.iRare, &tLotteryItem, pItemInfo); 

		if(pPC->ReserveContainerSlotItem(1, &tLotteryItem, &DBItem) > 0)
		{
			iItemLotteryCnt = 1;
		}
		else
		{
			return DEFAULT_ERROR_ID;
		}
	}

	// 돈변화.
	__int64 iResultGMoney = pPC->GetMoney();
	if(pRewardInfo->iEly > 0)
	{
		iResultGMoney = pPC->GetMoney() + pRewardInfo->iEly;
		if( iResultGMoney <= MAX_MONEY)
		{
			bMoneyChange = true;
		}
		else
		{
			return DEFAULT_ERROR_ID;
		}
	}
	
	// 위에서 체크했고 중간에 값이 줄어들 가능성이 없으므로 그냥 빼도됨.
	iResultGMoney = iResultGMoney - iUsingEly; // 소모

	DBPCItem DBTrashItem = {0,};
	if(bUseItem && pPC->MakeContainerSlotItemForTrash(1, &tTrashItem, &DBTrashItem) > 0) // 2007.04.12 dhpark 우표아이템 사용 플래그 검사 추가
	{
		// 성공
	}

	GetLotteryManager()->SetChoice(iIndex);

	//// DB Sending
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return DEFAULT_ERROR_ID;

	pMsg->Init(LOTTERY_SD_CHOICE);
	*pMsg << pPC->GetUserID();
	*pMsg << pPC->GetCharID();
	*pMsg << pRewardInfo->iRewardID;
	*pMsg << iResultGMoney;
	pMsg->PushBack(&DBItem, sizeof(DBPCItem));
	pMsg->PushBack(&tTrashItem,sizeof(TRASH_ITEM));
	pMsg->PushBack(&DBTrashItem,sizeof(DBPCItem));

	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		return ErrPostDBJob;
	}
	pPC->SetBlock();

	return 0;
}

void CPCMain::SendPacket_LOTTERY_SC_CHOICE(CPC* pPC, GLOBAL_STRING_ID iErrorMsg, UINT16 iRewardID, TRASH_ITEM* pTrashItem, CONTAINER_ITEM* pContainerItem)
{
	// GU_ID			ObjectGUID;							// 게임오브젝트아이디
	// GLOBAL_STRING_ID	ErrorID;							// 에러아이디
	// UINT16			iRewardID;							// ErrorID가 0경우만 전송 
	// CONTAINER_ITEM   tItem;								// ErrorID가 0경우만 전송
	// UINT64			iPCCurrEly;							// ErrorID가 0경우만 전송
	// UINT16			iLotteryCount;						// ErrorID가 0, 13001004 경우만 전송.
	// UINT8			iNumOfLotteryBoard;					// ErrorID가 0 경우만 전송
	// UINT32			iLotteryBoard[iNumOfLotteryBoard];	// ErrorID가 0, 13001004 경우만 전송. iLotteryCount를 포함할수 이는 배열 갯수만큼만

	CPacketComposer packet(LOTTERY_SC_CHOICE);
	packet << pPC->GetGUID();
	packet << iErrorMsg;
	if(!iErrorMsg)
	{
		packet << iRewardID;
		packet.PushBack(pContainerItem, sizeof(CONTAINER_ITEM));
		packet << pPC->GetMoney();
		packet.PushBack(pTrashItem, sizeof(TRASH_ITEM));
	}
	
	if( iErrorMsg == 0 || iErrorMsg == 13001004 )
	{
		packet << GetLotteryManager()->GetLotteryCount();
		packet << GetLotteryManager()->GetBoardLength();
		packet.PushBack(GetLotteryManager()->GetBoard(), GetLotteryManager()->GetBoardLength()*sizeof(UINT32)) ;
	}

	SENDPACKET2(pPC, packet);
	
}

void CPCMain::Proc_LOTTERY_DS_CHOICE(CPC* pPC, UINT16 iRewardID, __int64 iGMoney, DBPCItem& tDBPCItem, DBPCItem& DBTrashItem, TRASH_ITEM& tTrashItem)
{
	// 아이템 주기
	int iCreateCount = tDBPCItem.ItemData.iStackCount;

	CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(tDBPCItem.ItemData.iItemID);
	if(pItemInfo)
	{
		CItem *pItem = pPC->GetItem((CONTAINER_TYPE)tDBPCItem.ContainerInfo.ContainerType, (UINT8)tDBPCItem.ContainerInfo.SlotIndex);
		if(pItem)
		{
			// 갱신.
			if(pItem->GetItemNo() == tDBPCItem.ItemData.iItemNo)
			{	
				iCreateCount = iCreateCount - pItem->GetStackNow();
			}
#ifdef __EVENT_LOG
			Logging_Event(pPC, &pItemInfo->m_EventCheck, iCreateCount);
#endif
		}

		if(pPC->SetItemInfo(&tDBPCItem))
		{
			if(pItemInfo->m_bCash)
			{
				Logging_CashItem(pPC, &tDBPCItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_LOTTERY_ITEM, iCreateCount,0,0, NULL);
			}
			else
			{
				Logging_Item(pPC, &tDBPCItem.ItemData, COSPPacket4Log::LOGTYPE_ITEM::LOTTERY_ITEM ,iCreateCount);
			}
		}
	}

	// 돈 처리
	pPC->SetMoney(iGMoney);
	
	// 소모마이템 삭제 행위
	if(GET_GLOBAL_VALUE(LOGIC_VALUE_LOTTERY_ITEM)) // 2007.06.18 dhpark 소모아이템이 설정되어있을때만 실행되도록 변경
	{
		CItemInfo *pUseItemInfo = GetItemInfoManager()->GetInfo(DBTrashItem.ItemData.iItemID);
		if(!pUseItemInfo) return ;

		if(pPC->TrashItem(tTrashItem.iContainerSlot.ContainerType,tTrashItem.iContainerSlot.SlotIndex,tTrashItem.iCount))
		{
			TCHAR szEtc[MAX_PATH]={0};
			_stprintf(szEtc,"Count=[%d] Ely=[%I64u] Item=[%d:%I64u][%d]",
				iCreateCount,(pPC)?pPC->GetMoney():-1,tDBPCItem.ItemData.iItemID,tDBPCItem.ItemData.iItemNo,tDBPCItem.ItemData.iStackCount);

			// 캐쉬아이템 파괴 가능하도록 설정 2007/01/16
			if(pUseItemInfo->m_bCash) 
			{
				Logging_CashItem(pPC, &DBTrashItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE, tTrashItem.iCount, 0,0, NULL,szEtc);	
			}
			else if(pUseItemInfo->m_bLog) // 일반아이템인 경우는 로그를 기록 해야 하는 경우만 true 로 넘어옴
			{
				Logging_Item(pPC, &DBTrashItem.ItemData, COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM, tTrashItem.iCount, NULL,szEtc);
			}
		}
	}

	CONTAINER_ITEM		tContainerItem;
	pPC->MakeContainerItem((CONTAINER_TYPE)tDBPCItem.ContainerInfo.ContainerType, (UINT8)tDBPCItem.ContainerInfo.SlotIndex, &tContainerItem);

	SendPacket_LOTTERY_SC_CHOICE(pPC, 0, iRewardID, &tTrashItem, &tContainerItem);

}