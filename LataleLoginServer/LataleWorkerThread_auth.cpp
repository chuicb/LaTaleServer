// LataleWorkerThread_auth.cpp

#include "stdafx.h"
#include "ServerMainThread.h"

#include "ODBC4AccountDB.h"

#include "../LataleLobbyServer/CheckValidation.h"
#include "../LataleMapLoader/LataleVersionDef.h"

#include "CPacketProcManager.h"
#include "SessionContext.h"
#include "SessionManager2.h"
#include "VersionCheckForResourceData.h"

extern int g_iOSPMode;
extern UINT16 g_uiVersionMajor;
extern UINT16 g_uiVersionMinor;

extern SERVER_ID g_ServerID;
extern WORLD_ID	g_WorldID;
extern SERVER_PORT g_ServerPort;
extern string g_sServerPublicIP;

extern CConnectorLS2MS g_Connector2AS;
extern CVersionCheckForResourceData g_VersionCheck;

// Param1 : ID				,KeyID
// Param2 : PW(AuthCode)	,StartTime
void RequestAuthizingToOSP2(UINT32 uiSessionID,TCHAR* szPeerIPAddress,TCHAR* pszParam1,TCHAR* pszParam2,bool bActozWebLogin);


DEFINE_PACKET_PROC(AUTH_CS_KEYLOGIN)
{
	RESULTCODE resultCode		= LT_NO_ERROR;

	UINT8 lenKeyID = 0;
	TCHAR szKeyID[MAX_PATH] = {0,};

	GETVALUE(lenKeyID);
	lenKeyID = BETWEEN(0,lenKeyID,100);
	if (lenKeyID > 0) 
	{
		GETDATA(&szKeyID,lenKeyID);
	}
	else
	{
		resultCode = LT_ERROR_INVALID_PARAM;
		goto endProc;
	}
	
	UINT8 lenStartTime = 0;
	TCHAR szStartTime[MAX_PATH] = {0,};
	
	GETVALUE(lenStartTime);
	lenStartTime = BETWEEN(0,lenStartTime,100);
	if (lenStartTime > 0) 
	{
		GETDATA(&szStartTime,lenStartTime);
	}
	else
	{
		resultCode = LT_ERROR_INVALID_PARAM;
		goto endProc;
	}

	Trim(szKeyID);
	Trim(szStartTime);

	if(pSessionContext)
		pSessionContext->ResetPrcessStep();

	// for checking version
	//{
		UINT16 major = 0;
		UINT16 minor = 0;
		UINT32 option = 0;

		GETVALUE(major);
		GETVALUE(minor);
		GETVALUE(option);

		//if(!VersionCheck(major,minor,option))
		if(g_VersionCheck.CheckClientVersin(major,minor) != 0)
		{
			resultCode = LT_ERROR_VERSION_LOWER;
			goto endProc;
		}
	//}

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

	resultCode = LT_ERROR_FAILED;		// reset

	DECLARE_VAR(TCHAR,szIP,LEN_IP);

	_tcsncpy(szIP,pSessionContext->GetIP(),LEN_IP);

	Log_Connect(szKeyID,"W",szIP,true,true);

	if(g_iOSPMode > SITE_LOCAL)
	{
		RequestAuthizingToOSP2(pSessionContext->GetSessionID(),szIP,szKeyID,szStartTime,true);
	}

	return;

endProc:

	if(resultCode != LT_NO_ERROR)
	{
		SENDPACKET_WITH_SENDQUEUE_BEGIN(AUTH_SC_LOGIN)
			packet << resultCode;
		SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
		return;
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(O2G_OSP_PACKET)
{
	UINT8 lenPacket;
	TCHAR szMsg[LEN_COMMAND+1] = {0,};
	GETVALUE(lenPacket);
	lenPacket = min(lenPacket,LEN_COMMAND);
	GETDATA(szMsg,lenPacket);

	if(!ProcessOSPPacket(pThis,szMsg,lenPacket))
	{
	}
}
DEFINE_PACKET_END()


// Param1 : ID				,KeyID
// Param2 : PW(AuthCode)	,StartTime
//
// OSP 연동 모드 : Client => LoginServer == ONLINE_USEr_REGISTER ==> MServer ==resultCode,ID==> LoginServer ==> OSP
//
void RequestAuthizingToOSP2(UINT32 uiSessionID,TCHAR* szPeerIPAddress,TCHAR* pszParam1,TCHAR* pszParam2,bool bActozWebLogin)
{
	bool bOK = false;

	if(!bActozWebLogin)
		bOK = GetOSPConnector()->CMD_G2O_GAME_LOGIN(szPeerIPAddress,pszParam1,pszParam2,uiSessionID);
	else
		bOK = GetOSPConnector()->CMD_G2O_GAME_KEYLOGIN(szPeerIPAddress,pszParam1,pszParam2,uiSessionID);

	if(!bOK)
	{
		RESULTCODE resultCode = LT_ERROR_OSP_CANNOT_CONNECT;

		CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiSessionID);
		if(!pSessionContext)
		{
			DebugPrint("[%d][ERROR] GetSessionMgr2()->Find(%d) == NULL\n",GetTickCount(),uiSessionID);
			return;
		}
		else
		{
			SOCKET socket = pSessionContext->GetSocketHandle();
			if(socket == INVALID_SOCKET || socket == 0)
			{
				DebugPrint("[%d][ERROR] [%s][%s]::GetSocketHandle() == INVALID_SOCKET\n",GetTickCount(),pszParam1,pszParam2);
				return;
			}
		}

		SENDPACKET_WITH_SENDQUEUE_BEGIN(AUTH_SC_LOGIN)
			packet << resultCode;
		SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
	}
}


// 게임서버에 유저가 로그인한다고 알립니다.(로그인, 로비, 게임)
DEFINE_PACKET_PROC(USER_CS_IN)
{
	UINT32		uiUserID;
	PASSPORT	uiPassport;

	GETVALUE(uiUserID);
	GETVALUE(uiPassport);

	DECLARE_VAR(TCHAR,szIP,LEN_IP);
	GETDATA(szIP,LEN_IP);

	// PLAYSTEP_AUTH 일때만 USERIN_TYPE_CREATE 로 설정합니다. (로그인과정으로 들어온경우)
	UINT8 byType = USERIN_TYPE_CREATE;
	if(PLAYSTEP_AUTH > pSessionContext->GetProcessStep())
	{
		byType = USERIN_TYPE_UPDATE;
	}
	else if(PLAYSTEP_AUTH == pSessionContext->GetProcessStep() && pSessionContext->GetUserID() == uiUserID)
	{
		byType = USERIN_TYPE_CREATE;
	}
	else // 그외의 상태이면 무시합니다.
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_CS_IN) -- if(PLAYSTEP_AUTH < pSessionContext->GetProcessStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, uiSessionID = %u, GetUserID() = %u \n", uiUserID, pSessionContext->GetSessionID(), pSessionContext->GetUserID());
		SC_ERROR(szError);
		return;
	}

	// uiSessionID 검사
	ONLINE_USER_INFO* pUser = GetUserManager()->Find(pSessionContext->GetSessionID());
	if(pUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_CS_IN) -- if(pUser) by pSessionContext->GetSessionID()\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, uiSessionID = %u\n", uiUserID, pSessionContext->GetSessionID());
		SC_ERROR(szError);

		// 에러 송신
		GLOBAL_STRING_ID uiErrorID = DEFAULT_ERROR_USERIN;

		SENDPACKET_WITH_SENDQUEUE_BEGIN(USER_SC_IN)
			packet << uiErrorID;
		SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
		return;
	}

	// uiUserID 검사
	pUser = GetUserManager()->FindByUserID(uiUserID);
	if(pUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_CS_IN) -- if(pUser) by uiUserID\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, uiSessionID = %u\n", uiUserID, pSessionContext->GetSessionID());
		SC_ERROR(szError);

		// 에러 송신
		GLOBAL_STRING_ID uiErrorID = DEFAULT_ERROR_USERIN;

		SENDPACKET_WITH_SENDQUEUE_BEGIN(USER_SC_IN)
			packet << uiErrorID;
		SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
		return;
	}

	ONLINE_USER_INFO stUser = {0,};


	stUser.usPeerPort = 0;
	_tcsncpy(stUser.szPeerIPAddress,pSessionContext->GetIP(),LEN_IP);
	_tcsncpy(stUser.szID,pSessionContext->GetID(),MAX_LEN_ID);

	stUser.uiWorldID = g_WorldID;
	stUser.uiServerID = g_ServerID;
	stUser.uiUserID = uiUserID;
	time(&stUser.tmConnectDateTime);
	stUser.uiSessionID = pSessionContext->GetSessionID();
	stUser.pSessionContext = pSessionContext;
	stUser.uiPassport = uiPassport;

	CPacketComposer packet(USER_GA_IN);
	packet << byType;
	packet.PushBack(&stUser, sizeof(ONLINE_USER_INFO));
	g_Connector2AS.SendBufferEx(packet.GetBuffer(),packet.GetLength());


	// 
	{
		TCHAR	szIP[LEN_IP] = {0,};

		_tcsncpy(szIP,g_sServerPublicIP.c_str(),LEN_IP-1);

		SENDPACKET_WITH_SENDQUEUE_BEGIN(PROTOCOL_SC_LOGINSERVERINFO)
			packet << g_ServerID;
			packet.PushBack(szIP,LEN_IP);
			packet << g_ServerPort;
		SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
	}


}
DEFINE_PACKET_END()

// 게임서버에 유저가 이동한다고 알립니다.(로그인->로비, 로비->게임, 게임->게임, 게임->로그인, 로비->로그인)
DEFINE_PACKET_PROC(USER_CS_MOVE)
{
	UINT16 wDstServerID;

	GETVALUE(wDstServerID);

	// PLAYSTEP_MOVE 상태를 검사하여 USER_CS_MOVE패킷이 여러번오는것을 막습니다.
	if(PLAYSTEP_MOVE <= pSessionContext->GetProcessStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_CS_MOVE) -- if(PLAYSTEP_MOVE <= pSessionContext->GetProcessStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiSessionID = %u\n", pSessionContext->GetSessionID());
		SC_ERROR(szError);
		return;
	}

	ONLINE_USER_INFO* pUser = GetUserManager()->Find(pSessionContext->GetSessionID());
	if(!pUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_CS_MOVE) -- if(!pUser) by pSessionContext->GetSessionID()\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiSessionID = %u\n", pSessionContext->GetSessionID());
		SC_ERROR(szError);

		// 에러 송신
		GLOBAL_STRING_ID uiErrorID = DEFAULT_ERROR_USERIN;

		SENDPACKET_WITH_SENDQUEUE_BEGIN(USER_SC_MOVE)
			packet << uiErrorID;
		SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
		return;
	}

	// 이동상태로 설정합니다.
	pSessionContext->SetProcessStep(PLAYSTEP_MOVE);

	// 이동할 서버아이디 설정
	pUser->wDstServerID = wDstServerID;

	// 송신
	CPacketComposer packet(USER_GA_MOVE);
	packet << pUser->uiUserID;
	packet << pUser->uiServerID;
	packet << pUser->uiSessionID;
	packet << pUser->wDstServerID;
	g_Connector2AS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()


////////////////////////////////////////////////////////////////////////////////////////////////////////
// JP,CN,...

DEFINE_PACKET_PROC(AUTH_MWS_LOGIN2)
{
	UINT32		uiSessionID = 0;
	RESULTCODE	resultCode = LT_ERROR_FAILED;
	DECLARE_VAR(TCHAR,szID,MAX_LEN_ID);
	UINT8		lenID = 0;
	int iCafeID = 0;

	GETVALUE(resultCode);
	GETVALUE(uiSessionID);
	GETVALUE(lenID);
	lenID = min(lenID,MAX_LEN_ID);
	GETDATA(&szID,lenID);
	GETVALUE(iCafeID);

	UINT8 uiTokenLen = 0;
	DECLARE_VAR(TCHAR,szToken,MAX_PATH);

	GETVALUE(uiTokenLen);
	if(uiTokenLen > 0)
	{
		uiTokenLen = min(uiTokenLen,MAX_PATH);
		GETDATA(szToken,uiTokenLen);
	}

	CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiSessionID);
	if(!pSessionContext)
		return;

	if(resultCode == LT_NO_ERROR)
	{
		USERID		userID = 0;
		PASSPORT	passport = 0;
		int			iDBResultCode = 0;
			
		pSessionContext->SetCafeID(iCafeID);

		if(pThis->m_AccountDB.AddAccount4GamePot(szID,iDBResultCode,userID,szToken))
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
				goto errReturn;
		}
		else
		{
			resultCode = LT_ERROR_FAILED;
			goto errReturn;
		}

		SENDPACKET_WITH_SENDQUEUE_BEGIN(AUTH_SC_LOGIN)
			packet << resultCode;
			if(resultCode == LT_NO_ERROR)
			{
				packet << userID << passport << g_ServerID;
				packet.PushBack(szID,MAX_LEN_ID);
				if(g_iOSPMode == SITE_SANDA)
				{
					packet << (UINT32)0 << (UINT32)0;
				}				
			}
		SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
	}
	else
		goto errReturn;

	return;

errReturn:
	SENDPACKET_WITH_SENDQUEUE_BEGIN(AUTH_SC_LOGIN)
		packet << resultCode;
	SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
}
DEFINE_PACKET_END()

bool CServerMainThread::ProcessOSPPacket(CServerMainThread* pThis,TCHAR* pszBuf,int nLen)
{
	DebugPrint("OSP::[ProcessOSPPacket() = [%s], len=[%d]]\n",pszBuf,nLen);

	// 수신 패킷 검증 : <Header> <FieldCounts> <Protocol#> <...> <Terminator>
	TCHAR szStringList[MAX_COMMAND_PARAM][LEN_COMMAND];

	COSPPacket ospPacket;
	int nProcessedBytes = 0;
	bool bCompletePacket = ospPacket.ParseStringEx(pszBuf,nLen,szStringList,MAX_COMMAND_PARAM,nProcessedBytes);
	if(!bCompletePacket) 
	{
		DebugPrint("[%d][ERROR] ospPacket.ParseStringEx() == false\n",GetTickCount());
		assert(false && "ospPacket.ParseStringEx()  == false");
		return false;
	}

	//1. Header 체크			: COSPConnector::OnReceivedPacket()에서 이미 검증
	//2. FieldCount 값 체크		:				"
	//3. Protocol Value 확인
	//szStringList[index++];

	UINT uiSequenceID = 0;
	TCHAR szPlayerID[MAX_PATH] = {0,};
	INT32 iPCRoomID = 0;

	int indexProtocolValue = 2;

	if( _tcscmp(g_pszOSPCommandID_V21[O2G_GAME_LOGIN],szStringList[indexProtocolValue]) == 0)		// Protocol Value (201)
	{
		RESULTCODE	resultCode = LT_ERROR_FAILED;
		USERID		userID = 0;
		PASSPORT	passport = 0;
		SOCKET		socket = INVALID_SOCKET;

		uiSequenceID = (UINT)_ttoi(szStringList[indexProtocolValue+1]);								// Sequence #
		_tcsncpy(szPlayerID,szStringList[indexProtocolValue+2],MAX_LEN_ID);
		if(_tcslen(szPlayerID) > MAX_LEN_ID_DB)
		{
			ErrorLog("_tcslen(%s) > MAX_LEN_ID_DB(%d)\n",szPlayerID,MAX_LEN_ID_DB);
			assert(false && "_tcslen(%s) > MAX_LEN_ID_DB(%d)");
			return false;
		}

		// 2007.10.19 dhpark 일본 로그인인증과정을 OSP인증으로 변경하는 과정에서 일본의 CafeID(피씨방아이디)를 얻어옵니다.
		iPCRoomID = (INT32)_ttoi(szStringList[indexProtocolValue+3]);

		UINT32 uiSessionID = uiSequenceID;
		CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiSequenceID);
		if(!pSessionContext || szPlayerID[0] == '\0')
		{
			DebugPrint("[%d][ERROR] GetSessionMgr2()->Find(%s,%d,%s) == NULL\n",GetTickCount(),szPlayerID,uiSessionID,szPlayerID);
			return false;
		}
		else
		{
			socket = pSessionContext->GetSocketHandle();
			if(socket == INVALID_SOCKET || socket == 0)
			{
				DebugPrint("[%d][ERROR] [%s]::GetSocketHandle() == INVALID_SOCKET\n",GetTickCount(),szPlayerID);
				assert(false && "GetSocketHandle() == INVALID_SOCKET");
				return false;
			}
		}

		int iDBResultCode = 0;

		TCHAR returnCode = szStringList[indexProtocolValue+5][0];

		TCHAR* pszReservedFields_Origin = szStringList[indexProtocolValue+4];		// for backup
		if(!pszReservedFields_Origin)
		{
			ErrorLog("pszReservedFields_Origin == NULL : OSPPacket=[%s][%d]\n",pszBuf,nLen);
			return false;
		}

		TCHAR* pszSeparator = ":";
		TCHAR* pszTemp = NULL;
		TCHAR* pszReservedFields = NULL;
		
		TCHAR szReservedFields[LEN_COMMAND];
		_tcsncpy(szReservedFields,szStringList[indexProtocolValue+4],LEN_COMMAND-1);
		pszReservedFields = szReservedFields;

		// for site_Shanda (Fatigue Degree System)
		int iIsLimited = 0;				// 0(미성년자,제한필요), 1(성년, 제한 불필요)
		int iIsProtected = 0;			// 0(주민번호 인증 미신청자), 1(주민번호 인증 신청자)

		// 2007.12.14 dhpark 일본 @Games 유저인 경우의 성공타입 추가('@')
		if(returnCode == 'O' || returnCode == 'D' || returnCode == '@')	// 인증 성공시 (와 OSP단에서의 중복 접속 기능 무시)
		{
			if(g_iOSPMode == SITE_BUDDYBUDDY)
			{
				TCHAR* pszName = NULL;
				TCHAR* pszSSN = NULL;
				int iGender = 0;

				// ReservedFileds ::= 이름:생년월일:성별:지역:실명확인여부:나이공개여부:Nickname
				pszName = _tcstok(pszReservedFields,pszSeparator);	// Name
				pszSSN = _tcstok(NULL,pszSeparator);				// Birthday
				pszTemp = _tcstok(NULL,pszSeparator);				// Gender (0:남자,1:여자)
				iGender = _ttoi(pszTemp);

				//pszTemp = _tcstok(NULL,pszSeparator);				// 지역
				//pszTemp = _tcstok(NULL,pszSeparator);				// 실명확인유무 (Y,N)
				//pszTemp = _tcstok(NULL,pszSeparator);				// 나이공개유무 (Y,N)
				//pszTemp = _tcstok(NULL,pszSeparator);				// NickName

				if(pThis->m_AccountDB.AddAccount2(szPlayerID,iDBResultCode,userID,pszName,pszSSN,iGender))
				{
					resultCode = (RESULTCODE)iDBResultCode;

					if(LT_NO_ERROR == resultCode)
					{
						// OSP와 DB를 통과한 상태로 설정합니다.
						pSessionContext->SetProcessStep(PLAYSTEP_AUTH);
						// 로그인인증을 통과했으므로 유저아이디를 세팅합니다.
						pSessionContext->SetUserID(userID);
					}
					goto endProc;
				}
				else
				{
					resultCode = LT_ERROR_FAILED;
					goto endProc;
				}
			}
			else if(g_iOSPMode == SITE_SANDA)
			{
				// Parse the reservedFileds : format ::=<DigitID><:><PTID><:><EKEYID><:><nPTFailCode>

				// 피로도 시스템 관련 필드 추가 
				// 2007-6-21 : appended by hoshim : <format> ::= <previous format> + <:><IsLimited><:><IsProtected>

				//{
					TCHAR* pszDigitID = _tcstok(pszReservedFields,pszSeparator);	// DigitID (Billing시 PTID(MemberID)대신 구분자로 사용됨. 10자리 정도의 수
					__int64 iDigitID = _tstoi64(pszDigitID);
					//passport = uiDigitID;

					TCHAR* pszPTID = _tcstok(NULL,pszSeparator);			// PTID
					if(pszPTID)
					{
						_tcsncpy(szPlayerID,pszPTID,MAX_LEN_ID);
					}
					else
					{
						ErrorLog("szID=[%s] pszPTID == NULL\n",pszReservedFields_Origin);
						return false;
					}

					TCHAR* pszEKeyID= _tcstok(NULL,pszSeparator);			// EKEYID
					if(!pszEKeyID)
					{
						goto errParam;
					}

					TCHAR* pszPTFailCode= _tcstok(NULL,pszSeparator);			// nPTFailCode
					if(!pszPTFailCode)
					{
						goto errParam;
					}

					TCHAR* pszIsLimited= _tcstok(NULL,pszSeparator);			// IsLimited  (for FDS)
					if(!pszIsLimited)
					{
						ErrorLog("FDS : errParam : IsLimited == NULL \n");
						goto errParam;
					}
					iIsLimited= _ttoi(pszIsLimited);

					TCHAR* pszIsProtected= _tcstok(NULL,pszSeparator);			// IsProtected  (for FDS)
					if(!pszIsProtected)
					{
						ErrorLog("FDS : errParam : IsProtected == NULL \n");
						goto errParam;
					}
					iIsProtected = _ttoi(pszIsProtected);

				//}

				if(pThis->m_AccountDB.AddAccount3(szPlayerID,iDBResultCode,userID,iDigitID))
				{
					resultCode = (RESULTCODE)iDBResultCode;

					if(LT_NO_ERROR == resultCode)
					{
						// OSP와 DB를 통과한 상태로 설정합니다.
						pSessionContext->SetProcessStep(PLAYSTEP_AUTH);
						// 로그인인증을 통과했으므로 유저아이디를 세팅합니다.
						pSessionContext->SetUserID(userID);
					}
				}
				else
				{
					resultCode = LT_ERROR_FAILED;
				}		
				goto endProc;
			}
			else if(g_iOSPMode == SITE_GAMEPOT) // 2007.10.18 dhpark 일본 로그인인증을 OSP인증으로 교체
			{
				DECLARE_VAR(TCHAR,szToken,MAX_PATH);

				TCHAR* pszToken = _tcstok(pszReservedFields,pszSeparator);			// szToken
				if(pszToken)
				{
					_tcsncpy(szToken,pszToken,20); // 길이20은 AccountDB->tbluAccount->SSN의 필드길드가 20임. 길이변경을 원하면 고려해야함.
				}

				pSessionContext->SetCafeID(iPCRoomID);

				//2007.12.14 dhpark @Games의 Provider번호를 10으로 지정하기로 약속함. 서비스사 증가가 없고 로그는 오직 동접로그라는 가정하에 임시처리됨. 
				// 만약 프로바이더가 증가되면 기지팀과 협의하여 OSP에서 Provider번호를 받아와야하고 로그패킷에 Provider번호를 추가로 보내게 바꿔야함.
				INT32 iProviderNo = 0;
				if(returnCode == '@')
				{
					iProviderNo = 10; // 해당 프로바이더 번호에 + 월드번호를 하여 동접로그를 보내기로 약속합니다. 임시처리.
				}
#ifdef __ADD_PROVIDER
				if(pThis->m_AccountDB.AddAccount4GamePot2(szPlayerID,iDBResultCode,userID,szToken,iProviderNo))
#else
				if(pThis->m_AccountDB.AddAccount4GamePot(szPlayerID,iDBResultCode,userID,szToken))
#endif
				{
					resultCode = (RESULTCODE)iDBResultCode;

					if(LT_NO_ERROR == resultCode)
					{
						// MW와 DB를 통과한 상태로 설정합니다.
						pSessionContext->SetProcessStep(PLAYSTEP_AUTH);

						// 로그인인증을 통과했으므로 유저아이디를 세팅합니다.
						pSessionContext->SetUserID(userID);

						pSessionContext->SetUserData((LPVOID)iPCRoomID);
					}
				}
				else
				{
					resultCode = LT_ERROR_FAILED;
				}
				goto endProc;
			}
			else
			{
#if 0
				__int64 iBillingID = 0;
				TCHAR* pszBillingID = _tcstok(pszReservedFields,pszSeparator);				// 충전페이지에서 사용됨.
				if(pszBillingID)
					iBillingID = _tstoi64(pszBillingID);

				if(pThis->m_AccountDB.AddAccount3(szPlayerID,iDBResultCode,userID,iBillingID))
#else
				if(pThis->m_AccountDB.AddAccount(szPlayerID,iDBResultCode,userID))
#endif
				{
					resultCode = (RESULTCODE)iDBResultCode;

					if(LT_NO_ERROR == resultCode)
					{
						// OSP와 DB를 통과한 상태로 설정합니다.
						pSessionContext->SetProcessStep(PLAYSTEP_AUTH);
						// 로그인인증을 통과했으므로 유저아이디를 세팅합니다.
						pSessionContext->SetUserID(userID);
					}
				}
				else
				{
					resultCode = LT_ERROR_FAILED;
				}
				goto endProc;
			}
		}
		else
		{
			if(g_iOSPMode == SITE_SANDA)
			{
				// reservedFileds
				//
				// if returnCode == 'S'
				//		format ::=<TransactionID><:><EKeyType><:><szChallenge>
				// else
				//		format ::=<DigitID><:><PTID><:><EKEYID><:><nPTFailCode>

				// if returnCode == 'J' : need_reserved_pwd
				//		format ::=<TrasactionID>

				// EKey User
				if(returnCode == 'S')
				{
					UINT8	mode = 1;					// 1(EKEY_REQUEST),2(EKEY_ERROR),3(EKEY_SN_REQUEST)
					int		errorValue = 0;

					UINT32 uiTransactionID = 0;
					UINT8 EKeyType = 0;					// 1(6,old ekey with challenge),2(8,,old ekey without challenge),3(8,,new ekey with challenge)
					UINT8 lenChallenge = 0;				// include NULL
					TCHAR* pszChallenge = NULL;			

					// Parse the reservedFileds : format ::=<TransactionID><:><EKeyType><:><szChallenge>
					//{
						pszTemp = _tcstok(pszReservedFields,pszSeparator);	// TransactionID
						uiTransactionID = _tstoi(pszTemp);					// 차후 ULONG 으로 변경

						pSessionContext->SetUserData((LPVOID)uiTransactionID);


						pszTemp = _tcstok(NULL,pszSeparator);
						EKeyType = (UINT8)_tstoi(pszTemp);

						if(EKeyType == 3)
						{
							pszChallenge = _tcstok(NULL,pszSeparator);
							if(!pszChallenge) return false;
							lenChallenge = (UINT8)_tcslen(pszChallenge);
							if(lenChallenge == 0) return false;

							lenChallenge++;			// include NULL
						}
						else
							lenChallenge = 0;

					//}

					SENDPACKET_WITH_SENDQUEUE_BEGIN(AUTH_SC_EKEY)
						packet << mode << errorValue;
						packet << EKeyType << lenChallenge;
						if(lenChallenge > 0)
							packet.PushBack(pszChallenge,lenChallenge);
					SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
					return true;
				}
				else if(returnCode == 'J')
				{
					UINT32 uiTransactionID = 0;
					pszTemp = _tcstok(pszReservedFields,pszSeparator);	// TransactionID
					uiTransactionID = _tstoi(pszTemp);					// 차후 ULONG 으로 변경
					pSessionContext->SetUserData((LPVOID)uiTransactionID);

					UINT8 mode = 3;											// 1(EKEY_REQUEST),2(EKEY_ERROR),3(EKEY_SN_REQUEST)
					int errorValue = 0;

					SENDPACKET_WITH_SENDQUEUE_BEGIN(AUTH_SC_EKEY)
						packet << mode << errorValue;
					SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
					return true;
				}
				else
				{
					resultCode = CheckReturnCodeForSanda(returnCode);
					if(returnCode == 'C')
					{
						// Parse the reservedFileds : format ::=<DigitID><:><PTID><:><EKEYID><:><nPTFailCode>
						//{
							pszTemp = _tcstok(pszReservedFields,pszSeparator);	// DigitID
							pszTemp = _tcstok(NULL,pszSeparator);				// PTID (MemberID)
							pszTemp = _tcstok(NULL,pszSeparator);				// EKEYID (Challenge)
							pszTemp = _tcstok(NULL,pszSeparator);				// nPTFailCode
						//}

						UINT8 mode = 2;											// 1(EKEY_REQUEST),2(EKEY_ERROR),3(EKEY_SN_REQUEST)
						int errorValue = _tstoi(pszTemp);	

						SENDPACKET_WITH_SENDQUEUE_BEGIN(AUTH_SC_EKEY)
							packet << mode << errorValue;
						SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
						return true;
					}
				}
			}
			else
			{
				// for ACTOZ,GAMEPOT,BUDDYBUDDY
				switch(returnCode)
				{
					case 'P':									// PWD 틀림
						resultCode = LT_ERROR_PWMISMATCH;	
						break;
					case 'D':									// 로그인후 1분 이내에 로그인 시도
						resultCode = LT_ERROR_DUPLICATED;
						break;
					case 'I':									// ID 틀림
						resultCode = LT_ERROR_UNAVAILABLEID;
						break;
					case 'X':									// 접속 불가(탈퇴 ID)
					case 'B':									// 블록된 ID
						resultCode = LT_ERROR_DISABLEDID;
						break;
					case 'A':									// 미성년자 인증 필요
					case 'G':									// 라테일 게임 약관에 동의 필요
						resultCode = LT_ERROR_REQUIREAGREEMENT;
						break;
					case 'C':									// 클베 테스터가 아님
						resultCode = LT_ERROR_UNAVAILABLEID;
						break;
					case 'T':									// Timeout (웹 Start)
						resultCode = LT_ERROR_TIMEOUT;
						break;
					default:									
						resultCode = LT_ERROR_FAILED;
						break;
				}
			}
		}
endProc:		

		SENDPACKET_WITH_SENDQUEUE_BEGIN(AUTH_SC_LOGIN)
			packet << resultCode;
			if(resultCode == LT_NO_ERROR)
			{
				packet << userID << passport << g_ServerID;
				packet.PushBack(szPlayerID,MAX_LEN_ID);
				if(g_iOSPMode == SITE_SANDA)
				{
					packet << (UINT32)iIsLimited<< (UINT32)iIsProtected;
				}				
			}
		SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
	}
	else if( _tcscmp(g_pszOSPCommandID_V21[O2G_ERROR],szStringList[indexProtocolValue]) == 0)		// Protocol Value (203)
	{
		RESULTCODE	resultCode = LT_ERROR_FAILED;

		// Sequence Number		~
		// ErrorCode			~			// 001(DB 연결 오류), 002(메세지 포맷 오류), 003 (미인증 서버), 004(알수 없는 오류), 005(TimeStamp 불일치)

		uiSequenceID = (UINT)_ttoi(szStringList[indexProtocolValue+1]);								// Sequence #

		UINT32 uiSessionID = uiSequenceID;
		CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiSequenceID);
		if(!pSessionContext)
		{
			DebugPrint("[%d][ERROR] GetSessionMgr2()->Find(%d) == NULL\n",GetTickCount(),uiSessionID);
			return false;
		}


		TCHAR szErrorCode[4] = {0,};
		_tcsncpy(szErrorCode,szStringList[indexProtocolValue+2],3);									// ErrorCode : 1
		szErrorCode[3] = NULL;

		int iErrorCode = _ttoi(szErrorCode);								
		switch(iErrorCode)
		{
			case 1:			// DB connection error
				resultCode = LT_ERROR_OSP_CANNOT_CONNECT;	
				break;
			case 2:			// 메세지 포맷 잘못됨
				resultCode = LT_ERROR_OSP_PACKET_FORMAT;	
				break;
			//case 3:			// 미인증 서버
			//case 4:			// unknown-error
			case 5:				// TimeStamp  불일치
			case 6:				// 웹 접속 시간 초과(1hour)
				resultCode = LT_ERROR_TIMEOUT;	
				break;
			//case 7:					// 샨다측 함수 호출 실패(Static_Auth)
			//case 8:					// 샨다측 함수 호출 실패(Static_Auth)
			//case 9:					// 동시에 여러 거래 미지원
			//case 9:					// 동시에 여러 거래 미지원
			//case 10:					// 샨다측 함수 호출 실패(ReservedPWD)
			//break;
			default:						
				{
					resultCode = LT_ERROR_OSP_FAILED;
					SC_ERROR3("O2G_ERROR : ErrorCode=",szErrorCode,"\n");
				}
				break;
		}

		SENDPACKET_WITH_SENDQUEUE_BEGIN(AUTH_SC_LOGIN)
			packet << resultCode;
		SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
	}

	return true;

errParam:
	ErrorLog("errParam : OSPPacket=[%s][%d] : OSPMode=[%d]\n",pszBuf,nLen,g_iOSPMode);
	return false;
}

RESULTCODE CServerMainThread::CheckReturnCodeForSanda(TCHAR cReturnCode)
{
	RESULTCODE resultCode = LT_ERROR_FAILED;

	switch(cReturnCode)
	{
		case 'A':
			resultCode = LT_ERROR_TIMEOUT;			// timeout
			break;
		case 'B':
			resultCode = LT_ERROR_SYSTEMERROR;		// sys_error
			break;
		case 'C':
			resultCode = LT_ERROR_FAILED;			// failed
			break;
		case 'D':
			resultCode = LT_NO_ERROR;				// success
			break;
		case 'E':
			resultCode = LT_ERROR_UNAVAILABLEID;	// no user
			break;
		case 'F':
			resultCode = LT_ERROR_PWMISMATCH;		// miss_pwd
			break;
		case 'G':
			resultCode = LT_ERROR_DISABLEDID;		// refuse
			break;
		//case 'H':
		//	resultCode = LT_ERROR_FAILED;			// no_bind_ekey
		//	break;
		//case 'I':
		//	resultCode = LT_ERROR_FAILED;			// ekey_wrap
		//	break;
		//case 'J':
		//	resultCode = LT_ERROR_FAILED;			// need_reserved_pwd
		//	break;
		//case 'K':
		//	resultCode = LT_ERROR_FAILED;			// user_exists
		//	break;
		//case 'L':
		//	resultCode = LT_ERROR_FAILED;			// need_upgrade
		//	break;
		//case 'M':
		//	resultCode = LT_ERROR_FAILED;			// sdid_exists
		//	break;
		//case 'N':
		//	resultCode = LT_ERROR_FAILED;			// logined_otherwhere
		//	break;
		//case 'O':
		//	resultCode = LT_ERROR_FAILED;			// gameid_existed
		//	break;
		//case 'P':
		//	resultCode = LT_ERROR_FAILED;			// pt_unlogined
		//	break;
		case 'Q':
			resultCode = LT_ERROR_EKEY_USERLOCKED;	// user_locked (5회 이상 EKey 오류시 5분간 Lock됨)
			break;
		//case 'R':
		//	resultCode = LT_ERROR_FAILED;			// 14이상(ignote_it)
		//	break;
		case 'S':
			resultCode = LT_NO_ERROR;				// EKey 사용자(reservedFields 참조)
			break;
		default:
			//ErrorLog("SANDA returnCode=[%c]\n",cReturnCode);
			DebugPrint("SANDA returnCode=[%c]\n",cReturnCode);
			resultCode = LT_ERROR_FAILED;
			break;
	}
	return resultCode;
}