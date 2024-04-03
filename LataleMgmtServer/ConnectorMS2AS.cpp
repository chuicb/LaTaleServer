// ConnectorMS2AS.cpp

#include "StdAfx.h"
#include "ConnectorMS2AS.h"

#include "packetID4GM.h"
#include "CPacketComposer.h"
#include "LT_Error.h"

#include "../Common/ServerStatisticsDefines.h"

#include "ServerManager.h"
#include "ServerMainThread.h"
#include "SessionManager2.h"
//
//#include "PacketMsg.h"
//#include "IOCPThread2.h"

//extern SERVER_ID g_ServerID;
//extern bool gfn_CompareForFindSession(LPVOID lpArg1,LPVOID lpArg2,int iDataType);
//
//// World 혼잡도 체크 용도
//UINT16 g_usCurUsers_Total[MAX_WORLDS] = {0,};
//UINT16 g_usMaxUsers_Total[MAX_WORLDS] = {0,};
//
//UINT16 g_usCurUsers[MAX_WORLDS][MAX_CHANNELS] = {0,};		// 동접수
//UINT16 g_usMaxUsers[MAX_WORLDS][MAX_CHANNELS] = {0,};		// 최대 접속 가능 인원수

#include "PCMain.h"

extern WORLD_ID g_WorldID;


bool gfn_UserRegister(CConnector* pConnector,COnlineUserInfo* pUserInfo)
{
	if(!pConnector)
		return false;

	int iCount = 1;

	CPacketComposer packet(USER_GA_REGISTER);
	packet << iCount;
	packet.PushBack(pUserInfo->GetUserInfoData(),sizeof(ONLINE_USER_INFO));

	if(!pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength()))
	{
		return false;
	}

	return true;
}


CConnectorMS2AS::CConnectorMS2AS(void) : m_usServerID(0),m_bRegistered(false)
{
	m_usWorldID = 0;
	memset(&m_szLocalIP,0,sizeof(m_szLocalIP));
	memset(&m_szPublicIP,0,sizeof(m_szPublicIP));
	m_usPort = 0;
	m_iServerType = 0;
}

CConnectorMS2AS::~CConnectorMS2AS(void)
{
}

bool CConnectorMS2AS::Init()
{
	m_usWorldID = 0;
	m_usServerID = 0;
	memset(&m_szLocalIP,0,sizeof(m_szLocalIP));
	memset(&m_szPublicIP,0,sizeof(m_szPublicIP));
	m_usPort = 0;
	m_iServerType = PEERTYPE_SERVER_MS;

	SetDispathFunc(CConnectorMS2AS::DispatchPacketChunk);

	return CConnector::Init();
}

bool CConnectorMS2AS::Exit()
{
	CConnector::Exit();
	return true;
}

void CConnectorMS2AS::SetServerInfo(USHORT wid,USHORT sid,TCHAR* pszLocalIP,TCHAR* pszPublicIP,USHORT uiPort,int iServerType)
{
	m_usWorldID = wid;
	m_usServerID = sid;
	_tcsncpy(m_szLocalIP,pszLocalIP,LEN_IP);
	_tcsncpy(m_szPublicIP,pszPublicIP,LEN_IP);
	m_usPort = uiPort;
	m_iServerType = iServerType;
}

int CConnectorMS2AS::OnConnect(DWORD Event)
{
	if(CConnector::OnConnect(Event) <0)
		return -1;


	SERVER_INFO serverInfo = {0,};

	serverInfo.worldID = m_usWorldID;
	serverInfo.serverID = m_usServerID;
	_tcsncpy(serverInfo.localIP,m_szLocalIP,LEN_IP);
	_tcsncpy(serverInfo.publicIP,m_szPublicIP,LEN_IP);
	serverInfo.port = m_usPort;

	assert(m_iServerType == PEERTYPE_SERVER_MS); 
	_stprintf(serverInfo.name,"MS_%02d",m_usServerID);

	serverInfo.maxUsers = 0;
	serverInfo.curUsers = 0;
	serverInfo.serverType = m_iServerType;
	serverInfo.optionFlags = 0;

	CPacketComposer packet(GM_REGISTER_SERVER);
	packet.PushBack(&serverInfo,sizeof(SERVER_INFO));

	if(!SendBufferEx(packet.GetBuffer(),packet.GetLength()))
	{
		return -1;
	}


	// LBS/GS 정보를 AS 로 보냄
	//{
		// 2008.01.25 dhpark 인던과 PVP서버의 추가로 서버수에 대한 계산을 MAX_CHANNELS*2에서 MAX_WORLDSERVERS로 변경합니다.
		int nServers = 0;
		SERVER_INFO serverInfos[MAX_WORLDSERVERS];
		GetServerManager()->GetServerInfos(g_WorldID,serverInfos,nServers);

		CPacketComposer packet2(GM_REGISTER_SERVER);

		for(int i=0;i<nServers;++i)
		{
			packet2.Init(GM_REGISTER_SERVER);
			packet2.PushBack(&serverInfos[i],sizeof(SERVER_INFO));

			if(!SendBufferEx(packet2.GetBuffer(),packet2.GetLength()))
			{
				return -1;
			}
		}
	//}

//#if 1
//
//		ONLINE_USER_INFO	stUser = {0,};
//
//
//		COnlineUserInfo* pUser = GetOnlineUserListManager()->New();
//		pUser->Set(&stUser);
//
//		if(!GetOnlineUserListManager()->Register(pUser->GetUserID(), pUser))
//		{
//			assert(false);
//		}
//
//
//#endif

	//  유저 정보 MS --> AS 로 보냄
	if(m_bRegistered)
	{
		// m_bRegisterd == true인 경우 : MS는 생존하는데, AS가 재실행된 경우 ==> 유저 정보 전송 필요
		// m_bRegisterd == false인 경우 : MS가 죽었다가 재실행되는 경우 ==> AS로 유저 정보 전송 불필요 (AS에 있는 유저 정보 사용됨)
		GetOnlineUserListManager()->ProcessWithFuncion(this,gfn_UserRegister);
	}


	m_bRegistered = true;

	return 0;
}

int CConnectorMS2AS::OnClose(DWORD dwEvent)
{
	return CConnector::OnClose(dwEvent);
}

void CConnectorMS2AS::DispatchPacketChunk(CPacketMsg* pPacketMsg,LPVOID pThis)
{
	if(!pPacketMsg)
	{
		assert(pPacketMsg);
		return;
	}

	CConnectorMS2AS* pConnector = (CConnectorMS2AS*) pThis;

	switch(pPacketMsg->GetPacketID())
	{
	case MGMT_GM_BOOKING:
		{
			USERID		uid = 0;
			PASSPORT	passport = 0;
			SERVER_ID	srcServerID = 0;
			SERVER_ID	destServerID = 0;

			GETVALUE(uid);
			GETVALUE(passport);
			GETVALUE(srcServerID);
			GETVALUE(destServerID);

			// LS(src) ==> AS ==> MS ==> LBS(Dest)
			CPacketComposer packet(MGMT_MG_BOOKING_REQ);
			packet << uid << passport << srcServerID << destServerID;

			CServerInfo* pInfo = GetServerManager()->GetServerInfo(destServerID);
			if(pInfo)
			{
				CIOCPThread2::SendPacket_PlainText(pInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
//#ifdef _DEBUG
//				// 채널 이동 요청
//				DebugPrint("MGMT_MG_BOOKING_REQ : uid=[%d] : [%d]==>[%d]\n",uid,srcServerID,destServerID);
//#endif
			}

		}
		break;
//	case MGMT_MG_CHANNELSTATUS:
//		{
//			WORLD_ID		worldID = 0;
//			UINT32			uiSessionID = 0;
//			UINT8			numOfChannels = 0;
//			CHANNEL_INFO	channelInfos[MAX_CHANNELS];
//
//			UINT16			curUsers[MAX_CHANNELS] = {0,};		// 동접수
//			UINT16			maxUsers[MAX_CHANNELS] = {0,};		// 최대 접속 가능 인원수
//
//			GETVALUE(worldID);
//			GETVALUE(uiSessionID);
//			GETVALUE(numOfChannels);
//			numOfChannels = min(numOfChannels,MAX_CHANNELS);
//			GETDATA(channelInfos,numOfChannels*sizeof(CHANNEL_INFO));
//
//			//GETDATA(curUsers,MAX_CHANNELS*sizeof(UINT16));
//			//GETDATA(maxUsers,MAX_CHANNELS*sizeof(UINT16));
//
//			CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiSessionID);
//			if(pSessionContext)
//			{
//#ifdef _USING_SENDQUEUE_2
//				SENDPACKET_WITH_SENDQUEUE_BEGIN(WORLD_SC_CHANNELSTATUS)
//					packet << numOfChannels;
//				if(numOfChannels > 0)
//					packet.PushBack((BYTE*)channelInfos,sizeof(CHANNEL_INFO)*numOfChannels);
//				SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
//#else
//				CPacketComposer packet(WORLD_SC_CHANNELSTATUS);
//				packet << numOfChannels;
//				if(numOfChannels > 0)
//					packet.PushBack(channelInfos,sizeof(CHANNEL_INFO)*numOfChannels);
//				SENDPACKET(packet);
//#endif
//			}
//		}
//		break;
//
//		// 월드 혼잡도 요청
//	case MG_WORLDSTATUS:
//		{
//			memset(&g_usCurUsers,0,sizeof(g_usCurUsers));
//			memset(&g_usMaxUsers,0,sizeof(g_usMaxUsers));
//			memset(&g_usCurUsers_Total,0,sizeof(g_usCurUsers_Total));
//			memset(&g_usMaxUsers_Total,0,sizeof(g_usMaxUsers_Total));
//
//			GETDATA(&g_usCurUsers,sizeof(g_usCurUsers));
//			GETDATA(&g_usMaxUsers,sizeof(g_usMaxUsers));
//
//			for(int i=0;i<MAX_WORLDS;++i)
//			{
//#ifdef _DEBUG
//				//DebugPrint("[%d] MG_WORLDSTATUS : World=[%02d] : ",GetTickCount(),i+1);
//#endif	
//				for(int j=0;j<MAX_WORLDS;++j)
//				{
//#ifdef _DEBUG
//					//DebugPrint("CH_%02d=[%d/%d] ",j+1,g_usCurUsers[i][j],g_usMaxUsers[i][j]);
//#endif
//					g_usCurUsers_Total[i] += g_usCurUsers[i][j];
//					g_usMaxUsers_Total[i] += g_usMaxUsers[i][j];
//				}
//#ifdef _DEBUG
//				//DebugPrint("  :  Total=[%d/%d]\n",g_usCurUsers_Total[i],g_usMaxUsers_Total[i]);
//#endif
//			}
//		}
//
//		break;
//
//
//		// booking 요청 결과 수신 (목적지 서버에서 채널 이동 수락됨)
//	case MGMT_MG_BOOKING:
//		{
//			RESULTCODE resultCode = LT_ERROR_FAILED;
//			USERID		userID = 0;
//			PASSPORT	passport2 = 0;
//			DECLARE_VAR(TCHAR,ip,LEN_IP);
//			SERVER_PORT port = 0;
//
//			GETVALUE(resultCode);
//			GETVALUE(userID);
//			GETVALUE(passport2);
//
//			if(resultCode == LT_NO_ERROR)
//			{
//				GETDATA(ip,LEN_IP);
//				GETVALUE(port);
//			}
//
//#ifdef _DEBUG
//			DebugPrint("MGMT_MG_BOOKING : [%d] [%s:%d]\n",userID,ip,port);
//#endif		
//			ONLINE_USER_INFO* pUserInfo = GetUserManager()->FindByUserID(userID);
//			if(pUserInfo)
//			{
//#ifdef _USING_SENDQUEUE_2
//				SENDPACKET_WITH_SENDQUEUE_BEGIN(CHANNEL_SC_SELECT)
//					packet << resultCode;
//				if(resultCode == LT_NO_ERROR)
//				{
//					packet.PushBack(ip,LEN_IP);
//					packet << port;
//				}
//				SENDPACKET_WITH_SENDQUEUE_END(pUserInfo->pSessionContext);
//#else
//				CPacketComposer packet(CHANNEL_SC_SELECT);
//				packet << resultCode;
//				if(resultCode == LT_NO_ERROR)
//				{
//					packet.PushBack(ip,LEN_IP);
//					packet << port;
//				}
//				CIOCPThread2::SendPacket(pUserInfo->pSessionContext,packet.GetBuffer(),packet.GetLength());
//#endif
//			}
//		}
//		break;
//
		// AS서버에서 Mgmt서버에 USER_MG_IN 의 결과를 보냅니다.
	case USER_AM_IN:
		{
			UINT32				uiSessionIDForGS;
			UINT32				uiSessionID;
			GLOBAL_STRING_ID	uiErrorID;
			ONLINE_USER_INFO	stUser = {0,};

			GETVALUE(uiSessionIDForGS);
			GETVALUE(uiSessionID);
			GETVALUE(uiErrorID);

			if(!uiErrorID) // 성공
			{
				GETDATA(&stUser, sizeof(ONLINE_USER_INFO));

				// Mgmt에서는 월드정보를 위한 너프한 유저정보를 만듭니다.
				COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(stUser.uiUserID);
				if(pUser)
				{
					// 2007.09.16 dhpark 채널이동(게임채널,인던채널)을 위한 팀정보이므로 서버가 게임서버,인던서버가 아니고 팀원이면 팀탈퇴처리합니다.
					CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(stUser.uiServerID);
					if(pServerInfo)
					{
						if(PEERTYPE_SERVER_GS != pServerInfo->GetServerType()
							&& PEERTYPE_SERVER_IDS != pServerInfo->GetServerType()
							&& PEERTYPE_SERVER_PS != pServerInfo->GetServerType())
						{
							if(0 != pUser->GetTeamID())
							{
								CPCMain::Proc_TEAM_GM_SECEDE(NULL, pUser->GetTeamID(), pUser->GetCharID());
							}
						}
					}
					// 2007.06.22 dhpark 팀정보유지를 위해서 팀정보만 남겨서 재저장합니다.
					// 채널이동시에는 유저정보를 삭제하지 않도록 변경합니다.
					UINT32 uiTeamID = pUser->GetTeamID();
					pUser->Set(&stUser);
					pUser->SetTeamID(uiTeamID);
				}
				else
				{
					pUser = GetOnlineUserListManager()->New();
					pUser->Set(&stUser);
					if(!GetOnlineUserListManager()->Register(pUser->GetUserID(), pUser))
					{
						char szError[512] = {0,};
						sprintf(szError, "*** USER_AM_IN -- if(!GetOnlineUserListManager()->Register()) \n");
						SC_ERROR(szError);
						sprintf(szError, "    uiUserID = %u, wServerID = %d \n", stUser.uiUserID, stUser.uiServerID);
						SC_ERROR(szError);

						GetOnlineUserListManager()->Free(pUser);
					}
				}
			}

			// 게임서버에 송신
			SOCKET socket = INVALID_SOCKET;
			CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiSessionIDForGS);
			if(!pSessionContext)
			{
				char szError[512] = {0,};
				sprintf(szError, "USER_AM_IN -- if(!pSessionContext)\n");
				SC_ERROR(szError);
				sprintf(szError, "    uiSessionIDForGS = %u, uiUserID = %u \n", uiSessionIDForGS, stUser.uiUserID);
				SC_ERROR(szError);
				return;
			}
			else
			{
				socket = pSessionContext->GetSocketHandle();
				if(socket == INVALID_SOCKET || socket == 0)
				{
					char szError[512] = {0,};
					sprintf(szError, "USER_AM_IN -- if(socket == INVALID_SOCKET || socket == 0)\n");
					SC_ERROR(szError);
					sprintf(szError, "    uiSessionIDForGS = %u, uiUserID = %u \n", uiSessionIDForGS, stUser.uiUserID);
					SC_ERROR(szError);
					return;
				}
			}

			// 게임서버에 송신
			CPacketComposer packet(USER_MG_IN);
			packet << uiSessionID;
			packet << uiErrorID;
			packet.PushBack(&stUser, sizeof(ONLINE_USER_INFO));
			SENDPACKET_PLAINTEXT(packet);
		}
		break;

		// 게임서버에 이동 결과를 송신합니다. uiErrorID = 30003
	case USER_AM_MOVE:
		{
			UINT32				uiSessionIDForGS;
			UINT32				uiSessionID;
			GLOBAL_STRING_ID	uiErrorID;

			GETVALUE(uiSessionIDForGS);
			GETVALUE(uiSessionID);
			GETVALUE(uiErrorID);

			// 게임서버에 송신
			SOCKET socket = INVALID_SOCKET;
			CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiSessionIDForGS);
			if(!pSessionContext)
			{
				char szError[512] = {0,};
				sprintf(szError, "USER_AM_MOVE -- if(!pSessionContext)\n");
				SC_ERROR(szError);
				sprintf(szError, "    uiSessionIDForGS = %u \n", uiSessionIDForGS);
				SC_ERROR(szError);
				return;
			}
			else
			{
				socket = pSessionContext->GetSocketHandle();
				if(socket == INVALID_SOCKET || socket == 0)
				{
					char szError[512] = {0,};
					sprintf(szError, "USER_AM_MOVE -- if(socket == INVALID_SOCKET || socket == 0)\n");
					SC_ERROR(szError);
					sprintf(szError, "    uiSessionIDForGS = %u \n", uiSessionIDForGS);
					SC_ERROR(szError);
					return;
				}
			}

			// 게임서버에 송신
			CPacketComposer packet(USER_MG_MOVE);
			packet << uiSessionID;
			packet << uiErrorID;
			SENDPACKET_PLAINTEXT(packet);
		}
		break;

	// 로그인시 유저를 검색합니다.
	// 타입추가와 필요없는 정보들 때문에 새로 만들었습니다.
	case USER_AM_FIND:
		{
			UINT32	uiSessionIDForLS = 0;
			UINT16	wFindServerID = 0;
			ONLINE_USER_INFO	stUser = {0,};
			ONLINE_USER_INFO	stOldUser = {0,}; // 좀비로 추정되는 유저정보(변경여부를 비교하기 위한값. MOVE중이었을때를 고려함.) 

			GETVALUE(uiSessionIDForLS);
			GETVALUE(wFindServerID);
			GETDATA(&stUser, sizeof(ONLINE_USER_INFO));
			GETDATA(&stOldUser, sizeof(ONLINE_USER_INFO));

			CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(wFindServerID);
			if(pServerInfo)
			{
				CPacketComposer packet(USER_MG_FIND);
				packet << uiSessionIDForLS;
				packet.PushBack(&stUser, sizeof(ONLINE_USER_INFO));
				packet.PushBack(&stOldUser, sizeof(ONLINE_USER_INFO));
				CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
			}
			else
			{
				// 2007.03.13 dhpark 해당 게임서버가 접속되어있지 않으면 없는것으로 인정하여 통과시킵니다. 
				// 특정월드만 갑자기 점검시 해당월드에서 플에이하던 유저를 위해서 취한 조치임. 이때, Mgmt서버는 실행시켜놓아야함.
				// Mgmt서버도 종료되어있으면 AS서버가 접속중으로 처리함.

				char szError[512] = {0,};
				sprintf(szError, "USER_AM_FIND -- if(!pServerInfo) \n");
				SC_ERROR(szError);
				sprintf(szError, "    wFindServerID = %u, uiUserID = %u \n", wFindServerID, stUser.uiUserID);
				SC_ERROR(szError);

				UINT8	byValid = VALID_STATUS_NOTFOUND; // GS에 없는 걸로 초기화
				CPacketComposer packet(USER_MA_FIND);
				packet << uiSessionIDForLS;
				packet.PushBack(&stUser, sizeof(ONLINE_USER_INFO));
				packet << byValid;
				packet.PushBack(&stOldUser, sizeof(ONLINE_USER_INFO));
				pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
			}
		}
		break;

	case TOOL_AM_NOTICE:
		{
			UINT16 worldID = 0;				// 0(all)
			UINT16 serverID = 0;			// 0(all)
			UINT8 displayTime = 0;
			UINT8 optionFlags = 0;
			UINT16 uiLen = 0;
			DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);

			GETVALUE(worldID);
			GETVALUE(serverID);
			GETVALUE(displayTime);
			GETVALUE(optionFlags);
			GETVALUE(uiLen);
			uiLen = BETWEEN(0,uiLen,MAX_CHATMSG_LEN);
			if(uiLen > 0)
			{
				GETDATA(szMsg,uiLen);
			}

			CPacketComposer packet(TOOL_MG_NOTICE);
			packet << displayTime << optionFlags;
			packet << uiLen;
			if(uiLen > 0)
			{
				packet.PushBack(szMsg,uiLen);
			}
			GetServerManager()->SendBufferToServers((TCHAR*)packet.GetBuffer(),packet.GetLength(),worldID,serverID);
		}
		break;

		// 유저를 추방합니다.
	case TOOL_AM_KICKOUT:
		{
			UINT32				uiSessionIDForTS;
			UINT16				wFindServerID = 0;
			UINT32				uiSessionID;
			UINT32				uiUserID;

			GETVALUE(uiSessionIDForTS);
			GETVALUE(wFindServerID);
			GETVALUE(uiSessionID);
			GETVALUE(uiUserID);

			CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(wFindServerID);
			if(pServerInfo)
			{
				CPacketComposer packet(TOOL_MG_KICKOUT);
				packet << uiSessionIDForTS;
				packet << uiSessionID;
				packet << uiUserID;

				CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
			}
			else
			{
				char szError[512] = {0,};
				sprintf(szError, "TOOL_AM_KICKOUT -- if(!pServerInfo)\n");
				SC_ERROR(szError);
				sprintf(szError, "    uiUserID = %u, wFindServerID = %d\n", uiUserID, wFindServerID);
				SC_ERROR(szError);

				// 에러송신
				GLOBAL_STRING_ID uiErrorID = 8000005; // Game Server not found!!!
				CPacketComposer packet(TOOL_MA_KICKOUT);
				packet << uiSessionIDForTS;
				packet << uiSessionID;
				packet << uiErrorID;
				pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
			}
		}
		break;

	// 유저를 추방합니다.
	case TOOL_AM_CASHSHOP:
		{
			UINT32				uiSessionIDForTS;
			UINT32				uiSessionID;	// 세션아이디(툴클라이언트의 세션아이디)
			UINT16				worldID = 0;				// 0(all)
			UINT16				serverID = 0;			// 0(all)
			UINT8				optionFlags = 0;			// 0: 캐쉬샵닫기 1: 캐쉬샵 버전 업데이트 2: 캐쉬샵열기 3:추천상품닫기 4:추천상품 버전업데이트 5:추천상품열기

			GETVALUE(uiSessionIDForTS);
			GETVALUE(uiSessionID);
			GETVALUE(worldID);
			GETVALUE(serverID);
			GETVALUE(optionFlags);

			worldID = g_WorldID;

			CPacketComposer packet(TOOL_MG_CASHSHOP);
			packet << uiSessionIDForTS;
			packet << uiSessionID;
			packet << worldID;
			packet << serverID;
			packet << optionFlags;

			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(TOOL_AM_CASHSHOP) %d %d %d %d %d \n", uiSessionIDForTS, uiSessionID, worldID, serverID, optionFlags);
			SC_ERROR(szError);

			if(serverID )
			{
				CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(serverID);
				if(pServerInfo)
				{
					CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());

				}
				else
				{
					char szError[512] = {0,};
					sprintf(szError, "TOOL_AM_CASHSHOP -- if(!pServerInfo)\n");
					SC_ERROR(szError);
					sprintf(szError, "    wFindServerID = %d\n", serverID);
					SC_ERROR(szError);

					CPacketComposer packet(TOOL_MA_CASHSHOP);
					packet << uiSessionIDForTS;
					packet << uiSessionID;
					packet << worldID;
					packet << serverID;
					packet << optionFlags;
					packet << (GLOBAL_STRING_ID) DEFAULT_ERROR_ID;
					pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());

				}
			}
			else
			{
				GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_GS);
				GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_IDS);
				GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_PS);
			}
		}
		break;

		// 유저를 검색합니다.
	case TOOL_AM_FINDUSER:
		{
			UINT32	uiSessionIDForTS = 0;
			UINT16	wFindServerID = 0;
			UINT32	uiSessionID = 0;
			UINT32	uiUserID = 0;

			GETVALUE(uiSessionIDForTS);
			GETVALUE(wFindServerID);
			GETVALUE(uiSessionID);
			GETVALUE(uiUserID);

			CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(wFindServerID);
			if(pServerInfo)
			{
				CPacketComposer packet(TOOL_MG_FINDUSER);
				packet << uiSessionIDForTS;
				packet << uiSessionID;
				packet << uiUserID;

				CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
			}
			else
			{
				char szError[512] = {0,};
				sprintf(szError, "TOOL_AM_FINDUSER -- if(!pServerInfo)\n");
				SC_ERROR(szError);
				sprintf(szError, "    uiUserID = %u, wFindServerID = %d\n", uiUserID, wFindServerID);
				SC_ERROR(szError);

				// 에러송신
				GLOBAL_STRING_ID uiErrorID = 8000005; // Game Server not found!!!
				CPacketComposer packet(TOOL_MA_FINDUSER);
				packet << uiSessionIDForTS;
				packet << uiSessionID;
				packet << uiUserID;
				packet << uiErrorID;
				pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
			}
		}
		break;

	case FDS_AM_NOTICE:
		{
			SERVER_ID	uiServerIDForGS = 0;
			UINT32		uiOnlineMinutes = 0;		
			UINT32		uiOfflineMinutes = 0;		
			UINT32		uiUserID = 0;	
			UINT32		uiOption = 0;

			GETVALUE(uiServerIDForGS);
			GETVALUE(uiOnlineMinutes);
			GETVALUE(uiOfflineMinutes);
			GETVALUE(uiUserID);
			GETVALUE(uiOption);

			COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiUserID);
			if(pUser && pUser->GetServerID() > 0)
			{
				if(uiServerIDForGS !=  pUser->GetServerID())
				{
					ErrorLog("FDS_AM_NOTICE : uiServerIDForGS : [%d][%d]\n",uiServerIDForGS,pUser->GetServerID());
				}

				CPacketComposer packet(FDS_MG_NOTICE);
				packet << uiServerIDForGS << uiOnlineMinutes << uiOfflineMinutes << uiUserID << uiOption;

				CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pUser->GetServerID());
				if(pServerInfo)
				{
					CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());

#ifdef _DEBUG
					DebugPrint("FDS_AM_NOTICE : [%d][%d][%d][%d] [%d]\n",uiServerIDForGS,uiOnlineMinutes,uiOfflineMinutes,uiUserID,uiOption);
#endif
				}
			}
		}
		break;
	case FDS_AM_QUERYSTATE:
		{
			SERVER_ID	uiServerIDForGS = 0;
			UINT32		uiOnlineMinutes = 0;		
			UINT32		uiOfflineMinutes = 0;		
			UINT32		uiUserID = 0;	
			UINT32		uiOption = 0;

			GETVALUE(uiServerIDForGS);
			GETVALUE(uiOnlineMinutes);
			GETVALUE(uiOfflineMinutes);
			GETVALUE(uiUserID);
			GETVALUE(uiOption);

			COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiUserID);
			if(pUser && pUser->GetServerID() > 0)
			{
				if(uiServerIDForGS !=  pUser->GetServerID())
				{
					ErrorLog("FDS_AM_QUERYSTATE : uiServerIDForGS : [%d][%d]\n",uiServerIDForGS,pUser->GetServerID());
				}

				CPacketComposer packet(FDS_MG_QUERYSTATE);
				packet << uiServerIDForGS << uiOnlineMinutes << uiOfflineMinutes << uiUserID << uiOption;

				CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pUser->GetServerID());
				if(pServerInfo)
				{
					CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());

#ifdef _DEBUG
					DebugPrint("FDS_AM_QUERYSTATE : [%d][%d][%d][%d] [%d]\n",uiServerIDForGS,uiOnlineMinutes,uiOfflineMinutes,uiUserID,uiOption);
#endif
				}
			}
		}
		break;

		// 이벤트 적용명령
	case TOOL_AM_GLOBALEVENT_START:
		{
			GLOBALEVENT stGlobalEvent = {0,};

			GETDATA(&stGlobalEvent, sizeof(GLOBALEVENT));

			if(0 != stGlobalEvent.wWorldID && g_WorldID != stGlobalEvent.wWorldID)
			{
				char szError[512] = {0,};
				sprintf(szError, "TOOL_AM_GLOBALEVENT_START -- if(0 != stGlobalEvent.wWorldID && g_WorldID != stGlobalEvent.wWorldID) \n");
				SC_ERROR(szError);
				sprintf(szError, "    wWorldID = %d, g_WorldID = %d \n", stGlobalEvent.wWorldID, g_WorldID);
				SC_ERROR(szError);
				sprintf(szError, "    uiID = %u, uiLDTID = %u \n", stGlobalEvent.uiID, stGlobalEvent.uiLDTID);
				SC_ERROR(szError);
				return;
			}

			// 송신할 패킷
			CPacketComposer objPacket(TOOL_MG_GLOBALEVENT_START);
			objPacket.PushBack(&stGlobalEvent, sizeof(GLOBALEVENT));

			// 서버에 송신
			GetServerManager()->SendBufferToServers((TCHAR*)objPacket.GetBuffer(), objPacket.GetLength(), stGlobalEvent.wWorldID, stGlobalEvent.wServerID);
		}
		break;

		// 이벤트 종료명령
	case TOOL_AM_GLOBALEVENT_END:
		{
			GLOBALEVENT stGlobalEvent = {0,};

			GETDATA(&stGlobalEvent, sizeof(GLOBALEVENT));

			if(0 != stGlobalEvent.wWorldID && g_WorldID != stGlobalEvent.wWorldID)
			{
				char szError[512] = {0,};
				sprintf(szError, "TOOL_AM_GLOBALEVENT_END -- if(0 != stGlobalEvent.wWorldID && g_WorldID != stGlobalEvent.wWorldID) \n");
				SC_ERROR(szError);
				sprintf(szError, "    wWorldID = %d, g_WorldID = %d \n", stGlobalEvent.wWorldID, g_WorldID);
				SC_ERROR(szError);
				sprintf(szError, "    uiID = %u, uiLDTID = %u \n", stGlobalEvent.uiID, stGlobalEvent.uiLDTID);
				SC_ERROR(szError);
				return;
			}

			// 송신할 패킷
			CPacketComposer objPacket(TOOL_MG_GLOBALEVENT_END);
			objPacket.PushBack(&stGlobalEvent, sizeof(GLOBALEVENT));

			// 서버에 송신
			GetServerManager()->SendBufferToServers((TCHAR*)objPacket.GetBuffer(), objPacket.GetLength(), stGlobalEvent.wWorldID, stGlobalEvent.wServerID);
		}
		break;

		// 이벤트 초기화(툴서버종료시 사용. 툴서버시작시 이벤트적용명령을 함)
	case TOOL_AM_GLOBALEVENT_CLEAR:
		{
			// 송신할 패킷
			CPacketComposer objPacket(TOOL_MG_GLOBALEVENT_CLEAR);

			// 서버에 송신. 로비서버에도 패킷이 가지만 무시합니다.
			GetServerManager()->SendBufferToServers((TCHAR*)objPacket.GetBuffer(), objPacket.GetLength(), 0, 0);
		}
		break;

		// 게임서버 재시작시 적용된 이벤트리스트 응답
	case TOOL_AM_GLOBALEVENT_RESETAPPLYEVENT:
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

			// 송신할 패킷
			CPacketComposer objPacket(TOOL_MG_GLOBALEVENT_RESETAPPLYEVENT);
			objPacket.PushBack(wWorldID);
			objPacket.PushBack(wServerID);
			objPacket.PushBack(iCnt);
			for(int i=0; i<iCnt; i++)
			{
				objPacket.PushBack(&arrGlobalEvent[i], sizeof(GLOBALEVENT));
			}

			// 서버에 송신.
			GetServerManager()->SendBufferToServers((TCHAR*)objPacket.GetBuffer(), objPacket.GetLength(), wWorldID, wServerID);
		}
		break;

		// 게임서버에 실제 적용된 전역이벤트리스트를 가져옵니다.
	case TOOL_AM_GLOBALEVENT_REALLIST:
		{
			UINT32 uiSessionIDForTS = 0;			// MS에서 TS의 SessionID
			UINT32 uiSessionID = 0;					// TS에서 Client의 SessionID

			GETVALUE(uiSessionIDForTS);
			GETVALUE(uiSessionID);

			// 송신할 패킷
			CPacketComposer objPacket(TOOL_MG_GLOBALEVENT_REALLIST);
			objPacket.PushBack(uiSessionIDForTS);
			objPacket.PushBack(uiSessionID);

			// 서버에 송신.
			GetServerManager()->SendBufferToServers((TCHAR*)objPacket.GetBuffer(), objPacket.GetLength(), 0, 0);
		}
		break;

	// 적용된 이벤트 강제종료명령
	//TOOL_AM_GLOBALEVENT_DELETE_APPLY,
	// GLOBALEVENT stGlobalEvent;		// 종료할 이벤트정보
	case TOOL_AM_GLOBALEVENT_DELETE_APPLY:
		{
			GLOBALEVENT stGlobalEvent = {0,};

			GETDATA(&stGlobalEvent, sizeof(GLOBALEVENT));

			if(0 != stGlobalEvent.wWorldID && g_WorldID != stGlobalEvent.wWorldID)
			{
				char szError[512] = {0,};
				sprintf(szError, "TOOL_AM_GLOBALEVENT_DELETE_APPLY -- if(0 != stGlobalEvent.wWorldID && g_WorldID != stGlobalEvent.wWorldID) \n");
				SC_ERROR(szError);
				sprintf(szError, "    wWorldID = %d, g_WorldID = %d \n", stGlobalEvent.wWorldID, g_WorldID);
				SC_ERROR(szError);
				sprintf(szError, "    uiID = %u, uiLDTID = %u \n", stGlobalEvent.uiID, stGlobalEvent.uiLDTID);
				SC_ERROR(szError);
				return;
			}

			// 송신할 패킷
			CPacketComposer objPacket(TOOL_MG_GLOBALEVENT_DELETE_APPLY);
			objPacket.PushBack(&stGlobalEvent, sizeof(GLOBALEVENT));

			// 서버에 송신
			GetServerManager()->SendBufferToServers((TCHAR*)objPacket.GetBuffer(), objPacket.GetLength(), stGlobalEvent.wWorldID, stGlobalEvent.wServerID);
		}
		break;

	// 게임서버에 실제 적용된 이벤트 강제종료명령. 특정서버의 특정이벤트를 삭제하는 거여서 결과를 리턴하게 합니다.
	//TOOL_AM_GLOBALEVENT_DELETE_REAL,
	// UINT32 uiSessionIDForTS;			// MS에서 TS의 SessionID
	// UINT32 uiSessionID;				// TS에서 Client의 SessionID
	// GLOBALEVENT stGlobalEvent;		// 종료할 이벤트정보
	case TOOL_AM_GLOBALEVENT_DELETE_REAL:
		{
			UINT32 uiSessionIDForTS = 0;			// MS에서 TS의 SessionID
			UINT32 uiSessionID = 0;					// TS에서 Client의 SessionID
			GLOBALEVENT stGlobalEvent = {0,};

			GETVALUE(uiSessionIDForTS);
			GETVALUE(uiSessionID);
			GETDATA(&stGlobalEvent, sizeof(GLOBALEVENT));

			if(0 != stGlobalEvent.wWorldID && g_WorldID != stGlobalEvent.wWorldID)
			{
				char szError[512] = {0,};
				sprintf(szError, "TOOL_AM_GLOBALEVENT_DELETE_REAL -- if(0 != stGlobalEvent.wWorldID && g_WorldID != stGlobalEvent.wWorldID) \n");
				SC_ERROR(szError);
				sprintf(szError, "    wWorldID = %d, g_WorldID = %d \n", stGlobalEvent.wWorldID, g_WorldID);
				SC_ERROR(szError);
				sprintf(szError, "    uiID = %u, uiLDTID = %u \n", stGlobalEvent.uiID, stGlobalEvent.uiLDTID);
				SC_ERROR(szError);
				return;
			}

			// 송신할 패킷
			CPacketComposer objPacket(TOOL_MG_GLOBALEVENT_DELETE_REAL);
			objPacket.PushBack(uiSessionIDForTS);
			objPacket.PushBack(uiSessionID);
			objPacket.PushBack(&stGlobalEvent, sizeof(GLOBALEVENT));

			// 서버에 송신
			GetServerManager()->SendBufferToServers((TCHAR*)objPacket.GetBuffer(), objPacket.GetLength(), stGlobalEvent.wWorldID, stGlobalEvent.wServerID);
		}
		break;

	default:
#ifdef _DEBUG
		DebugPrint(">>>[%d][%d][%d] \n",pPacketMsg->GetLength(),pPacketMsg->GetKey(),pPacketMsg->GetPacketID());
#endif
		break;
	}
}
