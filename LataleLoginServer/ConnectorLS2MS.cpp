// ConnectorLS2MS.cpp

#include "StdAfx.h"
#include "ConnectorLS2MS.h"

#include "packetID4GM.h"
#include "CPacketComposer.h"
#include "LT_Error.h"

#include "../Common/ServerStatisticsDefines.h"
#include "ServerMainThread.h"
#include "SessionManager2.h"

#include "PacketMsg.h"
#include "IOCPThread2.h"

extern SERVER_ID g_ServerID;
extern bool gfn_CompareForFindSession(LPVOID lpArg1,LPVOID lpArg2,int iDataType);

// World 혼잡도 체크 용도
UINT16 g_usCurUsers_Total[MAX_WORLDS] = {0,};
UINT16 g_usMaxUsers_Total[MAX_WORLDS] = {0,};

UINT16 g_usCurUsers[MAX_WORLDS][MAX_CHANNELS] = {0,};		// 동접수
UINT16 g_usMaxUsers[MAX_WORLDS][MAX_CHANNELS] = {0,};		// 최대 접속 가능 인원수


CConnectorLS2MS::CConnectorLS2MS(void) : m_usServerID(0)
{
	m_usWorldID = 0;
	memset(&m_szLocalIP,0,sizeof(m_szLocalIP));
	memset(&m_szPublicIP,0,sizeof(m_szPublicIP));
	m_usPort = 0;
	m_iServerType = 0;
}

CConnectorLS2MS::~CConnectorLS2MS(void)
{
}

bool CConnectorLS2MS::Init()
{
	m_usWorldID = 0;
	m_usServerID = 0;
	memset(&m_szLocalIP,0,sizeof(m_szLocalIP));
	memset(&m_szPublicIP,0,sizeof(m_szPublicIP));
	m_usPort = 0;
	m_iServerType = PEERTYPE_SERVER_LS;

	SetDispathFunc(CConnectorLS2MS::DispatchPacketChunk);

	return CConnector::Init();
}

bool CConnectorLS2MS::Exit()
{
	CConnector::Exit();
	return true;
}

void CConnectorLS2MS::SetServerInfo(USHORT wid,USHORT sid,TCHAR* pszLocalIP,TCHAR* pszPublicIP,USHORT uiPort,int iServerType)
{
	m_usWorldID = wid;
	m_usServerID = sid;
	_tcsncpy(m_szLocalIP,pszLocalIP,LEN_IP);
	_tcsncpy(m_szPublicIP,pszPublicIP,LEN_IP);
	m_usPort = uiPort;
	m_iServerType = iServerType;
}

int CConnectorLS2MS::OnConnect(DWORD Event)
{
	if(CConnector::OnConnect(Event) <0)
		return -1;


	SERVER_INFO serverInfo = {0,};

	serverInfo.worldID = m_usWorldID;
	serverInfo.serverID = m_usServerID;
	_tcsncpy(serverInfo.localIP,m_szLocalIP,LEN_IP);
	_tcsncpy(serverInfo.publicIP,m_szPublicIP,LEN_IP);
	serverInfo.port = m_usPort;

	assert(m_iServerType == PEERTYPE_SERVER_LS); 
	_stprintf(serverInfo.name,"LS_%02d",m_usServerID);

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

	return 0;
}

int CConnectorLS2MS::OnClose(DWORD dwEvent)
{
	return CConnector::OnClose(dwEvent);
}

void CConnectorLS2MS::DispatchPacketChunk(CPacketMsg* pPacketMsg,LPVOID pThis)
{
	if(!pPacketMsg)
	{
		assert(pPacketMsg);
		return;
	}

	CConnectorLS2MS* pConnector = (CConnectorLS2MS*) pThis;

	switch(pPacketMsg->GetPacketID())
	{
		case MGMT_MG_CHANNELSTATUS:
			{
				WORLD_ID		worldID = 0;
				UINT32			uiSessionID = 0;
				UINT8			numOfChannels = 0;
				CHANNEL_INFO	channelInfos[MAX_CHANNELS];

				UINT16			curUsers[MAX_CHANNELS] = {0,};		// 동접수
				UINT16			maxUsers[MAX_CHANNELS] = {0,};		// 최대 접속 가능 인원수

				GETVALUE(worldID);
				GETVALUE(uiSessionID);
				GETVALUE(numOfChannels);
				numOfChannels = min(numOfChannels,MAX_CHANNELS);
				GETDATA(channelInfos,numOfChannels*sizeof(CHANNEL_INFO));

				//GETDATA(curUsers,MAX_CHANNELS*sizeof(UINT16));
				//GETDATA(maxUsers,MAX_CHANNELS*sizeof(UINT16));

				CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiSessionID);
				if(pSessionContext)
				{
					SENDPACKET_WITH_SENDQUEUE_BEGIN(WORLD_SC_CHANNELSTATUS)
						packet << numOfChannels;
					if(numOfChannels > 0)
						packet.PushBack((BYTE*)channelInfos,sizeof(CHANNEL_INFO)*numOfChannels);
					SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
				}
			}
			break;

			// 월드 혼잡도 요청
		case MG_WORLDSTATUS:
			{
				memset(&g_usCurUsers,0,sizeof(g_usCurUsers));
				memset(&g_usMaxUsers,0,sizeof(g_usMaxUsers));
				memset(&g_usCurUsers_Total,0,sizeof(g_usCurUsers_Total));
				memset(&g_usMaxUsers_Total,0,sizeof(g_usMaxUsers_Total));

				GETDATA(&g_usCurUsers,sizeof(g_usCurUsers));
				GETDATA(&g_usMaxUsers,sizeof(g_usMaxUsers));

				for(int i=0;i<MAX_WORLDS;++i)
				{
	#ifdef _DEBUG
					//DebugPrint("[%d] MG_WORLDSTATUS : World=[%02d] : ",GetTickCount(),i+1);
	#endif	
					for(int j=0;j<MAX_WORLDS;++j)
					{
	#ifdef _DEBUG
						//DebugPrint("CH_%02d=[%d/%d] ",j+1,g_usCurUsers[i][j],g_usMaxUsers[i][j]);
	#endif
						g_usCurUsers_Total[i] += g_usCurUsers[i][j];
						g_usMaxUsers_Total[i] += g_usMaxUsers[i][j];
					}
	#ifdef _DEBUG
					//DebugPrint("  :  Total=[%d/%d]\n",g_usCurUsers_Total[i],g_usMaxUsers_Total[i]);
	#endif
				}
			}

			break;


			// booking 요청 결과 수신 (목적지 서버에서 채널 이동 수락됨)
		case MGMT_MG_BOOKING:
			{
				RESULTCODE resultCode = LT_ERROR_FAILED;
				USERID		userID = 0;
				PASSPORT	passport2 = 0;
				DECLARE_VAR(TCHAR,ip,LEN_IP);
				SERVER_PORT port = 0;

				GETVALUE(resultCode);
				GETVALUE(userID);
				GETVALUE(passport2);

				if(resultCode == LT_NO_ERROR)
				{
					GETDATA(ip,LEN_IP);
					GETVALUE(port);
				}

#ifdef _DEBUG
				DebugPrint("MGMT_MG_BOOKING : [%d] [%s:%d]\n",userID,ip,port);
#endif		
				ONLINE_USER_INFO* pUserInfo = GetUserManager()->FindByUserID(userID);
				if(pUserInfo)
				{
					SENDPACKET_WITH_SENDQUEUE_BEGIN(CHANNEL_SC_SELECT)
						packet << resultCode;
					if(resultCode == LT_NO_ERROR)
					{
						packet.PushBack(ip,LEN_IP);
						packet << port;
					}
					SENDPACKET_WITH_SENDQUEUE_END(pUserInfo->pSessionContext);
				}
			}
			break;

		// AS서버가 LS서버에게 중복검사 결과를 송신합니다.
		case USER_AG_IN:
			{
				UINT32				uiSessionID;
				GLOBAL_STRING_ID	uiErrorID;
				ONLINE_USER_INFO	stUser = {0,};

				GETVALUE(uiSessionID);
				GETVALUE(uiErrorID);

				if(!uiErrorID) // 성공
				{
					GETDATA(&stUser, sizeof(ONLINE_USER_INFO));
				}
				
				SOCKET socket = INVALID_SOCKET;
				CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiSessionID);
				if(!pSessionContext)
				{
#ifdef _DEBUG
					DebugPrint("[%d][ERROR] GetSessionMgr2()->Find(%d) == NULL\n",GetTickCount(),uiSessionID);
#endif
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(USER_AG_IN) -- if(!pSessionContext)\n");
					SC_ERROR(szError);
					sprintf(szError, "    uiSessionID = %u\n", uiSessionID);
					SC_ERROR(szError);

					if(!uiErrorID) // 성공
					{
						// 성공이었으면 MServer에 유저정보를 삭제해야함
						CPacketComposer packet(USER_GA_OUT);
						packet << stUser.uiUserID;
						packet << stUser.uiServerID;
						packet << stUser.uiSessionID;
						pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
					}

					return;
				}
				else
				{
					socket = pSessionContext->GetSocketHandle();
					if(socket == INVALID_SOCKET || socket == 0)
					{
#ifdef _DEBUG
						DebugPrint("[%d][ERROR]::GetSocketHandle() == INVALID_SOCKET\n",GetTickCount());
#endif
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(USER_AG_IN) -- if(socket == INVALID_SOCKET || socket == 0)\n");
						SC_ERROR(szError);
						sprintf(szError, "    uiSessionID = %u\n", uiSessionID);
						SC_ERROR(szError);

						if(!uiErrorID) // 성공
						{
							// 성공이었으면 MServer에 유저정보를 삭제해야함
							CPacketComposer packet(USER_GA_OUT);
							packet << stUser.uiUserID;
							packet << stUser.uiServerID;
							packet << stUser.uiSessionID;
							pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
						}

						return;
					}
				}

				if(!uiErrorID) // 성공
				{
					ONLINE_USER_INFO* pUser = GetUserManager()->Find(uiSessionID);
					if(pUser)
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(USER_AG_IN) -- if(pUser)\n");
						SC_ERROR(szError);
						sprintf(szError, "    uiUserID = %u, uiSessionID = %u\n", stUser.uiUserID, uiSessionID);
						SC_ERROR(szError);

						// 에러 송신
						uiErrorID = DEFAULT_ERROR_USERIN;

						SENDPACKET_WITH_SENDQUEUE_BEGIN(USER_SC_IN)
							packet << uiErrorID;
						SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);

						CPacketComposer packet(USER_GA_OUT);
						// 성공이었으면 MServer에 유저정보를 삭제해야함
						packet << stUser.uiUserID;
						packet << stUser.uiServerID;
						packet << stUser.uiSessionID;
						pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());

						return;
					}

					pUser = GetUserManager()->New();
					if(!pUser)
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(USER_AG_IN) -- if(!pUser)\n");
						SC_ERROR(szError);
						sprintf(szError, "    uiUserID = %u, uiSessionID = %u\n", stUser.uiUserID, uiSessionID);
						SC_ERROR(szError);

						// 에러 송신
						uiErrorID = DEFAULT_ERROR_USERIN;

						SENDPACKET_WITH_SENDQUEUE_BEGIN(USER_SC_IN)
							packet << uiErrorID;
						SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);

						CPacketComposer packet(USER_GA_OUT);
						// 성공이었으면 MServer에 유저정보를 삭제해야함
						packet << stUser.uiUserID;
						packet << stUser.uiServerID;
						packet << stUser.uiSessionID;
						pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());

						return;
					}

					// 데이터 설정
					*pUser = stUser;

					// 유저 등록
					GetUserManager()->Register(uiSessionID, pUser);

					// 세션 상태설정
					pSessionContext->SetProcessStep(PLAYSTEP_USERIN);

					// 성공 송신
					uiErrorID = 0;

					SENDPACKET_WITH_SENDQUEUE_BEGIN(USER_SC_IN)
						packet << uiErrorID;
						packet << pUser->uiPassport;
					SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
				}
				else // 실패
				{
					// 에러 송신
					SENDPACKET_WITH_SENDQUEUE_BEGIN(USER_SC_IN)
						packet << uiErrorID;
					SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
				}
			}
			break;

		// 게임서버에 이동 결과를 송신합니다. uiErrorID = 30003
		case USER_AG_MOVE:
			{
				UINT32				uiSessionID;
				GLOBAL_STRING_ID	uiErrorID;

				GETVALUE(uiSessionID);
				GETVALUE(uiErrorID);

				SOCKET socket = INVALID_SOCKET;
				CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiSessionID);
				if(!pSessionContext)
				{
#ifdef _DEBUG
					DebugPrint("[%d][ERROR] GetSessionMgr2()->Find(%d) == NULL\n",GetTickCount(),uiSessionID);
#endif
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(USER_AG_MOVE) -- if(!pSessionContext)\n");
					SC_ERROR(szError);
					sprintf(szError, "    uiSessionID = %u\n", uiSessionID);
					SC_ERROR(szError);
					return;
				}
				else
				{
					socket = pSessionContext->GetSocketHandle();
					if(socket == INVALID_SOCKET || socket == 0)
					{
#ifdef _DEBUG
						DebugPrint("[%d][ERROR]::GetSocketHandle() == INVALID_SOCKET\n",GetTickCount());
#endif
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(USER_AG_MOVE) -- if(socket == INVALID_SOCKET || socket == 0)\n");
						SC_ERROR(szError);
						sprintf(szError, "    uiSessionID = %u\n", uiSessionID);
						SC_ERROR(szError);
						return;
					}
				}

				if(!uiErrorID) // 성공
				{
					ONLINE_USER_INFO* pUser = GetUserManager()->Find(uiSessionID);
					if(!pUser)
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(USER_AG_MOVE) -- if(!pUser)\n");
						SC_ERROR(szError);
						sprintf(szError, "    uiSessionID = %u\n", uiSessionID);
						SC_ERROR(szError);

						// 에러 송신
						uiErrorID = DEFAULT_ERROR_USERIN;
					}
					else
					{
						// 상태 설정(이동상태)
						pUser->uiStatus = USERIN_STATUS_MOVE;

						// 성공 송신
						uiErrorID = 0;
					}
				}
				SENDPACKET_WITH_SENDQUEUE_BEGIN(USER_SC_MOVE)
					packet << uiErrorID;
				SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
			}
			break;

		// 유저를 추방합니다.
		case TOOL_AG_KICKOUT:
			{
				UINT32				uiSessionIDForTS;
				UINT32				uiSessionID;
				UINT32				uiUserID;

				GETVALUE(uiSessionIDForTS);
				GETVALUE(uiSessionID);
				GETVALUE(uiUserID);

				GLOBAL_STRING_ID	uiErrorID = 0;

				ONLINE_USER_INFO* pUser = GetUserManager()->FindByUserID(uiUserID);
				if(!pUser)
				{
					// 실패 송신
					uiErrorID = 8000006; // Game User not found!!!
					CPacketComposer packet(TOOL_GA_KICKOUT);
					packet << uiSessionIDForTS;
					packet << uiSessionID;
					packet << uiErrorID;
					pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
					return;
				}

				// 세션만 삭제된 경우(고스트)에 데이터를 삭제하는 방법추가
				CSessionContext* pSessionContext = GetSessionMgr2()->Find(pUser->uiSessionID);
				if(!pSessionContext)
				{
					char szError[512] = {0,};
					sprintf(szError, "*** Ghost : DispatchPacketChunk(TOOL_AG_KICKOUT) -- if(!pSessionContext)\n");
					SC_ERROR(szError);
					sprintf(szError, "    uiSessionID = %u, uiUserID = %u\n", pUser->uiSessionID, pUser->uiUserID);
					SC_ERROR(szError);

					CPacketComposer packet(WORLD_SS_LEAVE);
					packet << pUser->uiUserID;
					packet << pUser->uiSessionID;
					if(!GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength()))
					{
						// error 
					}
				}
				else
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(TOOL_AG_KICKOUT) -- if(pSessionContext)\n");
					SC_ERROR(szError);
					sprintf(szError, "    uiSessionID = %u, uiUserID = %u\n", pUser->uiSessionID, pUser->uiUserID);
					SC_ERROR(szError);

					GetSessionMgr2()->Kickout(pSessionContext);
				}

				// 성공 송신
				uiErrorID = 0;
				CPacketComposer packet(TOOL_GA_KICKOUT);
				packet << uiSessionIDForTS;
				packet << uiSessionID;
				packet << uiErrorID;
				pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
			}
			break;

		// 유저를 검색합니다.
		case TOOL_AG_FINDUSER:
			{
				UINT32	uiSessionIDForTS = 0;
				UINT32	uiSessionID = 0;
				UINT32	uiUserID = 0;

				GETVALUE(uiSessionIDForTS);
				GETVALUE(uiSessionID);
				GETVALUE(uiUserID);

				UINT8	byValid = VALID_STATUS_NOTFOUND; // GS에 없는 걸로 초기화
				UINT32	uiPCSessionID = 0;
				ONLINE_USER_INFO* pUser = GetUserManager()->FindByUserID(uiUserID);
				if(pUser) // MS에도 있고 GS에도 있는 경우
				{
					byValid = VALID_STATUS_PC;
					uiPCSessionID = pUser->uiSessionID;
					CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiPCSessionID);
					if(pSessionContext) byValid = VALID_STATUS_GOOD;
				}

				// 결과 송신
				CPacketComposer packet(TOOL_GA_FINDUSER);
				packet << uiSessionIDForTS;
				packet << uiSessionID;
				packet << uiUserID;
				packet << byValid;
				packet << uiPCSessionID;
				pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
			}
			break;

		// 로그인시 유저를 검색합니다.
		// 타입추가와 필요없는 정보들 때문에 새로 만들었습니다.
		case USER_AG_FIND:
			{
				UINT32	uiSessionIDForLS = 0;
				ONLINE_USER_INFO	stUser = {0,};
				ONLINE_USER_INFO	stOldUser = {0,}; // 좀비로 추정되는 유저정보(변경여부를 비교하기 위한값. MOVE중이었을때를 고려함.) 

				GETVALUE(uiSessionIDForLS);
				GETDATA(&stUser, sizeof(ONLINE_USER_INFO));
				GETDATA(&stOldUser, sizeof(ONLINE_USER_INFO));

				UINT8	byValid = VALID_STATUS_NOTFOUND; // GS에 없는 걸로 초기화
				UINT32	uiPCSessionID = 0;
				ONLINE_USER_INFO* pUser = GetUserManager()->FindByUserID(stUser.uiUserID);
				if(pUser) // MS에도 있고 GS에도 있는 경우
				{
					byValid = VALID_STATUS_PC;
					uiPCSessionID = pUser->uiSessionID;
					CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiPCSessionID);
					if(pSessionContext) byValid = VALID_STATUS_GOOD;
				}

				// 결과 송신
				CPacketComposer packet(USER_GA_FIND);
				packet << uiSessionIDForLS;
				packet.PushBack(&stUser, sizeof(ONLINE_USER_INFO));
				packet << byValid;
				packet.PushBack(&stOldUser, sizeof(ONLINE_USER_INFO));
				pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
			}
			break;

		case MG_REGISTER_SERVER:		// GM_REGISTER_SERVER의 응답 패킷
			{
				RESULTCODE resultCode = LT_NO_ERROR;
				GETVALUE(resultCode);

				if(resultCode == LT_NO_ERROR)
				{
#ifdef _DEBUG
					DebugPrint(">>> MG_CONNECT(%d) : ConnectLS2MS() success!!!\n",resultCode);
#endif
					// MgmtServer에 접속한뒤 바로 유저리스트정보를 송신합니다.
					STL_UserList stlUserList;
					GetUserManager()->GetUserList(stlUserList);

					int iCount = 0;
					ONLINE_USER_INFO arrUser[USER_MAX_PERPACKET];
					for(STL_UserList_i it = stlUserList.begin(); it != stlUserList.end(); ++it)
					{
						arrUser[iCount++] = (*it);
						if(USER_MAX_PERPACKET <= iCount)
						{
							// 패킷당 최대수가 되었을때 송신
							CPacketComposer packet(USER_GA_REGISTER);
							packet << iCount;
							for(int i=0; i<iCount; i++)
							{
								packet.PushBack(&arrUser[i], sizeof(ONLINE_USER_INFO));
							}
							pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
							iCount = 0;
						}
					}

					// 남은 데이터를 송신
					if(0 < iCount)
					{
						CPacketComposer packet(USER_GA_REGISTER);
						packet << iCount;
						for(int i=0; i<iCount; i++)
						{
							packet.PushBack(&arrUser[i], sizeof(ONLINE_USER_INFO));
						}
						pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
					}	
				}
				else
				{
#ifdef _DEBUG
					DebugPrint(">>> MG_CONNECT(%d) : ConnectLS2MS() failed!!!\n",resultCode);
#endif
				}
			}
			break;
		case TOOL_AG_NOTICE:
			{
				UINT8 displayTime = 0;
				UINT8 optionFlags = 0;
				UINT16 uiLen = 0;
				DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);

				GETVALUE(displayTime);
				GETVALUE(optionFlags);
				GETVALUE(uiLen);
				uiLen = BETWEEN(0,uiLen,MAX_CHATMSG_LEN);
				if(uiLen > 0)
				{
					GETDATA(szMsg,uiLen);
				}

				RESULTCODE		resultCode = LT_NO_ERROR;
				CPacketComposer packet(MSG_SC_NOTICE);
				if(resultCode == LT_NO_ERROR && uiLen > 0)
				{
					packet << resultCode << displayTime << optionFlags << uiLen;
					{
						packet.PushBack(szMsg,uiLen);
						GetSessionMgr2()->BroadcastPacket((TCHAR*)packet.GetBuffer(),packet.GetLength());
					}
				}
			}
			break;

		default:
#ifdef _DEBUG
			DebugPrint(">>>[%d][%d][%d] \n",pPacketMsg->GetLength(),pPacketMsg->GetKey(),pPacketMsg->GetPacketID());
#endif
			break;
	}

	//g_Connector.ResetBufferLength();

}
