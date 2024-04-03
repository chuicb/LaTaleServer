// DBJobQueueThread_Quest.cpp

#include "StdAfx.h"

#include "pcmain.h"
#include "DBJobQueueThread.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// 새 웨이포인트 발견(To DB)
// WAYPOINT_SD_FIND,
// CHARID			CharID;			// PC의 DB키
// int				arrWayPoint[];	// 웨이포인트데이터
DEFINE_DBJOB_PROC(WAYPOINT_SD_FIND)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID			CharID;
	int				arrWayPoint[WAYPOINT_SIZE_DATA] = {0,};

	GETVALUE2(CharID);
	GETDATA2(arrWayPoint, sizeof(int)*WAYPOINT_SIZE_DATA);

	CPCMain::Proc_WAYPOINT_SD_FIND(CharID, arrWayPoint);
}

// 선택한 웨이포인트로 이동(To DB)
// WAYPOINT_SD_MOVE,
// USERID			UserID;				// User의 DB키
// CHARID			CharID;				// PC의 DB키
// int				iDBPCDelItemCnt;	// 삭제용 DB아이템 정보 개수
// DBPCItem			stDBPCDelItem;		// 삭제용 DB아이템 정보
// DBPCItem			stDBPCDelItem;		// 삭제용 DB아이템 정보
// DBPCItem			stDBPCDelItem;		// 삭제용 DB아이템 정보
// ...									// 삭제용 DB아이템 정보 개수만큼
DEFINE_DBJOB_PROC(WAYPOINT_SD_MOVE)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	USERID			UserID;
	CHARID			CharID;
	int				iDBPCDelItemCnt;
	DBPCItem		arrDBPCDelItem[WAYPOINT_MAX_CONSUMPTION_ITEM*WAYPOINT_MAX_DIVIDE_ITEM];

	ZeroMemory(arrDBPCDelItem, sizeof(DBPCItem)*WAYPOINT_MAX_CONSUMPTION_ITEM*WAYPOINT_MAX_DIVIDE_ITEM);

	GETVALUE2(UserID);
	GETVALUE2(CharID);
	GETVALUE2(iDBPCDelItemCnt);
	for(int i=0; i<iDBPCDelItemCnt; i++)
	{
		GETDATA2(&arrDBPCDelItem[i], sizeof(DBPCItem));
	}

	CPCMain::Proc_WAYPOINT_SD_MOVE(UserID, CharID, iDBPCDelItemCnt, arrDBPCDelItem);
}
