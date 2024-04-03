// ConnectorGS2MS.cpp

#include "StdAfx.h"
#include "ConnectorGS2MS.h"

#include "../Common/ServerStatisticsDefines.h"

//#include "WaitingListManager.h"		// ¼öÁ¤ ÇÊ¿ä
#include <time.h>
#include "PC.h"
#include "PCManager.h"

#include "pcMain.h"

#include "PacketMsg.h"

#include "../LataleGameLogic/GuildInfoList.h"
#include "../LataleGameLogic/IndunInfoList.h"
#include "../LataleGameLogic/IndunManager.h"
#include "../LataleGameLogic/CropInfoList.h"
#include "../LataleGameLogic/BoosterInfoList.h"
#include "../LataleGameLogic/TeamManager.h"
#include "../LataleGameLogic/PVPIndunManager.h"
#include "../LataleGameLogic/GlobalEventApplyManager.h"
#include "../LataleGameLogic/gamblemanagerch.h"
#include "../LataleGameLogic/WeddingManagerCH.h"
#include ".\petshopmanager.h"
#include "./pet.h"
#include "./petmanager.h"
#include ".\petshop.h"
#include ".\petshopmanager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern RESULTCODE CheckVacancy();
extern WORLD_ID g_WorldID;
extern SERVER_ID g_ServerID;
extern float g_fFPS_Tm;
extern float g_fFPS_Tdb;

extern string g_sServerName;
extern int g_iServerType;
extern int g_iOSPCashShopMode;
extern DWORD g_dwMaxClientCounts;

////////////////////////////////////////////////////////////////////////////////
// CALLBACK

// return value : foreach continue ¿©ºÎ °áÁ¤
bool g_fnFriendRegister(CPC* pPC,LPVOID pData)
{
	CConnectorGS2MS* pConnector = (CConnectorGS2MS*)pData;
	if(!pConnector)
	{
		return false;
	}

	// Ä£±¸ ¸ñ·ÏÀ» MS¿¡ µî·Ï
	//{
		UINT8		nCount = 0;
		UINT32		uiFriendCharID[MAX_FRIEND_LIST] = {0,};

		CFriendList& listFriend = pPC->GetFriendList();
		if(!listFriend.IsDBLoaded()) 
		{
			return true;
		}

		nCount = listFriend.GetCount();
		if (nCount == 0)
		{
			return true;
		}

		vector<UINT32> vFriendList;
		vFriendList.reserve(MAX_FRIEND_LIST);
		listFriend.GetList_CharID(vFriendList);

		for(int i=0;i<nCount;++i)
		{
			uiFriendCharID[i] = vFriendList[i];
		}

		if(nCount > 0)
		{
			CPacketComposer packet(NOTI_GM_FRIEND_REGISTER_LIST);
			packet << pPC->GetCharID();
			packet << nCount;
			packet.PushBack(uiFriendCharID,sizeof(UINT32)*nCount);
			pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
		}
	//}

	return true;
}

////////////////////////////////////////////////////////////////////////////////
// members

CConnectorGS2MS::CConnectorGS2MS(void) : m_usServerID(0)
{
	m_usWorldID = 0;
	memset(&m_szLocalIP,0,sizeof(m_szLocalIP));
	memset(&m_szPublicIP,0,sizeof(m_szPublicIP));
	m_usPort = 0;
	m_iServerType = 0;
}

CConnectorGS2MS::~CConnectorGS2MS(void)
{
}

bool CConnectorGS2MS::Init()
{
	m_usWorldID = 0;
	m_usServerID = 0;
	memset(&m_szLocalIP,0,sizeof(m_szLocalIP));
	memset(&m_szPublicIP,0,sizeof(m_szPublicIP));
	m_usPort = 0;

	m_iServerType = g_iServerType;

	SetDispathFunc(CConnectorGS2MS::DispatchPacketChunk);

	return CConnector::Init();
}

bool CConnectorGS2MS::Exit()
{
	CConnector::Exit();
	return true;
}

void CConnectorGS2MS::SetServerInfo(USHORT wid,USHORT sid,TCHAR* pszLocalIP,TCHAR* pszPublicIP,USHORT uiPort,int iServerType)
{
	m_usWorldID = wid;
	m_usServerID = sid;
	_tcsncpy(m_szLocalIP,pszLocalIP,LEN_IP);
	_tcsncpy(m_szPublicIP,pszPublicIP,LEN_IP);
	m_usPort = uiPort;
	m_iServerType = iServerType;
}

int CConnectorGS2MS::OnConnect(DWORD Event)
{
	if(CConnector::OnConnect(Event) <0)
		return -1;


	SERVER_INFO serverInfo = {0,};

	serverInfo.worldID = m_usWorldID;
	serverInfo.serverID = m_usServerID;
	_tcsncpy(serverInfo.localIP,m_szLocalIP,LEN_IP);
	_tcsncpy(serverInfo.publicIP,m_szPublicIP,LEN_IP);
	serverInfo.port = m_usPort;

	_tcsncpy(serverInfo.name,g_sServerName.c_str(),LEN_SERVERNAME-1);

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

int CConnectorGS2MS::OnClose(DWORD dwEvent)
{
	return CConnector::OnClose(dwEvent);
}

void CConnectorGS2MS::DispatchPacketChunk(CPacketMsg* pPacketMsg,LPVOID pThis)
{
	if(!pPacketMsg)
	{
		assert(pPacketMsg);
		return;
	}

	CConnectorGS2MS* pConnector = (CConnectorGS2MS*) pThis;

	CPacketMsg msg = *pPacketMsg;
	TCHAR* pBuffer = (TCHAR*)msg.GetReadPoint();

	switch(msg.GetPacketID())
	{
		// °ÔÀÓ¼­¹ö(·Î±×ÀÎ,·Îºñ,°ÔÀÓ)¿¡ Áßº¹°Ë»ç °á°ú¸¦ ¼Û½ÅÇÕ´Ï´Ù. uiErrorID = 30003
		case USER_MG_IN:
		{
			UINT32				uiSessionID = 0;
			GLOBAL_STRING_ID	uiErrorID = 0;
			ONLINE_USER_INFO	stUser = {0,};

			GETVALUE(uiSessionID);
			GETVALUE(uiErrorID);

			if(!uiErrorID) // ¼º°ø
			{
				GETDATA(&stUser, sizeof(ONLINE_USER_INFO));
			}

			SOCKET socket = INVALID_SOCKET;
			CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiSessionID);
			if(!pSessionContext)
			{
				DebugPrint("[%d][ERROR] GetSessionMgr()->Find(%d) == NULL\n",GetTickCount(),uiSessionID);

				char szError[512] = {0,};
				sprintf(szError, "DispatchPacketChunk(USER_MG_IN) -- if(!pSessionContext)\n");
				SC_ERROR(szError);
				sprintf(szError, "    uiSessionID = %u\n", uiSessionID);
				SC_ERROR(szError);

				if(!uiErrorID) // ¼º°ø
				{
					// ¼º°øÀÌ¾úÀ¸¸é MServer¿¡ À¯ÀúÁ¤º¸¸¦ »èÁ¦ÇØ¾ßÇÔ
					CPacketComposer packet(USER_GM_OUT);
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
					DebugPrint("[%d][ERROR]::GetSocketHandle() == INVALID_SOCKET\n",GetTickCount());

					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(USER_MG_IN) -- if(socket == INVALID_SOCKET || socket == 0)\n");
					SC_ERROR(szError);
					sprintf(szError, "    uiSessionID = %u\n", uiSessionID);
					SC_ERROR(szError);

					if(!uiErrorID) // ¼º°ø
					{
						// ¼º°øÀÌ¾úÀ¸¸é MServer¿¡ À¯ÀúÁ¤º¸¸¦ »èÁ¦ÇØ¾ßÇÔ
						CPacketComposer packet(USER_GM_OUT);
						packet << stUser.uiUserID;
						packet << stUser.uiServerID;
						packet << stUser.uiSessionID;
						pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
					}
					return;
				}
			}

			if(!uiErrorID) // ¼º°ø
			{
				// uiUserID °Ë»ç
				CPC* pPC = GetPCMgr()->FindByUserID(stUser.uiUserID);
				if(pPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(USER_MG_IN) -- if(pPC)\n");
					SC_ERROR(szError);
					sprintf(szError, "    uiUserID = %u, uiSessionID = %u\n", stUser.uiUserID, uiSessionID);
					SC_ERROR(szError);

					// ¿¡·¯ ¼Û½Å
					GLOBAL_STRING_ID uiErrorID = DEFAULT_ERROR_USERIN;
					CPacketComposer packet(USER_SC_IN);
					packet << uiErrorID;
					SENDPACKET_GS(packet.GetBuffer(),packet.GetLength());

					// ¼º°øÀÌ¾úÀ¸¸é MServer¿¡ À¯ÀúÁ¤º¸¸¦ »èÁ¦ÇØ¾ßÇÔ
					packet.Init(USER_GM_OUT);
					packet << stUser.uiUserID;
					packet << stUser.uiServerID;
					packet << stUser.uiSessionID;
					pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
					return;
				}

				// PCÁ¤º¸¸¦ »ý¼ºÇÕ´Ï´Ù.
				pPC = GetPCMgr()->New();
				CLTAutoPtr<CPC> apPC(pPC);
				if(!pPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(USER_MG_IN) -- if(!pPC)\n");
					SC_ERROR(szError);
					sprintf(szError, "    uiUserID = %u, uiSessionID = %u\n", stUser.uiUserID, uiSessionID);
					SC_ERROR(szError);

					// ¿¡·¯ ¼Û½Å
					GLOBAL_STRING_ID uiErrorID = DEFAULT_ERROR_USERIN;
					CPacketComposer packet(USER_SC_IN);
					packet << uiErrorID;
					SENDPACKET_GS(packet.GetBuffer(),packet.GetLength());

					// ¼º°øÀÌ¾úÀ¸¸é MServer¿¡ À¯ÀúÁ¤º¸¸¦ »èÁ¦ÇØ¾ßÇÔ
					packet.Init(USER_GM_OUT);
					packet << stUser.uiUserID;
					packet << stUser.uiServerID;
					packet << stUser.uiSessionID;
					pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
					return;
				}

				// °Ë»ç¿Í »ý¼ºÀÇ ½Ã°£Â÷¿¡ ÀÇÇØ PC°í½ºÆ®°¡ »ý±æ¼öÀÖÀ¸¹Ç·Î °¡´É¼ºÀ» ÃÖ´ëÇÑ ÁÙÀÌ±â À§ÇØ¼­ Ãß°¡ÇÕ´Ï´Ù.
				// *** ¹Ì°á : ÇØ°áÃ¥ ÇÊ¿äÇÕ´Ï´Ù. ¼¼¼Ç¿¡ ¶ôÀ» °Ç´Ù´ø°¡, PC¿¡µµ KeepAlive¸¦ Àû¿ëÇÑ´Ù´ø°¡...
				pSessionContext = GetSessionMgr2()->Find(uiSessionID);
				SOCKET socket = pSessionContext->GetSocketHandle();
				if(!pSessionContext || (socket == INVALID_SOCKET || socket == 0))
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(USER_MG_IN) -- Session deleted by OnDisconnect()!!!)\n");
					SC_ERROR(szError);
					sprintf(szError, "    uiSessionID = %u\n", uiSessionID);
					SC_ERROR(szError);

					GetPCMgr()->Logout(pPC->GetID());

					// ¼º°øÀÌ¾úÀ¸¸é MServer¿¡ À¯ÀúÁ¤º¸¸¦ »èÁ¦ÇØ¾ßÇÔ
					CPacketComposer packet(USER_GM_OUT);
					packet << stUser.uiUserID;
					packet << stUser.uiServerID;
					packet << stUser.uiSessionID;
					pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
					return;
				}

				// ±âº»Á¤º¸¸¦ ¼³Á¤ÇÕ´Ï´Ù.
				pSessionContext->SetInstanceID( pPC->GetID());

				SETPC(pPC);
				pPC->SetUserID(stUser.uiUserID);
				// 2006.03.08 dhpark MgmtServer¿¡ À¯ÀúÁ¤º¸¸¦ º¸³»±â À§ÇØ¼­ PC¿¡ ÀúÀåÇÕ´Ï´Ù.
				pPC->SetUser(stUser);

				// ¼¼¼Ç »óÅÂ¼³Á¤
				SET_PLAYSTEP(pSessionContext, PLAYSTEP_USERIN);

				// ¼º°ø ¼Û½Å
				uiErrorID = 0;
				CPacketComposer packet(USER_SC_IN);
				packet << uiErrorID;
				packet << stUser.uiPassport;
				SENDPACKET_GS(packet.GetBuffer(),packet.GetLength());
			}
			else // ½ÇÆÐ
			{
				// ¿¡·¯ ¼Û½Å
				CPacketComposer packet(USER_SC_IN);
				packet << uiErrorID;
				SENDPACKET_GS(packet.GetBuffer(),packet.GetLength());
			}
		}
		break;

		// °ÔÀÓ¼­¹ö¿¡ ÀÌµ¿ °á°ú¸¦ ¼Û½ÅÇÕ´Ï´Ù. uiErrorID = 30003
		case USER_MG_MOVE:
		{
			UINT32				uiSessionID = 0;
			GLOBAL_STRING_ID	uiErrorID = 0;

			GETVALUE(uiSessionID);
			GETVALUE(uiErrorID);

			SOCKET socket = INVALID_SOCKET;
			CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiSessionID);
			if(!pSessionContext)
			{
				DebugPrint("[%d][ERROR] GetSessionMgr()->Find(%d) == NULL\n",GetTickCount(),uiSessionID);

				char szError[512] = {0,};
				sprintf(szError, "DispatchPacketChunk(USER_MG_MOVE) -- if(!pSessionContext)\n");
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
					sprintf(szError, "DispatchPacketChunk(USER_MG_MOVE) -- if(socket == INVALID_SOCKET || socket == 0)\n");
					SC_ERROR(szError);
					sprintf(szError, "    uiSessionID = %u\n", uiSessionID);
					SC_ERROR(szError);
					return;
				}
			}

			if(!uiErrorID) // ¼º°ø
			{
				CPC* pPC = GetPCMgr()->Find(pSessionContext->GetInstanceID());
				CLTAutoPtr<CPC> apPC(pPC);
				if(!pPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(USER_MG_MOVE) -- if(!pPC)\n");
					SC_ERROR(szError);
					sprintf(szError, "    uiInstanceID = %u, uiSessionID = %u\n", pSessionContext->GetInstanceID(), pSessionContext->GetSessionID());
					SC_ERROR(szError);

					// ¿¡·¯ ¼Û½Å
					uiErrorID = DEFAULT_ERROR_USERIN;
					CPacketComposer packet(USER_SC_MOVE);
					packet << uiErrorID;
					SENDPACKET_GS(packet.GetBuffer(),packet.GetLength());
					return;
				}
				// ¼º°ø ¼Û½Å
				uiErrorID = 0;
				CPacketComposer packet(USER_SC_MOVE);
				packet << uiErrorID;
				SENDPACKET_GS(packet.GetBuffer(),packet.GetLength());
			}
			else // ½ÇÆÐ
			{
				// ¿¡·¯ ¼Û½Å
				CPacketComposer packet(USER_SC_MOVE);
				packet << uiErrorID;
				SENDPACKET_GS(packet.GetBuffer(),packet.GetLength());
			}
		}
		break;

		// ·Î±×ÀÎ½Ã À¯Àú¸¦ °Ë»öÇÕ´Ï´Ù.
		// Å¸ÀÔÃß°¡¿Í ÇÊ¿ä¾ø´Â Á¤º¸µé ¶§¹®¿¡ »õ·Î ¸¸µé¾ú½À´Ï´Ù.
		case USER_MG_FIND:
			{
				UINT32	uiSessionIDForLS = 0;
				ONLINE_USER_INFO	stUser = {0,};
				ONLINE_USER_INFO	stOldUser = {0,}; // Á»ºñ·Î ÃßÁ¤µÇ´Â À¯ÀúÁ¤º¸(º¯°æ¿©ºÎ¸¦ ºñ±³ÇÏ±â À§ÇÑ°ª. MOVEÁßÀÌ¾úÀ»¶§¸¦ °í·ÁÇÔ.) 

				GETVALUE(uiSessionIDForLS);
				GETDATA(&stUser, sizeof(ONLINE_USER_INFO));
				GETDATA(&stOldUser, sizeof(ONLINE_USER_INFO));

				UINT8	byValid = VALID_STATUS_NOTFOUND; // GS¿¡ ¾ø´Â °É·Î ÃÊ±âÈ­
				UINT32	uiPCSessionID = 0;
				CPC* pPC = GetPCMgr()->FindByUserID(stUser.uiUserID);
				CLTAutoPtr<CPC> apPC(pPC);
				if(pPC) // MS¿¡µµ ÀÖ°í GS¿¡µµ ÀÖ´Â °æ¿ì
				{
					byValid = VALID_STATUS_PC;
					uiPCSessionID = pPC->GetSessionID();
					CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiPCSessionID);
					if(pSessionContext) byValid = VALID_STATUS_GOOD;
				}

				// °á°ú ¼Û½Å
				CPacketComposer packet(USER_GM_FIND);
				packet << uiSessionIDForLS;
				packet.PushBack(&stUser, sizeof(ONLINE_USER_INFO));
				packet << byValid;
				packet.PushBack(&stOldUser, sizeof(ONLINE_USER_INFO));
				pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
			}
			break;

		case MG_ONLINE_USER_INFO:
			// ÇØ´ç À¯ÀúÀÇ Áßº¹ ·Î±ä »óÅÂ¿¡ ´ëÇÑ È®ÀÎ ¿äÃ» °á°ú ¼ö½Å Ã³¸®
			{
				RESULTCODE resultCode	= LT_ERROR_FAILED;
				DECLARE_VAR(TCHAR,szID,MAX_LEN_ID);
				UINT32 uiSessionID = 0;

				GETVALUE(resultCode);
				GETDATA(szID,MAX_LEN_ID);
				GETVALUE(uiSessionID);

				//RequestAuthizingToOSP(uiSessionID,szID,resultCode);
			}
			break;

		case MG_REGISTER_SERVER:		// GM_REGISTER_SERVERÀÇ ÀÀ´ä ÆÐÅ¶
		{
			RESULTCODE resultCode = LT_NO_ERROR;
			GETVALUE(resultCode);

			if(resultCode == LT_NO_ERROR)
			{
				DebugPrint(">>> MG_CONNECT(%d) : ConnectGS2MS() success!!!\n",resultCode);

				//PC ¸ñ·Ï ÀçÀü¼Û
				//{
					// MgmtServer¿¡ Á¢¼ÓÇÑµÚ ¹Ù·Î À¯Àú¸®½ºÆ®Á¤º¸¸¦ ¼Û½ÅÇÕ´Ï´Ù.
					STL_UserList stlUserList;
					GetPCMgr()->GetUserList(stlUserList);

					int iCount = 0;
					ONLINE_USER_INFO arrUser[USER_MAX_PERPACKET];
					for(STL_UserList_i it = stlUserList.begin(); it != stlUserList.end(); ++it)
					{
						arrUser[iCount++] = (*it);
						if(USER_MAX_PERPACKET <= iCount)
						{
							// ÆÐÅ¶´ç ÃÖ´ë¼ö°¡ µÇ¾úÀ»¶§ ¼Û½Å
							CPacketComposer packet(USER_GM_REGISTER);
							packet << iCount;
							for(int i=0; i<iCount; i++)
							{
								packet.PushBack(&arrUser[i], sizeof(ONLINE_USER_INFO));
							}
							pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
							iCount = 0;
						}
					}

					// ³²Àº µ¥ÀÌÅÍ¸¦ ¼Û½Å
					if(0 < iCount)
					{
						CPacketComposer packet(USER_GM_REGISTER);
						packet << iCount;
						for(int i=0; i<iCount; i++)
						{
							packet.PushBack(&arrUser[i], sizeof(ONLINE_USER_INFO));
						}
						pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
					}	
				//}

				//Ä£±¸ ¾Ë¸®¹Ì ¸ñ·Ï ÀçÀü¼Û
				//{
					int nSendCount = GetPCMgr()->Foreach(g_fnFriendRegister,pConnector);
				//}

#ifdef __ADD_WORLDTEAM
				//ÆÀ ¸ñ·Ï ÀçÀü¼Û
				//{
					STL_TeamRegisterList stlTeamRegisterList;
					GetTeamMgr()->GetTeamRegisterList(stlTeamRegisterList);

					iCount = 0;
					TEAM_REGISTER arrTeamRegister[TEAM_MAX_PERPACKET];
					for(STL_TeamRegisterList_i it = stlTeamRegisterList.begin(); it != stlTeamRegisterList.end(); ++it)
					{
						arrTeamRegister[iCount++] = (*it);
						if(TEAM_MAX_PERPACKET <= iCount)
						{
							// ÆÐÅ¶´ç ÃÖ´ë¼ö°¡ µÇ¾úÀ»¶§ ¼Û½Å
							CPacketComposer packet(TEAM_GM_REGISTER);
							packet << iCount;
							for(int i=0; i<iCount; i++)
							{
								packet.PushBack(&arrTeamRegister[i], sizeof(TEAM_REGISTER));
							}
							pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
							iCount = 0;
						}
					}

					// ³²Àº µ¥ÀÌÅÍ¸¦ ¼Û½Å
					if(0 < iCount)
					{
						CPacketComposer packet(TEAM_GM_REGISTER);
						packet << iCount;
						for(int i=0; i<iCount; i++)
						{
							packet.PushBack(&arrTeamRegister[i], sizeof(TEAM_REGISTER));
						}
						pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
					}	
				//}
#endif

				//ÀÎ´øÀÔÀåÁ¤º¸ ÀçÀü¼Û
				//{
				if(PEERTYPE_SERVER_IDS == g_iServerType)
				{
					STL_IndunInRegisterList stlIndunInRegisterList;
					GetIndunMgr()->GetIndunInRegisterList(stlIndunInRegisterList);

					iCount = 0;
					INDUNIN arrIndunIn[INDUNIN_MAX_PERPACKET];
					for(STL_IndunInRegisterList_i it = stlIndunInRegisterList.begin(); it != stlIndunInRegisterList.end(); ++it)
					{
						arrIndunIn[iCount++] = (*it);
						if(INDUNIN_MAX_PERPACKET <= iCount)
						{
							// ÆÐÅ¶´ç ÃÖ´ë¼ö°¡ µÇ¾úÀ»¶§ ¼Û½Å
							CPacketComposer packet(INDUNIN_GM_REGISTER);
							packet << iCount;
							for(int i=0; i<iCount; i++)
							{
								packet.PushBack(&arrIndunIn[i], sizeof(INDUNIN));
							}
							pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
							iCount = 0;
						}
					}

					// ³²Àº µ¥ÀÌÅÍ¸¦ ¼Û½Å
					if(0 < iCount)
					{
						CPacketComposer packet(INDUNIN_GM_REGISTER);
						packet << iCount;
						for(int i=0; i<iCount; i++)
						{
							packet.PushBack(&arrIndunIn[i], sizeof(INDUNIN));
						}
						pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
					}	
				}
				//}

				//PVPÀÎ´øÀÔÀåÁ¤º¸ ÀçÀü¼Û
				//{
				if(PEERTYPE_SERVER_PS == g_iServerType)
				{
					STL_PVPInRegisterList stlPVPInRegisterList;
					GetPVPIndunMgr()->GetPVPInRegisterList(stlPVPInRegisterList);

					iCount = 0;
					PVPIN arrPVPIn[PVPIN_MAX_PERPACKET];
					for(STL_PVPInRegisterList_i it = stlPVPInRegisterList.begin(); it != stlPVPInRegisterList.end(); ++it)
					{
						arrPVPIn[iCount++] = (*it);
						if(PVPIN_MAX_PERPACKET <= iCount)
						{
							// ÆÐÅ¶´ç ÃÖ´ë¼ö°¡ µÇ¾úÀ»¶§ ¼Û½Å
							CPacketComposer packet(PVPIN_GM_REGISTER);
							packet << iCount;
							for(int i=0; i<iCount; i++)
							{
								packet.PushBack(&arrPVPIn[i], sizeof(PVPIN));
							}
							pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
							iCount = 0;
						}
					}

					// ³²Àº µ¥ÀÌÅÍ¸¦ ¼Û½Å
					if(0 < iCount)
					{
						CPacketComposer packet(PVPIN_GM_REGISTER);
						packet << iCount;
						for(int i=0; i<iCount; i++)
						{
							packet.PushBack(&arrPVPIn[i], sizeof(PVPIN));
						}
						pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
					}	
				}
				//}
			}
			else
			{
				DebugPrint(">>> MG_CONNECT(%d) : ConnectGS2MS() failed!!!\n",resultCode);
			}
		}
		break;

		case MG_NOTICE:
		case TOOL_MG_NOTICE:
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
				if(uiLen > 0)
				{
					packet.PushBack(szMsg,uiLen);
					GetPCMgr()->BroadcastPacket(packet);
				}
			}
		}
		break;

		// À¯Àú¸¦ Ãß¹æÇÕ´Ï´Ù.
		case TOOL_MG_KICKOUT:
			{
				UINT32	uiSessionIDForTS = 0;
				UINT32	uiSessionID = 0;
				UINT32	uiUserID = 0;

				GETVALUE(uiSessionIDForTS);
				GETVALUE(uiSessionID);
				GETVALUE(uiUserID);

				GLOBAL_STRING_ID	uiErrorID = 0;

				CPC* pPC = GetPCMgr()->FindByUserID(uiUserID);
				CLTAutoPtr<CPC> apPC(pPC);
				if(!pPC)
				{
					// ½ÇÆÐ ¼Û½Å
					uiErrorID = 8000006; // Game User not found!!!
					CPacketComposer packet(TOOL_GM_KICKOUT);
					packet << uiSessionIDForTS;
					packet << uiSessionID;
					packet << uiErrorID;
					pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
					return;
				}

				UINT32 uiPCSessionID = pPC->GetSessionID();
				CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiPCSessionID);
				if(pSessionContext)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(TOOL_MG_KICKOUT) -- if(pSessionContext)\n");
					SC_ERROR(szError);
					sprintf(szError, "    uiSessionID = %u, uiUserID = %u\n", pSessionContext->GetSessionID(), uiUserID);
					SC_ERROR(szError);

					GetSessionMgr2()->Kickout(pSessionContext);
				}
				else // ¼¼¼ÇÀº ¾ø¾îÁö°í PC¸¸ ³²Àº Á»ºñ»óÅÂÀÏ¶§
				{
					char szError[512] = {0,};
					sprintf(szError, "*** Ghost : DispatchPacketChunk(TOOL_MG_KICKOUT) -- if(!pSessionContext)\n");
					SC_ERROR(szError);
					sprintf(szError, "    uiSessionID = %u, uiUserID = %u\n", 0, uiUserID);
					SC_ERROR(szError);

					// PC¸¦ Á¾·á½ÃÅµ´Ï´Ù.
					CPacketComposer packet(WORLD_SS_LEAVE);
					packet << pPC->GetID();
					packet << (UINT32)0;
					GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
				}

				// ¼º°ø ¼Û½Å
				uiErrorID = 0;
				CPacketComposer packet(TOOL_GM_KICKOUT);
				packet << uiSessionIDForTS;
				packet << uiSessionID;
				packet << uiErrorID;
				pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
			}
			break;

					// À¯Àú¸¦ Ãß¹æÇÕ´Ï´Ù.
		case TOOL_MG_CASHSHOP:
			{

				UINT32				uiSessionIDForTS = 0;
				UINT32				uiSessionID = 0;	// ¼¼¼Ç¾ÆÀÌµð(ÅøÅ¬¶óÀÌ¾ðÆ®ÀÇ ¼¼¼Ç¾ÆÀÌµð)
				UINT16				worldID = 0;				// 0(all)
				UINT16				serverID = 0;			// 0(all)
				UINT8				optionFlags = 0;		// 0: Ä³½¬¼¥´Ý±â 1: Ä³½¬¼¥ ¹öÀü ¾÷µ¥ÀÌÆ® 2: Ä³½¬¼¥¿­±â 3: ÃßÃµ»óÇ° ´Ý±â 4: ÃßÃµ»óÇ° ¹öÀü ¾÷µ¥ÀÌÆ® 5: ÃßÃµ»óÇ° ¿­±â 

				GETVALUE(uiSessionIDForTS);
				GETVALUE(uiSessionID);
				GETVALUE(worldID);
				GETVALUE(serverID);
				GETVALUE(optionFlags);

				serverID = g_ServerID;
				bool	bSuccess = true;
				GLOBAL_STRING_ID	uiErrorID = 0;

				if(optionFlags == 0) // Ä³½¬¼¥´Ý±â
				{
					CPCMain::CloseCashShop();
				}
				else if(optionFlags == 1) // Ä³½¬¼¥ ¹öÀü ¾÷µ¥ÀÌÆ®
				{
					bSuccess = CPCMain::ReLoadCashShop(uiSessionIDForTS, uiSessionID, worldID, serverID, optionFlags);
				}
				else if(optionFlags == 2) // Ä³½¬¼¥¿­±â
				{
					bSuccess = CPCMain::OpenCashShop();
				}
#ifdef __USE_FIELD_CASH //20080415 mijin ÃßÃµ»óÇ° ¸®·Îµù Ãß°¡
				else if(optionFlags == 3) // ÃßÃµ»óÇ°´Ý±â
				{
					CPCMain::CloseHotCashShop();
				}
				else if(optionFlags == 4) // ÃßÃµ»óÇ° ¹öÀü ¾÷µ¥ÀÌÆ®
				{
					bSuccess = CPCMain::ReLoadHotCashShop(uiSessionIDForTS, uiSessionID, worldID, serverID, optionFlags);
				}
				else if(optionFlags == 5) // ÃßÃµ»óÇ°¿­±â
				{
					bSuccess = CPCMain::OpenHotCashShop();
				}
#endif
				if(!bSuccess) uiErrorID = DEFAULT_ERROR_ID;

				char szError[512] = {0,};
				sprintf(szError, "DispatchPacketChunk(TOOL_MG_CASHSHOP) -- Error[%d] %d %d %d %d %d %d %d\n",uiErrorID, uiSessionIDForTS, uiSessionID, worldID, serverID, optionFlags, GetCashShopInfoManager()->GetStatus(), GetCashShopInfoManager()->GetHotStatus());
				SC_ERROR(szError);

#ifdef __USE_FIELD_CASH 
				if(!( (optionFlags == 1 && uiErrorID == 0) || (optionFlags == 4 && uiErrorID == 0) ))
#else
				if(!(optionFlags == 1 && uiErrorID == 0))
#endif
				{
					CPCMain::SendPacket_TOOL_GM_CASHSHOP(uiSessionIDForTS, uiSessionID, worldID, serverID, optionFlags,uiErrorID);
				}
			}
			break;
		// À¯Àú¸¦ °Ë»öÇÕ´Ï´Ù.
		case TOOL_MG_FINDUSER:
			{
				UINT32	uiSessionIDForTS = 0;
				UINT32	uiSessionID = 0;
				UINT32	uiUserID = 0;

				GETVALUE(uiSessionIDForTS);
				GETVALUE(uiSessionID);
				GETVALUE(uiUserID);

				UINT8	byValid = VALID_STATUS_NOTFOUND; // GS¿¡ ¾ø´Â °É·Î ÃÊ±âÈ­
				UINT32	uiPCSessionID = 0;
				CPC* pPC = GetPCMgr()->FindByUserID(uiUserID);
				CLTAutoPtr<CPC> apPC(pPC);
				if(pPC) // MS¿¡µµ ÀÖ°í GS¿¡µµ ÀÖ´Â °æ¿ì
				{
					byValid = VALID_STATUS_PC;
					uiPCSessionID = pPC->GetSessionID();
					CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiPCSessionID);
					if(pSessionContext) byValid = VALID_STATUS_GOOD;
				}

				// °á°ú ¼Û½Å
				CPacketComposer packet(TOOL_GM_FINDUSER);
				packet << uiSessionIDForTS;
				packet << uiSessionID;
				packet << uiUserID;
				packet << byValid;
				packet << uiPCSessionID;
				pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
			}
			break;

		// MGMT_GM_CHANNELSTATUS ¿äÃ» °á°ú
		case MGMT_MG_CHANNELSTATUS:
		{
			WORLD_ID	worldID = 0;
			UINT32		uiSessionID = 0;
			UINT8		numOfChannels = 0;
			CHANNEL_INFO channelInfo[MAX_CHANNELS];

			GETVALUE(worldID);
			GETVALUE(uiSessionID);
			GETVALUE(numOfChannels);
			numOfChannels = min(numOfChannels,MAX_CHANNELS);
			GETDATA(&channelInfo,sizeof(CHANNEL_INFO)*numOfChannels);

#ifdef _DEBUG
			DebugPrint("MGMT_MG_CHANNELSTATUS : uiSessionID = [%d] \n",uiSessionID);
#endif	

			CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiSessionID);
			if(pSessionContext)
			{
				CPacketComposer packet(WORLD_SC_CHANNELSTATUS2);
				packet << (UINT8)numOfChannels;
				packet.PushBack(&channelInfo,sizeof(CHANNEL_INFO)*numOfChannels);
				packet.PushBack((UINT16)g_ServerID);

				SENDPACKET_GS(packet.GetBuffer(),packet.GetLength());
			}
			else
			{
				ErrorLog("MGMT_MG_CHANNELSTATUS : Invalid uiSessionID = [%d] \n",uiSessionID);
				//assert(false && "MGMT_MG_CHANNELSTATUS2");
			}
		}
		break;
		case MGMT_MG_BOOKING_REQ:
		{
			RESULTCODE resultCode = LT_ERROR_FAILED;
			USERID		userID = 0;
			PASSPORT	passport = 0;
			SERVER_ID	srcServerID = 0;
			SERVER_ID	destServerID = 0;

			GETVALUE(userID);
			GETVALUE(passport);
			GETVALUE(srcServerID);
			GETVALUE(destServerID);

#ifdef _DEBUG
			DebugPrint("MGMT_MG_BOOKING_REQ : [%d] [%d ==> %d]\n",userID,srcServerID,destServerID);
#endif

			resultCode = CheckVacancy();

			//if(resultCode == LT_NO_ERROR)
			//{
			//	PWAITINGLIST_ENTRY pWaitingListEntry = GetWaitingListManager()->New();
			//	if(pWaitingListEntry)
			//	{
			//		pWaitingListEntry->userID = userID;
			//		pWaitingListEntry->passport = passport;
			//		pWaitingListEntry->timeout = GetTickCount() + 3600000;			// 1 hour
			//		pWaitingListEntry->srcServerID = srcServerID;
			//		pWaitingListEntry->destServerID = destServerID;

			//		bool bOK = GetWaitingListManager()->Add(userID,pWaitingListEntry);
			//		if(bOK)
			//			resultCode = LT_NO_ERROR;
			//		else
			//		{
			//			resultCode = LT_ERROR_SYSTEMERROR;	//LT_ERROR_NEW;
			//			SAFE_DELETE(pWaitingListEntry);
			//		}
			//	}
			//}

			// passport ==> passport2

			CPacketComposer packet(MGMT_GM_BOOKING_RES);
			packet << resultCode << userID << passport;
			packet << srcServerID << destServerID;
			pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
		}
		break;

		// booking ¿äÃ» °á°ú ¼ö½Å (¸ñÀûÁö ¼­¹ö¿¡¼­ Ã¤³Î ÀÌµ¿ ¼ö¶ôµÊ)
		case MGMT_MG_BOOKING:
		{
			RESULTCODE resultCode = LT_ERROR_FAILED;
			USERID		userID = 0;
			PASSPORT	passport2 = 0;

			GETVALUE(resultCode);
			GETVALUE(userID);
			GETVALUE(passport2);

			CPC* pPC = GetPCMgr()->FindByUserID(userID);
			CLTAutoPtr<CPC> apPC(pPC);
			if(pPC)
			{
#ifdef __ADD_CHATROOM
				if(resultCode != LT_NO_ERROR)
				{
					GLOBAL_STRING_ID	itemID = 0;
					CPacketComposer packet(GAME_SC_CHANGE_CHANNEL);

					if(PEERTYPE_SERVER_GS == g_iServerType)
					{
						itemID = 4000006;					// ÇöÀç Ã¤³Î ÀÌµ¿À» ÇÒ½Ç ¼ö ¾ø½À´Ï´Ù. Àá½Ã ÈÄ ´Ù½Ã ½ÃµµÇÏ¼¼¿ä
						packet << (GLOBAL_STRING_ID)itemID;
						SENDPACKET2(pPC,packet);
					}
					else
					{
						itemID = LT_ERROR_SYSTEMERROR;		// µ¹¾Æ°¡·Á°í ÇÏ´Â Ã¤³Î¿¡ ¹®Á¦°¡ »ý±ä °æ¿ì... ·Îºñ·Î °¡µµ·Ï À¯µµ.
						packet << (GLOBAL_STRING_ID)itemID;
						SENDPACKET2(pPC,packet);
					}
					return;
				}
#endif
			}
			else
			{
				Log_WriteToFile(CLogManager2::LOG_ERROR,"MGMT_MG_BOOKING : NULL == GetPCMgr()->FindByUserID(%d)\n",userID);
				return;
			}

			DECLARE_VAR(TCHAR,ip,LEN_IP);
			SERVER_PORT port;
			GETDATA(ip,LEN_IP);
			GETVALUE(port);


#ifdef _DEBUG
			DebugPrint("MGMT_MG_BOOKING : [%d] [%s:%d]\n",userID,ip,port);
#endif

//#if 1
			GLOBAL_STRING_ID	itemID = 0;

			CPacketComposer packet(GAME_SC_CHANGE_CHANNEL);
			if(resultCode == LT_NO_ERROR)
			{
				packet << (GLOBAL_STRING_ID)itemID;

				packet.PushBack(ip,LEN_IP);
				packet << port;
				packet << userID << passport2;
			}
			else
			{
				itemID = 4000006;					// ÇöÀç Ã¤³Î ÀÌµ¿À» ÇÒ½Ç ¼ö ¾ø½À´Ï´Ù. Àá½Ã ÈÄ ´Ù½Ã ½ÃµµÇÏ¼¼¿ä
				packet << (GLOBAL_STRING_ID)itemID;
			}
			SENDPACKET2(pPC,packet);
//#else
//				//¸ñÀûÁö Ã¤³Î Á¤º¸
//				pPC->SetDestinationIP(ip);
//				pPC->SetDestinationPort(port);
//				pPC->SetChannelChanging(true);
//
//				if(resultCode == LT_NO_ERROR)
//				{
//					//// ¼ö¶ô½Ã, Ã¤³Î ÀÌµ¿ ¼ö¶ô ÆÐÅ¶Àº DB ÀúÀåÀÌ ¿Ï·áµÈ ½ÃÁ¡¿¡ Àü¼ÛÇÑ´Ù.
//					//LPSOCKET_CONTEXT pSessionContext = pPC->GetSocketContext();
//					//if(pSessionContext /*&& GET_PLAYSTEP(pSessionContext) != PLAYSTEP_LOGOUT*/)
//					//{
//					//	SET_PLAYSTEP(pSessionContext,PLAYSTEP_CHANNEL_CHANGING);
//				
//						CPacketComposer packet(WORLD_SS_LEAVE);
//						packet << pSessionContext->uiInstanceID;
//						PushBackToPacketMsgQueue(0,packet.GetBuffer(),packet.GetLength());
//						break;
//					//}
//					//else 
//					//	resultCode = LT_ERROR_FAILED;
//				}
//
//				// ºÒÇã½Ã Áï½Ã ¾Ë¸²
//				CPacketComposer packet(GAME_SC_CHANGE_CHANNEL);
//				packet << resultCode;
//				CIOCPThread::SendPacket2(pPC->GetSocketHandle(),packet.GetBuffer(),packet.GetLength(),pPC->GetSessionID());
//				break;
//#endif
		}
		break;

		case MGMT_MG_STATUS:
		{
			UINT16 curUserCount = (UINT16)GetSessionMgr2()->GetTotalConnection();
			UINT16 maxUserCount = MAX_CLIENT_SESSION;

			CPacketComposer packet(MGMT_GM_STATUS);
			packet << (UINT16)g_WorldID << (UINT16)g_ServerID;
			packet << curUserCount << maxUserCount;
			packet << g_fFPS_Tm << g_fFPS_Tdb;
			pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
		}
		break;

		case FRIEND_MG_REFRESH_STATUS_RES:
			{
				USERID	uiUserID= 0;
				CHARID uiCharID = 0;
				UINT8 nFriendCharIDs = 0;
				FRIEND_INFO	friendInfo[MAX_FRIEND_LIST] = {0,};

				GETVALUE(uiUserID);
				GETVALUE(uiCharID);
				GETVALUE(nFriendCharIDs);
				nFriendCharIDs = BETWEEN(0,nFriendCharIDs,MAX_FRIEND_LIST);
				if(nFriendCharIDs > 0)
				{
					GETDATA(friendInfo,sizeof(FRIEND_INFO)*nFriendCharIDs);
				}

				CPC* pPC = GetPCMgr()->FindByUserID(uiUserID);
				CLTAutoPtr<CPC> apPC(pPC);
				if(pPC)
				{
					CPacketComposer packet(FRIEND_SC_REFRESH_STATUS);
					packet << pPC->GetFriendList().GetRefreshStatusPeriodSec();
					packet << nFriendCharIDs;
					if(nFriendCharIDs > 0)
						packet.PushBack(&friendInfo,sizeof(FRIEND_INFO)*nFriendCharIDs);
					SENDPACKET2(pPC,packet);
				}
			}
			break;
		
		case FRIEND_MG_ADD_RECV:
			{
				UINT32	uiRequesterUserID = 0;
				UINT32	uiRequesterCharID = 0;
				TCHAR	szRequesterName[LEN_NAME+1] = {0,};

				UINT32	uiAccepterUserID = 0;
				UINT32	uiAccepterCharID = 0;
				TCHAR	szAccepterName[LEN_NAME+1] = {0,};

				GETVALUE(uiRequesterUserID);
				GETVALUE(uiRequesterCharID);
				GETDATA(szRequesterName, LEN_NAME);

				GETVALUE(uiAccepterUserID);
				GETVALUE(uiAccepterCharID);
				GETDATA(szAccepterName, LEN_NAME);

				GLOBAL_STRING_ID iErrorMsg = 0;
				CPC* pPC = GetPCMgr()->Find(szAccepterName);
				CLTAutoPtr<CPC> apPC(pPC);
				if(!pPC || pPC->GetCharID() != uiAccepterCharID)
				{
					iErrorMsg = 5001004;
				}	
				else
				{
					iErrorMsg = CPCMain::Proc_FRIEND_MG_ADD_RECV(pPC, uiRequesterUserID, uiRequesterCharID, szRequesterName);
				}
				
				// MS ¿¡ ½ÅÃ» °á°ú º¸³»±â
				if(iErrorMsg)
				{
					CPacketComposer packet(FRIEND_GM_ADD_RECV);
					packet << iErrorMsg; 
					packet << uiRequesterUserID;
					packet << uiRequesterCharID;
					packet.PushBack(szRequesterName, LEN_NAME);
					packet << uiAccepterUserID;
					packet << uiAccepterCharID;
					packet.PushBack(szAccepterName, LEN_NAME);
					pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
				}
			}
			break;
			//
		case FRIEND_MG_ADD:
			{

				GLOBAL_STRING_ID iErrorMsg = 0;
				UINT32	uiRequesterUserID = 0;
				UINT32	uiRequesterCharID = 0;
				TCHAR	szRequesterName[LEN_NAME+1] = {0,};
				TCHAR	szAccepterName[LEN_NAME+1] = {0,};

				GETVALUE(iErrorMsg);
				GETVALUE(uiRequesterUserID);
				GETVALUE(uiRequesterCharID);
				GETDATA(szRequesterName, LEN_NAME);
				GETDATA(szAccepterName, LEN_NAME);

				
				CPC* pPC = GetPCMgr()->FindByCharID(uiRequesterCharID);
				CLTAutoPtr<CPC> apPC(pPC);
				if(pPC)
				{
					CPCMain::SendPacket_FRIEND_SC_ADD(pPC, iErrorMsg, szAccepterName);
				}	
			}
			break;
		case FRIEND_MG_ACCEPT:
			{

				UINT8   iFlag = 0;
				GLOBAL_STRING_ID iErrorMsg = 0;
				TCHAR	szCharName[LEN_NAME+1] = {0,};
				FRIEND_INFO friendInfo = {0,};

				GETVALUE(iFlag);
				GETVALUE(iErrorMsg);
				GETDATA(szCharName, LEN_NAME);
				GETDATA(&friendInfo, sizeof(FRIEND_INFO));				

				CPC* pPC = GetPCMgr()->Find(szCharName);
				CLTAutoPtr<CPC> apPC(pPC);
				if(!pPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "FRIEND_MG_ACCEPT -- if(!pPC)\n");
					SC_ERROR(szError);
					sprintf(szError, "  iFlag = %d, iErrorMsg = %d, szName = %s , szName = %s \n", iFlag, iErrorMsg, szCharName, friendInfo.szCharName);
					SC_ERROR(szError);
					return ;
				}

				if(iFlag == 1) iErrorMsg = 5016014; // °ÅÀýÀÚ¿¡°Ô´Â °ÅÀýÀÚ¿ë ¸Þ¼¼Áö¸¦ FRIEND_SC_ACCEPT ·Î Ã³¸®µÇ¾î¼­ M ¼­¹ö¸¦ ÅëÇØ¼­ ¿Ã°¡´É¼º ¾øÀ½.
				if(!iErrorMsg)
				{
					iErrorMsg = CPCMain::Proc_FRIEND_MG_ACCEPT(pPC, &friendInfo);
				}

				if(iErrorMsg)
				{
					CPCMain::SendPacket_FRIEND_SC_ACCEPT(pPC, iErrorMsg, friendInfo);				
				}
			}
			break;

		// (´Ù¸¥ Ã¤³Î·ÎºÎÅÍÀÇ) Ä£±¸/±Ó¼Ó¸» º¸³»±â ¿äÃ» Ã³¸®
		case MG_CHAT_MSG_ROUTE:
			{
				GLOBAL_STRING_ID itemID = 0;						// GLOBAL_STRING.LDT »óÀÇ ¸Þ¼¼Áö¸¦ itemID °ª
				BROADCAST_SCOPE	scope = (BROADCAST_SCOPE)0;			// ºê·ÎµåÄ³½ºÆÃ ¹üÀ§
				UINT8 nMsg = 0;
				DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);
				UINT8 lenSender = 0;
				DECLARE_VAR(TCHAR,szSenderName,MAX_LEN_NAME);
				UINT8 uiFontColor = 0;								// CHAT_COLOR.LDT::ItemID
				UINT8 uiOptions = 0;								// reserved for FontSize,FontType

				// for SCOPE_WHISPER
				UINT8			lenReceiver = 0;
				DECLARE_VAR(TCHAR,szReceiverName,MAX_LEN_NAME);

				// for SCOPE_FRIENDLIST
				UINT8 uReceiverCount = 0;							// ¼ö½ÅÀÚ ¼ö
				CHARID uiCharIDs[MAX_FRIEND_LIST] = {0,};			// ¼ö½ÅÀÚ charID

				// 2007.04.23 dhpark ±æµåÃ¤ÆÃÀ» À§ÇØ¼­ Ãß°¡
				INT32 iReceiverCharID = 0;

				// 2007.07.23 dhpark ÆÀÃ¤ÆÃÀ» À§ÇØ¼­ Ãß°¡
				INT32 iSenderCharID = 0;

				GETVALUE(itemID);
				GETVALUE(scope);
				GETVALUE(uiFontColor);
				GETVALUE(uiOptions);

				GETVALUE(nMsg);
				nMsg = min(nMsg,MAX_CHATMSG_LEN);
				GETDATA(szMsg,nMsg);

				GETVALUE(lenSender);
				lenSender = min(lenSender,LEN_NAME);
				GETDATA(szSenderName,lenSender);

				// 2007.08.10 dhpark ±æµåÃ¤ÆÃÀÌ ¸»Ç³¼±ÀÌ º¸ÀÌ°Ô ÇÏ±â À§ÇØ¼­ GUID¸¦ Ãß°¡ÇÕ´Ï´Ù.
				GU_ID guidSender = 0;			// ¸ð¸§. ¼Û½ÅÀÚ Á¤º¸

				if(scope == SCOPE_WHISPER)
				{
					GETVALUE(lenReceiver);
					lenReceiver = min(lenReceiver,LEN_NAME);
					if(lenReceiver > 0)
						GETDATA(szReceiverName,lenReceiver);
				}
				else if(scope == SCOPE_GUILD)
				{
					// ±æµåÃ¤ÆÃÀ» ¹ÞÀ» Ä³¸¯ÅÍ DBÅ°
					GETVALUE(iReceiverCharID);
					// 2007.08.10 dhpark ±æµåÃ¤ÆÃÀÌ ¸»Ç³¼±ÀÌ º¸ÀÌ°Ô ÇÏ±â À§ÇØ¼­ GUID¸¦ Ãß°¡ÇÕ´Ï´Ù.
					GETVALUE(guidSender);
				}
				else if(scope == SCOPE_TEAM)
				{
					// ÆÀÃ¤ÆÃÀ» ¹ÞÀ» Ä³¸¯ÅÍ DBÅ°
					GETVALUE(iReceiverCharID);
					GETVALUE(iSenderCharID);
				}
				else
				{
					GETVALUE(uReceiverCount);
					uReceiverCount = min(uReceiverCount,MAX_FRIEND_LIST);
					if(uReceiverCount > 0)
						GETDATA(uiCharIDs,uReceiverCount*sizeof(CHARID));
				}

				// Ã¤ÆÃ ¸Þ¼¼Áö ÁØºñ
				//{
					CPacketComposer packet(CHAT_SC_MSG);
					packet << (GLOBAL_STRING_ID)itemID;
					if(nMsg > 0)
					{
						packet << (BROADCAST_SCOPE) scope;
						packet << uiFontColor << uiOptions;
						packet << nMsg;										// ¸Þ¼¼Áö Á¤º¸
						packet.PushBack(szMsg,(USHORT)nMsg);

						packet << guidSender;								// ¼Û½ÅÀÚ Á¤º¸
						packet << lenSender;
						packet.PushBack(szSenderName,(USHORT)lenSender);
					}
					else
						break;
				//}

				CPC* pTarget = NULL;

				if(scope == SCOPE_WHISPER)
				{
					pTarget = GetPCMgr()->Find(szReceiverName);	
					CLTAutoPtr<CPC> apPC(pTarget);
					if(pTarget)
					{
						if(pTarget->GetBlockList().IsBlocked(szSenderName) || !pTarget->ActionRestrict_IsAllowed(SSO_REQ_WHISPER))
						{
#ifdef _DEBUG
							DebugPrint("MG_CHAT_MSG_ROUTE : [%s]-->[%s] : BLOCKED or Disable SSO_REQ_WHISPER \n",szSenderName,pTarget->GetName());
#endif
							if(pTarget->GetBlockList().IsBlocked(szSenderName))
							{
								// Â÷´ÜµÈ °æ¿ì, ±Ó¼Ó¸»ÀÇ °æ¿ì¿¡´Â ¼Û½ÅÀÚ¿¡°Ô ¾Ë¸² ÁÜ
								itemID = 5013001;			// %s´ÔÀº Â÷´ÜµÇ¾ú½À´Ï´Ù
							}
							else if(!pTarget->ActionRestrict_IsAllowed(SSO_REQ_WHISPER))
							{
								// ±Ó¼Ó¸»¼ö¶ô ¿É¼ÇÀÌ ºñÈ°¼ºÈ­ µÇ¾îÀÖ´Â °æ¿ì, ±Ó¼Ó¸»ÀÇ °æ¿ì¿¡´Â ¼Û½ÅÀÚ¿¡°Ô ¾Ë¸² ÁÜ
								itemID = 5017005;				// %s´ÔÀº ±Ó¼Ó¸»À» ³ª´©°í ½Í¾îÇÏÁö ¾Ê½À´Ï´Ù. ¿É¼Ç¿¡¼­ ±Ó¼Ó¸»À» °ÅºÎÇßÀ» °æ¿ì
							}
							else // ¿ö...
							{
								// ÀÖÀ»¼ö¾ø´Â ¿¡·¯
								itemID = 5013001;				// %s´ÔÀÌ Â÷´ÜÇß½À´Ï´Ù.
							}
							
							// MS ¼­¹ö¿¡ ¸Þ¼¼Áö Áß°è ¿äÃ»
							CPacketComposer packet(GM_CHAT_MSG_ROUTE_REPLY_TO_SENDER);
							packet << itemID;
							packet << (BROADCAST_SCOPE) scope;
							packet << uiFontColor << uiOptions;
							packet << nMsg;
							packet.PushBack(szMsg,(USHORT)nMsg);
							packet << lenSender;							// ¼Û½ÅÀÚ Á¤º¸
							packet.PushBack(szSenderName,lenSender);

							packet << lenReceiver;							// ¼ö½ÅÀÚ Á¤º¸
							packet.PushBack(szReceiverName,lenReceiver);

							pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
						}
						else
						{
							packet << pTarget->GetGUID();
							UINT8 lenReceiver = _tcslen(pTarget->GetName());
							packet << lenReceiver;
							packet.PushBack(pTarget->GetName(),lenReceiver);

							SENDPACKET2(pTarget,packet);
						}
					}
				}
				else if(scope == SCOPE_GUILD)
				{
					pTarget = GetPCMgr()->FindByCharID(iReceiverCharID);
					CLTAutoPtr<CPC> apPC(pTarget);
					if(pTarget)
					{
						if(!pTarget->ActionRestrict_IsAllowed(SSO_REQ_CHATGUILD)) // 2007.05.03 dhpark ±æµåÃ¤ÆÃº¸±â ¿É¼Ç °Ë»ç
						{
#ifdef _DEBUG
							DebugPrint("MG_CHAT_MSG_ROUTE : [%s]-->[%s] : Disable SSO_REQ_CHATGUILD \n",szSenderName,pTarget->GetName());
#endif
						}
						else
						{
							SENDPACKET2(pTarget,packet);
						}
					}
				}
				else if(scope == SCOPE_TEAM)
				{
					pTarget = GetPCMgr()->FindByCharID(iReceiverCharID);
					CLTAutoPtr<CPC> apPC(pTarget);
					if(pTarget)
					{
						if(!pTarget->ActionRestrict_IsAllowed(SSO_REQ_CHATTEAM)) // 2007.07.02 dhpark ÆÀÃ¤ÆÃº¸±â ¿É¼Ç °Ë»ç
						{
#ifdef _DEBUG
							DebugPrint("MG_CHAT_MSG_ROUTE : [%s]-->[%s] : Disable SSO_REQ_CHATGUILD \n",szSenderName,pTarget->GetName());
#endif
						}
						else
						{
							packet << iSenderCharID;
							SENDPACKET2(pTarget,packet);
						}
					}
				}
				else // Ä£±¸
				{
					for(int i=0;i<(int)uReceiverCount;++i)
					{
						pTarget = GetPCMgr()->FindByCharID(uiCharIDs[i]);
						CLTAutoPtr<CPC> apPC(pTarget);
						if(pTarget)
						{
							if(pTarget->GetBlockList().IsBlocked(szSenderName))
							{
#ifdef _DEBUG
								DebugPrint("MG_CHAT_MSG_ROUTE : [%s]-->[%s] : BLOCKED\n",pTarget->GetName(),pTarget->GetName());
#endif
							}
							else if(!pTarget->ActionRestrict_IsAllowed(SSO_REQ_CHATFRIEND)) // 2007.02.26 dhpark Ä£±¸Ã¤ÆÃº¸±â ¿É¼Ç °Ë»ç
							{
#ifdef _DEBUG
								DebugPrint("MG_CHAT_MSG_ROUTE : [%s]-->[%s] : Disable SSO_REQ_CHATFRIEND \n",pTarget->GetName(),pTarget->GetName());
#endif
							}
							else
							{
								SENDPACKET2(pTarget,packet);
							}
						}
					}
				}
			}
			break;
	
		case MG_CHAT_MSG_ROUTE_CHANNEL:
			{
				GLOBAL_STRING_ID iMsgID = 0;						// GLOBAL_STRING.LDT »óÀÇ ¸Þ¼¼Áö¸¦ itemID °ª
				BROADCAST_SCOPE	scope = (BROADCAST_SCOPE)0;			// ºê·ÎµåÄ³½ºÆÃ ¹üÀ§
				UINT8 nMsg = 0;
				DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);
				UINT8 lenSender = 0;
				DECLARE_VAR(TCHAR,szSenderName,MAX_LEN_NAME);
				UINT8 uiFontColor = 0;								// CHAT_COLOR.LDT::ItemID
				UINT8 uiOptions = 0;								// reserved for FontSize,FontType
				UINT16 iChannelID = 0;

				GETVALUE(iMsgID);
				GETVALUE(scope);
				GETVALUE(uiFontColor);
				GETVALUE(uiOptions);

				GETVALUE(nMsg);
				nMsg = min(nMsg,MAX_CHATMSG_LEN);
				GETDATA(szMsg,nMsg);

				GETVALUE(lenSender);
				lenSender = min(lenSender,LEN_NAME);
				GETDATA(szSenderName,lenSender);
				GETVALUE(iChannelID);
#ifdef __ADD_CHATROOM
				CHATROOM_INFO stChatRoomInfo = {0, };
				if(SCOPE_CHATROOM_ADVERT == scope)
					GETDATA(&stChatRoomInfo, sizeof(CHATROOM_INFO));
#endif
				GU_ID guidSender = 0;			// ¸ð¸§. ¼Û½ÅÀÚ Á¤º¸

				// Ã¤ÆÃ ¸Þ¼¼Áö ÁØºñ
				//{
				CPacketComposer packet(CHAT_SC_MSG);
				packet << (GLOBAL_STRING_ID)iMsgID;
				if(nMsg > 0)
				{
					packet << (BROADCAST_SCOPE) scope;
					packet << uiFontColor << uiOptions;
					packet << nMsg;										// ¸Þ¼¼Áö Á¤º¸
					packet.PushBack(szMsg,(USHORT)nMsg);

					packet << guidSender;								// ¼Û½ÅÀÚ Á¤º¸
					packet << lenSender;
					packet.PushBack(szSenderName,(USHORT)lenSender);
					packet << iChannelID;
#ifdef __ADD_CHATROOM
					if(SCOPE_CHATROOM_ADVERT == scope)
						packet.PushBack(&stChatRoomInfo, sizeof(CHATROOM_INFO));
#endif
				}

				GetPCMgr()->BroadcastPacket(packet);
				
			}
			break;

		case MG_CHAT_MSG_ROUTE_CHANNEL_MONEY:
			{
				GLOBAL_STRING_ID iMsgID = 0;						// GLOBAL_STRING.LDT »óÀÇ ¸Þ¼¼Áö¸¦ itemID °ª
				BROADCAST_SCOPE	scope = (BROADCAST_SCOPE)0;			// ºê·ÎµåÄ³½ºÆÃ ¹üÀ§
				UINT8 nMsg = 0;
				DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);
				UINT8 lenSender = 0;
				DECLARE_VAR(TCHAR,szSenderName,MAX_LEN_NAME);
				UINT8 uiFontColor = 0;								// CHAT_COLOR.LDT::ItemID
				UINT8 uiOptions = 0;								// reserved for FontSize,FontType
				UINT16 iChannelID = 0;
				ITEMID useitemID = 0;

				GETVALUE(iMsgID);
				GETVALUE(scope);
				GETVALUE(uiFontColor);
				GETVALUE(uiOptions);
				GETVALUE(useitemID);

				GETVALUE(nMsg);
				nMsg = min(nMsg,MAX_CHATMSG_LEN);
				GETDATA(szMsg,nMsg);

				GETVALUE(lenSender);
				lenSender = min(lenSender,LEN_NAME);
				GETDATA(szSenderName,lenSender);
				GETVALUE(iChannelID);

				GU_ID guidSender = 0;			// ¸ð¸§. ¼Û½ÅÀÚ Á¤º¸

				// Ã¤ÆÃ ¸Þ¼¼Áö ÁØºñ
				//{
				CPacketComposer packet(CHAT_SC_MSG_MONEY);
				packet << (GLOBAL_STRING_ID)iMsgID;
				if(nMsg > 0)
				{
					packet << (BROADCAST_SCOPE) scope;
					packet << uiFontColor << uiOptions;
					packet << useitemID;
					packet << nMsg;										// ¸Þ¼¼Áö Á¤º¸
					packet.PushBack(szMsg,(USHORT)nMsg);

					packet << guidSender;								// ¼Û½ÅÀÚ Á¤º¸
					packet << lenSender;
					packet.PushBack(szSenderName,(USHORT)lenSender);
					packet << iChannelID;
				}

				GetPCMgr()->BroadcastPacket(packet);
			}
			break;

		case MG_CHAT_MSG_PCINFO:
			{
				GLOBAL_STRING_ID iMsgID = 0;						// GLOBAL_STRING.LDT »óÀÇ ¸Þ¼¼Áö¸¦ itemID °ª
				BROADCAST_SCOPE	scope = (BROADCAST_SCOPE)0;			// ºê·ÎµåÄ³½ºÆÃ ¹üÀ§
				UINT8 nMsg			= 0;
				DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);
				UINT8 uiFontColor	= 0;								// CHAT_COLOR.LDT::ItemID
				UINT8 uiOptions		= 0;								// reserved for FontSize,FontType
				UINT16 iChannelID	= 0;
				ITEMID useitemID	= 0;
				UINT16	uItemCount	= 0;
				UINT16  uChannelID	= 0;

				CHARACTER_INFO2 pcinfo;
				memset(&pcinfo, 0, sizeof(pcinfo));

				GETVALUE(iMsgID);
				GETVALUE(scope);
				GETVALUE(uiFontColor);
				GETVALUE(uiOptions);
				GETVALUE(useitemID);
				GETDATA(&pcinfo, sizeof(pcinfo));
				
				GETVALUE(uItemCount);
				if (uItemCount > MAX_FIGURE_SIZE + MAX_EQUIP_SIZE + MAX_FASHION_SIZE + MAX_EFFECT_SIZE)
				{
					break;
				}
				FIGURE_ITEM tFigureItemList[MAX_FIGURE_SIZE + MAX_EQUIP_SIZE + MAX_FASHION_SIZE + MAX_EFFECT_SIZE] ;
				GETDATA(tFigureItemList, uItemCount * sizeof(FIGURE_ITEM));
				
				GETVALUE(nMsg);
				nMsg = min(nMsg,MAX_CHATMSG_LEN);
				GETDATA(szMsg,nMsg);
				
				GETVALUE(uChannelID);

				CPacketComposer packet(CHAT_SC_MSG_PCINFO);
				packet << (GLOBAL_STRING_ID)iMsgID;
				if (nMsg > 0)
				{
					packet << (BROADCAST_SCOPE) scope;
					packet << uiFontColor << uiOptions;
					packet << useitemID;
					packet.PushBack(&pcinfo, sizeof(pcinfo));
					packet << uItemCount;
					packet.PushBack(tFigureItemList, uItemCount * sizeof(FIGURE_ITEM));
					packet << nMsg;
					packet.PushBack(szMsg,(USHORT)nMsg);
					packet << uChannelID;
				}
				GetPCMgr()->BroadcastPacket(packet);
			}
			break;
		// ±Ó¼Ó¸»ÀÌ³ª Ä£±¸ Ã¤ÆÃÈÄ ÇØ´ç ¼Û½ÅÀÚ¿¡°Ô replyÇÏ±â À§ÇÑ ¿ëµµ·Î, MS --> CH --> Sender
		case MG_CHAT_MSG_ROUTE_REPLY_TO_SENDER:
			{
				GLOBAL_STRING_ID itemID = 0;						// GLOBAL_STRING.LDT »óÀÇ ¸Þ¼¼Áö¸¦ itemID °ª
				BROADCAST_SCOPE	scope = (BROADCAST_SCOPE)0;			// ºê·ÎµåÄ³½ºÆÃ ¹üÀ§
				UINT8 nMsg = 0;
				DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);
				UINT8 lenSender = 0;
				DECLARE_VAR(TCHAR,szSenderName,MAX_LEN_NAME);
				UINT8 uiFontColor = 0;								// CHAT_COLOR.LDT::ItemID
				UINT8 uiOptions = 0;								// reserved for FontSize,FontType

				// for SCOPE_WHISPER
				UINT8			lenReceiver = 0;
				DECLARE_VAR(TCHAR,szReceiverName,MAX_LEN_NAME);

				GETVALUE(itemID);
				GETVALUE(scope);
				GETVALUE(uiFontColor);
				GETVALUE(uiOptions);

				GETVALUE(nMsg);
				nMsg = min(nMsg,MAX_CHATMSG_LEN);
				GETDATA(szMsg,nMsg);

				GETVALUE(lenSender);
				lenSender = min(lenSender,LEN_NAME);
				GETDATA(szSenderName,lenSender);

				if(scope == SCOPE_WHISPER)
				{
					GETVALUE(lenReceiver);
					lenReceiver = min(lenReceiver,LEN_NAME);
					if(lenReceiver > 0)
						GETDATA(szReceiverName,lenReceiver);
				}
				else
				{
					//continue;
				}

				GU_ID guidSender = 0;			// ¸ð¸§. ¼Û½ÅÀÚ Á¤º¸

				// Ã¤ÆÃ ¸Þ¼¼Áö ÁØºñ
				//{
					CPacketComposer packet(CHAT_SC_MSG);
					packet << (GLOBAL_STRING_ID)itemID;
					if(nMsg > 0)
					{
						packet << (BROADCAST_SCOPE) scope;
						packet << uiFontColor << uiOptions;
						packet << nMsg;										// ¸Þ¼¼Áö Á¤º¸
						packet.PushBack(szMsg,(USHORT)nMsg);

						packet << guidSender;								// ¼Û½ÅÀÚ Á¤º¸
						packet << lenSender;
						packet.PushBack(szSenderName,(USHORT)lenSender);
					}
					else
						break;
				//}

				// ¼Û½ÅÀÚ¿¡°Ô replyÇÔ
				CPC* pTarget = GetPCMgr()->Find(szSenderName);	
				CLTAutoPtr<CPC> apPC(pTarget);
				if(pTarget)
				{
					if(scope == SCOPE_WHISPER)
					{
						packet << pTarget->GetGUID();
						UINT8 lenReceiver = _tcslen(szReceiverName);
						packet << lenReceiver;
						packet.PushBack(szReceiverName,lenReceiver);
						SENDPACKET2(pTarget,packet);
					}
					else if(scope == SCOPE_FRIENDLIST) // 2007.02.27 dhpark ¿É¼Ç¿¡ µû¸¥ Ä£±¸Ã¤ÆÃ ÀÀ´ä¹«½Ã
					{
						if(0 != itemID || pTarget->ActionRestrict_IsAllowed(SSO_REQ_CHATFRIEND))
						{
							SENDPACKET2(pTarget,packet);
						}
					}
					else
					{
						SENDPACKET2(pTarget,packet);
					}
				}
			}
			break;

		case MG_MAILBOX_NEWMAIL:
			{
				USERID						uiReceiverUserID = 0;
				CHARID						uiReceiverCharID = 0;
				MAIL_HEADER_ATTACHMENT_SS	mailHeaderInfo;				
				memset(&mailHeaderInfo,0,sizeof(MAIL_HEADER_ATTACHMENT_SS));

				GETVALUE(uiReceiverUserID);
				GETVALUE(uiReceiverCharID);
				GETDATA(&mailHeaderInfo,sizeof(MAIL_HEADER_ATTACHMENT_SS));

				CONTAINER_ITEM	containerItem;
				memset(&containerItem,0,sizeof(containerItem));

				GETDATA(&containerItem,sizeof(CONTAINER_ITEM));

				CPC* pTarget = GetPCMgr()->FindByCharID(uiReceiverCharID);
				CLTAutoPtr<CPC> apPC(pTarget);
				if(pTarget)
				{
					GLOBAL_STRING_ID iError = 0;

					CPacketComposer packet(MAILBOX_SC_NEWMAIL);
					packet << iError;

					UINT8 nMailCount = 1;				// »õ·Î ¼ö½ÅÇÑ ¸ÞÀÏ °¹¼ö (ÇöÀç´Â Ç×»ó 1)
					UINT8 uiSubjectLen = _tcslen(mailHeaderInfo.szSubject) +1;

					packet << nMailCount;
					packet.PushBack(&mailHeaderInfo,sizeof(MAIL_HEADER_ATTACHMENT));
					packet << uiSubjectLen;
					packet.PushBack(&mailHeaderInfo.szSubject,uiSubjectLen);
					packet.PushBack(&containerItem,sizeof(CONTAINER_ITEM));
					SENDPACKET2(pTarget,packet);
				}
			}
			break;

		case MG_COMMAND_CHEAT_WHERE_REQ:
			{
				DECLARE_VAR(TCHAR,szActorCharName,MAX_LEN_NAME);
				DECLARE_VAR(TCHAR,szTargetCharName,MAX_LEN_NAME);
				bool bResp = false;
				int iWhereID = 0;
				UINT32 uiSeq = 0;

				GETDATA(szActorCharName,LEN_NAME+1);
				GETDATA(szTargetCharName,LEN_NAME+1);
				GETVALUE(bResp);
				GETVALUE(iWhereID);
				GETVALUE(uiSeq);

				RESULTCODE resultCode = LT_ERROR_NOT_FOUND; 

				CPC* pTarget = GetPCMgr()->Find(szTargetCharName);				

				CPacketComposer packet(GM_COMMAND_CHEAT_WHERE_REQ);
			
				///Ä¿±êÎªGMÕÊºÅ£¬²»·µ»Ø
				if(pTarget && pTarget->CheckPermission(CHEAT_CS_COMMAND))
				{
					pTarget = NULL;
				}

				if (pTarget)
				{
					resultCode = LT_NO_ERROR;
				}

				packet << (RESULTCODE)resultCode;
				packet.PushBack(szActorCharName, LEN_NAME+1);
				packet.PushBack(szTargetCharName, LEN_NAME+1);
				packet.PushBack(&bResp, sizeof(bool));
				packet << iWhereID;
				packet << uiSeq;

				if (pTarget)
				{
					packet << (UINT)pTarget->GetStageID();
					packet << (UINT)pTarget->GetMapGroupID();
					packet << (UINT)pTarget->GetPosX();
					packet << (UINT)pTarget->GetPosY();
				}

				pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());

				///Í¨Öª±»ËÑË÷Íæ¼Ò
				if (bResp && pTarget)
				{
					CPacketComposer packet(ITEM_SC_WHERE);
					packet << (GLOBAL_STRING_ID)LT_NO_ERROR; // ¼º°ø
					packet << (int)0;
					packet << uiSeq;
					packet << (UINT8)1;
					packet.PushBack(szActorCharName, LEN_NAME+1);
					packet.PushBack(szTargetCharName, LEN_NAME+1);

					SENDPACKET2(pTarget, packet);
				}
			}
			break;

		case MG_COMMAND_CHEAT_WHERE:
			{
				RESULTCODE	resultCode = 0;
				SERVER_ID	uiServerID = 0;
				UINT32		uiStageID = 0;
				UINT32		uiMapGroupID = 0;
				UINT32		uiMapID = 0;
				UINT32		uiPosX = 0;
				UINT32		uiPosY = 0;
				bool		bResp = false;
				int			iWhereID=0;
				UINT32		uiSeq = 0;

				DECLARE_VAR(TCHAR,szActorCharName,MAX_LEN_NAME);
				DECLARE_VAR(TCHAR,szTargetCharName,MAX_LEN_NAME);

				GETVALUE(resultCode);
				GETDATA(szActorCharName,LEN_NAME+1);
				GETDATA(szTargetCharName,LEN_NAME+1);
				GETVALUE(bResp);
				GETVALUE(iWhereID);
				GETVALUE(uiSeq);

				UINT8 uiOnline = 0;

				CPC* pActor= GetPCMgr()->Find(szActorCharName);
				CLTAutoPtr<CPC> apPC(pActor);
				
				if(pActor)
				{
					TCHAR szMsg[MAX_CHATMSG_LEN+1] = {0,};
					if(resultCode == 0)
					{
						GETVALUE(uiServerID);
						GETVALUE(uiStageID);
						GETVALUE(uiMapGroupID);
						GETVALUE(uiPosX);
						GETVALUE(uiPosY);

						uiOnline = 1;

						_stprintf(szMsg,"[%s] SID=[%d] [%d,%d] posX=[%d] posY=[%d]",
							szTargetCharName,uiServerID,uiStageID,uiMapGroupID,uiPosX,uiPosY);
					}
					else
					{
						_stprintf(szMsg,"[%s] : NOT FOUND!!!",szTargetCharName);
					}

					if (bResp)
					{
						if (resultCode == NOERROR)
						{
							if (pActor->CheckDestoryWhereItem(iWhereID))
							{
								CPacketComposer packet(ITEM_SC_WHERE);
								packet << (GLOBAL_STRING_ID)resultCode; // ¼º°ø
								packet << iWhereID;
								packet << uiSeq;
								packet << uiOnline;
								packet.PushBack(szActorCharName, LEN_NAME+1);
								packet.PushBack(szTargetCharName, LEN_NAME+1);
								packet << (UINT16)uiServerID;
								packet << (UINT)uiStageID;
								packet << (UINT)uiMapGroupID;
								packet << (UINT)uiPosX;
								packet << (UINT)uiPosY;

								SENDPACKET2(pActor, packet);
							}
							else
							{
								CPacketComposer packet(ITEM_SC_WHERE);
								packet << (GLOBAL_STRING_ID)ErrNotExistItem; // ¼º°ø
								packet << iWhereID;
								packet << uiSeq;
								packet << uiOnline;
								packet.PushBack(szActorCharName, LEN_NAME+1);
								packet.PushBack(szTargetCharName, LEN_NAME+1);
								SENDPACKET2(pActor, packet);
							}
						}
						else
						{
							pActor->CleanWhereItemInfo(iWhereID, true);
							CPacketComposer packet(ITEM_SC_WHERE);
							packet << (GLOBAL_STRING_ID)LT_ERROR_NOT_FOUND; // ¼º°ø
							packet << iWhereID;
							packet << uiSeq;
							packet << uiOnline;
							packet.PushBack(szActorCharName, LEN_NAME+1);
							packet.PushBack(szTargetCharName, LEN_NAME+1);
							SENDPACKET2(pActor, packet);
						}

					}
					else
					{
						if (NULL != pActor)
						{
							CPCMain::SendMsg(pActor,SCOPE_SYSTEMMSG,szMsg);
						}
					}
				}
			}
			break;

		// ÀÏ¹Ý ±æµåÁ¤º¸
		//GUILD_MG_GUILD_COMMON,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		// GUILD_COMMON		stGuildCommon;						// ÀÏ¹Ý ±æµåÁ¤º¸
		case GUILD_MG_GUILD_COMMON:
			{
				INSTANCE_ID			ActPCIID = 0;						// ¿äÃ»ÀÚÀÇ InstanceID
				GLOBAL_STRING_ID	ErrorID = 0;						// ¿¡·¯¾ÆÀÌµð
				GUILD_COMMON		stGuildCommon;						// ÀÏ¹Ý ±æµåÁ¤º¸
				memset(&stGuildCommon, 0, sizeof(GUILD_COMMON));

				GETVALUE(ActPCIID);
				GETVALUE(ErrorID);
				if(0 == ErrorID) // ¼º°øÀÌ¸é
				{
					GETDATA(&stGuildCommon, sizeof(GUILD_COMMON));
				}

				CPC* pActPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_GUILD_COMMON) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
					SC_ERROR(szError);
					return;
				}

				CPCMain::SendPacket_GUILD_SC_GUILD_COMMON(pActPC, ErrorID, &stGuildCommon);
			}
			break;

		// ±æµå ¸â¹ö ¸®½ºÆ®
		//GUILD_MG_MEMBERLIST,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		// INT32			iMemberCnt;							// ±æµå ¸â¹ö¼ö
		// GUILD_MEMBER		stGuildMember;						// ±æµå ¸â¹öÁ¤º¸
		// ...
		case GUILD_MG_MEMBERLIST:
			{
				INSTANCE_ID			ActPCIID = 0;						// ¿äÃ»ÀÚÀÇ InstanceID
				GLOBAL_STRING_ID	ErrorID = 0;						// ¿¡·¯¾ÆÀÌµð
				INT32				iMemberCnt = 0;
				GUILD_MEMBER		arrGuildMember[GUILD_MAX_MEMBERLIST_PERPACKET];
				memset(arrGuildMember, 0, sizeof(GUILD_MEMBER)*GUILD_MAX_MEMBERLIST_PERPACKET);
				
				GETVALUE(ActPCIID);
				GETVALUE(ErrorID);
				if(0 == ErrorID) // ¼º°øÀÌ¸é
				{
					GETVALUE(iMemberCnt);
					for(int i= 0; i<iMemberCnt; i++)
					{
						GETDATA(&arrGuildMember[i], sizeof(GUILD_MEMBER));
					}
				}

				CPC* pActPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_MEMBERLIST) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
					SC_ERROR(szError);
					return;
				}

				CPCMain::SendPacket_GUILD_SC_MEMBERLIST(pActPC, ErrorID, iMemberCnt, arrGuildMember);
			}
			break;

		// ±æµå »ý¼ºÀ» À§ÇÑ ±æµå¸í ¿¹¾à(µ¿ÀÏÇÑ ±æµå¸íÀÌ ÀÖ´ÂÁö °Ë»ç)
		//GUILD_MG_RESERVENAME,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		// GUILD			stGuild;							// Å¬¶óÀÌ¾ðÆ®°¡ º¸³½ ±æµåÁ¤º¸
		case GUILD_MG_RESERVENAME:
			{
				INSTANCE_ID			ActPCIID = 0;						// ¿äÃ»ÀÚÀÇ InstanceID
				GLOBAL_STRING_ID	ErrorID = 0;						// ¿¡·¯¾ÆÀÌµð
				GUILD				stGuild;							// Å¬¶óÀÌ¾ðÆ®°¡ º¸³½ ±æµåÁ¤º¸
				memset(&stGuild, 0, sizeof(GUILD));
				
				GETVALUE(ActPCIID);
				GETVALUE(ErrorID);
				if(0 == ErrorID) // ¼º°øÀÌ¸é
				{
					GETDATA(&stGuild, sizeof(GUILD));
				}

				CPC* pActPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_RESERVENAME) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
					SC_ERROR(szError);

					if(0 == ErrorID) // ¼º°øÀÌ¸é
					{
						CPCMain::SendPacket_GUILD_GM_CREATE(pActPC, &stGuild, 0); // ¿¹¾àµÈ ±æµå¸í Á¦°Å
					}
					return;
				}

				if(0 != ErrorID) // ½ÇÆÐ¸é
				{
					// ºí·Ï»óÅÂ¸¦ ÇØÁ¦ÇÕ´Ï´Ù.
					pActPC->UnsetBlock();
					CPCMain::SendPacket_GUILD_SC_CREATE(pActPC, ErrorID);
					return;
				}
				
				// ÀÌÇÏ´Â ¼º°øÀÎ °æ¿ì
				// ±æµåÁ¤º¸°Ë»ç
				GUILDINFO* pGuildInfo = GetGuildInfoList()->Find(stGuild.byGType, stGuild.byGRank);
				if(!pGuildInfo)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_RESERVENAME) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d], byGType = %d, byGRank = %d \n", pActPC->GetName(), pActPC->GetCharID(), stGuild.byGType, stGuild.byGRank);
					SC_ERROR(szError);

					// ºí·Ï»óÅÂ¸¦ ÇØÁ¦ÇÕ´Ï´Ù.
					pActPC->UnsetBlock();
					CPCMain::SendPacket_GUILD_GM_CREATE(pActPC, &stGuild, 0); // ¿¹¾àµÈ ±æµå¸í Á¦°Å
					CPCMain::SendPacket_GUILD_SC_CREATE(pActPC, DEFAULT_ERROR_ID);
					return;
				}
				
				// Guild Create Require °Ë»ç
				if(pActPC->CheckRequire(pGuildInfo->arrRequire_Create, pGuildInfo->iTotalCnt_Require_Create) < LT_COMMAND_NO_ERR)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_RESERVENAME) -- if(pActPC->CheckRequire() < LT_COMMAND_NO_ERR) \n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d], byGType = %d, byGRank = %d \n", pActPC->GetName(), pActPC->GetCharID(), stGuild.byGType, stGuild.byGRank);
					SC_ERROR(szError);
					
					// ºí·Ï»óÅÂ¸¦ ÇØÁ¦ÇÕ´Ï´Ù.
					pActPC->UnsetBlock();
					CPCMain::SendPacket_GUILD_GM_CREATE(pActPC, &stGuild, 0); // ¿¹¾àµÈ ±æµå¸í Á¦°Å
					CPCMain::SendPacket_GUILD_SC_CREATE(pActPC, DEFAULT_ERROR_ID);
					return;
				}
				
				// »èÁ¦¾ÆÀÌÅÛÀÇ DBÁ¤º¸¸¦ ¼¼ÆÃÇÕ´Ï´Ù. ¾ÆÀÌÅÛ°Ë»ç, ½½·Ô°Ë»ç
				int iDBPCDelItemCnt = 0;
				DBPCItem arrDBPCDelItem[GUILD_MAX_CONSUMPTION_ITEM_CREATE];
				ZeroMemory(arrDBPCDelItem, sizeof(DBPCItem)*GUILD_MAX_CONSUMPTION_ITEM_CREATE);
				if(!CPCMain::MakeConsumptionItemForCreateGuild(pActPC, pGuildInfo, &iDBPCDelItemCnt, arrDBPCDelItem))
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_RESERVENAME) -- if(!CPCMain::MakeConsumptionItemForCreateGuild()) \n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d], byGType = %d, byGRank = %d \n", pActPC->GetName(), pActPC->GetCharID(), stGuild.byGType, stGuild.byGRank);
					SC_ERROR(szError);
					
					// ºí·Ï»óÅÂ¸¦ ÇØÁ¦ÇÕ´Ï´Ù.
					pActPC->UnsetBlock();
					CPCMain::SendPacket_GUILD_GM_CREATE(pActPC, &stGuild, 0); // ¿¹¾àµÈ ±æµå¸í Á¦°Å
					CPCMain::SendPacket_GUILD_SC_CREATE(pActPC, DEFAULT_ERROR_ID);
					return;
				}

				// ³²Àºµ· ¼³Á¤
				INT64 iRemainEly = pActPC->GetMoney() - pGuildInfo->iCreateEly;
#ifdef __USE_SAFE_ELY
				if(UNSAFE_ELY(iRemainEly))			// 2008/01/25 by Hoony0109 - ¿¤¸® °ËÁõ.
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_RESERVENAME) -- if(UNSAFE_ELY(iRemainEly)) \n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d], byGType = %d, iRemainEly = %d \n", pActPC->GetName(), pActPC->GetCharID(), iRemainEly);
					SC_ERROR(szError);

					// ºí·Ï»óÅÂ¸¦ ÇØÁ¦ÇÕ´Ï´Ù.
					pActPC->UnsetBlock();
					CPCMain::SendPacket_GUILD_GM_CREATE(pActPC, &stGuild, 0); // ¿¹¾àµÈ ±æµå¸í Á¦°Å
					CPCMain::SendPacket_GUILD_SC_CREATE(pActPC, DEFAULT_ERROR_ID);
					return;
				}
#endif

				// Á÷Ã¥ ¼³Á¤. ´ç¿¬ÇÏ°Ô ±æ¸¶
				UINT8 byGrade = (UINT8)GUILD_GRADE_MASTER;

				CPCMain::SendPacket_GUILD_SD_CREATE(pActPC, byGrade, &stGuild, iRemainEly, iDBPCDelItemCnt, arrDBPCDelItem);
			}
			break;

		// ±æµå ÆÄ±«
		//GUILD_MG_DESTROY,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		case GUILD_MG_DESTROY:
			{
				INSTANCE_ID			ActPCIID = 0;						// ¿äÃ»ÀÚÀÇ InstanceID
				GLOBAL_STRING_ID	ErrorID = 0;						// ¿¡·¯¾ÆÀÌµð

				GETVALUE(ActPCIID);
				GETVALUE(ErrorID);

				CPC* pActPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_DESTROY) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
					SC_ERROR(szError);
					return;
				}

				if(0 == ErrorID) // ¼º°øÀÌ¸é
				{
					// ·Î±×
					CPCMain::Log_Char_Etc(pActPC,COSPPacket4Log::LOG_CHAR_ETC::GUILD_DELETE,NULL,pActPC->GetGuild()->iGNum);

					// ±æµåÁ¤º¸ »èÁ¦
					memset(pActPC->GetGuild(), 0, sizeof(PCGUILD));
				}

				CPCMain::SendPacket_GUILD_SC_DESTROY(pActPC, ErrorID);
			}
			break;

		// ±æµå ½½·Î°Ç ¼öÁ¤(¼º°ø½Ã ±æµå¿øµé¿¡°Ô ¼öÁ¤ÇÏ¿´´Ù°í ¾Ë·Á¾ßÇÔ)
		//GUILD_MG_UPDATE_SLOGAN,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		case GUILD_MG_UPDATE_SLOGAN:
			{
				INSTANCE_ID			ActPCIID = 0;						// ¿äÃ»ÀÚÀÇ InstanceID
				GLOBAL_STRING_ID	ErrorID = 0;						// ¿¡·¯¾ÆÀÌµð

				GETVALUE(ActPCIID);
				GETVALUE(ErrorID);

				CPC* pActPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_UPDATE_SLOGAN) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
					SC_ERROR(szError);
					return;
				}

				CPCMain::SendPacket_GUILD_SC_UPDATE_SLOGAN(pActPC, ErrorID);
			}
			break;

		// ¸â¹öÁ¤º¸º¯°æ ¸Þ¼¼Áö
		//GUILD_MG_MSG_MEMBER,
		// INT32			iCharID;							// ¸Þ¼¼Áö¸¦ ¹ÞÀ» PCÀÇ DBNum
		// UINT8			byMemberMsgType;					// ¸â¹ö¸Þ¼¼ÁöÅ¸ÀÔ(0:°¡ÀÔ, 1:Å»Åð, 2:°­Åð, 3:Á÷À§º¯µ¿, 4:·Î±×ÀÎ, 5:·Î±×¾Æ¿ô)
		// GUILD_MEMBER		stGuildMember;						// ¸â¹öÁ¤º¸
		case GUILD_MG_MSG_MEMBER:
			{
				INT32			iCharID;							// ¸Þ¼¼Áö¸¦ ¹ÞÀ» PCÀÇ DBNum
				UINT8			byMemberMsgType;					// ¸â¹ö¸Þ¼¼ÁöÅ¸ÀÔ(0:°¡ÀÔ, 1:Å»Åð, 2:°­Åð, 3:Á÷À§º¯µ¿, 4:·Î±×ÀÎ, 5:·Î±×¾Æ¿ô)
				GUILD_MEMBER	stGuildMember;						// ¸â¹öÁ¤º¸

				GETVALUE(iCharID);
				GETVALUE(byMemberMsgType);
				GETDATA(&stGuildMember, sizeof(GUILD_MEMBER));

				CPC* pActPC = GetPCMgr()->FindByCharID(iCharID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					//char szError[512] = {0,};
					//sprintf(szError, "DispatchPacketChunk(GUILD_MG_MSG_MEMBER) -- if(!pActPC) \n");
					//SC_ERROR(szError);
					//sprintf(szError, "    iCharID = %u, byMemberMsgType = %d \n", iCharID, byMemberMsgType);
					//SC_ERROR(szError);
					return;
				}

				CPCMain::SendPacket_GUILD_SC_MSG_MEMBER(pActPC, byMemberMsgType, &stGuildMember);
			}
			break;

		// ±æµåÁ¤º¸º¯°æ ¸Þ¼¼Áö
		//GUILD_MG_MSG_GUILD,
		// INT32			iCharID;							// ¸Þ¼¼Áö¸¦ ¹ÞÀ» PCÀÇ DBNum
		// UINT8			byGuildMsgType;						// ±æµå¸Þ¼¼ÁöÅ¸ÀÔ(0:½½·Î°Çº¯°æ, 1:·©Å©º¯°æ)
		// GUILD_COMMON		stGuildCommon;						// ÀÏ¹ÝÀûÀÎ ±æµåÁ¤º¸
		case GUILD_MG_MSG_GUILD:
			{
				INT32			iCharID;							// ¸Þ¼¼Áö¸¦ ¹ÞÀ» PCÀÇ DBNum
				UINT8			byGuildMsgType;						// ±æµå¸Þ¼¼ÁöÅ¸ÀÔ(0:½½·Î°Çº¯°æ, 1:·©Å©º¯°æ)
				GUILD_COMMON	stGuildCommon;						// ÀÏ¹ÝÀûÀÎ ±æµåÁ¤º¸

				GETVALUE(iCharID);
				GETVALUE(byGuildMsgType);
				GETDATA(&stGuildCommon, sizeof(GUILD_COMMON));

				CPC* pActPC = GetPCMgr()->FindByCharID(iCharID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_MSG_GUILD) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    iCharID = %u, byGuildMsgType = %d \n", iCharID, byGuildMsgType);
					SC_ERROR(szError);
					return;
				}

				// ±æµåÁ¤º¸¸¦ ¹ÞÀº±è¿¡ ¼³Á¤ÇÕ´Ï´Ù. ^^
				strcpy(pActPC->GetGuild()->szGSlogan, stGuildCommon.szGSlogan);
				pActPC->GetGuild()->uiCropID = stGuildCommon.uiCropID;
				pActPC->GetGuild()->uiRemainTime = stGuildCommon.uiRemainTime;
				pActPC->GetGuild()->uiNourishTime = stGuildCommon.uiNourishTime;
				pActPC->GetGuild()->uiHastenSumTime = stGuildCommon.uiHastenSumTime;

				CPCMain::SendPacket_GUILD_SC_MSG_GUILD(pActPC, byGuildMsgType, &stGuildCommon);
			}
			break;

		// ±æµåÃÊ´ë
		//GUILD_MG_REQUEST,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// char				szRcvCharName[LEN_NAME+1];			// ´ë»óÀÚÀÌ¸§
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		case GUILD_MG_REQUEST:
			{
				INSTANCE_ID			ActPCIID = 0;						// ¿äÃ»ÀÚÀÇ InstanceID
				char				szRcvCharName[LEN_NAME+1];			// ´ë»óÀÚÀÌ¸§
				GLOBAL_STRING_ID	ErrorID = 0;						// ¿¡·¯¾ÆÀÌµð

				GETVALUE(ActPCIID);
				GETDATA(szRcvCharName, LEN_NAME+1);
				GETVALUE(ErrorID);

				CPC* pActPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_REQUEST) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
					SC_ERROR(szError);
					return;
				}

				if(0 == ErrorID) // ¼º°øÀÌ¸é
				{
					CPC* pRcvPC = GetPCMgr()->Find(szRcvCharName);
					CLTAutoPtr<CPC> apRcvPC(pRcvPC);
					if(!pRcvPC)
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(GUILD_MG_REQUEST) -- if(!pRcvPC) \n");
						SC_ERROR(szError);
						sprintf(szError, "    szRcvCharName = %s \n", szRcvCharName);
						SC_ERROR(szError);
						// 27000033	±æµå °¡ÀÔ¿¡ ½ÇÆÐ Çß½À´Ï´Ù. Ã¤³ÎÀÌ °°Áö ¾Ê°Å³ª Á¢¼ÓÇÏÁö ¾ÊÀº Ä³¸¯ÅÍÀÔ´Ï´Ù. 
						CPCMain::SendPacket_GUILD_SC_REQUEST(pActPC, "", szRcvCharName, 27000033);
						return;
					}

					CPCMain::SendPacket_GUILD_SC_REQUEST(pRcvPC, pActPC->GetGuild()->szGName, pActPC->GetName(), 0);
				}
				else
				{
					CPCMain::SendPacket_GUILD_SC_REQUEST(pActPC, "", szRcvCharName, ErrorID);
				}
			}
			break;

		// ±æµåÂü¿©ÀÀ´ä
		//GUILD_MG_JOIN, // ¼º°ø½Ã ¸ðµç ±æµå¿ø¿¡°Ô °¡ÀÔ¸Þ¼¼Áö¸¦ º¸³¿
		// INSTANCE_ID		RcvPCIID;							// ÀÀ´äÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		// PCGUILD			stPCGuild;							// Ä³¸¯ÅÍ ±æµåÁ¤º¸
		case GUILD_MG_JOIN:
			{
				INSTANCE_ID			RcvPCIID;							// ÀÀ´äÀÚÀÇ InstanceID
				GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
				PCGUILD				stPCGuild;							// Ä³¸¯ÅÍ ±æµåÁ¤º¸

				GETVALUE(RcvPCIID);
				GETVALUE(ErrorID);
				if(0 == ErrorID) // ¼º°øÀÌ¸é
				{
					GETDATA(&stPCGuild, sizeof(PCGUILD));
				}

				CPC* pRcvPC = GetPCMgr()->Find(RcvPCIID);
				CLTAutoPtr<CPC> apRcvPC(pRcvPC);
				if(!pRcvPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_JOIN) -- if(!pRcvPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    RcvPCIID = %u, ErrorID = %u \n", RcvPCIID, ErrorID);
					SC_ERROR(szError);
					return;
				}

				if(0 == ErrorID) // ¼º°øÀÌ¸é
				{
					// ±æµåÁ¤º¸ ÀúÀå
					pRcvPC->SetGuild(&stPCGuild);
#ifdef __ADD_GUILD_RANKUP
					// ±æµå·©Å©¿¡ ÀÇÇÑ È¿°ú Àû¿ë
					CPCMain::SetStatusByGuild(pRcvPC);
#endif
				}

				CPCMain::SendPacket_GUILD_SC_JOIN(pRcvPC, ErrorID, &stPCGuild);
			}
			break;

		// ±æµåÅ»Åð
		//GUILD_MG_SECEDE, // ±æµå¿øµé¿¡°Ô´Â MS¸¦ ÅëÇØ¼­ ¾Ë¸²
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		case GUILD_MG_SECEDE:
			{
				INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
				GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð

				GETVALUE(ActPCIID);
				GETVALUE(ErrorID);

				CPC* pActPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_SECEDE) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
					SC_ERROR(szError);
					return;
				}

				if(0 == ErrorID) // ¼º°øÀÌ¸é
				{
#ifdef __ADD_GUILD_RANKUP
					// ±æµå·©Å©¿¡ ÀÇÇÑ È¿°ú Á¦°Å
					CPCMain::UnsetStatusByGuild(pActPC);
#endif
					// ±æµåÁ¤º¸ »èÁ¦
					memset(pActPC->GetGuild(), 0, sizeof(PCGUILD));
				}

				CPCMain::SendPacket_GUILD_SC_SECEDE(pActPC, ErrorID);
			}
			break;

		// ±æµå°­Åð
		//GUILD_MG_EXPEL, // °­Åð¿äÃ»ÀÚ¿¡°Ô °­Åð¿äÃ»¿¡ ´ëÇÑ ÀÀ´ä
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		case GUILD_MG_EXPEL:
			{
				INSTANCE_ID			ActPCIID;							// °­Åð¿äÃ»ÀÚÀÇ InstanceID
				GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð

				GETVALUE(ActPCIID);
				GETVALUE(ErrorID);

				CPC* pActPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_EXPEL) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
					SC_ERROR(szError);
					return;
				}

				CPCMain::SendPacket_GUILD_SC_EXPEL(pActPC, ErrorID);
			}
			break;

		// ±æµå°­Åð´çÇÔ
		//GUILD_MG_EXPEL_ME, // °­Åð´ë»óÀÚ¿¡°Ô °­ÅðµÇ¾úÀ½À» Åëº¸
		// INT32			iRcvCharID;							// °­Åð´ë»óÀÚÀÇ DBNum. PCÀÇ ÀÎ½ºÅÏÆ®¾ÆÀÌµð¸¦ ¾ËÁö ¸øÇÏ¹Ç·Î CharID¸¦ »ç¿ëÇÔ.
		case GUILD_MG_EXPEL_ME:
			{
				INT32			iRcvCharID;							// °­Åð´ë»óÀÚÀÇ DBNum. PCÀÇ ÀÎ½ºÅÏÆ®¾ÆÀÌµð¸¦ ¾ËÁö ¸øÇÏ¹Ç·Î CharID¸¦ »ç¿ëÇÔ.

				GETVALUE(iRcvCharID);

				CPC* pRcvPC = GetPCMgr()->FindByCharID(iRcvCharID);
				CLTAutoPtr<CPC> apRcvPC(pRcvPC);
				if(!pRcvPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_EXPEL_ME) -- if(!pRcvPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    iRcvCharID = %u \n", iRcvCharID);
					SC_ERROR(szError);
					return;
				}

				// ±æµå°Ë»ç
				if(0 == pRcvPC->GetGuild()->iGNum)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_EXPEL_ME) -- if(0 == pRcvPC->GetGuild()->iGNum) \n");
					SC_ERROR(szError);
					sprintf(szError, "    iRcvCharID = %u \n", iRcvCharID);
					SC_ERROR(szError);
					return;
				}

#ifdef __ADD_GUILD_RANKUP
				// ±æµå·©Å©¿¡ ÀÇÇÑ È¿°ú Á¦°Å
				CPCMain::UnsetStatusByGuild(pRcvPC);
#endif

				// ±æµåÁ¤º¸ »èÁ¦
				memset(pRcvPC->GetGuild(), 0, sizeof(PCGUILD));

				CPCMain::SendPacket_GUILD_SC_EXPEL_ME(pRcvPC);
			}
			break;

		// Á÷Ã¥º¯°æ
		//GUILD_MG_CHANGEGRADE, // Á÷Ã¥º¯°æ¿äÃ»ÀÚ¿¡°Ô Á÷Ã¥º¯°æ¿äÃ»¿¡ ´ëÇÑ ÀÀ´ä
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð(0ÀÌ¸é ¿¡·¯¾øÀ½)
		case GUILD_MG_CHANGEGRADE:
			{
				INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
				GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð(0ÀÌ¸é ¿¡·¯¾øÀ½)

				GETVALUE(ActPCIID);
				GETVALUE(ErrorID);

				CPC* pActPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHANGEGRADE) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
					SC_ERROR(szError);
					return;
				}

				CPCMain::SendPacket_GUILD_SC_CHANGEGRADE(pActPC, ErrorID);
			}
			break;

		// Á÷Ã¥º¯°æ´çÇÔ
		//GUILD_MG_CHANGEGRADE_ME, // Á÷Ã¥º¯°æ´ë»óÀÚ¿¡°Ô Á÷Ã¥º¯°æµÇ¾úÀ½À» Åëº¸
		// INT32			iRcvCharID;							// Á÷Ã¥º¯°æ´ë»óÀÚÀÇ DBNum. PCÀÇ ÀÎ½ºÅÏÆ®¾ÆÀÌµð¸¦ ¾ËÁö ¸øÇÏ¹Ç·Î CharID¸¦ »ç¿ëÇÔ.
		// UINT8			byGrade;							// º¯°æ Á÷Ã¥
		case GUILD_MG_CHANGEGRADE_ME:
			{
				INT32			iRcvCharID;							// Á÷Ã¥º¯°æ´ë»óÀÚÀÇ DBNum. PCÀÇ ÀÎ½ºÅÏÆ®¾ÆÀÌµð¸¦ ¾ËÁö ¸øÇÏ¹Ç·Î CharID¸¦ »ç¿ëÇÔ.
				UINT8			byGrade;							// º¯°æ Á÷Ã¥

				GETVALUE(iRcvCharID);
				GETVALUE(byGrade);

				CPC* pRcvPC = GetPCMgr()->FindByCharID(iRcvCharID);
				CLTAutoPtr<CPC> apRcvPC(pRcvPC);
				if(!pRcvPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHANGEGRADE_ME) -- if(!pRcvPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    iRcvCharID = %u \n", iRcvCharID);
					SC_ERROR(szError);
					return;
				}

				// ±æµå°Ë»ç
				if(0 == pRcvPC->GetGuild()->iGNum)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHANGEGRADE_ME) -- if(0 == pRcvPC->GetGuild()->iGNum) \n");
					SC_ERROR(szError);
					sprintf(szError, "    iRcvCharID = %u \n", iRcvCharID);
					SC_ERROR(szError);
					return;
				}

				// Á÷Ã¥º¯°æ
				pRcvPC->GetGuild()->byGrade = byGrade;

				CPCMain::SendPacket_GUILD_SC_CHANGEGRADE_ME(pRcvPC, byGrade);
			}
			break;

		// ±æµå±ÇÇÑÀ§ÀÓ. ±æµå¸Þ¼¼Áö¸¦ ±æµå¿øµé¿¡°Ô ºê·ÎµåÄ³½ºÆ®ÇÕ´Ï´Ù.(¿¹Àü±æ¸¶ Å»ÅðMSG & »õ±æ¸¶ ±ÇÇÑÀ§ÀÓMSG)
		//GUILD_MG_CHANGEMASTER,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
			// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		// INT32			iRcvCharID;							// ´ë»óÀÚÄ³¸¯ÅÍDBÅ°
		case GUILD_MG_CHANGEMASTER:
			{
				INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
				GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð(0ÀÌ¸é ¿¡·¯¾øÀ½)
				INT32				iRcvCharID;							// ´ë»óÀÚÄ³¸¯ÅÍDBÅ°

				GETVALUE(ActPCIID);
				GETVALUE(ErrorID);
				if(0 == ErrorID) // ¼º°øÀÌ¸é
				{
					GETVALUE(iRcvCharID);
				}

				CPC* pActPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHANGEMASTER) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
					SC_ERROR(szError);
					return;
				}

				if(0 == ErrorID) // ¼º°øÀÌ¸é
				{
#ifdef __ADD_GUILD_RANKUP
					// ±æµå·©Å©¿¡ ÀÇÇÑ È¿°ú Á¦°Å
					CPCMain::UnsetStatusByGuild(pActPC);
#endif
					// ±æµåÁ¤º¸ »èÁ¦
					memset(pActPC->GetGuild(), 0, sizeof(PCGUILD));
				}

				CPCMain::SendPacket_GUILD_SC_CHANGEMASTER(pActPC, ErrorID);

				if(0 == ErrorID) // ¼º°øÀÌ¸é
				{
					CPC* pRcvPC = GetPCMgr()->FindByCharID(iRcvCharID);
					CLTAutoPtr<CPC> apRcvPC(pRcvPC);
					if(!pRcvPC)
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHANGEMASTER) -- if(!pRcvPC) \n");
						SC_ERROR(szError);
						sprintf(szError, "    iRcvCharID = %d \n", iRcvCharID);
						SC_ERROR(szError);
						return;
					}

					// Á÷À§º¯°æ
					pRcvPC->GetGuild()->byGrade = (UINT8)GUILD_GRADE_MASTER;

					CPCMain::SendPacket_GUILD_SC_CHANGEMASTER_ME(pRcvPC);
				}
			}
			break;
			
		// ¹¦¸ñ½É±â. ¹¦¸ñ½É±â°¡ °¡´ÉÇÑÁö MS¿¡ ¹®ÀÇÇÕ´Ï´Ù.
		//GUILD_MG_CHECKPLANT,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT32			uiActIndunID;						// ¿äÃ»ÀÚÀÇ ÀÎ´ø¾ÆÀÌµð(ÀÎ´ø¾×¼Çºí·ÏÀ» ÇØÁ¦ÇÏ±â À§ÇØ¼­ ÇÊ¿äÇÔ)
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		// UINT32			uiCropID;							// ¹¦¸ñ¾ÆÀÌµð
		// TRASH_ITEM		stConsumeItem;						// ¼Ò¸ðµÇ´Â¾ÆÀÌÅÛ
		case GUILD_MG_CHECKPLANT:
			{
				INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
				UINT32				uiActIndunID;						// ¿äÃ»ÀÚÀÇ ÀÎ´ø¾ÆÀÌµð(ÀÎ´ø¾×¼Çºí·ÏÀ» ÇØÁ¦ÇÏ±â À§ÇØ¼­ ÇÊ¿äÇÔ)
				GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð(0ÀÌ¸é ¿¡·¯¾øÀ½)
				UINT32				uiCropID;							// ¹¦¸ñ¾ÆÀÌµð
				TRASH_ITEM			stConsumeItem;						// ¼Ò¸ðµÇ´Â¾ÆÀÌÅÛ

				GETVALUE(ActPCIID);
				GETVALUE(uiActIndunID);
				GETVALUE(ErrorID);
				if(0 == ErrorID) // ¼º°øÀÌ¸é
				{
					GETVALUE(uiCropID);
					GETDATA(&stConsumeItem, sizeof(TRASH_ITEM));
				}

				CPC* pActPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKPLANT) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
					SC_ERROR(szError);

					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				// ºí·Ï»óÅÂ¸¦ ÇØÁ¦ÇÕ´Ï´Ù. PCºí·ÏÀº ¹Ì¸® ÇØÁ¦ÇØµµ »ó°ü¾ø¾î¼­ ÇØÁ¦ÇÔ.
				// ÀÎ´ø¾×¼Çºí·ÏÀº ¸¶Áö¸·¿¡ ÇØÁ¦ÇÒ °ÍÀÓ.
				pActPC->UnsetBlock();

				if(0 != ErrorID) // ½ÇÆÐ¸é
				{
					CPCMain::SendPacket_GUILD_SC_PLANT(pActPC, ErrorID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}
				
				// ÀÌÇÏ´Â ¼º°øÀÎ °æ¿ì
				// ÀÎ´ø¾ÆÀÌµð°¡ °°ÀºÁö °Ë»ç
				if(pActPC->GetIndunID() != uiActIndunID)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKPLANT) -- if(pActPC->GetIndunID() != uiActIndunID) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, ErrorID = %u, uiActIndunID = %u, GetIndunID() = %u \n", ActPCIID, ErrorID, uiActIndunID, pActPC->GetIndunID());
					SC_ERROR(szError);

					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				// ¿äÃ»ÀÚ°¡ ±æµå¿¡ °¡ÀÔµÇ¾î ÀÖÁö ¾ÊÀºÁö °Ë»ç
				if(0 == pActPC->GetGuild()->iGNum)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKPLANT)() -- if(0 == pActPC->GetGuild()->iGNum) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], iGNum = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->iGNum);
					SC_ERROR(szError);

					// GLOBAL_STRING_ID: Áö±ÝÀº ±× ÀÏÀ» ÇÒ¼ö¾ø½À´Ï´Ù.
					CPCMain::SendPacket_GUILD_SC_PLANT(pActPC, DEFAULT_ERROR_ID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				// ¹¦¸ñÁ¤º¸°Ë»ç
				CROPINFO* pCropInfo = GetCropInfoList()->Find(uiCropID);
				if(!pCropInfo)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKPLANT) -- if(!pCropInfo) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], uiCropID = %d \n", pActPC->GetName(), pActPC->GetCharID(), uiCropID);
					SC_ERROR(szError);

					CPCMain::SendPacket_GUILD_SC_PLANT(pActPC, DEFAULT_ERROR_ID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}
				
				// Crop Create Require °Ë»ç
				if(pActPC->CheckRequire(pCropInfo->arrRequire_Create, pCropInfo->iTotalCnt_Require_Create) < LT_COMMAND_NO_ERR)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKPLANT) -- if(pActPC->CheckRequire() < LT_COMMAND_NO_ERR) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], uiCropID = %d \n", pActPC->GetName(), pActPC->GetCharID(), uiCropID);
					SC_ERROR(szError);
					
					CPCMain::SendPacket_GUILD_SC_PLANT(pActPC, DEFAULT_ERROR_ID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦

					return;
				}

				// ¼Ò¸ð¾ÆÀÌÅÛ°Ë»ç
				if(!CPCMain::CheckConsumeItem4CreateCrop(pActPC, &stConsumeItem, pCropInfo))
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKPLANT) -- if(!CheckConsumeItem4CreateCrop()) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], uiCropID = %u \n", pActPC->GetName(), pActPC->GetCharID(), uiCropID);
					SC_ERROR(szError);

					CPCMain::SendPacket_GUILD_SC_PLANT(pActPC, DEFAULT_ERROR_ID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				DBPCItem stDBPCDelItem = {0,};
				if(0 >= pActPC->MakeContainerSlotItemForTrash(1, &stConsumeItem, &stDBPCDelItem))
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKPLANT) -- if(pActPC->MakeContainerSlotItemForTrash() <= 0) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], uiCropID = %u \n", pActPC->GetName(), pActPC->GetCharID(), uiCropID);
					SC_ERROR(szError);

					CPCMain::SendPacket_GUILD_SC_PLANT(pActPC, DEFAULT_ERROR_ID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				CItemInfo *pConsumeItemInfo = GetItemInfoManager()->GetInfo(stDBPCDelItem.ItemData.iItemID);
				if(!pConsumeItemInfo)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKPLANT) -- if(!pConsumeItemInfo) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], uiCropID = %u \n", pActPC->GetName(), pActPC->GetCharID(), uiCropID);
					SC_ERROR(szError);

					CPCMain::SendPacket_GUILD_SC_PLANT(pActPC, DEFAULT_ERROR_ID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				if(pActPC->TrashItem(stConsumeItem.iContainerSlot.ContainerType, stConsumeItem.iContainerSlot.SlotIndex, stConsumeItem.iCount))
				{
					// Ä³½¬¾ÆÀÌÅÛ ÆÄ±« °¡´ÉÇÏµµ·Ï ¼³Á¤ 2007/01/16
					if(pConsumeItemInfo->m_bCash) 
						CPCMain::Logging_CashItem(pActPC, &stDBPCDelItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE, stConsumeItem.iCount, 0,0, NULL);	
					else if(pConsumeItemInfo->m_bLog) // ÀÏ¹Ý¾ÆÀÌÅÛÀÎ °æ¿ì´Â ·Î±×¸¦ ±â·Ï ÇØ¾ß ÇÏ´Â °æ¿ì¸¸ true ·Î ³Ñ¾î¿È
						CPCMain::Logging_Item(pActPC, &stDBPCDelItem.ItemData, COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM, stConsumeItem.iCount, NULL);
				}
				else
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKPLANT) -- if(!pActPC->TrashItem()) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], uiCropID = %u \n", pActPC->GetName(), pActPC->GetCharID(), uiCropID);
					SC_ERROR(szError);

					CPCMain::SendPacket_GUILD_SC_PLANT(pActPC, DEFAULT_ERROR_ID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				// »èÁ¦ ¾ÆÀÌÅÛ ¸®½ºÆ®¸¦ ¼Û½Å. ITEM_SC_TRASH »ç¿ë
				CPCMain::SendPacket_TRASH(pActPC, (UINT8)1, &stConsumeItem);

				// DB¿¡ ÀúÀå
				CPCMain::SendPacket_GUILD_SD_PLANT(pActPC, pActPC->GetGuild()->iGNum, uiCropID, pCropInfo->iRemainTime, &stDBPCDelItem);

				// Á¤º¸¸¦ ¼³Á¤ÇÕ´Ï´Ù.
				pActPC->GetGuild()->uiCropID = uiCropID;
				pActPC->GetGuild()->uiRemainTime = pCropInfo->iRemainTime;
				pActPC->GetGuild()->uiNourishTime = 0;
				pActPC->GetGuild()->uiHastenSumTime = 0;

				// MS¿¡ ¹¦¸ñÀ» ¼³Á¤ÇÏµµ·Ï ¸í·ÉÇÕ´Ï´Ù.
				CPCMain::SendPacket_GUILD_GM_PLANT(pActPC, pActPC->GetGuild()->iGNum, uiCropID, pCropInfo->iRemainTime);

				// Å¬¶óÀÌ¾ðÆ®¿¡ ¼Û½Å
				CPCMain::SendPacket_GUILD_SC_PLANT(pActPC, 0, uiCropID);

				// ÀÌº¥Æ® »ý¼º
				for(int i=0; i<pCropInfo->iTotalCnt_EventID_Create; i++)
				{
					GetEventManager()->CreateMapEvent(pCropInfo->arrEventID_Create[i], pActPC->GetIndunID());
				}

				CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼ÇÇØÁ¦
			}
			break;
			
		// ¹¦¸ñ»Ì±â. 
		//GUILD_MG_GRUB,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT32			uiActIndunID;						// ¿äÃ»ÀÚÀÇ ÀÎ´ø¾ÆÀÌµð(ÀÎ´ø¾×¼Çºí·ÏÀ» ÇØÁ¦ÇÏ±â À§ÇØ¼­ ÇÊ¿äÇÔ)
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		// UINT32			uiCropID;							// ÆÄ±«µÉ ¹¦¸ñ¾ÆÀÌµð
		// INT32			iEventID;							// ÀÎ´øÆ÷Å»ÀÌº¥Æ®¾ÆÀÌµð(¹¦¸ñÀÌ ¿ÏÀüÈ÷ ´Ù ÀÚ¶õ »óÅÂÀÏ¶§ Á¸ÀçÇÔ)
		// UINT8			byFullGrown;						// ¹¦¸ñÀÌ ´Ù ÀÚ¶ú´ÂÁö ¿©ºÎ
		case GUILD_MG_GRUB:
			{
				INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
				UINT32				uiActIndunID;						// ¿äÃ»ÀÚÀÇ ÀÎ´ø¾ÆÀÌµð(ÀÎ´ø¾×¼Çºí·ÏÀ» ÇØÁ¦ÇÏ±â À§ÇØ¼­ ÇÊ¿äÇÔ)
				GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð(0ÀÌ¸é ¿¡·¯¾øÀ½)
				UINT32				uiCropID;							// ÆÄ±«µÉ ¹¦¸ñ¾ÆÀÌµð
				INT32				iEventID;							// ÀÎ´øÆ÷Å»ÀÌº¥Æ®¾ÆÀÌµð(¹¦¸ñÀÌ ¿ÏÀüÈ÷ ´Ù ÀÚ¶õ »óÅÂÀÏ¶§ Á¸ÀçÇÔ)
				UINT8				byFullGrown;						// ¹¦¸ñÀÌ ´Ù ÀÚ¶ú´ÂÁö ¿©ºÎ

				GETVALUE(ActPCIID);
				GETVALUE(uiActIndunID);
				GETVALUE(ErrorID);

				if(0 == ErrorID) // ¼º°øÀÌ¸é
				{
					GETVALUE(uiCropID);
					GETVALUE(iEventID);
					GETVALUE(byFullGrown);

					CROPINFO* pCropInfo = GetCropInfoList()->Find(uiCropID);
					if(pCropInfo)
					{
						for(int i=0; i<pCropInfo->iTotalCnt_EventID_Create; i++)
						{
							GetEventManager()->DeleteMapEvent(pCropInfo->arrEventID_Create[i], uiActIndunID);
						}
					}
					
					if(0 != iEventID)
					{
						GetEventManager()->DeleteMapEvent(iEventID, uiActIndunID);
					}
				}

				CPC* pActPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_GRUB) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
					SC_ERROR(szError);

					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				if(0 == ErrorID) // ¼º°øÀÌ¸é
				{
					// ¹¦¸ñ»Ì±â ¸Þ¸ð¸®¿¡ Àû¿ë
					pActPC->GetGuild()->uiCropID = 0;
					pActPC->GetGuild()->uiRemainTime = 0;
					pActPC->GetGuild()->uiNourishTime = 0;
					pActPC->GetGuild()->uiHastenSumTime = 0;

					// 2007.09.03 dhpark ¼ºÀåÀÌ ¿Ï·áµÈ ¹¦¸ñÀ» »ÌÀ»¶§ ¸ó½ºÅÍ¼ÒÈ¯
					if(1 == byFullGrown)
					{
						CROPINFO* pCropInfo = GetCropInfoList()->Find(uiCropID);
						if(pCropInfo)
						{
							CPCMain::RecallMob(pActPC, pCropInfo->uiRecallID);
						}
					}
				}

				CPCMain::SendPacket_GUILD_SC_GRUB(pActPC, ErrorID);
				CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
			}
			break;
			
		// ºñ·á/ÃËÁøÁ¦ ÁÖ±â. ºñ·á/ÃËÁøÁ¦ ÁÖ±â°¡ °¡´ÉÇÑÁö MS¿¡ ¹®ÀÇÇÕ´Ï´Ù. ½ÇÁ¦ ½Ã°£°Ë»ç´Â ÀÎ´ø¼­¹ö¿¡¼­ ÇÕ´Ï´Ù.
		//GUILD_MG_CHECKNOURISH,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT32			uiActIndunID;						// ¿äÃ»ÀÚÀÇ ÀÎ´ø¾ÆÀÌµð(ÀÎ´ø¾×¼Çºí·ÏÀ» ÇØÁ¦ÇÏ±â À§ÇØ¼­ ÇÊ¿äÇÔ)
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		// UINT32			uiBoosterID;						// ºñ·á/ÃËÁøÁ¦¾ÆÀÌµð
		// UINT32			uiRemainTime;						// ÇöÀç½Ã°£°ú ºñ±³ÇÏ¿© °è»êµÈ ¼ºÀå¿Ï·á±îÁö ³²Àº½Ã°£(ÃÊ´ÜÀ§)
		// UINT32			uiNourishTime;						// ÇöÀç½Ã°£°ú ºñ±³ÇÏ¿© °è»êµÈ ºñ·á¸¦ ¸ÔÀ» ½Ã°£(ÃÊ´ÜÀ§)
		// UINT32			uiHastenSumTime;					// ÃËÁøÁ¦ ´©Àû½Ã°£
		// TRASH_ITEM		stConsumeItem;						// ¼Ò¸ðµÇ´Â¾ÆÀÌÅÛ
		case GUILD_MG_CHECKNOURISH:
			{
				INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
				UINT32				uiActIndunID;						// ¿äÃ»ÀÚÀÇ ÀÎ´ø¾ÆÀÌµð(ÀÎ´ø¾×¼Çºí·ÏÀ» ÇØÁ¦ÇÏ±â À§ÇØ¼­ ÇÊ¿äÇÔ)
				GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð(0ÀÌ¸é ¿¡·¯¾øÀ½)
				UINT32				uiBoosterID;						// ºñ·á/ÃËÁøÁ¦¾ÆÀÌµð
				UINT32				uiRemainTime;						// ÇöÀç½Ã°£°ú ºñ±³ÇÏ¿© °è»êµÈ ¼ºÀå¿Ï·á±îÁö ³²Àº½Ã°£(ÃÊ´ÜÀ§)
				UINT32				uiNourishTime;						// ÇöÀç½Ã°£°ú ºñ±³ÇÏ¿© °è»êµÈ ºñ·á¸¦ ¸ÔÀ» ½Ã°£(ÃÊ´ÜÀ§)
				UINT32				uiHastenSumTime;					// ÃËÁøÁ¦ ´©Àû½Ã°£
				TRASH_ITEM			stConsumeItem;						// ¼Ò¸ðµÇ´Â¾ÆÀÌÅÛ

				GETVALUE(ActPCIID);
				GETVALUE(uiActIndunID);
				GETVALUE(ErrorID);
				if(0 == ErrorID) // ¼º°øÀÌ¸é
				{
					GETVALUE(uiBoosterID);
					GETVALUE(uiRemainTime);
					GETVALUE(uiNourishTime);
					GETVALUE(uiHastenSumTime);
					GETDATA(&stConsumeItem, sizeof(TRASH_ITEM));
				}

				CPC* pActPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKNOURISH) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
					SC_ERROR(szError);

					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				// ºí·Ï»óÅÂ¸¦ ÇØÁ¦ÇÕ´Ï´Ù. PCºí·ÏÀº ¹Ì¸® ÇØÁ¦ÇØµµ »ó°ü¾ø¾î¼­ ÇØÁ¦ÇÔ.
				// ÀÎ´ø¾×¼Çºí·ÏÀº ¸¶Áö¸·¿¡ ÇØÁ¦ÇÒ °ÍÀÓ.
				pActPC->UnsetBlock();

				if(0 != ErrorID) // ½ÇÆÐ¸é
				{
					CPCMain::SendPacket_GUILD_SC_NOURISH(pActPC, ErrorID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}
				
				// ÀÌÇÏ´Â ¼º°øÀÎ °æ¿ì
				// ÀÎ´ø¾ÆÀÌµð°¡ °°ÀºÁö °Ë»ç
				if(pActPC->GetIndunID() != uiActIndunID)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKNOURISH) -- if(pActPC->GetIndunID() != uiActIndunID) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, ErrorID = %u, uiActIndunID = %u, GetIndunID() = %u \n", ActPCIID, ErrorID, uiActIndunID, pActPC->GetIndunID());
					SC_ERROR(szError);

					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				// ¿äÃ»ÀÚ°¡ ±æµå¿¡ °¡ÀÔµÇ¾î ÀÖÁö ¾ÊÀºÁö °Ë»ç
				if(0 == pActPC->GetGuild()->iGNum)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKNOURISH)() -- if(0 == pActPC->GetGuild()->iGNum) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], iGNum = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->iGNum);
					SC_ERROR(szError);

					// GLOBAL_STRING_ID: Áö±ÝÀº ±× ÀÏÀ» ÇÒ¼ö¾ø½À´Ï´Ù.
					CPCMain::SendPacket_GUILD_SC_NOURISH(pActPC, DEFAULT_ERROR_ID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				// ºñ·á/ÃËÁøÁ¦ Á¤º¸°Ë»ç
				BOOSTERINFO* pBoosterInfo = GetBoosterInfoList()->Find(uiBoosterID);
				if(!pBoosterInfo)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKNOURISH) -- if(!pBoosterInfo) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], uiBoosterID = %d \n", pActPC->GetName(), pActPC->GetCharID(), uiBoosterID);
					SC_ERROR(szError);

					CPCMain::SendPacket_GUILD_SC_NOURISH(pActPC, DEFAULT_ERROR_ID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				// ³²Àº½Ã°£ÀÌ ÀÖ´ÂÁö °Ë»ç
				if(0 >= uiRemainTime)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKNOURISH) -- if(0 >= uiRemainTime) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], uiBoosterID = %d \n", pActPC->GetName(), pActPC->GetCharID(), uiBoosterID);
					SC_ERROR(szError);

					CPCMain::SendPacket_GUILD_SC_NOURISH(pActPC, DEFAULT_ERROR_ID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				// ½Ã°£°Ë»ç
				if(BOOSTER_TYPE_MANURE == pBoosterInfo->byType) // ºñ·áÀÎ°æ¿ì
				{
					// ³²Àº½Ã°£º¸´Ù ºñ·á½Ã°£ÀÌ Å©¸é ¿¡·¯ÀÓ
					if(uiRemainTime < uiNourishTime + pBoosterInfo->iTime)
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKNOURISH) -- if(uiRemainTime < uiNourishTime + pBoosterInfo->iTime) \n");
						SC_ERROR(szError);
						sprintf(szError, "    ActName = %s[%d], uiBoosterID = %d \n", pActPC->GetName(), pActPC->GetCharID(), uiBoosterID);
						SC_ERROR(szError);

						CPCMain::SendPacket_GUILD_SC_NOURISH(pActPC, DEFAULT_ERROR_ID);
						CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
						return;
					}

					if(0 < uiNourishTime) // ºñ·á½Ã°£ÀÌ ÁøÇàÁßÀÌ¸é
					{
						uiNourishTime = uiNourishTime + pBoosterInfo->iTime;
					}
					else // ºñ·á½Ã°£ÀÌ ¾ø´Â »óÅÂ¸é
					{
						uiNourishTime = pBoosterInfo->iTime;
					}
				}
				else if(BOOSTER_TYPE_HASTEN == pBoosterInfo->byType) // ÃËÁøÁ¦ÀÎ°æ¿ì
				{
					// ºñ·á½Ã°£ÀÌ ³²¾Ò´ÂÁö °Ë»ç
					if(0 >= uiNourishTime)
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKNOURISH) -- if(0 >= uiNourishTime) \n");
						SC_ERROR(szError);
						sprintf(szError, "    ActName = %s[%d], uiBoosterID = %d \n", pActPC->GetName(), pActPC->GetCharID(), uiBoosterID);
						SC_ERROR(szError);

						CPCMain::SendPacket_GUILD_SC_NOURISH(pActPC, DEFAULT_ERROR_ID);
						CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
						return;
					}

					// ¹¦¸ñÁ¤º¸¸¦ °¡Á®¿É´Ï´Ù.
					CROPINFO* pCropInfo = GetCropInfoList()->Find(pActPC->GetGuild()->uiCropID);
					if(!pCropInfo)
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKNOURISH) -- if(!pCropInfo) \n");
						SC_ERROR(szError);
						sprintf(szError, "    ActName = %s[%d], uiBoosterID = %d, uiCropID = %u \n", pActPC->GetName(), pActPC->GetCharID(), uiBoosterID, pActPC->GetGuild()->uiCropID);
						SC_ERROR(szError);

						CPCMain::SendPacket_GUILD_SC_NOURISH(pActPC, DEFAULT_ERROR_ID);
						CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
						return;
					}

					// ÃËÁøÁ¦´©Àû½Ã°£À» ¼³Á¤ÇÕ´Ï´Ù.
					uiHastenSumTime = uiHastenSumTime + pBoosterInfo->iTime;

					// ÃËÁøÁ¦Á¦ÇÑ½Ã°£À» °Ë»çÇÕ´Ï´Ù.
					if(pCropInfo->iHastenSumTime < uiHastenSumTime)
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKNOURISH) -- if(pCropInfo->iHastenSumTime < uiHastenSumTime) \n");
						SC_ERROR(szError);
						sprintf(szError, "    ActName = %s[%d], uiBoosterID = %d, uiCropID = %u, uiBoosterTime = %d \n", pActPC->GetName(), pActPC->GetCharID(), uiBoosterID, pActPC->GetGuild()->uiCropID, pBoosterInfo->iTime);
						SC_ERROR(szError);

						CPCMain::SendPacket_GUILD_SC_NOURISH(pActPC, DEFAULT_ERROR_ID);
						CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
						return;
					}

					if(uiNourishTime > pBoosterInfo->iTime)
					{
						uiRemainTime = uiRemainTime - pBoosterInfo->iTime;
						uiNourishTime = uiNourishTime - pBoosterInfo->iTime;
					}
					else
					{
						uiRemainTime = uiRemainTime - uiNourishTime;
						uiNourishTime = 0;
					}
				}
				else
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKNOURISH) -- byBoosterType is invalid... *** Warning!!! \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], uiBoosterID = %d, byBoosterType = %d \n", pActPC->GetName(), pActPC->GetCharID(), uiBoosterID, pBoosterInfo->byType);
					SC_ERROR(szError);

					CPCMain::SendPacket_GUILD_SC_NOURISH(pActPC, DEFAULT_ERROR_ID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				// ¼Ò¸ð¾ÆÀÌÅÛ°Ë»ç
				if(!CPCMain::CheckConsumeItem4Nourish(pActPC, &stConsumeItem, pBoosterInfo))
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKNOURISH) -- byBoosterType is invalid... *** Warning!!! \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], uiBoosterID = %d, byBoosterType = %d \n", pActPC->GetName(), pActPC->GetCharID(), uiBoosterID, pBoosterInfo->byType);
					SC_ERROR(szError);

					CPCMain::SendPacket_GUILD_SC_NOURISH(pActPC, DEFAULT_ERROR_ID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				DBPCItem stDBPCDelItem = {0,};
				if(0 >= pActPC->MakeContainerSlotItemForTrash(1, &stConsumeItem, &stDBPCDelItem))
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKNOURISH) -- if(pActPC->MakeContainerSlotItemForTrash() <= 0) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], uiBoosterID = %d, byBoosterType = %d \n", pActPC->GetName(), pActPC->GetCharID(), uiBoosterID, pBoosterInfo->byType);
					SC_ERROR(szError);

					CPCMain::SendPacket_GUILD_SC_NOURISH(pActPC, DEFAULT_ERROR_ID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				CItemInfo *pConsumeItemInfo = GetItemInfoManager()->GetInfo(stDBPCDelItem.ItemData.iItemID);
				if(!pConsumeItemInfo)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKNOURISH) -- if(!pConsumeItemInfo) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], uiBoosterID = %d, byBoosterType = %d \n", pActPC->GetName(), pActPC->GetCharID(), uiBoosterID, pBoosterInfo->byType);
					SC_ERROR(szError);

					CPCMain::SendPacket_GUILD_SC_NOURISH(pActPC, DEFAULT_ERROR_ID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				if(pActPC->TrashItem(stConsumeItem.iContainerSlot.ContainerType, stConsumeItem.iContainerSlot.SlotIndex, stConsumeItem.iCount))
				{
					// Ä³½¬¾ÆÀÌÅÛ ÆÄ±« °¡´ÉÇÏµµ·Ï ¼³Á¤ 2007/01/16
					if(pConsumeItemInfo->m_bCash) 
						CPCMain::Logging_CashItem(pActPC, &stDBPCDelItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE, stConsumeItem.iCount, 0,0, NULL);	
					else if(pConsumeItemInfo->m_bLog) // ÀÏ¹Ý¾ÆÀÌÅÛÀÎ °æ¿ì´Â ·Î±×¸¦ ±â·Ï ÇØ¾ß ÇÏ´Â °æ¿ì¸¸ true ·Î ³Ñ¾î¿È
						CPCMain::Logging_Item(pActPC, &stDBPCDelItem.ItemData, COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM, stConsumeItem.iCount, NULL);
				}
				else
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKNOURISH) -- if(!pActPC->TrashItem()) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], uiBoosterID = %d, byBoosterType = %d \n", pActPC->GetName(), pActPC->GetCharID(), uiBoosterID, pBoosterInfo->byType);
					SC_ERROR(szError);

					CPCMain::SendPacket_GUILD_SC_NOURISH(pActPC, DEFAULT_ERROR_ID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				// »èÁ¦ ¾ÆÀÌÅÛ ¸®½ºÆ®¸¦ ¼Û½Å. ITEM_SC_TRASH »ç¿ë
				CPCMain::SendPacket_TRASH(pActPC, (UINT8)1, &stConsumeItem);

				// DB¿¡ ÀúÀå
				CPCMain::SendPacket_GUILD_SD_NOURISH(pActPC, &stDBPCDelItem);

				// ¸Þ¸ð¸®¿¡ Àû¿ë
				pActPC->GetGuild()->uiRemainTime = uiRemainTime;
				pActPC->GetGuild()->uiNourishTime = uiNourishTime;
				pActPC->GetGuild()->uiHastenSumTime = uiHastenSumTime;

				// MS¿¡ ¹¦¸ñÀ» ¼³Á¤ÇÏµµ·Ï ¸í·ÉÇÕ´Ï´Ù.
				CPCMain::SendPacket_GUILD_GM_NOURISH(pActPC, pActPC->GetGuild()->iGNum, pBoosterInfo->byType, pBoosterInfo->iTime);

				// Å¬¶óÀÌ¾ðÆ®¿¡ ¼Û½Å
				CPCMain::SendPacket_GUILD_SC_NOURISH(pActPC, 0, uiRemainTime, uiNourishTime, uiHastenSumTime);

				CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼ÇÇØÁ¦
			}
			break;
			
		// ¹¦¸ñ¼ºÀå¿Ï·á. ±æµå¸Þ¼¼Áö¸¦ ±æµå¿øµé¿¡°Ô ºê·ÎµåÄ³½ºÆ®ÇÕ´Ï´Ù. ÀÌº¥Æ®¸¦ »ý¼ºÇÕ´Ï´Ù.
		//GUILD_MG_GROWTHCROP,
		// UINT32			uiIndunID;							// ÀÎ´ø¾ÆÀÌµð
		// INT32			iEventID;							// ¹¦¸ñ¼ºÀå¿Ï·á½Ã ÀÎ´øÆ÷Å»ÀÌº¥Æ®
		case GUILD_MG_GROWTHCROP:
			{
				UINT32				uiIndunID;							// ÀÎ´ø¾ÆÀÌµð
				INT32				iEventID;							// ÀÎ´øÆ÷Å»ÀÌº¥Æ®¾ÆÀÌµð

				GETVALUE(uiIndunID);
				GETVALUE(iEventID);
				
				CIndun* pIndun = GetIndunMgr()->Find(uiIndunID);
				if(!pIndun)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_GROWTHCROP) -- if(!pIndun) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiIndunID = %u, iEventID = %d \n", uiIndunID, iEventID);
					SC_ERROR(szError);
					return;
				}
				
				// 2007.09.03 dhpark ¼ºÀåÀÌ ¿Ï·áµÇ¾îµµ ÀÌº¥Æ®¾ÆÀÌµð°¡ ¾øÀ»¶§µµ ÀÖ°Ô º¯°æ.
				// ÀÌº¥Æ® »ý¼º
				if(0 != iEventID && !GetEventManager()->CreateMapEvent(iEventID, uiIndunID))
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_GROWTHCROP) -- if(0 != iEventID && !GetEventManager()->CreateMapEvent()) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiIndunID = %u, iEventID = %d \n", uiIndunID, iEventID);
					SC_ERROR(szError);
					return;
				}

				// ±æµå¿øµé¿¡°Ô ÆÐÅ¶¼Û½Å
				CPCMain::SendPacket_GUILD_SC_GROWTHCROP(uiIndunID);
			}
			break;

		case NOTI_MG_FRIEND_STATUS:
			{
				UINT8		uiNotiType = 0;				// 1(NotiType_Friend_OnlineStatus)
				UINT8		uiStatus = 0;				// 1(CH_IN),2(CH_OUT) [,3(CH_MOVE),4(ETC)]
				UINT32		uiCharID = 0;				// Notification¸¦ ¼ö½ÅÇÒ ´ë»ó
				UINT32		uiNotiActorCharID = 0;		// ÇØ´ç NotificationÀÇ ´ë»ó
				UINT16		uiServerID = 0;				// Actor°¡ À§Ä¡ÇÑ ¼­¹ö
				UINT8		len = 0;
				TCHAR		szActorCharName[MAX_LEN_NAME] = {0,};

				GETVALUE(uiNotiType);
				GETVALUE(uiStatus);
				GETVALUE(uiCharID);
				GETVALUE(uiNotiActorCharID);
				GETVALUE(uiServerID);
				GETVALUE(len);

				if(len > 0)
				{
					len = min(len,MAX_LEN_NAME-1);
					GETDATA(szActorCharName, len);

					CPC* pPC = GetPCMgr()->FindByCharID(uiCharID);
					CLTAutoPtr<CPC> apPC(pPC);
					if(pPC)
					{
						CPacketComposer packet(NOTI_SC_ONLINE_STATUS_FRIEND);
						packet << uiNotiType << uiStatus << uiServerID << uiNotiActorCharID << len;
						packet.PushBack(szActorCharName,len);
						SENDPACKET2(pPC,packet);
					}
				}
			}
			break;

		// ·©Å©¾÷. ·©Å©¾÷ÀÌ °¡´ÉÇÑÁö MS¿¡ ¹®ÀÇÇÕ´Ï´Ù.
		//GUILD_MG_CHECKRANKUP,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT32			uiActIndunID;						// ¿äÃ»ÀÚÀÇ ÀÎ´ø¾ÆÀÌµð(ÀÎ´ø¾×¼Çºí·ÏÀ» ÇØÁ¦ÇÏ±â À§ÇØ¼­ ÇÊ¿äÇÔ)
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		// UINT8			byNewGRank;							// New±æµå·©Å©
		// TRASH_ITEM		stConsumeItem;						// ¼Ò¸ð¾ÆÀÌÅÛÀ§Ä¡
		case GUILD_MG_CHECKRANKUP:
			{
				INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
				UINT32				uiActIndunID;						// ¿äÃ»ÀÚÀÇ ÀÎ´ø¾ÆÀÌµð(ÀÎ´ø¾×¼Çºí·ÏÀ» ÇØÁ¦ÇÏ±â À§ÇØ¼­ ÇÊ¿äÇÔ)
				GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð(0ÀÌ¸é ¿¡·¯¾øÀ½)
				UINT8				byNewGRank;							// New±æµå·©Å©
				TRASH_ITEM			stConsumeItem;						// ¼Ò¸ð¾ÆÀÌÅÛÀ§Ä¡

				GETVALUE(ActPCIID);
				GETVALUE(uiActIndunID);
				GETVALUE(ErrorID);
				if(0 == ErrorID) // ¼º°øÀÌ¸é
				{
					GETVALUE(byNewGRank);
					GETDATA(&stConsumeItem, sizeof(TRASH_ITEM));
				}

				CPC* pActPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKRANKUP) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
					SC_ERROR(szError);

					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				// ºí·Ï»óÅÂ¸¦ ÇØÁ¦ÇÕ´Ï´Ù. PCºí·ÏÀº ¹Ì¸® ÇØÁ¦ÇØµµ »ó°ü¾ø¾î¼­ ÇØÁ¦ÇÔ.
				// ÀÎ´ø¾×¼Çºí·ÏÀº ¸¶Áö¸·¿¡ ÇØÁ¦ÇÒ °ÍÀÓ.
				pActPC->UnsetBlock();

				if(0 != ErrorID) // ½ÇÆÐ¸é
				{
					CPCMain::SendPacket_GUILD_SC_RANKUP(pActPC, ErrorID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}
				
				// ÀÌÇÏ´Â ¼º°øÀÎ °æ¿ì
				// ÀÎ´ø¾ÆÀÌµð°¡ °°ÀºÁö °Ë»ç
				if(pActPC->GetIndunID() != uiActIndunID)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKRANKUP) -- if(pActPC->GetIndunID() != uiActIndunID) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, ErrorID = %u, uiActIndunID = %u, GetIndunID() = %u \n", ActPCIID, ErrorID, uiActIndunID, pActPC->GetIndunID());
					SC_ERROR(szError);

					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				// ¿äÃ»ÀÚ°¡ ±æµå¿¡ °¡ÀÔµÇ¾î ÀÖÁö ¾ÊÀºÁö °Ë»ç
				if(0 == pActPC->GetGuild()->iGNum)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKRANKUP)() -- if(0 == pActPC->GetGuild()->iGNum) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], iGNum = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->iGNum);
					SC_ERROR(szError);

					// GLOBAL_STRING_ID: Áö±ÝÀº ±× ÀÏÀ» ÇÒ¼ö¾ø½À´Ï´Ù.
					CPCMain::SendPacket_GUILD_SC_RANKUP(pActPC, DEFAULT_ERROR_ID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				// ÇöÀç ·©Å©º¸´Ù ÀÛ°Å³ª °°ÀºÁö °Ë»ç
				if(byNewGRank <= pActPC->GetGuild()->byGRank)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKRANKUP)() -- if(byNewGRank <= pActPC->GetGuild()->byGRank) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], iGNum = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->iGNum);
					SC_ERROR(szError);

					// GLOBAL_STRING_ID: Áö±ÝÀº ±× ÀÏÀ» ÇÒ¼ö¾ø½À´Ï´Ù.
					CPCMain::SendPacket_GUILD_SC_RANKUP(pActPC, DEFAULT_ERROR_ID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				// ±æµåÁ¤º¸°Ë»ç
				GUILDINFO* pGuildInfo = GetGuildInfoList()->Find(pActPC->GetGuild()->byGType, byNewGRank);
				if(!pGuildInfo)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKRANKUP)() -- if(!pGuildInfo) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], byGType = %d, byNewGRank = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->byGType, byNewGRank);
					SC_ERROR(szError);

					// GLOBAL_STRING_ID: Áö±ÝÀº ±× ÀÏÀ» ÇÒ¼ö¾ø½À´Ï´Ù.
					CPCMain::SendPacket_GUILD_SC_RANKUP(pActPC, DEFAULT_ERROR_ID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}
				
				// Guild Create Require °Ë»ç
				if(pActPC->CheckRequire(pGuildInfo->arrRequire_Create, pGuildInfo->iTotalCnt_Require_Create) < LT_COMMAND_NO_ERR)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKRANKUP)() -- if(pActPC->CheckRequire() < LT_COMMAND_NO_ERR) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], byGType = %d, byNewGRank = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->byGType, byNewGRank);
					SC_ERROR(szError);
					
					// GLOBAL_STRING_ID: Áö±ÝÀº ±× ÀÏÀ» ÇÒ¼ö¾ø½À´Ï´Ù.
					CPCMain::SendPacket_GUILD_SC_RANKUP(pActPC, DEFAULT_ERROR_ID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				// ¼Ò¸ð¾ÆÀÌÅÛ°Ë»ç
				// 2007.08.17 dhpark ¼Ò¸ð¾ÆÀÌÅÛÀº 1°¡Áö Á¾·ùÀÔ´Ï´Ù. *** ¹Ì°á : ±æµå»ý¼º½Ã µðºñ°ü·ÃÃ³¸® ¼Ò½ºÁ¤¸®¿ä¸Á. 1°³Â¥¸®¸¦ ¹è¿­·Î ¸¸µé´Ù´Ï ¤Ð¤Ð
				if(!CPCMain::CheckConsumeItem(pActPC, pGuildInfo->arrConsumption_Item_Create[0].ItemID, &stConsumeItem, pGuildInfo->arrConsumption_Item_Create[0].uiCount))
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKRANKUP)() -- if(!CPCMain::CheckConsumeItem()) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], ItemID = %d \n", pActPC->GetName(), pActPC->GetCharID(), pGuildInfo->arrConsumption_Item_Create[0].ItemID);
					SC_ERROR(szError);
					
					// GLOBAL_STRING_ID: Áö±ÝÀº ±× ÀÏÀ» ÇÒ¼ö¾ø½À´Ï´Ù.
					CPCMain::SendPacket_GUILD_SC_RANKUP(pActPC, DEFAULT_ERROR_ID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				// ¼Ò¸ð¿¤¸®°Ë»ç
				if(pGuildInfo->iCreateEly < 0 || pGuildInfo->iCreateEly > pActPC->GetMoney())
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKRANKUP)() -- if(pGuildInfo->iCreateEly < 0 || pGuildInfo->iCreateEly > pActPC->GetMoney()) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], iCreateEly = %I64d \n", pActPC->GetName(), pActPC->GetCharID(), pGuildInfo->iCreateEly);
					SC_ERROR(szError);
					
					// GLOBAL_STRING_ID: Áö±ÝÀº ±× ÀÏÀ» ÇÒ¼ö¾ø½À´Ï´Ù.
					CPCMain::SendPacket_GUILD_SC_RANKUP(pActPC, DEFAULT_ERROR_ID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}

				// 2007.09.05 dhpark ¼Ò¸ð¾ÆÀÌÅÛÀÌ ÀÖ´Â °æ¿ì¸¸ Ã³¸®
				DBPCItem stDBPCDelItem = {0,};
				if(0 != pGuildInfo->arrConsumption_Item_Create[0].ItemID)
				{
					// »èÁ¦µÉ ¾ÆÀÌÅÛ Á¤º¸ ÃßÃâ
					if(0 >= pActPC->MakeContainerSlotItemForTrash(1, &stConsumeItem, &stDBPCDelItem))
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKRANKUP) -- if(pActPC->MakeContainerSlotItemForTrash() <= 0) \n");
						SC_ERROR(szError);
						sprintf(szError, "    ActName = %s[%d], ItemID = %d \n", pActPC->GetName(), pActPC->GetCharID(), pGuildInfo->arrConsumption_Item_Create[0].ItemID);
						SC_ERROR(szError);

						CPCMain::SendPacket_GUILD_SC_RANKUP(pActPC, DEFAULT_ERROR_ID);
						CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
						return;
					}

					CItemInfo *pConsumeItemInfo = GetItemInfoManager()->GetInfo(stDBPCDelItem.ItemData.iItemID);
					if(!pConsumeItemInfo)
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKRANKUP) -- if(!pConsumeItemInfo) \n");
						SC_ERROR(szError);
						sprintf(szError, "    ActName = %s[%d], ItemID = %d \n", pActPC->GetName(), pActPC->GetCharID(), pGuildInfo->arrConsumption_Item_Create[0].ItemID);
						SC_ERROR(szError);

						CPCMain::SendPacket_GUILD_SC_RANKUP(pActPC, DEFAULT_ERROR_ID);
						CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
						return;
					}

					if(pActPC->TrashItem(stConsumeItem.iContainerSlot.ContainerType, stConsumeItem.iContainerSlot.SlotIndex, stConsumeItem.iCount))
					{
						// Ä³½¬¾ÆÀÌÅÛ ÆÄ±« °¡´ÉÇÏµµ·Ï ¼³Á¤ 2007/01/16
						if(pConsumeItemInfo->m_bCash) 
							CPCMain::Logging_CashItem(pActPC, &stDBPCDelItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE, stConsumeItem.iCount, 0,0, NULL);	
						else if(pConsumeItemInfo->m_bLog) // ÀÏ¹Ý¾ÆÀÌÅÛÀÎ °æ¿ì´Â ·Î±×¸¦ ±â·Ï ÇØ¾ß ÇÏ´Â °æ¿ì¸¸ true ·Î ³Ñ¾î¿È
							CPCMain::Logging_Item(pActPC, &stDBPCDelItem.ItemData, COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM, stConsumeItem.iCount, NULL);
					}
					else
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKRANKUP) -- if(!pActPC->TrashItem()) \n");
						SC_ERROR(szError);
						sprintf(szError, "    ActName = %s[%d], ItemID = %d \n", pActPC->GetName(), pActPC->GetCharID(), pGuildInfo->arrConsumption_Item_Create[0].ItemID);
						SC_ERROR(szError);

						CPCMain::SendPacket_GUILD_SC_RANKUP(pActPC, DEFAULT_ERROR_ID);
						CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
						return;
					}

					// »èÁ¦ ¾ÆÀÌÅÛ ¸®½ºÆ®¸¦ ¼Û½Å. ITEM_SC_TRASH »ç¿ë
					CPCMain::SendPacket_TRASH(pActPC, (UINT8)1, &stConsumeItem);
				}

				// ¿¤¸®¼Ò¸ðÃ³¸®
				INT64 iRemainEly = pActPC->GetMoney() - pGuildInfo->iCreateEly;
#ifdef __USE_SAFE_ELY
				if(UNSAFE_ELY(iRemainEly))			// 2008/01/25 by Hoony0109 - ¿¤¸® °ËÁõ.
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKRANKUP) -- if(UNSAFE_ELY(iRemainEly)) \n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d], byGType = %d, iRemainEly = %d \n", pActPC->GetName(), pActPC->GetCharID(), iRemainEly);
					SC_ERROR(szError);

					CPCMain::SendPacket_GUILD_SC_RANKUP(pActPC, DEFAULT_ERROR_ID);
					CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼Çºí·ÏÇØÁ¦
					return;
				}
#endif
				pActPC->SetMoney(iRemainEly);

				// Ely µ¿±âÈ­
				STATUS_CHANGE_EX tStatPack = {STATUS_EX_ELY,pActPC->GetMoney()};
				CPCMain::SendUpdateStatEx(pActPC,1,&tStatPack);

				// DB¿¡ ÀúÀå
				CPCMain::SendPacket_GUILD_SD_RANKUP(pActPC, pActPC->GetGuild()->iGNum, byNewGRank, iRemainEly, &stDBPCDelItem);

				// MS¿¡ Åëº¸ÇÕ´Ï´Ù. MS¿¡¼­ GUILD_SC_RANKUPÀÌ ¸ðµç ±æµå¿ø¿¡°Ô ¼Û½ÅµÇµµ·Ï Ã³¸®ÇÕ´Ï´Ù.
				// ·©Å©º° ½ºÅÈÀ» »èÁ¦/Ãß°¡ÇØÁÖ´Â ÀÛ¾÷Àº MS¿¡¼­ GUILD_MG_RANKUPÀ» ¹Þ¾Æ¼­ ÇÕ´Ï´Ù.
				CPCMain::SendPacket_GUILD_GM_RANKUP(pActPC, pActPC->GetGuild()->iGNum, byNewGRank);

				CPCMain::UnsetIndunActionBlock(uiActIndunID); // ÀÎ´ø¾×¼ÇÇØÁ¦
			}
			break;

		// ·©Å©¾÷. ·©Å©¾÷ ÆÐÅ¶À» ¸ðµç ±æµå¿øµé¿¡°Ô ºê·ÎµåÄ³½ºÆ®ÇÕ´Ï´Ù.
		//GUILD_MG_RANKUP,
		// INT32			iCharID;							// ¸Þ¼¼Áö¸¦ ¹ÞÀ» PCÀÇ DBNum
		// INT32			iGNum;								// ±æµåDBNum
		// UINT8			byNewGRank;							// New±æµå·©Å©
		case GUILD_MG_RANKUP:
			{
				INT32			iCharID;							// ¸Þ¼¼Áö¸¦ ¹ÞÀ» PCÀÇ DBNum
				INT32			iGNum;								// ±æµåDBNum
				UINT8			byNewGRank;							// New±æµå·©Å©

				GETVALUE(iCharID);
				GETVALUE(iGNum);
				GETVALUE(byNewGRank);

				CPC* pActPC = GetPCMgr()->FindByCharID(iCharID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_RANKUP) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    iCharID = %d \n", iCharID);
					SC_ERROR(szError);
					return;
				}

				// ±æµå°Ë»ç
				if(iGNum != pActPC->GetGuild()->iGNum)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_RANKUP) -- if(iGNum != pActPC->GetGuild()->iGNum) \n");
					SC_ERROR(szError);
					sprintf(szError, "    iCharID = %d, iActGNum = %d, iGNum = iGNum \n", iCharID, pActPC->GetGuild()->iGNum, iGNum);
					SC_ERROR(szError);
					return;
				}

				// ·©Å©º° ½ºÅÈÀ» »èÁ¦/Ãß°¡ÇÕ´Ï´Ù.
#ifdef __ADD_GUILD_RANKUP
				// °ú°Å ±æµå·©Å©¿¡ ÀÇÇÑ È¿°ú Á¦°Å
				CPCMain::UnsetStatusByGuild(pActPC);
#endif

				// ·©Å©¾÷
				pActPC->GetGuild()->byGRank = byNewGRank;

#ifdef __ADD_GUILD_RANKUP
				// ½Å±Ô ±æµå·©Å©¿¡ ÀÇÇÑ È¿°ú Àû¿ë
				CPCMain::SetStatusByGuild(pActPC);
#endif

				CPCMain::SendPacket_GUILD_SC_RANKUP(pActPC, 0, iGNum, byNewGRank);
			}
			break;

		// ±æµå¸¶Å©º¯°æ. ±æµå¸¶Å©º¯°æ ÆÐÅ¶À» ¸ðµç ±æµå¿øµé¿¡°Ô ºê·ÎµåÄ³½ºÆ®ÇÕ´Ï´Ù.
		//GUILD_MG_CHANGEMARK,
		// INT32			iCharID;							// ¸Þ¼¼Áö¸¦ ¹ÞÀ» PCÀÇ DBNum
		// INT32			iGNum;								// ±æµåDBNum
		// UINT8			arrGMark[3];						// ±æµå¸¶Å©
		case GUILD_MG_CHANGEMARK:
			{
				INT32			iCharID;							// ¸Þ¼¼Áö¸¦ ¹ÞÀ» PCÀÇ DBNum
				INT32			iGNum;								// ±æµåDBNum
				UINT8			arrGMark[3];						// ±æµå¸¶Å©

				GETVALUE(iCharID);
				GETVALUE(iGNum);
				GETDATA(arrGMark, sizeof(UINT8)*3);

				CPC* pActPC = GetPCMgr()->FindByCharID(iCharID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHANGEMARK) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    iCharID = %d \n", iCharID);
					SC_ERROR(szError);
					return;
				}

				// ±æµå°Ë»ç
				if(iGNum != pActPC->GetGuild()->iGNum)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHANGEMARK) -- if(iGNum != pActPC->GetGuild()->iGNum) \n");
					SC_ERROR(szError);
					sprintf(szError, "    iCharID = %d, iActGNum = %d, iGNum = iGNum \n", iCharID, pActPC->GetGuild()->iGNum, iGNum);
					SC_ERROR(szError);
					return;
				}

				// ±æµå¸¶Å©º¯°æ
				memcpy(pActPC->GetGuild()->arrGMark, arrGMark, sizeof(UINT8)*3);

				CPCMain::SendPacket_GUILD_SC_CHANGEMARK(pActPC, 0, iGNum, arrGMark);
			}
			break;

		// ÀÎ´ø¼­¹ö¿¡ ÀÎ´ø »ý¼º(ÀÔÀåÀÚ¿¹¾àÆ÷ÇÔ) ¶Ç´Â ÀÔÀåÀÚ¿¹¾à
		//INDUN_MG_RESERVE,
		// UINT16			wActPCServerID;						// ¿äÃ»ÀÚÀÇ ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// INDUNIN			stIndunIn;							// ÀÎ´øÀÔÀåÁ¤º¸
		// UINT8			byIsCreate;							// ÀÎ´ø»ý¼º¿©ºÎ
		// UINT32			uiCropID;							// ¹¦¸ñ¾ÆÀÌµð
		// INT32			iEventID;							// ±æµåÀÎ´øÆ÷Å»ÀÌº¥Æ®¾ÆÀÌµð
		// UINT8			byIndunFinish;						// ±æµåÀÎ´øÁ¡·É¿©ºÎ(0:¹ÌÁ¡·É, 1:Á¡·É¿Ï·á)
		case INDUN_MG_RESERVE:
			{
				UINT16				wActPCServerID = 0;					// ¿äÃ»ÀÚÀÇ ¼­¹ö¾ÆÀÌµð
				INSTANCE_ID			ActPCIID = 0;						// ¿äÃ»ÀÚÀÇ InstanceID
				INDUNIN				stIndunIn;							// ÀÎ´øÀÔÀåÁ¤º¸
				memset(&stIndunIn, 0, sizeof(INDUNIN));
				UINT8				byIsCreate = 0;						// ÀÎ´ø»ý¼º¿©ºÎ
				UINT32				uiCropID;							// ¹¦¸ñ¾ÆÀÌµð
				INT32				iEventID;							// ±æµåÀÎ´øÆ÷Å»ÀÌº¥Æ®¾ÆÀÌµð
				UINT8				byIndunFinish;						// ±æµåÀÎ´øÁ¡·É¿©ºÎ(0:¹ÌÁ¡·É, 1:Á¡·É¿Ï·á)

				GETVALUE(wActPCServerID);
				GETVALUE(ActPCIID);
				GETDATA(&stIndunIn, sizeof(INDUNIN));
				GETVALUE(byIsCreate);
				GETVALUE(uiCropID);
				GETVALUE(iEventID);
				GETVALUE(byIndunFinish);

				// ÀÎ¿ø¼ö°Ë»ç
				UINT16 curUserCount = (UINT16)GetPCMgr()->GetCount();
				UINT16 maxUserCount = g_dwMaxClientCounts;
				if(maxUserCount <= curUserCount)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(INDUN_MG_RESERVE) -- if(maxUserCount <= curUserCount) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u, maxUserCount = %d, curUserCount = %d \n", stIndunIn.uiID, stIndunIn.wServerID, stIndunIn.uiLDTID, maxUserCount, curUserCount);
					SC_ERROR(szError);

					// 50000011 : ÀÎ´ø ¼­¹ö ÆøÁÖ·Î ÀÎÇÏ¿© ÁøÀÔÀÌ ºÒ°¡´É ÇÕ´Ï´Ù. Àá½Ã ÈÄ ´Ù½Ã ½ÃµµÇØ ÁÖ½Ã±â ¹Ù¶ø´Ï´Ù. 
					CPCMain::SendPacket_INDUN_GM_RESERVE(wActPCServerID, ActPCIID, &stIndunIn, 50000011);
					return;
				}

				if(0 == byIsCreate) // ±âÁ¸ ÀÎ´ø¿¡ ÀÔÀåÀÚ¸¸ ¿¹¾àÇÏ´Â °æ¿ì
				{
					CIndun* pIndun = GetIndunMgr()->Find(stIndunIn.uiID);
					if(!pIndun) // ±âÁ¸ÀÎ´øÀ» ¸øÃ£Àº °æ¿ì
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(INDUN_MG_RESERVE) -- if(!pIndun) \n");
						SC_ERROR(szError);
						sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u \n", stIndunIn.uiID, stIndunIn.wServerID, stIndunIn.uiLDTID);
						SC_ERROR(szError);

						CPCMain::SendPacket_INDUN_GM_RESERVE(wActPCServerID, ActPCIID, &stIndunIn, DEFAULT_ERROR_ID);
						return;
					}

					// ÀÌ¹Ì ¿¹¾àÀÚ ¸í´Ü¿¡ ÀÖ´ÂÁö °Ë»ç
					if(0 != pIndun->FindReserveMember(stIndunIn.iCharID))
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(INDUN_MG_RESERVE) -- if(0 != pIndun->FindReserveMember()) \n");
						SC_ERROR(szError);
						sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u, iCharID = %d \n", stIndunIn.uiID, stIndunIn.wServerID, stIndunIn.uiLDTID, stIndunIn.iCharID);
						SC_ERROR(szError);

						CPCMain::SendPacket_INDUN_GM_RESERVE(wActPCServerID, ActPCIID, &stIndunIn, DEFAULT_ERROR_ID);
						return;
					}

					// ÀÌ¹Ì ¸â¹ö ¸í´Ü¿¡ ÀÖ´ÂÁö °Ë»ç
					if(0 != pIndun->FindMember(stIndunIn.iCharID))
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(INDUN_MG_RESERVE) -- if(0 != pIndun->FindMember()) \n");
						SC_ERROR(szError);
						sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u, iCharID = %d \n", stIndunIn.uiID, stIndunIn.wServerID, stIndunIn.uiLDTID, stIndunIn.iCharID);
						SC_ERROR(szError);

						CPCMain::SendPacket_INDUN_GM_RESERVE(wActPCServerID, ActPCIID, &stIndunIn, DEFAULT_ERROR_ID);
						return;
					}

					// ¿¹¾àÀÚ¿¡ Ãß°¡
					if(!pIndun->AddReserveMember(stIndunIn.iCharID))
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(INDUN_MG_RESERVE) -- if(!pIndun->AddReserveMember()) \n");
						SC_ERROR(szError);
						sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u, iCharID = %d \n", stIndunIn.uiID, stIndunIn.wServerID, stIndunIn.uiLDTID, stIndunIn.iCharID);
						SC_ERROR(szError);

						CPCMain::SendPacket_INDUN_GM_RESERVE(wActPCServerID, ActPCIID, &stIndunIn, DEFAULT_ERROR_ID);
						return;
					}
				}
				else  // ½Å±Ô ÀÎ´øÀ» ¸¸µé°í ÀÔÀåÀÚ¸¦ ¿¹¾àÇÏ´Â °æ¿ì
				{
					CIndun* pIndun = GetIndunMgr()->Find(stIndunIn.uiID);
					if(pIndun) // »õ·Î¸¸µé¾î¾ßÇÏ´Âµ¥ ÀÌ¹Ì ÀÎ´øÀÌ ÀÖ´Â °æ¿ì
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(INDUN_MG_RESERVE) -- if(pIndun) \n");
						SC_ERROR(szError);
						sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u \n", stIndunIn.uiID, stIndunIn.wServerID, stIndunIn.uiLDTID);
						SC_ERROR(szError);

						CPCMain::SendPacket_INDUN_GM_RESERVE(wActPCServerID, ActPCIID, &stIndunIn, DEFAULT_ERROR_ID);
						return;
					}

					// ÀÎ´ø »ý¼º
					pIndun = CPCMain::CreateIndun(&stIndunIn);
					if(!pIndun) // ÀÎ´ø»ý¼º ½ÇÆÐ
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(INDUN_MG_RESERVE) -- if(!pIndun) \n");
						SC_ERROR(szError);
						sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u, iCharID = %d \n", stIndunIn.uiID, stIndunIn.wServerID, stIndunIn.uiLDTID, stIndunIn.iCharID);
						SC_ERROR(szError);

						CPCMain::SendPacket_INDUN_GM_RESERVE(wActPCServerID, ActPCIID, &stIndunIn, DEFAULT_ERROR_ID);
						return;
					}

					// 2008.07.17 dhpark ÀÎ´ø»ý¼º½Ã ·Î±×±â·Ï
					char szError[512] = {0,};
					sprintf(szError, "INDUN_MG_RESERVE -- Create Indun \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiID = %u, uiLDTID = %u, wServerID = %d, byType = %d, StageID = %d, CharID = %d \n", pIndun->GetID(), pIndun->GetLDTID(), g_ServerID, pIndun->GetType(), pIndun->GetStageID(), pIndun->GetCharID());
					SC_ERROR(szError);
					
					// ÀÎ´ø Ãß°¡
					if(!GetIndunMgr()->Add(pIndun->GetID(), pIndun))
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(INDUN_MG_RESERVE) -- if(!GetIndunMgr()->Add()) \n");
						SC_ERROR(szError);
						sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u, iCharID = %d \n", stIndunIn.uiID, stIndunIn.wServerID, stIndunIn.uiLDTID, stIndunIn.iCharID);
						SC_ERROR(szError);

						CPCMain::SendPacket_INDUN_GM_RESERVE(wActPCServerID, ActPCIID, &stIndunIn, DEFAULT_ERROR_ID);
						return;
					}

					// SynchMap Ãß°¡
					if(!GetSynchManager()->AddIndun(pIndun->GetStageID(), pIndun->GetID()))
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(INDUN_MG_RESERVE) -- if(!GetSynchManager()->AddIndun()) \n");
						SC_ERROR(szError);
						sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u, iCharID = %d, uiStageID = %u \n", stIndunIn.uiID, stIndunIn.wServerID, stIndunIn.uiLDTID, stIndunIn.iCharID, pIndun->GetStageID());
						SC_ERROR(szError);

						CPCMain::SendPacket_INDUN_GM_RESERVE(wActPCServerID, ActPCIID, &stIndunIn, DEFAULT_ERROR_ID);
						return;
					}
					
					// ¿¹¾àÀÚ Ãß°¡
					if(!pIndun->AddReserveMember(stIndunIn.iCharID))
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(INDUN_MG_RESERVE) -- if(!pIndun->AddReserveMember()) \n");
						SC_ERROR(szError);
						sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u, iCharID = %d \n", stIndunIn.uiID, stIndunIn.wServerID, stIndunIn.uiLDTID, stIndunIn.iCharID);
						SC_ERROR(szError);

						CPCMain::SendPacket_INDUN_GM_RESERVE(wActPCServerID, ActPCIID, &stIndunIn, DEFAULT_ERROR_ID);
						return;
					}

					// ÀÎ´ø¿¡ ¸÷/¸ÊÀÌº¥Æ®¸¦ ¹èÄ¡ÇÕ´Ï´Ù.
					if(!(INDUN_TYPE_GUILD == pIndun->GetType() && 1 == byIndunFinish))
					{
						GetMobManager2()->ArrangeMOB(pIndun->GetID(), pIndun->GetStageID());
					}
					GetEventManager()->ArrangeMapEvents(pIndun->GetID(), pIndun->GetStageID());

					// ±æµå¹æÀÎ °æ¿ì ¹¦¸ñ / ±æµåÀÎ´øÆ÷Å»ÀÌº¥Æ®¸¦ »ý¼ºÇÕ´Ï´Ù.
					if(INDUN_TYPE_GUILD == pIndun->GetType())
					{
						if(0 < uiCropID)
						{
							CROPINFO* pCropInfo = GetCropInfoList()->Find(uiCropID);
							if(pCropInfo)
							{
								for(int i=0; i<pCropInfo->iTotalCnt_EventID_Create; i++)
								{
									GetEventManager()->CreateMapEvent(pCropInfo->arrEventID_Create[i], pIndun->GetID());
								}
							}
						}

						if(0 < iEventID)
						{
							GetEventManager()->CreateMapEvent(iEventID, pIndun->GetID());
						}
					}
				}

				CPCMain::SendPacket_INDUN_GM_RESERVE(wActPCServerID, ActPCIID, &stIndunIn, 0);
			}
			break;

		// ÀÎ´ø ÀÔÀå ¿äÃ» °á°ú
		//INDUN_MG_IN,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		// INDUNIN			stIndunIn;							// ÀÎ´øÀÔÀåÁ¤º¸
		case INDUN_MG_IN:
			{
				INSTANCE_ID			ActPCIID = 0;						// ¿äÃ»ÀÚÀÇ InstanceID
				GLOBAL_STRING_ID	ErrorID = 0;
				INDUNIN				stIndunIn;							// ÀÎ´øÀÔÀåÁ¤º¸
				memset(&stIndunIn, 0, sizeof(INDUNIN));

				GETVALUE(ActPCIID);
				GETVALUE(ErrorID);
				if(0 == ErrorID)
				{
					GETDATA(&stIndunIn, sizeof(INDUNIN));
				}

				CPC* pActPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(INDUN_MG_IN) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
					SC_ERROR(szError);
					return;
				}

				CPCMain::SendPacket_INDUN_SC_IN(pActPC, ErrorID, stIndunIn.uiID, stIndunIn.wServerID);
#ifdef __ADD_CHATROOM
				if(PEERTYPE_SERVER_GS == g_iServerType) // (ÇöÀç ´ëÈ­¹æÀÎ °æ¿ì Á¦¿Ü, ÀÎ´ø¿¡¼­ ÀÔÀåÇÏ´Â °æ¿ì Ã³¸®.)
				{
					// PC ÀÇ À§Ä¡ Á¤º¸ ¸Þ¸ð¸® ¶Ç´Â DB ÀúÀå ÈÄ.
					PCSTATUS_POS stPos;
					((CPC*)pActPC)->MakePos(&stPos);
					CPCMain::SendPacket_PCSTATUS_SD_PREVIOUS_POS((CPC*)pActPC, &stPos); // Send To DB
				}
#endif
			}
			break;

		// ÀÎ´ø ÃÊ±âÈ­ ¿äÃ». À¯Àú°¡ ¼ÒÀ¯ÇÏ°í ÀÖ´Â ¸ðµç ÀÎ´ø¿¡ ¿äÃ»ÇÕ´Ï´Ù.
		//INDUN_MG_INIT_RECV,
		// UINT16			wActPCServerID;						// ¿äÃ»ÀÚÀÇ ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT32			uiIndunID;							// ÀÎ´ø¾ÆÀÌµð
		case INDUN_MG_INIT_RECV:
			{
				UINT16				wActPCServerID = 0;					// ¿äÃ»ÀÚÀÇ ¼­¹ö¾ÆÀÌµð
				INSTANCE_ID			ActPCIID = 0;						// ¿äÃ»ÀÚÀÇ InstanceID
				UINT32				uiIndunID;							// ÀÎ´ø¾ÆÀÌµð

				GETVALUE(wActPCServerID);
				GETVALUE(ActPCIID);
				GETVALUE(uiIndunID);

				CIndun* pIndun = GetIndunMgr()->Find(uiIndunID);
				if(!pIndun) // ±âÁ¸ÀÎ´øÀ» ¸øÃ£Àº °æ¿ì
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(INDUN_MG_INIT_RECV) -- if(!pIndun) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiID = %u \n", uiIndunID);
					SC_ERROR(szError);

					// ÀÎ´øÀ» ¸øÃ£¾Ò´Ù¸é ÀÎ´øÀÔÀåÁ¤º¸ »èÁ¦¸¦ À§ÇØ¼­ ¼º°øÃë±ÞÇÔ.
					CPCMain::SendPacket_INDUN_GM_INIT_RECV(wActPCServerID, ActPCIID, uiIndunID, 0);
					return;
				}

				// 2008.07.10 dhpark ÀÎ´øÁøÀÔÁßÀÎ ÆÀ¿øÀÌ ÀÖÀ»¶§ ÆÀÀåÀÌ ÀÎ´øÃÊ±âÈ­½Ã ÀÎ´øÁøÀÔÁßÀÌ´ø ÆÀ¿øÀÌ ¼­¹ö¿ÍÀÇ ¿¬°áÀÌ Á¾·áµÇ´Â °æ¿ì°¡ ¹ß»ýÇÏ¿© °æ¿ì¸¦ ÃÖ¼ÒÈ­ÇÏ±â À§ÇØ¼­ ÀÎ´øÀÔÀå¿¹¾àÀÚ°¡ ÀÖ¾îµµ ÆÄ±«µÇÁö ¾Êµµ·Ï Á¶°ÇÀ» Ãß°¡ÇÕ´Ï´Ù.
				if(0 < pIndun->GetReserveMemberCnt() || 0 < pIndun->GetMemberCnt())
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(INDUN_MG_INIT_RECV) -- if(0 < pIndun->GetMemberCnt()) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiID = %u \n", uiIndunID);
					SC_ERROR(szError);

					// %s ÀÎ´øÀ» ÃÊ±âÈ­ ÇÒ ¼ö ¾ø½À´Ï´Ù.
					CPCMain::SendPacket_INDUN_GM_INIT_RECV(wActPCServerID, ActPCIID, uiIndunID, 50000004);
					return;
				}

				// ÀÎ´øÆÄ±«
				GetIndunMgr()->Destroy(uiIndunID);

				CPCMain::SendPacket_INDUN_GM_INIT_RECV(wActPCServerID, ActPCIID, uiIndunID, 0);
			}
			break;

		// ÀÎ´ø ÃÊ±âÈ­ ¿äÃ» °á°ú. ¼ÒÀ¯ÇÏ°í ÀÖ´Â ÀÎ´øÀÌ ¾øÀ¸¸é uiIndunLDTIDÀÌ 0ÀÔ´Ï´Ù.
		//INDUN_MG_INIT,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT32			uiIndunLDTID;						// ÀÎ´ø LDT ¾ÆÀÌµð
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		case INDUN_MG_INIT:
			{
				INSTANCE_ID			ActPCIID = 0;						// ¿äÃ»ÀÚÀÇ InstanceID
				UINT32				uiIndunLDTID;						// ÀÎ´ø LDT ¾ÆÀÌµð
				GLOBAL_STRING_ID	ErrorID = 0;

				GETVALUE(ActPCIID);
				GETVALUE(uiIndunLDTID);
				GETVALUE(ErrorID);

				CPC* pActPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(INDUN_MG_INIT) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, uiIndunLDTID = %u, ErrorID = %u \n", ActPCIID, uiIndunLDTID, ErrorID);
					SC_ERROR(szError);
					return;
				}

				CPCMain::SendPacket_INDUN_SC_INIT(pActPC, uiIndunLDTID, ErrorID);
			}
			break;

		case FDS_MG_NOTICE:
			{
				SERVER_ID	uiServerID = 0;
				UINT32		uiOnlineMinutes = 0;
				UINT32		uiOfflineMinutes = 0;
				UINT32		uiUserID = 0;
				UINT32		uiOption = 0;

				GETVALUE(uiServerID);
				GETVALUE(uiOnlineMinutes);
				GETVALUE(uiOfflineMinutes);
				GETVALUE(uiUserID);
				GETVALUE(uiOption);

#ifdef _DEBUG	
				DebugPrint("FDS_MG_NOTICE : [%d] [%d][%d][%d] [%d]\n",uiServerID,uiOnlineMinutes,uiOfflineMinutes,uiUserID,uiOption);
#endif		
				CPCMain::FDS_Notice(uiUserID,uiOnlineMinutes,uiOfflineMinutes,uiOption);
			}
			break;

		case FDS_MG_QUERYSTATE:
			{
				SERVER_ID	uiServerID = 0;
				UINT32		uiOnlineMinutes = 0;
				UINT32		uiOfflineMinutes = 0;
				UINT32		uiUserID = 0;
				UINT32		uiOption = 0;

				GETVALUE(uiServerID);
				GETVALUE(uiOnlineMinutes);
				GETVALUE(uiOfflineMinutes);
				GETVALUE(uiUserID);
				GETVALUE(uiOption);

#ifdef _DEBUG	
				DebugPrint("FDS_MG_QUERYSTATE : [%d] [%d][%d][%d] [%d]\n",uiServerID,uiOnlineMinutes,uiOfflineMinutes,uiUserID,uiOption);
#endif		
				CPCMain::FDS_QueryState(uiUserID,uiOnlineMinutes,uiOfflineMinutes,uiOption);
			}
			break;

		// ÆÀÃÊ´ë °á°ú. ¿¡·¯ÀÏ °æ¿ì¸¸ »ç¿ëµÊ.
		//TEAM_MG_REQUEST,
		// INSTANCE_ID		ActPCIID;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
		// char				szRcvCharName[LEN_NAME+1];		// ´ë»óÀÚÄ³¸¯ÅÍ¸í
		// GLOBAL_STRING_ID	ErrorID;						// ¿¡·¯¾ÆÀÌµð
		case TEAM_MG_REQUEST:
			{
				INSTANCE_ID			ActPCIID = 0;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
				char				szRcvCharName[LEN_NAME+1];			// ´ë»óÀÚÄ³¸¯ÅÍ¸í
				GLOBAL_STRING_ID	ErrorID = 0;						// ¿¡·¯¾ÆÀÌµð

				GETVALUE(ActPCIID);
				GETDATA(szRcvCharName, LEN_NAME+1);
				GETVALUE(ErrorID);

				CPC* pActPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(TEAM_MG_REQUEST) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, szRcvCharName = %s, ErrorID = %u \n", ActPCIID, szRcvCharName, ErrorID);
					SC_ERROR(szError);
					return;
				}

				CPCMain::SendPacket_TEAM_SC_REQUEST(pActPC, szRcvCharName, ErrorID);
			}
			break;

		// ÆÀÃÊ´ë. ´ë»óÀÚÀÇ Ã¤³Î¿¡ ¼Û½Å
		//TEAM_MG_REQUEST_RECV,
		// UINT16			wActServerID;					// ¿äÃ»ÀÚ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID		ActPCIID;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
		// INSTANCE_ID		RcvPCIID;						// ´ë»óÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð(´ë»óÀÚ¼­¹ö¿¡¼­ °Ë»ö¿ë)
		// char				szActCharName[LEN_NAME+1];		// ¿äÃ»ÀÚÄ³¸¯ÅÍ¸í
		// char				szRcvCharName[LEN_NAME+1];		// ´ë»óÀÚÄ³¸¯ÅÍ¸í
		case TEAM_MG_REQUEST_RECV:
			{
				UINT16				wActServerID;						// ¿äÃ»ÀÚ¼­¹ö¾ÆÀÌµð
				INSTANCE_ID			ActPCIID = 0;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
				INSTANCE_ID			RcvPCIID;							// ´ë»óÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð(´ë»óÀÚ¼­¹ö¿¡¼­ °Ë»ö¿ë)
				char				szActCharName[LEN_NAME+1];			// ¿äÃ»ÀÚÄ³¸¯ÅÍ¸í
				char				szRcvCharName[LEN_NAME+1];			// ´ë»óÀÚÄ³¸¯ÅÍ¸í

				GETVALUE(wActServerID);
				GETVALUE(ActPCIID);
				GETVALUE(RcvPCIID);
				GETDATA(szActCharName, LEN_NAME+1);
				GETDATA(szRcvCharName, LEN_NAME+1);

				GLOBAL_STRING_ID	ErrorID = 0;						// ¿¡·¯¾ÆÀÌµð

				// ´ë»óÀÚÀÇ Á¤º¸¸¦ °¡Á®¿À°í ÆÀÃÊ´ë¸¦ ¹ÞÀ»¼öÀÖ´ÂÁö °Ë»ç
				CPC* pRcvPC = GetPCMgr()->Find(RcvPCIID);
				CLTAutoPtr<CPC> apRcvPC(pRcvPC);
				if(!pRcvPC)
				{
					ErrorID = 5013000; // GLOBAL_STRING_ID 5013000 : ## ´ÔÀ» Ã£À» ¼ö ¾ø½À´Ï´Ù.
					CPCMain::SendPacket_TEAM_GM_REQUEST_RECV(wActServerID, ActPCIID, szRcvCharName, ErrorID);
					return;
				}

				// »óÅÂ °Ë»ç(Rcv)
				if(!pRcvPC->CheckDoing(DOING_PLAY))
				{
					ErrorID = DEFAULT_ERROR_ID_TARGET; // GLOBAL_STRING_ID 4000003 : »ó´ë¹æÀº ÇöÀç ±× ÀÏÀ» ÇÒ ¼ö ¾ø½À´Ï´Ù.
					CPCMain::SendPacket_TEAM_GM_REQUEST_RECV(wActServerID, ActPCIID, szRcvCharName, ErrorID);
					return;
				}

				// Game Option : ÆÀ ¿äÃ» Çã¿ë »óÅÂÀÎ°¡?
				if(!pRcvPC->ActionRestrict_IsAllowed(SSO_REQ_TEAM))
				{
					ErrorID = DEFAULT_ERROR_ID_TARGET; // GLOBAL_STRING_ID 4000003 : »ó´ë¹æÀº ÇöÀç ±× ÀÏÀ» ÇÒ ¼ö ¾ø½À´Ï´Ù.
					CPCMain::SendPacket_TEAM_GM_REQUEST_RECV(wActServerID, ActPCIID, szRcvCharName, ErrorID);
					return;
				}

				// ´ë»óÀÚ°¡ ÆÀ¿¡ °¡ÀÔµÇ¾î ÀÖ´ÂÁö °Ë»ç
				CTeam* pRcvTeam = GetTeamMgr()->Find(pRcvPC->GetTeamID());
				if(pRcvTeam)
				{
					ErrorID = 4002001; // GLOBAL_STRING_ID 4002001 : ## ´ÔÀº ÀÌ¹Ì ´Ù¸¥ ÆÀ¿¡ °¡ÀÔµÇ¾î ÀÖ½À´Ï´Ù.
					CPCMain::SendPacket_TEAM_GM_REQUEST_RECV(wActServerID, ActPCIID, szRcvCharName, ErrorID);
					return;
				}

				// ´ë»óÀÚ¿¡°Ô ÆÀ¿äÃ» ¼Û½Å(¼º°ø½Ã)
				ErrorID = 0;
				CPCMain::SendPacket_TEAM_SC_REQUEST(pRcvPC, szActCharName, ErrorID);
			}
			break;

		// ÆÀÃÊ´ë ¼ö¶ô °á°ú. ¿¡·¯ÀÏ °æ¿ì´Â ´ë»óÀÚ¿¡°Ô¸¸ ¼Û½Å. ¼º°øÀÌ¸é ÇØ´ç Ã¤³ÎÀÇ ¸â¹öµé¿¡°Ô ¼Û½Å(Ã¤³Î¸¶´Ù ÆÐÅ¶À» 1°³¸¸ ¹ÞÀ½)
		//TEAM_MG_JOIN,
		// UINT16					wActServerID;					// ¿äÃ»ÀÚ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID				ActPCIID;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
		// char						szActCharName[LEN_NAME+1];		// ¿äÃ»ÀÚÄ³¸¯ÅÍ¸í
		// INSTANCE_ID				RcvPCIID;						// ´ë»óÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð(´ë»óÀÚ¼­¹ö¿¡¼­ °Ë»ö¿ë)
		// UINT16					wRcvServerID;					// ´ë»óÀÚ¼­¹ö¾ÆÀÌµð
		// char						szRcvCharName[LEN_NAME+1];		// ´ë»óÀÚÄ³¸¯ÅÍ¸í
		// GLOBAL_STRING_ID			ErrorID;						// ¿¡·¯¾ÆÀÌµð
		// UINT8					byLootingRule;					// ·çÆÃ·ê(0:Â÷·Ê´ë·Î,1:·£´ý,2:ÀÚÀ¯)
		// int						iCnt;							// ÆÀ¿ø¼ö
		// TEAM_MEMBER_FORSERVER	stMember;						// ¼­¹ö¿ëÆÀ¿øÁ¤º¸
		// ...														// ÆÀ¿ø¼ö¸¸Å­
		case TEAM_MG_JOIN:
			{
				UINT16					wActServerID;					// ¿äÃ»ÀÚ¼­¹ö¾ÆÀÌµð
				INSTANCE_ID				ActPCIID;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
				char					szActCharName[LEN_NAME+1];		// ¿äÃ»ÀÚÄ³¸¯ÅÍ¸í
				INSTANCE_ID				RcvPCIID;						// ´ë»óÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð(´ë»óÀÚ¼­¹ö¿¡¼­ °Ë»ö¿ë)
				UINT16					wRcvServerID;					// ´ë»óÀÚ¼­¹ö¾ÆÀÌµð
				char					szRcvCharName[LEN_NAME+1];		// ´ë»óÀÚÄ³¸¯ÅÍ¸í
				GLOBAL_STRING_ID		ErrorID;						// ¿¡·¯¾ÆÀÌµð
				UINT32					uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð
				UINT8					byLootingRule;					// ·çÆÃ·ê(0:Â÷·Ê´ë·Î,1:·£´ý,2:ÀÚÀ¯)
				int						iCnt;							// ÆÀ¿ø¼ö
				TEAM_MEMBER_FORSERVER	arrMember[TEAM_MAX_MEMBER];		// ¼­¹ö¿ëÆÀ¿øÁ¤º¸
				memset(arrMember, 0, sizeof(TEAM_MEMBER_FORSERVER)*TEAM_MAX_MEMBER);

				GETVALUE(wActServerID);
				GETVALUE(ActPCIID);
				GETDATA(szActCharName, LEN_NAME+1);
				GETVALUE(wRcvServerID);
				GETVALUE(RcvPCIID);
				GETDATA(szRcvCharName, LEN_NAME+1);
				GETVALUE(ErrorID);
				if(0 == ErrorID) // ¼º°øÀÌ¸é
				{
					GETVALUE(uiActTeamID);
					GETVALUE(byLootingRule);
					GETVALUE(iCnt);
					for(int i=0; i<iCnt; i++)
					{
						GETDATA(&arrMember[i], sizeof(TEAM_MEMBER_FORSERVER));
					}
				}

				if(0 != ErrorID) // ½ÇÆÐ¸é ´ë»óÀÚ¿¡°Ô¸¸ ¼Û½Å
				{
					// ¿¡·¯´Â ´ë»óÀÚ¿¡°Ô¸¸ ¼Û½ÅµÇ´Ï ´ë»óÀÚ¼­¹ö¿Í °°¾Æ¾ßÇÕ´Ï´Ù.
					if(g_ServerID == wRcvServerID)
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(TEAM_MG_JOIN) -- if(g_ServerID == wRcvServerID) \n");
						SC_ERROR(szError);
						sprintf(szError, "    szActCharName = %s, szRcvCharName = %s, ErrorID = %u, g_ServerID = %d, wRcvServerID = %d \n", szActCharName, szRcvCharName, ErrorID, g_ServerID, wRcvServerID);
						SC_ERROR(szError);
						return;
					}
					
					// ´ë»óÀÚÀÇ Á¤º¸¸¦ °¡Á®¿É´Ï´Ù.
					CPC* pRcvPC = GetPCMgr()->Find(RcvPCIID);
					CLTAutoPtr<CPC> apRcvPC(pRcvPC);
					if(!pRcvPC)
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(TEAM_MG_JOIN) -- if(!pRcvPC) \n");
						SC_ERROR(szError);
						sprintf(szError, "    szActCharName = %s, szRcvCharName = %s, ErrorID = %u \n", szActCharName, szRcvCharName, ErrorID);
						SC_ERROR(szError);
						return;
					}
					
					CPCMain::SendPacket_TEAM_SC_JOIN(pRcvPC, szActCharName, pRcvPC->GetGUID(), szRcvCharName, ErrorID);
					return;
				}

				// ¼º°ø½Ã Ã³¸®. ÆÀ¿øÀÌ Á¸ÀçÇÏ´Â ¸ðµç Ã¤³Î¿¡ 1¹ø¾¿ ¿É´Ï´Ù.(¿äÃ»ÀÚ, ´ë»óÀÚ Æ÷ÇÔ)

				// ¿äÃ»ÀÚ¸â¹öÁ¤º¸ Ã£±â
				int iActMemberIndex = TEAM_MAX_MEMBER;
				for(int i=0; i<iCnt; i++)
				{
					if(arrMember[i].uiInstanceID == ActPCIID && arrMember[i].wServerID == wActServerID)
					{
						iActMemberIndex = i;
						break;
					}
				}

				if(TEAM_MAX_MEMBER == iActMemberIndex)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(TEAM_MG_JOIN) -- if(TEAM_MAX_MEMBER == iActMemberIndex) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, szActCharName = %s, ErrorID = %u \n", ActPCIID, szActCharName, ErrorID);
					SC_ERROR(szError);
					return;
				}

				// ´ë»óÀÚ¸â¹öÁ¤º¸ Ã£±â
				int iRcvMemberIndex = TEAM_MAX_MEMBER;
				for(int i=0; i<iCnt; i++)
				{
					if(arrMember[i].uiInstanceID == RcvPCIID && arrMember[i].wServerID == wRcvServerID)
					{
						iRcvMemberIndex = i;
						break;
					}
				}

				if(TEAM_MAX_MEMBER == iRcvMemberIndex)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(TEAM_MG_JOIN) -- if(TEAM_MAX_MEMBER == iRcvMemberIndex) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, szRcvCharName = %s, ErrorID = %u \n", ActPCIID, szRcvCharName, ErrorID);
					SC_ERROR(szError);
					return;
				}

				// ÆÀ°Ë»ö
				CTeam* pActTeam = GetTeamMgr()->Find(uiActTeamID);
				if(pActTeam) // ÆÀÀÌ ÀÖÀ¸¸é(±âÁ¸ÆÀ¿¡ Âü¿©ÇÏ´Â °æ¿ì)
				{
					pActTeam->AddMember(&arrMember[iRcvMemberIndex]);
				}
				else // ÆÀÀÌ ¾øÀ¸¸é(½Å±ÔÆÀÀ» »ý¼ºÇÏ´Â °æ¿ì ¶Ç´Â ±âÁ¸ÆÀ¿¡ ÆÀ¿øÀÌ ¾ø´Â Ã¤³Î¿¡¼­ Âü¿©ÇÏ´Â °æ¿ì)
				{
					pActTeam = new CTeam;
					pActTeam->SetID(uiActTeamID); // ¾ÆÀÌµð¸¦ ¼³Á¤ÇØ¾ßÇÕ´Ï´Ù. ¾ÆÀÌµð´Â MS¿¡¼­ °ü¸®ÇÔ.
					pActTeam->SetLootingRule(byLootingRule);
					for(int i=0; i<iCnt; i++)
					{
						pActTeam->AddMember(&arrMember[i]);
					}
					// ÆÀ¸Å´ÏÀú¿¡ Ãß°¡
					if(!GetTeamMgr()->Add(pActTeam->GetID(), pActTeam))
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(TEAM_MG_JOIN) -- if(!GetTeamMgr()->Add())\n");
						SC_ERROR(szError);
						sprintf(szError, "    ActPCIID = %u, szRcvCharName = %s, uiTeamID = %u \n", ActPCIID, szRcvCharName, pActTeam->GetID());
						SC_ERROR(szError);

						delete pActTeam;
					}
					
					// ¿äÃ»ÀÚ°¡ Ã¤³Î³»¿¡ ÀÖÀ¸¸é ¿À¶óÀû¿ë / ÆÀ¼³Á¤
					if(g_ServerID == wActServerID)
					{
						// ¿äÃ»ÀÚÀÇ Á¤º¸¸¦ °¡Á®¿É´Ï´Ù.
						CPC* pActPC = GetPCMgr()->Find(ActPCIID);
						CLTAutoPtr<CPC> apActPC(pActPC);
						if(pActPC)
						{
							// ¿äÃ»ÀÚ ÆÀ¼³Á¤
							pActPC->SetTeamID(pActTeam->GetID());

							// ¿äÃ»ÀÚÀÇ ¿À¶óÀÌÆÑÆ® ¾ò±â
							EFFECT SelfAuraEff[MAX_CHAR_AURA_EFFECT] = {0,};
							int iSelfAuraCount = CPCMain::GetAllAuraEffect(pActPC, SelfAuraEff);
							CPCMain::GiveChildEffectByAllAura(pActPC, iSelfAuraCount, SelfAuraEff, pActPC);
						}
					}
				}

				// Å¬¶óÀÌ¾ðÆ®¿ë TEAM_MEMBER Á¤º¸ ¸¸µé±â
				TEAM_MEMBER arrTeam_Member[TEAM_MAX_MEMBER];
				memset(arrTeam_Member, 0, sizeof(TEAM_MEMBER)*TEAM_MAX_MEMBER);
				CPCMain::MakeTeamMemberInfo(pActTeam, arrTeam_Member);

				// ´ë»óÀÚ°¡ Ã¤³Î³»¿¡ ÀÖÀ¸¸é ¿À¶óÀû¿ë / ÆÀ¼³Á¤
				if(g_ServerID == wRcvServerID)
				{
					// ´ë»óÀÚÀÇ Á¤º¸¸¦ °¡Á®¿É´Ï´Ù.
					CPC* pRcvPC = GetPCMgr()->Find(RcvPCIID);
					CLTAutoPtr<CPC> apRcvPC(pRcvPC);
					if(pRcvPC)
					{
						// ´ë»óÀÚ ÆÀ¼³Á¤
						pRcvPC->SetTeamID(pActTeam->GetID());

						// ½Å±ÔÆÀ¸É¹öÀÇ ¿À¶óÀÌÆÑÆ® ¾ò±â
						EFFECT NewMemberAuraEff[MAX_CHAR_AURA_EFFECT] = {0,};
						EFFECT OldMemberAuraEff[MAX_CHAR_AURA_EFFECT] = {0,};
						int iNewMemberAuraCount = CPCMain::GetAllAuraEffect(pRcvPC, NewMemberAuraEff);

						// ÆÀ¿øµé¿¡°Ô ¼Û½Å
						CPC* pSendPC = NULL;
						CEffectInfo* pEffectInfo = NULL;
						SynchRegionSet RegionSet;
						CPCMain::GetAroundRegions(pRcvPC, RegionSet);
						for(int i=0; i<pActTeam->GetMemberCnt(); i++)
						{
							// Ã¤³ÎÀÌ ´Ù¸£¸é ÆÐ½º(ÆÀ¿ùµåÈ­)
							if(g_ServerID != pActTeam->GetMember(i)->wServerID) continue;
							pSendPC = GetPCMgr()->Find(pActTeam->GetMember(i)->uiInstanceID);
							CLTAutoPtr<CPC> apSendPC(pSendPC);
							if(pSendPC)
							{
								// ÆÄÆ¼¿ø Á¤º¸º¸³»±â
								CPCMain::SendPacket_TEAM_SC_JOIN(pSendPC, szActCharName, GetGlobalID(CLASS_ID_AVATAR, RcvPCIID), szRcvCharName, 0, pActTeam->GetLootingRule(), pActTeam->GetMemberCnt(), arrTeam_Member);

								if(CPCMain::IsInRegions(pSendPC, pRcvPC->GetStageID(), pRcvPC->GetMapGroupID(), RegionSet)) 
								{
									// ½Å±Ô¸É¹ö -> ÆÀ¸É¹ö
									CPCMain::GiveChildEffectByAllAura(pRcvPC, iNewMemberAuraCount, NewMemberAuraEff,pSendPC);

									// ÆÀ¸É¹ö -> ½Å±Ô¸É¹ö
									if(pSendPC != pRcvPC )
									{
										int iOldMemberAuraCount = CPCMain::GetAllAuraEffect(pSendPC, OldMemberAuraEff);
										CPCMain::GiveChildEffectByAllAura(pSendPC, iOldMemberAuraCount, OldMemberAuraEff,pRcvPC);
									}
								}
							}
						}
					}
				}
				else // ´ë»óÀÚ°¡ Ã¤³Î³»¿¡ ¾ø´Â °æ¿ì
				{
					// ÆÀ¿øµé¿¡°Ô ¼Û½Å
					CPC* pSendPC = NULL;
					for(int i=0; i<pActTeam->GetMemberCnt(); i++)
					{
						// Ã¤³ÎÀÌ ´Ù¸£¸é ÆÐ½º(ÆÀ¿ùµåÈ­)
						if(g_ServerID != pActTeam->GetMember(i)->wServerID) continue;
						pSendPC = GetPCMgr()->Find(pActTeam->GetMember(i)->uiInstanceID);
						CLTAutoPtr<CPC> apSendPC(pSendPC);
						if(pSendPC)
						{
							// ÆÄÆ¼¿ø Á¤º¸º¸³»±â
							CPCMain::SendPacket_TEAM_SC_JOIN(pSendPC, szActCharName, GetGlobalID(CLASS_ID_AVATAR, RcvPCIID), szRcvCharName, 0, pActTeam->GetLootingRule(), pActTeam->GetMemberCnt(), arrTeam_Member);
						}
					}
				}
#ifdef _ADD_WEDDING
				CPC* pRcvPC = GetPCMgr()->Find(RcvPCIID);
				CLTAutoPtr<CPC> apRcvPC(pRcvPC);
				if(pRcvPC)
				{
					//´ë»óÀÚ¿¡ °áÈ¥(±³Á¦)»ó´ëÀÚ°¡ ÀÖÀ»°æ¿ì È¿°ú³Ö±â
					if(pRcvPC->GetWedding()->GetStatus() != WEDDING_STATUS_NONE)
					{
						//°°ÀºÃ¤³Î¿¡ ÀÖÀ»°æ¿ì¸¸ ÇØ´ç	
						CPC* pPartPC = GetPCMgr()->FindByCharID(pRcvPC->GetWedding()->GetPartCharID());
						CLTAutoPtr<CPC> apPartPC(pPartPC);

						if(pPartPC)
						{
							//°°Àº ÆÄÆ¼¿¡ ÀÖ´Ù¸é
							if(pActTeam->FindMember(pRcvPC->GetWedding()->GetPartCharID()))
							{
								pRcvPC->OnWeddingEffect();
								pPartPC->OnWeddingEffect();
							}
						}
					}
				}
#endif
			}
			break;

		// ÆÀÅ»Åð
		//TEAM_MG_SECEDE,
		// UINT32					uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð
		// INT32					iActCharID;						// ¿äÃ»ÀÚÄ³¸¯ÅÍDBÅ°
		case TEAM_MG_SECEDE:
			{
				UINT32					uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð
				INT32					iActCharID;						// ¿äÃ»ÀÚÄ³¸¯ÅÍDBÅ°

				GETVALUE(uiActTeamID);
				GETVALUE(iActCharID);

				// ÆÀ¿øÀÌ Á¸ÀçÇÏ´Â ¸ðµç Ã¤³Î¿¡ 1¹ø¾¿ ¿É´Ï´Ù. Ã¤³Î¿¡ ¼ÓÇÑ ÆÀ¿øÀÌ ¾øÀ¸¸é ÆÀÁ¤º¸¸¦ »èÁ¦ÇÕ´Ï´Ù.

				// ÆÀ°Ë»ö
				CTeam* pActTeam = GetTeamMgr()->Find(uiActTeamID);
				if(!pActTeam)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(TEAM_MG_SECEDE) -- if(!pActTeam) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiActTeamID = %u, iActCharID = %d \n", uiActTeamID, iActCharID);
					SC_ERROR(szError);
					return;
				}
				
				// Å»Åð¸â¹ö°Ë»ö
				TEAM_MEMBER_FORSERVER* pActMember = pActTeam->FindMember(iActCharID);
				if(!pActMember)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(TEAM_MG_SECEDE) -- if(!pActMember) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiActTeamID = %u, iActCharID = %d \n", uiActTeamID, iActCharID);
					SC_ERROR(szError);
					return;
				}

				// Å»ÅðÀÚ°¡ ÀÖ´Â Ã¤³ÎÀÎ °æ¿ì ¿À¶óÁö¿ì±âÃ³¸®
				if(g_ServerID == pActMember->wServerID)
				{
					CPC* pActPC = GetPCMgr()->Find(pActMember->uiInstanceID);
					CLTAutoPtr<CPC> apActPC(pActPC);
					if(pActPC)
					{
						// ÆÄÆ¼Å»ÅðÀÌ¹Ç·Î ÆÄÆ¼¿À¶ó¸ðµÎÁö¿ì±â
						CPCMain::RemoveAuraChildEffect(pActPC);

						// Å»ÅðÀÚ°¡ ÁØ ¿À¶ó¸¦ ÆÀ¿øµé¿¡°Ô¼­ Á¦°Å
						SynchRegionSet RegionSet;
						CPCMain::GetAroundRegions(pActPC, RegionSet);
						CPCMain::RemoveAllAuraChildEffectInParty(pActPC, pActTeam, RegionSet);
					}
				}

				// ÆÀ¿øµé¿¡°Ô ÆÀÅ»Åð¸¦ ¹Ì¸® ¾Ë¸³´Ï´Ù.
				CPC* pSendPC = NULL;
				for(int i=0; i<pActTeam->GetMemberCnt(); i++)
				{
					// Ã¤³ÎÀÌ ´Ù¸£¸é ÆÐ½º(ÆÀ¿ùµåÈ­)
					if(g_ServerID != pActTeam->GetMember(i)->wServerID) continue;
					pSendPC = GetPCMgr()->Find(pActTeam->GetMember(i)->uiInstanceID);
					CLTAutoPtr<CPC> apSendPC(pSendPC);
					if(pSendPC)
					{
						CPCMain::SendPacket_TEAM_SC_SECEDE2(pSendPC, pActMember->iCharID);
					}
				}
#ifdef _ADD_WEDDING
				//ÆÀ Å»Åð½Ã È¿°ú Áö¿ì±â
				CPC* pActPC = GetPCMgr()->FindByCharID(iActCharID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(pActPC)
				{
					if(pActPC->GetWedding()->GetStatus() != WEDDING_STATUS_NONE)
					{
						CPC* pPartPC = GetPCMgr()->FindByCharID(pActPC->GetWedding()->GetPartCharID());
						CLTAutoPtr<CPC> apPartPC(pPartPC);
						if(pPartPC)
						{
							if(pActTeam->FindMember(pActPC->GetWedding()->GetPartCharID()))
							{
								pActPC->OffWeddingEffect();
								pPartPC->OffWeddingEffect();
							}
						}

						CPCMain::SendPacket_WEDDING_SD_UPDATE_LP(pActPC);
					}
				}
#endif
				// ½ÇÁ¦Ã³¸®
				if(TEAM_MIN_MEMBER >= pActTeam->GetMemberCnt()) // 2¸íÁß ÇÑ¸íÀÌ Å»ÅðÇÏ¿© ÆÀÀ» ÇØÃ¼ÇØ¾ßÇÏ´Â °æ¿ì
				{
					// ÆÀÇØÃ¼¸¦ À§ÇØ¼­ ÆÀ¿øµéÀÇ PCÁ¤º¸Áß TeamID ÃÊ±âÈ­
					for(int i=0; i<pActTeam->GetMemberCnt(); i++)
					{
						// Ã¤³ÎÀÌ ´Ù¸£¸é ÆÐ½º(ÆÀ¿ùµåÈ­)
						if(g_ServerID != pActTeam->GetMember(i)->wServerID) continue;
						CPC* pPC = GetPCMgr()->Find(pActTeam->GetMember(i)->uiInstanceID);
						CLTAutoPtr<CPC> apPC(pPC);
						if(pPC)
						{
							pPC->SetTeamID(0);
							CPCMain::RemoveAuraChildEffect(pPC);
						}
					}

					// ÆÀ°ü¸®ÀÚ¿¡¼­ ÆÀ»èÁ¦
					if(!GetTeamMgr()->Delete(pActTeam->GetID()))
					{
						char szError[512] = {0,};
						sprintf(szError, "TEAM_MG_SECEDE() -- if(!GetTeamMgr()->Delete(pActTeam->GetID()))\n");
						SC_ERROR(szError);
						sprintf(szError, "    uiActTeamID = %u, iActCharID = %d \n", uiActTeamID, iActCharID);
						SC_ERROR(szError);
						return;
					}
					pActTeam = NULL;
					pActMember = NULL;	
				}
				else // ÆÀÀÌ À¯ÁöµÇ´Â °æ¿ì. Å»ÅðÀÚ »èÁ¦ÈÄ ÇöÀç Ã¤³Î¿¡ ÆÀ¿øÀÌ ¾øÀ¸¸é ÆÀÁ¤º¸ »èÁ¦
				{
					// Å»ÅðÀÚ°¡ ÀÖ´Â Ã¤³ÎÀÎ °æ¿ì´Â Å»ÅðÀÚÀÇ ÆÀ¾ÆÀÌµð ÃÊ±âÈ­
					if(g_ServerID == pActMember->wServerID)
					{
						CPC* pActPC = GetPCMgr()->Find(pActMember->uiInstanceID);
						CLTAutoPtr<CPC> apActPC(pActPC);
						if(pActPC)
						{
							pActPC->SetTeamID(0);
						}
					}

					if(!pActTeam->DeleteMember(iActCharID))
					{
						char szError[512] = {0,};
						sprintf(szError, "TEAM_MG_SECEDE() -- if(!pActTeam->DeleteMember())\n");
						SC_ERROR(szError);
						sprintf(szError, "    uiActTeamID = %u, iActCharID = %d \n", uiActTeamID, iActCharID);
						SC_ERROR(szError);
						return;
					}
					pActMember = NULL; // Å»ÅðÀÚÀÇ Á¤º¸°¡ ÆÀÁ¤º¸¿¡¼­ »èÁ¦µÇ¾úÀ¸¹Ç·Î »ç¿ë±ÝÁö½ÃÅµ´Ï´Ù.

					// Ã¤³Î¿¡ ÆÀ¿øÀÌ Á¸ÀçÇÏ´ÂÁö °Ë»ç
					if(0 == pActTeam->GetMemberCntInServer(g_ServerID))
					{
						// ÆÀ°ü¸®ÀÚ¿¡¼­ ÆÀ»èÁ¦
						if(!GetTeamMgr()->Delete(pActTeam->GetID()))
						{
							char szError[512] = {0,};
							sprintf(szError, "TEAM_MG_SECEDE() -- if(!GetTeamMgr()->Delete(pActTeam->GetID()))\n");
							SC_ERROR(szError);
							sprintf(szError, "    uiActTeamID = %u, iActCharID = %d \n", uiActTeamID, iActCharID);
							SC_ERROR(szError);
							return;
						}
						pActTeam = NULL;
					}
				}
			}
			break;

		// °­Åð
		//TEAM_MG_EXPEL,
		// UINT32					uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð
		// INT32					iRcvCharID;						// ´ë»óÀÚÄ³¸¯ÅÍDBÅ°
		case TEAM_MG_EXPEL:
			{
				UINT32					uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð
				INT32					iRcvCharID;						// ´ë»óÀÚÄ³¸¯ÅÍDBÅ°

				GETVALUE(uiActTeamID);
				GETVALUE(iRcvCharID);

				// ÆÀ¿øÀÌ Á¸ÀçÇÏ´Â ¸ðµç Ã¤³Î¿¡ 1¹ø¾¿ ¿É´Ï´Ù. Ã¤³Î¿¡ ¼ÓÇÑ ÆÀ¿øÀÌ ¾øÀ¸¸é ÆÀÁ¤º¸¸¦ »èÁ¦ÇÕ´Ï´Ù.

				// ÆÀ°Ë»ö
				CTeam* pActTeam = GetTeamMgr()->Find(uiActTeamID);
				if(!pActTeam)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(TEAM_MG_EXPEL) -- if(!pActTeam) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiActTeamID = %u, iRcvCharID = %d \n", uiActTeamID, iRcvCharID);
					SC_ERROR(szError);
					return;
				}
				
				// °­Åð´ë»óÀÚ¸â¹ö°Ë»ö
				TEAM_MEMBER_FORSERVER* pRcvMember = pActTeam->FindMember(iRcvCharID);
				if(!pRcvMember)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(TEAM_MG_EXPEL) -- if(!pRcvMember) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiActTeamID = %u, iRcvCharID = %d \n", uiActTeamID, iRcvCharID);
					SC_ERROR(szError);
					return;
				}

				// °­Åð´ë»óÀÚ°¡ ÀÖ´Â Ã¤³ÎÀÎ °æ¿ì ¿À¶óÁö¿ì±âÃ³¸®
				if(g_ServerID == pRcvMember->wServerID)
				{
					CPC* pRcvPC = GetPCMgr()->Find(pRcvMember->uiInstanceID);
					CLTAutoPtr<CPC> apRcvPC(pRcvPC);
					if(pRcvPC)
					{
						// ÆÄÆ¼Å»ÅðÀÌ¹Ç·Î ÆÄÆ¼¿À¶ó¸ðµÎÁö¿ì±â
						CPCMain::RemoveAuraChildEffect(pRcvPC);

						// Å»ÅðÀÚ°¡ ÁØ ¿À¶ó¸¦ ÆÀ¿øµé¿¡°Ô¼­ Á¦°Å
						SynchRegionSet RegionSet;
						CPCMain::GetAroundRegions(pRcvPC, RegionSet);
						CPCMain::RemoveAllAuraChildEffectInParty(pRcvPC, pActTeam, RegionSet);
					}
				}

				// ÆÀ¿øµé¿¡°Ô ÆÀÅ»Åð¸¦ ¹Ì¸® ¾Ë¸³´Ï´Ù.
				CPC* pSendPC = NULL;
				for(int i=0; i<pActTeam->GetMemberCnt(); i++)
				{
					// Ã¤³ÎÀÌ ´Ù¸£¸é ÆÐ½º(ÆÀ¿ùµåÈ­)
					if(g_ServerID != pActTeam->GetMember(i)->wServerID) continue;
					pSendPC = GetPCMgr()->Find(pActTeam->GetMember(i)->uiInstanceID);
					CLTAutoPtr<CPC> apSendPC(pSendPC);
					if(pSendPC)
					{
						CPCMain::SendPacket_TEAM_SC_EXPEL2(pSendPC, pRcvMember->iCharID);
					}
				}

				// ½ÇÁ¦Ã³¸®
				if(TEAM_MIN_MEMBER >= pActTeam->GetMemberCnt()) // 2¸íÁß ÇÑ¸íÀÌ Å»ÅðÇÏ¿© ÆÀÀ» ÇØÃ¼ÇØ¾ßÇÏ´Â °æ¿ì
				{
					// ÆÀÇØÃ¼¸¦ À§ÇØ¼­ ÆÀ¿øµéÀÇ PCÁ¤º¸Áß TeamID ÃÊ±âÈ­
					for(int i=0; i<pActTeam->GetMemberCnt(); i++)
					{
						// Ã¤³ÎÀÌ ´Ù¸£¸é ÆÐ½º(ÆÀ¿ùµåÈ­)
						if(g_ServerID != pActTeam->GetMember(i)->wServerID) continue;
						CPC* pPC = GetPCMgr()->Find(pActTeam->GetMember(i)->uiInstanceID);
						CLTAutoPtr<CPC> apPC(pPC);
						if(pPC)
						{
							pPC->SetTeamID(0);
							CPCMain::RemoveAuraChildEffect(pPC);
						}
					}

					// ÆÀ°ü¸®ÀÚ¿¡¼­ ÆÀ»èÁ¦
					if(!GetTeamMgr()->Delete(pActTeam->GetID()))
					{
						char szError[512] = {0,};
						sprintf(szError, "TEAM_MG_EXPEL() -- if(!GetTeamMgr()->Delete(pActTeam->GetID()))\n");
						SC_ERROR(szError);
						sprintf(szError, "    uiActTeamID = %u, iRcvCharID = %d \n", uiActTeamID, iRcvCharID);
						SC_ERROR(szError);
						return;
					}
					pActTeam = NULL;
					pRcvMember = NULL;	
				}
				else // ÆÀÀÌ À¯ÁöµÇ´Â °æ¿ì. °­ÅðÀÚ »èÁ¦ÈÄ ÇöÀç Ã¤³Î¿¡ ÆÀ¿øÀÌ ¾øÀ¸¸é ÆÀÁ¤º¸ »èÁ¦
				{
					// °­ÅðÀÚ°¡ ÀÖ´Â Ã¤³ÎÀÎ °æ¿ì´Â Å»ÅðÀÚÀÇ ÆÀ¾ÆÀÌµð ÃÊ±âÈ­
					if(g_ServerID == pRcvMember->wServerID)
					{
						CPC* pRcvPC = GetPCMgr()->Find(pRcvMember->uiInstanceID);
						CLTAutoPtr<CPC> apRcvPC(pRcvPC);
						if(pRcvPC)
						{
							pRcvPC->SetTeamID(0);
						}
					}

					if(!pActTeam->DeleteMember(iRcvCharID))
					{
						char szError[512] = {0,};
						sprintf(szError, "TEAM_MG_EXPEL() -- if(!pActTeam->DeleteMember())\n");
						SC_ERROR(szError);
						sprintf(szError, "    uiActTeamID = %u, iRcvCharID = %d \n", uiActTeamID, iRcvCharID);
						SC_ERROR(szError);
						return;
					}
					pRcvMember = NULL;

					// Ã¤³Î¿¡ ÆÀ¿øÀÌ Á¸ÀçÇÏ´ÂÁö °Ë»ç
					if(0 == pActTeam->GetMemberCntInServer(g_ServerID))
					{
						// ÆÀ°ü¸®ÀÚ¿¡¼­ ÆÀ»èÁ¦
						if(!GetTeamMgr()->Delete(pActTeam->GetID()))
						{
							char szError[512] = {0,};
							sprintf(szError, "TEAM_MG_EXPEL() -- if(!GetTeamMgr()->Delete(pActTeam->GetID()))\n");
							SC_ERROR(szError);
							sprintf(szError, "    uiActTeamID = %u, iRcvCharID = %d \n", uiActTeamID, iRcvCharID);
							SC_ERROR(szError);
							return;
						}
						pActTeam = NULL;
					}
				}
			}
			break;

		// ÆÀÀåº¯°æ
		//TEAM_MG_CHANGECAPTAIN,
		// UINT32					uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð
		// INT32					iRcvCharID;						// ´ë»óÀÚÄ³¸¯ÅÍDBÅ°
		case TEAM_MG_CHANGECAPTAIN:
			{
				UINT32					uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð
				INT32					iRcvCharID;						// ´ë»óÀÚÄ³¸¯ÅÍDBÅ°

				GETVALUE(uiActTeamID);
				GETVALUE(iRcvCharID);

				// ÆÀ¿øÀÌ Á¸ÀçÇÏ´Â ¸ðµç Ã¤³Î¿¡ 1¹ø¾¿ ¿É´Ï´Ù.

				// ÆÀ°Ë»ö
				CTeam* pActTeam = GetTeamMgr()->Find(uiActTeamID);
				if(!pActTeam)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(TEAM_MG_CHANGECAPTAIN) -- if(!pActTeam) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiActTeamID = %u, iRcvCharID = %d \n", uiActTeamID, iRcvCharID);
					SC_ERROR(szError);
					return;
				}
				
				// »õÆÀÀå¸â¹ö°Ë»ö
				TEAM_MEMBER_FORSERVER* pRcvMember = pActTeam->FindMember(iRcvCharID);
				if(!pRcvMember)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(TEAM_MG_CHANGECAPTAIN) -- if(!pRcvMember) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiActTeamID = %u, iRcvCharID = %d \n", uiActTeamID, iRcvCharID);
					SC_ERROR(szError);
					return;
				}

				// ÆÀÀåÀ§ÀÓ. ±ÇÇÑÀ» ¸ðµÎ ÃÊ±âÈ­ÇÏ°í »õÆÀÀåÀ» ¼³Á¤ÇÕ´Ï´Ù.
				if(!pActTeam->SetCaptain(iRcvCharID))
				{
					char szError[512] = {0,};
					sprintf(szError, "Proc_TEAM_CS_CHANGECAPTAIN() -- if(!pActTeam->SetCaptain())\n");
					SC_ERROR(szError);
					sprintf(szError, "    uiActTeamID = %u, iRcvCharID = %d \n", uiActTeamID, iRcvCharID);
					SC_ERROR(szError);
					return;
				}

				// ÆÀ¿øµé¿¡°Ô ¼Û½Å
				CPC* pSendPC = NULL;
				for(int i=0; i<pActTeam->GetMemberCnt(); i++)
				{
					// Ã¤³ÎÀÌ ´Ù¸£¸é ÆÐ½º(ÆÀ¿ùµåÈ­)
					if(g_ServerID != pActTeam->GetMember(i)->wServerID) continue;
					pSendPC = GetPCMgr()->Find(pActTeam->GetMember(i)->uiInstanceID);
					CLTAutoPtr<CPC> apSendPC(pSendPC);
					if(pSendPC)
					{
						CPCMain::SendPacket_TEAM_SC_CHANGECAPTAIN2(pSendPC, pRcvMember->iCharID);
					}
				}
			}
			break;

		// ·çÆÃ·êº¯°æ
		//TEAM_MG_CHANGELOOTINGRULE,
		// UINT32					uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð
		// UINT8					byLootingRule;					// »õ·çÆÃ·ê
		case TEAM_MG_CHANGELOOTINGRULE:
			{
				UINT32					uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð
				UINT8					byLootingRule;					// »õ·çÆÃ·ê

				GETVALUE(uiActTeamID);
				GETVALUE(byLootingRule);

				// ÆÀ¿øÀÌ Á¸ÀçÇÏ´Â ¸ðµç Ã¤³Î¿¡ 1¹ø¾¿ ¿É´Ï´Ù.

				// ÆÀ°Ë»ö
				CTeam* pActTeam = GetTeamMgr()->Find(uiActTeamID);
				if(!pActTeam)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(TEAM_MG_CHANGELOOTINGRULE) -- if(!pActTeam) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiActTeamID = %u, byLootingRule = %d \n", uiActTeamID, byLootingRule);
					SC_ERROR(szError);
					return;
				}

				// ·çÆÃ·ê º¯°æ
				pActTeam->SetLootingRule(byLootingRule);

				// ÆÀ¿øµé¿¡°Ô ¼Û½Å
				CPC* pSendPC = NULL;
				for(int i=0; i<pActTeam->GetMemberCnt(); i++)
				{
					// Ã¤³ÎÀÌ ´Ù¸£¸é ÆÐ½º(ÆÀ¿ùµåÈ­)
					if(g_ServerID != pActTeam->GetMember(i)->wServerID) continue;
					pSendPC = GetPCMgr()->Find(pActTeam->GetMember(i)->uiInstanceID);
					CLTAutoPtr<CPC> apSendPC(pSendPC);
					if(pSendPC)
					{
						CPCMain::SendPacket_TEAM_SC_CHANGELOOTINGRULE(pSendPC, byLootingRule);
					}
				}
			}
			break;

		// ÆÀ¿øÁ¤º¸°»½Å(ÆÀ¿øÁ¤º¸°»½ÅÀ» MS°¡ °¨ÁöÇÏ¿© º¸³¿) Ã¤³ÎÀÌµ¿, Æ÷Å»½Ã(·¹º§¾÷,Ä³½¬¼¥ÀÎ½Ã¿¡´Â Ã¤³Î³»¿¡¸¸ ¾Ë·ÁÁÜ)
		//TEAM_MG_UPDATEMEMBER,
		// UINT32					uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð
		// TEAM_MEMBER_FORSERVER	stMember;						// ¼­¹ö¿ëÆÀ¿øÁ¤º¸
		case TEAM_MG_UPDATEMEMBER:
			{
				UINT32					uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð
				TEAM_MEMBER_FORSERVER	stMember;						// ¼­¹ö¿ëÆÀ¿øÁ¤º¸

				GETVALUE(uiActTeamID);
				GETDATA(&stMember, sizeof(TEAM_MEMBER_FORSERVER));

				// ÆÀ¿øÀÌ Á¸ÀçÇÏ´Â ¸ðµç Ã¤³Î¿¡ 1¹ø¾¿ ¿É´Ï´Ù.

				// ÆÀ°Ë»ö
				CTeam* pActTeam = GetTeamMgr()->Find(uiActTeamID);
				if(!pActTeam)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(TEAM_MG_UPDATEMEMBER) -- if(!pActTeam) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiActTeamID = %u, ActMember = %s[%d] \n", uiActTeamID, stMember.szCharName, stMember.iCharID);
					SC_ERROR(szError);
					return;
				}

				// ¸â¹öÁ¤º¸ º¯°æ
				if(!pActTeam->SetMember(stMember.iCharID, &stMember))
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(TEAM_MG_UPDATEMEMBER) -- if(!pActTeam->SetMember()) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiActTeamID = %u, ActMember = %s[%d] \n", uiActTeamID, stMember.szCharName, stMember.iCharID);
					SC_ERROR(szError);
					return;
				}
				
				// ¸â¹ö °Ë»ö
				TEAM_MEMBER_FORSERVER* pMember = pActTeam->FindMember(stMember.iCharID);
				if(!pMember)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(TEAM_MG_UPDATEMEMBER) -- if(!pMember) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiActTeamID = %u, ActMember = %s[%d] \n", uiActTeamID, stMember.szCharName, stMember.iCharID);
					SC_ERROR(szError);
					return;
				}

				// ÆÀ¿øÁ¤º¸ ¸¸µé±â
				TEAM_MEMBER stTeam_Member;
				memset(&stTeam_Member, 0, sizeof(TEAM_MEMBER));
				if(!CPCMain::MakeTeamMemberInfo(pMember, &stTeam_Member))
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(TEAM_MG_UPDATEMEMBER) -- if(!MakeTeamMemberInfo())\n");
					SC_ERROR(szError);
					sprintf(szError, "    uiActTeamID = %u, ActMember = %s[%d] \n", uiActTeamID, stMember.szCharName, stMember.iCharID);
					SC_ERROR(szError);
					return;
				}

				// ÆÀ¿øµé¿¡°Ô ¼Û½Å
				CPC* pSendPC = NULL;
				for(int i=0; i<pActTeam->GetMemberCnt(); i++)
				{
					// Ã¤³ÎÀÌ ´Ù¸£¸é ÆÐ½º(ÆÀ¿ùµåÈ­)
					if(g_ServerID != pActTeam->GetMember(i)->wServerID) continue;
					pSendPC = GetPCMgr()->Find(pActTeam->GetMember(i)->uiInstanceID);
					CLTAutoPtr<CPC> apSendPC(pSendPC);
					if(pSendPC)
					{
						CPCMain::SendPacket_TEAM_SC_UPDATEMEMBER(pSendPC, &stTeam_Member);
					}
				}
			}
			break;

		// MS¿¡¼­ Ä³¸¯ÅÍ°ü·ÃÁ¤º¸µéÀÇ ³¡À» ¾Ë¸³´Ï´Ù.
		//WORLD_MG_ENTER,
		//INSTANCE_ID			ActPCIID;		// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
		//int					iResult;		// 0:¼º°ø, -1:½ÇÆÐ
		case WORLD_MG_ENTER:
			{
				RESULTCODE	resultCode = LT_ERROR_FAILED;
				INSTANCE_ID				ActPCIID;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
				int						iResult;						// 0:¼º°ø, -1:½ÇÆÐ

				GETVALUE(ActPCIID);
				GETVALUE(iResult);

				// PCÀÇ Á¤º¸¸¦ °¡Á®¿É´Ï´Ù.
				CPC* pPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apPC(pPC);
				if(pPC)
				{
					// DOING_LOGIN»óÅÂ¿¡¼­¸¸ MSÁ¤º¸¸¦ ¼³Á¤ÇÕ´Ï´Ù.
					if(DOING_LOGIN != pPC->GetDoing()) return;
		
					// ÀåÂøµÈ Å¸ÀÌÆ²ÀÇ È¿°ú¸¦ Àû¿ëÇÕ´Ï´Ù.
					CPCMain::SetEffectByTitleForLogin(pPC);

#ifdef __ADD_GUILD_RANKUP		
					// °¡ÀÔÇÑ ±æµåÀÇ ·©Å©¿¡ ÀÇÇÑ È¿°ú¸¦ Àû¿ëÇÕ´Ï´Ù.
					CPCMain::SetStatusByGuild(pPC);
#endif

					// ·Îµù ½ºÅÈ ÃÖÁ¾ Àû¿ë
					int Error = pPC->LoadComplete();
					if(0 != iResult) Error = ErrMS;
					if(ErrNoError == Error) 
					{
						//// for test
						//static int s_iGetDBCnt = 0;
						//if(pPC->GetSocketContext())
						//{
						//	DebugPrint("PC GetDB Cnt = %d, uiSessionID = %d, Socket = %d, CharName = %s[%d]\n", ++s_iGetDBCnt, pPC->GetSocketContext()->uiSessionID, pPC->GetSocketContext()->socket, pPC->GetName(), pPC->GetCharID());
						//}
						//else
						//{
						//	DebugPrint("PC GetDB Cnt = %d, pPC->GetSocketContext() == NULL -- CharName = %s[%d]\n", ++s_iGetDBCnt, pPC->GetName(), pPC->GetCharID());
						//}
						//// --------------- end
				
						// CHAR_SC_SELECT
						resultCode = LT_NO_ERROR;

						LT_POSITION		posInfo = {0,};
						STATUS_INFO		statInfo = {0,};
						CHARACTER_INFO2 charInfo2={0,};
						MAP_INFO		mapInfo = {0,};
						
						pPC->GetCharInfo2(&charInfo2);
						pPC->GetCharStatInfo(&statInfo);
						pPC->GetPosInfo(&posInfo);
						mapInfo.uiStageID = (UINT16)pPC->GetStageID();
						mapInfo.uiMapGroupID = (UINT16)pPC->GetMapGroupID();
						mapInfo.uiMapID = 0;

						CPacketComposer packet(CHAR_SC_SELECT);
						packet.PushBack(resultCode);
						packet.PushBack(&charInfo2,sizeof(charInfo2));
						packet.PushBack(&posInfo,sizeof(posInfo));
						packet.PushBack(&statInfo,sizeof(statInfo));
						packet.PushBack(&mapInfo,sizeof(mapInfo));
						packet.PushBack(pPC->GetItemMixInfo(), sizeof(ITEMMIX_INFO));
						packet.PushBack(&pPC->GetPVPStat(), sizeof(PVP_STATUS));

#ifdef __ADD_UI_CASH
						packet.PushBack(&pPC->GetCashInfo(), sizeof(CHARACTER_CASH_INFO)); // mijin 20080306 Ä³½Ã Ãß°¡
#endif
						SENDPACKET2(pPC,packet);

						CPCMain::LoadChar(pPC);


						// ÀÚ½ÅÀÇ Container Á¤º¸
						CPCMain::SendExtendedContainer(pPC);

						// ÀÚ½ÅÀÇ Effect Á¤º¸ ¼Û½Å
						CPCMain::SendEffectList(pPC);

						// ÀÚ½ÅÀÇ Item Á¤º¸ ¼Û½Å
						CPCMain::SendItemInfo(pPC);
#ifdef _USE_COOLTIME_SAVE
						// ÀÚ½ÅÀÇ CoolTime Á¤º¸
						CPCMain::SendPacket_COOLTIME_SC_INFO(pPC);
#endif
						//	·¢ËÍÍæ¼ÒGM×´Ì¬£¬2008£­8£­20 ÎÂÊ¤Ãû
						CPCMain::SendGMStatus(pPC);

						// Skill Á¤º¸ ¼Û½Å
						CPCMain::SendSkillInfo(pPC);

						// QuickSlot
						CPCMain::SendQuickSlotInfo(pPC);

						// TITLE_SC_LIST
						CPCMain::SendPacket_TITLE_SC_LIST(pPC);

						///´¦ÀíÃ¿ÈÕÈÎÎñ,add by chenhao 08.10.29
#if 0
						time_t tNow = time(NULL);
						struct tm t1 = *localtime(&tNow);
						struct tm t2 = *localtime(&(pPC->GetExtendData()->tLastLogin));

						if (t1.tm_yday != t2.tm_yday)
						{
							CPCMain::ClearEveryDayQuest(pPC, 8100);
							pPC->GetExtendData()->tLastLogin = tNow;
						}
#endif

						// QUEST_SC_LIST
						CPCMain::SendPacket_QUEST_SC_LIST(pPC);

						// MISSION_SC_LIST
						CPCMain::SendPacket_MISSION_SC_LIST(pPC);

						// WAYPOINT_SC_LIST
						CPCMain::SendPacket_WAYPOINT_SC_LIST(pPC);
#ifdef __ADD_GUILD
						// GUILD_SC_PCGUILD
						CPCMain::SendPacket_GUILD_SC_PCGUILD(pPC);
#endif
#ifdef __ADD_WORLDTEAM
						// MS¿¡¼­ ¾ò¾î¿Â ÆÀÁ¤º¸¼Û½Å
						CPCMain::SendPacket_TEAM_SC_INFO(pPC);
#endif
#ifdef __EVENT_CORE
						// EVENTMISSION_SC_LIST
						CPCMain::SendPacket_EVENTMISSION_SC_LIST(pPC);
#endif
#ifdef __USE_FIELD_CASH
						// ·Îµù¶§´Â ¹öÀüÃ¼Å©ÇØ¼­ ´Ù¸¦¶§ º¸³»ÁÖ°í, ÁøÀÔ½Ã¿¡´Â Å¬¶óÀÌ¾ðÆ®°¡ "CASH_SHOP_HOT.LDT"¸¦ ÀÐÁö¾Ê±â¶§¹®¿¡ 
						// ¼­¹ö¿¡¼­ µ¥ÀÌÅÍ¸¦ ÀÐ¾î¼­ º¸³½´Ù
						CPCMain::SendPacket_CASHSHOP_SC_HOT_INFO(pPC, 0);
#endif

#ifdef _ADD_WEDDING
						CPCMain::SendPacket_WEDDING_SC_INFO(pPC);
#endif
						// LT_NO_ERROR
						packet.Init(WORLD_SC_ENTER);
						packet.PushBack(resultCode);
						SENDPACKET2(pPC,packet);

						// MServerÀÇ À¯ÀúÁ¤º¸¸¦ ¾÷µ¥ÀÌÆ®ÇÕ´Ï´Ù.
						pPC->GetUser()->uiCharID = pPC->GetCharID();
						_tcsncpy(pPC->GetUser()->szID, pPC->GetLoginID(),MAX_LEN_ID);
						_tcsncpy(pPC->GetUser()->szCharName, pPC->GetName(),MAX_LEN_NAME);
						pPC->GetUser()->uiPCInstanceID = pPC->GetID(); // 2007.06.21 dhpark MS¿¡¼­ Æ¯Á¤PC¿¡ ´ëÇÑ ¾×¼ÇÀ» È¿À²ÀûÀ¸·Î ÇÏ±âÀ§ÇØ¼­ PCÀÇ ÀÎ½ºÅÏ½º¾ÆÀÌµð¸¦ Ãß°¡ÇÕ´Ï´Ù.
						pPC->GetUser()->byPCClass = (UINT8)pPC->GetClass();
						pPC->GetUser()->uiIndunID = pPC->GetIndunID();	// (2008-06-02) - hoony

						// Ä³¸¯ÅÍÀÇ °»½ÅÁ¤º¸¸¦ Àç¼³Á¤ÇÕ´Ï´Ù.
						pPC->UpdateUserInfo();

						packet.Init(USER_GM_UPDATE_WORLDENTER);
						packet << pPC->GetUserID();
						packet.PushBack(pPC->GetUser(), sizeof(ONLINE_USER_INFO));
						pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());

#ifdef __ADD_CHATROOM		// 2008.04.15 Hoony		(´ëÈ­¹æ ¼­¹ö¿¡ Ä³¸¯ÅÍ µî·Ï)
						CPCMain::SendPacket_CHATROOM_SD_GET_PCSTYLE(pPC);		// ½ºÅ¸ÀÏ Á¤º¸ DB ·Îµå ÈÄ DBThread ¿¡¼­ Àü¼Û.

						if(PEERTYPE_SERVER_IDS == g_iServerType) // ÀÎ´ø¼­¹öÀÎ °æ¿ì
						{
							// ÀÎ´ø¾ÆÀÌµð °Ë»ç
							CIndun* pIndun = GetIndunMgr()->Find(pPC->GetIndunID());
							if(pIndun && INDUN_TYPE_CHATROOM == pIndun->GetType())
							{
								CChatRoomIndun *pChatRoomIndun = NULL;
#ifdef __TEST_CASTING
								pChatRoomIndun = dynamic_cast<CChatRoomIndun*>(pIndun);
#else
								pChatRoomIndun = static_cast<CChatRoomIndun*>(pIndun);
#endif
								assert(pChatRoomIndun);
								
								pChatRoomIndun->AddRoomMember(pPC->GetCharID(), pPC->GetClass(), pPC->GetName());
								ROOM_MEMBER TempRoomMember;
////#ifdef __ADD_CHATROOM_TEST
//								static int i = 60001;
//								while(pChatRoomIndun->GetChatRoomInfo()->iCurrentNum + pIndun->GetReserveMemberCnt() < pChatRoomIndun->GetChatRoomInfo()->iLimitNum)
//								{
//									TCHAR Temp[LEN_NAME+1];
//									wsprintf(Temp, "Bot_%u", i);
//									pChatRoomIndun->AddRoomMember(i, static_cast<CLASS_TYPE>(i % 5 + 1), Temp);
//									TempRoomMember.eClassType = static_cast<CLASS_TYPE>(i % 5 + 1);
//									TempRoomMember.uiCharID = i;
//									_tcscpy(TempRoomMember.szCharName, Temp);
//									CPCMain::SendPacket_CHATROOM_SC_BROADCAST_UNITED_MESSAGE(pChatRoomIndun, (UINT8)CHATROOM_UNITED_MSG_JOIN, &TempRoomMember);
//									i++;
//								}
////#endif						
								TempRoomMember.eClassType = pPC->GetClass();
								TempRoomMember.uiCharID = pPC->GetCharID();
								_tcscpy(TempRoomMember.szCharName, pPC->GetName());
								CPCMain::SendPacket_CHATROOM_SC_BROADCAST_UNITED_MESSAGE(pChatRoomIndun, (UINT8)CHATROOM_UNITED_MSG_JOIN, &TempRoomMember);

								CHATROOM_INFO *pRoomInfo = pChatRoomIndun->GetChatRoomInfo();
								if(pRoomInfo)
								{
									pRoomInfo->iCurrentNum = pChatRoomIndun->GetMemberCount();
									// È¥ÀÚÀÖ´ø ¹æÀåÀÇ ÅðÀå½ÃÁ¡°ú ´Ù¸¥ Ä³¸¯ÅÍÀÇ ÀÔÀåÀÌ ·Îµù¿¡ ÀÇÇÏ¿©
									// ¹æÀå¾çµµ°¡ Á¦´ë·Î ÀÌ·ç¾îÁöÁö ¾Ê´Â ¹®Á¦ ¹ß»ýÀ¸·Î ÀÎÇÑ ÄÚµå Ãß°¡.
									if(1 == pChatRoomIndun->GetMemberCount() && !pChatRoomIndun->FindRoomMember(pRoomInfo->iMasterCharID)
										&& 0 == pIndun->FindReserveMember(pRoomInfo->iMasterCharID))
									{
										pRoomInfo->iMasterCharID = pPC->GetCharID();
										_tcscpy(pRoomInfo->szMasterName, pPC->GetName());

										TempRoomMember.eClassType = pPC->GetClass();
										TempRoomMember.uiCharID = pPC->GetCharID();
										_tcscpy(TempRoomMember.szCharName, pPC->GetName());

										CPCMain::SendPacket_CHATROOM_SC_BROADCAST_UNITED_MESSAGE(pChatRoomIndun, (UINT8)CHATROOM_UNITED_MSG_CHANGEMASTER, &TempRoomMember);
									}

									//if(pRoomInfo->iMasterCharID == pPC->GetCharID())
									if(0 >= pRoomInfo->uiRoomNo)
									{
										CPCMain::SendPacket_CHATROOM_GR_ROOMINFO_CHECK(pRoomInfo->uiID, pRoomInfo->uiRoomNo, pRoomInfo->iCategory);
									}
									else
									{
										if(0 < pRoomInfo->uiID && 0 < pRoomInfo->uiRoomNo && 0 < pRoomInfo->iMasterCharID)
										{
											// Âü¿©·Î ÀÎÇÑ ¹æÁ¤º¸ º¯°æ °øÁö
											CPCMain::SendPacket_CHATROOM_GR_ROOMINFO_UPDATE(pRoomInfo);
											CPCMain::SendPacket_CHATROOM_SC_MODIFY(pPC, 0, pRoomInfo);
										}
									}
								}

								CPCMain::SendPacket_CHATROOM_SC_MEMBERLIST(pPC, pChatRoomIndun);
								/*STL_RoomMemberList *pRoomMemberList;
								pRoomMemberList = pChatRoomIndun->GetSTLRoomMember();
								CPacketComposer packet(CHATROOM_SC_MEMBERLIST);
								if(pRoomMemberList)
								{
									packet << (UINT32)pRoomMemberList->size();
									for(STL_RoomMemberList_i it = pRoomMemberList->begin(); it != pRoomMemberList->end(); ++it)
									{
										ROOM_MEMBER* pRoomMember = (*it).second;
										if(pRoomMember)
											packet.PushBack(pRoomMember, sizeof(ROOM_MEMBER));
									}

									for(STL_RoomMemberList_i it = pRoomMemberList->begin(); it != pRoomMemberList->end(); ++it)
									{
										ROOM_MEMBER* pRoomMember = (*it).second;
										if(pRoomMember)
										{
											if(pRoomMember->uiCharID == pPC->GetCharID())
												SENDPACKET2(pPC, packet);
											else
											{
												CPC *pTargetPC = GetPCMgr()->FindByCharID(pRoomMember->uiCharID);
												CLTAutoPtr <CPC> apTargetPC(pTargetPC);
												if(pTargetPC)
													SENDPACKET2(pTargetPC, packet);
											}
										}
									}
								}*/
							}
						}
#endif
						// ÔØÈëÍæ¼ÒµÄ×°±¸µÄ³èÎïÐÅÏ¢
						CPCMain::SendPacket_PET_SD_LoadActivePet(pPC);

						pPC->OnLogin();
					}
					else
					{
						// ·Îµù ¿¡·¯ ·Î±× ³²±â±â. 2005. 10. 22 ¼ÕÁ¤ÀÌ
						char szError[512] = {0,};
						sprintf(szError, 
							"Error[%d] : PC WORLD_DS_ENTER [%d, %d, %s, %d, %d, %I64d, %d, %d, %d, %d, %I64d, %d, %d] \n", 
							Error, 
							pPC->GetUserID(),
							pPC->GetCharID(), 
							pPC->GetName(),
							pPC->GetLevel(),
							pPC->GetGender(),
							pPC->GetMoney(),
							pPC->GetClass(),
							pPC->GetRevivalMap(),
							pPC->GetHP(),
							pPC->GetSP(),
							pPC->GetCurrExp(),
							pPC->GetSkillPoint(),
							pPC->GetMapGroupID()
						);

						SC_ERROR(szError);
						DebugPrint(szError);

						resultCode = LT_ERROR_FAILED;
						CPacketComposer packet(WORLD_SC_ENTER);
						packet.PushBack(resultCode);
						SENDPACKET2(pPC,packet);
					}
				}
			}
			break;

		// ÆÀÁ¤º¸¼Û½Å(Ã¤³ÎÀÌµ¿ÇÑ À¯Àú¿¡°Ô ÆÀÁ¤º¸ ¼Û½Å½Ã »ç¿ë)
		//WORLD_MG_ENTER_TEAM,
		// INSTANCE_ID				ActPCIID;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
		// UINT32					uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð
		// UINT8					byLootingRule;					// ·çÆÃ·ê(0:Â÷·Ê´ë·Î,1:·£´ý,2:ÀÚÀ¯)
		// int						iCnt;							// ÆÀ¿ø¼ö
		// TEAM_MEMBER_FORSERVER	stMember;						// ¼­¹ö¿ëÆÀ¿øÁ¤º¸
		// ...														// ÆÀ¿ø¼ö¸¸Å­
		case WORLD_MG_ENTER_TEAM:
			{
				INSTANCE_ID				ActPCIID;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
				UINT32					uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð
				UINT8					byLootingRule;					// ·çÆÃ·ê(0:Â÷·Ê´ë·Î,1:·£´ý,2:ÀÚÀ¯)
				int						iCnt;							// ÆÀ¿ø¼ö
				TEAM_MEMBER_FORSERVER	arrMember[TEAM_MAX_MEMBER];		// ¼­¹ö¿ëÆÀ¿øÁ¤º¸
				memset(arrMember, 0, sizeof(TEAM_MEMBER_FORSERVER)*TEAM_MAX_MEMBER);

				GETVALUE(ActPCIID);
				GETVALUE(uiActTeamID);
				GETVALUE(byLootingRule);
				GETVALUE(iCnt);
				for(int i=0; i<iCnt; i++)
				{
					GETDATA(&arrMember[i], sizeof(TEAM_MEMBER_FORSERVER));
				}

				// ¿äÃ»ÀÚÀÇ Á¤º¸¸¦ °¡Á®¿É´Ï´Ù.
				CPC* pActPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(WORLD_MG_ENTER_TEAM) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, uiActTeamID = %u \n", ActPCIID, uiActTeamID);
					SC_ERROR(szError);
					return;
				}

				// ÆÀÁ¤º¸¼³Á¤
				pActPC->SetTeamID(uiActTeamID);

				// ¿äÃ»ÀÚÀÇ ¿À¶óÀÌÆÑÆ® ¾ò±â
				EFFECT SelfAuraEff[MAX_CHAR_AURA_EFFECT] = {0,};
				int iSelfAuraCount = CPCMain::GetAllAuraEffect(pActPC, SelfAuraEff);
				CPCMain::GiveChildEffectByAllAura(pActPC, iSelfAuraCount, SelfAuraEff, pActPC);

				// ÆÀ°Ë»ö
				CTeam* pActTeam = GetTeamMgr()->Find(uiActTeamID);
				if(pActTeam) // ±âÁ¸Á¤º¸ °»½Å
				{
					// 2008.07.10 dhpark ÆÀ¿øÀÌ ¾ø´Â ¼­¹ö¿¡ ³²¾ÆÀÖ´Â Á¤º¸°¡ ÃÖ½ÅÁ¤º¸¿Í Æ²¸±°æ¿ì ÃÖ½ÅÁ¤º¸·Î °»½ÅÇÕ´Ï´Ù. ±âÁ¸¿¡´Â ÀÌÀüÁ¤º¸¸¦ À¯ÁöÇÏ´Â ¹ö±×°¡ ÀÖ¾úÀ½.
					if(pActTeam->CheckValid(iCnt, byLootingRule, arrMember))
					{
						for(int i=0; i<iCnt; i++)
						{
							if(!pActTeam->SetMember(arrMember[i].iCharID, &arrMember[i]))
							{
								// Warning!!!
								char szError[512] = {0,};
								sprintf(szError, "DispatchPacketChunk(WORLD_MG_ENTER_TEAM) -- if(!pActTeam->SetMember()) \n");
								SC_ERROR(szError);
								sprintf(szError, "    ActPCIID = %u, uiActTeamID = %u, iCnt = %d, iCharID = %d \n", ActPCIID, uiActTeamID, iCnt, arrMember[i].iCharID);
								SC_ERROR(szError);
							}
						}
					}
					else
					{
						pActTeam->SetTeam(iCnt, byLootingRule, arrMember);
					}
				}
				else // ÆÀÀÌ ¾øÀ¸¸é »õ·Î¿î Ã¤³ÎÀÌ´Ï ÆÀÁ¤º¸ »ý¼º
				{
					pActTeam = new CTeam;
					pActTeam->SetID(uiActTeamID); // ¾ÆÀÌµð¸¦ ¼³Á¤ÇØ¾ßÇÕ´Ï´Ù. ¾ÆÀÌµð´Â MS¿¡¼­ °ü¸®ÇÔ.
					pActTeam->SetLootingRule(byLootingRule);
					for(int i=0; i<iCnt; i++)
					{
						pActTeam->AddMember(&arrMember[i]);
					}
					// ÆÀ¸Å´ÏÀú¿¡ Ãß°¡
					if(!GetTeamMgr()->Add(pActTeam->GetID(), pActTeam))
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(WORLD_MG_ENTER_TEAM) -- if(!GetTeamMgr()->Add())\n");
						SC_ERROR(szError);
						sprintf(szError, "    ActPCIID = %u, uiActTeamID = %u \n", ActPCIID, uiActTeamID);
						SC_ERROR(szError);

						delete pActTeam;
					}
				}
			}
			break;

		// PVP µî·Ï °á°ú
		//PVP_MG_REGIST,
		// PVPWAIT			stActPVPWait;						// ¿äÃ»ÀÚÀÇ PVP´ë±âÀÚÁ¤º¸
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		case PVP_MG_REGIST:
			{
				PVPWAIT				stActPVPWait;						// ¿äÃ»ÀÚÀÇ PVP´ë±âÀÚÁ¤º¸
				GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
				memset(&stActPVPWait, 0, sizeof(PVPWAIT));

				GETDATA(&stActPVPWait, sizeof(PVPWAIT));
				GETVALUE(ErrorID);

				CPC* pActPC = GetPCMgr()->Find(stActPVPWait.PCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(PVP_MG_REGIST) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", stActPVPWait.PCIID, ErrorID);
					SC_ERROR(szError);
					return;
				}

				CPCMain::SendPacket_PVP_SC_REGIST(pActPC, ErrorID);
			}
			break;

		// PVP µî·Ï Ãë¼Ò °á°ú
		//PVP_MG_CANCEL,
		// PVPWAIT			stActPVPWait;						// ¿äÃ»ÀÚÀÇ PVP´ë±âÀÚÁ¤º¸
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		case PVP_MG_CANCEL:
			{
				PVPWAIT				stActPVPWait;						// ¿äÃ»ÀÚÀÇ PVP´ë±âÀÚÁ¤º¸
				GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
				memset(&stActPVPWait, 0, sizeof(PVPWAIT));

				GETDATA(&stActPVPWait, sizeof(PVPWAIT));
				GETVALUE(ErrorID);

				CPC* pActPC = GetPCMgr()->Find(stActPVPWait.PCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(PVP_MG_CANCEL) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", stActPVPWait.PCIID, ErrorID);
					SC_ERROR(szError);
					return;
				}

				CPCMain::SendPacket_PVP_SC_CANCEL(pActPC, ErrorID);
			}
			break;

		// PVP¼­¹ö¿¡ ÀÎ´ø »ý¼º / ´ë±âÀÚ ÀÔÀå ¿¹¾à(¸ÅÄªÀÌ µÇ¾î¼­ PVPÀÎ´øÀ» »ý¼º)
		//PVP_MG_RESERVE,
		// PVPIN			stPVPIn;							// PVPÀÔÀåÁ¤º¸
		// INT32			iMemberCnt;							// ´ë±âÀÚ ¼ö
		// PVPWAIT			stPVPWait;							// PVP´ë±âÀÚÁ¤º¸
		// ...
		// *** ÁÖÀÇ *** ±æµåÀüµîÀÌ µé¾î°¡¼­ ÃÖ´ëÀÎ¿øÀÌ Áõ°¡ÇÏ¸é PVP_MAX_ROOMUSERÀ» º¯°æÇØ¾ßÇÕ´Ï´Ù.
		case PVP_MG_RESERVE:
			{
				PVPIN				stPVPIn;							// PVPÀÔÀåÁ¤º¸
				INT32				iMemberCnt;							// ´ë±âÀÚ ¼ö
				PVPWAIT				arrActPVPWait[PVP_MAX_ROOMUSER];	// ¿äÃ»ÀÚÀÇ PVP´ë±âÀÚÁ¤º¸
				memset(&stPVPIn, 0, sizeof(PVPIN));
				memset(arrActPVPWait, 0, sizeof(PVPWAIT)*PVP_MAX_ROOMUSER);

				GETDATA(&stPVPIn, sizeof(PVPIN));
				GETVALUE(iMemberCnt);
				for(int i=0; i<iMemberCnt; i++)
				{
					GETDATA(&arrActPVPWait[i], sizeof(PVPWAIT));
				}

				GLOBAL_STRING_ID	ErrorID = 0;

				// ÀÎ¿ø¼ö°Ë»ç.
				UINT16 curUserCount = (UINT16)GetPCMgr()->GetCount();
				UINT16 maxUserCount = g_dwMaxClientCounts;
				if(maxUserCount <= curUserCount + iMemberCnt)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(PVP_MG_RESERVE) -- if(maxUserCount <= curUserCount + iMemberCnt) \n");
					SC_ERROR(szError);
					sprintf(szError, "    byPVPType = %d, uiPVPScale = %u, wServerID = %d, maxUserCount = %d, curUserCount = %d, iMembmerCnt = %d \n", stPVPIn.byType, stPVPIn.uiScale, stPVPIn.wServerID, maxUserCount, curUserCount, iMemberCnt);
					SC_ERROR(szError);

					// 51000020: ´õ ÀÌ»ó °ÝÅõÀåÀ» »ý¼º ÇÒ ¼ö ¾ø½À´Ï´Ù. Àá½Ã ÈÄ ´Ù½Ã ½ÃµµÇØ ÁÖ½Ã±â ¹Ù¶ø´Ï´Ù.
					ErrorID = 51000020;
					CPCMain::SendPacket_PVP_GM_RESERVE(&stPVPIn, iMemberCnt, arrActPVPWait, ErrorID);
					return;
				}

				// PVPIndun »ý¼º
				CPVPIndun* pPVPIndun = GetPVPIndunMgr()->Find(stPVPIn.uiID);
				if(pPVPIndun) // »õ·Î¸¸µé¾î¾ßÇÏ´Âµ¥ ÀÌ¹Ì ÀÎ´øÀÌ ÀÖ´Â °æ¿ì
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(PVP_MG_RESERVE) -- if(pPVPIndun) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u \n", stPVPIn.uiID, stPVPIn.wServerID, stPVPIn.uiLDTID);
					SC_ERROR(szError);

					ErrorID = DEFAULT_ERROR_ID;
					CPCMain::SendPacket_PVP_GM_RESERVE(&stPVPIn, iMemberCnt, arrActPVPWait, ErrorID);
					return;
				}

				// ÀÎ´ø »ý¼º
				pPVPIndun = CPCMain::CreatePVPIndun(&stPVPIn);
				if(!pPVPIndun) // ÀÎ´ø»ý¼º ½ÇÆÐ
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(PVP_MG_RESERVE) -- if(!pPVPIndun) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u \n", stPVPIn.uiID, stPVPIn.wServerID, stPVPIn.uiLDTID);
					SC_ERROR(szError);

					ErrorID = DEFAULT_ERROR_ID;
					CPCMain::SendPacket_PVP_GM_RESERVE(&stPVPIn, iMemberCnt, arrActPVPWait, ErrorID);
					return;
				}
				
				// ÀÎ´ø Ãß°¡
				if(!GetPVPIndunMgr()->Add(pPVPIndun->GetID(), pPVPIndun))
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(PVP_MG_RESERVE) -- if(!GetPVPIndunMgr()->Add()) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u \n", stPVPIn.uiID, stPVPIn.wServerID, stPVPIn.uiLDTID);
					SC_ERROR(szError);

					ErrorID = DEFAULT_ERROR_ID;
					CPCMain::SendPacket_PVP_GM_RESERVE(&stPVPIn, iMemberCnt, arrActPVPWait, ErrorID);
					return;
				}

				// SynchMap Ãß°¡
				if(!GetSynchManager()->AddIndun(pPVPIndun->GetStageID(), pPVPIndun->GetID()))
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(PVP_MG_RESERVE) -- if(!GetSynchManager()->AddPVPIndun()) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u, uiStageID = %u \n", stPVPIn.uiID, stPVPIn.wServerID, stPVPIn.uiLDTID, pPVPIndun->GetStageID());
					SC_ERROR(szError);

					ErrorID = DEFAULT_ERROR_ID;
					CPCMain::SendPacket_PVP_GM_RESERVE(&stPVPIn, iMemberCnt, arrActPVPWait, ErrorID);
					return;
				}
				
				// ¿¹¾àÀÚ Ãß°¡
				if(!pPVPIndun->AddReserveMember(iMemberCnt, arrActPVPWait))
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(PVP_MG_RESERVE) -- if(!pPVPIndun->AddReserveMember()) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u \n", stPVPIn.uiID, stPVPIn.wServerID, stPVPIn.uiLDTID);
					SC_ERROR(szError);

					ErrorID = DEFAULT_ERROR_ID;
					CPCMain::SendPacket_PVP_GM_RESERVE(&stPVPIn, iMemberCnt, arrActPVPWait, ErrorID);
					return;
				}
				
				// »óÅÂÁ¤º¸ Ãß°¡(·Îµù»óÅÂ/À§Ä¡Á¤º¸¼³Á¤)
				if(!pPVPIndun->AddStatus(iMemberCnt, arrActPVPWait))
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(PVP_MG_RESERVE) -- if(!pPVPIndun->AddReserveMember()) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u \n", stPVPIn.uiID, stPVPIn.wServerID, stPVPIn.uiLDTID);
					SC_ERROR(szError);

					ErrorID = DEFAULT_ERROR_ID;
					CPCMain::SendPacket_PVP_GM_RESERVE(&stPVPIn, iMemberCnt, arrActPVPWait, ErrorID);
					return;
				}

				// ÀÎ´ø¿¡ ¸÷/¸ÊÀÌº¥Æ®¸¦ ¹èÄ¡ÇÕ´Ï´Ù.
				GetMobManager2()->ArrangeMOB(pPVPIndun->GetID(), pPVPIndun->GetStageID());
				GetEventManager()->ArrangeMapEvents(pPVPIndun->GetID(), pPVPIndun->GetStageID());

				// ¼º°ø¼Û½Å
				ErrorID = 0;
				CPCMain::SendPacket_PVP_GM_RESERVE(&stPVPIn, iMemberCnt, arrActPVPWait, ErrorID);
			}
			break;

		// ¸ÅÄª¿Ï·á / PVP¹æ »ý¼ºÈÄ ´ë±âÀÚµé¿¡°Ô ÀÎ´ø ÀÔÀå ¿äÃ»
		//PVP_MG_IN,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		// PVPIN			stPVPIn;							// PVPÀÔÀåÁ¤º¸
		case PVP_MG_IN:
			{
				INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
				GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
				PVPIN				stPVPIn;							// PVPÀÔÀåÁ¤º¸
				memset(&stPVPIn, 0, sizeof(PVPIN));

				GETVALUE(ActPCIID);
				GETVALUE(ErrorID);
				if(0 == ErrorID)
				{
					GETDATA(&stPVPIn, sizeof(PVPIN));
				}

				CPC* pActPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(PVP_MG_IN) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
					SC_ERROR(szError);
					return;
				}

				CPCMain::SendPacket_PVP_SC_IN(pActPC, ErrorID, stPVPIn.uiID, stPVPIn.wServerID);
#ifdef __ADD_CHATROOM
				if(PEERTYPE_SERVER_GS == g_iServerType) // (ÇöÀç ´ëÈ­¹æÀÎ °æ¿ì Á¦¿Ü, ÀÎ´ø¿¡¼­ ÀÔÀåÇÏ´Â °æ¿ì Ã³¸®.)
				{
					// PC ÀÇ À§Ä¡ Á¤º¸ ¸Þ¸ð¸® ¶Ç´Â DB ÀúÀå ÈÄ.
					PCSTATUS_POS stPos;
					((CPC*)pActPC)->MakePos(&stPos);
					CPCMain::SendPacket_PCSTATUS_SD_PREVIOUS_POS((CPC*)pActPC, &stPos); // Send To DB
				}
#endif
			}
			break;
#ifdef __ADD_CHATROOM
			// ÀÎ´ø¼­¹ö¿¡ ÀÎ´ø ´ëÈ­¹æ »ý¼º(ÀÔÀåÀÚ¿¹¾àÆ÷ÇÔ) ¶Ç´Â ÀÔÀåÀÚ¿¹¾à
			// CHATROOM_MG_RESERVE,
			// UINT16			wActPCServerID;						// ¿äÃ»ÀÚÀÇ ¼­¹ö¾ÆÀÌµð
			// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
			// INDUNIN			stIndunIn;							// ÀÎ´øÀÔÀåÁ¤º¸
			// UINT8			byIsCreate;							// ÀÎ´ø»ý¼º¿©ºÎ
		case CHATROOM_MG_RESERVE:
			{
				UINT16				wActPCServerID = 0;					// ¿äÃ»ÀÚÀÇ ¼­¹ö¾ÆÀÌµð
				INSTANCE_ID			ActPCIID = 0;						// ¿äÃ»ÀÚÀÇ InstanceID
				INDUNIN				stIndunIn;							// ÀÎ´øÀÔÀåÁ¤º¸
				UINT8				byIsCreate = 0;						// ÀÎ´ø»ý¼º¿©ºÎ
				CHATROOM_INFO		stChatRoom_Info;

				UINT8	iAdvert = 0;
				TRASH_ITEM	stConsumeItem;
				UINT8	iAdvertLen = 0;
				TCHAR	szAdvert[MAX_CHATROOM_ADVERT_LEN+1] = {0, };

				GETVALUE(wActPCServerID);
				GETVALUE(ActPCIID);
				GETDATA(&stIndunIn, sizeof(INDUNIN));
				GETVALUE(byIsCreate);
				GETDATA(&stChatRoom_Info, sizeof(CHATROOM_INFO));
				GETVALUE(iAdvert);

				if(0 != iAdvert)
				{
					GETDATA(&stConsumeItem, sizeof(TRASH_ITEM));
					GETVALUE(iAdvertLen);
					if(iAdvertLen >= MAX_CHATROOM_ADVERT_LEN) iAdvertLen = MAX_CHATROOM_ADVERT_LEN;
					GETDATA(szAdvert, iAdvertLen);
				}

				// ÀÎ¿ø¼ö°Ë»ç
				UINT16 curUserCount = (UINT16)GetPCMgr()->GetCount();
				UINT16 maxUserCount = g_dwMaxClientCounts;	// 200 ¸í ¼­¹ö ÀÎ¿ø Á¦ÇÑ..
				if(maxUserCount <= curUserCount)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_RESERVE) -- if(maxUserCount <= curUserCount) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u, maxUserCount = %d, curUserCount = %d \n", stIndunIn.uiID, stIndunIn.wServerID, stIndunIn.uiLDTID, maxUserCount, curUserCount);
					SC_ERROR(szError);

					// 50000011 : ÀÎ´ø ¼­¹ö ÆøÁÖ·Î ÀÎÇÏ¿© ÁøÀÔÀÌ ºÒ°¡´É ÇÕ´Ï´Ù. Àá½Ã ÈÄ ´Ù½Ã ½ÃµµÇØ ÁÖ½Ã±â ¹Ù¶ø´Ï´Ù. 
					CPCMain::SendPacket_CHATROOM_GM_RESERVE(wActPCServerID, ActPCIID, byIsCreate, &stIndunIn, 50000011, &stChatRoom_Info);
					return;
				}

				if(0 == byIsCreate) // ±âÁ¸ ÀÎ´ø¿¡ ÀÔÀåÀÚ¸¸ ¿¹¾àÇÏ´Â °æ¿ì
				{
					CIndun* pIndun = GetIndunMgr()->Find(stIndunIn.uiID);
					if(!pIndun || INDUN_TYPE_CHATROOM != pIndun->GetType()) // ±âÁ¸ÀÎ´øÀ» ¸øÃ£Àº °æ¿ì
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_RESERVE) -- if(!pIndun) \n");
						SC_ERROR(szError);
						sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u \n", stIndunIn.uiID, stIndunIn.wServerID, stIndunIn.uiLDTID);
						SC_ERROR(szError);

						CPCMain::SendPacket_CHATROOM_GM_RESERVE(wActPCServerID, ActPCIID, byIsCreate, &stIndunIn, (GLOBAL_STRING_ID)5008106, &stChatRoom_Info);
						return;
					}

					// ÀÌ¹Ì ¿¹¾àÀÚ ¸í´Ü¿¡ ÀÖ´ÂÁö °Ë»ç
					if(0 != pIndun->FindReserveMember(stIndunIn.iCharID))
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_RESERVE) -- if(0 != pIndun->FindReserveMember()) \n");
						SC_ERROR(szError);
						sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u, iCharID = %d \n", stIndunIn.uiID, stIndunIn.wServerID, stIndunIn.uiLDTID, stIndunIn.iCharID);
						SC_ERROR(szError);

						CPCMain::SendPacket_CHATROOM_GM_RESERVE(wActPCServerID, ActPCIID, byIsCreate, &stIndunIn, DEFAULT_ERROR_ID, &stChatRoom_Info);
						return;
					}

					// ÀÌ¹Ì ¸â¹ö ¸í´Ü¿¡ ÀÖ´ÂÁö °Ë»ç
					if(0 != pIndun->FindMember(stIndunIn.iCharID))
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_RESERVE) -- if(0 != pIndun->FindMember()) \n");
						SC_ERROR(szError);
						sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u, iCharID = %d \n", stIndunIn.uiID, stIndunIn.wServerID, stIndunIn.uiLDTID, stIndunIn.iCharID);
						SC_ERROR(szError);

						CPCMain::SendPacket_CHATROOM_GM_RESERVE(wActPCServerID, ActPCIID, byIsCreate, &stIndunIn, DEFAULT_ERROR_ID, &stChatRoom_Info);
						return;
					}

					// °­ÅðÀÚ ¸í´Ü¿¡ ÀÖ°í °­Åð 2¹ø ´çÇß´ÂÁö °Ë»ç
					CChatRoomIndun *pChatRoomIndun = NULL;
#ifdef __TEST_CASTING
					pChatRoomIndun = dynamic_cast<CChatRoomIndun*>(pIndun);
#else
					pChatRoomIndun = static_cast<CChatRoomIndun*>(pIndun);
#endif
					BAN_MEMBER *pBanMember = pChatRoomIndun->FindBanMember(stIndunIn.iCharID);
					if(pBanMember && 2 <= pBanMember->uiCount)
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_RESERVE) -- if(2 == uiBanCount) \n");
						//SC_ERROR(szError);
						sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u, iCharID = %d \n", stIndunIn.uiID, stIndunIn.wServerID, stIndunIn.uiLDTID, stIndunIn.iCharID);
						//SC_ERROR(szError);

						// 5008118 : °­Á¦ ÅðÀå 2È¸ ÀÌ»óÀº °°Àº ¹æÀ» µé¾î°¥ ¼ö ¾ø½À´Ï´Ù.
						CPCMain::SendPacket_CHATROOM_GM_RESERVE(wActPCServerID, ActPCIID, byIsCreate, &stIndunIn, 5008118, &stChatRoom_Info);
						return;
					}

					CHATROOM_INFO *pCRInfo = pChatRoomIndun->GetChatRoomInfo();
					if(pCRInfo)
					{
						// ºñ¹Ð¹øÈ£ °Ë»ç..
						if(0 < _tcslen(pCRInfo->szPassword))
						{
							if(0 != _tcscmp(pCRInfo->szPassword, stChatRoom_Info.szPassword))
							{
								char szError[512] = {0,};
								sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_RESERVE) -- if(0 != _tcscmp(pCRInfo->szPassword, stChatRoom_Info.szPassword)) \n");
								SC_ERROR(szError);
								sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u, iCharID = %d \n", stIndunIn.uiID, stIndunIn.wServerID, stIndunIn.uiLDTID, stIndunIn.iCharID);
								SC_ERROR(szError);
								// Global String ID: 30002 - ºñ¹Ð¹øÈ£°¡ Æ²¸³´Ï´Ù.
								CPCMain::SendPacket_CHATROOM_GM_RESERVE(wActPCServerID, ActPCIID, byIsCreate, &stIndunIn, 30002, &stChatRoom_Info);
								return;
							}
						}
						
						if(pChatRoomIndun->GetMemberCount() + pIndun->GetReserveMemberCnt() >= pCRInfo->iLimitNum)
						{
							char szError[512] = {0,};
							sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_RESERVE) -- if(iCurrentNum > iLimitNum) \n");
							SC_ERROR(szError);
							sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u, iCharID = %d \n", stIndunIn.uiID, stIndunIn.wServerID, stIndunIn.uiLDTID, stIndunIn.iCharID);
							SC_ERROR(szError);
							// Global String ID: 5008105 - ´ëÈ­¹æÀÇ Çã¿ëÀÎ¿øÀÌ ¸ðµÎ Ã¡½À´Ï´Ù.
							CPCMain::SendPacket_CHATROOM_GM_RESERVE(wActPCServerID, ActPCIID, byIsCreate, &stIndunIn, 5008105, &stChatRoom_Info);
							return;
						}
						memcpy(&stChatRoom_Info, pCRInfo, sizeof(CHATROOM_INFO));
					}

					// ¿¹¾àÀÚ¿¡ Ãß°¡
					if(!pIndun->AddReserveMember(stIndunIn.iCharID))
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_RESERVE) -- if(!pIndun->AddReserveMember()) \n");
						SC_ERROR(szError);
						sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u, iCharID = %d \n", stIndunIn.uiID, stIndunIn.wServerID, stIndunIn.uiLDTID, stIndunIn.iCharID);
						SC_ERROR(szError);

						CPCMain::SendPacket_CHATROOM_GM_RESERVE(wActPCServerID, ActPCIID, byIsCreate, &stIndunIn, DEFAULT_ERROR_ID, &stChatRoom_Info);
						return;
					}
				}
				else  // ½Å±Ô ÀÎ´øÀ» ¸¸µé°í ÀÔÀåÀÚ¸¦ ¿¹¾àÇÏ´Â °æ¿ì
				{
					CIndun* pIndun = GetIndunMgr()->Find(stIndunIn.uiID);
					if(pIndun) // »õ·Î¸¸µé¾î¾ßÇÏ´Âµ¥ ÀÌ¹Ì ÀÎ´øÀÌ ÀÖ´Â °æ¿ì
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_RESERVE) -- if(pIndun) \n");
						SC_ERROR(szError);
						sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u \n", stIndunIn.uiID, stIndunIn.wServerID, stIndunIn.uiLDTID);
						SC_ERROR(szError);

						CPCMain::SendPacket_CHATROOM_GM_RESERVE(wActPCServerID, ActPCIID, byIsCreate, &stIndunIn, DEFAULT_ERROR_ID, &stChatRoom_Info);
						return;
					}

					// ÀÎ´ø »ý¼º
					pIndun = CPCMain::CreateChatRoom(&stIndunIn, &stChatRoom_Info);
					if(!pIndun) // ÀÎ´ø»ý¼º ½ÇÆÐ
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_RESERVE) -- if(!pIndun) \n");
						SC_ERROR(szError);
						sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u, iCharID = %d \n", stIndunIn.uiID, stIndunIn.wServerID, stIndunIn.uiLDTID, stIndunIn.iCharID);
						SC_ERROR(szError);

						CPCMain::SendPacket_CHATROOM_GM_RESERVE(wActPCServerID, ActPCIID, byIsCreate, &stIndunIn, DEFAULT_ERROR_ID, &stChatRoom_Info);
						return;
					}

					// 2008.07.17 dhpark ÀÎ´ø»ý¼º½Ã ·Î±×±â·Ï
					char szError[512] = {0,};
					sprintf(szError, "CHATROOM_MG_RESERVE -- Create ChatRoom \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiID = %u, uiLDTID = %u, wServerID = %d, byType = %d, StageID = %d, CharID = %d \n", pIndun->GetID(), pIndun->GetLDTID(), g_ServerID, pIndun->GetType(), pIndun->GetStageID(), pIndun->GetCharID());
					SC_ERROR(szError);

					// ÀÎ´ø Ãß°¡
					if(!GetIndunMgr()->Add(pIndun->GetID(), pIndun))
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_RESERVE) -- if(!GetIndunMgr()->Add()) \n");
						SC_ERROR(szError);
						sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u, iCharID = %d \n", stIndunIn.uiID, stIndunIn.wServerID, stIndunIn.uiLDTID, stIndunIn.iCharID);
						SC_ERROR(szError);

						CPCMain::SendPacket_CHATROOM_GM_RESERVE(wActPCServerID, ActPCIID, byIsCreate, &stIndunIn, DEFAULT_ERROR_ID, &stChatRoom_Info);
						return;
					}

					// SynchMap Ãß°¡
					if(!GetSynchManager()->AddIndun(pIndun->GetStageID(), pIndun->GetID()))
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_RESERVE) -- if(!GetSynchManager()->AddIndun()) \n");
						SC_ERROR(szError);
						sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u, iCharID = %d, uiStageID = %u \n", stIndunIn.uiID, stIndunIn.wServerID, stIndunIn.uiLDTID, stIndunIn.iCharID, pIndun->GetStageID());
						SC_ERROR(szError);

						CPCMain::SendPacket_CHATROOM_GM_RESERVE(wActPCServerID, ActPCIID, byIsCreate, &stIndunIn, DEFAULT_ERROR_ID, &stChatRoom_Info);
						return;
					}

					// ¿¹¾àÀÚ Ãß°¡
					if(!pIndun->AddReserveMember(stIndunIn.iCharID))
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_RESERVE) -- if(!pIndun->AddReserveMember()) \n");
						SC_ERROR(szError);
						sprintf(szError, "    uiID = %u, wServerID = %d, uiLDTID = %u, iCharID = %d \n", stIndunIn.uiID, stIndunIn.wServerID, stIndunIn.uiLDTID, stIndunIn.iCharID);
						SC_ERROR(szError);

						CPCMain::SendPacket_CHATROOM_GM_RESERVE(wActPCServerID, ActPCIID, byIsCreate, &stIndunIn, DEFAULT_ERROR_ID, &stChatRoom_Info);
						return;
					}

					CChatRoomIndun *pChatRoomIndun = NULL;
#ifdef __TEST_CASTING
					pChatRoomIndun = DYNAMIC_CAST(CChatRoomIndun*, pIndun);
#else
					pChatRoomIndun = static_cast<CChatRoomIndun*>(pIndun);
#endif
					CHATROOM_INFO *pCRInfo = NULL;
					if(pChatRoomIndun)
						pCRInfo = pChatRoomIndun->GetChatRoomInfo();
					if(pCRInfo)
					{
						stChatRoom_Info.iCurrentNum = 1;
						memcpy(pCRInfo, &stChatRoom_Info, sizeof(CHATROOM_INFO));
					}
				}

				if(0 != iAdvert)
					CPCMain::SendPacket_CHATROOM_GM_RESERVE(wActPCServerID, ActPCIID, byIsCreate, &stIndunIn, 0, &stChatRoom_Info, &stConsumeItem, iAdvertLen, szAdvert);
				else
					CPCMain::SendPacket_CHATROOM_GM_RESERVE(wActPCServerID, ActPCIID, byIsCreate, &stIndunIn, 0, &stChatRoom_Info);
			}
			break;
		// ÀÎ´ø ÀÔÀå ¿äÃ» °á°ú
		// CHATROOM_MG_CREATE,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		// INDUNIN			stIndunIn;							// ÀÎ´øÀÔÀåÁ¤º¸
		// CHATROOM_INFO	stChatRoomInfo;						// ´ëÈ­¹æ Á¤º¸
		case CHATROOM_MG_CREATE:
			{
				INSTANCE_ID			ActPCIID = 0;						// ¿äÃ»ÀÚÀÇ InstanceID
				GLOBAL_STRING_ID	ErrorID = 0;
				UINT8				byIsCreate = 0;
				INDUNIN				stIndunIn;							// ÀÎ´øÀÔÀåÁ¤º¸
				CHATROOM_INFO		stChatRoomInfo;

				UINT8	iAdvert = 0;
				TRASH_ITEM	stConsumeItem;
				UINT8	iAdvertLen = 0;
				TCHAR	szAdvert[MAX_CHATROOM_ADVERT_LEN+1] = {0, };

				GETVALUE(ActPCIID);
				GETVALUE(ErrorID);
				if(0 == ErrorID)
				{
					GETVALUE(byIsCreate);
					GETDATA(&stIndunIn, sizeof(INDUNIN));
					GETDATA(&stChatRoomInfo, sizeof(CHATROOM_INFO));
					GETVALUE(iAdvert);
					if(0 != iAdvert)
					{
						GETDATA(&stConsumeItem, sizeof(TRASH_ITEM));
						GETVALUE(iAdvertLen);
						if(iAdvertLen >= MAX_CHATROOM_ADVERT_LEN) iAdvertLen = MAX_CHATROOM_ADVERT_LEN;
						GETDATA(szAdvert, iAdvertLen);
					}
				}

				CPC* pActPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_CREATE) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
					SC_ERROR(szError);
					return;
				}

				if(0 == ErrorID)
				{
					if(0 != iAdvert)
						CPCMain::SendPacket_CHATROOM_GR_RESULT(pActPC, byIsCreate, &stIndunIn, &stChatRoomInfo, &stConsumeItem, iAdvertLen, szAdvert);
					else
						CPCMain::SendPacket_CHATROOM_GR_RESULT(pActPC, byIsCreate, &stIndunIn, &stChatRoomInfo);
				}
				else
					CPCMain::SendPacket_CHATROOM_SC_CREATE(pActPC, iAdvert, ErrorID);
			}
			break;

		case CHATROOM_MG_JOIN:
			{
				INSTANCE_ID			ActPCIID = 0;						// ¿äÃ»ÀÚÀÇ InstanceID
				GLOBAL_STRING_ID	ErrorID = 0;
				UINT8				byIsCreate = 0;
				INDUNIN				stIndunIn;							// ÀÎ´øÀÔÀåÁ¤º¸
				memset(&stIndunIn, 0, sizeof(INDUNIN));
				CHATROOM_INFO		stChatRoomInfo;
				memset(&stChatRoomInfo, 0, sizeof(CHATROOM_INFO));

				GETVALUE(ActPCIID);
				GETVALUE(ErrorID);
				if(0 == ErrorID)
				{
					GETVALUE(byIsCreate);
					GETDATA(&stIndunIn, sizeof(INDUNIN));
					GETDATA(&stChatRoomInfo, sizeof(CHATROOM_INFO));
				}
				else if(5008106 == ErrorID)
					GETDATA(&stChatRoomInfo, sizeof(CHATROOM_INFO));

				CPC* pActPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_JOIN) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
					SC_ERROR(szError);
					return;
				}

				if(0 == ErrorID)
					CPCMain::SendPacket_CHATROOM_GR_RESULT(pActPC, byIsCreate, &stIndunIn, &stChatRoomInfo);
				else
				{
					if(5008106 == ErrorID)		// ÀÌ¹Ì »ç¶óÁø ¹æÀÌ¹Ç·Î ¸ñ·Ï¿¡¼­µµ »èÁ¦½ÃÅ²´Ù.
					{
						CPCMain::SendPacket_CHATROOM_GR_DESTROY(stChatRoomInfo.uiID, stChatRoomInfo.iCategory);
					}
					CPCMain::SendPacket_CHATROOM_SC_JOIN(pActPC, ErrorID);
				}
			}
			break;
		case CHATROOM_MG_OTHERPC_INFO_REQ:
			{
				UINT16				wActPCWorldID;						// ¿äÃ»ÀÚÀÇ ¿ùµå¾ÆÀÌµð
				UINT16				wActPCServerID;						// ¿äÃ»ÀÚÀÇ ¼­¹ö¾ÆÀÌµð
				INSTANCE_ID			ActPCIID = 0;						// ¿äÃ»ÀÚÀÇ InstanceID
				TCHAR				szTargetName[LEN_NAME+1];			// ÃÊ´ë ´ë»óÀÇ ÀÌ¸§

				GETVALUE(wActPCWorldID);
				GETVALUE(wActPCServerID);
				GETVALUE(ActPCIID);
				GETDATA(&szTargetName, LEN_NAME+1);
				szTargetName[LEN_NAME] = '\0';

				CPC *pTargetPC = GetPCMgr()->Find(szTargetName);
				CLTAutoPtr<CPC> apTargetPC(pTargetPC);
				if(!pTargetPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_OTHERPC_INFO_REQ) -- if(!pTargetPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    szTargetName = %s \n", szTargetName);
					SC_ERROR(szError);
					CPCMain::SendPacket_CHATROOM_GM_OTHERPC_INFO_ANS(DEFAULT_ERROR_ID, ActPCIID, wActPCWorldID, wActPCServerID);
					return;
				}

				// ½ºÅ¸ÀÏ ºñ°ø°³ ¶Ç´Â ¿î¿µÀÚ Ä³¸¯ÅÍ
				if(!pTargetPC->ActionRestrict_IsAllowed(SSO_REQ_CHATROOM_STYLE_SECRET) || pTargetPC->CheckPermission(CHEAT_CS_COMMAND))
				{
					// ½ºÅ¸ÀÏ ºñ°ø°³
					CPCMain::SendPacket_CHATROOM_GM_OTHERPC_INFO_ANS(DEFAULT_ERROR_ID, ActPCIID, wActPCWorldID, wActPCServerID);
					return;
				}

				CPCMain::SendPacket_CHATROOM_GM_OTHERPC_INFO_ANS(0, ActPCIID, wActPCWorldID, wActPCServerID, pTargetPC);
			}
			break;
		case CHATROOM_MG_OTHERPC_INFO_ANS:
			{
				INSTANCE_ID			ActPCIID = 0;						// ¿äÃ»ÀÚÀÇ InstanceID
				GLOBAL_STRING_ID	ErrorID = 0;
				GU_ID				TargetID;
				CHARACTER_INFO2		charInfo2 = {0, };
				UINT16				iTotalSize;
				FIGURE_ITEM			stFigureItemList[MAX_FIGURE_SIZE + MAX_EQUIP_SIZE + MAX_FASHION_SIZE + MAX_PET_SIZE + MAX_EFFECT_SIZE];
				/*UINT16				iTotalResult;
				EFFECT_DATA			stEffectData = {0, };*/
				PCSTATUS_STYLE		stStyle = {0, };

				GETVALUE(ActPCIID);
				GETVALUE(ErrorID);
				if(0 == ErrorID)
				{
					GETVALUE(TargetID);
					GETDATA(&charInfo2, sizeof(CHARACTER_INFO2));
					GETVALUE(iTotalSize);
					GETDATA(stFigureItemList,sizeof(FIGURE_ITEM)*iTotalSize);
					GETDATA(&stStyle, sizeof(PCSTATUS_STYLE));
				}

				CPC *pActPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_OTHERPC_INFO_ANS) -- if(!pActPC) \n");
					SC_ERROR(szError);
					return;					// Á¤º¸¸¦ °¡Á®¿ÔÀ¸³ª ¿äÃ»ÀÚ°¡ »ç¶óÁü.
				}

				CPacketComposer packet(CHATROOM_SC_OTHERPC_INFO);
				packet << pActPC->GetGUID();
				if(0 == ErrorID)
				{
					packet << ErrorID;
					//packet << TargetID;
					packet << (UINT8)0;								// 0: Á¤»ó, 1: ÀÚ½ÅÀÌ ½ºÅ¸ÀÏ ºñ°ø°³, 2: ´ë»óÀÌ ½ºÅ¸ÀÏ ºñ°ø°³
					packet.PushBack(&charInfo2, sizeof(CHARACTER_INFO2));
					packet << iTotalSize;
					iTotalSize = min(iTotalSize, MAX_FIGURE_SIZE + MAX_EQUIP_SIZE + MAX_FASHION_SIZE + MAX_PET_SIZE + MAX_EFFECT_SIZE);
					packet.PushBack(stFigureItemList, sizeof(FIGURE_ITEM)*iTotalSize);
					packet.PushBack(&stStyle, sizeof(PCSTATUS_STYLE));
				}
				else
				{
					packet << (GLOBAL_STRING_ID)0;
					packet << (UINT8)2;								// 0: Á¤»ó, 1: ÀÚ½ÅÀÌ ½ºÅ¸ÀÏ ºñ°ø°³, 2: ´ë»óÀÌ ½ºÅ¸ÀÏ ºñ°ø°³
				}
				SENDPACKET2(pActPC, packet);
			}
			break;
		case CHATROOM_MG_INVITE_REQ:
			{
				UINT16				wActPCWorldID;						// ¿äÃ»ÀÚÀÇ ¿ùµå¾ÆÀÌµð
				UINT16				wActPCServerID;						// ¿äÃ»ÀÚÀÇ ¼­¹ö¾ÆÀÌµð
				INSTANCE_ID			ActPCIID = 0;						// ¿äÃ»ÀÚÀÇ InstanceID
				TCHAR				szActorName[LEN_NAME+1];			// ÃÊ´ë ¿äÃ»ÀÚÀÇ ÀÌ¸§
				TCHAR				szTargetName[LEN_NAME+1];			// ÃÊ´ë ´ë»óÀÇ ÀÌ¸§
				CHATROOM_INFO		stChatRoomInfo = {0, };

				/*UINT32 uiRoomID, uiRoomNo;
				UINT8 iInRoom, iPassword;
				TCHAR szPassword[MAX_CHATROOM_PASSWORD_LEN+1];*/

				GETVALUE(wActPCWorldID);
				GETVALUE(wActPCServerID);
				GETVALUE(ActPCIID);
				GETDATA(&szActorName, LEN_NAME+1);
				szActorName[LEN_NAME] = '\0';
				GETDATA(&szTargetName, LEN_NAME+1);
				szTargetName[LEN_NAME] = '\0';
				/*GETVALUE(iInRoom);
				if(1 == iInRoom)
				{
					GETVALUE(uiRoomID);
					GETVALUE(uiRoomNo);
					GETVALUE(iPassword);
					if(1 == iPassword)
					{
						GETDATA(&szPassword, MAX_CHATROOM_PASSWORD_LEN);
					}
				}*/
				GETDATA(&stChatRoomInfo, sizeof(CHATROOM_INFO));

				GLOBAL_STRING_ID	ErrorID = 0;
				CPC *pTargetPC = GetPCMgr()->Find(szTargetName);
				CLTAutoPtr<CPC> apTargetPC(pTargetPC);
				if(!pTargetPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_INVITE_REQ) -- if(!pTargetPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    szTargetName = %s \n", szTargetName);
					SC_ERROR(szError);
					CPCMain::SendPacket_CHATROOM_GM_INVITE_ANS(ActPCIID, wActPCWorldID, wActPCServerID, 5008110, szTargetName, 0, szActorName, &stChatRoomInfo);
					return;
				}

				// ´ëÈ­ ÃÊ´ë °ÅºÎ ¶Ç´Â ¿î¿µÀÚ Ä³¸¯ÅÍ
				if(!pTargetPC->ActionRestrict_IsAllowed(SSO_REQ_CHATROOM_INVITE_DENIAL) || pTargetPC->CheckPermission(CHEAT_CS_COMMAND))
				{
					// Global String ID: 5008111 - [%s]Àº(´Â) ´ëÈ­½ÅÃ» °ÅºÎ »óÅÂÀÔ´Ï´Ù.
					ErrorID = 5008111;
					CPCMain::SendPacket_CHATROOM_GM_INVITE_ANS(ActPCIID, wActPCWorldID, wActPCServerID, 5008111, szTargetName, 0, szActorName, &stChatRoomInfo);
					return;
				}

				// ´ëÈ­¹æ Âü¿©Áß..
				if(PEERTYPE_SERVER_IDS == g_iServerType)
				{
					CIndun* pIndun = GetIndunMgr()->Find(pTargetPC->GetIndunID());
					if(pIndun && INDUN_TYPE_CHATROOM == pIndun->GetType()) // ±âÁ¸ ´ëÈ­¹æ¿¡ Âü¿©ÇÑ °æ¿ì
					{
						// Global String ID: 5008107 - [%s]Àº(´Â) ´ëÈ­¹æ Âü¿©ÁßÀÔ´Ï´Ù.
						ErrorID = 5008107;
						CPCMain::SendPacket_CHATROOM_GM_INVITE_ANS(ActPCIID, wActPCWorldID, wActPCServerID, ErrorID, szTargetName, 0, szActorName, &stChatRoomInfo);
						return;
					}
				}

				// »óÅÂ °Ë»ç(Act)
				if(!pTargetPC->CheckDoing(DOING_PLAY))
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_INVITE_REQ) -- if(!pTargetPC->CheckDoing(DOING_PLAY))\n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pTargetPC->GetName(), pTargetPC->GetCharID(), pTargetPC->GetDoing());
					SC_ERROR(szError);
					CPCMain::SendPacket_CHATROOM_GM_INVITE_ANS(ActPCIID, wActPCWorldID, wActPCServerID, 5008109, szTargetName, 0, szActorName, &stChatRoomInfo);
					return;
				}

				// ºí·ÏÁßÀÎÁö °Ë»ç
				if(pTargetPC->IsBlock())
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_INVITE_REQ) -- if(pTargetPC->IsBlock())\n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pTargetPC->GetName(), pTargetPC->GetCharID(), pTargetPC->IsBlock());
					SC_ERROR(szError);
					CPCMain::SendPacket_CHATROOM_GM_INVITE_ANS(ActPCIID, wActPCWorldID, wActPCServerID, 5008109, szTargetName, 0, szActorName, &stChatRoomInfo);
					return;
				}

				// Á×¾ú´ÂÁö °Ë»ç
				if(pTargetPC->IsDead())
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_INVITE_REQ) -- if(pTargetPC->IsDead())\n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d]\n", pTargetPC->GetName(), pTargetPC->GetCharID());
					SC_ERROR(szError);
					CPCMain::SendPacket_CHATROOM_GM_INVITE_ANS(ActPCIID, wActPCWorldID, wActPCServerID, 5008109, szTargetName, 0, szActorName, &stChatRoomInfo);
					return;
				}

				// ÀüÅõÁßÀÎÁö °Ë»ç(ÀüÅõÁß¿¡´Â ÀÎ´øÀÔÀåºÒ°¡)
				if(pTargetPC->IsSetCounter(MASK(BATTLE))) 
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_INVITE_REQ) -- if(pTargetPC->IsSetCounter(MASK(BATTLE))) \n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d]\n", pTargetPC->GetName(), pTargetPC->GetCharID());
					SC_ERROR(szError);
					CPCMain::SendPacket_CHATROOM_GM_INVITE_ANS(ActPCIID, wActPCWorldID, wActPCServerID, 5008109, szTargetName, 0, szActorName, &stChatRoomInfo);
					return;
				}

				pTargetPC->SetDoing(DOING_RCVINVITE_CHATROOM);
				CPCMain::SendPacket_CHATROOM_SC_INVITE_REQ(pTargetPC, ErrorID, szTargetName, szActorName, &stChatRoomInfo);
			}
			break;
		case CHATROOM_MG_INVITE_CHECK:
			{
				UINT16				wWorldID;						// ¿ùµå¾ÆÀÌµð
				UINT16				wServerID;						// ¼­¹ö¾ÆÀÌµð
				INSTANCE_ID			PCIID = 0;						// InstanceID
				TCHAR				szActorName[LEN_NAME+1];		// ÃÊ´ë ¿äÃ»ÀÚÀÇ ÀÌ¸§
				UINT32				uiTargetCharID = 0;
				TCHAR				szTargetName[LEN_NAME+1];		// ÃÊ´ë ´ë»óÀÇ ÀÌ¸§
				CHATROOM_INFO		stChatRoomInfo = {0, };
				UINT8 iAllowed;

				GETVALUE(wWorldID);
				GETVALUE(wServerID);
				GETVALUE(PCIID);
				//GETVALUE(uiTargetCharID);
				GETDATA(&szTargetName, LEN_NAME+1);
				szTargetName[LEN_NAME] = '\0';
				GETVALUE(iAllowed);
				GETDATA(&szActorName, LEN_NAME+1);
				szActorName[LEN_NAME] = '\0';
				GETDATA(&stChatRoomInfo, sizeof(CHATROOM_INFO));

				CPC *pActPC = GetPCMgr()->Find(szActorName);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_INVITE_CHECK) -- if(!pActPC) \n");
					SC_ERROR(szError);
					CPCMain::SendPacket_CHATROOM_GM_INVITE_CHECK(PCIID, wWorldID, wServerID, 5008116, /*uiTargetCharID, */szTargetName, szActorName, NULL);
					return;					// Á¤º¸¸¦ °¡Á®¿ÔÀ¸³ª ¿äÃ»ÀÚ°¡ »ç¶óÁü.
				}

				// »óÅÂ °Ë»ç(Act)
				if(!pActPC->CheckDoing(DOING_PLAY))
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_INVITE_CHECK) -- if(!pActPC->CheckDoing(DOING_PLAY)) \n");
					SC_ERROR(szError);
					CPCMain::SendPacket_CHATROOM_GM_INVITE_CHECK(PCIID, wWorldID, wServerID, 5008116, /*uiTargetCharID, */szTargetName, szActorName, NULL);
					return;
				}

				if(pActPC->IsDead())
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_INVITE_CHECK) -- if(pActPC->IsDead()) \n");
					SC_ERROR(szError);
					CPCMain::SendPacket_CHATROOM_GM_INVITE_CHECK(PCIID, wWorldID, wServerID, 5008116, /*uiTargetCharID, */szTargetName, szActorName, NULL);
					return;
				}

				UINT64 uiCurAction = pActPC->GetCurAction();
				if(uiCurAction != ACTION_STOP && uiCurAction != ACTION_SIT_STAND &&
					uiCurAction != ACTION_SIT_WAIT && uiCurAction != ACTION_SIT_DOWN &&
					uiCurAction != ACTION_RUN_STOP && uiCurAction != ACTION_RUN_RIGHT &&
					uiCurAction != ACTION_RUN_LEFT && uiCurAction != ACTION_MOVE_RIGHT &&
					uiCurAction != ACTION_MOVE_LEFT )
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_INVITE_CHECK) -- if(!(pActPC->GetCurAction()... \n");
					SC_ERROR(szError);
					CPCMain::SendPacket_CHATROOM_GM_INVITE_CHECK(PCIID, wWorldID, wServerID, 5008116, /*uiTargetCharID, */szTargetName, szActorName, NULL);
					return;
				}

				// ÀüÅõÁßÀÎÁö °Ë»ç(ÀüÅõÁß¿¡´Â ÀÎ´øÀÔÀåºÒ°¡)
				if(pActPC->IsSetCounter(MASK(BATTLE))) 
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_INVITE_CHECK) -- if(pActPC->IsSetCounter(MASK(BATTLE))) \n", pActPC->GetDoing);
					SC_ERROR(szError);
					CPCMain::SendPacket_CHATROOM_GM_INVITE_CHECK(PCIID, wWorldID, wServerID, 5008116, /*uiTargetCharID, */szTargetName, szActorName, NULL);
					return;
				}

				if(PEERTYPE_SERVER_PS == g_iServerType)
				{
					CPCMain::SendPacket_CHATROOM_GM_INVITE_CHECK(PCIID, wWorldID, wServerID, 5008116, /*uiTargetCharID, */szTargetName, szActorName, NULL);
					return;
				}

				if(PEERTYPE_SERVER_IDS == g_iServerType)
				{
					CIndun* pIndun = GetIndunMgr()->Find(pActPC->GetIndunID());
					if(!pIndun || INDUN_TYPE_CHATROOM != pIndun->GetType()) // ±âÁ¸ÀÎ´øÀ» ¸øÃ£Àº °æ¿ì
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_INVITE_CHECK) -- if(!pIndun || INDUN_TYPE_CHATROOM != pIndun->GetType()) \n");
						SC_ERROR(szError);
						sprintf(szError, "    uiID = %u, wServerID = %d \n", pActPC->GetIndunID(), wServerID);
						SC_ERROR(szError);
						CPCMain::SendPacket_CHATROOM_GM_INVITE_CHECK(PCIID, wWorldID, wServerID, 5008116, /*uiTargetCharID, */szTargetName, szActorName, NULL);
						return;
					}
					
					CChatRoomIndun *pChatRoomIndun = NULL;
#ifdef __TEST_CASTING
					pChatRoomIndun = dynamic_cast<CChatRoomIndun*>(pIndun);
#else
					pChatRoomIndun = static_cast<CChatRoomIndun*>(pIndun);
#endif
					if(pChatRoomIndun)
					{
						CHATROOM_INFO *pRoomInfo = pChatRoomIndun->GetChatRoomInfo();
						if(!pRoomInfo)
						{
							/*char szError[512] = {0,};
							sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_INVITE_CHECK) -- if(!pRoomInfo) \n");
							SC_ERROR(szError);
							sprintf(szError, "    uiID = %u, wServerID = %d \n", pActPC->GetIndunID(), wServerID);
							SC_ERROR(szError);*/
							CPCMain::SendPacket_CHATROOM_GM_INVITE_CHECK(PCIID, wWorldID, wServerID, 5008116, /*uiTargetCharID, */szTargetName, szActorName, NULL);
							return;
						}
						else	// ¹æ¿¡¼­ÀÇ ÃÊ´ëÀÎ °æ¿ì ÃÊ´ëÇÑ Actor°¡ À§Ä¡ÇÑ ¹æÀÌ ¹Ù²ï °æ¿ì
						{
							if(stChatRoomInfo.uiID > 0 && stChatRoomInfo.uiRoomNo > 0)
							{
								if(stChatRoomInfo.uiID != pRoomInfo->uiID || stChatRoomInfo.uiRoomNo != pRoomInfo->uiRoomNo)
								{
									CPCMain::SendPacket_CHATROOM_GM_INVITE_CHECK(PCIID, wWorldID, wServerID, 5008116, /*uiTargetCharID, */szTargetName, szActorName, NULL);
									return;
								}
							}
						}

						// ¹æÀåÀÌ ¾Æ´Ï¾îµµ ÃÊ´ë °¡´ÉÇØÁüÀ¸·Î¼­ »èÁ¦...
						//if(pRoomInfo->iMasterCharID != pActPC->GetCharID())
						//{
						//	/*char szError[512] = {0,};
						//	sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_INVITE_CHECK) -- if(pRoomInfo->iMasterCharID != pActPC->GetCharID()) \n");
						//	SC_ERROR(szError);
						//	sprintf(szError, "    uiID = %u, wServerID = %d \n", pActPC->GetIndunID(), wServerID);
						//	SC_ERROR(szError);*/
						//	CPCMain::SendPacket_CHATROOM_GM_INVITE_CHECK(PCIID, wWorldID, wServerID, 5008116, szTargetName, szActorName, NULL);
						//	return;
						//}

						if(pRoomInfo->iLimitNum <= pChatRoomIndun->GetMemberCount() + pIndun->GetReserveMemberCnt())
						{
							// Global String ID: 5008105 - ´ëÈ­¹æÀÇ Çã¿ëÀÎ¿øÀÌ ¸ðµÎ Ã¡½À´Ï´Ù.
							CPCMain::SendPacket_CHATROOM_GM_INVITE_CHECK(PCIID, wWorldID, wServerID, 5008105, /*uiTargetCharID, */szTargetName, szActorName, NULL);
							return;
						}

						CPCMain::SendPacket_CHATROOM_GM_INVITE_CHECK(PCIID, wWorldID, wServerID, 0, /*uiTargetCharID, */szTargetName, szActorName, pRoomInfo);
					}
					return;
				}

				if(PEERTYPE_SERVER_GS == g_iServerType)
				{
					// »óÅÂ °Ë»ç(Act)
					if(!pActPC->CheckDoing(DOING_PLAY))
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_INVITE_CHECK) -- if(!pActPC->CheckDoing(DOING_PLAY)) Doing = %d\n", pActPC->GetDoing);
						SC_ERROR(szError);
						CPCMain::SendPacket_CHATROOM_GM_INVITE_CHECK(PCIID, wWorldID, wServerID, 5008116, /*uiTargetCharID, */szTargetName, szActorName, NULL);
						return;
					}

					// ±âº» ¼ÂÆÃÀ¸·Î ¹æ»ý¼º À¯µµ???
					if(stChatRoomInfo.uiID != 0 || stChatRoomInfo.uiRoomNo != 0)	// °ÔÀÓ¼­¹öÀÎµ¥ ¸¶Ä¡ ´ëÈ­¹æ¿¡¼­ ÃÊ´ë???
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_INVITE_CHECK) -- if(stChatRoomInfo.uiID != 0 || stChatRoomInfo.uiRoomNo != 0) \n", pActPC->GetDoing);
						SC_ERROR(szError);
						CPCMain::SendPacket_CHATROOM_GM_INVITE_CHECK(PCIID, wWorldID, wServerID, 5008116, /*uiTargetCharID, */szTargetName, szActorName, NULL);
						return;
					}

					if(stChatRoomInfo.iMasterCharID != pActPC->GetCharID())
					{
						stChatRoomInfo.iMasterCharID = pActPC->GetCharID();
						_tcscpy(stChatRoomInfo.szMasterName, pActPC->GetName());
					}
					CPCMain::SendPacket_CHATROOM_GM_INVITE_CHECK(PCIID, wWorldID, wServerID, 0, /*uiTargetCharID, */szTargetName, szActorName, &stChatRoomInfo);
					return;
				}
			}
			break;
		case CHATROOM_MG_INVITE_ANS:
			{
				UINT32		ActPCIID = 0/*, uiTargetCharID = 0*/;
				TCHAR		szTargetName[LEN_NAME+1] = {0, };
				GLOBAL_STRING_ID ErrorID = 0;

				GETVALUE(ActPCIID);
				//GETVALUE(uiTargetCharID);
				GETDATA(szTargetName, LEN_NAME+1);
				szTargetName[LEN_NAME] = '\0';
				GETVALUE(ErrorID);

				CPC *pActPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(CHATROOM_MG_INVITE_ANS) -- if(!pActPC) \n");
					SC_ERROR(szError);
					return;					// Á¤º¸¸¦ °¡Á®¿ÔÀ¸³ª ¿äÃ»ÀÚ°¡ »ç¶óÁü.
				}

				pActPC->SetDoing(DOING_PLAY);

				CPacketComposer packet(CHATROOM_SC_INVITE_ANS);
				packet.PushBack(pActPC->GetGUID());
				packet.PushBack(szTargetName, LEN_NAME+1);
				packet.PushBack(ErrorID);
				SENDPACKET2(pActPC, packet);

				/*if(5008110 == ErrorID)
				{
					CPacketComposer packet(CHATROOM_GR_PCINOUT);
					packet.PushBack(uiTargetCharID);
					packet.PushBack((UINT8)0);
					g_Connector2RS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
				}*/
			}
			break;
#endif

		// ÀÌº¥Æ® Àû¿ë¸í·É
		case TOOL_MG_GLOBALEVENT_START:
			{
				GLOBALEVENT stGlobalEvent = {0,};

				GETDATA(&stGlobalEvent, sizeof(GLOBALEVENT));

				if(0 != stGlobalEvent.wServerID && g_ServerID != stGlobalEvent.wServerID)
				{
					char szError[512] = {0,};
					sprintf(szError, "TOOL_MG_GLOBALEVENT_START -- if(0 != stGlobalEvent.wServerID && g_ServerID != stGlobalEvent.wServerID) \n");
					SC_ERROR(szError);
					sprintf(szError, "    wServerID = %d, g_ServerID = %d \n", stGlobalEvent.wServerID, g_ServerID);
					SC_ERROR(szError);
					sprintf(szError, "    uiID = %u, uiLDTID = %u \n", stGlobalEvent.uiID, stGlobalEvent.uiLDTID);
					SC_ERROR(szError);
					return;
				}

				if(!GetGlobalEventApplyMgr()->ApplyEvent(stGlobalEvent.uiID, &stGlobalEvent))
				{
					char szError[512] = {0,};
					sprintf(szError, "TOOL_MG_GLOBALEVENT_START -- if(!GetGlobalEventApplyMgr()->ApplyEvent()) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiID = %u, uiLDTID = %u, wWorldID = %d, wServerID = %d \n", stGlobalEvent.uiID, stGlobalEvent.uiLDTID, stGlobalEvent.wWorldID, stGlobalEvent.wServerID);
					SC_ERROR(szError);
					sprintf(szError, "    byCommanderType = %u, szCommander = %s \n", stGlobalEvent.byCommanderType, stGlobalEvent.szCommander);
					SC_ERROR(szError);
					sprintf(szError, "    wStartYear = %d, wStartMonth = %d, wStartDay = %d, wStartHour = %d, wStartMinute = %d \n", stGlobalEvent.stStartTime.wYear, stGlobalEvent.stStartTime.wMonth, stGlobalEvent.stStartTime.wDay, stGlobalEvent.stStartTime.wHour, stGlobalEvent.stStartTime.wMinute);
					SC_ERROR(szError);
					sprintf(szError, "    wEndYear = %d, wEndMonth = %d, wEndDay = %d, wEndHour = %d, wEndMinute = %d \n", stGlobalEvent.stEndTime.wYear, stGlobalEvent.stEndTime.wMonth, stGlobalEvent.stEndTime.wDay, stGlobalEvent.stEndTime.wHour, stGlobalEvent.stEndTime.wMinute);
					SC_ERROR(szError);
					sprintf(szError, "    uiExpRate = %u, uiItemDropRate = %u, uiElyRate = %u, uiItemRareRate = %u \n", stGlobalEvent.uiExpRate, stGlobalEvent.uiItemDropRate, stGlobalEvent.uiElyRate, stGlobalEvent.uiItemRareRate);
					SC_ERROR(szError);
					sprintf(szError, "    uiPortalID = %u, uiMaxUseCnt = %u, uiNPCID = %u \n", stGlobalEvent.uiPortalID, stGlobalEvent.uiMaxUseCnt, stGlobalEvent.uiNPCID);
					SC_ERROR(szError);
					return;
				}
			}
			break;

		// ÀÌº¥Æ® Á¾·á¸í·É
		case TOOL_MG_GLOBALEVENT_END:
			{
				GLOBALEVENT stGlobalEvent = {0,};

				GETDATA(&stGlobalEvent, sizeof(GLOBALEVENT));

				if(0 != stGlobalEvent.wServerID && g_ServerID != stGlobalEvent.wServerID)
				{
					char szError[512] = {0,};
					sprintf(szError, "TOOL_MG_GLOBALEVENT_END -- if(0 != stGlobalEvent.wServerID && g_ServerID != stGlobalEvent.wServerID) \n");
					SC_ERROR(szError);
					sprintf(szError, "    wServerID = %d, g_ServerID = %d \n", stGlobalEvent.wServerID, g_ServerID);
					SC_ERROR(szError);
					sprintf(szError, "    uiID = %u, uiLDTID = %u \n", stGlobalEvent.uiID, stGlobalEvent.uiLDTID);
					SC_ERROR(szError);
					return;
				}

				if(!GetGlobalEventApplyMgr()->DeleteEvent(stGlobalEvent.uiID))
				{
					char szError[512] = {0,};
					sprintf(szError, "TOOL_MG_GLOBALEVENT_END -- if(!GetGlobalEventApplyMgr()->DeleteEvent()) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiID = %u, uiLDTID = %u, wWorldID = %d, wServerID = %d \n", stGlobalEvent.uiID, stGlobalEvent.uiLDTID, stGlobalEvent.wWorldID, stGlobalEvent.wServerID);
					SC_ERROR(szError);
					sprintf(szError, "    byCommanderType = %u, szCommander = %s \n", stGlobalEvent.byCommanderType, stGlobalEvent.szCommander);
					SC_ERROR(szError);
					sprintf(szError, "    wStartYear = %d, wStartMonth = %d, wStartDay = %d, wStartHour = %d, wStartMinute = %d \n", stGlobalEvent.stStartTime.wYear, stGlobalEvent.stStartTime.wMonth, stGlobalEvent.stStartTime.wDay, stGlobalEvent.stStartTime.wHour, stGlobalEvent.stStartTime.wMinute);
					SC_ERROR(szError);
					sprintf(szError, "    wEndYear = %d, wEndMonth = %d, wEndDay = %d, wEndHour = %d, wEndMinute = %d \n", stGlobalEvent.stEndTime.wYear, stGlobalEvent.stEndTime.wMonth, stGlobalEvent.stEndTime.wDay, stGlobalEvent.stEndTime.wHour, stGlobalEvent.stEndTime.wMinute);
					SC_ERROR(szError);
					sprintf(szError, "    uiExpRate = %u, uiItemDropRate = %u, uiElyRate = %u, uiItemRareRate = %u \n", stGlobalEvent.uiExpRate, stGlobalEvent.uiItemDropRate, stGlobalEvent.uiElyRate, stGlobalEvent.uiItemRareRate);
					SC_ERROR(szError);
					sprintf(szError, "    uiPortalID = %u, uiMaxUseCnt = %u, uiNPCID = %u \n", stGlobalEvent.uiPortalID, stGlobalEvent.uiMaxUseCnt, stGlobalEvent.uiNPCID);
					SC_ERROR(szError);
					return;
				}
			}
			break;

		// ÀÌº¥Æ® ÃÊ±âÈ­(Åø¼­¹öÁ¾·á½Ã »ç¿ë. Åø¼­¹ö½ÃÀÛ½Ã ÀÌº¥Æ®Àû¿ë¸í·ÉÀ» ÇÔ)
		case TOOL_MG_GLOBALEVENT_CLEAR:
			{
				GetGlobalEventApplyMgr()->ClearEvent();

				char szError[512] = {0,};
				sprintf(szError, "*** TOOL_MG_GLOBALEVENT_CLEAR *** \n");
				SC_ERROR(szError);
			}
			break;

		// °ÔÀÓ¼­¹ö Àç½ÃÀÛ½Ã Àû¿ëµÈ ÀÌº¥Æ®¸®½ºÆ® ÀÀ´ä
		case TOOL_MG_GLOBALEVENT_RESETAPPLYEVENT:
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

				if(!GetGlobalEventApplyMgr()->ApplyEvent(iCnt, arrGlobalEvent))
				{
					char szError[512] = {0,};
					sprintf(szError, "*** TOOL_MG_GLOBALEVENT_RESETAPPLYEVENT *** : if(!GetGlobalEventApplyMgr()->ApplyEvent()) \n");
					SC_ERROR(szError);
				}
				else
				{
					char szError[512] = {0,};
					sprintf(szError, "*** TOOL_MG_GLOBALEVENT_RESETAPPLYEVENT *** : Success!!! \n");
					SC_ERROR(szError);
				}
			}
			break;

		// °ÔÀÓ¼­¹ö¿¡ ½ÇÁ¦ Àû¿ëµÈ Àü¿ªÀÌº¥Æ®¸®½ºÆ®¸¦ °¡Á®¿É´Ï´Ù.
		case TOOL_MG_GLOBALEVENT_REALLIST:
			{
				UINT32 uiSessionIDForTS = 0;			// MS¿¡¼­ TSÀÇ SessionID
				UINT32 uiSessionID = 0;					// TS¿¡¼­ ClientÀÇ SessionID

				GETVALUE(uiSessionIDForTS);
				GETVALUE(uiSessionID);

				INT32 iCnt = 0, iTotalCnt = 0;
				GLOBALEVENT arrGlobalEvent[MAX_GLOBALEVENT_PERPACKET] = {0,};

				STL_GlobalEventList* pSTL = GetGlobalEventApplyMgr()->GetSTL();
				if(!pSTL) return;

				for(STL_GlobalEventList_i it = pSTL->begin(); it != pSTL->end(); ++it)
				{
					iTotalCnt++;
					arrGlobalEvent[iCnt++] = (*it).second;
					if(MAX_GLOBALEVENT_PERPACKET <= iCnt)
					{
						CPacketComposer objPacket(TOOL_GM_GLOBALEVENT_REALLIST);
						objPacket << uiSessionIDForTS;
						objPacket << uiSessionID;
						objPacket << g_WorldID;
						objPacket << g_ServerID;
						objPacket << iCnt;
						for(int i=0; i<iCnt; i++)
						{
							objPacket.PushBack(&arrGlobalEvent[i], sizeof(GLOBALEVENT));
						}
						pConnector->SendBufferEx(objPacket.GetBuffer(),objPacket.GetLength());
						iCnt = 0;
					}
				}

				// ¾Æ¹«°Íµµ ¾ø¾îµµ ÆÐÅ¶Àº º¸³»¾ßÇÕ´Ï´Ù.
				if(0 < iCnt || 0 == iTotalCnt)
				{
					CPacketComposer objPacket(TOOL_GM_GLOBALEVENT_REALLIST);
					objPacket << uiSessionIDForTS;
					objPacket << uiSessionID;
					objPacket << g_WorldID;
					objPacket << g_ServerID;
					objPacket << iCnt;
					for(int i=0; i<iCnt; i++)
					{
						objPacket.PushBack(&arrGlobalEvent[i], sizeof(GLOBALEVENT));
					}
					pConnector->SendBufferEx(objPacket.GetBuffer(),objPacket.GetLength());
				}
			}
			break;

		// Àû¿ëµÈ ÀÌº¥Æ® °­Á¦Á¾·á¸í·É
		case TOOL_MG_GLOBALEVENT_DELETE_APPLY:
			{
				GLOBALEVENT stGlobalEvent = {0,};

				GETDATA(&stGlobalEvent, sizeof(GLOBALEVENT));

				if(0 != stGlobalEvent.wServerID && g_ServerID != stGlobalEvent.wServerID)
				{
					char szError[512] = {0,};
					sprintf(szError, "TOOL_MG_GLOBALEVENT_DELETE_APPLY -- if(0 != stGlobalEvent.wServerID && g_ServerID != stGlobalEvent.wServerID) \n");
					SC_ERROR(szError);
					sprintf(szError, "    wServerID = %d, g_ServerID = %d \n", stGlobalEvent.wServerID, g_ServerID);
					SC_ERROR(szError);
					sprintf(szError, "    uiID = %u, uiLDTID = %u \n", stGlobalEvent.uiID, stGlobalEvent.uiLDTID);
					SC_ERROR(szError);
					return;
				}

				if(!GetGlobalEventApplyMgr()->DeleteEvent(stGlobalEvent.uiID))
				{
					char szError[512] = {0,};
					sprintf(szError, "TOOL_MG_GLOBALEVENT_DELETE_APPLY -- if(!GetGlobalEventApplyMgr()->ApplyEvent()) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiID = %u, uiLDTID = %u, wWorldID = %d, wServerID = %d \n", stGlobalEvent.uiID, stGlobalEvent.uiLDTID, stGlobalEvent.wWorldID, stGlobalEvent.wServerID);
					SC_ERROR(szError);
					sprintf(szError, "    byCommanderType = %u, szCommander = %s \n", stGlobalEvent.byCommanderType, stGlobalEvent.szCommander);
					SC_ERROR(szError);
					sprintf(szError, "    wStartYear = %d, wStartMonth = %d, wStartDay = %d, wStartHour = %d, wStartMinute = %d \n", stGlobalEvent.stStartTime.wYear, stGlobalEvent.stStartTime.wMonth, stGlobalEvent.stStartTime.wDay, stGlobalEvent.stStartTime.wHour, stGlobalEvent.stStartTime.wMinute);
					SC_ERROR(szError);
					sprintf(szError, "    wEndYear = %d, wEndMonth = %d, wEndDay = %d, wEndHour = %d, wEndMinute = %d \n", stGlobalEvent.stEndTime.wYear, stGlobalEvent.stEndTime.wMonth, stGlobalEvent.stEndTime.wDay, stGlobalEvent.stEndTime.wHour, stGlobalEvent.stEndTime.wMinute);
					SC_ERROR(szError);
					sprintf(szError, "    uiExpRate = %u, uiItemDropRate = %u, uiElyRate = %u, uiItemRareRate = %u \n", stGlobalEvent.uiExpRate, stGlobalEvent.uiItemDropRate, stGlobalEvent.uiElyRate, stGlobalEvent.uiItemRareRate);
					SC_ERROR(szError);
					sprintf(szError, "    uiPortalID = %u, uiMaxUseCnt = %u, uiNPCID = %u \n", stGlobalEvent.uiPortalID, stGlobalEvent.uiMaxUseCnt, stGlobalEvent.uiNPCID);
					SC_ERROR(szError);
					return;
				}
			}
			break;

		// °ÔÀÓ¼­¹ö¿¡ ½ÇÁ¦ Àû¿ëµÈ ÀÌº¥Æ® °­Á¦Á¾·á¸í·É. Æ¯Á¤¼­¹öÀÇ Æ¯Á¤ÀÌº¥Æ®¸¦ »èÁ¦ÇÏ´Â °Å¿©¼­ °á°ú¸¦ ¸®ÅÏÇÏ°Ô ÇÕ´Ï´Ù.
		//TOOL_MG_GLOBALEVENT_DELETE_REAL,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// GLOBALEVENT stGlobalEvent;		// Á¾·áÇÒ ÀÌº¥Æ®Á¤º¸
		case TOOL_MG_GLOBALEVENT_DELETE_REAL:
			{
				UINT32 uiSessionIDForTS = 0;			// MS¿¡¼­ TSÀÇ SessionID
				UINT32 uiSessionID = 0;					// TS¿¡¼­ ClientÀÇ SessionID
				GLOBALEVENT stGlobalEvent = {0,};

				GETVALUE(uiSessionIDForTS);
				GETVALUE(uiSessionID);
				GETDATA(&stGlobalEvent, sizeof(GLOBALEVENT));

				GLOBAL_STRING_ID	uiErrorID = 0;		// ¿¡·¯ÄÚµå

				if(0 != stGlobalEvent.wServerID && g_ServerID != stGlobalEvent.wServerID)
				{
					char szError[512] = {0,};
					sprintf(szError, "TOOL_MG_GLOBALEVENT_DELETE_REAL -- if(0 != stGlobalEvent.wServerID && g_ServerID != stGlobalEvent.wServerID) \n");
					SC_ERROR(szError);
					sprintf(szError, "    wServerID = %d, g_ServerID = %d \n", stGlobalEvent.wServerID, g_ServerID);
					SC_ERROR(szError);
					sprintf(szError, "    uiID = %u, uiLDTID = %u \n", stGlobalEvent.uiID, stGlobalEvent.uiLDTID);
					SC_ERROR(szError);

					uiErrorID = 8000025; // event is null [Game Server]
					CPacketComposer objPacket(TOOL_GM_GLOBALEVENT_DELETE_REAL);
					objPacket << uiSessionIDForTS;
					objPacket << uiSessionID;
					objPacket << uiErrorID;
					objPacket.PushBack(&stGlobalEvent, sizeof(GLOBALEVENT));
					pConnector->SendBufferEx(objPacket.GetBuffer(),objPacket.GetLength());
					return;
				}

				if(!GetGlobalEventApplyMgr()->DeleteEvent(stGlobalEvent.uiID))
				{
					char szError[512] = {0,};
					sprintf(szError, "TOOL_MG_GLOBALEVENT_DELETE_REAL -- if(!GetGlobalEventApplyMgr()->ApplyEvent()) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiID = %u, uiLDTID = %u, wWorldID = %d, wServerID = %d \n", stGlobalEvent.uiID, stGlobalEvent.uiLDTID, stGlobalEvent.wWorldID, stGlobalEvent.wServerID);
					SC_ERROR(szError);
					sprintf(szError, "    byCommanderType = %u, szCommander = %s \n", stGlobalEvent.byCommanderType, stGlobalEvent.szCommander);
					SC_ERROR(szError);
					sprintf(szError, "    wStartYear = %d, wStartMonth = %d, wStartDay = %d, wStartHour = %d, wStartMinute = %d \n", stGlobalEvent.stStartTime.wYear, stGlobalEvent.stStartTime.wMonth, stGlobalEvent.stStartTime.wDay, stGlobalEvent.stStartTime.wHour, stGlobalEvent.stStartTime.wMinute);
					SC_ERROR(szError);
					sprintf(szError, "    wEndYear = %d, wEndMonth = %d, wEndDay = %d, wEndHour = %d, wEndMinute = %d \n", stGlobalEvent.stEndTime.wYear, stGlobalEvent.stEndTime.wMonth, stGlobalEvent.stEndTime.wDay, stGlobalEvent.stEndTime.wHour, stGlobalEvent.stEndTime.wMinute);
					SC_ERROR(szError);
					sprintf(szError, "    uiExpRate = %u, uiItemDropRate = %u, uiElyRate = %u, uiItemRareRate = %u \n", stGlobalEvent.uiExpRate, stGlobalEvent.uiItemDropRate, stGlobalEvent.uiElyRate, stGlobalEvent.uiItemRareRate);
					SC_ERROR(szError);
					sprintf(szError, "    uiPortalID = %u, uiMaxUseCnt = %u, uiNPCID = %u \n", stGlobalEvent.uiPortalID, stGlobalEvent.uiMaxUseCnt, stGlobalEvent.uiNPCID);
					SC_ERROR(szError);

					uiErrorID = 8000025; // event is null [Game Server]
					CPacketComposer objPacket(TOOL_GM_GLOBALEVENT_DELETE_REAL);
					objPacket << uiSessionIDForTS;
					objPacket << uiSessionID;
					objPacket << uiErrorID;
					objPacket.PushBack(&stGlobalEvent, sizeof(GLOBALEVENT));
					pConnector->SendBufferEx(objPacket.GetBuffer(),objPacket.GetLength());
					return;
				}

				// ¼º°ø¼Û½Å
				uiErrorID = 0;
				CPacketComposer objPacket(TOOL_GM_GLOBALEVENT_DELETE_REAL);
				objPacket << uiSessionIDForTS;
				objPacket << uiSessionID;
				objPacket << uiErrorID;
				objPacket.PushBack(&stGlobalEvent, sizeof(GLOBALEVENT));
				pConnector->SendBufferEx(objPacket.GetBuffer(),objPacket.GetLength());
			}
			break;

		case AUCTION_MG_BIDDEL:
			{
				__int64		iAuctionID = 0;
				DECLARE_STRUCT(AUCTION_CHAR, stBidder3);
				GETDATA(&stBidder3, sizeof(AUCTION_CHAR));
				GETVALUE(iAuctionID);

				GLOBAL_STRING_ID	uiErrorID = 0;		// ¿¡·¯ÄÚµå

				CPCMain::SendPacket_AUCTION_SC_BIDDEL(&stBidder3, iAuctionID);
			}
			break;
		case AUCTION_MG_BID:
			{
				DECLARE_STRUCT(AUCTION_CHAR, stUser);
				DECLARE_STRUCT(AUCTION_SS, stAuction);

				GETDATA(&stUser, sizeof(AUCTION_CHAR));
				GETDATA(&stAuction, sizeof(AUCTION_SS));

				CPC *pPC = GetPCMgr()->FindByCharID(stUser.iCharID);
				CLTAutoPtr<CPC> apPC(pPC);
				if(pPC)	CPCMain::SendPacket_AUCTION_SC_BID(pPC, 0, &stAuction);
			}
			break;
		case AUCTION_MG_FINISH:
			{
				GLOBAL_STRING_ID iErrorID = 0;
				__int64		iAuctionID = 0;
				DECLARE_STRUCT(AUCTION_CHAR, stUser);
				UINT8		iRefreshCash = 0;

				GETDATA(&stUser, sizeof(stUser));
				GETVALUE(iErrorID);
				GETVALUE(iAuctionID);
				GETVALUE(iRefreshCash);
				
				CPC *pPC = GetPCMgr()->FindByCharID(stUser.iCharID);
				CLTAutoPtr<CPC> apPC(pPC);
				if(pPC)
				{
					CPCMain::SendPacket_AUCTION_SC_FINISH(pPC, iErrorID, iAuctionID);
					if(iRefreshCash)
					{
						// Ä³½¬°»½Å
						CPCMain::Proc_CASHSHOP_SS_CASH_INFO(pPC);
					}
				}
			}
			break;
		case AUCTION_MG_FINISH_SELL:
			{
				__int64		iAuctionID = 0;
				DECLARE_STRUCT(AUCTION_CHAR, stUser);
				DECLARE_STRUCT(AUCTION_CHAR, stBuyer);
				UINT8		iRefreshCash = 0;

				GETDATA(&stUser, sizeof(stUser));
				GETVALUE(iAuctionID);
				GETVALUE(iRefreshCash);
				GETDATA(&stBuyer, sizeof(stBuyer));
				
				CPC *pPC = GetPCMgr()->FindByCharID(stUser.iCharID);
				CLTAutoPtr<CPC> apPC(pPC);
				if(pPC)
				{
					CPCMain::SendPacket_AUCTION_SC_FINISH_SELL(pPC,  iAuctionID, stBuyer.iUserID);
					if(iRefreshCash)
					{
						// Ä³½¬°»½Å
						CPCMain::Proc_CASHSHOP_SS_CASH_INFO(pPC);
					}
				}
			}
			break;

			// {{{ add by zjp 2008-08-28
			// GLOBAL_STRING_ID		iErrorMsg;
			// int					iPackageID;					//CASH_SHOP.LDT::ItemID
			// char					szActCharName[LEN_NAME+1];	// ÇëÇóÍæ¼ÒÃû×Ö
			// char					szRcvCharName[LEN_NAME+1];	// ½ÓÊÕÍæ¼ÒÃû×Ö
		case MG_CASHSHOP_ASK_BUY:
			{
				GLOBAL_STRING_ID	iErrorMsg;
				UINT8				nPackageID		= 0;
				char				szActCharName[LEN_NAME+1];
				char				szRcvCharName[LEN_NAME+1];
				DECLARE_VAR(int, iPackageID, 20);

				GETVALUE(iErrorMsg);
				GETVALUE(nPackageID);
				BETWEEN(0, nPackageID, 20);
				if (nPackageID <= 0)
					return;
				GETDATA(iPackageID, sizeof(iPackageID[0]) * nPackageID);
				GETDATA(szActCharName, LEN_NAME+1);
				GETDATA(szRcvCharName, LEN_NAME+1);

				CPC*		pTarget	= GetPCMgr()->Find(szActCharName);
				CLTAutoPtr<CPC> apPC2(pTarget);
				if(!pTarget)
				{ 
					return;
				}
				CPCMain::SendPacket_CASHSHOP_SC_ASK_BUY(pTarget, iErrorMsg, nPackageID, iPackageID, szRcvCharName);
			}
			break;

			// int					iPackageID;					//CASH_SHOP.LDT::ItemID
			// UINT8				len;						// szMsg³¤¶È
			// TCHAR				szMsg[];					// ÏûÏ¢
			// char					szActCharName[LEN_NAME+1];	// ÇëÇóÍæ¼ÒÃû×Ö
			// char					szRcvCharName[LEN_NAME+1];	// ½ÓÊÕÍæ¼ÒÃû×Ö
		case MG_CASHSHOP_ASK_BUY_RECV:
			{
				GLOBAL_STRING_ID	iErrorMsg;
				// int					iPackageID		= 0;	//CASH_SHOP.LDT::ItemID
				UINT8				nPackageID		= 0;
				DECLARE_VAR(int, iPackageID, 20);
				char				szActCharName[LEN_NAME+1];
				char				szRcvCharName[LEN_NAME+1];
				UINT8				len;
				DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);

				// GETVALUE(iPackageID);
				GETVALUE(nPackageID);
				BETWEEN(0, nPackageID, 20);
				if (nPackageID <= 0)
					return;
				GETDATA(iPackageID, sizeof(iPackageID[0]) * nPackageID);

				GETVALUE(len);

				BETWEEN(0,len,MAX_CHATMSG_LEN);
				if(len <= 0) 
					return;

				GETDATA(&szMsg,len);

				Trim(szMsg);

				if(_tcslen(szMsg) < 1) 
					return;

				GETDATA(szActCharName, LEN_NAME+1);
				GETDATA(szRcvCharName, LEN_NAME+1);

				CPC*		pTarget	= NULL;	
				pTarget		= GetPCMgr()->Find(szRcvCharName);
				CLTAutoPtr<CPC> apPC2(pTarget);
				if(!pTarget)
				{
					CPacketComposer packet(GM_CASHSHOP_ASK_BUY_RECV);

					iErrorMsg			= 4000001;	// ÎÞ·¨ÕÒµ½¶Ô·½
					packet		<< iErrorMsg;
					packet		<< nPackageID;
					packet.PushBack(iPackageID, sizeof(iPackageID[0])*nPackageID);
					packet.PushBack(szActCharName, LEN_NAME+1);
					packet.PushBack(szRcvCharName, LEN_NAME+1);

					pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());					
					return;
				}

				CPCMain::SendPacket_CASHSHOP_SC_ASK_BUY_RECV(pTarget, szActCharName, szMsg, nPackageID, iPackageID);
			}
			break;
			/// }}}	// add by zjp 2008-08-28


		//	°Ù±¦ÏäµÄÐ­Òé  2008-9-16,ÎÂÊ¤Ãû
		case MG_GAMBLE_INITIAL:
			{
				CGambleManagerCH *pGambleManager = CGambleManagerCH::Instance();				
				UINT64 uGambleVersion		= 0;
				unsigned short usServerPoint = 0;
				GETVALUE(uGambleVersion);
				GETVALUE(usServerPoint);

				pGambleManager->ResetGambleInfo();
				pGambleManager->SetGambleVersion(uGambleVersion);
				pGambleManager->SetIsServerPoint(usServerPoint);

				CPacketComposer packet(GAMBLE_SC_INITIAL);
				packet << uGambleVersion;
				packet << usServerPoint;
				pGambleManager->BroadcastMsg(packet);
			}
			break;
		case MG_GAMBLE_STATUS:
			{
				GLOBAL_STRING_ID	ErrorID			= 0;
				unsigned short		usFinished		= 0;
				UINT64				GambleVersion	= 0;
				UINT				count			= 0;
				unsigned short      usServerPoint	= 0;
				GETVALUE(ErrorID);
				GETVALUE(usFinished);
				GETVALUE(GambleVersion);
				GETVALUE(usServerPoint);
				GETVALUE(count);
				if (ErrorID == 0)
				{
					//	»ñÈ¡¸÷¸ö°Ù±¦ÏäÎ»ÖÃµÄ×´Ì¬
					CGambleManagerCH *pGambleManager = CGambleManagerCH::Instance();
					pGambleManager->SetGambleVersion(GambleVersion);
					pGambleManager->SetIsServerPoint(usServerPoint);

					t_Gamble_Status		status;
					t_Gamble_Info		Info;
					for (UINT uIndex = 0; uIndex < count; uIndex++)
					{
						memset(&status, 0, sizeof(status));
						GETDATA(&status, sizeof(status));
						Info.nStep	= status.nBuyStep;
						Info.itemID = status.itemID;
						Info.uSetID = status.uSetID;
						pGambleManager->SetGambleInfo(GambleVersion, status.uGambleIndex, Info,  usFinished == 1 ? true : false);
					}				
				}
			}
			break;
		case MG_GAMBLE_BUY:
			{
				GLOBAL_STRING_ID	ErrID		= 0;
				SERVER_ID			worldID		= 0;
				SERVER_ID			channelID	= 0;
				UINT32				charID		= 0;			//	Íæ¼ÒµÄID
				UINT64				GambleVersion	= 0;
				unsigned short		usResult		= 0;			//	0ÎªÆÕÍ¨¹ºÂò£¬1Îª·þÎñÆ÷½Úµã¹ºÂò£¬2ÎªÒÑ±»ËûÈË¹ºÂò£¬3ÎªÎ´Öª´íÎó
				//UINT64				uiSequenceID	= 0;		//	Íæ¼ÒÔÚGSÉÏ¹ºÂòµÄÐòÁÐºÅ£¬ÓÃÀ´Ö¸¶¨JobIDµÄ
				t_Gamble_Status		status;	
				memset(&status, 0, sizeof(status));

				CONTAINER_SLOT	containerSlot;
				memset(&containerSlot, 0, sizeof(containerSlot));
				ITEMNO			itemNo	= 0;

				GETVALUE(ErrID);
				GETVALUE(worldID);
				GETVALUE(channelID);
				GETVALUE(charID);
				GETVALUE(GambleVersion);
				GETVALUE(usResult);
				//GETVALUE(uiSequenceID);
				GETDATA(&status, sizeof(status));
				GETDATA(&containerSlot, sizeof(containerSlot));
				GETVALUE(itemNo);

				if (ErrID != 0)
				{
					//	Íæ¼Ò¹ºÂò³öÏÖ´íÎó£¬·¢ËÍÏûÏ¢¸ø¿Í»§¶Ë
					if (ErrID == 3)
					{
						//	ÖØÖÃµ±Ç°µÄ°Ù±¦Ïä×´Ì¬£¬·¢ËÍ»ñÈ¡°Ù±¦ÏäÐÅÏ¢µÄÊý¾Ý°ü¸ømgmt
						CGambleManagerCH *pGambleManager = CGambleManagerCH::Instance();
						pGambleManager->RefreshGambleInfo();
						pGambleManager->SetStatusGettedData(false);
					}
					CPacketComposer packet(GAMBLE_SC_BUY);
					GLOBAL_STRING_ID	iErrorID		= ErrID;
					if (ErrID == 1)
					{
						iErrorID = 13001426;
					}
					else if (ErrID == 2)
					{
						iErrorID = 13001427;
					}
					else if (ErrID == 3)
					{
						iErrorID = 13001429;
					}
					else
					{
						iErrorID = 13001423;
					}					
					UINT64				gambleVersion	= GambleVersion;		//	°æ±¾ºÅ
					ITEMID				itemID			= 0;				//	Ã»ÓÐ³ö´íµÄÇé¿öÏÂ£¬¹ºÂòµ½µÄÎïÆ·
					unsigned short		usServerPoint	= 0;
					packet << iErrorID;
					packet << charID;
					packet << gambleVersion;
					packet << itemID;
					packet << usServerPoint;
					CPC *pPC = GetPCMgr()->FindByCharID(charID);
					if (pPC != NULL)
					{
						SENDPACKET2(pPC, packet);	
						//	ÉèÖÃÍæ¼ÒµÄ×´Ì¬ÎªÎ´¹ºÂò×´Ì¬
						pPC->GetGambleInfo().ResetBuyStep();
					}					
					break;
				}
				if (worldID == g_WorldID && channelID == g_ServerID)
				{
					//	´¦ÀíÍæ¼ÒµÄ¹ºÂò
					CPC *pPC = GetPCMgr()->FindByCharID(charID);
					if (pPC == NULL)
					{
						//	Íæ¼ÒÒÑ¾­²»ÔÚ¸Ã·þÎñÆ÷ÁË£¬·¢ËÍUnBuyÏûÏ¢°ü¸ømgmt·þÎñÆ÷
						CPacketComposer packet(GM_GAMBLE_UN_BUY);
						packet << g_WorldID;
						packet << g_ServerID;
						packet << GambleVersion;
						packet << status.uGambleIndex;
						pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
						break;
					}
					//	´¦ÀíÍæ¼Ò¹ºÂòÏûÏ¢					
					int nRes = CPCMain::BuyGambleCH(pPC, GambleVersion, status.uGambleIndex, containerSlot, itemNo, usResult);
					if (nRes == 0)
					{
						//	¸üÐÂ°Ù±¦ÏäÐÅÏ¢
						CGambleManagerCH *pGambleManager = CGambleManagerCH::Instance();
						t_Gamble_Info Info;
						Info.nStep	= status.nBuyStep;
						Info.itemID = status.itemID;
						Info.uSetID = status.uSetID;
						pGambleManager->UpdateGambleInfo(GambleVersion, status.uGambleIndex, Info);

						// ¹ã²¥¸ÃÏûÏ¢¸ø¿Í»§¶ËÔÚ°Ù±¦ÏäµÄÍæ¼Ò
						char szName[LEN_NAME+1];
						memset(szName, 0, sizeof(szName));

						t_Gamble_Status statusForUpdate;
						memset(&statusForUpdate, 0, sizeof(statusForUpdate));

						statusForUpdate.uGambleIndex = status.uGambleIndex;
						statusForUpdate.nBuyStep	 = status.nBuyStep;
						statusForUpdate.itemID		 = status.itemID;
						statusForUpdate.uSetID		 = status.uSetID;

						CPacketComposer packet(GAMBLE_SC_UPDATE);
						packet << GambleVersion;
						packet.PushBack(&statusForUpdate, sizeof(statusForUpdate));
						packet.PushBack(szName, sizeof(szName));

						pGambleManager->BroadcastMsg(packet);
					}
					else
					{
						//	 ·¢ËÍÈ¡Ïû¹ºÂòµÄÐÅÏ¢
						CPacketComposer packet(GM_GAMBLE_UN_BUY);
						packet << g_WorldID;
						packet << g_ServerID;
						packet << GambleVersion;
						packet << status.uGambleIndex;
						pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
						//	ÉèÖÃÍæ¼ÒµÄ×´Ì¬ÎªÎ´¹ºÂò×´Ì¬
						pPC->GetGambleInfo().ResetBuyStep();
					}
				}
				else
				{
					//	Íæ¼Ò²»ÔÚµ±Ç°µÄ·þÎñÆ÷¹ºÂò£¬Ö»¸üÐÂ°Ù±¦ÏäÐÅÏ¢
					CGambleManagerCH *pGambleManager = CGambleManagerCH::Instance();
					t_Gamble_Info Info;
					Info.nStep	= status.nBuyStep;
					Info.itemID = status.itemID;
					pGambleManager->UpdateGambleInfo(GambleVersion, status.uGambleIndex, Info);

					char szName[LEN_NAME+1];
					memset(szName, 0, sizeof(szName));

					t_Gamble_Status statusForUpdate;
					memset(&statusForUpdate, 0, sizeof(statusForUpdate));

					statusForUpdate.uGambleIndex = status.uGambleIndex;
					statusForUpdate.nBuyStep	 = status.nBuyStep;
					statusForUpdate.itemID		 = status.itemID;
					statusForUpdate.uSetID		 = status.uSetID;

					// ¹ã²¥¸ÃÏûÏ¢¸ø¿Í»§¶ËÔÚ°Ù±¦ÏäµÄÍæ¼Ò
					CPacketComposer packet(GAMBLE_SC_UPDATE);
					packet << GambleVersion;
					packet.PushBack(&statusForUpdate, sizeof(statusForUpdate));
					packet.PushBack(szName, sizeof(szName));
					pGambleManager->BroadcastMsg(packet);
				}
			}
			break;
		case MG_GAMBLE_STATUS_UPDATE:
			{
				UINT64		GambleVersion	= 0;
				UINT		uIndex			= GAMBLE_MAX + 1;
				ITEMID		itemID			= 0;
				UINT32		uSetID			= 0;
				char		szName[LEN_NAME + 1];
				memset(szName, 0, sizeof(szName));

				GETVALUE(GambleVersion);
				GETVALUE(uIndex);
				GETVALUE(itemID);
				GETVALUE(uSetID);
				GETDATA(szName, LEN_NAME);

				//	¸üÐÂ¶ÔÓ¦ÐòºÅµÄÎïÆ·
				CGambleManagerCH *pGambleManager = CGambleManagerCH::Instance();
				int nRes = pGambleManager->UpdateGambleItem(GambleVersion, uIndex, itemID, uSetID);
				pGambleManager->UpdateGambleName(uIndex, szName);

				if (nRes != 0)
				{
					break;
				}
				t_Gamble_Info Info;
				int nStatus = pGambleManager->GetGambleInfo(GambleVersion, uIndex, Info);
				if (nStatus == 0)
				{
					t_Gamble_Status statusForUpdate;
					memset(&statusForUpdate, 0, sizeof(statusForUpdate));

					statusForUpdate.uGambleIndex = uIndex;
					statusForUpdate.nBuyStep	 = Info.nStep;
					statusForUpdate.itemID		 = Info.itemID;
					statusForUpdate.uSetID		 = Info.uSetID;

					//	¸üÐÂ³É¹¦£¬Ïò¿Í»§¶Ë¹ã²¥¸üÐÂµÄÐÅÏ¢
					CPacketComposer packet(GAMBLE_SC_UPDATE);
					packet << GambleVersion;
					packet.PushBack(&statusForUpdate, sizeof(statusForUpdate));
					packet.PushBack(szName, sizeof(szName));
					pGambleManager->BroadcastMsg(packet);					
				}
			}
			break;
		case MG_GAMBLE_UN_BUY:
			{
				SERVER_ID	worldID				= 0;
				SERVER_ID	channelID			= 0;
				UINT64		GambleVersion		= 0;
				UINT		uIndex				= GAMBLE_MAX + 1;

				GETVALUE(worldID);
				GETVALUE(channelID);
				GETVALUE(GambleVersion);
				GETVALUE(uIndex);
				CGambleManagerCH *pGambleManager = CGambleManagerCH::Instance();
				
				int nRes = pGambleManager->UnBuyGamble(GambleVersion, uIndex);
				if (nRes != 0)
				{
					break;
				}
				//	¸üÐÂ³É¹¦£¬Ïò¿Í»§¶Ë¹ã²¥¸üÐÂµÄÐÅÏ¢
				t_Gamble_Info Info;
				int nStatus = pGambleManager->GetGambleInfo(GambleVersion, uIndex, Info);
				if (nStatus == 0)
				{
					CPacketComposer packet(GAMBLE_SC_UN_BUY);
					packet << 0;
					packet << GambleVersion;
					packet << uIndex;
					pGambleManager->BroadcastMsg(packet);
				}
			}
			break;
		case MG_GAMBLE_BROADCAST_GETTED_ITEM:
			{
				char   szName[LEN_NAME + 1];
				t_Gamble_Getted_Item itemID;
				memset(&itemID, 0, sizeof(itemID));
				memset(szName, 0, sizeof(szName));

				GETDATA(szName, LEN_NAME + 1);
				GETDATA(&itemID, sizeof(itemID));
				
				CPacketComposer packet(GAMBLE_SC_BROADCAST_GETTED_ITEM);
				packet.PushBack(szName, sizeof(szName));
				packet.PushBack(&itemID, sizeof(itemID));
				
				CGambleManagerCH *pGambleManager = CGambleManagerCH::Instance();
				pGambleManager->BroadcastMsg(packet);
			}
			break;
		case MG_GAMBLE_NAME:
			{
				UINT uCount = 0;
				GETVALUE(uCount);
				for (UINT uIndex = 0; uIndex < uCount; ++uIndex)
				{
					t_Gamble_Name_Com gnc;
					memset(&gnc, 0, sizeof(gnc));
					GETDATA(&gnc, sizeof(gnc));
					CGambleManagerCH *pGambleManager = CGambleManagerCH::Instance();
					UINT uGambleIndex = gnc.uGambleIndex;
					char szName[LEN_NAME +1];
					memset(szName, 0, sizeof(szName));
					memcpy(szName, gnc.szName, LEN_NAME);
					pGambleManager->UpdateGambleName(uGambleIndex, szName);
				}
			}
			break;
		case MG_CLOSE_PET_SHOP:
			{
				ITEMNO itemNo;	//	¿ªÉÌµêµÄ³èÎïµÄID
				USERID userID;
				CHARID charID;	// Íæ¼ÒµÄID

				GETVALUE(itemNo);
				GETVALUE(userID);
				GETVALUE(charID);

				CPetShopManager *pPetShopManager = CPetShopManager::Instance();
				pPetShopManager->ClosePetShop(itemNo);
			}
			break;
		case MG_PET_USE_SSP:
			{
				CHARID charID;
				ITEMNO itemNo;
				int    nNowSsp;		//	µ±Ç°µÄSSPÖµ

				GETVALUE(charID);
				GETVALUE(itemNo);
				GETVALUE(nNowSsp);

				//	¸üÐÂÍæ¼ÒµÄ³èÎïµÄSSP
				CPC *pPC = GetPCMgr()->FindByCharID(charID);
				if (pPC == NULL)
				{
					break;
				}
				
				//	¸üÐÂ³èÎïµÄÐÅÏ¢
				CPet *pPet = pPC->GetPetManager().GetPet(itemNo);
				if (pPet == NULL)
				{
					break;
				}
				t_Pet_Attr petAttr = pPet->GetPetAttr();
				petAttr.m_nSSp = nNowSsp;
				pPet->SetPetAttr(petAttr);

				//	·¢ËÍÐÅÏ¢¸øÍæ¼Ò£¬SSP¸Ä±ä	
				CPacketComposer packetPetAttrToClient(PET_SC_PET_ATTR_CHANGE);
				packetPetAttrToClient << pPC->GetGUID();
				packetPetAttrToClient << (UINT8)petAttr.m_nSlotIndex;
				packetPetAttrToClient << petAttr.m_ItemNo;
				t_PetAttr_Info petAttrInfoToclient;
				memset(&petAttrInfoToclient, 0, sizeof(petAttrInfoToclient));
				petAttrInfoToclient.exp = petAttr.m_nExp;
				petAttrInfoToclient.hp  = petAttr.m_nHp;
				petAttrInfoToclient.lv	= petAttr.m_nLevel;
				petAttrInfoToclient.sp	= petAttr.m_nSp;
				petAttrInfoToclient.ssp	= petAttr.m_nSSp;
				memcpy(petAttrInfoToclient.szPetName, petAttr.m_szName, LEN_NAME);
				petAttrInfoToclient.uPetStatus = petAttr.m_ePetStatus;
				petAttrInfoToclient.uStayServerID = petAttr.m_nShopInServerID;
				packetPetAttrToClient.PushBack(&petAttrInfoToclient, sizeof(petAttrInfoToclient));
				SENDPACKET2(pPC, packetPetAttrToClient);
			}
			break;
		case MG_PET_ADD_SSP:
			{
				CHARID charID;
				ITEMNO itemNo;
				int    nAddedSsp;

				GETVALUE(charID);
				GETVALUE(itemNo);
				GETVALUE(nAddedSsp);

				//	Í¶µÝ½«ADDSSP ¼ÓÈëµ½  SSPµÄÊý¾Ý¿â²Ù×÷
				CPetShopManager *pPetShopManager = CPetShopManager::Instance();
				CPetShop *pPetShop = pPetShopManager->GetPetShopByItemNo(itemNo);
				if (pPetShop == NULL)
				{
					break ;
				}
				//	ÉÌµê´æÔÚ£¬ÄÇÃ´Éú³ÉÊý¾Ý¿â²Ù×÷
				CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
				if(!pMsg)
				{
					break ;
				}
				pMsg->Init(ITEM_SD_PET_ADD_ADDSSP_TO_SSP);
				*pMsg << itemNo;
				*pMsg << charID;
				if(!GetDBJobQueueEx()->AddDBJob(pMsg))
				{
					GetDBJobQueueEx()->Free(pMsg);
					break ;
				}
			}
			break;
		case MG_PET_SHOUT:
			{
				ITEMNO  itemNo;
				char    szContent[50];

				GETVALUE(itemNo);
				GETDATA(szContent, sizeof(szContent));

				CPetShopManager *pPetShopManager = CPetShopManager::Instance();
				CPetShop *pPetShop = pPetShopManager->GetPetShopByItemNo(itemNo);
				if (pPetShop == NULL)
				{
					break ;
				}
				pPetShop->Shout(szContent);
			}
			break;
		case MG_PET_SHOP_CLOSED:
			{
				ITEMNO itemNo = 0;
				CHARID charID = 0;

				GETVALUE(itemNo);
				GETVALUE(charID);

				CPC *pPC = GetPCMgr()->FindByCharID(charID);
				if (pPC == NULL)
				{
					break;
				}
				CPacketComposer packet(PET_SC_PET_SHOP_CLOSED);
				packet << itemNo;
				SENDPACKET2(pPC, packet);
			}
			break;
#ifdef __ADD_WEDDING
		case WEDDING_MG_ADD:
			{
				// add by zjp 2008-12-15
				UINT8			nCounts			= 0;
				t_WeddingInfo	info[64]		= {0};

				GETVALUE(nCounts);
				if (nCounts > 64)		nCounts	= 64;
				if (nCounts > 0)
					GETDATA(info, sizeof(info[0]) * nCounts);

				CWeddingCH*		pWedding = NULL;
				for (UINT8 n = 0; n < nCounts; ++n)
				{
					if (info[n].uiWeddingID == 0)
						continue;
					pWedding		= new CWeddingCH;
					pWedding->m_uiWeddingID			= info[n].uiWeddingID;
					pWedding->m_uiCharID1			= info[n].uiCharID1;
					pWedding->m_uiCharID2			= info[n].uiCharID2;
					pWedding->m_uiCertificateCode	= info[n].uiCertificateCode;
					pWedding->m_tMarriageTime		= info[n].tMarriageTime;
					pWedding->m_tWeddingTime		= info[n].tWeddingTime;

					if (false == GetWeddingCHMgr()->Add(pWedding->m_uiWeddingID, pWedding))
					{
						delete pWedding;
						pWedding	= NULL;
					}
				}
			}
			break;
		case WEDDING_MG_REMOVE:
			{
				// add by zjp 2008-12-15
				UINT32		uiWeddingID;

				GETVALUE(uiWeddingID);
				GetWeddingCHMgr()->Delete(uiWeddingID);
			}
			break;
			//	½á»éÏûÏ¢È«·þÎñÆ÷¹ã²¥
		case MG_MARRIAGE_BROADCAST:
			{
				DBMARRIAGE		stDBMarriage;
				memset(&stDBMarriage, 0, sizeof(stDBMarriage));
				GETDATA(&stDBMarriage, sizeof(stDBMarriage));
				CPCMain::ProcessAndBroadCastMarriage(stDBMarriage);
			}
			break;
		case MG_DIVORCE_BROADCASE:
			{
				DBDIVORCE dbDivorce;
				memset(&dbDivorce, 0, sizeof(dbDivorce));
				GETDATA(&dbDivorce, sizeof(dbDivorce));
				CPCMain::ProcessAndBroadCastDivorce(dbDivorce);
			}
			break;
#endif
#ifdef _ADD_WEDDING
		case WEDDING_MG_REQUEST:
			{
				INSTANCE_ID			ActPCIID = 0;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
				char				szRcvCharName[LEN_NAME+1];			// ´ë»óÀÚÄ³¸¯ÅÍ¸í
				GLOBAL_STRING_ID	ErrorID = 0;						// ¿¡·¯¾ÆÀÌµð

				GETVALUE(ActPCIID);
				GETDATA(szRcvCharName, LEN_NAME+1);
				GETVALUE(ErrorID);

				CPC* pActPC = GetPCMgr()->Find(ActPCIID);
				CLTAutoPtr<CPC> apActPC(pActPC);
				if(!pActPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(WEDDING_MG_REQUEST) -- if(!pActPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, szRcvCharName = %s, ErrorID = %u \n", ActPCIID, szRcvCharName, ErrorID);
					SC_ERROR(szError);
					return;
				}

				CPCMain::SendPacket_WEDDING_SC_REQUEST(pActPC, szRcvCharName, WEDDING_TYPE_LOVE, ErrorID);
			}
			break;

		case WEDDING_MG_REQUEST_RECV:
			{
				UINT16				wActServerID;						// ¿äÃ»ÀÚ¼­¹ö¾ÆÀÌµð
				INSTANCE_ID			ActPCIID = 0;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
				INSTANCE_ID			RcvPCIID;							// ´ë»óÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð(´ë»óÀÚ¼­¹ö¿¡¼­ °Ë»ö¿ë)
				char				szActCharName[LEN_NAME+1];			// ¿äÃ»ÀÚÄ³¸¯ÅÍ¸í
				char				szRcvCharName[LEN_NAME+1];			// ´ë»óÀÚÄ³¸¯ÅÍ¸í
				 UINT8				ActGender;

				GETVALUE(wActServerID);
				GETVALUE(ActPCIID);
				GETVALUE(RcvPCIID);
				GETDATA(szActCharName, LEN_NAME+1);
				GETDATA(szRcvCharName, LEN_NAME+1);
				GETVALUE(ActGender);

				GLOBAL_STRING_ID	ErrorID = 0;						// ¿¡·¯¾ÆÀÌµð

				// ´ë»óÀÚÀÇ Á¤º¸¸¦ °¡Á®¿À°í ÆÀÃÊ´ë¸¦ ¹ÞÀ»¼öÀÖ´ÂÁö °Ë»ç
				CPC* pRcvPC = GetPCMgr()->Find(RcvPCIID);
				CLTAutoPtr<CPC> apRcvPC(pRcvPC);
				if(!pRcvPC)
				{
					ErrorID = 5013000; // GLOBAL_STRING_ID 5013000 : ## ´ÔÀ» Ã£À» ¼ö ¾ø½À´Ï´Ù.
					CPCMain::SendPacket_WEDDING_GM_REQUEST_RECV(wActServerID, ActPCIID, szRcvCharName, ErrorID);
					return;
				}

				// »óÅÂ °Ë»ç(Rcv)
				if(!pRcvPC->CheckDoing(DOING_PLAY))
				{
					ErrorID = DEFAULT_ERROR_ID_TARGET; // GLOBAL_STRING_ID 4000003 : »ó´ë¹æÀº ÇöÀç ±× ÀÏÀ» ÇÒ ¼ö ¾ø½À´Ï´Ù.
					CPCMain::SendPacket_WEDDING_GM_REQUEST_RECV(wActServerID, ActPCIID, szRcvCharName, ErrorID);
					return;
				}

				if(pRcvPC->IsBlock())
				{
					//[%s]´ÔÀº ±³Á¦ ½ÅÃ»À» ¹ÞÀ» ¼ö ¾ø´Â »óÅÂ ÀÔ´Ï´Ù.\n Àá½Ã ÈÄ¿¡ ´Ù½Ã ½ÅÃ»ÇÏ¼¼¿ä.
					CPCMain::SendPacket_WEDDING_GM_REQUEST_RECV(wActServerID, ActPCIID, szRcvCharName, 5208105); 
					return;
				}

				// Á×¾ú´ÂÁö °Ë»ç
				if(pRcvPC->IsDead())
				{
					//[%s]´ÔÀº ±³Á¦ ½ÅÃ»À» ¹ÞÀ» ¼ö ¾ø´Â »óÅÂ ÀÔ´Ï´Ù.\n Àá½Ã ÈÄ¿¡ ´Ù½Ã ½ÅÃ»ÇÏ¼¼¿ä.
					CPCMain::SendPacket_WEDDING_GM_REQUEST_RECV(wActServerID, ActPCIID, szRcvCharName, 5208105);
					return;
				}

				// ¿É¼Ç
				if(!pRcvPC->ActionRestrict_IsAllowed(SSO_REQ_LOVE))
				{
					ErrorID = 5208103; // GLOBAL_STRING_ID 5208103 : [%s]´ÔÀº ÀÌ¹Ì Â¦²áÀÌ ÀÖ´Â »ó´ë ÀÔ´Ï´Ù.
					CPCMain::SendPacket_WEDDING_GM_REQUEST_RECV(wActServerID, ActPCIID, szRcvCharName, ErrorID);
					return;
				}

				//ÀÌº°ÆÐ³ÎÆ¼
				if(CPCMain::CheckWeddingPartingTime(pRcvPC) > 0)
				{
					// GLOBAL_STRING_ID 5208108 : ´ë»óÀº ÀÌº° ÇÑÁö [%d] ±â°£ÀÌ Áö³ªÁö ¾Ê¾Æ ±³Á¦¸¦ ÇÒ ¼ö ¾ø´Â »óÅÂ ÀÔ´Ï´Ù.
					CPCMain::SendPacket_WEDDING_GM_REQUEST_RECV(wActServerID, ActPCIID, szRcvCharName, 5208108);
					return;
				}

				if(ActGender == pRcvPC->GetGender())
				{
					//°°Àº ¼ºº°ÀÇ Ä³¸¯ÅÍ¿¡°Ô´Â ±³Á¦¸¦ ½ÅÃ»ÇÒ ¼ö ¾ø½À´Ï´Ù.
					CPCMain::SendPacket_WEDDING_GM_REQUEST_RECV(wActServerID, ActPCIID, szRcvCharName, 5208106);
					return;
				}

				if(pRcvPC->GetWedding()->GetStatus() != WEDDING_STATUS_NONE)
				{
					// GLOBAL_STRING_ID 5208103 : [%s]´ÔÀº ÀÌ¹Ì Â¦²áÀÌ ÀÖ´Â »ó´ë ÀÔ´Ï´Ù.
					CPCMain::SendPacket_WEDDING_GM_REQUEST_RECV(wActServerID, ActPCIID, szRcvCharName, 5208103);
					return;
				}


				CPCMain::SendPacket_WEDDING_SC_REQUEST_RECV(pRcvPC, WEDDING_TYPE_LOVE, szActCharName);

			}
			break;
		case WEDDING_MG_RESPONSE:
			{
				UINT16					wActServerID;					// ¿äÃ»ÀÚ¼­¹ö¾ÆÀÌµð
				INSTANCE_ID				ActPCIID;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
				char					szActCharName[LEN_NAME+1];		// ¿äÃ»ÀÚÄ³¸¯ÅÍ¸í
				INSTANCE_ID				RcvPCIID;						// ´ë»óÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð(´ë»óÀÚ¼­¹ö¿¡¼­ °Ë»ö¿ë)
				CHARID					RcvCharID;						// ´ë»óÀÚÄ³¸¯ÅÍ¾ÆÀÌµð
				UINT16					wRcvServerID;					// ´ë»óÀÚ¼­¹ö¾ÆÀÌµð
				char					szRcvCharName[LEN_NAME+1];		// ´ë»óÀÚÄ³¸¯ÅÍ¸í
				UINT8					iAccept;						// ¼ö¶ô¿©ºÎ
				GLOBAL_STRING_ID		ErrorID;						// ¿¡·¯¾ÆÀÌµð

				GETVALUE(wActServerID);
				GETVALUE(ActPCIID);
				GETDATA(szActCharName, LEN_NAME+1);
				GETVALUE(wRcvServerID);
				GETVALUE(RcvPCIID);
				GETVALUE(RcvCharID);
				GETDATA(szRcvCharName, LEN_NAME+1);
				GETVALUE(iAccept);
				GETVALUE(ErrorID);

				if(0 == ErrorID) // ¼º°øÀÌ¸é
				{
					if(iAccept) //¼ö¶ôÀÌ¸é
					{
						CPC* pActPC = GetPCMgr()->Find(ActPCIID);
						CLTAutoPtr<CPC> apActPC(pActPC);
						if(!pActPC)
						{
							char szError[512] = {0,};
							sprintf(szError, "ispatchPacketChunk(WEDDING_MG_RESPONSE) -- if(!pActPC)\n");
							SC_ERROR(szError);
							sprintf(szError, "    szActCharName = %s, szRcvCharName = %s\n", szActCharName, szRcvCharName);
							SC_ERROR(szError);

							// ÇØ´ç Ä³¸¯ÅÍ¸íÀ» Ã£À» ¼ö ¾ø½À´Ï´Ù
							//CPCMain::SendPacket_WEDDING_GM_RESPONSE_RECV(pActPC, szRcvCharName, 5006000);
							return;
						}

						if(pActPC->GetWedding()->GetStatus() != WEDDING_STATUS_NONE)
						{
							// GLOBAL_STRING_ID 5208103 : [%s]´ÔÀº ÀÌ¹Ì Â¦²áÀÌ ÀÖ´Â »ó´ë ÀÔ´Ï´Ù.
							CPCMain::SendPacket_WEDDING_GM_RESPONSE_RECV(pActPC, szRcvCharName, 5208103);
							return;
						}

						// ely
						if(GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ELY) > 0 && pActPC->GetMoney() < GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ELY))
						{
							// »ó´ë¹æÀº ÇöÀç ±× ÀÏÀ» ÇÒ ¼ö ¾ø½À´Ï´Ù.(±âÈ¹ÀÚÇùÀÇ)
							CPCMain::SendPacket_WEDDING_GM_RESPONSE_RECV(pActPC, szRcvCharName, 4000003);
							return;
						}

						if(pActPC->IsBlock())
						{
							// »ó´ë¹æÀº ÇöÀç ±× ÀÏÀ» ÇÒ ¼ö ¾ø½À´Ï´Ù.
							CPCMain::SendPacket_WEDDING_GM_RESPONSE_RECV(pActPC, szRcvCharName, 4000003);
							return;
						}

						// item
						if(GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ITEM) > 0 && !CPCMain::CheckHaveItemInInventory(pActPC, GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ITEM), 1))
						{
							// »ó´ë¹æÀº ÇöÀç ±× ÀÏÀ» ÇÒ ¼ö ¾ø½À´Ï´Ù.(±âÈ¹ÀÚÇùÀÇ)
							CPCMain::SendPacket_WEDDING_GM_RESPONSE_RECV(pActPC, szRcvCharName, 4000003);
							return;
						}

						int iActDBPCDelItemCnt = 0;
						DBPCItem arrActDBPCDelItem[1]; // ¾ÆÀÌÅÛÀÌ ³ª´©¾îÁ³À»¶§¸¦ ´ëºñÇØ¼­ ÃÖ´ë°ªÀ¸·Î ¼³Á¤ÇÕ´Ï´Ù.
						ZeroMemory(arrActDBPCDelItem, sizeof(DBPCItem));

						TRASH_ITEM arrTrashItem[1];
						ZeroMemory(arrTrashItem, sizeof(TRASH_ITEM));


						//¾ÆÀÌÅÛ¼Òºñ
						if(GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ITEM) > 0)
						{
							iActDBPCDelItemCnt = 1;

							// »èÁ¦¾ÆÀÌÅÛÀÇ DBÁ¤º¸¸¦ ¼¼ÆÃÇÕ´Ï´Ù. ¾ÆÀÌÅÛ°Ë»ç, ½½·Ô°Ë»ç
							if(!CPCMain::MakeConsumptionItemForWedding(pActPC, GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ITEM), arrActDBPCDelItem, arrTrashItem))
							{
								char szError[512] = {0,};
								sprintf(szError, "ispatchPacketChunk(WEDDING_MG_RESPONSE) -- if(!MakeConsumptionItemForWedding())\n");
								SC_ERROR(szError);
								sprintf(szError, "    CharName = %s[%d], ConsumptionItemID = %d\n", pActPC->GetName(), pActPC->GetCharID(), GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ITEM));
								SC_ERROR(szError);
								
								// »ó´ë¹æÀº ÇöÀç ±× ÀÏÀ» ÇÒ ¼ö ¾ø½À´Ï´Ù.(±âÈ¹ÀÚÇùÀÇ)
								CPCMain::SendPacket_WEDDING_GM_RESPONSE_RECV(pActPC, szRcvCharName, 4000003);

								return;
							}

							if(0 >= pActPC->TrashItem(arrTrashItem[0].iContainerSlot.ContainerType, arrTrashItem[0].iContainerSlot.SlotIndex, arrTrashItem[0].iCount))
							{
								char szError[512] = {0,};
								sprintf(szError, "ispatchPacketChunk(WEDDING_MG_RESPONSE) -- if(0 >= pActPC->TrashItem()) *** Fatal Error ***\n");
								SC_ERROR(szError);
								sprintf(szError, "    CharName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
								SC_ERROR(szError);
						
								// »ó´ë¹æÀº ÇöÀç ±× ÀÏÀ» ÇÒ ¼ö ¾ø½À´Ï´Ù.(±âÈ¹ÀÚÇùÀÇ)
								CPCMain::SendPacket_WEDDING_GM_RESPONSE_RECV(pActPC, szRcvCharName, 4000003);
							}

						}

						__int64 iActGMoney = 0;

						//¿¤¸®¼Òºñ
						if(GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ELY) > 0)
						{
							iActGMoney = pActPC->GetMoney() - GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ELY);
							
							pActPC->SetMoney(iActGMoney);

							// money È¹µæ µ¿±âÈ­
							STATUS_CHANGE_EX tStatPack = {STATUS_EX_ELY,pActPC->GetMoney()};
							CPCMain::SendUpdateStatEx(pActPC,1,&tStatPack);
						}

						pActPC->SetBlock();

						pActPC->GetWedding()->InitInfo(WEDDING_TYPE_LOVE, szRcvCharName, RcvCharID);

						CPCMain::SendPacket_WEDDING_SD_RESPONSE(WEDDING_TYPE_LOVE, 0, pActPC, RcvCharID, szRcvCharName, iActGMoney, iActDBPCDelItemCnt, arrActDBPCDelItem, arrTrashItem);
					}
					else //°ÅÀýÀÌ¸é
					{
						CPC* pActPC = GetPCMgr()->Find(ActPCIID);
						CLTAutoPtr<CPC> apActPC(pActPC);
						if(!pActPC)
						{
							char szError[512] = {0,};
							sprintf(szError, "DispatchPacketChunk(WEDDING_MG_RESPONSE) -- if(!pRcvPC) \n");
							SC_ERROR(szError);
							sprintf(szError, "    RcvPCIID = %u, szActCharName = %s, ErrorID = %u \n", RcvPCIID, szActCharName, ErrorID);
							SC_ERROR(szError);
							return;
						}

						CPCMain::SendPacket_WEDDING_SC_RESPONSE(pActPC, szRcvCharName, WEDDING_TYPE_LOVE, 0, iAccept);						
					}
				}
				else //½ÇÆÐ
				{
					CPC* pRcvPC = GetPCMgr()->Find(RcvPCIID);
					CLTAutoPtr<CPC> apRcvPC(pRcvPC);
					if(!pRcvPC)
					{
						char szError[512] = {0,};
						sprintf(szError, "DispatchPacketChunk(WEDDING_MG_RESPONSE) -- if(!pRcvPC) \n");
						SC_ERROR(szError);
						sprintf(szError, "    RcvPCIID = %u, szActCharName = %s, ErrorID = %u \n", RcvPCIID, szActCharName, ErrorID);
						SC_ERROR(szError);
						return;
					}

					//±³Á¦¸¸ ¿ùµåº£ÀÌ½º
					CPCMain::SendPacket_WEDDING_SC_RESPONSE(pRcvPC, szActCharName, WEDDING_TYPE_LOVE, ErrorID);
				}

			}
			break;

		case WEDDING_MG_RESPONSE_RECV:
			{
				UINT16				wActServerID;						// ¿äÃ»ÀÚ¼­¹ö¾ÆÀÌµð
				INSTANCE_ID			ActPCIID = 0;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
				INSTANCE_ID			RcvPCIID;							// ´ë»óÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð(´ë»óÀÚ¼­¹ö¿¡¼­ °Ë»ö¿ë)
				char				szActCharName[LEN_NAME+1];			// ¿äÃ»ÀÚÄ³¸¯ÅÍ¸í
				char				szRcvCharName[LEN_NAME+1];			// ´ë»óÀÚÄ³¸¯ÅÍ¸í
				CHARID				iActCharID;							// ¿äÃ»ÀÚÄ³¸¯ÅÍ¾ÆÀÌµð
				GLOBAL_STRING_ID	ErrorID = 0;						// ¿¡·¯¾ÆÀÌµð
				UINT64				iWeddingID;

				GETVALUE(wActServerID);
				GETVALUE(ActPCIID);
				GETVALUE(RcvPCIID);
				GETDATA(szActCharName, LEN_NAME+1);
				GETDATA(szRcvCharName, LEN_NAME+1);
				GETVALUE(iActCharID);
				GETVALUE(ErrorID);
				GETVALUE(iWeddingID);

				CPC* pRcvPC = GetPCMgr()->Find(RcvPCIID);
				CLTAutoPtr<CPC> apRcvPC(pRcvPC);
				if(!pRcvPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(WEDDING_MG_RESPONSE) -- if(!pRcvPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    RcvPCIID = %u, szActCharName = %s, ErrorID = %u \n", RcvPCIID, szActCharName, ErrorID);
					SC_ERROR(szError);
					return;
				}

				if(0 == ErrorID)
				{
					pRcvPC->GetWedding()->SetID(iWeddingID);
					pRcvPC->GetWedding()->InitInfo(WEDDING_TYPE_LOVE, szActCharName, iActCharID);

					CPCMain::SendPacket_WEDDING_SC_RESPONSE(pRcvPC, szActCharName, WEDDING_TYPE_LOVE, ErrorID, 1);

					CPCMain::AddLovePointMax(pRcvPC, GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_LPM));

				}
				else
				{
					//±³Á¦»óÅÂ(WEDDING_STATUS_LOVE) ÀÎ°ÍÀ» ±³Á¦Àü»óÅÂ(WEDDING_STATUS_NONE)·Î ·Ñ¹é
					pRcvPC->GetWedding()->SetStatus(WEDDING_STATUS_NONE);

					CPCMain::SendPacket_WEDDING_SC_RESPONSE(pRcvPC, szActCharName, WEDDING_TYPE_LOVE, ErrorID);
				}

			}
			break;
		case WEDDING_MG_UPDATEMEMBER:
			{
				INSTANCE_ID			PCIID = 0;
				UINT16				iPartServerID = 0;

				GETVALUE(PCIID);
				GETVALUE(iPartServerID);

				CPC* pPC = GetPCMgr()->Find(PCIID);
				CLTAutoPtr<CPC> apPC(pPC);
				if(!pPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(WEDDING_MG_UPDATEMEMBER) -- if(!pPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    PCIID = %u, iPartServerID = %d\n", PCIID, iPartServerID);
					SC_ERROR(szError);
					return;
				}

				CPCMain::SendPacket_WEDDING_SC_UPDATEMEMBER(pPC, 0, iPartServerID, -1, -1);

			}
			break;
		case WEDDING_MG_PARTING:
			{
				CHARID			ActCharID;
				CHARID			PartCharID;	
				TIMESTAMP_STRUCT partingTime;

				GETVALUE(ActCharID);
				GETVALUE(PartCharID);
				GETDATA(&partingTime, sizeof(TIMESTAMP_STRUCT));

				CPC* pPC = GetPCMgr()->FindByCharID(PartCharID);
				CLTAutoPtr<CPC> apPC(pPC);
				if(!pPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(WEDDING_MG_PARTING) -- if(!pPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActCharID = %d PartCharID = %d\n", ActCharID, PartCharID);
					SC_ERROR(szError);
					return;
				}

				if(pPC->GetWedding()->GetStatus() == WEDDING_STATUS_NONE)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(WEDDING_MG_PARTING) -- if(pPC->GetWedding()->GetStatus() == WEDDING_STATUS_NONE)\n");
					SC_ERROR(szError);
					sprintf(szError, "    CharID = %d\n", pPC->GetCharID());
					SC_ERROR(szError);
					return;
				}

				//»ó´ë¹æÀÌ ¿þµù¾ÆÀÌÅÛÀ» °¡Áö°í ÀÖ´Ù¸é
				//¿þµù¾ÆÀÌÅÛÀÇ È¿°ú¸¦ ¹þ°ÜÁØ´Ù
				pPC->OffWeddingItemStatus(FIGURE_EQUIP);
				pPC->OffWeddingItemStatus(FIGURE_FASHION);

				pPC->GetWedding()->SetPartingTime(partingTime);

				CPCMain::SendPacket_WEDDING_SC_PARTING(pPC, 0);

				pPC->GetWedding()->InitInfo(WEDDING_TYPE_NONE);

				CPCMain::SendPacket_WEDDING_SC_INFO(pPC);
			}
			break;
		case WEDDING_MG_PARTLOGIN:
			{
				CHARID			ActCharID;
				CHARID			PartCharID;	

				GETVALUE(ActCharID);
				GETVALUE(PartCharID);

				CPC* pPC = GetPCMgr()->FindByCharID(PartCharID);
				CLTAutoPtr<CPC> apPC(pPC);
				if(!pPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(WEDDING_MG_PARTLOGIN) -- if(!pPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActCharID = %d PartCharID = %d\n", ActCharID, PartCharID);
					SC_ERROR(szError);
					return;
				}

				if(pPC->GetWedding()->GetStatus() == WEDDING_STATUS_NONE)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(WEDDING_MG_PARTLOGIN) -- if(pPC->GetWedding()->GetStatus() == WEDDING_STATUS_NONE)\n");
					SC_ERROR(szError);
					sprintf(szError, "    CharID = %d\n", pPC->GetCharID());
					SC_ERROR(szError);
					return;
				}

				if(pPC->GetWedding()->GetPartCharID() != ActCharID)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(WEDDING_MG_PARTLOGIN) -- if(pPC->GetWedding()->GetPartCharID() != ActCharID)\n");
					SC_ERROR(szError);
					sprintf(szError, "    CharID = %d\n", pPC->GetCharID());
					SC_ERROR(szError);
					return;
				}

				CPCMain::AddLovePointMax(pPC, GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOGIN_LP), true, true);
				
				//CPC* pPartPC = GetPCMgr()->FindByCharID(ActCharID);
				//CLTAutoPtr<CPC> apPartPC(pPartPC);

				//if(!pPartPC)
				//{
				//	CPCMain::SendPacket_WEDDING_GM_UPDATE_LPM(pPC->GetWedding()->GetID(), pPC, ActCharID, pPC->GetWedding()->GetLPM());
				//}

			}
			break;
		case WEDDING_MG_UPDATE_LPM:
			{
				CHARID			ActCharID;
				CHARID			PartCharID;	
				UINT8			iLv;
				int				iLPM;

				GETVALUE(ActCharID);
				GETVALUE(PartCharID);
				GETVALUE(iLv);
				GETVALUE(iLPM);

				CPC* pPC = GetPCMgr()->FindByCharID(PartCharID);
				CLTAutoPtr<CPC> apPC(pPC);
				if(!pPC)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(WEDDING_MG_PARTLOGIN) -- if(!pPC) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActCharID = %d PartCharID = %d\n", ActCharID, PartCharID);
					SC_ERROR(szError);
					return;
				}

				if(pPC->GetWedding()->GetStatus() == WEDDING_STATUS_NONE)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(WEDDING_MG_PARTLOGIN) -- if(pPC->GetWedding()->GetStatus() == WEDDING_STATUS_NONE)\n");
					SC_ERROR(szError);
					sprintf(szError, "    CharID = %d\n", pPC->GetCharID());
					SC_ERROR(szError);
					return;
				}

				if(pPC->GetWedding()->GetPartCharID() != ActCharID)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(WEDDING_MG_PARTLOGIN) -- if(pPC->GetWedding()->GetPartCharID() != ActCharID)\n");
					SC_ERROR(szError);
					sprintf(szError, "    CharID = %d\n", pPC->GetCharID());
					SC_ERROR(szError);
					return;
				}

				pPC->GetWedding()->SetLv(iLv);
				STATUS_CHANGE tStat = {STATUS_LOVE_LV, pPC->GetWedding()->GetLv()};
				CPCMain::SendUpdateStat (pPC, 1, &tStat, false);

				pPC->GetWedding()->SetLPM(iLPM);
				STATUS_CHANGE tStat1 = {STATUS_LOVE_POINT_MAX, pPC->GetWedding()->GetLPM()};
				CPCMain::SendUpdateStat (pPC, 1, &tStat1, false);


			}
			break;
#endif
		default:
			DebugPrint(">>>[%d][%d][%d] \n",msg.GetLength(),msg.GetKey(),msg.GetPacketID());
			break;
		}
}
