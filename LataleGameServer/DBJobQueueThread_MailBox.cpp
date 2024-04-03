// DBJobQueueThread_Mailbox.cpp

#include "StdAfx.h"

#include "pcmain.h"
#include "DBJobQueueThread.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

DEFINE_DBJOB_PROC(MAILBOX_SD_GETLIST)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	GLOBAL_STRING_ID iError = DEFAULT_ERROR_ID;
	CHARID	uiCharID = 0;
	GETVALUE2(uiCharID);

	DECLARE_VAR(TCHAR,szCharName,MAX_LEN_NAME);	
	GETDATA2(szCharName,LEN_NAME+1);						// null included

	int nTotalMailEntry = 0;

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
		SC_ERROR("pGameDB == NULL");
		goto Code_1;
	}

	// 내부에서 패킷 송신(로긴시 모든 메일 목록을 클라이언트에 전송하기 위함)
	if(!pGameDB->MailBox_GetList2(szCharName,uiCharID))
	{
		goto Code_1;
	}

	return;

Code_1:

	iError = DEFAULT_ERROR_ID;
	nTotalMailEntry = 0;

	CPacketComposer packet(MAILBOX_DS_GETLIST);
	packet << iError << uiCharID;
	packet << (UINT8)nTotalMailEntry;
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

DEFINE_DBJOB_PROC(MAILBOX_SD_RECEIVER_CHECK)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	GLOBAL_STRING_ID iError = DEFAULT_ERROR_ID;
	CHARID	uiCharID = 0;
	UINT8   uiMaxList = 0;
	GETVALUE2(uiCharID);

	MAIL_INFO_SS mailInfo;
	memset(&mailInfo,0,sizeof(mailInfo));
	GETDATA2(&mailInfo,sizeof(mailInfo));
	GETVALUE2(uiMaxList);

	USERID	uiReceiverUserID = 0;
	CHARID	uiReceiverCharID = 0;

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
		SC_ERROR("pGameDB == NULL");
		goto Code_2;
	}

	int iDBReturn = pGameDB->MailBox_Receiver_Check(mailInfo, uiReceiverUserID,uiReceiverCharID, uiMaxList);

	if(iDBReturn == 0)
	{
		iError = 0;
	}
	else if(iDBReturn == -4)
	{
		iError = 5007003;				// 수신자 불명
	}
	else if(iDBReturn == -7)
	{
		iError = 5007004;				// 수신자 우편함 full
	}
	else
	{
		iError = DEFAULT_ERROR_ID; 
	}

Code_2:

	CPacketComposer packet(MAILBOX_DS_RECEIVER_CHECK);
	packet << iError << uiCharID ;
	packet << uiReceiverUserID;
	packet << uiReceiverCharID;
	packet.PushBack(&mailInfo,sizeof(MAIL_INFO_SS));
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());

}

DEFINE_DBJOB_PROC(MAILBOX_SD_SEND)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	GLOBAL_STRING_ID iError = DEFAULT_ERROR_ID;
	USERID	uiUserID = 0;
	CHARID	uiCharID = 0;
	UINT8 flagTrashItem = 0;
	MAIL_INFO_SS mailInfo;
	TRASH_ITEM tTrashAttachedItem ;
	INT64 iRemainEly = 0;
	USERID	uiReceiverUserID = 0;
	CHARID	uiReceiverCharID = 0;
	CONTAINER_ITEM tAttachedItem;
	TRASH_ITEM tTrashStampItem ;
	DBPCItem tDBStampItem = {0,};
	
	memset(&mailInfo,0,sizeof(mailInfo));

	GETVALUE2(uiUserID);
	GETVALUE2(uiCharID);
	GETVALUE2(flagTrashItem);
	GETDATA2(&tTrashAttachedItem,sizeof(TRASH_ITEM));
	GETVALUE2(iRemainEly);
	GETVALUE2(uiReceiverUserID);
	GETVALUE2(uiReceiverCharID);
	GETDATA2(&mailInfo,sizeof(MAIL_INFO_SS)); // 2007.04.12 dhpark 보낼때의 위치에 맞춰서 위치조정함.
	GETDATA2(&tAttachedItem,sizeof(CONTAINER_ITEM));
	GETDATA2(&tTrashStampItem,sizeof(TRASH_ITEM));
	GETDATA2(&tDBStampItem,sizeof(DBPCItem));

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
		SC_ERROR("pGameDB == NULL");
		goto Code_2;
	}

	int iDBReturn = pGameDB->MailBox_Send(uiUserID, uiCharID, mailInfo, iRemainEly, uiReceiverUserID,uiReceiverCharID, tAttachedItem.Item.iItemNo, tDBStampItem);

	if(iDBReturn == 0)
	{
		iError = 0;
	}
	else if(iDBReturn == -4)
	{
		iError = 5007003;				// 수신자 불명
	}
	else
	{
		iError = DEFAULT_ERROR_ID; 
	}

Code_2:

	CPacketComposer packet(MAILBOX_DS_SEND);
	packet << iError << uiCharID << flagTrashItem;
	packet.PushBack(&tTrashAttachedItem,sizeof(TRASH_ITEM));
	packet << iRemainEly;
	packet << uiReceiverUserID;
	packet << uiReceiverCharID;
	packet.PushBack(&mailInfo,sizeof(MAIL_INFO_SS));
	packet.PushBack(&tAttachedItem,sizeof(CONTAINER_ITEM));
	packet.PushBack(&tTrashStampItem,sizeof(TRASH_ITEM));
	
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

DEFINE_DBJOB_PROC(MAILBOX_SD_DELETE)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	GLOBAL_STRING_ID iError = DEFAULT_ERROR_ID;
	CHARID	uiCharID = 0;
	GETVALUE2(uiCharID);

	UINT64	uiMailID = 0;
	GETVALUE2(uiMailID);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
		SC_ERROR("pGameDB == NULL");
		goto Code_3;
	}

	if(pGameDB->MailBox_Delete(uiCharID,uiMailID))
	{
		iError = 0;
	}

Code_3:

	CPacketComposer packet(MAILBOX_DS_DELETE);
	packet << iError << uiCharID;
	packet << uiMailID;
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

DEFINE_DBJOB_PROC(MAILBOX_SD_GETBODY)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	GLOBAL_STRING_ID iError = DEFAULT_ERROR_ID;
	CHARID	uiCharID = 0;
	GETVALUE2(uiCharID);

	UINT64	uiMailID = 0;
	GETVALUE2(uiMailID);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
		SC_ERROR("pGameDB == NULL");
		goto Code_4;
	}

	DECLARE_VAR(TCHAR,szMemo,MAILBOX_MAX_MEMO_LEN);
	UINT8 uiMemoLen = 0;

	if(pGameDB->MailBox_GetBody(uiMailID,szMemo,uiMemoLen))
	{
		iError = 0;
		LTrim(szMemo);
		uiMemoLen = _tcslen(szMemo);
		if(uiMemoLen > 0)
		{
			uiMemoLen += 1;			// null included
			uiMemoLen = BETWEEN(0,uiMemoLen,MAILBOX_MAX_MEMO_LEN+1);		
		}
	}

Code_4:

	CPacketComposer packet(MAILBOX_DS_GETBODY);
	packet << iError << uiCharID << uiMailID;
	if(iError == 0)
	{
		packet << uiMemoLen;
		if(uiMemoLen > 0)
			packet.PushBack(&szMemo,uiMemoLen);
	}
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

DEFINE_DBJOB_PROC(MAILBOX_SD_MOVEATTACHMENT)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	GLOBAL_STRING_ID iError = DEFAULT_ERROR_ID;
	CHARID	uiCharID = 0;
	GETVALUE2(uiCharID);

	UINT64	uiMailID = 0;
	GETVALUE2(uiMailID);

	DBPCItem	itemInfo = {0,};		// DB저장용아이템 정보

	GETDATA2(&itemInfo,sizeof(DBPCItem));

	UINT64 uiRemainEly = 0;
	UINT8 uiMailDeleted = 0;

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
		SC_ERROR("pGameDB == NULL");
		goto Code_6;
	}

	//if(pGameDB->MailBox_MoveAttachment(uiCharID,uiMailID, itemInfo.ContainerInfo.ContainerType,itemInfo.ContainerInfo.SlotIndex,uiRemainEly,uiMailDeleted))
	if(pGameDB->MailBox_MoveAttachment(uiCharID,uiMailID, itemInfo,uiRemainEly,uiMailDeleted))
	{
		iError = 0;
	}

Code_6:

	CPacketComposer packet(MAILBOX_DS_MOVEATTACHMENT);
	packet << iError << uiCharID << uiMailID;
	packet << uiRemainEly;
	packet.PushBack(&itemInfo,sizeof(DBPCItem));
	packet << uiMailDeleted;
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}
