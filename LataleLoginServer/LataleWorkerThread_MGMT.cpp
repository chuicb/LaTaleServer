// LataleWorkerThread_MGMT.cpp

#include "stdafx.h"
#include "ServerMainThread.h"

extern SERVER_ID g_ServerID;
extern WORLD_ID	g_WorldID;
extern string g_sServerLocalIP;
extern string g_sServerPublicIP;
extern SERVER_PORT g_ServerPort;


// MS 로부터 등록할 것을 요청 받음
DEFINE_PACKET_PROC(MG_REGISTER_SERVER_REQ)
{
	SERVER_INFO serverInfo = {0,};

	serverInfo.worldID = g_WorldID;
	serverInfo.serverID = g_ServerID;
	_tcsncpy(serverInfo.localIP,g_sServerLocalIP.c_str(),LEN_IP);
	_tcsncpy(serverInfo.publicIP,g_sServerPublicIP.c_str(),LEN_IP);
	serverInfo.port = g_ServerPort;

	_stprintf(serverInfo.name,"LS_%02d",g_ServerID);

	serverInfo.maxUsers = 0;
	serverInfo.curUsers = 0;
	serverInfo.serverType = PEERTYPE_SERVER_LS;
	serverInfo.optionFlags = 0;

	CPacketComposer packet(GM_REGISTER_SERVER);
	packet.PushBack(&serverInfo,sizeof(SERVER_INFO));
	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(PROTOCOL_CS_START_RES)
{
	GLOBAL_STRING_ID itemID = DEFAULT_ERROR_ID;
	UINT8	uiStartDataLen = 0;
	GETVALUE(uiStartDataLen);
	//
	//#ifdef _USING_NPROTECT
	//
	//	if(g_iCheckNProtectAuthAnswer)
	//	{
	//		GG_AUTH_DATA authData = {0,};
	//
	//		itemID = 7000004;
	//
	//		if(uiStartDataLen == sizeof(GG_AUTH_DATA))
	//		{
	//			GETDATA(&authData,sizeof(GG_AUTH_DATA));
	//#if 0		
	//			//if(pSessionContext && pSessionContext->pCSA)
	//			//{
	//			//	pSessionContext->pCSA->m_AuthAnswer = authData;
	//			//	DWORD dwRet = pSessionContext->pCSA->CheckAuthAnswer();
	//			//	if(dwRet == 0)
	//			//	{
	//			//		// success
	//			//		itemID = 0;
	//			//	}
	//			//}
	//#else
	//			if(pSessionContext)
	//			{
	//				pSessionContext->csa.m_AuthAnswer = authData;
	//				DWORD dwRet = pSessionContext->csa.CheckAuthAnswer();
	//				if(dwRet == 0)
	//				{
	//					// success
	//					itemID = 0;
	//				}
	//			}
	//#endif
	//
	//		}
	//	}
	//	else
	//	{
	//		itemID = 0;
	//	}
	//#else
	itemID = 0;
	//#endif

	SENDPACKET_WITH_SENDQUEUE_BEGIN(PROTOCOL_SC_START)
		packet << itemID;
	SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
}
DEFINE_PACKET_END()
