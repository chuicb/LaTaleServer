// DBJobQueueThread_Quest.cpp

#include "StdAfx.h"

#include "pcmain.h"
#include "DBJobQueueThread.h"


#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// 미션 추가(DB)
// MISSION_SD_INSERT,
// CHARID			CharID;			// PC의 DB키
// MISSION			stMission;		// 미션정보
DEFINE_DBJOB_PROC(MISSION_SD_INSERT)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID			CharID;
	MISSION			stMission;

	GETVALUE2(CharID);
	GETDATA2(&stMission, sizeof(MISSION));

	CPCMain::Proc_MISSION_SD_INSERT(CharID, &stMission);
}

// 미션 값변경(DB)
// MISSION_SD_UPDATE,
// CHARID			CharID;			// PC의 DB키
// MISSION			stMission;		// 미션정보
DEFINE_DBJOB_PROC(MISSION_SD_UPDATE)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID			CharID;
	MISSION			stMission;

	GETVALUE2(CharID);
	GETDATA2(&stMission, sizeof(MISSION));

	CPCMain::Proc_MISSION_SD_UPDATE(CharID, &stMission);
}

// 미션 삭제(DB)
// MISSION_SD_DELETE,
// CHARID			CharID;			// PC의 DB키
// MISSION			stMission;		// 미션정보
DEFINE_DBJOB_PROC(MISSION_SD_DELETE)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID			CharID;
	MISSION			stMission;

	GETVALUE2(CharID);
	GETDATA2(&stMission, sizeof(MISSION));

	CPCMain::Proc_MISSION_SD_DELETE(CharID, &stMission);
}

// 퀘스트 수락(To DB)
// QUEST_SD_ACCEPT,
// INSTANCE_ID		InstanceID;		// PC의 키
// USERID			UID;			// User의 DB키
// CHARID			CharID;			// PC의 DB키
// QUEST			stQuest;		// 퀘스트 정보
// int				iItemCnt;		// DB저장용아이템 개수
// DBPCItem			stDBPCItem;		// DB저장용아이템 정보
// DBPCItem			stDBPCItem;		// DB저장용아이템 정보
// DBPCItem			stDBPCItem;		// DB저장용아이템 정보
// ...								// DB저장용아이템 개수만큼
// UINT8			byAcceptType;	// 퀘스트 수락 타입(1:NPC, 2:공유, 4:아이템, 8:이벤트)
DEFINE_DBJOB_PROC(QUEST_SD_ACCEPT)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	INSTANCE_ID		InstanceID;
	USERID			UserID;
	CHARID			CharID;
	QUEST			stQuest;
	int				iItemCnt;
	DBPCItem		arrDBPCItem[QUEST_MAX_ACQUISITION_ITEM];
	UINT8			byAcceptType = 0;	// 퀘스트 수락 타입(1:NPC, 2:공유, 4:아이템, 8:이벤트)

	ZeroMemory(arrDBPCItem, sizeof(DBPCItem)*QUEST_MAX_ACQUISITION_ITEM);

	GETVALUE2(InstanceID);
	GETVALUE2(UserID);
	GETVALUE2(CharID);
	GETDATA2(&stQuest, sizeof(QUEST));
	GETVALUE2(iItemCnt);
	for(int i=0; i<iItemCnt; i++)
	{
		GETDATA2(&arrDBPCItem[i], sizeof(DBPCItem));
	}
#ifdef __ADD_QUEST_SHARE
	GETVALUE2(byAcceptType);

	CPCMain::Proc_QUEST_SD_ACCEPT2(InstanceID, UserID, CharID, &stQuest, iItemCnt, arrDBPCItem, byAcceptType);
#else

	CPCMain::Proc_QUEST_SD_ACCEPT(InstanceID, UserID, CharID, &stQuest, iItemCnt, arrDBPCItem);
#endif
}

// 퀘스트포기시 DB저장. 결과없음. 미션은 삭제하고 퀘템은 삭제하지 않습니다.
// QUEST_SD_CANCEL,
// CHARID			CharID;			// PC의 DB키
// QUEST			stQuest;		// 퀘스트 정보
DEFINE_DBJOB_PROC(QUEST_SD_CANCEL)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID			CharID;
	QUEST			stQuest;

	GETVALUE2(CharID);
	GETDATA2(&stQuest, sizeof(QUEST));

	CPCMain::Proc_QUEST_SD_CANCEL(CharID, &stQuest);
}

// 퀘스트 완료(To DB)
// QUEST_SD_FINISH,
// INSTANCE_ID		InstanceID;			// PC의 키
// USERID			UID;				// User의 DB키
// CHARID			CharID;				// PC의 DB키
// QUEST			stQuest;			// 퀘스트 정보
// int				iDBPCDelItemCnt;	// 삭제용 DB아이템 정보 개수
// DBPCItem			stDBPCDelItem;		// 삭제용 DB아이템 정보
// DBPCItem			stDBPCDelItem;		// 삭제용 DB아이템 정보
// DBPCItem			stDBPCDelItem;		// 삭제용 DB아이템 정보
// ...									// 삭제용 DB아이템 정보 개수만큼
// int				iRewardID;			// 보상아이디(DB저장후 PC메모리상의 보상을 위한 정보)
// INT64			iExp;				// 보상이 포함된 경험치
// INT64			iEly;				// 보상이 포함된 돈
// int				iFame;				// 보상이 포함된 명성치
// int				iItemCnt;			// 보상용 DB아이템 정보 개수
// DBPCItem			stDBPCItem;			// 보상용 DB아이템 정보
// DBPCItem			stDBPCItem;			// 보상용 DB아이템 정보
// DBPCItem			stDBPCItem;			// 보상용 DB아이템 정보
// ...									// 보상용 DB아이템 정보 개수만큼
DEFINE_DBJOB_PROC(QUEST_SD_FINISH)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	INSTANCE_ID		InstanceID;
	USERID			UserID;
	CHARID			CharID;
	QUEST			stQuest;
	int				iDBPCDelItemCnt;
	DBPCItem		arrDBPCDelItem[QUEST_MAX_CONSUMPTION_ITEM*QUEST_MAX_DIVIDE_ITEM];
	int				iRewardID;			// 보상아이디(DB저장후 PC메모리상의 보상을 위한 정보)
	INT64			iExp;				// 보상이 포함된 경험치
	INT64			iEly;				// 보상이 포함된 돈
	int				iFame;				// 보상이 포함된 명성치
	int				iItemCnt;
	DBPCItem		arrDBPCItem[QUESTREWARD_MAX_ITEM];

	ZeroMemory(arrDBPCDelItem, sizeof(DBPCItem)*QUEST_MAX_CONSUMPTION_ITEM*QUEST_MAX_DIVIDE_ITEM);
	ZeroMemory(arrDBPCItem, sizeof(DBPCItem)*QUESTREWARD_MAX_ITEM);

	GETVALUE2(InstanceID);
	GETVALUE2(UserID);
	GETVALUE2(CharID);
	GETDATA2(&stQuest, sizeof(QUEST));
	GETVALUE2(iDBPCDelItemCnt);
	for(int i=0; i<iDBPCDelItemCnt; i++)
	{
		GETDATA2(&arrDBPCDelItem[i], sizeof(DBPCItem));
	}
	GETVALUE2(iRewardID);
	GETVALUE2(iExp);
	GETVALUE2(iEly);
	GETVALUE2(iFame);
	GETVALUE2(iItemCnt);
	for(int i=0; i<iItemCnt; i++)
	{
		GETDATA2(&arrDBPCItem[i], sizeof(DBPCItem));
	}

	CPCMain::Proc_QUEST_SD_FINISH(InstanceID, UserID, CharID, &stQuest, iDBPCDelItemCnt, arrDBPCDelItem, iRewardID, iExp, iEly, iFame, iItemCnt, arrDBPCItem);
}
