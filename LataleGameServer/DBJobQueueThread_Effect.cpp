//DBJobQueueThread_Effect.cpp

#include "StdAfx.h"
#include "DBJobQueueThread.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

DEFINE_DBJOB_PROC(EFFECT_SD_SET)
{

	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	CHARID		iCharID;
	int			iNumOfEffect;
	EFFECT_DATA EffectData ={0,};

	GETVALUE2(iCharID);
	GETVALUE2(iNumOfEffect);

	for(int i=0; i<iNumOfEffect; ++i)
	{
		GETDATA2(&EffectData, sizeof(EFFECT_DATA));
		if(!pGameDB->ExSetPCEffect(iCharID, EffectData))
		{
			/** 미결 : Logging */
		}
	}
}

DEFINE_DBJOB_PROC(EFFECT_SD_DEL)
{

	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	CHARID		iCharID;
	int			iNumOfEffect;
	int			iEffectID;
	UINT8		iEffectLv;

	GETVALUE2(iCharID);
	GETVALUE2(iNumOfEffect);

	for(int i=0; i<iNumOfEffect; ++i)
	{
		GETVALUE2(iEffectID);
		GETVALUE2(iEffectLv);
		if(!pGameDB->ExDelPCEffect(iCharID, iEffectID, iEffectLv))
		{
			/** 미결 : Logging */
		}
	}
}
