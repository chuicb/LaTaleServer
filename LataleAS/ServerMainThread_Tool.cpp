#include "stdafx.h"
#include "ServerMainThread.h"

extern int AS_FDS(COnlineUserInfo* pUserInfo,LPVOID pData);


DEFINE_PACKET_PROC(TOOL_TA_NOTICE)
{
	UINT16 worldID = 0;				// 0(all)
	UINT16 serverID = 0;			// 0(all)
	UINT8 displayTime = 0;			// 0(forever), sec
	UINT8 optionFlags = 0;			// reserved. display 효과 용도(캄박임,칼라,...)
	UINT16 uiLen = 0;
	DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);

	GETVALUE(worldID);
	GETVALUE(serverID);
	GETVALUE(displayTime);
	GETVALUE(optionFlags);
	GETVALUE(uiLen);
	if(uiLen > 0)
	{
		GETDATA(szMsg,uiLen);
	}

	// 로그인서버용
	CPacketComposer packet(TOOL_AG_NOTICE);
	packet << displayTime << optionFlags;
	packet << uiLen;
	if(uiLen > 0)
	{
		packet.PushBack(szMsg,uiLen);
	}

	// Mgmt서버용
	CPacketComposer packet2(TOOL_AM_NOTICE);
	packet2 << worldID << serverID;
	packet2 << displayTime << optionFlags;
	packet2 << uiLen;
	if(uiLen > 0)
	{
		packet2.PushBack(szMsg,uiLen);
	}

	// 공지 메세지 전송 : GMTool ==> ToolServer ==> A Server ==> M Server ==> GameServers
	// GMTool ==> ToolServer ==> A Server ==> LoginServers // 로그인서버는 직접연결하므로...
	if(0 == worldID && 0 == serverID) // 로그인서버와 Mgmt서버들에 모두 보내야함.
	{
		// 로그인서버로 송신
		GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(),PEERTYPE_SERVER_LS);
		// Mgmt서버로 송신
		GetServerManager()->SendBufferToServerType((TCHAR*)packet2.GetBuffer(),packet2.GetLength(),PEERTYPE_SERVER_MS);
	}
	else if(0 != worldID  && 0 == serverID)
	{
		CServerInfo* pInfo = GetServerManager()->GetMgmtServer(worldID);
		if(pInfo)
		{
			CIOCPThread2::SendPacket_PlainText(pInfo->GetSocketContext(),packet2.GetBuffer(),packet2.GetLength());
		}
	}
	else
	{
		CServerInfo* pInfo = GetServerManager()->GetServerInfo(serverID);
		if(pInfo)
		{
			if(PEERTYPE_SERVER_LS == pInfo->GetServerType())
			{
				CIOCPThread2::SendPacket_PlainText(pInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
			}
			else
			{
				CIOCPThread2::SendPacket_PlainText(pInfo->GetSocketContext(),packet2.GetBuffer(),packet2.GetLength());
			}
		}
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TOOL_TA_KICKOUT)
{
	UINT32 uiSessionID;
	UINT32 uiUserID;

	GETVALUE(uiSessionID);
	GETVALUE(uiUserID);

	GLOBAL_STRING_ID uiErrorID = 0;

	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiUserID);
	if(!pUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(TOOL_TA_KICKOUT) -- if(!pUser)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u\n", uiUserID);
		SC_ERROR(szError);

		// 에러송신
		uiErrorID = 8000004; // Online User not found!!!
		CPacketComposer packet(TOOL_AT_KICKOUT);
		packet << uiSessionID;
		packet << uiErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;	
	}

	UINT16 usServerID = pUser->GetServerID();

	// 2006.03.06 dhpark 로그인유저정보만 삭제도 KICKOUT에서 처리하게 변경합니다.
	// 삭제
	GetOnlineUserListManager()->Unregister(0, 0, uiUserID);

	// offline
	AS_FDS(pUser,(LPVOID)0);

	// 게임서버에 송신
	CServerInfo* pInfo = GetServerManager()->GetServerInfo(usServerID);
	if(!pInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(TOOL_TA_KICKOUT) -- if(!pInfo)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, wServerID = %d\n", uiUserID, usServerID);
		SC_ERROR(szError);

		// 에러송신
		uiErrorID = 8000005; // Game Server not found!!!
		CPacketComposer packet(TOOL_AT_KICKOUT);
		packet << uiSessionID;
		packet << uiErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 2007.03.13 dhpark 로그인서버와 월드를 구별해야합니다. 검색대상서버아이디는 월드에만 송신
	if(PEERTYPE_SERVER_LS == pInfo->GetServerType())
	{
		CPacketComposer packet(TOOL_AG_KICKOUT);
		packet << pSessionContext->GetSessionID();
		packet << uiSessionID;
		packet << uiUserID;
		CIOCPThread2::SendPacket_PlainText(pInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	}
	else
	{
		CPacketComposer packet(TOOL_AM_KICKOUT);
		packet << pSessionContext->GetSessionID();
		packet << usServerID; // 검색대상 서버아이디
		packet << uiSessionID;
		packet << uiUserID;
		CIOCPThread2::SendPacket_PlainText(pInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TOOL_GA_KICKOUT)
{
	UINT32 uiSessionIDForTS;
	UINT32 uiSessionID;
	GLOBAL_STRING_ID uiErrorID = 0;

	GETVALUE(uiSessionIDForTS);
	GETVALUE(uiSessionID);
	GETVALUE(uiErrorID);
	
	SOCKET socket = INVALID_SOCKET;
	CSessionContext* pSessionContextForTS = GetSessionMgr2()->Find(uiSessionIDForTS);
	if(!pSessionContextForTS)
	{
#ifdef _DEBUG
		DebugPrint("[%d][ERROR] GetSessionMgr2()->Find(%d) == NULL\n",GetTickCount(),uiSessionID);
#endif
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(TOOL_GA_KICKOUT) -- if(!pSessionContextForTS)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiSessionIDForTS = %u, uiSessionID = %u\n", uiSessionIDForTS, uiSessionID);
		SC_ERROR(szError);
		return;
	}
	else
	{
		socket = pSessionContextForTS->GetSocketHandle();
		if(socket == INVALID_SOCKET || socket == 0)
		{
#ifdef _DEBUG
			DebugPrint("[%d][ERROR]::GetSocketHandle() == INVALID_SOCKET\n",GetTickCount());
#endif
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(TOOL_GA_KICKOUT) -- if(socket == INVALID_SOCKET || socket == 0)\n");
			SC_ERROR(szError);
			sprintf(szError, "    uiSessionIDForTS = %u, uiSessionID = %u\n", uiSessionIDForTS, uiSessionID);
			SC_ERROR(szError);
			return;
		}
	}

	// 송신
	CPacketComposer packet(TOOL_AT_KICKOUT);
	packet << uiSessionID;
	packet << uiErrorID;
	CIOCPThread2::SendPacket_PlainText(pSessionContextForTS,packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TOOL_MA_KICKOUT)
{
	UINT32 uiSessionIDForTS;
	UINT32 uiSessionID;
	GLOBAL_STRING_ID uiErrorID = 0;

	GETVALUE(uiSessionIDForTS);
	GETVALUE(uiSessionID);
	GETVALUE(uiErrorID);
	
	SOCKET socket = INVALID_SOCKET;
	CSessionContext* pSessionContextForTS = GetSessionMgr2()->Find(uiSessionIDForTS);
	if(!pSessionContextForTS)
	{
#ifdef _DEBUG
		DebugPrint("[%d][ERROR] GetSessionMgr2()->Find(%d) == NULL\n",GetTickCount(),uiSessionID);
#endif
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(TOOL_MA_KICKOUT) -- if(!pSessionContextForTS)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiSessionIDForTS = %u, uiSessionID = %u\n", uiSessionIDForTS, uiSessionID);
		SC_ERROR(szError);
		return;
	}
	else
	{
		socket = pSessionContextForTS->GetSocketHandle();
		if(socket == INVALID_SOCKET || socket == 0)
		{
#ifdef _DEBUG
			DebugPrint("[%d][ERROR]::GetSocketHandle() == INVALID_SOCKET\n",GetTickCount());
#endif
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(TOOL_MA_KICKOUT) -- if(socket == INVALID_SOCKET || socket == 0)\n");
			SC_ERROR(szError);
			sprintf(szError, "    uiSessionIDForTS = %u, uiSessionID = %u\n", uiSessionIDForTS, uiSessionID);
			SC_ERROR(szError);
			return;
		}
	}

	// 송신
	CPacketComposer packet(TOOL_AT_KICKOUT);
	packet << uiSessionID;
	packet << uiErrorID;
	CIOCPThread2::SendPacket_PlainText(pSessionContextForTS,packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TOOL_TA_FINDUSER)
{
	UINT32 uiSessionID;
	UINT32 uiUserID;

	GETVALUE(uiSessionID);
	GETVALUE(uiUserID);

	GLOBAL_STRING_ID uiErrorID = 0;

	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiUserID);
	if(!pUser)
	{
		// 에러송신
		uiErrorID = 8000004; // Online User not found!!!
		CPacketComposer packet(TOOL_AT_FINDUSER);
		packet << uiSessionID;
		packet << uiErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;	
	}

	UINT16 usServerID = pUser->GetServerID();

	// 게임서버에 송신
	CServerInfo* pInfo = GetServerManager()->GetServerInfo(usServerID);
	if(!pInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(TOOL_TA_FINDUSER) -- if(!pInfo)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, wServerID = %d\n", uiUserID, usServerID);
		SC_ERROR(szError);

		// 에러송신
		uiErrorID = 8000005; // Game Server not found!!!
		CPacketComposer packet(TOOL_AT_FINDUSER);
		packet << uiSessionID;
		packet << uiErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 2007.03.13 dhpark 로그인서버와 월드를 구별해야합니다. 검색대상서버아이디는 월드에만 송신
	if(PEERTYPE_SERVER_LS == pInfo->GetServerType())
	{
		CPacketComposer packet(TOOL_AG_FINDUSER);
		packet << pSessionContext->GetSessionID();
		packet << uiSessionID;
		packet << uiUserID;
		CIOCPThread2::SendPacket_PlainText(pInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	}
	else
	{
		CPacketComposer packet(TOOL_AM_FINDUSER);
		packet << pSessionContext->GetSessionID();
		packet << usServerID; // 검색대상 서버아이디
		packet << uiSessionID;
		packet << uiUserID;
		CIOCPThread2::SendPacket_PlainText(pInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TOOL_GA_FINDUSER)
{
	UINT32 uiSessionIDForTS;
	UINT32 uiSessionID;
	UINT32 uiUserID;
	UINT8 byValid;
	UINT32 uiPCSessionID;

	GETVALUE(uiSessionIDForTS);
	GETVALUE(uiSessionID);
	GETVALUE(uiUserID);
	GETVALUE(byValid);
	GETVALUE(uiPCSessionID);

	GLOBAL_STRING_ID uiErrorID = 0;

	SOCKET socket = INVALID_SOCKET;
	CSessionContext* pSessionContextForTS = GetSessionMgr2()->Find(uiSessionIDForTS);
	if(!pSessionContextForTS)
	{
#ifdef _DEBUG
		DebugPrint("[%d][ERROR] GetSessionMgr2()->Find(%d) == NULL\n",GetTickCount(),uiSessionID);
#endif
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(TOOL_GA_FINDUSER) -- if(!pSessionContextForTS)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiSessionIDForTS = %u, uiSessionID = %u, uiUserID = %u\n", uiSessionIDForTS, uiSessionID, uiUserID);
		SC_ERROR(szError);
		return;
	}
	else
	{
		socket = pSessionContextForTS->GetSocketHandle();
		if(socket == INVALID_SOCKET || socket == 0)
		{
#ifdef _DEBUG
			DebugPrint("[%d][ERROR]::GetSocketHandle() == INVALID_SOCKET\n",GetTickCount());
#endif
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(TOOL_GA_FINDUSER) -- if(socket == INVALID_SOCKET || socket == 0)\n");
			SC_ERROR(szError);
			sprintf(szError, "    uiSessionIDForTS = %u, uiSessionID = %u, uiUserID = %u\n", uiSessionIDForTS, uiSessionID, uiUserID);
			SC_ERROR(szError);
			return;
		}
	}

	// 툴서버에 송신하기 위해서 유저정보를 다시 검색
	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiUserID);
	if(!pUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(TOOL_GA_FINDUSER) -- if(!pUser)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u\n", uiUserID);
		SC_ERROR(szError);

		// 에러송신
		uiErrorID = 8000004; // Online User not found!!!
		CPacketComposer packet(TOOL_AT_FINDUSER);
		packet << uiSessionID;
		packet << uiErrorID;
		CIOCPThread2::SendPacket_PlainText(pSessionContextForTS,packet.GetBuffer(),packet.GetLength());
		return;	
	}

	// 송신
	CPacketComposer packet(TOOL_AT_FINDUSER);
	packet << uiSessionID;
	packet << uiErrorID;
	packet << pUser->GetServerID();						// 서버아이디(플레이중인 서버위치)
	packet << pUser->GetStatus();						// 유저상태(IN, MOVE(이동시작), OUT(이동을위해서종료))
	packet << byValid;									// 게임서버에 실제로 존재여부(0:X, 1:존재)
	packet.PushBack(pUser->GetCharName(), LEN_NAME+1);	// 채널서버에서 플레이중일때 선택된 캐릭터명
	CIOCPThread2::SendPacket_PlainText(pSessionContextForTS,packet.GetBuffer(),packet.GetLength());

	if(1 == byValid)
	{
		char szError[512] = {0,};
		sprintf(szError, "if(1 == byValid)\n");
		SC_ERROR(szError);
		sprintf(szError, "    usServerID = %d, byStatus = %d, uiUserID = %u, uiPCSessionID = %u\n", pUser->GetServerID(), pUser->GetStatus(), uiUserID, uiPCSessionID);
		SC_ERROR(szError);
		sprintf(szError, "    usDstServerID = %d, szCharName = %s, uiSessionID = %u, uiErrorID = %u\n", pUser->GetDstServerID(), pUser->GetCharName(), pUser->GetSessionID(), uiErrorID);
		SC_ERROR(szError);
		sprintf(szError, "    tmConnectDateTime = %I64u, tmLatestLogoutDateTime = %I64u\n", pUser->GetUserInfoData()->tmConnectDateTime, pUser->GetUserInfoData()->tmLatestLogoutDateTime);
		SC_ERROR(szError);
	}

	if(0 == uiErrorID && 0 == byValid)
	{
		char szError[512] = {0,};
		sprintf(szError, "*** Ghost -- if(0 == uiErrorID && 0 == byValid)\n");
		SC_ERROR(szError);
		sprintf(szError, "    usServerID = %d, byStatus = %d, uiUserID = %u, uiPCSessionID = %u\n", pUser->GetServerID(), pUser->GetStatus(), uiUserID, uiPCSessionID);
		SC_ERROR(szError);
		sprintf(szError, "    usDstServerID = %d, szCharName = %s, uiSessionID = %u\n", pUser->GetDstServerID(), pUser->GetCharName(), pUser->GetSessionID());
		SC_ERROR(szError);
		sprintf(szError, "    tmConnectDateTime = %I64u, tmLatestLogoutDateTime = %I64u\n", pUser->GetUserInfoData()->tmConnectDateTime, pUser->GetUserInfoData()->tmLatestLogoutDateTime);
		SC_ERROR(szError);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TOOL_MA_FINDUSER)
{
	UINT32 uiSessionIDForTS;
	UINT32 uiSessionID;
	UINT32 uiUserID;
	GLOBAL_STRING_ID uiErrorID;
	UINT8 byValid = 0;
	UINT32 uiPCSessionID = 0;
	char szCharName[LEN_NAME+1];

	GETVALUE(uiSessionIDForTS);
	GETVALUE(uiSessionID);
	GETVALUE(uiUserID);
	GETVALUE(uiErrorID);

	// 에러인 경우 송신을 위해서 먼저 검사합니다.
	SOCKET socket = INVALID_SOCKET;
	CSessionContext* pSessionContextForTS = GetSessionMgr2()->Find(uiSessionIDForTS);
	if(!pSessionContextForTS)
	{
#ifdef _DEBUG
		DebugPrint("[%d][ERROR] GetSessionMgr2()->Find(%d) == NULL\n",GetTickCount(),uiSessionID);
#endif
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(TOOL_MA_FINDUSER) -- if(!pSessionContextForTS)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiSessionIDForTS = %u, uiSessionID = %u, uiUserID = %u\n", uiSessionIDForTS, uiSessionID, uiUserID);
		SC_ERROR(szError);
		return;
	}
	else
	{
		socket = pSessionContextForTS->GetSocketHandle();
		if(socket == INVALID_SOCKET || socket == 0)
		{
#ifdef _DEBUG
			DebugPrint("[%d][ERROR]::GetSocketHandle() == INVALID_SOCKET\n",GetTickCount());
#endif
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(TOOL_MA_FINDUSER) -- if(socket == INVALID_SOCKET || socket == 0)\n");
			SC_ERROR(szError);
			sprintf(szError, "    uiSessionIDForTS = %u, uiSessionID = %u, uiUserID = %u\n", uiSessionIDForTS, uiSessionID, uiUserID);
			SC_ERROR(szError);
			return;
		}
	}

	if(uiErrorID) // 에러인 경우(대상 서버가 없을때)
	{
		// 에러송신
		CPacketComposer packet(TOOL_AT_FINDUSER);
		packet << uiSessionID;
		packet << uiErrorID;
		CIOCPThread2::SendPacket_PlainText(pSessionContextForTS,packet.GetBuffer(),packet.GetLength());
		return;	
	}

	// 성공인 경우 나머지를 받습니다.
	GETVALUE(byValid);
	GETVALUE(uiPCSessionID);
	GETDATA(szCharName, LEN_NAME+1);

	// 툴서버에 송신하기 위해서 유저정보를 다시 검색
	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiUserID);
	if(!pUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(TOOL_MA_FINDUSER) -- if(!pUser)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u\n", uiUserID);
		SC_ERROR(szError);

		// 에러송신
		uiErrorID = 8000004; // Online User not found!!!
		CPacketComposer packet(TOOL_AT_FINDUSER);
		packet << uiSessionID;
		packet << uiErrorID;
		CIOCPThread2::SendPacket_PlainText(pSessionContextForTS,packet.GetBuffer(),packet.GetLength());
		return;	
	}

	// 송신
	CPacketComposer packet(TOOL_AT_FINDUSER);
	packet << uiSessionID;
	packet << uiErrorID;
	packet << pUser->GetServerID();						// 서버아이디(플레이중인 서버위치)
	packet << pUser->GetStatus();						// 유저상태(IN, MOVE(이동시작), OUT(이동을위해서종료))
	packet << byValid;									// 게임서버에 실제로 존재여부(0:X, 1:존재)
	packet.PushBack(szCharName, LEN_NAME+1);			// 채널서버에서 플레이중일때 선택된 캐릭터명
	CIOCPThread2::SendPacket_PlainText(pSessionContextForTS,packet.GetBuffer(),packet.GetLength());

	if(1 == byValid)
	{
		char szError[512] = {0,};
		sprintf(szError, "if(1 == byValid)\n");
		SC_ERROR(szError);
		sprintf(szError, "    usServerID = %d, byStatus = %d, uiUserID = %u, uiPCSessionID = %u\n", pUser->GetServerID(), pUser->GetStatus(), uiUserID, uiPCSessionID);
		SC_ERROR(szError);
		sprintf(szError, "    usDstServerID = %d, szCharName = %s, uiSessionID = %u, uiErrorID = %u\n", pUser->GetDstServerID(), szCharName, pUser->GetSessionID(), uiErrorID);
		SC_ERROR(szError);
		sprintf(szError, "    tmConnectDateTime = %I64u, tmLatestLogoutDateTime = %I64u\n", pUser->GetUserInfoData()->tmConnectDateTime, pUser->GetUserInfoData()->tmLatestLogoutDateTime);
		SC_ERROR(szError);
	}

	if(0 == uiErrorID && 0 == byValid)
	{
		char szError[512] = {0,};
		sprintf(szError, "*** Ghost -- if(0 == uiErrorID && 0 == byValid)\n");
		SC_ERROR(szError);
		sprintf(szError, "    usServerID = %d, byStatus = %d, uiUserID = %u, uiPCSessionID = %u\n", pUser->GetServerID(), pUser->GetStatus(), uiUserID, uiPCSessionID);
		SC_ERROR(szError);
		sprintf(szError, "    usDstServerID = %d, szCharName = %s, uiSessionID = %u\n", pUser->GetDstServerID(), szCharName, pUser->GetSessionID());
		SC_ERROR(szError);
		sprintf(szError, "    tmConnectDateTime = %I64u, tmLatestLogoutDateTime = %I64u\n", pUser->GetUserInfoData()->tmConnectDateTime, pUser->GetUserInfoData()->tmLatestLogoutDateTime);
		SC_ERROR(szError);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TOOL_TA_CASHSHOP)
{
	UINT32				uiSessionID;	// 세션아이디(툴클라이언트의 세션아이디)
	UINT16				worldID = 0;				// 0(all)
	UINT16				serverID = 0;			// 0(all)
	UINT8				optionFlags = 0;			// 0: 캐쉬샵닫기 1: 캐쉬샵 버전 업데이트 2: 캐쉬샵열기 3:추천상품닫기 4:추천상품 버전업데이트 5:추천상품열기

	GETVALUE(uiSessionID);
	GETVALUE(worldID);
	GETVALUE(serverID);
	GETVALUE(optionFlags);

	// Mgmt서버용
	CPacketComposer packet(TOOL_AM_CASHSHOP);
	packet << pSessionContext->GetSessionID();;
	packet << uiSessionID;
	packet << worldID;
	packet << serverID;
	packet << optionFlags;

	//GMTool ==> ToolServer ==> A Server ==> M Server ==> GameServers
	if(0 == worldID) // 모든 Mgmt서버들에 모두 보내야함.
	{
		// Mgmt서버로 송신
		GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(),PEERTYPE_SERVER_MS);
	}
	else //if(0 != worldID)
	{
		CServerInfo* pInfo = GetServerManager()->GetMgmtServer(worldID);
		if(pInfo)
		{
			CIOCPThread2::SendPacket_PlainText(pInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
		}
		else
		{
			char szError[512] = {0,};
			sprintf(szError, "*** TOOL_TA_CASHSHOP -- else //if(0 != worldID)\n", uiSessionID, worldID, serverID, optionFlags);
			SC_ERROR(szError);

			CPacketComposer packet(TOOL_AT_CASHSHOP);
			packet << uiSessionID;
			packet << worldID;
			packet << serverID;
			packet << optionFlags;
			packet << (GLOBAL_STRING_ID) DEFAULT_ERROR_ID;
			SENDPACKET_PLAINTEXT(packet);
		}
	}

	char szError[512] = {0,};
	sprintf(szError, "DEFINE_PACKET_PROC(TOOL_TA_CASHSHOP) %d %d %d %d %d\n", pSessionContext->GetSessionID(), uiSessionID, worldID, serverID, optionFlags);
	SC_ERROR(szError);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TOOL_MA_CASHSHOP)
{
	UINT32				uiSessionIDForTS;
	UINT32				uiSessionID;	// 세션아이디(툴클라이언트의 세션아이디)
	UINT16				worldID = 0;				// 0(all)
	UINT16				serverID = 0;			// 0(all)
	UINT8				optionFlags = 0;			// 0: 캐쉬샵닫기 1: 캐쉬샵 버전 업데이트 2: 캐쉬샵열기 3:추천상품닫기 4:추천상품 버전업데이트 5:추천상품열기
	GLOBAL_STRING_ID	uiErrorID = 0;		// 에러코드

	GETVALUE(uiSessionIDForTS);
	GETVALUE(uiSessionID);
	GETVALUE(worldID);
	GETVALUE(serverID);
	GETVALUE(optionFlags);
	GETVALUE(uiErrorID);
	
		// 에러인 경우 송신을 위해서 먼저 검사합니다.
	SOCKET socket = INVALID_SOCKET;
	CSessionContext* pSessionContextForTS = GetSessionMgr2()->Find(uiSessionIDForTS);
	if(!pSessionContextForTS)
	{
#ifdef _DEBUG
		DebugPrint("[%d][ERROR] GetSessionMgr2()->Find(%d) == NULL\n",GetTickCount(),uiSessionID);
#endif
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(TOOL_MA_CASHSHOP) -- if(!pSessionContextForTS)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiSessionIDForTS = %u, uiSessionID = %u\n", uiSessionIDForTS, uiSessionID);
		SC_ERROR(szError);
		return;
	}
	else
	{
		socket = pSessionContextForTS->GetSocketHandle();
		if(socket == INVALID_SOCKET || socket == 0)
		{
#ifdef _DEBUG
			DebugPrint("[%d][ERROR]::GetSocketHandle() == INVALID_SOCKET\n",GetTickCount());
#endif
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(TOOL_MA_CASHSHOP) -- if(socket == INVALID_SOCKET || socket == 0)\n");
			SC_ERROR(szError);
			sprintf(szError, "    uiSessionIDForTS = %u, uiSessionID = %u\n", uiSessionIDForTS, uiSessionID);
			SC_ERROR(szError);
			return;
		}
	}

	char szError[512] = {0,};
	sprintf(szError, "DEFINE_PACKET_PROC(TOOL_MA_CASHSHOP) %d %d %d %d %d %d\n", uiSessionIDForTS, uiSessionID, worldID, serverID, optionFlags, uiErrorID);
	SC_ERROR(szError);

	// 송신
	CPacketComposer packet(TOOL_AT_CASHSHOP);
	packet << uiSessionID;
	packet << worldID;
	packet << serverID;
	packet << optionFlags;
	packet << uiErrorID;
	CIOCPThread2::SendPacket_PlainText(pSessionContextForTS,packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()

// 2008.03.21 dhpark AS에서는 월드를 구분하여 보내고 MS에서는 서버를 구분합니다.
DEFINE_PACKET_PROC(TOOL_TA_GLOBALEVENT_START)
{
	GLOBALEVENT stGlobalEvent = {0,};

	GETDATA(&stGlobalEvent, sizeof(GLOBALEVENT));

	// 송신할 패킷
	CPacketComposer objPacket(TOOL_AM_GLOBALEVENT_START);
	objPacket.PushBack(&stGlobalEvent, sizeof(GLOBALEVENT));

	// MS에 송신
	GetServerManager()->SendBufferToServerType((TCHAR*)objPacket.GetBuffer(), objPacket.GetLength(), PEERTYPE_SERVER_MS, stGlobalEvent.wWorldID);
}
DEFINE_PACKET_END()

// 2008.03.21 dhpark AS에서는 월드를 구분하여 보내고 MS에서는 서버를 구분합니다.
DEFINE_PACKET_PROC(TOOL_TA_GLOBALEVENT_END)
{
	GLOBALEVENT stGlobalEvent = {0,};

	GETDATA(&stGlobalEvent, sizeof(GLOBALEVENT));

	// 송신할 패킷
	CPacketComposer objPacket(TOOL_AM_GLOBALEVENT_END);
	objPacket.PushBack(&stGlobalEvent, sizeof(GLOBALEVENT));

	// MS에 송신
	GetServerManager()->SendBufferToServerType((TCHAR*)objPacket.GetBuffer(), objPacket.GetLength(), PEERTYPE_SERVER_MS, stGlobalEvent.wWorldID);
}
DEFINE_PACKET_END()

// 2008.03.21 dhpark AS에서는 월드를 구분하여 보내고 MS에서는 서버를 구분합니다.
DEFINE_PACKET_PROC(TOOL_TA_GLOBALEVENT_RESETAPPLYEVENT)
{
	UINT16 wWorldID = 0;
	UINT16 wServerID = 0;
	INT32 iCnt = 0;
	GLOBALEVENT arrGlobalEvent[MAX_GLOBALEVENT_PERPACKET] = {0,};

	GETVALUE(wWorldID);
	GETVALUE(wServerID);
	GETVALUE(iCnt);
	for(int i=0; i<iCnt; i++)
	{
		GETDATA(&arrGlobalEvent[i], sizeof(GLOBALEVENT));
	}

	CPacketComposer objPacket(TOOL_AM_GLOBALEVENT_RESETAPPLYEVENT);
	objPacket << wWorldID;
	objPacket << wServerID;
	objPacket << iCnt;
	for(int i=0; i<iCnt; i++)
	{
		objPacket.PushBack(&arrGlobalEvent[i], sizeof(GLOBALEVENT));
	}

	GetServerManager()->SendBufferToServers((TCHAR*)objPacket.GetBuffer(),objPacket.GetLength(),wWorldID, wServerID);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TOOL_TA_GLOBALEVENT_REALLIST)
{
	UINT32 uiSessionID;

	GETVALUE(uiSessionID);

	CPacketComposer objPacket(TOOL_AM_GLOBALEVENT_REALLIST);
	objPacket << pSessionContext->GetSessionID();
	objPacket << uiSessionID;

	GetServerManager()->SendBufferToServerType((TCHAR*)objPacket.GetBuffer(),objPacket.GetLength(), PEERTYPE_SERVER_MS);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TOOL_MA_GLOBALEVENT_REALLIST)
{
	UINT32 uiSessionIDForTS = 0;			// MS에서 TS의 SessionID
	UINT32 uiSessionID = 0;					// TS에서 Client의 SessionID
	UINT16 wWorldID = 0;
	UINT16 wServerID = 0;
	INT32 iCnt = 0;
	GLOBALEVENT arrGlobalEvent[MAX_GLOBALEVENT_PERPACKET] = {0,};

	GETVALUE(uiSessionIDForTS);
	GETVALUE(uiSessionID);
	GETVALUE(wWorldID);
	GETVALUE(wServerID);
	GETVALUE(iCnt);
	for(int i=0; i<iCnt; i++)
	{
		GETDATA(&arrGlobalEvent[i], sizeof(GLOBALEVENT));
	}
	
	SOCKET socket = INVALID_SOCKET;
	CSessionContext* pSessionContextForTS = GetSessionMgr2()->Find(uiSessionIDForTS);
	if(!pSessionContextForTS)
	{
#ifdef _DEBUG
		DebugPrint("[%d][ERROR] GetSessionMgr2()->Find(%d) == NULL\n",GetTickCount(),uiSessionID);
#endif
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(TOOL_MA_GLOBALEVENT_REALLIST) -- if(!pSessionContextForTS)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiSessionIDForTS = %u, uiSessionID = %u\n", uiSessionIDForTS, uiSessionID);
		SC_ERROR(szError);
		return;
	}
	else
	{
		socket = pSessionContextForTS->GetSocketHandle();
		if(socket == INVALID_SOCKET || socket == 0)
		{
#ifdef _DEBUG
			DebugPrint("[%d][ERROR]::GetSocketHandle() == INVALID_SOCKET\n",GetTickCount());
#endif
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(TOOL_MA_GLOBALEVENT_REALLIST) -- if(socket == INVALID_SOCKET || socket == 0)\n");
			SC_ERROR(szError);
			sprintf(szError, "    uiSessionIDForTS = %u, uiSessionID = %u\n", uiSessionIDForTS, uiSessionID);
			SC_ERROR(szError);
			return;
		}
	}

	// 송신
	CPacketComposer objPacket(TOOL_AT_GLOBALEVENT_REALLIST);
	objPacket << uiSessionID;
	objPacket << wWorldID;
	objPacket << wServerID;
	objPacket << iCnt;
	for(int i=0; i<iCnt; i++)
	{
		objPacket.PushBack(&arrGlobalEvent[i], sizeof(GLOBALEVENT));
	}
	CIOCPThread2::SendPacket_PlainText(pSessionContextForTS,objPacket.GetBuffer(),objPacket.GetLength());
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TOOL_TA_GLOBALEVENT_DELETE_APPLY)
{
	GLOBALEVENT stGlobalEvent = {0,};

	GETDATA(&stGlobalEvent, sizeof(GLOBALEVENT));

	// 송신할 패킷
	CPacketComposer objPacket(TOOL_AM_GLOBALEVENT_DELETE_APPLY);
	objPacket.PushBack(&stGlobalEvent, sizeof(GLOBALEVENT));

	// MS에 송신
	GetServerManager()->SendBufferToServerType((TCHAR*)objPacket.GetBuffer(), objPacket.GetLength(), PEERTYPE_SERVER_MS, stGlobalEvent.wWorldID);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TOOL_TA_GLOBALEVENT_DELETE_REAL)
{
	UINT32 uiSessionID;
	GLOBALEVENT stGlobalEvent;

	GETVALUE(uiSessionID);
	GETDATA(&stGlobalEvent, sizeof(GLOBALEVENT));

	CPacketComposer objPacket(TOOL_AM_GLOBALEVENT_DELETE_REAL);
	objPacket << pSessionContext->GetSessionID();
	objPacket << uiSessionID;
	objPacket.PushBack(&stGlobalEvent, sizeof(GLOBALEVENT));

	GetServerManager()->SendBufferToServerType((TCHAR*)objPacket.GetBuffer(),objPacket.GetLength(), PEERTYPE_SERVER_MS);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TOOL_MA_GLOBALEVENT_DELETE_REAL)
{
	UINT32 uiSessionIDForTS = 0;			// MS에서 TS의 SessionID
	UINT32 uiSessionID = 0;					// TS에서 Client의 SessionID
	GLOBAL_STRING_ID uiErrorID = 0;			// 에러코드
	GLOBALEVENT stGlobalEvent = {0,};

	GETVALUE(uiSessionIDForTS);
	GETVALUE(uiSessionID);
	GETVALUE(uiErrorID);
	GETDATA(&stGlobalEvent, sizeof(GLOBALEVENT));
	
	SOCKET socket = INVALID_SOCKET;
	CSessionContext* pSessionContextForTS = GetSessionMgr2()->Find(uiSessionIDForTS);
	if(!pSessionContextForTS)
	{
#ifdef _DEBUG
		DebugPrint("[%d][ERROR] GetSessionMgr2()->Find(%d) == NULL\n",GetTickCount(),uiSessionID);
#endif
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(TOOL_MA_GLOBALEVENT_DELETE_REAL) -- if(!pSessionContextForTS)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiSessionIDForTS = %u, uiSessionID = %u\n", uiSessionIDForTS, uiSessionID);
		SC_ERROR(szError);
		return;
	}
	else
	{
		socket = pSessionContextForTS->GetSocketHandle();
		if(socket == INVALID_SOCKET || socket == 0)
		{
#ifdef _DEBUG
			DebugPrint("[%d][ERROR]::GetSocketHandle() == INVALID_SOCKET\n",GetTickCount());
#endif
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(TOOL_MA_GLOBALEVENT_DELETE_REAL) -- if(socket == INVALID_SOCKET || socket == 0)\n");
			SC_ERROR(szError);
			sprintf(szError, "    uiSessionIDForTS = %u, uiSessionID = %u\n", uiSessionIDForTS, uiSessionID);
			SC_ERROR(szError);
			return;
		}
	}

	// 송신
	CPacketComposer objPacket(TOOL_AT_GLOBALEVENT_DELETE_REAL);
	objPacket << uiSessionID;
	objPacket << uiErrorID;
	objPacket.PushBack(&stGlobalEvent, sizeof(GLOBALEVENT));
	CIOCPThread2::SendPacket_PlainText(pSessionContextForTS,objPacket.GetBuffer(),objPacket.GetLength());
}
DEFINE_PACKET_END()
