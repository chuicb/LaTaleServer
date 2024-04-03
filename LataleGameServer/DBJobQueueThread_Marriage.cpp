// DBJobQueueThread_Marriage.cpp

#include "StdAfx.h"

#include "pcmain.h"

#include "DBJobQueueThread.h"
#include "../LataleGameLogic/ItemMixManager.h"

#include "./pet.h"
#include "./petmanager.h"
#include ".\petshop.h"
#include ".\petshopmanager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

#ifdef __ADD_WEDDING
DEFINE_DBJOB_PROC(WEDDING_SD_COUPLE)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	UINT32			dwError		= 0;
	DBMARRIAGE		stDBMarriage;

	GETDATA2(&stDBMarriage, sizeof(stDBMarriage));

	if(pGameDB->ExCouple(stDBMarriage))
	{
		// 结婚成功
		CPacketComposer packet(WEDDING_DS_COUPLE);
		packet << dwError;
		packet.PushBack(&stDBMarriage, sizeof(stDBMarriage));

		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
	}
	else
	{
		dwError			= 1;
		// 结婚失败
		CPacketComposer packet(WEDDING_DS_COUPLE);
		packet << dwError;
		packet.PushBack(&stDBMarriage, sizeof(stDBMarriage));

		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
	}
}

DEFINE_DBJOB_PROC(WEDDING_SD_DIVORCE)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	UINT32			dwError		= 0;
	DBDIVORCE		stDBDivorce;

	GETDATA2(&stDBDivorce, sizeof(stDBDivorce));

	if(pGameDB->ExDivorce(stDBDivorce))
	{
		// 结婚成功
		CPacketComposer packet(WEDDING_DS_DIVORCE);
		packet << dwError;
		packet.PushBack(&stDBDivorce, sizeof(stDBDivorce));

		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
	}
	else
	{
		dwError			= 1;
		// 结婚失败
		CPacketComposer packet(WEDDING_DS_DIVORCE);
		packet << dwError;
		packet.PushBack(&stDBDivorce, sizeof(stDBDivorce));

		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
	}
}

DEFINE_DBJOB_PROC(WEDDING_SD_DEL_DIVORCE)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	UINT32			uiDivorceID;		// 离婚ID
	UINT32			uiCharID;			// 玩家的CharID

	GETVALUE2(uiDivorceID);
	GETVALUE2(uiCharID);

	if(pGameDB->ExDeleteDivorce(uiDivorceID, uiCharID))
	{
	}
}

DEFINE_DBJOB_PROC(WEDDING_SD_GET_DIVORCEINFO)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	UINT32			uiCharID;			// 玩家的CharID
	UINT32			dwError		= 0;

	GETVALUE2(uiCharID);

	int						iNumOfDBDivorce;
	DBDIVORCEINFO			arrDBDivorcePack[MAX_DBDIVORCE_COUNT];
	DBDIVORCEINFO			stDBDivorceInfo;
	
	memset(&stDBDivorceInfo, 0, sizeof(stDBDivorceInfo));
	iNumOfDBDivorce			= 0;

	if (pGameDB->ExGetDivorceInfo(uiCharID, stDBDivorceInfo))
	{
		while(pGameDB->GetData())
		{
			arrDBDivorcePack[iNumOfDBDivorce]	= stDBDivorceInfo;
			++iNumOfDBDivorce;
			if (iNumOfDBDivorce >= sizeof(arrDBDivorcePack)/sizeof(arrDBDivorcePack[0]))
			{
				CPacketComposer packet(WEDDING_DS_GET_DIVORCEINFO);
				packet.PushBack(dwError);
				packet.PushBack(iNumOfDBDivorce);
				packet.PushBack(arrDBDivorcePack, sizeof(arrDBDivorcePack[0])*iNumOfDBDivorce);
				GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());

				iNumOfDBDivorce		= 0;
			}
		}
		if (iNumOfDBDivorce > 0)
		{
			CPacketComposer packet(WEDDING_DS_GET_DIVORCEINFO);
			packet.PushBack(dwError);
			packet.PushBack(iNumOfDBDivorce);
			packet.PushBack(arrDBDivorcePack, sizeof(arrDBDivorcePack[0])*iNumOfDBDivorce);
			GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());

			iNumOfDBDivorce		= 0;
		}
	}
	else
	{
		dwError			= 1;

		CPacketComposer packet(WEDDING_DS_GET_DIVORCEINFO);
		packet.PushBack(dwError);
		packet.PushBack(iNumOfDBDivorce);

		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
	}
}
#endif