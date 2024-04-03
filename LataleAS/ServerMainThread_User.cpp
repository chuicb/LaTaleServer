#include "stdafx.h"
#include "ServerMainThread.h"

#include "../LataleFDSLib/LataleFDSLib.h"
#include "../LataleMgmtServer/OnlineUserListManager.h"

extern bool g_bSystemReady;

extern int AS_FDS(COnlineUserInfo* pUserInfo,LPVOID pData);


/*
		서버간 이동시 MS에 들어오는 패킷 순서

			USER_MOVE > USER_OUT(GS) > USER_IN
*/

DEFINE_PACKET_PROC(USER_GA_IN)
{
	UINT8				byType; // 0:생성(로그인), 1:수정(서버변경, 뒤로가기, 채널이동)
	ONLINE_USER_INFO	stUser = {0,};

	GETVALUE(byType);
	GETDATA(&stUser, sizeof(ONLINE_USER_INFO));

	GLOBAL_STRING_ID	uiErrorID = DEFAULT_ERROR_USERIN;

	COnlineUserInfo* pUser = NULL;

	// 2006.03.16 dhpark 로그인시 MS에만 남아있는 유저정보인지를 검사하여 로그인을 시켜주게 처리합니다.
	if(USERIN_TYPE_CREATE == byType)
	{
		if(g_bSystemReady == false)		// AS 서버 시작하고 1분동안 유저 인증 요청 불가
		{
			// 에러송신
			uiErrorID = DEFAULT_ERROR_USERIN;
			CPacketComposer packet(USER_AG_IN);
			packet << stUser.uiSessionID;
			packet << uiErrorID;
			SENDPACKET_PLAINTEXT(packet);
			return;
		}

		pUser = GetOnlineUserListManager()->Find(stUser.uiUserID);
		if(pUser)
		{
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(USER_GA_IN) -- if(pUser)\n");
			SC_ERROR(szError);
			sprintf(szError, "    byType = %d, uiUserID = %u\n", byType, stUser.uiUserID);
			SC_ERROR(szError);
			sprintf(szError, "    usServerID = %d, byStatus = %d, uiUserID = %u\n", pUser->GetServerID(), pUser->GetStatus(), pUser->GetUserID());
			SC_ERROR(szError);
			sprintf(szError, "    usDstServerID = %d, szCharName = %s, uiSessionID = %u\n", pUser->GetDstServerID(), pUser->GetCharName(), pUser->GetSessionID());
			SC_ERROR(szError);
			sprintf(szError, "    tmConnectDateTime = %I64u, tmLatestLogoutDateTime = %I64u\n", pUser->GetUserInfoData()->tmConnectDateTime, pUser->GetUserInfoData()->tmLatestLogoutDateTime);
			SC_ERROR(szError);

			// 유저정보를 검사합니다.
			UINT16 usServerID = pUser->GetServerID();

			// 게임서버에 송신
			CServerInfo* pInfo = GetServerManager()->GetServerInfo(usServerID);
			if(!pInfo)
			{
				char szError[512] = {0,};
				sprintf(szError, "DEFINE_PACKET_PROC(USER_GA_IN) -- if(!pInfo)\n");
				SC_ERROR(szError);
				sprintf(szError, "    uiUserID = %u, wServerID = %d\n", stUser.uiUserID, usServerID);
				SC_ERROR(szError);

				// 에러송신
				uiErrorID = DEFAULT_ERROR_USERIN;
				CPacketComposer packet(USER_AG_IN);
				packet << stUser.uiSessionID;
				packet << uiErrorID;
				SENDPACKET_PLAINTEXT(packet);
				return;
			}

			// 로그인서버이면 AS에 직접접속하므로 USER_AG_FIND를 송신하고 Mgmt서버인 경우에는 USER_AM_FIND를 송신합니다.
			// 패킷을 통일하는것보다는 분리하는것을 선택함.
			// 게임서버에 송신
			if(PEERTYPE_SERVER_LS == pInfo->GetServerType())
			{
				CPacketComposer packet(USER_AG_FIND);
				packet << pSessionContext->GetSessionID();
				packet.PushBack(&stUser, sizeof(ONLINE_USER_INFO));
				packet.PushBack(pUser->GetUserInfoData(), sizeof(ONLINE_USER_INFO)); // 좀비로 추정되는 유저정보(변경여부를 비교하기 위한값. MOVE중이었을때를 고려함.) 
				CIOCPThread2::SendPacket_PlainText(pInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
			}
			else
			{
				CPacketComposer packet(USER_AM_FIND);
				packet << pSessionContext->GetSessionID();
				packet << usServerID;
				packet.PushBack(&stUser, sizeof(ONLINE_USER_INFO));
				packet.PushBack(pUser->GetUserInfoData(), sizeof(ONLINE_USER_INFO)); // 좀비로 추정되는 유저정보(변경여부를 비교하기 위한값. MOVE중이었을때를 고려함.) 
				CIOCPThread2::SendPacket_PlainText(pInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
			}
			return;	
		}
		
		pUser = GetOnlineUserListManager()->New();
		if(!pUser)
		{
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(USER_GA_IN) -- if(!pUser)\n");
			SC_ERROR(szError);
			sprintf(szError, "    byType = %d, uiUserID = %u\n", byType, stUser.uiUserID);
			SC_ERROR(szError);

			// 에러송신
			uiErrorID = DEFAULT_ERROR_USERIN;
			CPacketComposer packet(USER_AG_IN);
			packet << stUser.uiSessionID;
			packet << uiErrorID;
			SENDPACKET_PLAINTEXT(packet);
			return;	
		}

		// 데이터 설정
		pUser->Set(&stUser);
		pUser->SetMemberID(stUser.szID);

		// 상태 설정(로그인상태)
		pUser->SetStatus(USERIN_STATUS_IN);

		// 패스포트 생성
		pUser->SetPassport(0); // 확실한 보안이 필요할때 추가예정입니다.

		if(!GetOnlineUserListManager()->Register(pUser->GetUserID(), pUser))
		{
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(USER_GA_IN) -- if(!GetOnlineUserListManager()->Register())\n");
			SC_ERROR(szError);
			sprintf(szError, "    byType = %d, uiUserID = %u\n", byType, stUser.uiUserID);
			SC_ERROR(szError);

			// 에러송신
			uiErrorID = DEFAULT_ERROR_USERIN;
			CPacketComposer packet(USER_AG_IN);
			packet << stUser.uiSessionID;
			packet << uiErrorID;
			SENDPACKET_PLAINTEXT(packet);

			GetOnlineUserListManager()->Free(pUser);
			return;	
		}

#ifdef _DEBUG
		DebugPrint("REGISTERED: serverID=[%d] userID=[%d] szID=[%s] charName=[%s]\n",pUser->GetServerID(),pUser->GetUserID(),pUser->GetID(),pUser->GetCharName());
#endif
		// 성공송신(새로운 유저 등록 성공)
		uiErrorID = 0;
		CPacketComposer packet(USER_AG_IN);
		packet << pUser->GetSessionID();
		packet << uiErrorID;
		packet.PushBack(pUser->GetUserInfoData(), sizeof(ONLINE_USER_INFO));
		SENDPACKET_PLAINTEXT(packet);

		// 피로도 로그인
		AS_FDS(pUser,(LPVOID)1);
		// For Test
		//char szTest[512] = {0,};
		//sprintf(szTest, "USER_GA_IN -- FDS LOGIN -- szMemberID = %s \n", pUser->GetMemberID());
		//SC_ERROR(szTest);
	}
	else
	{
		pUser = GetOnlineUserListManager()->Find(stUser.uiUserID);
		if(!pUser)
		{
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(USER_GA_IN) -- if(!pUser)\n");
			SC_ERROR(szError);
			sprintf(szError, "    byType = %d, uiUserID = %u\n", byType, stUser.uiUserID);
			SC_ERROR(szError);

			// 에러송신
			uiErrorID = 80011; // 상황1 : 재접속이 늦어서 유저 정보가 없는 경우 (유저 정보 문제로 서버 접속이 지연되고 있습니다.)
			CPacketComposer packet(USER_AG_IN);
			packet << stUser.uiSessionID;
			packet << uiErrorID;
			SENDPACKET_PLAINTEXT(packet);
			return;	
		}

		// 패스포트 검사
		if(pUser->GetPassport() != stUser.uiPassport)
		{
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(USER_GA_IN) -- if(pUser->GetPassport() != stUser.uiPassport)\n");
			SC_ERROR(szError);
			sprintf(szError, "    byType = %d, uiUserID = %u, uiGoodPassport = %u, uiBadPassport = %u\n", byType, stUser.uiUserID, pUser->GetPassport(), stUser.uiPassport);
			SC_ERROR(szError);

			// 에러송신
			uiErrorID = DEFAULT_ERROR_USERIN;		// 동일한 ID가 게임중에 있습니다. 잠시후에 다시 접속하세요.
			CPacketComposer packet(USER_AG_IN);
			packet << stUser.uiSessionID;
			packet << uiErrorID;
			SENDPACKET_PLAINTEXT(packet);
			return;	
		}
		
		// 상태 검사
		if(USERIN_STATUS_OUT != pUser->GetStatus())
		{
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(USER_GA_IN) -- if(USERIN_STATUS_OUT != pUser->GetStatus())\n");
			SC_ERROR(szError);
			sprintf(szError, "    byType = %d, uiUserID = %u, byStatus = %d\n", byType, stUser.uiUserID, pUser->GetStatus());
			SC_ERROR(szError);

			// 에러송신
			uiErrorID = 80012; // 상황2 : 이동상태인데 인(아웃 상태여야 인가능)하는 경우 (캐랙터 정보 문제로 서버 접속이 지연되고 있습니다.)
			CPacketComposer packet(USER_AG_IN);
			packet << stUser.uiSessionID;
			packet << uiErrorID;
			SENDPACKET_PLAINTEXT(packet);
			return;	
		}
		
		// 이동할 서버 검사
		if(pUser->GetDstServerID() != stUser.uiServerID)
		{
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(USER_GA_IN) -- if(pUser->GetDstServerID() != stUser.uiServerID)\n");
			SC_ERROR(szError);
			sprintf(szError, "    byType = %d, uiUserID = %u, wDstServerID = %d, uiServerID = %d\n", byType, stUser.uiUserID, pUser->GetDstServerID(), stUser.uiServerID);
			SC_ERROR(szError);

			// 에러송신
			uiErrorID = 80013; // 상황3 : 목표서버아이디가 틀린 경우(서버 접속이 지연되고 있습니다.)
			CPacketComposer packet(USER_AG_IN);
			packet << stUser.uiSessionID;
			packet << uiErrorID;
			SENDPACKET_PLAINTEXT(packet);
			return;	
		}

		// 데이터 설정
		pUser->Set(&stUser);

		// 상태 설정(로그인상태)
		pUser->SetStatus(USERIN_STATUS_IN);

		// 로그아웃시간 취소
		pUser->UpdateLatestLogoutTime(0);

#ifdef _DEBUG
		DebugPrint("USER_GA_IN : serverID=[%d] userID=[%d] szID=[%s] charName=[%s]\n",pUser->GetServerID(),pUser->GetUserID(),pUser->GetID(),pUser->GetCharName());
#endif
		// 성공 송신
		uiErrorID = 0;
		CPacketComposer packet(USER_AG_IN);
		packet << pUser->GetSessionID();
		packet << uiErrorID;
		packet.PushBack(pUser->GetUserInfoData(), sizeof(ONLINE_USER_INFO));
		SENDPACKET_PLAINTEXT(packet);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(USER_GA_MOVE)
{
	UINT32				uiUserID;
	UINT16				wServerID;
	UINT32				uiSessionID;
	UINT16				wDstServerID;

	GETVALUE(uiUserID);
	GETVALUE(wServerID);
	GETVALUE(uiSessionID);
	GETVALUE(wDstServerID);

	GLOBAL_STRING_ID	uiErrorID = DEFAULT_ERROR_USERIN;

	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiUserID);
	if(!pUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_GA_MOVE) -- if(!pUser)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u\n", uiUserID);
		SC_ERROR(szError);

		// 에러송신
		uiErrorID = DEFAULT_ERROR_USERIN;
		CPacketComposer packet(USER_AG_MOVE);
		packet << uiSessionID;
		packet << uiErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;	
	}

	// wServerID 검사
	if(pUser->GetServerID() != wServerID)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_GA_MOVE) -- if(pUser->GetServerID() != wServerID)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, wGoodServerID = %d, wBadServerID = %d\n", uiUserID, pUser->GetServerID(), wServerID);
		SC_ERROR(szError);

		// 에러송신
		uiErrorID = DEFAULT_ERROR_USERIN;
		CPacketComposer packet(USER_AG_MOVE);
		packet << uiSessionID;
		packet << uiErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;	
	}

	// uiSessionID 검사
	if(pUser->GetSessionID() != uiSessionID)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_GA_MOVE) -- if(pUser->GetSessionID() != uiSessionID)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, uiGoodSessionID = %u, uiBadSessionID = %u\n", uiUserID, pUser->GetSessionID(), uiSessionID);
		SC_ERROR(szError);

		// 에러송신
		uiErrorID = DEFAULT_ERROR_USERIN;
		CPacketComposer packet(USER_AG_MOVE);
		packet << uiSessionID;
		packet << uiErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;	
	}

	// 상태가 로그인상태여야만 이동상태로 변경합니다.
	// 이동명령을 보내고 응답이 오기전에 다시 이동명령(다른곳으로)을 보내지 못하도록 합니다. 
	if(USERIN_STATUS_IN != pUser->GetStatus()) // IN상태가 아니면 에러로그후 먹습니다.
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_GA_MOVE) -- if(USERIN_STATUS_IN != pUser->GetStatus())\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, uiSessionID = %u, usOldDstServerID = %d, usNewDstServerID = %d\n", uiUserID, uiSessionID, pUser->GetDstServerID(), wDstServerID);
		SC_ERROR(szError);
		return;
	}

	// 상태 설정(이동상태)
	pUser->SetStatus(USERIN_STATUS_MOVE);

	// 이동할 서버아이디 설정
	pUser->SetDstServerID(wDstServerID);

#ifdef _DEBUG
	DebugPrint("USER_GA_MOVE : serverID=[%d] userID=[%d] szID=[%s] charName=[%s]\n",pUser->GetServerID(),pUser->GetUserID(),pUser->GetID(),pUser->GetCharName());
#endif

	// 성공 송신
	uiErrorID = 0;
	CPacketComposer packet(USER_AG_MOVE);
	packet << pUser->GetSessionID();
	packet << uiErrorID;
	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(USER_GA_OUT)
{
	UINT32				uiUserID;
	UINT16				wServerID;
	UINT32				uiSessionID;

	GETVALUE(uiUserID);
	GETVALUE(wServerID);
	GETVALUE(uiSessionID);

	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiUserID);
	if(!pUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_GA_OUT) -- if(!pUser)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u\n", uiUserID);
		SC_ERROR(szError);
		return;	
	}

	// wServerID 검사
	if(pUser->GetServerID() != wServerID)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_GA_OUT) -- if(pUser->GetServerID() != wServerID)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, wGoodServerID = %d, wBadServerID = %d\n", uiUserID, pUser->GetServerID(), wServerID);
		SC_ERROR(szError);
		return;	
	}

	// uiSessionID 검사
	// 2006.02.24 dhpark uiSessionID가 0으로 오는 경우는 게임서버에 세션이 없는 좀비로 남은 경우라고 판단하여 uiSessionID를 비교하지 않고 삭제합니다.
	if(0 != uiSessionID && pUser->GetSessionID() != uiSessionID)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_GA_OUT) -- if(pUser->GetSessionID() != uiSessionID)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, uiGoodSessionID = %u, uiBadSessionID = %u\n", uiUserID, pUser->GetSessionID(), uiSessionID);
		SC_ERROR(szError);
		return;	
	}

	// PC좀비인 경우 로그를 남깁니다.
	if(0 == uiSessionID)
	{
		char szError[512] = {0,};
		sprintf(szError, "*** Fatal Error : DEFINE_PACKET_PROC(USER_GA_OUT) -- if(0 == uiSessionID)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, uiSessionID = %u, wServerID = %u\n", uiUserID, pUser->GetSessionID(), wServerID);
		SC_ERROR(szError);
		return;	
	}

	if(USERIN_STATUS_MOVE == pUser->GetStatus()) // 이동을 신청한 상태면
	{
		// 상태 설정(아웃상태)
		pUser->SetStatus(USERIN_STATUS_OUT);

		// 아웃타임설정 (일정시간이 지나도 로그인하지 않으면 제거할 목적임)
		time_t tmCurTime;
		time(&tmCurTime);
		pUser->UpdateLatestLogoutTime(tmCurTime);

#ifdef _DEBUG
		DebugPrint("USER_GA_OUT - UpdateLatestLogoutTime() : serverID=[%d] userID=[%d] szID=[%s] charName=[%s]\n",pUser->GetServerID(),pUser->GetUserID(),pUser->GetID(),pUser->GetCharName());
#endif
	}
	else // 그외의 상태면 삭제합니다.
	{
#ifdef _DEBUG
		DebugPrint("USER_GA_OUT - Unregister() : serverID=[%d] userID=[%d] szID=[%s] charName=[%s]\n",pUser->GetServerID(),pUser->GetUserID(),pUser->GetID(),pUser->GetCharName());
#endif

		// 피로도 로그아웃
		AS_FDS(pUser,(LPVOID)0);
		// For Test
		//char szTest[512] = {0,};
		//sprintf(szTest, "USER_GA_OUT -- FDS LOGOUT -- szMemberID = %s \n", pUser->GetMemberID());
		//SC_ERROR(szTest);

		// 삭제
		GetOnlineUserListManager()->Unregister(0, 0, uiUserID);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(USER_GA_FIND)
{
	UINT32				uiSessionIDForLS;
	ONLINE_USER_INFO	stUser = {0,};
	UINT8				byValid;
	ONLINE_USER_INFO	stOldUser = {0,}; // 좀비로 추정되는 유저정보(변경여부를 비교하기 위한값. MOVE중이었을때를 고려함.) 

	GETVALUE(uiSessionIDForLS);
	GETDATA(&stUser, sizeof(ONLINE_USER_INFO));
	GETVALUE(byValid);
	GETDATA(&stOldUser, sizeof(ONLINE_USER_INFO));

	GLOBAL_STRING_ID	uiErrorID = DEFAULT_ERROR_USERIN;

	SOCKET socket = INVALID_SOCKET;
	CSessionContext* pSessionContextForLS = GetSessionMgr2()->Find(uiSessionIDForLS);
	if(!pSessionContextForLS)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_GA_FIND) -- if(!pSessionContextForLS)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiSessionIDForLS = %u, uiUserID = %u, byValid = %d\n", uiSessionIDForLS, stUser.uiUserID, byValid);
		SC_ERROR(szError);
		return;
	}
	else
	{
		socket = pSessionContextForLS->GetSocketHandle();
		if(socket == INVALID_SOCKET || socket == 0)
		{
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(USER_GA_FIND) -- if(socket == INVALID_SOCKET || socket == 0)\n");
			SC_ERROR(szError);
			sprintf(szError, "    uiSessionIDForLS = %u, uiUserID = %u, byValid = %d\n", uiSessionIDForLS, stUser.uiUserID, byValid);
			SC_ERROR(szError);
			return;
		}
	}

	if(VALID_STATUS_NOTFOUND == byValid)
	{
		COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(stUser.uiUserID);
		if(!pUser)
		{
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(USER_GA_FIND) -- if(!pUser)\n");
			SC_ERROR(szError);
			sprintf(szError, "    uiUserID = %u\n", stUser.uiUserID);
			SC_ERROR(szError);

			// 에러송신
			uiErrorID = DEFAULT_ERROR_USERIN;
			CPacketComposer packet(USER_AG_IN);
			packet << stUser.uiSessionID;
			packet << uiErrorID;
			CIOCPThread2::SendPacket_PlainText(pSessionContextForLS,packet.GetBuffer(),packet.GetLength());
			return;	
		}

		// FIND 시작시 유저정보와 현재 정보 비교. 채널이동중 로그인으로 인한 중복로그인이 가능한 경우를 없애기 위해서 추가함.
		if(pUser->GetServerID() != stOldUser.uiServerID		// 서버정보가 변경되었는지 검사
			|| pUser->GetStatus() != stOldUser.uiStatus		// 상태정보가 변경되었는지 검사
			)
		{
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(USER_GA_FIND) -- if(pUser->GetServerID() != stOldUser.uiServerID || ...) \n");
			SC_ERROR(szError);
			sprintf(szError, "    uiUserID = %u, pUser->GetServerID() = %u, stOldUser.uiServerID = %d, pUser->GetStatus() = %d, stOldUser.uiStatus = %d \n", stUser.uiUserID, pUser->GetServerID(), stOldUser.uiServerID, pUser->GetStatus(), stOldUser.uiStatus);
			SC_ERROR(szError);

			// 에러송신
			uiErrorID = DEFAULT_ERROR_USERIN;
			CPacketComposer packet(USER_AG_IN);
			packet << stUser.uiSessionID;
			packet << uiErrorID;
			CIOCPThread2::SendPacket_PlainText(pSessionContextForLS,packet.GetBuffer(),packet.GetLength());
			return;	
		}

		// 피로도 로그아웃. 유저정보를 찾아봤더니 유저인정보만 있는경우(이경우는 게임플레이시간이 비정상적으로 높을수있음)
		AS_FDS(pUser,(LPVOID)0);
		// For Test
		//char szTest[512] = {0,};
		//sprintf(szTest, "USER_GA_FIND -- FDS LOGOUT -- szMemberID = %s \n", pUser->GetMemberID());
		//SC_ERROR(szTest);

		// 데이터 설정
		pUser->Set(&stUser);

		// 상태 설정(로그인상태)
		pUser->SetStatus(USERIN_STATUS_IN);

		// 패스포트 생성
		pUser->SetPassport(0); // 확실한 보안이 필요할때 추가예정입니다.

#ifdef _DEBUG
		DebugPrint("*** REGISTERED - USER_GA_FIND : serverID=[%d] userID=[%d] szID=[%s] charName=[%s]\n",pUser->GetServerID(),pUser->GetUserID(),pUser->GetID(),pUser->GetCharName());
#endif
		// 잘못된 성공이므로 로그를 남깁니다.(AS에만 남은경우)
		char szError[512] = {0,};
		sprintf(szError, "*** DEFINE_PACKET_PROC(USER_GA_FIND) -- Success!!!\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, uiSessionID = %u\n", pUser->GetUserID(), pUser->GetSessionID());
		SC_ERROR(szError);

		// 성공송신
		uiErrorID = 0;
		CPacketComposer packet(USER_AG_IN);
		packet << pUser->GetSessionID();
		packet << uiErrorID;
		packet.PushBack(pUser->GetUserInfoData(), sizeof(ONLINE_USER_INFO));
		CIOCPThread2::SendPacket_PlainText(pSessionContextForLS,packet.GetBuffer(),packet.GetLength());

		// 피로도 로그인. 유저정보를 찾아봤더니 유저인정보만 있는경우(이경우는 게임플레이시간이 비정상적으로 높을수있음)
		AS_FDS(pUser,(LPVOID)1);
		// For Test
		//sprintf(szTest, "USER_GA_FIND -- FDS LOGIN -- szMemberID = %s \n", pUser->GetMemberID());
		//SC_ERROR(szTest);
	}
	else
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_GA_FIND) -- if(VALID_STATUS_NOTFOUND != byValid)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, byValid = %d\n", stUser.uiUserID, byValid);
		SC_ERROR(szError);

		// 에러송신
		uiErrorID = DEFAULT_ERROR_USERIN;
		CPacketComposer packet(USER_AG_IN);
		packet << stUser.uiSessionID;
		packet << uiErrorID;
		CIOCPThread2::SendPacket_PlainText(pSessionContextForLS,packet.GetBuffer(),packet.GetLength());
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(USER_GA_REGISTER)
{
	int					iCnt = 0;
	ONLINE_USER_INFO	stUser = {0,};

	GETVALUE(iCnt);
	if(iCnt > USER_MAX_PERPACKET) return; // 안전장치

	for(int i=0; i<iCnt; i++)
	{
		GETDATA(&stUser, sizeof(ONLINE_USER_INFO));

		// 등록
		COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(stUser.uiUserID);
		if(pUser)
		{
			char szError[512] = {0,};
			sprintf(szError, "*** REGISTER failed... DEFINE_PACKET_PROC(USER_GA_REGISTER)\n");
			SC_ERROR(szError);
			sprintf(szError, "    uiUserID = %u, ServerID = %u, CharName = %s\n", stUser.uiUserID, stUser.uiServerID, stUser.szCharName);
			SC_ERROR(szError);
			continue;
		}
		
		pUser = GetOnlineUserListManager()->New();
		if(!pUser) continue;

		// 데이터 설정
		pUser->Set(&stUser);

		if(!GetOnlineUserListManager()->Register(pUser->GetUserID(), pUser)) continue;

#ifdef _DEBUG
		DebugPrint("USER_GA_REGISTER: serverID=[%d] userID=[%d] szID=[%s] charName=[%s]\n",pUser->GetServerID(),pUser->GetUserID(),pUser->GetID(),pUser->GetCharName());
#endif

		// 2007.11.15 dhpark AS서버 재시작후 로그인서버, Mgmt서버가 재연결했을때 유저정보 재생성시 피로도 로그인하면 AS 죽을때는 로그아웃해야하므로 미스매치될 확률 높음. 그래서 주석처리함.
		// online
		//AS_FDS(pUser,(LPVOID)1);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(USER_MA_IN)
{
	UINT32				uiSessionIDForGS;
	ONLINE_USER_INFO	stUser = {0,};

	GETVALUE(uiSessionIDForGS);
	GETDATA(&stUser, sizeof(ONLINE_USER_INFO));

	GLOBAL_STRING_ID	uiErrorID = DEFAULT_ERROR_USERIN;

	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(stUser.uiUserID);
	if(!pUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_MA_IN) -- if(!pUser)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u\n", stUser.uiUserID);
		SC_ERROR(szError);

		// 에러송신
		uiErrorID = 80011; // 상황1 : 재접속이 늦어서 유저 정보가 없는 경우 (유저 정보 문제로 서버 접속이 지연되고 있습니다.)
		CPacketComposer packet(USER_AM_IN);
		packet << uiSessionIDForGS;
		packet << stUser.uiSessionID;
		packet << uiErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;	
	}

	// 패스포트 검사
	if(pUser->GetPassport() != stUser.uiPassport)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_MA_IN) -- if(pUser->GetPassport() != stUser.uiPassport)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, uiGoodPassport = %u, uiBadPassport = %u\n", stUser.uiUserID, pUser->GetPassport(), stUser.uiPassport);
		SC_ERROR(szError);

		// 에러송신
		uiErrorID = DEFAULT_ERROR_USERIN;		// 동일한 ID가 게임중에 있습니다. 잠시후에 다시 접속하세요.
		CPacketComposer packet(USER_AM_IN);
		packet << uiSessionIDForGS;
		packet << stUser.uiSessionID;
		packet << uiErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;	
	}
	
	// 상태 검사
	if(USERIN_STATUS_OUT != pUser->GetStatus())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_MA_IN) -- if(USERIN_STATUS_OUT != pUser->GetStatus())\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, byStatus = %d\n", stUser.uiUserID, pUser->GetStatus());
		SC_ERROR(szError);

		// 에러송신
		uiErrorID = 80012; // 상황2 : 이동상태인데 인(아웃 상태여야 인가능)하는 경우 (캐랙터 정보 문제로 서버 접속이 지연되고 있습니다.)
		CPacketComposer packet(USER_AM_IN);
		packet << uiSessionIDForGS;
		packet << stUser.uiSessionID;
		packet << uiErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;	
	}
	
	// 이동할 서버 검사
	if(pUser->GetDstServerID() != stUser.uiServerID)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_MA_IN) -- if(pUser->GetDstServerID() != stUser.uiServerID)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, wDstServerID = %d, uiServerID = %d\n", stUser.uiUserID, pUser->GetDstServerID(), stUser.uiServerID);
		SC_ERROR(szError);

		// 에러송신
		uiErrorID = 80013; // 상황3 : 목표서버아이디가 틀린 경우(서버 접속이 지연되고 있습니다.)
		CPacketComposer packet(USER_AM_IN);
		packet << uiSessionIDForGS;
		packet << stUser.uiSessionID;
		packet << uiErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;	
	}

	// 데이터 설정
	pUser->Set(&stUser);

	// 상태 설정(로그인상태)
	pUser->SetStatus(USERIN_STATUS_IN);

	// 로그아웃시간 최소
	pUser->UpdateLatestLogoutTime(0);

	// Channel_In 상태 : 채널들에 처음 입장 FDS_IsOnline() == false
	// 채널 이동의 경우 : FDS_IsOnline() == true
	//	채널 이동의 경우에만 FDS_QueryStateEx() 호출한다.
	if(pUser->FDS_IsOnline())
	{
		DECLARE_TCHAR(szRoleID,MAX_LEN_ID);
		_stprintf(szRoleID,"%u",stUser.uiUserID);

		if(FDS_QueryStateEx(pUser->GetMemberID(),szRoleID,stUser.szPeerIPAddress) == 0)
		{
			// success
		}
	}
	else
	{
		//// online
		//AS_FDS(pUser,(LPVOID)1);
	}

#ifdef _DEBUG
	DebugPrint("USER_MA_IN : serverID=[%d] userID=[%d] szID=[%s] charName=[%s]\n",pUser->GetServerID(),pUser->GetUserID(),pUser->GetID(),pUser->GetCharName());
#endif
	// 성공 송신
	uiErrorID = 0;
	CPacketComposer packet(USER_AM_IN);
	packet << uiSessionIDForGS;
	packet << pUser->GetSessionID();
	packet << uiErrorID;
	packet.PushBack(pUser->GetUserInfoData(), sizeof(ONLINE_USER_INFO));
	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(USER_MA_MOVE)
{
	UINT32				uiSessionIDForGS;
	UINT32				uiUserID;
	UINT16				wServerID;
	UINT32				uiSessionID;
	UINT16				wDstServerID;

	GETVALUE(uiSessionIDForGS);
	GETVALUE(uiUserID);
	GETVALUE(wServerID);
	GETVALUE(uiSessionID);
	GETVALUE(wDstServerID);

	GLOBAL_STRING_ID	uiErrorID = DEFAULT_ERROR_USERIN;

	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiUserID);
	if(!pUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_MA_MOVE) -- if(!pUser)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u\n", uiUserID);
		SC_ERROR(szError);

		// 에러송신
		uiErrorID = DEFAULT_ERROR_USERIN;
		CPacketComposer packet(USER_AM_MOVE);
		packet << uiSessionIDForGS;
		packet << uiSessionID;
		packet << uiErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;	
	}

	// wServerID 검사
	if(pUser->GetServerID() != wServerID)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_MA_MOVE) -- if(pUser->GetServerID() != wServerID)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, wGoodServerID = %d, wBadServerID = %d\n", uiUserID, pUser->GetServerID(), wServerID);
		SC_ERROR(szError);

		// 에러송신
		uiErrorID = DEFAULT_ERROR_USERIN;
		CPacketComposer packet(USER_AM_MOVE);
		packet << uiSessionIDForGS;
		packet << uiSessionID;
		packet << uiErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;	
	}

	// uiSessionID 검사
	if(pUser->GetSessionID() != uiSessionID)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_MA_MOVE) -- if(pUser->GetSessionID() != uiSessionID)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, uiGoodSessionID = %u, uiBadSessionID = %u\n", uiUserID, pUser->GetSessionID(), uiSessionID);
		SC_ERROR(szError);

		// 에러송신
		uiErrorID = DEFAULT_ERROR_USERIN;
		CPacketComposer packet(USER_AM_MOVE);
		packet << uiSessionIDForGS;
		packet << uiSessionID;
		packet << uiErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;	
	}

	// 상태가 로그인상태여야만 이동상태로 변경합니다.
	// 이동명령을 보내고 응답이 오기전에 다시 이동명령(다른곳으로)을 보내지 못하도록 합니다. 
	if(USERIN_STATUS_IN != pUser->GetStatus()) // IN상태가 아니면 에러로그후 먹습니다.
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_MA_MOVE) -- if(USERIN_STATUS_IN != pUser->GetStatus())\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, uiSessionID = %u, usOldDstServerID = %d, usNewDstServerID = %d\n", uiUserID, uiSessionID, pUser->GetDstServerID(), wDstServerID);
		SC_ERROR(szError);
		return;
	}

	// 상태 설정(이동상태)
	pUser->SetStatus(USERIN_STATUS_MOVE);

	// 이동할 서버아이디 설정
	pUser->SetDstServerID(wDstServerID);

#ifdef _DEBUG
	DebugPrint("MOVE : serverID=[%d] userID=[%d] szID=[%s] charName=[%s]\n",pUser->GetServerID(),pUser->GetUserID(),pUser->GetID(),pUser->GetCharName());
#endif

	// 성공 송신
	uiErrorID = 0;
	CPacketComposer packet(USER_AM_MOVE);
	packet << uiSessionIDForGS;
	packet << pUser->GetSessionID();
	packet << uiErrorID;
	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(USER_MA_OUT)
{
	UINT32				uiUserID;
	UINT16				wServerID;
	UINT32				uiSessionID;

	GETVALUE(uiUserID);
	GETVALUE(wServerID);
	GETVALUE(uiSessionID);

	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiUserID);
	if(!pUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_MA_OUT) -- if(!pUser)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u\n", uiUserID);
		SC_ERROR(szError);
		return;	
	}

	// wServerID 검사
	if(pUser->GetServerID() != wServerID)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_MA_OUT) -- if(pUser->GetServerID() != wServerID)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, wGoodServerID = %d, wBadServerID = %d\n", uiUserID, pUser->GetServerID(), wServerID);
		SC_ERROR(szError);
		return;	
	}

	// uiSessionID 검사
	// 2006.02.24 dhpark uiSessionID가 0으로 오는 경우는 게임서버에 세션이 없는 좀비로 남은 경우라고 판단하여 uiSessionID를 비교하지 않고 삭제합니다.
	if(0 != uiSessionID && pUser->GetSessionID() != uiSessionID)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_MA_OUT) -- if(pUser->GetSessionID() != uiSessionID)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, uiGoodSessionID = %u, uiBadSessionID = %u\n", uiUserID, pUser->GetSessionID(), uiSessionID);
		SC_ERROR(szError);
		return;	
	}

	// PC좀비인 경우 로그를 남깁니다.
	if(0 == uiSessionID)
	{
		char szError[512] = {0,};
		sprintf(szError, "*** Fatal Error : DEFINE_PACKET_PROC(USER_MA_OUT) -- if(0 == uiSessionID)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, uiSessionID = %u, wServerID = %u\n", uiUserID, pUser->GetSessionID(), wServerID);
		SC_ERROR(szError);
		return;	
	}

	if(USERIN_STATUS_MOVE == pUser->GetStatus()) // 이동을 신청한 상태면
	{
		// 상태 설정(아웃상태)
		pUser->SetStatus(USERIN_STATUS_OUT);

		// 아웃타임설정 (일정시간이 지나도 로그인하지 않으면 제거할 목적임)
		time_t tmCurTime;
		time(&tmCurTime);
		pUser->UpdateLatestLogoutTime(tmCurTime);

#ifdef _DEBUG
		DebugPrint("USER_MA_OUT - UpdateLatestLogoutTime() : serverID=[%d] userID=[%d] szID=[%s] charName=[%s]\n",pUser->GetServerID(),pUser->GetUserID(),pUser->GetID(),pUser->GetCharName());
#endif
	}
	else // 그외의 상태면 삭제합니다.
	{
#ifdef _DEBUG
		DebugPrint("USER_MA_OUT - Unregister() : serverID=[%d] userID=[%d] szID=[%s] charName=[%s]\n",pUser->GetServerID(),pUser->GetUserID(),pUser->GetID(),pUser->GetCharName());
#endif
		// 피로도 로그아웃
		AS_FDS(pUser,(LPVOID)0);
		// For Test
		//char szTest[512] = {0,};
		//sprintf(szTest, "USER_MA_OUT -- FDS LOGOUT -- szMemberID = %s \n", pUser->GetMemberID());
		//SC_ERROR(szTest);

		// 삭제
		GetOnlineUserListManager()->Unregister(0, 0, uiUserID);
	}
}
DEFINE_PACKET_END()

// 로그인서버에서 AS서버로 존재여부검사를 문의했을때 해당캐릭이 월드에 속해있으면 보내서 검사하고 받는 패킷입니다.
// 그래서 다시 로그인서버로 송신해야함.
DEFINE_PACKET_PROC(USER_MA_FIND)
{
	UINT32				uiSessionIDForLS;
	ONLINE_USER_INFO	stUser = {0,};
	UINT8				byValid;
	ONLINE_USER_INFO	stOldUser = {0,}; // 좀비로 추정되는 유저정보(변경여부를 비교하기 위한값. MOVE중이었을때를 고려함.) 

	GETVALUE(uiSessionIDForLS);
	GETDATA(&stUser, sizeof(ONLINE_USER_INFO));
	GETVALUE(byValid);
	GETDATA(&stOldUser, sizeof(ONLINE_USER_INFO));

	GLOBAL_STRING_ID	uiErrorID = DEFAULT_ERROR_USERIN;

	SOCKET socket = INVALID_SOCKET;
	CSessionContext* pSessionContextForLS = GetSessionMgr2()->Find(uiSessionIDForLS);
	if(!pSessionContextForLS)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_MA_FIND) -- if(!pSessionContextForLS)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiSessionIDForLS = %u, uiUserID = %u, byValid = %d\n", uiSessionIDForLS, stUser.uiUserID, byValid);
		SC_ERROR(szError);
		return;
	}
	else
	{
		socket = pSessionContextForLS->GetSocketHandle();
		if(socket == INVALID_SOCKET || socket == 0)
		{
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(USER_MA_FIND) -- if(socket == INVALID_SOCKET || socket == 0)\n");
			SC_ERROR(szError);
			sprintf(szError, "    uiSessionIDForLS = %u, uiUserID = %u, byValid = %d\n", uiSessionIDForLS, stUser.uiUserID, byValid);
			SC_ERROR(szError);
			return;
		}
	}

	if(VALID_STATUS_NOTFOUND == byValid)
	{
		COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(stUser.uiUserID);
		if(!pUser)
		{
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(USER_MA_FIND) -- if(!pUser)\n");
			SC_ERROR(szError);
			sprintf(szError, "    uiUserID = %u\n", stUser.uiUserID);
			SC_ERROR(szError);

			// 에러송신
			uiErrorID = DEFAULT_ERROR_USERIN;
			CPacketComposer packet(USER_AG_IN);
			packet << stUser.uiSessionID;
			packet << uiErrorID;
			CIOCPThread2::SendPacket_PlainText(pSessionContextForLS,packet.GetBuffer(),packet.GetLength());
			return;	
		}

		// FIND 시작시 유저정보와 현재 정보 비교. 채널이동중 로그인으로 인한 중복로그인이 가능한 경우를 없애기 위해서 추가함.
		if(pUser->GetServerID() != stOldUser.uiServerID		// 서버정보가 변경되었는지 검사
			|| pUser->GetStatus() != stOldUser.uiStatus		// 상태정보가 변경되었는지 검사
			)
		{
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(USER_MA_FIND) -- if(pUser->GetServerID() != stOldUser.uiServerID || ...) \n");
			SC_ERROR(szError);
			sprintf(szError, "    uiUserID = %u, pUser->GetServerID() = %u, stOldUser.uiServerID = %d, pUser->GetStatus() = %d, stOldUser.uiStatus = %d \n", stUser.uiUserID, pUser->GetServerID(), stOldUser.uiServerID, pUser->GetStatus(), stOldUser.uiStatus);
			SC_ERROR(szError);

			// 에러송신
			uiErrorID = DEFAULT_ERROR_USERIN;
			CPacketComposer packet(USER_AG_IN);
			packet << stUser.uiSessionID;
			packet << uiErrorID;
			CIOCPThread2::SendPacket_PlainText(pSessionContextForLS,packet.GetBuffer(),packet.GetLength());
			return;	
		}

		// 피로도 로그아웃. 유저정보를 찾아봤더니 유저인정보만 있는경우(이경우는 게임플레이시간이 비정상적으로 높을수있음)
		AS_FDS(pUser,(LPVOID)0);
		// For Test
		//char szTest[512] = {0,};
		//sprintf(szTest, "USER_MA_FIND -- FDS LOGOUT -- szMemberID = %s \n", pUser->GetMemberID());
		//SC_ERROR(szTest);

		// 데이터 설정
		pUser->Set(&stUser);

		// 상태 설정(로그인상태)
		pUser->SetStatus(USERIN_STATUS_IN);

		// 패스포트 생성
		pUser->SetPassport(0); // 확실한 보안이 필요할때 추가예정입니다.

#ifdef _DEBUG
		DebugPrint("*** REGISTERED - USER_MA_FIND : serverID=[%d] userID=[%d] szID=[%s] charName=[%s]\n",pUser->GetServerID(),pUser->GetUserID(),pUser->GetID(),pUser->GetCharName());
#endif
		// 잘못된 성공이므로 로그를 남깁니다.(MS에만 남은경우)
		char szError[512] = {0,};
		sprintf(szError, "*** DEFINE_PACKET_PROC(USER_MA_FIND) -- Success!!!\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, uiSessionID = %u\n", pUser->GetUserID(), pUser->GetSessionID());
		SC_ERROR(szError);

		// 성공송신
		uiErrorID = 0;
		CPacketComposer packet(USER_AG_IN);
		packet << pUser->GetSessionID();
		packet << uiErrorID;
		packet.PushBack(pUser->GetUserInfoData(), sizeof(ONLINE_USER_INFO));
		CIOCPThread2::SendPacket_PlainText(pSessionContextForLS,packet.GetBuffer(),packet.GetLength());

		// 피로도 로그인. 유저정보를 찾아봤더니 유저인정보만 있는경우(이경우는 게임플레이시간이 비정상적으로 높을수있음)
		AS_FDS(pUser,(LPVOID)1);
		// For Test
		//sprintf(szTest, "USER_MA_FIND -- FDS LOGIN -- szMemberID = %s \n", pUser->GetMemberID());
		//SC_ERROR(szTest);
	}
	else
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_MA_FIND) -- if(VALID_STATUS_NOTFOUND != byValid)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, byValid = %d\n", stUser.uiUserID, byValid);
		SC_ERROR(szError);

		// 에러송신
		uiErrorID = DEFAULT_ERROR_USERIN;
		CPacketComposer packet(USER_AG_IN);
		packet << stUser.uiSessionID;
		packet << uiErrorID;
		CIOCPThread2::SendPacket_PlainText(pSessionContextForLS,packet.GetBuffer(),packet.GetLength());
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(USER_MA_DEADSERVER)
{
	UINT16 wServerID = 0;

	GETVALUE(wServerID);

	GetServerManager()->Unregister(wServerID);		

	GetOnlineUserListManager()->foreach(wServerID,AS_FDS,0);		// offline
	GetOnlineUserListManager()->DeleteAllUsers(wServerID);
}
DEFINE_PACKET_END()


