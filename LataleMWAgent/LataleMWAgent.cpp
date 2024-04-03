// LataleMWAgent.cpp : DLL 응용 프로그램에 대한 진입점을 정의합니다.
//

#include "stdafx.h"
#include "LataleMWAgent.h"

BOOL APIENTRY DllMain( HANDLE /*hModule*/,DWORD  ul_reason_for_call,LPVOID /*lpReserved*/)
{
	switch (ul_reason_for_call)
	{
		case DLL_PROCESS_ATTACH:
		case DLL_THREAD_ATTACH:
		case DLL_THREAD_DETACH:
		case DLL_PROCESS_DETACH:
			break;
	}
    return TRUE;
}

//
//// 내보낸 변수의 예제입니다.
//LATALEMWAGENT_API int nLataleMWAgent=0;
//
//// 내보낸 함수의 예제입니다.
//LATALEMWAGENT_API int fnLataleMWAgent(void)
//{
//	return 42;
//}
//
//// 내보낸 클래스의 생성자입니다.
//// 클래스 정의를 보려면 LataleMWAgent.h를 참조하십시오.
//CLataleMWAgent::CLataleMWAgent()
//{ 
//	return; 
//}

//namespace LT
//{
//////////////////////////////////////////////////////////////////////////////////////////////////
// GAMEPOT : LS --> DB(GamePot)
#if defined(LATALE_MWAGENT_JP_GAMEPOT)

	#pragma message (">>>> LATALE_MWAGENT_JP_GAMEPOT" "\n")

	#include "ODBCAuthDB.h"

	CODBCAuthDB g_dbAuth;

	LATALEMWAGENT_API bool mwa_Init(TCHAR* /*pszRootPath*/)
	{
		DebugPrint("mwa_Init()\n");

		TCHAR szDSN[MAX_PATH];
		TCHAR* pszIP = "abiotest";
		TCHAR* pszID = "userLatale_JP";
		TCHAR* pszPW = "abio";

		_stprintf(szDSN,"DRIVER={SQL Server};SERVER=%s;UID=%s;PWD=%s;",pszIP,pszID,pszPW);

		bool bOK = g_dbAuth.DriverConnect(szDSN);
		if(!bOK) 
		{
			assert(false && "m_AccountDB.Connect() was failed.\n");
			return false;
		}

		return true;
	}

	LATALEMWAGENT_API bool mwa_Exit()
	{
		DebugPrint("mwa_Exit()\n");

		g_dbAuth.Disconnect();

		return true;
	}

	LATALEMWAGENT_API bool mwa_LoginAuth_Game(TCHAR* pszID,TCHAR* pszPW,TCHAR* pszIP,int& resultCode)
	{
		if(g_dbAuth.IsConnected())
		{
			return g_dbAuth.LoginAuth_Game(pszID,pszPW,pszIP,resultCode);
		}
		return false;
	}

	LATALEMWAGENT_API bool mwa_LoginAuth_GameOut(TCHAR* pszID,TCHAR* pszIP,int iCafeID,int iServerID,TIMESTAMP_STRUCT& tmLogin,int iPlayMinute)
	{
		if(g_dbAuth.IsConnected())
		{
			return g_dbAuth.LoginAuth_GameOut(pszID,pszIP,iCafeID,iServerID,tmLogin,iPlayMinute);
		}
		return false;
	}

	LATALEMWAGENT_API bool mwa_LoginAuth_GameCafe(TCHAR* pszIP,int& iCafeID)
	{
		if(g_dbAuth.IsConnected())
		{
			return g_dbAuth.LoginAuth_GameCafe(pszIP,iCafeID);
		}
		return false;
	}

//////////////////////////////////////////////////////////////////////////////////////////////////
// ACTOZ : LS --> OSP
#elif defined(LATALE_MWAGENT_KR_ACTOZ)

	#pragma message (">>>> LATALE_MWAGENT_KR_ACTOZ" "\n")

	LATALEMWAGENT_API bool mwa_Init()
	{
		DebugPrint("mwa_Init()\n");
		return true;
	}


	LATALEMWAGENT_API bool mwa_Exit()
	{
		DebugPrint("mwa_Exit()\n");

		return true;
	}

	LATALEMWAGENT_API int mwa_Step1()
	{
		return 0;
	}

	LATALEMWAGENT_API int mwa_Step2()
	{
		return 0;
	}

	LATALEMWAGENT_API int mwa_Step3()
	{
		return 0;
	}
//////////////////////////////////////////////////////////////////////////////////////////////////
#elif defined(LATALE_MWAGENT_CN_SANDA)

	#pragma message (">>>> LATALE_MWAGENT_CN_SANDA" "\n")

	LATALEMWAGENT_API bool mwa_Init()
	{
		DebugPrint("mwa_Init()\n");
		return true;
	}


	LATALEMWAGENT_API bool mwa_Exit()
	{
		DebugPrint("mwa_Exit()\n");

		return true;
	}

	LATALEMWAGENT_API int mwa_Step1()
	{
		return 0;
	}

	LATALEMWAGENT_API int mwa_Step2()
	{
		return 0;
	}

	LATALEMWAGENT_API int mwa_Step3()
	{
		return 0;
	}
//////////////////////////////////////////////////////////////////////////////////////////////////
#else

	#pragma message (">>>> LATALE_MWAGENT_????" "\n")

	LATALEMWAGENT_API bool mwa_Init()
	{
		DebugPrint("mwa_Init()\n");
		return true;
	}


	LATALEMWAGENT_API bool mwa_Exit()
	{
		DebugPrint("mwa_Exit()\n");

		return true;
	}

	LATALEMWAGENT_API int mwa_Step1()
	{
		return 0;
	}

	LATALEMWAGENT_API int mwa_Step2()
	{
		return 0;
	}

	LATALEMWAGENT_API int mwa_Step3()
	{
		return 0;
	}
#endif
//////////////////////////////////////////////////////////////////////////////////////////////////
//}
