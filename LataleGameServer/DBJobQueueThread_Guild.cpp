// DBJobQueueThread_Quest.cpp

#include "StdAfx.h"

#include "pcmain.h"
#include "DBJobQueueThread.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// 길드 생성(To DB)
//GUILD_SD_CREATE,
// INSTANCE_ID		InstanceID;							// PC의 키
// CHARID			CharID;								// PC의 DB키
// UINT8			byGrade;							// 직책
// GUILD			stGuild;							// 길드정보
// INT64			iRemainEly;							// 수정된 돈
// int				iDBPCDelItemCnt;					// 삭제용 DB아이템 정보 개수
// DBPCItem			stDBPCDelItem;						// 삭제용 DB아이템 정보
// ...													// 삭제용 DB아이템 정보 개수만큼
DEFINE_DBJOB_PROC(GUILD_SD_CREATE)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	INSTANCE_ID		InstanceID;
	CHARID			CharID;
	UINT8			byGrade;							// 직책
	GUILD			stGuild;							// 길드정보
	INT64			iRemainEly;							// 수정된 돈
	int				iDBPCDelItemCnt;
	DBPCItem		arrDBPCDelItem[GUILD_MAX_CONSUMPTION_ITEM_CREATE];
	ZeroMemory(arrDBPCDelItem, sizeof(DBPCItem)*GUILD_MAX_CONSUMPTION_ITEM_CREATE);

	GETVALUE2(InstanceID);
	GETVALUE2(CharID);
	GETVALUE2(byGrade);
	GETDATA2(&stGuild, sizeof(GUILD));
	GETVALUE2(iRemainEly);
	GETVALUE2(iDBPCDelItemCnt);
	for(int i=0; i<iDBPCDelItemCnt; i++)
	{
		GETDATA2(&arrDBPCDelItem[i], sizeof(DBPCItem));
	}

	CPCMain::Proc_GUILD_SD_CREATE(InstanceID, CharID, byGrade, &stGuild, iRemainEly, iDBPCDelItemCnt, arrDBPCDelItem);
}

// 묘목심기(To DB)
//GUILD_SD_PLANT,
// CHARID			CharID;								// PC의 DB키
// INT32			iGNum;								// 길드DBNum
// UINT32			uiCropID;							// 묘목아이디
// INT32			iRemainTime;						// 남은시간
// DBPCItem			stDBPCDelItem;						// 삭제용 DB아이템 정보
DEFINE_DBJOB_PROC(GUILD_SD_PLANT)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID			CharID;
	INT32			iGNum;								// 길드DBNum
	UINT32			uiCropID;							// 묘목아이디
	INT32			iRemainTime;						// 남은시간
	DBPCItem		stDBPCDelItem;
	ZeroMemory(&stDBPCDelItem, sizeof(DBPCItem));

	GETVALUE2(CharID);
	GETVALUE2(iGNum);
	GETVALUE2(uiCropID);
	GETVALUE2(iRemainTime);
	GETDATA2(&stDBPCDelItem, sizeof(DBPCItem));

	CPCMain::Proc_GUILD_SD_PLANT(CharID, iGNum, uiCropID, iRemainTime, &stDBPCDelItem);
}

// 비료/촉진제 주기(To DB). 인던서버에서는 캐릭터의 아이템정보만 삭제합니다.
//GUILD_SD_NOURISH,
// CHARID			CharID;								// PC의 DB키
// DBPCItem			stDBPCDelItem;						// 삭제용 DB아이템 정보
DEFINE_DBJOB_PROC(GUILD_SD_NOURISH)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID			CharID;
	DBPCItem		stDBPCDelItem;
	ZeroMemory(&stDBPCDelItem, sizeof(DBPCItem));

	GETVALUE2(CharID);
	GETDATA2(&stDBPCDelItem, sizeof(DBPCItem));

	CPCMain::Proc_GUILD_SD_NOURISH(CharID, &stDBPCDelItem);
}

// 랭크업(To DB)
//GUILD_SD_RANKUP,
// CHARID			CharID;								// PC의 DB키
// INT32			iGNum;								// 길드DBNum
// UINT8			byGRank;							// New길드랭크
// INT64			iRemainEly;							// 수정된 돈
// DBPCItem			stDBPCDelItem;						// 삭제용 DB아이템 정보
DEFINE_DBJOB_PROC(GUILD_SD_RANKUP)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID			CharID;
	INT32			iGNum;								// 길드DBNum
	UINT8			byGRank;							// New길드랭크
	INT64			iRemainEly;							// 수정된 돈
	DBPCItem		stDBPCDelItem;
	ZeroMemory(&stDBPCDelItem, sizeof(DBPCItem));

	GETVALUE2(CharID);
	GETVALUE2(iGNum);
	GETVALUE2(byGRank);
	GETVALUE2(iRemainEly);
	GETDATA2(&stDBPCDelItem, sizeof(DBPCItem));

	CPCMain::Proc_GUILD_SD_RANKUP(CharID, iGNum, byGRank, iRemainEly, &stDBPCDelItem);
}

// 길드포인트 갱신(To DB)
//GUILD_SD_GPOINT,
// CHARID			CharID;								// PC의 DB키
// INT32			iGNum;								// 길드DBNum
// INT32			iGPoint;							// 길드포인트
DEFINE_DBJOB_PROC(GUILD_SD_GPOINT)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID			CharID;
	INT32			iGNum;								// 길드DBNum
	INT32			iGPoint;							// 길드포인트

	GETVALUE2(CharID);
	GETVALUE2(iGNum);
	GETVALUE2(iGPoint);

	CPCMain::Proc_GUILD_SD_GPOINT(CharID, iGNum, iGPoint);
}

// 길드마크변경(To DB)
//GUILD_SD_CHANGEMARK,
// CHARID			CharID;								// PC의 DB키
// INT32			iGNum;								// 길드DBNum
// UINT8			arrGMark[3];						// 길드마크
// INT64			iRemainEly;							// 수정된 돈
// DBPCItem			stDBPCDelItem;						// 삭제용 DB아이템 정보
DEFINE_DBJOB_PROC(GUILD_SD_CHANGEMARK)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID			CharID;
	INT32			iGNum;								// 길드DBNum
	UINT8			arrGMark[3];						// 길드마크
	INT64			iRemainEly;							// 수정된 돈
	DBPCItem		stDBPCDelItem;
	ZeroMemory(&stDBPCDelItem, sizeof(DBPCItem));

	GETVALUE2(CharID);
	GETVALUE2(iGNum);
	GETDATA2(arrGMark, sizeof(UINT8)*3);
	GETVALUE2(iRemainEly);
	GETDATA2(&stDBPCDelItem, sizeof(DBPCItem));

	CPCMain::Proc_GUILD_SD_CHANGEMARK(CharID, iGNum, arrGMark, iRemainEly, &stDBPCDelItem);
}
