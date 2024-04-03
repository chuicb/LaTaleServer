// LataleWorkerThread_Auth_Ex.cpp

#include "stdafx.h"
#include "ServerMainThread.h"
#include "../LataleMapLoader/LataleVersionDef.h"
#include "../LataleLobbyServer/CheckValidation.h"

#include "VersionCheckForResourceData.h"

extern CVersionCheckForResourceData g_VersionCheck;

extern int g_iOSPMode;
extern SERVER_ID g_ServerID;

#define PARAM_ID		szParam[0]			// SITE_ACTOZ,SITE_GAMEPOT
#define PARAM_PW		szParam[1]			// SITE_ACTOZ,SITE_GAMEPOT

#define PARAM_AUTHCODE	szParam[1]			// for SITE_BUDDYBUDDY

// MIN <= AuthCode <= MAX
#define MAX_LEN_BUDDYBUDDY_AUTHCODE		500
#define MIN_LEN_BUDDYBUDDY_AUTHCODE		100

#define CHECK_LEN_AUTHCODE(X)		(MIN_LEN_BUDDYBUDDY_AUTHCODE <= X && X <= MAX_LEN_BUDDYBUDDY_AUTHCODE)

#define MAX_LEN_PARAMS				1024

#define PARAM_ID_LEN		lenParam[0]
#define PARAM_PW_LEN		lenParam[1]
#define PARAM_AUTHCODE_LEN	lenParam[1]			// for SITE_BUDDYBUDDY

// Param1 : ID				,KeyID
// Param2 : PW(AuthCode)	,StartTime
extern void RequestAuthizingToOSP2(UINT32 uiSessionID,TCHAR* szPeerIPAddress,TCHAR* pszParam1,TCHAR* pszParam2,bool bActozWebLogin);


DEFINE_PACKET_PROC(AUTH_CS_LOGIN_EX)
{
	RESULTCODE resultCode		= LT_NO_ERROR;

	// for checking version
	//{
	UINT16 major = 0;
	UINT16 minor = 0;
	UINT32 option = 0;

	GETVALUE(option);
	GETVALUE(major);
	GETVALUE(minor);

	//if(!VersionCheck(major,minor,option))
	if(g_VersionCheck.CheckClientVersin(major,minor) != 0)
	{
		resultCode = LT_ERROR_VERSION_LOWER;
		goto endProc;
	}
	//}

	UINT8	lenParam[2] = {0,};
	TCHAR	szParam[2][MAX_LEN_PARAMS] = {0,};

	GETVALUE(lenParam[0]);
	lenParam[0] = min(lenParam[0],MAX_LEN_PARAMS);
	if(lenParam[0] > 0) 
	{
		GETDATA(&szParam[0],lenParam[0]);
		//Trim(szParam[0]);
	}

	GETVALUE(lenParam[1]);
	lenParam[1] = min(lenParam[1],MAX_LEN_PARAMS);
	if(lenParam[1] > 0) 
	{
		GETDATA(&szParam[1],lenParam[1]);
		//Trim(szParam[1]);
	}

	// Resource Version Check
	//{
		bool bNeedResPatch = true;

		pThis->CheckResourceVersion(pPacketMsg,bNeedResPatch);
		if(bNeedResPatch)
		{
			// NEED patch
			resultCode = LT_ERROR_RESOURCE_VERSION_LOWER;
			goto endProc;
		}
	//}

	if(!pSessionContext)
		return;

	pSessionContext->ResetPrcessStep();

	resultCode = LT_NO_ERROR;

	switch(g_iOSPMode) 
	{
	case SITE_ACTOZ:
		{
			// ID상에 mask된 문자가 있는지 확인
			if(!CheckMaskString(PARAM_ID))
			{
				resultCode = LT_ERROR_INVALID_CHARACTER;
			}
			//else if(!CHECK_LEN_ID(_tcslen(PARAM_ID)))
			//{
			//	resultCode = LT_ERROR_LEN_ID;
			//}
			//else if(!CHECK_LEN_PW(_tcslen(PARAM_PW))) 
			//{
			//	resultCode = LT_ERROR_LEN_PW;
			//}
		}
		break;
		//case SITE_GAMEPOT:
		//	{
		//		if(!CHECK_LEN_ID(_tcslen(PARAM_ID)))
		//		{
		//			resultCode = LT_ERROR_LEN_ID;
		//		}
		//		else if(!CHECK_LEN_PW(_tcslen(PARAM_PW))) 
		//		{
		//			resultCode = LT_ERROR_LEN_PW;
		//		}
		//	}
		//	break;
		//case SITE_SANDA:
		//	{
		//		if(!CHECK_LEN_ID(_tcslen(PARAM_ID)))
		//		{
		//			resultCode = LT_ERROR_LEN_ID;
		//		}
		//		else if(!CHECK_LEN_PW(_tcslen(PARAM_PW))) 
		//		{
		//			resultCode = LT_ERROR_LEN_PW;
		//		}
		//	}
		//	break;
		//case SITE_BUDDYBUDDY:
		//	{
		//		if(!CHECK_LEN_ID(_tcslen(PARAM_ID)))
		//		{
		//			resultCode = LT_ERROR_LEN_ID;
		//		}
		//		else if(!CHECK_LEN_AUTHCODE(_tcslen(PARAM_AUTHCODE)))
		//		{
		//			resultCode = LT_ERROR_LEN_PW;
		//		}
		//	}
		//	break;
		//default:
		//	{
		//	}
	}

	if(resultCode != LT_NO_ERROR)
	{
		goto endProc;
	}

	resultCode = LT_ERROR_FAILED;		// reset

	DECLARE_VAR(TCHAR,szIP,LEN_IP);

	_tcsncpy(szIP,pSessionContext->GetIP(),LEN_IP-1);

	// test
	//{
	// BuddyBuddy의 회원 사이트에서 생성되는 AuthCode는 public IP를 기준으로 해서 생성되므로,
	//	OSP를 통해 BuddyBuddy 인증 서버로 전송되는 IP도 public IP를 전송해야 한다
#ifdef _DEBUG
	static bool bSet_PublicIP = true;
	if(bSet_PublicIP)
		strcpy(szIP,"168.126.19.11");
#endif
	//}

	Log_Connect(PARAM_ID,"-",szIP,true,true);

	// Setting a peer information
	//{
	pSessionContext->SetID(PARAM_ID);
	//}

#ifdef __USE_JP_AUTHOSP
	if(g_iOSPMode == SITE_LOCAL)
#else
	// 2007.10.16 dhpark 게임팟의 인증용 미들웨어 대신 OSP인증 사용하도록 변경
	if(g_iOSPMode == SITE_GAMEPOT)
	{
		SENDPACKET2MW_BEGIN(AUTH_SMW_LOGIN2)
			packet << PARAM_ID_LEN;
		packet.PushBack(PARAM_ID,PARAM_ID_LEN);
		packet << PARAM_PW_LEN;
		packet.PushBack(PARAM_PW,PARAM_PW_LEN);
		packet.PushBack(szIP,LEN_IP+1);
		packet << pSessionContext->GetSessionID();
		SENDPACKET2MW_END()
	}
	else if(g_iOSPMode == SITE_LOCAL)
#endif
	{
		if(_tcslen(PARAM_ID) > MAX_LEN_ID_DB)
		{
			resultCode = LT_ERROR_UNAVAILABLEID;
			goto endProc;
		}

		USERID		userID = 0;
		PASSPORT	passport = 0;
		int iDBResultCode = 0;

		if(pThis->m_AccountDB.AddAccount(PARAM_ID,iDBResultCode,userID))
		{
			resultCode = (RESULTCODE)iDBResultCode;

			if(LT_NO_ERROR == resultCode)
			{
				// OSP와 DB를 통과한 상태로 설정합니다.
				pSessionContext->SetProcessStep(PLAYSTEP_AUTH);
			}

			pSessionContext->SetUserID(userID);
			pSessionContext->SetProcessStep(PLAYSTEP_AUTH);

			SENDPACKET_WITH_SENDQUEUE_BEGIN(AUTH_SC_LOGIN)
				packet << resultCode;
			if(resultCode == LT_NO_ERROR)
			{
				packet << userID << passport << g_ServerID;
				packet.PushBack(PARAM_ID,MAX_LEN_ID);
			}
			SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
		}
	}
	else
	{
		RequestAuthizingToOSP2(pSessionContext->GetSessionID(),szIP,PARAM_ID,PARAM_PW,false);
	}

	return;

endProc:


	//// 임시/정기 점검. 클라이언트에서는 50003 오류 출력
	//if(g_bServiceNotReady)
	//{
	//	resultCode = LT_ERROR_SERVICE_NOT_READY;
	//}

	SENDPACKET_WITH_SENDQUEUE_BEGIN(AUTH_SC_LOGIN)
		packet << resultCode;
	SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
}
DEFINE_PACKET_END()

void CServerMainThread::CheckResourceVersion(CPacketMsg* pPacketMsg,bool& bNeedResPatch)
{
#if 0
	bNeedResPatch = false;
#else

	if(g_iOSPMode == SITE_BUDDYBUDDY)
	{
		// 버디의 경우에는 정검중일때 클라이언트가 바로 종료처리되므로 리소스 버전 체크 기능 적용 불필요
		bNeedResPatch = false;
	}
	else
	{
		bNeedResPatch = true;

		UINT8			uiCount;
		UINT32			uiVersion;		
		UINT8			uiFileNameLen;

		RES_VERSION_INFO  resVersionInfo[MAX_RESOURCE_FILE_COUNT] = {0,};

		GETVALUE(uiCount);

		for(int i=0;i<uiCount;++i)
		{
			GETVALUE(uiVersion);
			resVersionInfo[i].iVersion = uiVersion;

			GETVALUE(uiFileNameLen);
			GETDATA(resVersionInfo[i].szFile,uiFileNameLen);
		}

		if(g_VersionCheck.CheckResourceVersion(uiCount,&resVersionInfo[0]) >= 0)
		{
			bNeedResPatch = false;
		}
	}

#endif
}

void SendEKey(UINT32 uiSessionID,TCHAR* szIP,TCHAR* pszEKey,UINT uiTransactionID)
{
	SOCKET socket = INVALID_SOCKET;
	RESULTCODE resultCode = LT_ERROR_FAILED;

	if(GetOSPConnector()->CMD_G2O_SNDA_EKEYLOGIN(szIP,pszEKey,uiTransactionID,uiSessionID))
	{
		return;
	}

	resultCode = LT_ERROR_OSP_CANNOT_CONNECT;

	CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiSessionID);
	if(!pSessionContext)
	{
		DebugPrint("[%d][ERROR] SendEKey : GetSessionMgr2()->Find(%d) == NULL\n",GetTickCount(),uiSessionID);
		return;
	}
	else
	{
		socket = pSessionContext->GetSocketHandle();
		if(socket == INVALID_SOCKET || socket == 0)
		{
			DebugPrint("[%d][ERROR] SendEKey : [%s][%s]::GetSocketHandle() == INVALID_SOCKET\n",GetTickCount(),szIP,pszEKey);
			return;
		}
	}

	SENDPACKET_WITH_SENDQUEUE_BEGIN(AUTH_SC_LOGIN)
		packet << resultCode;
	SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
}

DEFINE_PACKET_PROC(AUTH_CS_EKEY)
{
	RESULTCODE resultCode		= LT_NO_ERROR;
	UINT8	mode = 0;

	if(g_iOSPMode != SITE_SANDA)
	{
		ErrorLog("ERROR :AUTH_CS_EKEY: SITE_SANDA != [%d] \n",g_iOSPMode);
		return;
	}

	UINT8 lenChallenge= 0;
	TCHAR szChallenge[MAX_PATH] = {0,};
	UINT8 lenEKey= 0;	
	TCHAR szEKey[MAX_PATH] = {0,};

	GETVALUE(lenChallenge);								// include NULL
	lenChallenge= min(lenChallenge,MAX_PATH);
	if(lenChallenge > 0 ) 
	{
		GETDATA(szChallenge,lenChallenge);
		//Trim(szEKey);
	}

	GETVALUE(lenEKey);									// include NULL
	lenEKey= min(lenEKey,MAX_PATH);
	if(lenEKey == 0 ) 
	{
		goto endProc;
	}

	GETDATA(szEKey,lenEKey);
	//Trim(szEKey);

	if(pSessionContext)
	{
		SendEKey(pSessionContext->GetSessionID(),pSessionContext->GetIP(),szEKey,(UINT)pSessionContext->GetUserData());
	}

	return;

endProc:

	mode = 2;
	resultCode = LT_ERROR_INVALID_EKEY_ID_PW;

	SENDPACKET_WITH_SENDQUEUE_BEGIN(AUTH_SC_EKEY)
		packet << mode << resultCode;
	SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
}
DEFINE_PACKET_END()


void SendEKeySN(UINT32 uiSessionID,TCHAR* szIP,TCHAR* pszEKeySN,UINT uiTransactionID)
{
	SOCKET socket = INVALID_SOCKET;
	RESULTCODE resultCode = LT_ERROR_FAILED;

	if(GetOSPConnector()->CMD_G2O_SNDA_SNLOGIN(szIP,pszEKeySN,uiTransactionID,uiSessionID))
	{
		return;
	}

	resultCode = LT_ERROR_OSP_CANNOT_CONNECT;

	CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiSessionID);
	if(!pSessionContext)
	{
		DebugPrint("[%d][ERROR] SendEKeySN : GetSessionMgr2()->Find(%d) == NULL\n",GetTickCount(),uiSessionID);
		return;
	}
	else
	{
		socket = pSessionContext->GetSocketHandle();
		if(socket == INVALID_SOCKET || socket == 0)
		{
			DebugPrint("[%d][ERROR] SendEKeySN : [%s][%s]::GetSocketHandle() == INVALID_SOCKET\n",GetTickCount(),szIP,pszEKeySN);
			return;
		}
	}

	SENDPACKET_WITH_SENDQUEUE_BEGIN(AUTH_SC_LOGIN)
		packet << resultCode;
	SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
}

DEFINE_PACKET_PROC(AUTH_CS_EKEY_SN)
{
	if(g_iOSPMode != SITE_SANDA)
	{
		ErrorLog("ERROR :AUTH_CS_EKEY_SN: SITE_SANDA != [%d] \n",g_iOSPMode);
		return;
	}

	TCHAR szEKeySN[7] = {0,};
	GETDATA(szEKeySN,7);

	if(!pSessionContext)
		return;

	SendEKeySN(pSessionContext->GetSessionID(),pSessionContext->GetIP(),szEKeySN,(UINT)pSessionContext->GetUserData());
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(AUTH_MWS_EKEY)
{
	int			iCafeID = 0;
	UINT32		uiSessionID = 0;
	RESULTCODE	resultCode = LT_ERROR_FAILED;
	int			errorValue = 0;

	GETVALUE(resultCode);
	GETVALUE(uiSessionID);

	CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiSessionID);
	if(!pSessionContext)
		return;

	if(resultCode == LT_NO_ERROR)
	{
		USERID		userID = 0;
		PASSPORT	passport = 0;
		int			iDBResultCode = 0;

		pSessionContext->SetCafeID(iCafeID);

		DECLARE_VAR(TCHAR,szID,MAX_LEN_ID);
		_tcsncpy(szID,pSessionContext->GetID(),MAX_LEN_ID_DB);

		if(pThis->m_AccountDB.AddAccount(szID,iDBResultCode,userID))
		{
			resultCode = (RESULTCODE)iDBResultCode;

			if(LT_NO_ERROR == resultCode)
			{
				// MW와 DB를 통과한 상태로 설정합니다.
				pSessionContext->SetProcessStep(PLAYSTEP_AUTH);

				// 로그인인증을 통과했으므로 유저아이디를 세팅합니다.
				pSessionContext->SetUserID(userID);

				pSessionContext->SetUserData((LPVOID)iCafeID);
			}
			else
			{
				// 적절한 오류값 설정
				errorValue = -999;

				goto errReturn;
			}
		}
		else
		{
			// 적절한 오류값 설정
			errorValue = -999;

			goto errReturn;
		}

		SENDPACKET_WITH_SENDQUEUE_BEGIN(AUTH_SC_LOGIN)
			packet << resultCode;
		if(resultCode == LT_NO_ERROR)
		{
			packet << userID << passport << g_ServerID;
			packet.PushBack(szID,MAX_LEN_ID);
		}
		SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
	}
	else
	{
		GETVALUE(errorValue);
		goto errReturn;
	}

	return;

errReturn:

	UINT8 mode = 2;

	SENDPACKET_WITH_SENDQUEUE_BEGIN(AUTH_SC_EKEY)
		packet << mode << errorValue;
	SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
}
DEFINE_PACKET_END()
