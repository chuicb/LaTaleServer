// LataleWorkerThread_MailBox.cpp

#include "stdafx.h"

#include "LataleGameLogicThread.h"
#include "../LataleGameLogic/MailNotifyList.h"
#include "../LataleGameLogic/ServerNotice.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"

#include "Util.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

DEFINE_PACKET_PROC2(MAILBOX_CS_GETLIST,pPC)
{
	CHARID	uiCharID = pPC?pPC->GetCharID():0;

	DECLARE_VAR(TCHAR,szCharName,MAX_LEN_NAME);			// null included
	GETDATA(&szCharName,LEN_NAME+1);

	UINT32 uiLDTItemID = 0;
	GETVALUE(uiLDTItemID);						// LDTItemID for mailBox

	GLOBAL_STRING_ID iError = DEFAULT_ERROR_ID;

#ifndef _DEBUG
	if(CPCMain::MailBox_CheckPosition(pPC,uiLDTItemID,iError))
#endif
	{
		// DB Job
		CDBJobMsg *pMsg = NULL;
		pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(pMsg)
		{
			pMsg->Init(MAILBOX_SD_GETLIST);
			*pMsg << uiCharID;
			pMsg->PushBack(&szCharName,LEN_NAME+1);

			if(!GetDBJobQueueEx()->AddDBJob(pMsg))
			{
				GetDBJobQueueEx()->Free(pMsg);
				goto Error_1;
			}
			return;
		}
		else
		{
			SC_ERROR("pMsg == NULL\n");
		}
	}

Error_1:

	CPacketComposer packet(MAILBOX_SC_GETLIST);
	packet << iError;
	SENDPACKET2(pPC,packet);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(MAILBOX_CS_SEND,pPC)
{

	GLOBAL_STRING_ID iError = DEFAULT_ERROR_ID;

	MAIL_INFO_SS mailInfo ;
	ZeroMemory(&mailInfo,sizeof(MAIL_INFO_SS));
	UINT8	uiSubjectLen = 0;		
	UINT8	uiMemoLen = 0;
	UINT32	uiMailBoxID = 0;

	GETDATA(&mailInfo,sizeof(MAIL_HEADER_ATTACHMENT));		// 메일헤더 정보
	GETVALUE(uiSubjectLen);
	uiSubjectLen = BETWEEN(0,uiSubjectLen,MAILBOX_MAX_SUBJECT_LEN+1);
	if(uiSubjectLen > 0)
	{
		GETDATA(&mailInfo.szSubject,uiSubjectLen);
	}
	else
	{
		return CPCMain::SendPacket_MAILBOX_SC_SEND(pPC, 5007007,0,NULL,NULL,mailInfo.szReceiver);
	}

	GETVALUE(uiMemoLen);
	uiMemoLen = BETWEEN(0,uiMemoLen,MAILBOX_MAX_MEMO_LEN+1);
	if(uiMemoLen > 0)
	{
		GETDATA(&mailInfo.szMemo,uiMemoLen);
	}
	
	GETDATA(&mailInfo.szReceiver,LEN_NAME+1);
	GETVALUE(uiMailBoxID);						// LDTItemID for mailBox
	GETDATA(&mailInfo.StampItemPos, sizeof(CONTAINER_SLOT));
	GETVALUE(mailInfo.iStampItemNo);

	// 강제 NULL 추가
	mailInfo.szReceiver[LEN_NAME] = '\0';
	mailInfo.szSubject[MAILBOX_MAX_SUBJECT_LEN] = '\0';
	mailInfo.szMemo[MAILBOX_MAX_MEMO_LEN] = '\0';

#ifndef _DEBUG
	if(_tcsicmp(mailInfo.szReceiver,pPC->GetName()) == 0)
	{
		return CPCMain::SendPacket_MAILBOX_SC_SEND(pPC, 5007012,0,NULL,NULL,mailInfo.szReceiver);
	}
#endif

	Trim(mailInfo.szReceiver);
	Trim(mailInfo.szMemo);
	Trim(mailInfo.szSubject);

	if(mailInfo.szReceiver[0] == '\0' || mailInfo.szSubject[0] == '\0')
	{
		return CPCMain::SendPacket_MAILBOX_SC_SEND(pPC, DEFAULT_ERROR_ID,0,NULL,NULL,mailInfo.szReceiver);
	}

	if(mailInfo.szMemo[0] == '\0' && mailInfo.uiItemNo == 0 && mailInfo.uiEly == 0)
	{
		return CPCMain::SendPacket_MAILBOX_SC_SEND(pPC, 5007005,0,NULL,NULL,mailInfo.szReceiver);
	}

	// 상태/블록/죽음 검사
	if(!pPC->CheckDoing(DOING_CUTIN) || pPC->IsBlock() || pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_CHAT,pPC) -- if(!pPC->CheckDoing(DOING_PLAY | DOING_RCVTRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d, IsBlock() = %d, IsDead() = %d  \n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing(), pPC->IsBlock(), pPC->IsDead());
		SC_ERROR(szError);
		return CPCMain::SendPacket_MAILBOX_SC_SEND(pPC, DEFAULT_ERROR_ID,0,NULL,NULL,mailInfo.szReceiver);
	}

	iError = CPCMain::Proc_MAILBOX_CS_SEND(pPC, uiMailBoxID, mailInfo);
	if(iError) // 2007.04.12 dhpark !가 잘못쓰셔서 수정
	{
		return CPCMain::SendPacket_MAILBOX_SC_SEND(pPC, iError,0,NULL,NULL,mailInfo.szReceiver);
	}

	return;	
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(MAILBOX_CS_DELETE,pPC)
{
	CHARID	uiCharID = pPC?pPC->GetCharID():0;

	UINT64 uiMailID = 0;
	GETVALUE(uiMailID);

	UINT32 uiLDTItemID = 0;
	GETVALUE(uiLDTItemID);						// LDTItemID for mailBox

	GLOBAL_STRING_ID iError = DEFAULT_ERROR_ID;

	if(CPCMain::MailBox_CheckPosition(pPC,uiLDTItemID,iError))
	{
		// DB Job
		CDBJobMsg *pMsg = NULL;
		pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(pMsg)
		{
			pMsg->Init(MAILBOX_SD_DELETE);
			*pMsg << uiCharID;
			*pMsg << uiMailID;
			if(!GetDBJobQueueEx()->AddDBJob(pMsg))
			{
				GetDBJobQueueEx()->Free(pMsg);
				goto Error_3;
			}
			return;
		}
		else
		{
			SC_ERROR("pMsg == NULL\n");
		}
	}
Error_3:

	CPacketComposer packet(MAILBOX_SC_DELETE);
	packet << iError;
	SENDPACKET2(pPC,packet);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(MAILBOX_CS_GETBODY,pPC)
{
	CHARID	uiCharID = pPC?pPC->GetCharID():0;

	UINT64 uiMailID = 0;
	GETVALUE(uiMailID);

	UINT32 uiLDTItemID = 0;
	GETVALUE(uiLDTItemID);						// LDTItemID for mailBox

	GLOBAL_STRING_ID iError = DEFAULT_ERROR_ID;

	if(CPCMain::MailBox_CheckPosition(pPC,uiLDTItemID,iError))
	{
		// DB Job
		CDBJobMsg *pMsg = NULL;
		pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(pMsg)
		{
			pMsg->Init(MAILBOX_SD_GETBODY);
			*pMsg << uiCharID;
			*pMsg << uiMailID;
			if(!GetDBJobQueueEx()->AddDBJob(pMsg))
			{
				GetDBJobQueueEx()->Free(pMsg);
				goto Error_4;
			}
			return;
		}
		else
		{
			SC_ERROR("pMsg == NULL\n");
		}
	}
Error_4:

	CPacketComposer packet(MAILBOX_SC_GETBODY);
	packet << iError;
	SENDPACKET2(pPC,packet);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(MAILBOX_CS_MOVEATTACHMENT,pPC)
{
	CHARID	uiCharID = pPC?pPC->GetCharID():0;

	GLOBAL_STRING_ID iError = DEFAULT_ERROR_ID;
	UINT64	uiMailID = 0;
	GETVALUE(uiMailID);

	CONTAINER_ITEM containerItem;
	memset(&containerItem,0,sizeof(CONTAINER_ITEM));
	GETDATA(&containerItem,sizeof(CONTAINER_ITEM));


	UINT32 uiLDTItemID = 0;
	GETVALUE(uiLDTItemID);						// LDTItemID for mailBox

	// 블록중인지 검사 
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "MAILBOX_CS_MOVEATTACHMENT() -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d],IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);

		iError = DEFAULT_ERROR_ID;
		goto Error_6;
	}

	if(CPCMain::MailBox_CheckPosition(pPC,uiLDTItemID,iError))
	{
		//	// PC 인벤상의 빈 슬롯 검색
		DBPCItem dbPCItem  = {0,};

		bool bOK = false;

		if (containerItem.Item.iItemID > 0) 
		{
			// 해당아이템이 속해야 하는 인벤타입을 얻기위함.
			CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(containerItem.Item.iItemID);
			if(!pItemInfo) 
			{
				iError = DEFAULT_ERROR_ID;
				goto Error_6;
			}

			// 들어온 아이템의 갯수가 최대 스택 갯수를 넘었는지 체크
			if(containerItem.Item.iStackCount <= 0 || containerItem.Item.iStackCount > pItemInfo->m_iStackCount)
			{
				iError = DEFAULT_ERROR_ID;
				goto Error_6;
			}

			// 메일아이템은 메모리에 가지고 있지 않으므로 빈슬롯과 아이템의 인벤토리 정보만 찾아서 업뎃할 정보를 만든다.
			CContainer *pDestContainer = pPC->GetContainer((CONTAINER_TYPE)pItemInfo->m_InventoryType);
			if(!pDestContainer)
			{
				iError = DEFAULT_ERROR_ID;
				goto Error_6;
			}

			// DBData 만들기
			dbPCItem.ContainerInfo.ContainerType = pItemInfo->m_InventoryType;
			dbPCItem.ContainerInfo.SlotIndex = pDestContainer->GetEmptySlot();

			if(pDestContainer->IsValidSlot(dbPCItem.ContainerInfo.SlotIndex))
			{
				bOK = true;

				CPCMain::ConvertItemToItemData(&containerItem.Item, &dbPCItem.ItemData);
			}
		}
		else
		{
			bOK = true;
		}
		
		if(bOK)
		{
			// 2006.12.08 dhpark 갱신되지 않은 DB의 Money값을 메일수신시 사용하므로 먼저 최신정보로 갱신시킵니다.
			CPCMain::SendPacket_PCSTATUS_SD_MONEY(pPC, pPC->GetMoney());

			// DB Job
			CDBJobMsg *pMsg = NULL;
			pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
			if(pMsg)
			{
				pMsg->Init(MAILBOX_SD_MOVEATTACHMENT);
				*pMsg << uiCharID << uiMailID;
				pMsg->PushBack(&dbPCItem,sizeof(DBPCItem));

				pPC->SetBlock();

				if(!GetDBJobQueueEx()->AddDBJob(pMsg))
				{
					GetDBJobQueueEx()->Free(pMsg);
					goto Error_6;
				}
				return;
			}
			else
			{
				SC_ERROR("pMsg == NULL\n");
			}
		}
		else
		{
			iError = 5007009;				// 빈 슬롯이 없슴
			goto Error_6;
		}

	}

Error_6:

	CPacketComposer packet(MAILBOX_SC_MOVEATTACHMENT);
	packet << iError;
	SENDPACKET2(pPC,packet);
}
DEFINE_PACKET_END()

//////////////////////////////////////////////////////////////////////////////////////////
// DB --> GS

DEFINE_PACKET_PROC(MAILBOX_DS_GETLIST)
{
	GLOBAL_STRING_ID		iError = 0;
	CHARID					uiCharID = 0;
	UINT8					nMailCount = 0;								// 수신 메일 갯수
	MAIL_HEADER_ATTACHMENT_SS	mailHeaderInfo[MAILBOX_MAX_ENTRY];			// 메일헤더 정보
	memset(&mailHeaderInfo,0,sizeof(mailHeaderInfo));

	CONTAINER_ITEM	containerItem[MAILBOX_MAX_ENTRY];				
	memset(&containerItem,0,sizeof(containerItem));

	GETVALUE(iError);
	GETVALUE(uiCharID);
	GETVALUE(nMailCount);
	nMailCount = BETWEEN(0,nMailCount,MAILBOX_MAX_ENTRY);
	if(nMailCount > 0 && iError == 0)
	{
		GETDATA(&mailHeaderInfo,sizeof(MAIL_HEADER_ATTACHMENT_SS)*nMailCount);
		GETDATA(&containerItem,sizeof(CONTAINER_ITEM)*nMailCount);
	}

	CPC* pPC = GetPCMgr()->FindByCharID(uiCharID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		CPacketComposer packet(MAILBOX_SC_GETLIST);
		packet << iError;
		packet << nMailCount;
		if(nMailCount > 0)
		{
			UINT8 uiSubjectLen = 0;
			for(int i=0;i<nMailCount;++i)
			{
				packet.PushBack(&mailHeaderInfo[i],sizeof(MAIL_HEADER_ATTACHMENT));
				uiSubjectLen = (UINT8)(_tcslen(mailHeaderInfo[i].szSubject)+1);				// null included
				packet << uiSubjectLen;
				packet.PushBack(mailHeaderInfo[i].szSubject,uiSubjectLen);

				packet.PushBack(&containerItem[i],sizeof(CONTAINER_ITEM));
			}
		}
		SENDPACKET2(pPC,packet);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(MAILBOX_DS_RECEIVER_CHECK)
{
	GLOBAL_STRING_ID		iErrorMsg = 0;
	CHARID					uiCharID = 0;
	USERID					uiReceiverUserID = 0;
	CHARID					uiReceiverCharID = 0;
	MAIL_INFO_SS mailInfo;
	memset(&mailInfo,0,sizeof(MAIL_INFO_SS));

	GETVALUE(iErrorMsg);
	GETVALUE(uiCharID);
	GETVALUE(uiReceiverUserID);
	GETVALUE(uiReceiverCharID);
	GETDATA(&mailInfo,sizeof(MAIL_INFO_SS));

	CPC* pPC = GetPCMgr()->FindByCharID(uiCharID); 
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		if(!iErrorMsg)
		{
			int iError = CPCMain::Proc_MAILBOX_DS_RECEIVER_CHECK(pPC, uiReceiverUserID, uiReceiverCharID, mailInfo);

			if(iError)
			{
				char szError[512] = {0,};
				sprintf(szError, "MAILBOX_DS_RECEIVER_CHECK()\n");
				SC_ERROR(szError);
				sprintf(szError, "  %d  ActName = %s[%d]\n", iError, pPC->GetName(), uiCharID);
				SC_ERROR(szError);

				iErrorMsg = DEFAULT_ERROR_ID;
			}
		}

		if(iErrorMsg)
		{
			pPC->UnsetBlock();
			UINT8 flagItem = 0;
			CPCMain::SendPacket_MAILBOX_SC_SEND(pPC, iErrorMsg, flagItem, NULL, NULL, mailInfo.szReceiver);
		}
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(MAILBOX_DS_SEND)
{
	GLOBAL_STRING_ID		iError = 0;
	CHARID					uiCharID = 0;
	UINT8					flagTrashItem = 0;			// 0(NONE),1(Item를 인벤에서 삭제할 것)
	TRASH_ITEM				trashItem;
	UINT64					uiRemainEly = 0;			// 메일 전송후 잔여 Ely량
	USERID					uiReceiverUserID = 0;
	CHARID					uiReceiverCharID = 0;
	MAIL_INFO_SS			mailInfo;
	CONTAINER_ITEM			tAttachedItem ;
	TRASH_ITEM				tTrashStampItem;

	GETVALUE(iError);
	GETVALUE(uiCharID);

	GETVALUE(flagTrashItem);
	GETDATA(&trashItem,sizeof(TRASH_ITEM));
	GETVALUE(uiRemainEly);
	GETVALUE(uiReceiverUserID);
	GETVALUE(uiReceiverCharID);

	memset(&mailInfo,0,sizeof(MAIL_INFO_SS));
	GETDATA(&mailInfo,sizeof(MAIL_INFO_SS));

	memset(&tAttachedItem,0,sizeof(CONTAINER_ITEM));
	GETDATA(&tAttachedItem,sizeof(CONTAINER_ITEM));

	memset(&tTrashStampItem,0,sizeof(TRASH_ITEM));
	GETDATA(&tTrashStampItem,sizeof(TRASH_ITEM));

	CPC* pPC = GetPCMgr()->FindByCharID(uiCharID); 
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		if(iError== 0)
		{
			CPCMain::SendPacket_MAILBOX_SC_SEND(pPC, 0, flagTrashItem, &trashItem, &tTrashStampItem,mailInfo.szReceiver);
			CPCMain::SendPacket_MAILBOX_SC_NEWMAIL(iError,uiReceiverUserID,uiReceiverCharID,(MAIL_HEADER_ATTACHMENT_SS)mailInfo, tAttachedItem);
			pPC->UnsetBlock();

#if 1
			// add by zjp 2008-10-22
			if (tAttachedItem.Item.iItemID != 0)
			{
				MAILNOTIFY*	pMailNotify		= GetMailNotifyList()->Find(tAttachedItem.Item.iItemID);
				if (pMailNotify)
				{
					RESULTCODE		resultCode = LT_NO_ERROR;
					CPacketComposer packet(MSG_SC_NOTICE);
					char	szMsg[256];
					_snprintf(szMsg, sizeof(szMsg), pMailNotify->szMessage, mailInfo.szSender, mailInfo.szReceiver, tAttachedItem.Item.iStackCount);
					szMsg[sizeof(szMsg)-1]		= 0;

					UINT16 len = 0;
					len			= (UINT16)strlen(szMsg);
					if (pMailNotify->uiBroadcastType)
					{
						CPCMain::SendPacket_GM_Notice(0, 0, pMailNotify->uiDelayTime, pMailNotify->uiOptionFlags, len, szMsg);
					}
					else
					{
						packet << resultCode << pMailNotify->uiDelayTime << pMailNotify->uiOptionFlags << len;
						packet.PushBack(szMsg, len);
						GetPCMgr()->BroadcastPacket(packet);
					}
				}
			}
#endif
		}
		else
		{

				char szError[512] = {0,};
				sprintf(szError, "MAILBOX_DS_SEND()\n");
				SC_ERROR(szError);
				sprintf(szError, "  %d  ActName = %s\n", iError, pPC->GetName());
				SC_ERROR(szError);

			//CPCMain::SendPacket_MAILBOX_SC_SEND(pPC, 0, 0, NULL, NULL, mailInfo.szReceiver);
			// 로그

			// 블럭해제 불가
		}
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(MAILBOX_DS_DELETE)
{
	GLOBAL_STRING_ID		iError = 0;
	CHARID					uiCharID = 0;
	UINT64					uiMailID = 0;

	GETVALUE(iError);
	GETVALUE(uiCharID);
	GETVALUE(uiMailID);

	CPC* pPC = GetPCMgr()->FindByCharID(uiCharID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		CPacketComposer packet(MAILBOX_SC_DELETE);
		packet << iError;
		packet << uiMailID;

		SENDPACKET2(pPC,packet);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(MAILBOX_DS_GETBODY)
{
	GLOBAL_STRING_ID		iError = 0;
	CHARID					uiCharID = 0;
	UINT64					uiMailID = 0;

	UINT8					uiMemoLen = 0;
	DECLARE_VAR(TCHAR,szMemo,MAILBOX_MAX_MEMO_LEN);


	GETVALUE(iError);
	GETVALUE(uiCharID);
	GETVALUE(uiMailID);
	if(iError == 0)
	{
		GETVALUE(uiMemoLen);
		uiMemoLen = BETWEEN(0,uiMemoLen,MAILBOX_MAX_MEMO_LEN+1);
		GETDATA(szMemo,uiMemoLen);
	}

	CPC* pPC = GetPCMgr()->FindByCharID(uiCharID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		CPacketComposer packet(MAILBOX_SC_GETBODY);
		packet << iError << uiMailID;
		packet << uiMemoLen;
		packet.PushBack(&szMemo,uiMemoLen);

		SENDPACKET2(pPC,packet);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(MAILBOX_DS_MOVEATTACHMENT)
{
	GLOBAL_STRING_ID		iError = 0;
	CHARID					uiCharID = 0;
	UINT64					uiMailID = 0;

	GETVALUE(iError);
	GETVALUE(uiCharID);
	GETVALUE(uiMailID);

	UINT64		uiRemainEly = 0;
	DBPCItem	itemInfo = {0,};		// DB저장용아이템 정보
	UINT8		uiItemCount = 0;		// 아이템 생성 갯수
	UINT8		uiMailDeleted = 0;		// Memo 내용이 없는 경우 자동 삭제됨

	GETVALUE(uiRemainEly);
	GETDATA(&itemInfo,sizeof(DBPCItem));
	GETVALUE(uiMailDeleted);

	CPC* pPC = GetPCMgr()->FindByCharID(uiCharID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		pPC->UnsetBlock();

		if(itemInfo.ItemData.iItemNo > 0)
			uiItemCount = 1;
		else
			uiItemCount = 0;

		CPacketComposer packet(MAILBOX_SC_MOVEATTACHMENT);
		packet << iError;
		packet << uiMailID;
		packet << uiRemainEly << uiItemCount;
		if(uiItemCount > 0)
		{
			CONTAINER_ITEM containerItem;
			containerItem.SlotInfo.ContainerType = (CONTAINER_TYPE)itemInfo.ContainerInfo.ContainerType;
			containerItem.SlotInfo.SlotIndex = (SLOT_INDEX)itemInfo.ContainerInfo.SlotIndex;
			containerItem.Item = itemInfo.ItemData;

			packet.PushBack(&containerItem,sizeof(CONTAINER_ITEM));
		}

		packet << uiMailDeleted;

		if(iError == 0)
		{
			// PC 인벤상에 반영
			if(pPC->SetItemInfo(&itemInfo))
			{
			}

			// CPC상의 엘리 정보 갱신
			pPC->SetMoney(uiRemainEly);
		}

		SENDPACKET2(pPC,packet);
	}
}
DEFINE_PACKET_END()
