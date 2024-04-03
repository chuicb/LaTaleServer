// DefaultServerDefines.h

#pragma once

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// VERSION = 0.9 : 2006/06/20	: Packet Procedure + PacketMsg + PacketMsgQueue 관련 부분 대대적인 수정
// VERSION = 0.1 : created
//
#define ENGINE_VERSION_MAJOR	0
#define ENGINE_VERSION_MINOR	9


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Server Ports
//
#define DEFAULT_LOGIN_SERVER_PORT	10000
#define DEFAULT_MGMT_SERVER_PORT	10001
#define DEFAULT_TOOL_SERVER_PORT	9001
#define DEFAULT_LOBBY_SERVER_PORT	10002
#define DEFAULT_GAME_SERVER_PORT	10003
#define DEFAULT_BAY_SERVER_PORT	10004
#define DEFAULT_ROOM_SERVER_PORT	10006

#define DEFAULT_AS_SERVER_PORT		10005

#define DEFAULT_CM_SERVER_PORT		10001	// MS와는 동일 컴퓨터상에 있지 않을 것임
#define DEFAULT_MW_SERVER_PORT		10002	// LBS와는 동일 컴퓨터상에 있지 않을 것임



////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// ETC
//
#define MAX_PACKET_PROC		2048

// MGMT 서버와 연동
//#define _MGMT_CONNECT			1

// new/delete 대신 자체 구현한 메모리풀 사용
//#define _USE_MEM_POOL_			1

// CStaticManager<T,KEYTYPE> 클래스에서 최대로 관리될 수 있는 한계값을 설정
#define MAX_ITEMS_FOR_STATICMANAGER		5000


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// GET DATA
//
#define DECLARE_VAR(TYPE,VAR,LEN) TYPE VAR[LEN+1]; memset(VAR,0,sizeof(VAR))
#define DECLARE_STRUCT(TYPE,VAR) TYPE VAR; memset(&VAR,0,sizeof(VAR))

//#define GETVALUE(X) memcpy(&X,pBuffer,sizeof(X)); pBuffer+=sizeof(X)
//#define GETDATA(X,LEN) memcpy(X,pBuffer,LEN); pBuffer+=LEN

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// DISTANCE
//
#define GETDISTANCE2(x1,y1,x2,y2) ((x2-x1)*(x2-x1)+(y2-y1)*(y2-y1))
#define GETDISTANCE(x1,y1,x2,y2) (sqrt((double)GETDISTANCE2(x1,y1,x2,y2)))


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Packet Send
//

#define SENDPACKET_PLAINTEXT(X) CIOCPThread2::SendPacket_PlainText(pSessionContext,X.GetBuffer(),X.GetLength())

///modify by chenhao 08.9.1
#define SENDPACKET_WITH_SENDQUEUE_BEGIN(PACKETID)		{CPacketComposer packet; packet.Init(PACKETID);{
#define SENDPACKET_WITH_SENDQUEUE_END(SESSIONCONTEXT)	CIOCPThread2::SendQueue_Append(SESSIONCONTEXT,packet.GetBuffer(),packet.GetLength(),true);}}

//#define SENDPACKET_WITH_SENDQUEUE_BEGIN(PACKETID)		{CPacketComposer2 packet;if(packet.Init(PACKETID)){
//#define SENDPACKET_WITH_SENDQUEUE_END(SESSIONCONTEXT)	CIOCPThread2::SendQueue_Append(SESSIONCONTEXT,packet.GetIOContext(),true);}}

#define SENDPACKET(X) CIOCPThread2::SendPacket_Into_SendQueue(pSessionContext,X.GetBuffer(),X.GetLength())
#define SENDPACKET_3(SESSIONCONTEXT,X,Y) CIOCPThread2::SendPacket_Into_SendQueue(SESSIONCONTEXT,X,Y)

class CPacketComposer2;

#define SENDPACKET2MW_BEGIN(PACKETID)		{CPacketComposer2 packet;if(packet.Init(PACKETID)){
#define SENDPACKET2MW_END()					g_Connector2MW.AddSendQueue(packet.GetIOContext());}}

