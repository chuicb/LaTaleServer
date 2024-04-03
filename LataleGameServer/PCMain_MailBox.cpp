// PCMain_MailBox.cpp

#include "StdAfx.h"

#include "PCManager.h"
#include "PCMain.h"

#include "ConnectorGS2MS.h"

#include "../LataleGameLogic/EventManager.h"
#include "../LataleGameLogic/GlobalSys.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern CConnectorGS2MS g_Connector2MS;
extern WORLD_ID g_WorldID;

// 새로운 메일 수신을 알림
void CPCMain::SendPacket_MAILBOX_SC_NEWMAIL(GLOBAL_STRING_ID iError,UINT32 uiReceiverUserID,UINT32 uiReceiverCharID,_MAIL_HEADER_ATTACHMENT_SS& mailHeaderInfo,CONTAINER_ITEM& containerItem)
{
	CPC* pTarget = GetPCMgr()->FindByCharID(uiReceiverCharID);
	CLTAutoPtr<CPC> apPC(pTarget);
	if(pTarget)
	{
		CPacketComposer packet(MAILBOX_SC_NEWMAIL);
		packet << iError;

		UINT8 nMailCount = 1;				// 새로 수신한 메일 갯수 (현재는 항상 1)
		UINT8 uiSubjectLen = _tcslen(mailHeaderInfo.szSubject) +1;

		packet << nMailCount;
		packet.PushBack(&mailHeaderInfo,sizeof(MAIL_HEADER_ATTACHMENT));
		packet << uiSubjectLen;
		packet.PushBack(&mailHeaderInfo.szSubject,uiSubjectLen);
		packet.PushBack(&containerItem,sizeof(CONTAINER_ITEM));

		SENDPACKET2(pTarget,packet);

	}
	else
	{
		// GS ==> MS : NewMail_Alert

		CPacketComposer packet(GM_MAILBOX_NEWMAIL);
		packet << uiReceiverUserID;
		packet << uiReceiverCharID;
		packet.PushBack(&mailHeaderInfo,sizeof(MAIL_HEADER_ATTACHMENT_SS));
		packet.PushBack(&containerItem,sizeof(CONTAINER_ITEM));
		packet << g_WorldID;
		g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
	}
}

bool CPCMain::MailBox_CheckPosition(CPC* pPC,UINT32 uiMailBoxID,GLOBAL_STRING_ID& uiErrorID)
{
	uiErrorID = DEFAULT_ERROR_ID;

	CEvent* pMailBox = GetEventManager()->GetMapEventInfoByEventID(uiMailBoxID, pPC->GetIndunID());
	if(!pMailBox || !pPC)
	{
		return false;
	}

	if(pPC->GetStageID() != pMailBox->GetStageID() || pPC->GetMapGroupID() != pMailBox->GetMapGroupID())
	{
		return false;
	}

	if(DISTANCE2_WHEN_NPC_TRADE < GETDISTANCE2(pPC->GetPosX(),pPC->GetPosY(),pMailBox->GetPosX(), pMailBox->GetPosY()))
	{
		uiErrorID = DEFAULT_ERROR_ID;
		return false;
	}

	uiErrorID = 0;		// OK!!!

	return true;

}

GLOBAL_STRING_ID CPCMain::Proc_MAILBOX_CS_SEND(CPC* pPC,UINT32 uiMailBoxID, MAIL_INFO_SS& mailInfo)
{
	if(!pPC) return DEFAULT_ERROR_ID;

	GLOBAL_STRING_ID iError = 0;
	if(!MailBox_CheckPosition(pPC,uiMailBoxID,iError))
	{
		return DEFAULT_ERROR_ID;				// 거리 오류
	}

	if(pPC->GetMoney() < GET_GLOBAL_VALUE(LOGIC_VALUE_MAIL_SEND_FEE) + mailInfo.uiEly)
	{
		return 5007011;		// 잔고 부족
	}

	// 2007.04.12 dhpark 우표 아이템아이디 체크 -- 클라이언트에서 아이템아이디를 안받으므로 서버에서 포지션정보를 아이템을 찾아내서 비교합니다.
	CONTAINER_ITEM tSrcItem = {CONTAINER_TYPE_INVALID,0,0,};
	TRASH_ITEM tTrashItem = { mailInfo.StampItemPos, 1};

	if(GET_GLOBAL_VALUE(LOGIC_VALUE_MAIL_STAMP_ITEM))
	{
		// 들어온데이타 검증
		if(!mailInfo.iStampItemNo) return 5007015;		// 우표아이템이 잘못되었습니다..
		if(mailInfo.iStampItemNo == mailInfo.uiItemNo || (mailInfo.StampItemPos.ContainerType == mailInfo.uiContainerType && mailInfo.StampItemPos.SlotIndex == mailInfo.uiContainerSlot)) return 5007015;

		// Item 검증
		if(!pPC->MakeContainerItem(mailInfo.StampItemPos.ContainerType, mailInfo.StampItemPos.SlotIndex,&tSrcItem)) return 5007015;		// 우표아이템이 잘못되었습니다.
		if(tSrcItem.Item.iStackCount<=0 || tSrcItem.Item.iItemNo == 0 || tSrcItem.Item.iItemNo != mailInfo.iStampItemNo) return 5007015;		// 우표아이템이 잘못되었습니다.
		if(tSrcItem.Item.iItemID != GET_GLOBAL_VALUE(LOGIC_VALUE_MAIL_STAMP_ITEM))  return 5007015;		// 우표아이템이 잘못되었습니다.
	}

	////////////////////////////////////////////////////////////////////////////////////////////////
	//{
	// DB Job

	// Receiver Check
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return DEFAULT_ERROR_ID;

	pMsg->Init(MAILBOX_SD_RECEIVER_CHECK);
	*pMsg << pPC->GetCharID();
	pMsg->PushBack(&mailInfo,sizeof(MAIL_INFO_SS));
	*pMsg << (UINT8)GET_GLOBAL_VALUE(LOGIC_VALUE_MAIL_MAX_LIST);
	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		return DEFAULT_ERROR_ID;
	}
	pPC->SetBlock();
	return 0;
}

int CPCMain::Proc_MAILBOX_DS_RECEIVER_CHECK(	CPC* pPC, USERID uiReceiverUserID, CHARID uiReceiverCharID, MAIL_INFO_SS& mailInfo)
{
	if(uiReceiverCharID == pPC->GetCharID()) return ErrFatalError;

	UINT64 uiRemainEly = pPC->GetMoney();
	UINT8	flagTrashItem = 0;			// 0(NONE),1(Item를 인벤에서 삭제할 것) 
	UINT8	flagStampItem = 0;			// 0(NONE),1(우표Item를 인벤에서 삭제할 것)  2007.04.12 dhpark 실제 우표 삭제시 구분을 위해서 위의 플래그와 동일하게 추가

	// 돈체크
	if(uiRemainEly < GET_GLOBAL_VALUE(LOGIC_VALUE_MAIL_SEND_FEE) + mailInfo.uiEly) return ErrFatalError;
	// 2007.04.12 dhpark 남은돈 계산 추가
	uiRemainEly = uiRemainEly - (GET_GLOBAL_VALUE(LOGIC_VALUE_MAIL_SEND_FEE) + mailInfo.uiEly);

	// 우표 아이템 체크
	CONTAINER_ITEM tSrcItem = {CONTAINER_TYPE_INVALID,0,0,}; // 로그를 위하여 삭제되기전의아이템 정보를 얻어둠
	TRASH_ITEM tTrashItem = { mailInfo.StampItemPos, 1};
	CItemInfo *pStampItemInfo = NULL;

	if(GET_GLOBAL_VALUE(LOGIC_VALUE_MAIL_STAMP_ITEM))
	{
		// 들어온데이타 검증
		if(!mailInfo.iStampItemNo) return ErrInvalidItem;

		// Item 검증
		if(!pPC->MakeContainerItem(mailInfo.StampItemPos.ContainerType, mailInfo.StampItemPos.SlotIndex,&tSrcItem)) ErrNotExistItem;
		if(tSrcItem.Item.iItemID != GET_GLOBAL_VALUE(LOGIC_VALUE_MAIL_STAMP_ITEM) ) return ErrInvalidItem;

		if(tSrcItem.Item.iStackCount<=0 || tSrcItem.Item.iItemNo == 0 || tSrcItem.Item.iItemNo != mailInfo.iStampItemNo) return ErrInvalidItem;
		pStampItemInfo = GetItemInfoManager()->GetInfo(tSrcItem.Item.iItemID);
		if(!pStampItemInfo ) return ErrInvalidItemInfo; // error
		flagStampItem = 1; // 2007.04.12 dhpark 이 플래그가 있어야 우표삭제처리함
	}

	// 첨부 아이템 체크
	CONTAINER_ITEM tSrcAttachItem = {CONTAINER_TYPE_INVALID,0,0,}; // 로그를 위하여 삭제되기전의아이템 정보를 얻어둠
	TRASH_ITEM tTrashAttachItem = { (CONTAINER_TYPE)mailInfo.uiContainerType, mailInfo.uiContainerSlot, mailInfo.uiItemCount};
	CItemInfo *pItemInfo = NULL;

	// 거래불가 아이템/시간제 아이템 메일 첨부 불가
	if(mailInfo.uiItemNo)
	{
		// Item 검증
		if(!pPC->MakeContainerItem((CONTAINER_TYPE)mailInfo.uiContainerType, mailInfo.uiContainerSlot, &tSrcAttachItem)) ErrNotExistItem;
		if(tSrcAttachItem.Item.iItemNo == 0 || tSrcAttachItem.Item.iItemNo != mailInfo.uiItemNo) return ErrInvalidItem;
		if(tSrcAttachItem.Item.iStackCount <=0 || tSrcAttachItem.Item.iStackCount != mailInfo.uiItemCount) return ErrInvalidItem;
		pItemInfo = GetItemInfoManager()->GetInfo(tSrcAttachItem.Item.iItemID);
		if(!pItemInfo)
		{
			return ErrInvalidItemInfo;
		}

		if(!pItemInfo->CheckAvailable(ITEM_AVAILABLE_TRADE) || pItemInfo->m_iTimeType > 0)
		{
			return ErrCheckTrade;
		}

		flagTrashItem = 1;
		// 캐쉬템도 메일가능
	}

	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return DEFAULT_ERROR_ID;

	//////////////////////////////////////////////////////////////////////////
	// 실제 메모리에 반영 작업

	//1. CPC 상의 Ely 정보 갱신
	pPC->SetMoney(uiRemainEly);

	//1-1. ely logging
	if(mailInfo.uiEly > 0)
	{
		int iEly = (int)mailInfo.uiEly;
		CPCMain::Log_Ely2(pPC,COSPPacket4Log::LOGTYPE_ITEM::MAIL_ATTACHMENT,iEly,mailInfo.szReceiver); 
	}

	// 2. 우표아이템
	DBPCItem DBStampItem = {0,};
	if(flagStampItem > 0 && pPC->MakeContainerSlotItemForTrash(1, &tTrashItem, &DBStampItem) > 0) // 2007.04.12 dhpark 우표아이템 사용 플래그 검사 추가
	{
		// 실제 삭제 행위
		if(pPC->TrashItem(tTrashItem.iContainerSlot.ContainerType,tTrashItem.iContainerSlot.SlotIndex,tTrashItem.iCount))
		{
			// 캐쉬아이템 파괴 가능하도록 설정 2007/01/16
			if(pStampItemInfo->m_bCash) 
				Logging_CashItem(pPC, &DBStampItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE, tTrashItem.iCount, 0,0, NULL);	
			else if(pStampItemInfo->m_bLog) // 일반아이템인 경우는 로그를 기록 해야 하는 경우만 true 로 넘어옴
				Logging_Item(pPC, &DBStampItem.ItemData, COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM, tTrashItem.iCount, NULL);
		}
	}

	//3. Attached Item에 대한 PC::Inventory 갱신
	DBPCItem DBAttachedItem={0,};
	if(flagTrashItem > 0 && pPC->MakeContainerSlotItemForTrash(1, &tTrashAttachItem, &DBAttachedItem) > 0)		
	{
		if(pPC->TrashItem(tTrashAttachItem.iContainerSlot.ContainerType,tTrashAttachItem.iContainerSlot.SlotIndex,tTrashAttachItem.iCount))
		{
			if(pItemInfo && pItemInfo->m_bCash)
				CPCMain::Logging_CashItem(pPC, (ITEM*)&DBAttachedItem.ItemData,COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_MAIL_ATTACHMENT , tTrashAttachItem.iCount, 0, 0, mailInfo.szReceiver);
			else
				CPCMain::Log_Item2(pPC,DBAttachedItem.ItemData.iItemID,DBAttachedItem.ItemData.iItemNo,COSPPacket4Log::LOGTYPE_ITEM::MAIL_ATTACHMENT,tTrashAttachItem.iCount,mailInfo.szReceiver);
		}
	}

	// DB
	pMsg->Init(MAILBOX_SD_SEND);
	*pMsg << pPC->GetUserID()<< pPC->GetCharID() << flagTrashItem;
	pMsg->PushBack(&tTrashAttachItem,sizeof(TRASH_ITEM));
	*pMsg << pPC->GetMoney();
	*pMsg << uiReceiverUserID;
	*pMsg << uiReceiverCharID;
	pMsg->PushBack(&mailInfo,sizeof(MAIL_INFO_SS));
	pMsg->PushBack(&tSrcAttachItem,sizeof(CONTAINER_ITEM));
	pMsg->PushBack(&tTrashItem,sizeof(TRASH_ITEM));
	pMsg->PushBack(&DBStampItem,sizeof(DBPCItem));

	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		return ErrFatalError;
	}
	return 0;
}

void CPCMain::SendPacket_MAILBOX_SC_SEND(CPC* pPC, GLOBAL_STRING_ID iError, UINT8 flagTrashItem, TRASH_ITEM* pAttachItem , TRASH_ITEM* pStampItem, TCHAR* szReceiver)
{

	CPacketComposer packet(MAILBOX_SC_SEND);
	packet << iError;
	if(iError == 0)
	{
		packet << flagTrashItem;
		if(flagTrashItem > 0)
			packet.PushBack(pAttachItem,sizeof(TRASH_ITEM));
		packet << pPC->GetMoney();
		packet.PushBack(pStampItem,sizeof(TRASH_ITEM));
	}
	else
	{
		packet.PushBack(szReceiver,LEN_NAME+1);
	}
	SENDPACKET2(pPC,packet);
}
