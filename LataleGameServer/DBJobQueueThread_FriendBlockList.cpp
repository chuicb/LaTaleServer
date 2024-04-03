// DBJobQueueThread_FriendBlocList.cpp
#include "StdAfx.h"

#include "pcmain.h"
#include "PCManager.h"

#include "DBJobQueueThread.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// 模备 格废 
DEFINE_DBJOB_PROC(FRIEND_SD_GETLIST)
{
	UNREFERENCED_PARAMETER(dwLen);

	CHARID	uiCharID;
	GETVALUE2(uiCharID);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB && "pGameDB == NULL");
		return;
	}

	CPC* pPC = GetPCMgr()->FindByCharID(uiCharID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		if(pGameDB->FriendList_GetList(uiCharID,pPC->GetFriendList()))
		{
			CPacketComposer packet(FRIEND_DS_GETLIST);
			packet << uiCharID;
			GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());

			pPC->GetFriendList().CheckDBLoaded();
		}
		else
		{
			// Log
		}
	}
}

// 模备 眠啊
//DEFINE_DBJOB_PROC(FRIEND_SD_CHECK)
//{
//	UNREFERENCED_PARAMETER(pBuffer);
//	UNREFERENCED_PARAMETER(dwLen);
//
//	CHARID	uiCharID;
//	UINT8	len;
//	DECLARE_VAR(TCHAR,szFriendName,MAX_LEN_NAME);
//
//	GETVALUE2(uiCharID);
//	GETVALUE2(len);
//	len = min(len,LEN_NAME);
//	GETDATA2(szFriendName,len);
//
//	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
//	if(!pGameDB)
//	{
//		assert(pGameDB && "pGameDB == NULL");
//		return;
//	}
//
//	int resultCode = 0;
//	USERID uiFriendUserID = 0;
//	CHARID uiFriendCharID = 0;
//
//	if(!pGameDB->FriendList_Check(uiCharID,szFriendName,resultCode, uiFriendUserID, uiFriendCharID))
//	{
//		ErrorLog("FriendCheck() failed. uiCharId = [%u] charName=[%s] resultCode=[%d]\n",uiCharID,szFriendName,resultCode);
//
//		resultCode = LT_ERROR_DBERROR;
//	}
//
//	CPacketComposer packet(FRIEND_DS_CHECK);
//	packet << (RESULTCODE)resultCode;
//	packet << uiCharID;
//	packet << uiFriendUserID;
//	packet << uiFriendCharID;
//	packet << len;
//	packet.PushBack(szFriendName,len);
//	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
//}

#ifdef __NEW_FRIEND
DEFINE_DBJOB_PROC(FRIEND_SD_ADD)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	int			iCharID		= 0;
	FRIEND_INFO friendInfo = {0,};

	GETVALUE2(iCharID);
	GETDATA2(&friendInfo,sizeof(FRIEND_INFO));

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB && "pGameDB == NULL");
		return;
	}

	int resultCode = 0;
	if(!pGameDB->FriendList_Add(resultCode, iCharID, friendInfo))
	{
		ErrorLog("FriendList_Add() failed. charID=[%d] charName1=[%s] resultCode=[%d]\n",iCharID, friendInfo.szCharName, resultCode);
	}
}

#else
DEFINE_DBJOB_PROC(FRIEND_SD_ADD)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	FRIEND_INFO friendInfo1 = {0,};
	FRIEND_INFO friendInfo2 = {0,};

	GETDATA2(&friendInfo1,sizeof(FRIEND_INFO));
	GETDATA2(&friendInfo2,sizeof(FRIEND_INFO));

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB && "pGameDB == NULL");
		return;
	}

	int resultCode = 0;
	if(!pGameDB->FriendList_Add3(resultCode,friendInfo1, friendInfo2))
	{
		ErrorLog("FriendList_Add() failed. charName1=[%s] charName2=[%s] resultCode=[%d]\n",friendInfo1.szCharName, friendInfo2.szCharName,resultCode);
	}
}
#endif
// 模备 昏力
DEFINE_DBJOB_PROC(FRIEND_SD_DELETE)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID	uiCharID;
	UINT8	len;
	DECLARE_VAR(TCHAR,szFriendName,MAX_LEN_NAME);

	GETVALUE2(uiCharID);
	GETVALUE2(len);
	len = min(len,LEN_NAME);
	GETDATA2(szFriendName,len);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB && "pGameDB == NULL");
		return;
	}

	if(!pGameDB->FriendList_Delete(uiCharID,szFriendName))
	{
		// Log
	}
}


// 瞒窜 格废 
DEFINE_DBJOB_PROC(BLOCK_SD_GETLIST)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID	uiCharID;
	GETVALUE2(uiCharID);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB && "pGameDB == NULL");
		return;
	}

	CPC* pPC = GetPCMgr()->FindByCharID(uiCharID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		if(pGameDB->BlockList_GetList(uiCharID,pPC->GetBlockList()))
		{
			CPacketComposer packet(BLOCK_DS_GETLIST);
			packet << uiCharID;
			GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());

			pPC->GetBlockList().CheckDBLoaded();
		}
		else
		{
			// Log
		}
	}
}

DEFINE_DBJOB_PROC(BLOCK_SD_ADD)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID	uiCharID;
	UINT8	len;
	DECLARE_VAR(TCHAR,szCharName,MAX_LEN_NAME);

	GETVALUE2(uiCharID);
	GETVALUE2(len);
	len = min(len,LEN_NAME);
	GETDATA2(szCharName,len);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB && "pGameDB == NULL");
		return;
	}

	int resultCode = 0;
	if(!pGameDB->BlockList_Add(uiCharID,szCharName,resultCode))
	{
		ErrorLog("BlockList_Add() failed. uiCharId = [%u] charName=[%s] resultCode=[%d]\n",uiCharID,szCharName,resultCode);
	}

	CPacketComposer packet(BLOCK_DS_ADD);
	packet << (RESULTCODE)resultCode;
	packet << uiCharID;
	packet << len;
	packet.PushBack(szCharName,len);
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

DEFINE_DBJOB_PROC(BLOCK_SD_DELETE)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID	uiCharID;
	UINT8	len;
	DECLARE_VAR(TCHAR,szCharName,MAX_LEN_NAME);

	GETVALUE2(uiCharID);
	GETVALUE2(len);
	len = min(len,LEN_NAME);
	GETDATA2(szCharName,len);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB && "pGameDB == NULL");
		return;
	}

	if(!pGameDB->BlockList_Delete(uiCharID,szCharName))
	{
		// Log
	}
}
