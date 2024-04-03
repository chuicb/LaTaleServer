// ODBC4GameDB_MailBox.cpp

#include "StdAfx.h"
#include "PC.h"
#include "ODBC4GameDB.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

bool CODBC4GameDB::MailBox_GetCount(TCHAR* pszCharName,int& nTotalMailEntry)
{ 
	int iReturn = -1;

	nTotalMailEntry = 0;

	InitBindParam();
	BindParam(iReturn,SQL_PARAM_OUTPUT); 
	BindParamVarChar(pszCharName,_tcslen(pszCharName));
	BindParam(nTotalMailEntry,SQL_PARAM_OUTPUT); 

	bool bok = ExecuteDirect(TEXT("{? = call dbo.xp_MailBox_GetCount(?,?)}"));
	if(bok && iReturn == 0)
	{
		return true;
	}

	return false;  
}

// 내부에서 패킷 송신(로긴시 모든 메일 목록을 클라이언트에 전송하기 위함)
bool CODBC4GameDB::MailBox_GetList2(TCHAR* pszCharName,UINT32 uiCharID)
{ 
	InitBindParam();
	BindParamVarChar(pszCharName,_tcslen(pszCharName));
#ifdef _USE_AUCTION
	bool bok = ExecuteDirect(TEXT("{call dbo.xp_MailBox_GetList3(?)}"));
#else
	bool bok = ExecuteDirect(TEXT("{call dbo.xp_MailBox_GetList2(?)}"));
#endif
	if(!bok) return false;

	int nTotalMailEntry = 0;
	int nMaxMailEntry = MAILBOX_MAX_ENTRY;
	CONTAINER_ITEM	containerItem[MAILBOX_MAX_ENTRY];				
	MAIL_HEADER_ATTACHMENT_SS	mailHeaderInfo[MAILBOX_MAX_ENTRY];		// 메일헤더 정보
	memset(&mailHeaderInfo,0,sizeof(mailHeaderInfo));
	memset(&containerItem,0,sizeof(containerItem));

	MAIL_HEADER_ATTACHMENT_SS mailHeader;
	memset(&mailHeader,0,sizeof(mailHeader));
	DECLARE_VAR(TCHAR,szSubject,MAILBOX_MAX_SUBJECT_LEN);

	CONTAINER_ITEM additionalInfo;
	memset(&additionalInfo,0,sizeof(additionalInfo));

	//MailID,SendTime,Sender,Subject,Ely,ReadFlag

	UINT8 containerType = 0;

	InitBindCol();
	BindCol(mailHeader.uiMailID);							// from tbluMailBox
#ifdef _USE_AUCTION
	BindCol(mailHeader.iType);							// from tbluMailBox	
#endif
	BindCol(mailHeader.tmSendTime);
	BindCol(mailHeader.szSender,LEN_NAME+1);
	BindCol(szSubject,MAILBOX_MAX_SUBJECT_LEN+1);
	BindCol(mailHeader.uiEly);
	BindCol(mailHeader.uiReadFlag);

	BindCol(mailHeader.uiItemNo);							// from tbluItem2
	BindCol(containerType);
	BindCol(additionalInfo.SlotInfo.SlotIndex);
	BindCol(additionalInfo.Item.iItemID);
	BindCol(additionalInfo.Item.iStackCount);
	BindCol(additionalInfo.Item.iRare);
	for(int i=0;i<MAX_ITEM_OPT;++i)
	{
		BindCol(additionalInfo.Item.Opt[i].iID); 
		BindCol(additionalInfo.Item.Opt[i].iValue);
	}
	BindCol(additionalInfo.Item.iOptPoint);
	BindCol(additionalInfo.Item.iBackPrice);

	nTotalMailEntry = 0; 

	while(Fetch())
	{
		if(mailHeader.uiMailID > 0)
		{
			Trim(mailHeader.szSender);
			Trim(szSubject);

			memcpy(&mailHeaderInfo[nTotalMailEntry],&mailHeader,sizeof(MAIL_HEADER_ATTACHMENT));
			_tcsncpy(mailHeaderInfo[nTotalMailEntry].szSubject,szSubject,MAILBOX_MAX_SUBJECT_LEN);
			memcpy(&containerItem[nTotalMailEntry],&additionalInfo,sizeof(CONTAINER_ITEM));

			mailHeaderInfo[nTotalMailEntry].uiItemID = additionalInfo.Item.iItemID;
			mailHeaderInfo[nTotalMailEntry].uiItemCount = additionalInfo.Item.iStackCount;

			containerItem[nTotalMailEntry].SlotInfo.ContainerType = (CONTAINER_TYPE)containerType;
			containerItem[nTotalMailEntry].Item.iItemNo = mailHeader.uiItemNo;

			if(nMaxMailEntry <= ++nTotalMailEntry)
			{
				// 30여개씩 나누어서 패킷 전송

				GLOBAL_STRING_ID iError = 0;

				CPacketComposer packet(MAILBOX_DS_GETLIST);
				packet << iError << uiCharID;
				packet << (UINT8)nTotalMailEntry;
				if(nTotalMailEntry > 0)
				{
					packet.PushBack(&mailHeaderInfo,sizeof(MAIL_HEADER_ATTACHMENT_SS)*nTotalMailEntry);
					packet.PushBack(&containerItem,sizeof(CONTAINER_ITEM)*nTotalMailEntry);
				}
				GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());

				nTotalMailEntry = 0;
			}
		}

		memset(&mailHeader,0,sizeof(mailHeader));
		memset(&additionalInfo,0,sizeof(additionalInfo));
		containerType = 0;
	}
	CloseCursor(); 


	if(nTotalMailEntry > 0)
	{
		// 나머지 페이지 전송

		GLOBAL_STRING_ID iError = 0;

		CPacketComposer packet(MAILBOX_DS_GETLIST);
		packet << iError << uiCharID;
		packet << (UINT8)nTotalMailEntry;
		packet.PushBack(&mailHeaderInfo,sizeof(MAIL_HEADER_ATTACHMENT_SS)*nTotalMailEntry);
		packet.PushBack(&containerItem,sizeof(CONTAINER_ITEM)*nTotalMailEntry);
	
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
	}

	return true; 
}

int CODBC4GameDB::MailBox_Receiver_Check(MAIL_INFO_SS& mailInfo, UINT32& uiReceiverUserID,UINT32& uiReceiverCharID, UINT8 iMaxCount )
{ 
	int iReturn = 0;
	InitBindParam();
	BindParam(iReturn,SQL_PARAM_OUTPUT); 

	int nLen = 0; 
	BindParamVarChar(mailInfo.szReceiver,_tcslen(mailInfo.szReceiver));
	BindParam(iMaxCount);

	bool bok = ExecuteDirect(TEXT("{? = call dbo.xp_MailBox_Receiver_Check(?,?)}"));
	if(bok && iReturn == 0)
	{
		InitBindCol();
		BindCol(uiReceiverUserID);
		BindCol(uiReceiverCharID);
		if(Fetch())
		{
			CloseCursor(); 
			return 0;
		}
	}

	if(!bok)
		return -1;

	return iReturn; 
}

int CODBC4GameDB::MailBox_Send(USERID uiUserID, CHARID uiCharID, MAIL_INFO_SS& mailInfo, INT64& iRemainEly,UINT32& uiReceiverUserID,UINT32& uiReceiverCharID, ITEMNO& iAttachedItemNo, DBPCItem& tDBStampItem)
{ 
	int iReturn = 0;
	InitBindParam();
	BindParam(iReturn,SQL_PARAM_OUTPUT); 

	int nLen = 0; 
	BindParam(uiUserID);
	BindParam(uiCharID);
	BindParamVarChar(mailInfo.szSender,_tcslen(mailInfo.szSender));
	BindParam(uiReceiverUserID);
	BindParam(uiReceiverCharID);
	BindParamVarChar(mailInfo.szReceiver,_tcslen(mailInfo.szReceiver));
	BindParamVarChar(mailInfo.szSubject,MAILBOX_MAX_SUBJECT_LEN);
	BindParamVarChar(mailInfo.szMemo,MAILBOX_MAX_MEMO_LEN);
	BindParam(iRemainEly);
	INT64 iAttachEly = (INT64)mailInfo.uiEly; // 2007.04.12 dhpark 첨부된 엘리 추가
	BindParam(iAttachEly);
	BindParam(iAttachedItemNo);
	BindParam(tDBStampItem.ItemData.iItemNo);
	BindParam(tDBStampItem.ItemData.iStackCount);

#ifdef _USE_AUCTION
	bool bok = ExecuteDirect(TEXT("{? = call dbo.xp_MailBox_Send3(?,?,?,?,?,?, ?,?, ?,?,?,?,?)}"));
#else
	bool bok = ExecuteDirect(TEXT("{? = call dbo.xp_MailBox_Send2(?,?,?,?,?,?, ?,?, ?,?,?,?,?)}"));
#endif
	if(bok && iReturn == 0)
	{
		InitBindCol();
		BindCol(mailInfo.uiMailID);
		BindCol(mailInfo.tmSendTime); 

		if(Fetch())
		{
			CloseCursor(); 
			return 0;
		}
	}

	if(!bok)
		return -1;

	return iReturn; 
}

bool CODBC4GameDB::MailBox_Delete(UINT32 uiCharID,UINT64 uiMailID)
{ 
	InitBindParam();
	BindParam(uiCharID);
	BindParam(uiMailID);

	bool bok = ExecuteDirect(TEXT("{call dbo.xp_MailBox_Delete(?,?)}"));
	if(!bok) return false;

	return true; 
}

bool CODBC4GameDB::MailBox_GetBody(UINT64 uiMailID,TCHAR* pszMemo,UINT8& uiMemoLen)
{ 
	int iReturn = 0;
	InitBindParam();
	BindParam(iReturn,SQL_PARAM_OUTPUT);
	BindParam(uiMailID);

	bool bok = ExecuteDirect(TEXT("{? = call dbo.xp_MailBox_GetBody(?)}"));
	if(!bok) return false;

	InitBindCol();
	BindCol(pszMemo,MAILBOX_MAX_MEMO_LEN+1);

	if(Fetch())
	{
		CloseCursor(); 
		return true;
	}
	CloseCursor(); 
	return false; 
}

bool CODBC4GameDB::MailBox_MoveAttachment(UINT32 uiCharID,UINT64 uiMailID, DBPCItem& tDBPCItem,UINT64& uiRemainEly,UINT8& uiMailDeleted)
{ 
	InitBindParam();

	int iReturn = -1; 
	BindParam(iReturn,SQL_PARAM_OUTPUT);
	BindParam(uiCharID);
	BindParam(uiMailID);
	BindParam(tDBPCItem.ContainerInfo.ContainerType);
	BindParam(tDBPCItem.ContainerInfo.SlotIndex);
	BindParam(tDBPCItem.ItemData.StartTime, SQL_PARAM_OUTPUT );

	bool bok = ExecuteDirect(TEXT("{? = call dbo.xp_MailBox_MoveAttachment(?,?,?,?,?)}")); 
	if(!bok) return false;

	uiRemainEly = 0;
	uiMailDeleted = 0;		// Attached Item & Ely가 처리된 후, Memo 내용이 없으면 자동 메일 삭제됨

	InitBindCol();
	BindCol(uiRemainEly);
	BindCol(uiMailDeleted);
	BindCol(tDBPCItem.ItemData.iLifeTime);

	if(Fetch())
	{
		CloseCursor(); 

		if(iReturn != 0)
			return false;

		return true;
	}
	CloseCursor(); 
	return false; 
}

bool CODBC4GameDB::Item_GetItemInfo(UINT64 uiItemNo,DBPCItem &tDBPCItem)
{ 
	int iReturn = 0; 
	InitBindParam();
	BindParam(iReturn,SQL_PARAM_OUTPUT);
	BindParam(uiItemNo);

	bool bok = ExecuteDirect(TEXT("{? = call dbo.xp_Item_GetByItemNO(?)}")); 
	if(bok && iReturn == 0)
	{
		tDBPCItem.ItemData.iItemNo	= uiItemNo;

		InitBindCol();
		BindCol(tDBPCItem.ContainerInfo.ContainerType	);
		BindCol(tDBPCItem.ContainerInfo.SlotIndex		);
		BindCol(tDBPCItem.ItemData.iItemID				);
		BindCol(tDBPCItem.ItemData.iStackCount			);
		BindCol(tDBPCItem.ItemData.iRare				);

		for(int i=0; i< MAX_ITEM_OPT; ++i)
		{
			BindCol(tDBPCItem.ItemData.Opt[i].iID		);
			BindCol(tDBPCItem.ItemData.Opt[i].iValue	);
		}

		BindCol(tDBPCItem.ItemData.iOptPoint			);
		BindCol(tDBPCItem.ItemData.iBackPrice			);
		BindCol(tDBPCItem.ItemData.IsCash);
		BindCol(tDBPCItem.ItemData.iTimeType);
		BindCol(tDBPCItem.ItemData.iLifeTime);
		BindCol(tDBPCItem.ItemData.StartTime);


		if(Fetch())
		{
			CloseCursor(); 
			return true;
		}
	}

	return false; 
}
