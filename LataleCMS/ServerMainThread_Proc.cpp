// LataleWorkerThread_Proc.cpp

#include "stdafx.h"

#include "IOCPThread2.h"
#include "ServerMainThread.h"

#include "LT_Error.h"

#include "PacketID4GM.h"

#include "../OSPAPI/OSPAPI.h"
#include "../OSPAPI/OSPPacket4Log.h"
#include "../OSPAPI/OSPLogConnector.h"

extern SERVER_ID g_ServerID;
extern WORLD_ID	g_WorldID;
extern string g_sServerLocalIP;
extern string g_sServerPublicIP;
extern SERVER_PORT g_ServerPort;

extern bool g_bUseEncryption;

bool SendMsg(CSessionContext* pSessionContext,enum BROADCAST_SCOPE scope,TCHAR* pszMsg,TCHAR* pszReceiverName);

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
	serverInfo.serverType = SERVERTYPE_LOGIN;
	serverInfo.optionFlags = 0;

	CPacketComposer packet(GM_REGISTER_SERVER);
	packet.PushBack(&serverInfo,sizeof(SERVER_INFO));

	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(CHAT_CS_MSG)
{
	enum BROADCAST_SCOPE	scope;				// 브로드캐스팅 범위
	UINT32			destination;				// 대상(CHARID,partyID,channelID,worldID)
	UINT8			len;						// 메세지 길이
	UINT8			nCharName = 0;

	DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);
	DECLARE_VAR(TCHAR,szReceiverName,LEN_NAME);

	GETVALUE(scope);
	GETVALUE(destination);
	GETVALUE(len);

	BETWEEN(0,len,MAX_CHATMSG_LEN);
	if(len <= 0) 
		return;

	GETDATA(&szMsg,len);

	Trim(szMsg);

	if(_tcslen(szMsg) < 1) 
		return;

	if(scope == SCOPE_WHISPER)
	{
		GETVALUE(nCharName);
		BETWEEN(0,nCharName,MAX_CHATMSG_LEN);
		if(nCharName < 1)
			return;

		GETDATA(&szReceiverName,nCharName);
	}

	SendMsg(pSessionContext,scope,szMsg,szReceiverName);
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(MSG_CS_NOTICE)
{
	RESULTCODE		resultCode = LT_NO_ERROR;
	UINT8			displayTime = 0;			// 0(forever), sec
	UINT8			optionFlags = 0;			// reserved. display 효과 용도(캄박임,칼라,...)
	UINT16			len = 0;					// 메세지 길이
	TCHAR			szMsg[MAX_CHATMSG_LEN+1];	// 메세지

	memset(&szMsg,0,sizeof(szMsg));

	GETVALUE(displayTime);
	GETVALUE(optionFlags);
	GETVALUE(len);
	if(len > 0) 
		GETDATA(&szMsg,len);

	CPacketComposer2 packet;
	packet.Init(MSG_SC_NOTICE);
	if(resultCode == LT_NO_ERROR && len > 0)
	{
		packet << resultCode << displayTime << optionFlags << len;
		packet.PushBack(szMsg,(USHORT)len);

#if 0
		//GetPCMgr()->BroadcastPacket(packet);
#else
		CIOCPThread2::SendPacketChunk(pSessionContext,&packet,g_bUseEncryption);
#endif

	}
}
DEFINE_PACKET_END()


bool SendMsg(CSessionContext* pSessionContext,enum BROADCAST_SCOPE scope,TCHAR* pszMsg,TCHAR* pszReceiverName)
{
	GLOBAL_STRING_ID uiGlobalStringID = 0;			// for error or notice string

	TCHAR* pszSenderName = "Sender";
	UINT8 nMsg = (UINT8)min(MAX_CHATMSG_LEN,_tcslen(pszMsg));
	UINT8 uiSender = (UINT8)min(LEN_NAME,_tcslen(pszSenderName));
	UINT8 uiReceiver = 0;
	if(pszReceiverName && pszReceiverName[0] != '\0')
		uiReceiver = (UINT8)min(LEN_NAME,_tcslen(pszReceiverName));

	// 채팅 메세지 준비
	//{
		UINT8 uiFontColor = 0;		// 기본설정  CHAT_COLOR.LDT::ItemID
		UINT8 uiOptions = 0;

#if 1
		CPacketComposer2 packet;
		packet.Init(CHAT_SC_MSG);
#else
		CPacketComposer packet(CHAT_SC_MSG);
#endif
		packet << uiGlobalStringID;
		if(nMsg > 0)
		{
			packet << (BROADCAST_SCOPE) scope;
			packet << uiFontColor << uiOptions;
			packet << nMsg;										// 메세지 정보
			packet.PushBack(pszMsg,(USHORT)nMsg);

			//packet << pActor->GetGUID();						// 송신자 정보
			//packet << uiSender;
			//packet.PushBack(pszSenderName,(USHORT)uiSender);
		}
		else
		{
			return false;
		}
	//}

	switch(scope) 
	{
		case SCOPE_AROUNDREGION:	// 일반 메세지. 주위 브로드캐스팅 영역내
			break;
		case SCOPE_FRIENDLIST:		// 친구 목록상의 모든 유저				: 동일 채널내로 한정
			{		
			}
			break;
		case SCOPE_TEAM:			// 팀									: 동일 채널내로 한정
			{
			}
			break;
		case SCOPE_BROADCAST:
		case SCOPE_CHANNEL:			// 특정 채널내의 모든 유저				: 채널내
			break;
		case SCOPE_WHISPER:			// 특정 유저(귓속말)					: 월드내로 한정
			{
				COSPPacket4Log log;
				log.SetCommand(LOG_SAY);

				{
					TCHAR szMsg[65] = {0,};
					int len = min(nMsg,64);
					_tcsncpy(szMsg,pszMsg,len);
					log.PushBack(szMsg);
				}
				log.Finalize();
			}
			break;
		case SCOPE_WORLD:			// 특정 월드내의 모든 유저				: 월드내
			{
			}
			break;
		case SCOPE_NOTICE:					// 공지사항. 특정 월드내의 모든 유저(GM Only)	: 월드내
			break;
		case SCOPE_SYSTEMMSG:
			break;
		default:
			break;
	}

	CIOCPThread2::SendPacketChunk(pSessionContext,&packet,g_bUseEncryption);

	return true;
}
