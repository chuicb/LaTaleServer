// DBJobQueueThread_Quest.cpp

#include "StdAfx.h"

#include "pcmain.h"
#include "DBJobQueueThread.h"

DEFINE_DBJOB_PROC(WEDDING_SD_RESPONSE)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	UINT8			iWeddingType;

	INT64			iWeddingID;
	CHARID			ActCharID;
	CHARID			RcvCharID;
	char			ActCharName[LEN_NAME+1];
	char			RcvCharName[LEN_NAME+1];

	INT64			iActEly;				// 보상이 포함된 돈

	int				iActDBPCDelItemCnt;
	DBPCItem		arrActDBPCDelItem[1];
	TRASH_ITEM		arrTrashItem[1];

	ZeroMemory(arrActDBPCDelItem, sizeof(DBPCItem));
	ZeroMemory(arrTrashItem, sizeof(TRASH_ITEM));

	GETVALUE2(iWeddingType);
	GETVALUE2(iWeddingID);
	GETVALUE2(ActCharID);
	GETVALUE2(RcvCharID);
	GETDATA2(ActCharName, LEN_NAME+1);

	Trim(ActCharName);
	int len = min(strlen(ActCharName), LEN_NAME);
	ActCharName[len] = '\0';

	GETDATA2(RcvCharName, LEN_NAME+1);

	Trim(RcvCharName);
	len = min(strlen(RcvCharName), LEN_NAME);
	RcvCharName[len] = '\0';

	GETVALUE2(iActEly);

	GETVALUE2(iActDBPCDelItemCnt);
	if( 1 == iActDBPCDelItemCnt)
	{
		GETDATA2(&arrActDBPCDelItem[0], sizeof(DBPCItem));
		GETDATA2(&arrTrashItem[0], sizeof(TRASH_ITEM));
	}

	CPCMain::Proc_WEDDING_SD_RESPONSE(iWeddingType, iWeddingID, ActCharID, RcvCharID, ActCharName, RcvCharName, iActEly, iActDBPCDelItemCnt, arrActDBPCDelItem, arrTrashItem);
}

DEFINE_DBJOB_PROC(WEDDING_SD_LEVELUP)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	INT64			iWeddingID;
	UINT8			iLv;

	GETVALUE2(iWeddingID);
	GETVALUE2(iLv);

	CPCMain::Proc_WEDDING_SD_LEVELUP(iWeddingID, iLv);
}

DEFINE_DBJOB_PROC(WEDDING_SD_UPDATE_LP)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	INT64			iWeddingID;
	CHARID			CharID;
	int				iLP;

	GETVALUE2(iWeddingID);
	GETVALUE2(CharID);
	GETVALUE2(iLP);

	CPCMain::Proc_WEDDING_SD_UPDATE_LP(iWeddingID, CharID, iLP);
}

DEFINE_DBJOB_PROC(WEDDING_SD_PARTING)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	INT64			iWeddingID;
	CHARID			ActCharID;
	CHARID			PartCharID;
	UINT64			iEly;
	UINT8			oldStatus;

	GETVALUE2(iWeddingID);
	GETVALUE2(ActCharID);
	GETVALUE2(PartCharID);
	GETVALUE2(iEly);
	GETVALUE2(oldStatus);

	CPCMain::Proc_WEDDING_SD_PARTING(iWeddingID, ActCharID, PartCharID, iEly, oldStatus);
}

DEFINE_DBJOB_PROC(WEDDING_SD_UPDATE_LPM)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	INT64			iWeddingID;
	int				iLPM;
	UINT8			iLPMUpdateTime;

	GETVALUE2(iWeddingID);
	GETVALUE2(iLPM);
	GETVALUE2(iLPMUpdateTime);

	CPCMain::Proc_WEDDING_SD_UPDATE_LPM(iWeddingID, iLPM, iLPMUpdateTime);
}


DEFINE_DBJOB_PROC(WEDDING_SD_CHAT)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	INT64			iWeddingID;

	GETVALUE2(iWeddingID);

	CPCMain::Proc_WEDDING_SD_CHAT(iWeddingID);
}
