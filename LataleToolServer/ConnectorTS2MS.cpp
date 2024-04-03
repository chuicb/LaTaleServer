// ConnectorTS2MS.cpp

#include "StdAfx.h"
#include "ConnectorTS2MS.h"

#include "../Common/ServerStatisticsDefines.h"
#include "ServerMainThread.h"
#include "SessionManager2.h"
#include "GlobalEventManager.h"
#include "PCMain.h"

extern SERVER_ID g_ServerID;

CConnectorTS2MS::CConnectorTS2MS(void) : m_usServerID(0)
{
	m_usWorldID = 0;
	memset(&m_szLocalIP,0,sizeof(m_szLocalIP));
	memset(&m_szPublicIP,0,sizeof(m_szPublicIP));
	m_usPort = 0;
	m_iServerType = 0;
}

CConnectorTS2MS::~CConnectorTS2MS(void)
{
}

bool CConnectorTS2MS::Init()
{
	m_usWorldID = 0;
	m_usServerID = 0;
	memset(&m_szLocalIP,0,sizeof(m_szLocalIP));
	memset(&m_szPublicIP,0,sizeof(m_szPublicIP));
	m_usPort = 0;
	m_iServerType = PEERTYPE_SERVER_TS;

	SetDispathFunc(CConnectorTS2MS::DispatchPacketChunk);

	return CConnector::Init();
}

bool CConnectorTS2MS::Exit()
{
	CConnector::Exit();
	return true;
}

void CConnectorTS2MS::SetServerInfo(USHORT wid,USHORT sid,TCHAR* pszLocalIP,TCHAR* pszPublicIP,USHORT uiPort,int iServerType)
{
	m_usWorldID = wid;
	m_usServerID = sid;
	_tcsncpy(m_szLocalIP,pszLocalIP,LEN_IP);
	_tcsncpy(m_szPublicIP,pszPublicIP,LEN_IP);
	m_usPort = uiPort;
	m_iServerType = iServerType;
}

int CConnectorTS2MS::OnConnect(DWORD Event)
{
	if(CConnector::OnConnect(Event) <0)
		return -1;


	SERVER_INFO serverInfo = {0,};

	serverInfo.worldID = m_usWorldID;
	serverInfo.serverID = m_usServerID;
	_tcsncpy(serverInfo.localIP,m_szLocalIP,LEN_IP);
	_tcsncpy(serverInfo.publicIP,m_szPublicIP,LEN_IP);
	serverInfo.port = m_usPort;

	assert(m_iServerType == PEERTYPE_SERVER_TS); 
	_stprintf(serverInfo.name,"TS_%02d",m_usServerID);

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

int CConnectorTS2MS::OnClose(DWORD dwEvent)
{
	return CConnector::OnClose(dwEvent);
}

void CConnectorTS2MS::DispatchPacketChunk(CPacketMsg* pPacketMsg,LPVOID pThis)
{
	if(!pPacketMsg)
	{
		assert(pPacketMsg);
		return;
	}

	CConnectorTS2MS* pConnector = (CConnectorTS2MS*)pThis;

	CPacketMsg msg = *pPacketMsg;

	switch(msg.GetPacketID())
	{
		case MG_REGISTER_SERVER:		// GM_REGISTER_SERVER의 응답 패킷
		{
			RESULTCODE resultCode = LT_NO_ERROR;
			GETVALUE(resultCode);

			if(resultCode == LT_NO_ERROR)
			{
				DebugPrint(">>> MG_CONNECT(%d) : ConnectTS2MS() success!!!\n",resultCode);
			}
			else
			{
				DebugPrint(">>> MG_CONNECT(%d) : ConnectTS2MS() failed!!!\n",resultCode);
			}
		}
		break;

		case TOOL_AT_KICKOUT:			// 유저추방 결과
		{
			UINT32				uiSessionID;	// 세션아이디(툴클라이언트의 세션아이디)
			GLOBAL_STRING_ID	uiErrorID;		// 에러코드

			GETVALUE(uiSessionID);
			GETVALUE(uiErrorID);

			SOCKET socket = INVALID_SOCKET;
			CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiSessionID);
			if(!pSessionContext)
			{
				DebugPrint("[%d][ERROR] GetSessionMgr2()->Find(%d) == NULL\n",GetTickCount(),uiSessionID);

				char szError[512] = {0,};
				sprintf(szError, "DispatchPacketChunk(TOOL_AT_KICKOUT) -- if(!pSessionContext)\n");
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
					DebugPrint("[%d][ERROR]::GetSocketHandle() == INVALID_SOCKET\n",GetTickCount());

					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(TOOL_AT_KICKOUT) -- if(socket == INVALID_SOCKET || socket == 0)\n");
					SC_ERROR(szError);
					sprintf(szError, "    uiSessionID = %u\n", uiSessionID);
					SC_ERROR(szError);

					return;
				}
			}

			// 송신
			CPacketComposer packet(TOOL_SC_KICKOUT);
			packet << uiErrorID;
			SENDPACKET_PLAINTEXT(packet);
		}
		break;

		case TOOL_AT_FINDUSER:			// 유저검색 결과
		{
			UINT32				uiSessionID;	// 세션아이디(툴클라이언트의 세션아이디)
			GLOBAL_STRING_ID	uiErrorID;		// 에러코드
			UINT16 usServerID = 0;				// 서버아이디(플레이중인 서버위치)
			UINT8 byStatus = 0;					// 유저상태(IN, MOVE(이동시작), OUT(이동을위해서종료))
			UINT8 byValid = 0;					// 게임서버에 실제로 존재여부(0:X, 1:존재)
			char szCharName[LEN_NAME+1] = {0,};	// 채널서버에서 플레이중일때 선택된 캐릭터명

			GETVALUE(uiSessionID);
			GETVALUE(uiErrorID);
			if(0 == uiErrorID) // 성공일때만
			{
				GETVALUE(usServerID);
				GETVALUE(byStatus);
				GETVALUE(byValid);
				GETDATA(szCharName, LEN_NAME+1);
			}

			SOCKET socket = INVALID_SOCKET;
			CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiSessionID);
			if(!pSessionContext)
			{
				DebugPrint("[%d][ERROR] GetSessionMgr2()->Find(%d) == NULL\n",GetTickCount(),uiSessionID);

				char szError[512] = {0,};
				sprintf(szError, "DispatchPacketChunk(TOOL_AT_FINDUSER) -- if(!pSessionContext)\n");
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
					DebugPrint("[%d][ERROR]::GetSocketHandle() == INVALID_SOCKET\n",GetTickCount());

					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(TOOL_AT_FINDUSER) -- if(socket == INVALID_SOCKET || socket == 0)\n");
					SC_ERROR(szError);
					sprintf(szError, "    uiSessionID = %u\n", uiSessionID);
					SC_ERROR(szError);

					return;
				}
			}

			// 송신
			CPacketComposer packet(TOOL_SC_FINDUSER);
			packet << uiErrorID;
			if(0 == uiErrorID) // 성공일때만
			{
				packet << usServerID;
				packet << byStatus;
				packet << byValid;
				packet.PushBack(szCharName, LEN_NAME+1);
			}
			SENDPACKET_PLAINTEXT(packet);
		}
		break;

		case TOOL_AT_CASHSHOP:			// 유저추방 결과
		{
			UINT32				uiSessionID;	// 세션아이디(툴클라이언트의 세션아이디)
			UINT16				worldID = 0;				// 0(all)
			UINT16				serverID = 0;			// 0(all)
			UINT8				optionFlags = 0;			// 0: 캐쉬샵닫기 1: 캐쉬샵 버전 업데이트 2: 캐쉬샵열기 3:추천상품닫기 4:추천상품 버전업데이트 5:추천상품열기
			GLOBAL_STRING_ID	uiErrorID = 0;		// 에러코드

			GETVALUE(uiSessionID);
			GETVALUE(worldID);
			GETVALUE(serverID);
			GETVALUE(optionFlags);
			GETVALUE(uiErrorID);

			// 로그(현재는 파일에만)
			Log_Tool("[TOOL_SC_CASHSHOP] %d: %d, %d, %d\n", uiErrorID, worldID, serverID,  optionFlags);

			SOCKET socket = INVALID_SOCKET;
			CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiSessionID);
			if(!pSessionContext)
			{
				DebugPrint("[%d][ERROR] GetSessionMgr2()->Find(%d) == NULL\n",GetTickCount(),uiSessionID);

				char szError[512] = {0,};
				sprintf(szError, "DispatchPacketChunk(TOOL_AT_CASHSHOP) -- if(!pSessionContext)\n");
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
					DebugPrint("[%d][ERROR]::GetSocketHandle() == INVALID_SOCKET\n",GetTickCount());

					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(TOOL_AT_CASHSHOP) -- if(socket == INVALID_SOCKET || socket == 0)\n");
					SC_ERROR(szError);
					sprintf(szError, "    uiSessionID = %u\n", uiSessionID);
					SC_ERROR(szError);

					return;
				}
			}

			UINT8 iResult = 1;
			if(uiErrorID != 0) iResult = 0;

			CPacketComposer packet(TOOL_SC_CASHSHOP);
			packet << worldID;
			packet << serverID;
			packet << optionFlags;
			packet << iResult; 
			SENDPACKET_PLAINTEXT(packet);
		}
		break;

		// 게임서버 재시작시 적용된 이벤트리스트 요청
		//TOOL_AT_GLOBALEVENT_RESETAPPLYEVENT,
		// UINT16 wWorldID;
		// UINT16 wServerID;
		case TOOL_AT_GLOBALEVENT_RESETAPPLYEVENT:
		{
			UINT16				wWorldID = 0;
			UINT16				wServerID = 0;

			GETVALUE(wWorldID);
			GETVALUE(wServerID);

			// 로그(현재는 파일에만)
			Log_Tool("[TOOL_AT_GLOBALEVENT_RESETAPPLYEVENT] wWorldID = %d, wServerID = %d \n", wWorldID, wServerID);

			INT32 iCnt = 0, iTotalCnt = 0;
			GLOBALEVENT arrGlobalEvent[MAX_GLOBALEVENT_PERPACKET] = {0,}, stGlobalEvent = {0,};

			STL_GlobalEventList* pSTL = GetGlobalEventMgr()->GetSTL_ApplyEventList();
			if(!pSTL) return;

			for(STL_GlobalEventList_i it = pSTL->begin(); it != pSTL->end(); ++it)
			{
				stGlobalEvent = (*it).second;

				// 월드 검사
				if(0 != stGlobalEvent.wWorldID && stGlobalEvent.wWorldID != wWorldID) continue;

				// 서버 검사
				if(0 != stGlobalEvent.wServerID && stGlobalEvent.wServerID != wServerID) continue;

				iTotalCnt++;
				arrGlobalEvent[iCnt++] = stGlobalEvent;
				if(MAX_GLOBALEVENT_PERPACKET <= iCnt)
				{
					CPacketComposer objPacket(TOOL_TA_GLOBALEVENT_RESETAPPLYEVENT);
					objPacket << wWorldID;
					objPacket << wServerID;
					objPacket << iCnt;
					for(int i=0; i<iCnt; i++)
					{
						objPacket.PushBack(&arrGlobalEvent[i], sizeof(GLOBALEVENT));
					}
					pConnector->SendBufferEx(objPacket.GetBuffer(), objPacket.GetLength());
					iCnt = 0;
				}
			}

			// 아무것도 없어도 패킷은 보내야합니다.
			if(0 < iCnt || 0 == iTotalCnt)
			{
				CPacketComposer objPacket(TOOL_TA_GLOBALEVENT_RESETAPPLYEVENT);
				objPacket << wWorldID;
				objPacket << wServerID;
				objPacket << iCnt;
				for(int i=0; i<iCnt; i++)
				{
					objPacket.PushBack(&arrGlobalEvent[i], sizeof(GLOBALEVENT));
				}
				pConnector->SendBufferEx(objPacket.GetBuffer(), objPacket.GetLength());
			}
		}
		break;

		// 게임서버에 실제 적용된 전역이벤트리스트를 가져옵니다.
		//TOOL_AT_GLOBALEVENT_REALLIST,
		// UINT32 uiSessionID;				// TS에서 Client의 SessionID
		// UINT16 wWorldID;
		// UINT16 wServerID;
		// INT32 iCnt;
		// GLOBALEVENT stGlobalEvent;
		// ...
		case TOOL_AT_GLOBALEVENT_REALLIST:
		{
			UINT32				uiSessionID = 0;
			UINT16				wWorldID = 0;
			UINT16				wServerID = 0;
			INT32				iCnt = 0;
			GLOBALEVENT			arrGlobalEvent[MAX_GLOBALEVENT_PERPACKET] = {0,};

			GETVALUE(uiSessionID);
			GETVALUE(wWorldID);
			GETVALUE(wServerID);
			GETVALUE(iCnt);
			for(int i=0; i<iCnt; i++)
			{
				GETDATA(&arrGlobalEvent[i], sizeof(GLOBALEVENT));
			}

			SOCKET socket = INVALID_SOCKET;
			CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiSessionID);
			if(!pSessionContext)
			{
				DebugPrint("[%d][ERROR] GetSessionMgr2()->Find(%d) == NULL\n",GetTickCount(),uiSessionID);

				char szError[512] = {0,};
				sprintf(szError, "DispatchPacketChunk(TOOL_AT_GLOBALEVENT_REALLIST) -- if(!pSessionContext)\n");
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
					DebugPrint("[%d][ERROR]::GetSocketHandle() == INVALID_SOCKET\n",GetTickCount());

					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(TOOL_AT_GLOBALEVENT_REALLIST) -- if(socket == INVALID_SOCKET || socket == 0)\n");
					SC_ERROR(szError);
					sprintf(szError, "    uiSessionID = %u\n", uiSessionID);
					SC_ERROR(szError);

					return;
				}
			}

			// 로그(현재는 파일에만)
			Log_Tool("[TOOL_AT_GLOBALEVENT_REALLIST] wWorldID = %d, wServerID = %d, iCnt = %d \n", wWorldID, wServerID, iCnt);

			CPCMain::SendPacket_TOOL_SC_GLOBALEVENT_REALLIST(pSessionContext, wWorldID, wServerID, iCnt, arrGlobalEvent);
		}
		break;

		// 게임서버에 실제 적용된 이벤트 강제종료명령. 특정서버의 특정이벤트를 삭제하는 거여서 결과를 리턴하게 합니다.
		//TOOL_AT_GLOBALEVENT_DELETE_REAL,
		// UINT32 uiSessionID;				// TS에서 Client의 SessionID
		// GLOBAL_STRING_ID	uiErrorID;		// 에러코드
		// GLOBALEVENT stGlobalEvent;
		case TOOL_AT_GLOBALEVENT_DELETE_REAL:
		{
			UINT32				uiSessionID = 0;
			GLOBAL_STRING_ID	uiErrorID = 0;
			GLOBALEVENT			stGlobalEvent = {0,};

			GETVALUE(uiSessionID);
			GETVALUE(uiErrorID);
			GETDATA(&stGlobalEvent, sizeof(GLOBALEVENT));

			SOCKET socket = INVALID_SOCKET;
			CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiSessionID);
			if(!pSessionContext)
			{
				DebugPrint("[%d][ERROR] GetSessionMgr2()->Find(%d) == NULL\n",GetTickCount(),uiSessionID);

				char szError[512] = {0,};
				sprintf(szError, "DispatchPacketChunk(TOOL_AT_GLOBALEVENT_DELETE_REAL) -- if(!pSessionContext)\n");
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
					DebugPrint("[%d][ERROR]::GetSocketHandle() == INVALID_SOCKET\n",GetTickCount());

					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(TOOL_AT_GLOBALEVENT_DELETE_REAL) -- if(socket == INVALID_SOCKET || socket == 0)\n");
					SC_ERROR(szError);
					sprintf(szError, "    uiSessionID = %u\n", uiSessionID);
					SC_ERROR(szError);

					return;
				}
			}

			// 로그(현재는 파일에만)
			TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
			u_short usPort = 0;
			GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
			Log_Tool("[TOOL_AT_GLOBALEVENT_DELETE_REAL]{%s}[%u] : %u, %u, %u, %d, %d, %d, %s, %04d-%02d-%02d %02d:%02d, %04d-%02d-%02d %02d:%02d, %u, %u, %u, %u, %u, %u, %u \n", szIPAddress, pSessionContext->GetUserID(), 
				uiErrorID,
				stGlobalEvent.uiID,
				stGlobalEvent.uiLDTID,
				stGlobalEvent.wWorldID,
				stGlobalEvent.wServerID,
				stGlobalEvent.byCommanderType,
				stGlobalEvent.szCommander,
				stGlobalEvent.stStartTime.wYear,
				stGlobalEvent.stStartTime.wMonth,
				stGlobalEvent.stStartTime.wDay,
				stGlobalEvent.stStartTime.wHour,
				stGlobalEvent.stStartTime.wMinute,
				stGlobalEvent.stEndTime.wYear,
				stGlobalEvent.stEndTime.wMonth,
				stGlobalEvent.stEndTime.wDay,
				stGlobalEvent.stEndTime.wHour,
				stGlobalEvent.stEndTime.wMinute,
				stGlobalEvent.uiExpRate,
				stGlobalEvent.uiItemDropRate,
				stGlobalEvent.uiElyRate,
				stGlobalEvent.uiItemRareRate,
				stGlobalEvent.uiPortalID,
				stGlobalEvent.uiMaxUseCnt,
				stGlobalEvent.uiNPCID);

			CPCMain::SendPacket_TOOL_SC_GLOBALEVENT_DELETE_REAL(pSessionContext, uiErrorID, &stGlobalEvent);
		}
		break;
		
	default:
		DebugPrint(">>>[%d][%d][%d] \n",msg.GetLength(),msg.GetKey(),msg.GetPacketID());
		break;
	}
}
