// DBJobQueueThread_ETC.cpp

#include "StdAfx.h"

#include "DBJobQueueThread.h"

#include "PCMain.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// DBDataPC 에 추가됨
//
//// Game Option : DBLoad --> msgQ
//DEFINE_DBJOB_PROC(GAME_SD_GETOPTION)
//{
//	UINT32	uiCharID = 0;
//	UINT16	uiGameOptions = 0;
//
//	GETVALUE2(uiCharID);
//
//	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
//	if(!pGameDB)
//	{
//		assert(pGameDB && "pGameDB == NULL");
//		return;
//	}
//
//	CPacketComposer packet(GAME_DS_GETOPTION);
//	packet << uiCharID;
//
//	if(pGameDB->GameOption_Get(uiCharID,uiGameOptions))
//	{
//		packet << (GLOBAL_STRING_ID)0;
//		packet << uiGameOptions;
//	}
//	else
//	{
//		packet << (GLOBAL_STRING_ID)DEFAULT_ERROR_ID;
//	}
//	GetPacketMsgQueue()->PushBack(packet);
//}
//
//// Game Option : DBSave
//DEFINE_DBJOB_PROC(GAME_SD_SETOPTION)
//{
//	UINT32 uiCharID = 0;
//	UINT16 uiGameOptions = 0;
//
//	GETVALUE2(uiCharID);
//	GETVALUE2(uiGameOptions);
//
//	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
//	if(!pGameDB)
//	{
//		assert(pGameDB && "pGameDB == NULL");
//		return;
//	}
//
//	CPacketComposer packet(GAME_DS_SETOPTION);
//	packet << uiCharID;
//
//	if(pGameDB->GameOption_Set(uiCharID,uiGameOptions))
//	{
//		packet << (GLOBAL_STRING_ID)0;
//		packet << uiGameOptions;
//	}
//	else
//	{
//		packet << (GLOBAL_STRING_ID)DEFAULT_ERROR_ID;
//	}
//	GetPacketMsgQueue()->PushBack(packet);
//}


// 이벤트미션 발견(To DB)
//EVENTMISSION_SD_RAISE,
// INSTANCE_ID		InstanceID;			// PC의 키
// USERID			UserID;				// User의 DB키
// CHARID			CharID;				// PC의 DB키
// int				iMissionID;			// 이벤트미션아이디
// UINT8			iMissionType;		// 이벤트미션타입
// int				iMissionFlag;		// 이벤트미션플래그
// int				arrMissionFlag[];	// 웨이포인트데이터
// int				iItemCnt;			// 보상용 DB아이템 정보 개수
// DBPCItem			stDBPCItem;			// 보상용 DB아이템 정보
// DBPCItem			stDBPCItem;			// 보상용 DB아이템 정보
// DBPCItem			stDBPCItem;			// 보상용 DB아이템 정보
// ...									// 보상용 DB아이템 정보 개수만큼
DEFINE_DBJOB_PROC(EVENTMISSION_SD_RAISE)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	INSTANCE_ID		InstanceID;
	USERID			UserID;
	CHARID			CharID;
	int				iMissionID;
	UINT8			iMissionType;
	int				iMissionFlag;
	int				arrMissionFlag[MAX_EVENT_MISSION_DATA];
	int				iItemCnt;
	DBPCItem		arrDBPCItem[MAX_EVENT_MISSION_ITEM];
	
	ZeroMemory(arrDBPCItem, sizeof(DBPCItem)*MAX_EVENT_MISSION_ITEM);

	GETVALUE2(InstanceID);
	GETVALUE2(UserID);
	GETVALUE2(CharID);
	GETVALUE2(iMissionID);
	GETVALUE2(iMissionType);
	GETVALUE2(iMissionFlag);
	GETDATA2(arrMissionFlag, sizeof(int)*MAX_EVENT_MISSION_DATA);
	GETVALUE2(iItemCnt);
	for(int i=0; i<iItemCnt; i++)
	{
		GETDATA2(&arrDBPCItem[i], sizeof(DBPCItem));
	}

	CPCMain::Proc_EVENTMISSION_SD_RAISE(InstanceID, UserID, CharID, iMissionID, iMissionType, iMissionFlag, arrMissionFlag, iItemCnt, arrDBPCItem);

}