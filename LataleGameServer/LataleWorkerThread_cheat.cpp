// LataleWorkerThread_cheat.cpp

#include "stdafx.h"
#include "LataleGameLogicThread.h"

#include "pc.h"
#include "PCManager.h"

#include "pcMain.h"

#include "../LataleCheatSystem/SPCommandDef.h"
#include "../LataleCheatSystem/CheatCommandManager.h"

#include "Connector2OSP.h"
#include "ConnectorGS2MS.h"

#include "ServerStatisticsManager.h"
#include "../Common/ServerStatistics.h"
#include "../LataleGameLogic/IndunManager.h"
#include "../LataleGameLogic/PVPIndunManager.h"
#include "../LataleGameLogic/ItemUpgradeInfoManager.h"


extern CConnector2OSP g_Connector2OSP;
extern CConnectorGS2MS g_Connector2MS;

extern string g_sMS_IP;
extern SERVER_PORT g_usMS_Port;

extern SERVER_ID g_ServerID;
extern float g_fFPS_Tm;
extern float g_fFPS_Tdb;

extern UINT16	g_uiVersionMajor;
extern UINT16	g_uiVersionMinor;
extern int		g_iOSPCashShopMode;

extern int		g_iServerType;

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

bool CheckIPAddressForCheatCommand(CPC* pPC,CSessionContext* pSessionContext);

// Target의 위치 재지정 (위프됨)
// 
DEFINE_PACKET_PROC2(CHEAT_CS_SETPOSITION,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	RESULTCODE resultCode	= LT_NO_ERROR;

	DECLARE_VAR(TCHAR,charName,MAX_LEN_NAME);
	//TCHAR			charName[LEN_NAME] = {0,};
	LT_POSITION		posInfo = {0,};

	GU_ID			targetGlobalID;
	UINT64			uiCommandBuf;

	GETDATA(&charName,sizeof(TCHAR)*LEN_NAME);
	GETDATA(&posInfo,sizeof(LT_POSITION));


	CPC* pTarget= GetPCMgr()->Find(charName);
	CLTAutoPtr<CPC> apPC2(pTarget);

	if(pTarget)
	{
		targetGlobalID = pTarget->GetGUID();

		uiCommandBuf = 0;
		unsigned int iResultEnableList = ACTION_MOVE_DROP;/*,iResultDisableList = 0*/;

		pTarget->SetAction(iResultEnableList);

		pTarget->GetCoordPhysics()->SetPosX(posInfo.fPosX);
		pTarget->GetCoordPhysics()->SetPosY(posInfo.fPosY);
		pTarget->GetCoordPhysics()->SetDirection((FACING)posInfo.eFacing);
	}
	else
	{
		ErrorLog("Not found charName=[%s]\n",charName);
		resultCode = LT_ERROR_FAILED;
	}

	// Target의 위치 재지정 (위프됨)
	CPacketComposer packet(ACTION_SC_COMMAND);
	packet << resultCode;
	if(resultCode == LT_NO_ERROR)
	{
		unsigned int uiSeqIndex = 0;
		packet << targetGlobalID << uiCommandBuf << uiSeqIndex;
		packet.PushBack(&posInfo,sizeof(LT_POSITION));
	}
	SENDPACKET2(pPC,packet);

	if(resultCode == LT_NO_ERROR)
	{
		CPCMain::SendPacketToAroundRegions(pPC,packet,pPC->GetID());
	}
}
DEFINE_PACKET_END()



//Cheat Command Format
//
//	<Cheat Command>	::= <Command>{<whitespace>|<comma>}<ParameterList>
//	<ParamterList>	::= <Param1>[{<whitespace>|<comma>}<ParameterList>]
//
DEFINE_PACKET_PROC2(CHEAT_CS_COMMAND,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT8	uiLen;
	DECLARE_VAR(CHAR,szCheatCmd,CHEAT_STRING_MAX);

	GETVALUE(uiLen);
	uiLen = (UINT8)min(uiLen,CHEAT_STRING_MAX);

	GETDATA(&szCheatCmd,uiLen);


	// Cheat Command를 내부 IP(192.* , 172.*, 10.*,127.0.0.1, ...) 만 사용토록 제한
	if(!pSessionContext || !CheckIPAddressForCheatCommand(pPC,pSessionContext))
	{
		return;
	}

	// permission 확인
	//{
		if(!pPC->CheckPermission(CHEAT_CS_COMMAND))
		{
			TCHAR* pszMsg = "NO PERMISSION";
			CPCMain::SendMsg(pPC,SCOPE_SYSTEMMSG,pszMsg);
			return;
		}
	//}

	if(!GetCheatCommandManager()->DispatchCommand(szCheatCmd,pPC->GetID(),pPC->GetPermission()))
	{
		//TCHAR* pszMsg = "NO CHEAT!!! ^^";
		//CPCMain::SendMsg(pPC,SCOPE_SYSTEMMSG,pszMsg);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(CHEAT_CS_CHANGE_CHANNEL,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	SERVER_ID	DstServerID;
	GETVALUE(DstServerID);


	// Cheat Command를 내부 IP(192.* , 172.*, 10.*,127.0.0.1, ...) 만 사용토록 제한
	if(!pSessionContext || !CheckIPAddressForCheatCommand(pPC,pSessionContext))
	{
		return;
	}

	// permission 확인
	//{
	if(!pPC->CheckPermission(CHEAT_CS_COMMAND))
	{
		TCHAR* pszMsg = "NO PERMISSION";
		CPCMain::SendMsg(pPC,SCOPE_SYSTEMMSG,pszMsg);
		return;
	}
	//}

	// 2007.07.12 dhpark 인던서버면 포탈시 목표지가 자신의 현재스테이지와 틀리면 인던아웃임. 이 로직으로 변경
	if(PEERTYPE_SERVER_IDS == g_iServerType)
	{
		CIndun* pIndun = GetIndunMgr()->Find(pPC->GetIndunID());
		if(pIndun && INDUN_TYPE_CHATROOM == pIndun->GetType())
		{
			CChatRoomIndun *pChatRoomIndun = NULL;
#ifdef __TEST_CASTING
			pChatRoomIndun = dynamic_cast<CChatRoomIndun*>(pIndun);
#else
			pChatRoomIndun = static_cast<CChatRoomIndun*>(pIndun);
#endif
			if(pChatRoomIndun)
			{
				CPCMain::CHATROOM_Out_Processing(pPC, 0, pIndun);
			}
		}
		else
		{
			CPCMain::SendPacket_INDUN_SC_OUT(pPC);
		}
	}
	else if(PEERTYPE_SERVER_PS == g_iServerType)
	{
		CPCMain::SendPacket_INDUN_SC_OUT(pPC);
	}
	else
	{
		CPCMain::SendPacket_MGMT_GM_BOOKING(pPC, DstServerID);
	}

}
DEFINE_PACKET_END()

//#if 0
//bool CheckIPAddressForCheatCommand(CPC* pPC,CSessionContext* pSessionContext)
//{
//	struct sockaddr_in* pPeer;
//	struct sockaddr peerName;
//	int nameLen = sizeof(struct sockaddr);
//	getpeername(pSessionContext->GetSocketHandle(),&peerName,&nameLen);
//	pPeer = (struct sockaddr_in*)&peerName;
//
//	// 차후 filtering.txt로 이전
//	TCHAR* pszMsg = "INVALID IP_ADDR";
//	switch(pPeer->sin_addr.S_un.S_un_b.s_b1)
//	{
//		case 10:
//		case 172:
//		case 192:
//			// continue;
//			break;
//		case 168:
//			if(pPeer->sin_addr.S_un.S_un_b.s_b2 == 126 && pPeer->sin_addr.S_un.S_un_b.s_b3 == 19)			// Actoz IP
//			{
//				// continue;
//			}
//			else
//			{
//				CPCMain::SendMsg(pPC,SCOPE_SYSTEMMSG,pszMsg);
//				return false;
//			}
//			break;
//		case 127:
//			if(pPeer->sin_addr.S_un.S_un_b.s_b2 == 0 && pPeer->sin_addr.S_un.S_un_b.s_b3 == 0  && pPeer->sin_addr.S_un.S_un_b.s_b4 == 1)		// 127.0.0.1 (localhost)
//			{
//				// continue;
//			}
//			else
//			{
//				CPCMain::SendMsg(pPC,SCOPE_SYSTEMMSG,pszMsg);
//				return false;
//			}
//			break;
//		default:
//			CPCMain::SendMsg(pPC,SCOPE_SYSTEMMSG,pszMsg);
//			return false;
//	}
//
//	return true;
//}
//
//#else

// IPFiltering.ini [cheat_allowed] 적용 버전
#include "IPFilteringList.h"

CIPFilteringList g_IPFilteringList;

bool CheckIPAddressForCheatCommand(CPC* pPC,CSessionContext* pSessionContext)
{
	TCHAR* pszMsg = "INVALID IP_ADDR";

	if(!g_IPFilteringList.IsCheatAllowed(pSessionContext->GetIP()))
	{
		CPCMain::SendMsg(pPC,SCOPE_SYSTEMMSG,pszMsg);
		return false;
	}

	return true;
}

//#endif