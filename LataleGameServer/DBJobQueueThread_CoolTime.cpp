//DBJobQueueThread_CoolTime.cpp

#include "StdAfx.h"
#include "DBJobQueueThread.h"


#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

DEFINE_DBJOB_PROC(COOLTIME_SD_SET)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	CHARID		iCharID;
	int			iCoolTimeID;
	int			iApplyCoolTime;

	GETVALUE2(iCharID);
	GETVALUE2(iCoolTimeID);
	GETVALUE2(iApplyCoolTime);

	pGameDB->ExSetCoolTime(iCharID, iCoolTimeID, iApplyCoolTime);
}
