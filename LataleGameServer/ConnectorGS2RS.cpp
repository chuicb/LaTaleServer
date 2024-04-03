// ConnectorGS2RS.cpp

#include "StdAfx.h"
#include "ConnectorGS2RS.h"

#include "../Common/ServerStatisticsDefines.h"

//#include "WaitingListManager.h"		// 수정 필요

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

#include "LTAutoPtr.h"
#include "EntityFactory.h"

#include "ChatRoom_Object.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

//extern RESULTCODE CheckVacancy();
//extern WORLD_ID g_WorldID;
//extern SERVER_ID g_ServerID;
extern float g_fFPS_Tm;
extern float g_fFPS_Tdb;

extern string g_sServerName;
extern int g_iServerType;
extern int g_iOSPCashShopMode;
extern DWORD g_dwMaxClientCounts;


extern CPacketProcManager<LPPACKET_PROC> g_ProcMgr;
////////////////////////////////////////////////////////////////////////////////
// CALLBACK

////////////////////////////////////////////////////////////////////////////////
// members

CConnectorGS2RS::CConnectorGS2RS(void) : m_usServerID(0)
{
	m_usWorldID = 0;
	memset(&m_szLocalIP,0,sizeof(m_szLocalIP));
	memset(&m_szPublicIP,0,sizeof(m_szPublicIP));
	m_usPort = 0;
	m_iServerType = 0;
}

CConnectorGS2RS::~CConnectorGS2RS(void)
{
}

bool CConnectorGS2RS::Init()
{
	m_usWorldID = 0;
	m_usServerID = 0;
	memset(&m_szLocalIP,0,sizeof(m_szLocalIP));
	memset(&m_szPublicIP,0,sizeof(m_szPublicIP));
	m_usPort = 0;

	m_iServerType = g_iServerType;

	RegisterFunction();

	SetDispathFunc(CConnectorGS2RS::DispatchPacketChunk);

	return CConnector::Init();
}

bool CConnectorGS2RS::Exit()
{
	CConnector::Exit();
	return true;
}

void CConnectorGS2RS::RegisterFunction()
{
	REGISTER_RSPACKET_PROC(RG_REGISTER_SERVER);
	REGISTER_RSPACKET_PROC(CHATROOM_RG_ROOMINFO_CHECK);
//	REGISTER_RSPACKET_PROC(CHATROOM_RG_RESERVE);
	REGISTER_RSPACKET_PROC(CHATROOM_RG_RESULT);
	REGISTER_RSPACKET_PROC(CHATROOM_RG_MODIFY);
//	REGISTER_RSPACKET_PROC(CHATROOM_RG_OUT);
//	REGISTER_RSPACKET_PROC(CHATROOM_RG_INVITE);
	REGISTER_RSPACKET_PROC(CHATROOM_RG_ROOMLIST);
	REGISTER_RSPACKET_PROC(CHATROOM_RG_USERLIST);
	REGISTER_RSPACKET_PROC(CHATROOM_RG_OBJECT);
	REGISTER_RSPACKET_PROC(CHATROOM_RG_OBJECT_MODIFY);
	REGISTER_RSPACKET_PROC(CHATROOM_RG_OBJECT_DESTROY);
}

void CConnectorGS2RS::SetServerInfo(USHORT wid,USHORT sid,TCHAR* pszLocalIP,TCHAR* pszPublicIP,USHORT uiPort,int iServerType)
{
	m_usWorldID = wid;
	m_usServerID = sid;
	_tcsncpy(m_szLocalIP,pszLocalIP,LEN_IP);
	_tcsncpy(m_szPublicIP,pszPublicIP,LEN_IP);
	m_usPort = uiPort;
	m_iServerType = iServerType;
}

int CConnectorGS2RS::OnConnect(DWORD Event)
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

	CPacketComposer packet(GR_REGISTER_SERVER);
	packet.PushBack(&serverInfo,sizeof(SERVER_INFO));

	if(!SendBufferEx(packet.GetBuffer(),packet.GetLength()))
	{
		return -1;
	}

	return 0;
}

int CConnectorGS2RS::OnClose(DWORD dwEvent)
{
	return CConnector::OnClose(dwEvent);
}

void CConnectorGS2RS::DispatchPacketChunk(CPacketMsg* pPacketMsg,LPVOID pThis)
{
	if(!pPacketMsg)
	{
		assert(pPacketMsg);
		return;
	}

	CConnectorGS2RS* pConnector = (CConnectorGS2RS*) pThis;

	CPacketMsg msg = *pPacketMsg;
//	TCHAR* pBuffer = (TCHAR*)msg.GetReadPoint();
	TCHAR* pBuffer = (TCHAR*)pPacketMsg->GetReadPoint();
	CSessionContext* pSessionContext = NULL;
	LPPACKET_PROC pPacketProc = g_ProcMgr.FindProc(pPacketMsg->GetPacketID());
	if(pPacketProc)
	{
		pPacketProc(pThis,pSessionContext,pPacketMsg);
	}
	else
	{
		DebugPrint(">>>[%d][%d][%d] \n",msg.GetLength(),msg.GetKey(),msg.GetPacketID());
	}

	return;

}


///////////////////////////////////////////////////////////////////////////////
// User Defined function
///////////////////////////////////////////////////////////////////////////////

DEFINE_PACKET_PROC3(RG_REGISTER_SERVER)
{
	RESULTCODE resultCode = LT_NO_ERROR;
	GETVALUE(resultCode);

	CConnectorGS2RS* pConnector = (CConnectorGS2RS*) pThis;

	if(resultCode == LT_NO_ERROR)
	{
		DebugPrint(">>> RG_CONNECT(%d) : ConnectGS2RS() success!!!\n",resultCode);

		//-- LDT 로부터 읽어 들인 Global Sys Data 전송... Room Sv 는 LDT 로딩이 없음..
		CPacketComposer packet1(CHATROOM_GR_DEFINE);
		if(0 >= GET_GLOBAL_VALUE(LOGIC_VALUE_CHATROOM_MAXNUM_INROOM))
			packet1 << CHATROOM_MAX_MEMBER_IN_ROOM;
		else
			packet1 << GET_GLOBAL_VALUE(LOGIC_VALUE_CHATROOM_MAXNUM_INROOM);
		if(0 >= GET_GLOBAL_VALUE(LOGIC_VALUE_CHATROOM_MAXNUM_INTYPESEARCH))
			packet1 << CHATROOM_MAX_USER_TYPESEARCH;
		else
			packet1 << GET_GLOBAL_VALUE(LOGIC_VALUE_CHATROOM_MAXNUM_INTYPESEARCH);
		pConnector->SendBufferEx(packet1.GetBuffer(),packet1.GetLength());
		//--
		//PC 목록 재전송
		//{
		// ChatRoomServer에 접속한뒤 바로 유저리스트정보를 송신합니다.
		STL_PCBasicInfoList stlPCBasicInfoList;
		GetPCMgr()->GetPCBasicInfoList(stlPCBasicInfoList);

		int iCount = 0;

		CHARACTER_BASICINFO arrUser[USER_MAX_PERPACKET];
		for(STL_PCBasicInfoList_i it = stlPCBasicInfoList.begin(); it != stlPCBasicInfoList.end(); ++it)
		{
			//
			CPC* pPC = GetPCMgr()->FindByCharID((*it).uiCharID);
			CLTAutoPtr<CPC> apPC(pPC);
			// 2008.03.24 by Hoony0109 대화방 서버에 Online User List 에 추가하도록 정보 전송. (대화방 사용에 체크한 대상만)
			if(pPC->ActionRestrict_IsAllowed(SSO_REQ_CHATROOM_UNUSED) && !pPC->CheckPermission(CHEAT_CS_COMMAND))
				arrUser[iCount++] = (*it);

			if(USER_MAX_PERPACKET <= iCount)
			{
				// 패킷당 최대수가 되었을때 송신
				CPacketComposer packet2(CHATROOM_GR_USER_REGISTER);
				packet2 << iCount;
				for(int i=0; i<iCount; i++)
				{
					packet2.PushBack(&arrUser[i], sizeof(CHARACTER_BASICINFO));
				}
				pConnector->SendBufferEx(packet2.GetBuffer(),packet2.GetLength());
				iCount = 0;
			}
		}

		// 남은 데이터를 송신
		if(0 < iCount)
		{
			CPacketComposer packet3(CHATROOM_GR_USER_REGISTER);
			packet3 << iCount;
			for(int i=0; i<iCount; i++)
			{
				packet3.PushBack(&arrUser[i], sizeof(CHARACTER_BASICINFO));
			}
			pConnector->SendBufferEx(packet3.GetBuffer(),packet3.GetLength());
		}	
		//}

		//인던입장정보 재전송
		//{
		if(PEERTYPE_SERVER_IDS == g_iServerType)
		{
			STL_IndunList* pIndunList = NULL;
#ifdef __ADD_CHATROOM
			pIndunList = GetIndunMgr()->GetIndunList();
			if(!pIndunList)
			{
				char szError[512] = {0,};
				sprintf(szError, "DispatchPacketChunk(RG_REGISTER_SERVER) -- if(!pIndunList) \n");
				SC_ERROR(szError);
				return;
			}
			if(pIndunList->empty()) return;

			iCount = 0;
			CHATROOM_INFO arrRoomInfo[USER_MAX_PERPACKET];
			CHATROOM_OBJECT arrObject[USER_MAX_PERPACKET];
			for(STL_IndunList_i it = pIndunList->begin(); it!=pIndunList->end(); ++it)
			{
				CIndun* pIndun = NULL;
				pIndun = (*it).second;
				if(pIndun && pIndun->GetType() == INDUN_TYPE_CHATROOM)
				{
					CChatRoomIndun *pChatRoomIndun = NULL;
#ifdef __TEST_CASTING
					pChatRoomIndun = dynamic_cast<CChatRoomIndun*>(pIndun);
#else
					pChatRoomIndun = static_cast<CChatRoomIndun*>(pIndun);
#endif

					arrRoomInfo[iCount] = *pChatRoomIndun->GetChatRoomInfo();
					arrObject[iCount++] = *pChatRoomIndun->GetObject();

					if(USER_MAX_PERPACKET <= iCount)	// 20개 정도씩 세트로 보냄?
					{
						// 패킷당 최대수가 되었을때 송신
						CPacketComposer packet4(CHATROOM_GR_ROOM_REGISTER);
						packet4.PushBack(g_ServerID);
						packet4.PushBack(iCount);
						for(int i=0; i<iCount; i++)
						{
							packet4.PushBack(&arrRoomInfo[i], sizeof(CHATROOM_INFO));
							packet4.PushBack(&arrObject[i], sizeof(CHATROOM_OBJECT));
						}
						pConnector->SendBufferEx(packet4.GetBuffer(),packet4.GetLength());
						iCount = 0;
					}
				}
			}

			// 남은 데이터를 송신
			if(0 < iCount)
			{
				CPacketComposer packet5(CHATROOM_GR_ROOM_REGISTER);
				packet5.PushBack(g_ServerID);
				packet5.PushBack(iCount);
				for(int i=0; i<iCount; i++)
				{
					packet5.PushBack(&arrRoomInfo[i], sizeof(CHATROOM_INFO));
					packet5.PushBack(&arrObject[i], sizeof(CHATROOM_OBJECT));
				}
				pConnector->SendBufferEx(packet5.GetBuffer(),packet5.GetLength());
			}	
#endif
		}
	}
	else
	{
		DebugPrint(">>> RG_CONNECT(%d) : ConnectGS2RS() failed!!!\n",resultCode);
	}
}
DEFINE_PACKET_END()

//DEFINE_PACKET_PROC3(CHATROOM_RG_CREATE)
//{
//	GLOBAL_STRING_ID ErrorID = 0;
//
//	UINT16				wActPCWorldID;						// 요청자의 월드아이디
//	UINT16				wActPCServerID;						// 요청자의 서버아이디
//	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
//	INDUNIN				stIndunIn;							// 인던입장 정보
//	memset(&stIndunIn, 0, sizeof(INDUNIN));
//	CHATROOM_INFO		stChatRoomInfo;						// 인던입장 정보
//	memset(&stChatRoomInfo, 0, sizeof(CHATROOM_INFO));
//
//	UINT8	iAdvert = 0;
//	TRASH_ITEM	stConsumeItem;
//	UINT8	iAdvertLen = 0;
//	TCHAR	szAdvert[MAX_CHATROOM_ADVERT_LEN+1] = {0, };
//
//	GETVALUE(ErrorID);
//	GETVALUE(wActPCWorldID);
//	GETVALUE(wActPCServerID);
//	GETVALUE(ActPCIID);
//	GETDATA(&stIndunIn, sizeof(INDUNIN));
//	GETDATA(&stChatRoomInfo, sizeof(CHATROOM_INFO));
//	GETVALUE(iAdvert);
//
//	if(0 != iAdvert)
//	{
//		GETDATA(&stConsumeItem, sizeof(TRASH_ITEM));
//		GETVALUE(iAdvertLen);
//		if(iAdvertLen >= MAX_CHATROOM_ADVERT_LEN) iAdvertLen = MAX_CHATROOM_ADVERT_LEN;
//		GETDATA(szAdvert, iAdvertLen);
//	}
//
//	CPC* pActPC = GetPCMgr()->Find(ActPCIID);
//	CLTAutoPtr<CPC> apActPC(pActPC);
//	if(!pActPC)
//	{
//		char szError[512] = {0,};
//		sprintf(szError, "DispatchPacketChunk(CHATROOM_RG_CREATE) -- if(!pActPC) \n");
//		SC_ERROR(szError);
//		sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
//		SC_ERROR(szError);
//		return;
//	}
//
//	if(0 != ErrorID)
//	{
//		CPCMain::SendPacket_CHATROOM_SC_CREATE(pActPC, ErrorID);
//		return;
//	}
//
//	CPCMain::SendPacket_CHATROOM_GM_CREATE(pActPC, g_WorldID, g_ServerID, &stIndunIn, &stChatRoomInfo, &stConsumeItem, szAdvert); // MS에 송신
//}
//DEFINE_PACKET_END()

DEFINE_PACKET_PROC3(CHATROOM_RG_ROOMINFO_CHECK)
{
	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
	UINT32				uiRoomNo = 0;
	UINT8				iFlag = 0;
	GLOBAL_STRING_ID	ErrorID = 0;
	CHATROOM_INFO		stChatRoomInfo = {0, };

	GETVALUE(ActPCIID);
	GETVALUE(uiRoomNo);
	GETVALUE(iFlag);
	GETVALUE(ErrorID);

	if(1 == iFlag)
	{
		CPC* pActPC = GetPCMgr()->Find(ActPCIID);
		CLTAutoPtr<CPC> apActPC(pActPC);
		if(!pActPC)
		{
			char szError[512] = {0,};
			sprintf(szError, "DispatchPacketChunk(CHATROOM_RG_ROOMINFO_CHECK) -- if(!pActPC) \n");
			SC_ERROR(szError);
			sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
			SC_ERROR(szError);
			return;
		}

		if(0 == ErrorID)
		{
			GETDATA(&stChatRoomInfo, sizeof(CHATROOM_INFO));
		}

		CPCMain::SendPacket_CHATROOM_SC_ROOMINFO_CHECK(pActPC, ErrorID, &stChatRoomInfo);
	}
	else
	{
		if(0 == ErrorID)
		{
			GETDATA(&stChatRoomInfo, sizeof(CHATROOM_INFO));

			CIndun *pIndun = GetIndunMgr()->Find(stChatRoomInfo.uiID);
			if( INDUN_TYPE_CHATROOM != pIndun->GetType() )
			{
				char szError[512] = {0,};
				sprintf(szError, "DispatchPacketChunk(CHATROOM_RG_ROOMINFO_CHECK) -- if( INDUN_TYPE_CHATROOM != pIndun->GetType() ) \n");
				SC_ERROR(szError);
				sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
				SC_ERROR(szError);
				return;
			}
#ifdef __TEST_CASTING
			CChatRoomIndun *pChatRoomIndun = dynamic_cast<CChatRoomIndun*>(pIndun);
#else
			CChatRoomIndun *pChatRoomIndun = static_cast<CChatRoomIndun*>(pIndun);
#endif
			if(pChatRoomIndun)
			{
				CHATROOM_INFO *pInfo = pChatRoomIndun->GetChatRoomInfo();
				if(pInfo)
					pInfo->uiRoomNo = stChatRoomInfo.uiRoomNo;
				//memcpy(pInfo, &stChatRoomInfo, sizeof(CHATROOM_INFO));
			}
		}
	}
}
DEFINE_PACKET_END()

//DEFINE_PACKET_PROC3(CHATROOM_RG_RESERVE)
//{
//	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
//	GLOBAL_STRING_ID	ErrorID = 0;
//	INDUNIN				stIndunIn;							// 인던입장정보
//	memset(&stIndunIn, 0, sizeof(INDUNIN));
//	CHATROOM_INFO		stChatRoomInfo;
//	memset(&stChatRoomInfo, 0, sizeof(CHATROOM_INFO));
//	//UINT8				iNowNum = 0;						// 현재 인원수
//
//	GETVALUE(ActPCIID);
//	GETVALUE(ErrorID);
//
//	CPC* pActPC = GetPCMgr()->Find(ActPCIID);
//	CLTAutoPtr<CPC> apActPC(pActPC);
//	if(!pActPC)
//	{
//		char szError[512] = {0,};
//		sprintf(szError, "DispatchPacketChunk(CHATROOM_RG_RESERVE) -- if(!pActPC) \n");
//		SC_ERROR(szError);
//		sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
//		SC_ERROR(szError);
//		return;
//	}
//
//	if(0 == ErrorID)										// 성공
//	{
//		GETDATA(&stChatRoomInfo, sizeof(CHATROOM_INFO));
//		//GETVALUE(iNowNum);
//
//		// 인던인정보 구성
//		stIndunIn.uiLDTID = stChatRoomInfo.iCategory + CHATROOM_CATEGORY_NORMAL/*uiIndunLDTID*/;
//		stIndunIn.byType = INDUN_TYPE_CHATROOM;
//		stIndunIn.iGuildNum = 0; //_pActPC->GetGuild()->iGNum;
//		stIndunIn.uiTeamID = stChatRoomInfo.iCategory; //_pActPC->GetTeamID();
//		stIndunIn.iCharID = stChatRoomInfo.iMasterCharID; // pActPC->GetCharID();
//
//		//stIndunIn.iCharID = pActPC->GetCharID();
//
//		// 인던입장 요청
//		CPCMain::SendPacket_CHATROOM_GM_JOIN(ActPCIID, g_WorldID, g_ServerID, &stIndunIn, &stChatRoomInfo); // MS에 송신
//	}
//	else	// 실패. (실패의 원인은 대부분 방입장 정원이 꽉참 으로 사려됨.)
//		CPCMain::SendPacket_CHATROOM_SC_JOIN(pActPC, ErrorID);
//}
//DEFINE_PACKET_END()

DEFINE_PACKET_PROC3(CHATROOM_RG_RESULT)
{
	CConnectorGS2RS* pConnector = (CConnectorGS2RS*) pThis;

	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
	GLOBAL_STRING_ID	ErrorID = 0;
	UINT8				byIsCreate = 0;
	INDUNIN				stIndunIn;							// 인던입장정보
	memset(&stIndunIn, 0, sizeof(INDUNIN));
	CHATROOM_INFO		stChatRoomInfo;
	memset(&stChatRoomInfo, 0, sizeof(CHATROOM_INFO));
	UINT32				iNowNum = 0;									// 현재 인원수

	UINT8	iAdvert = 0;
	TRASH_ITEM	stConsumeItem;
	UINT8	iAdvertLen = 0;
	TCHAR	szAdvert[MAX_CHATROOM_ADVERT_LEN+1] = {0, };

	GETVALUE(ActPCIID);
	GETVALUE(ErrorID);
	GETVALUE(byIsCreate);
	if(0 == ErrorID)
	{
		GETDATA(&stIndunIn, sizeof(INDUNIN));
		GETDATA(&stChatRoomInfo, sizeof(CHATROOM_INFO));
		GETVALUE(iNowNum);
		GETVALUE(iAdvert);

		if(1 == iAdvert)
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
		sprintf(szError, "DispatchPacketChunk(CHATROOM_RG_RESULT) -- if(!pActPC) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
		SC_ERROR(szError);
		if(1 == byIsCreate)
		{
			CPCMain::SendPacket_CHATROOM_GR_DESTROY(stChatRoomInfo.uiID, stChatRoomInfo.iCategory);
		}
		return;
	}

	if(0 != ErrorID)
	{
		char szError[512] = {0,};
		sprintf(szError, "DispatchPacketChunk(CHATROOM_RG_RESULT) -- if(0 != ErrorID) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
		SC_ERROR(szError);
		if(1 == byIsCreate)
		{
			CPCMain::SendPacket_CHATROOM_SC_CREATE(pActPC, iAdvert, ErrorID);

			CPCMain::SendPacket_CHATROOM_GR_DESTROY(stChatRoomInfo.uiID, stChatRoomInfo.iCategory);
		}
		else
			CPCMain::SendPacket_CHATROOM_SC_JOIN(pActPC, ErrorID);
		//else
		return;
	}

	if(0 >= stChatRoomInfo.uiID || 0 >= stChatRoomInfo.uiRoomNo || 0 >= stChatRoomInfo.iMasterCharID)
	{
		char szError[512] = {0,};
		sprintf(szError, "DispatchPacketChunk(CHATROOM_RG_RESULT) -- if(0 >= stChatRoomInfo.uiID || 0 >= stChatRoomInfo.uiRoomNo || 0 >= stChatRoomInfo.iMasterCharID) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
		SC_ERROR(szError);
		if(1 == byIsCreate)
		{
			CPCMain::SendPacket_CHATROOM_SC_CREATE(pActPC, iAdvert, DEFAULT_ERROR_ID);

			CPCMain::SendPacket_CHATROOM_GR_DESTROY(stChatRoomInfo.uiID, stChatRoomInfo.iCategory);
		}
		else
			CPCMain::SendPacket_CHATROOM_SC_JOIN(pActPC, DEFAULT_ERROR_ID);
		//else
		return;
	}

	// 대화방 생성 최대값 검사. (ex. 200) 는 생성의 최종 통보 직전에 ?

	if(PEERTYPE_SERVER_GS == g_iServerType) // (현재 대화방인 경우 제외, 인던에서 입장하는 경우 처리.)
	{
		// PC 의 위치 정보 메모리 또는 DB 저장 후.
		PCSTATUS_POS stPos;
		((CPC*)pActPC)->MakePos(&stPos);
		CPCMain::SendPacket_PCSTATUS_SD_PREVIOUS_POS((CPC*)pActPC, &stPos); // Send To DB
	}

	// 전투중인지 검사(전투중에는 인던입장불가)
	if(pActPC->IsSetCounter(MASK(BATTLE))) 
	{
		if(1 == byIsCreate)
		{
			CPCMain::SendPacket_CHATROOM_SC_CREATE(pActPC, iAdvert, DEFAULT_ERROR_FAIL_BY_BATTLE);
			CPCMain::SendPacket_CHATROOM_GR_DESTROY(stChatRoomInfo.uiID, stChatRoomInfo.iCategory);
		}
		else
			CPCMain::SendPacket_CHATROOM_SC_JOIN(pActPC, DEFAULT_ERROR_FAIL_BY_BATTLE);
		return;
	}

	if(1 == byIsCreate)		// 대화방 생성에 따른 오브젝트 생성.
	{
		//// 여기서는 체크 하지 않도록 기획팀 재석씨와 합의 도출...ㅋㅋ (겹쳐도 무방..)
		// 다른 개인상점과 다른 대화방과의 거리검사(거리가 너무 가까우면 에러)
		//if(!CPCMain::CheckOtherChatRoomObject(pActPC))
		//{
		//	char szError[512] = {0,};
		//	sprintf(szError, "Proc_CHATROOM_CS_CREATE() -- if(!CheckOtherChatRoomObject(pActPC, pFMInfo)) \n");
		//	SC_ERROR(szError);
		//	sprintf(szError, "    Name = %s[%d] \n", pActPC->GetName(), pActPC->GetCharID());
		//	SC_ERROR(szError);

		//	// 다른 개인 상점과 너무 가까운 곳에는 개설하실 수 없습니다.
		//	CPCMain::SendPacket_CHATROOM_SC_CREATE(pActPC, iAdvert, 12000008);

		//	CPCMain::SendPacket_INDUN_GM_DESTROY(stChatRoomInfo.uiID);
		//	CPCMain::SendPacket_CHATROOM_GR_DESTROY(stChatRoomInfo.uiID, stChatRoomInfo.iCategory);
		//	return;
		//}

		CBaseEntity *pObject = NULL;
		CChatRoom_Object *pChatRoomObject = NULL;

		pObject = (CBaseEntity*)GetDynamicObjectManager()->New(ENTITY_CHATROOM_OBJECT);
#ifdef __TEST_CASTING
		pChatRoomObject = dynamic_cast<CChatRoom_Object*>(pObject);
#else
		pChatRoomObject = static_cast<CChatRoom_Object*>(pObject);
#endif
		CLTAutoPtr <CChatRoom_Object> apChatRoomObject(pChatRoomObject);

		if(!pChatRoomObject)
		{
#ifdef _DEBUG
			assert(pChatRoomObject);
#else
			// 2008/03/11
			ErrorID = DEFAULT_ERROR_ID;
#endif						
			//return;
		}
		else
		{
			pChatRoomObject->Initialize(&stChatRoomInfo, pActPC->GetCoordPhysics()->GetStandLayer());
			pChatRoomObject->EnterMap(pActPC);	// 맵에 뿌림.

			//CIndun *pIndun = GetIndunMgr()->Find(stIndunIn.uiID);
			//if(!pIndun) 
			//{
			//	char szError[512] = {0,};
			//	sprintf(szError, "DispatchPacketChunk(CHATROOM_RG_RESULT) -- if(!pIndun)  \n");
			//	SC_ERROR(szError);
			//	sprintf(szError, "    ActName = %s[%d], IndunID = %d \n", pActPC->GetName(), pActPC->GetCharID(), stChatRoomInfo.uiID);
			//	SC_ERROR(szError);
			//	//CPCMain::SendPacket_CHATROOM_SC_CREATE(pActPC, DEFAULT_ERROR_ID);
			//}
			//else
			{
				//UINT16 Temp = pIndun->GetServerID();
				/*CChatRoomIndun* pChatRoomIndun = NULL;
				pChatRoomIndun = static_cast<CChatRoomIndun*>(pIndun);
				if(pChatRoomIndun)
					pChatRoomIndun->SetObject(stChatRoomInfo.uiID, stChatRoomInfo.iCategory, g_ServerID, pChatRoomObject->GetGUID());*/
				// 대화방 관리서버에 오브젝트의 GUID, 서버ID 를 보내어 관리할 수 있도록 설정.
				CPacketComposer packet(CHATROOM_GR_OBJECT);
				packet << stChatRoomInfo.uiID;
				packet << stChatRoomInfo.iCategory;
				packet << g_ServerID;
				packet << stIndunIn.wServerID;
				packet << pChatRoomObject->GetGUID();
				pConnector->SendBufferEx(packet.GetBuffer(),packet.GetLength());
			}
		}

		// 대화방 생성자에게 결과 통보.
		CPCMain::SendPacket_CHATROOM_SC_CREATE(pActPC, iAdvert, ErrorID, stIndunIn.uiID, stIndunIn.wServerID, &stChatRoomInfo);

		// 아이템 소모 및 광고 BroadCast.
		if(1 == iAdvert/*byIsCreate*/ && iAdvertLen > 0)
		{
			if(iAdvertLen < 2)
			{
				char szError[512] = {0,};
				sprintf(szError, "DispatchPacketChunk(CHATROOM_RG_RESULT) -- if(_tcslen(szAdvert) < 2) \n");
				SC_ERROR(szError);
				sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
				SC_ERROR(szError);

				// 5008102 : 광고 메시지는 한글자 이상 적어야 합니다.
				CPCMain::SendPacket_CHATROOM_SC_CREATE(pActPC, iAdvert, 5008102);
				CPCMain::SendPacket_CHATROOM_GR_DESTROY(stChatRoomInfo.uiID, stChatRoomInfo.iCategory);
				return;
			}
			else
			{
				// 광고티켓이 있는지 확인. // 소모아이템검사
				CONTAINER_ITEM stSrcItem = {CONTAINER_TYPE_INVALID,0,0,};
				pActPC->MakeContainerItem(stConsumeItem.iContainerSlot.ContainerType, stConsumeItem.iContainerSlot.SlotIndex, &stSrcItem);

				if(stConsumeItem.iCount < 1 ||
					stSrcItem.Item.iStackCount < 1 || 
					stSrcItem.Item.iItemNo == 0 || 
					stSrcItem.Item.iItemID != (ITEMID)GET_GLOBAL_VALUE(LOGIC_VALUE_CHATROOM_ADVERT_ITEM))
				{
					// [광고 티켓]캐시아이템이 없으면
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(CHATROOM_RG_RESULT) -- if(stConsumeItem.iCount < 1 ||...) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
					SC_ERROR(szError);

					// 5008103 : 광고를 하기 위해서는 패션 샾의 [광고 티켓]이 필요 합니다.
					CPCMain::SendPacket_CHATROOM_SC_CREATE(pActPC, iAdvert, 5008103);
					CPCMain::SendPacket_CHATROOM_GR_DESTROY(stChatRoomInfo.uiID, stChatRoomInfo.iCategory);
					return;
				}

				// 광고 메세지 BroadCast.
				bool Error = CPCMain::SendMsg(pActPC,SCOPE_CHATROOM_ADVERT,szAdvert,NULL,&stChatRoomInfo);
				//CPCMain::UseChatItem(pActPC, stChatRoomInfo.UsingItemPos, stChatRoomInfo.iUsingItemNo, SCOPE_CHATROOM_ADVERT, szMsg, &stChatRoomInfo);

				if( !Error )
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(CHATROOM_RG_RESULT) -- ErrNoError == (Error = CPCMain::SendMsg()) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], ItemID = %d \n", pActPC->GetName(), pActPC->GetCharID(), stSrcItem.Item.iItemID);
					SC_ERROR(szError);

					CPCMain::SendPacket_CHATROOM_SC_CREATE(pActPC, iAdvert, DEFAULT_ERROR_ID);
					CPCMain::SendPacket_CHATROOM_GR_DESTROY(stChatRoomInfo.uiID, stChatRoomInfo.iCategory);
					return;
				}

				// 아이템 소비.
				DBPCItem stDBPCDelItem = {0,};
				// 삭제될 아이템 정보 추출
				if(0 >= pActPC->MakeContainerSlotItemForTrash(1, &stConsumeItem, &stDBPCDelItem))
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(CHATROOM_RG_RESULT) -- if(pActPC->MakeContainerSlotItemForTrash() <= 0) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], ItemID = %d \n", pActPC->GetName(), pActPC->GetCharID(), stSrcItem.Item.iItemID);
					SC_ERROR(szError);

					CPCMain::SendPacket_CHATROOM_SC_CREATE(pActPC, iAdvert, DEFAULT_ERROR_ID);
					CPCMain::SendPacket_CHATROOM_GR_DESTROY(stChatRoomInfo.uiID, stChatRoomInfo.iCategory);
					return;
				}

				CItemInfo *pConsumeItemInfo = GetItemInfoManager()->GetInfo(stDBPCDelItem.ItemData.iItemID);
				if(!pConsumeItemInfo)
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(CHATROOM_RG_RESULT) -- if(!pConsumeItemInfo) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], ItemID = %d \n", pActPC->GetName(), pActPC->GetCharID(), stSrcItem.Item.iItemID);
					SC_ERROR(szError);

					CPCMain::SendPacket_CHATROOM_SC_CREATE(pActPC, iAdvert, DEFAULT_ERROR_ID);
					CPCMain::SendPacket_CHATROOM_GR_DESTROY(stChatRoomInfo.uiID, stChatRoomInfo.iCategory);
					return;
				}

				//if(pActPC->TrashItem(stConsumeItem.iContainerSlot.ContainerType, stConsumeItem.iContainerSlot.SlotIndex, stConsumeItem.iCount))
				// 삭제작업
				int iLogType = COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM;
				if(pConsumeItemInfo->m_bCash) iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE;
				if(CPCMain::TrashItem(pActPC, pConsumeItemInfo, &stConsumeItem, iLogType, true))
				{
					// 삭제 아이템 리스트를 송신. ITEM_SC_TRASH 사용
					CPCMain::SendPacket_TRASH(pActPC, (UINT8)1, &stConsumeItem);
				}
				else
				{
					char szError[512] = {0,};
					sprintf(szError, "DispatchPacketChunk(CHATROOM_RG_RESULT) -- if(!pActPC->TrashItem()) \n");
					SC_ERROR(szError);
					sprintf(szError, "    ActName = %s[%d], ItemID = %d \n", pActPC->GetName(), pActPC->GetCharID(), stSrcItem.Item.iItemID);
					SC_ERROR(szError);

					CPCMain::SendPacket_CHATROOM_SC_CREATE(pActPC, iAdvert, DEFAULT_ERROR_ID);
					CPCMain::SendPacket_CHATROOM_GR_DESTROY(stChatRoomInfo.uiID, stChatRoomInfo.iCategory);
					return;
				}
			}
		}
	}
	else	// 대화방 입장자에게 결과 통보.
	{
		// 인던이나 길드방, 대화방 또는 PVP 에서 요청한 것인지 검사.
		if(PEERTYPE_SERVER_IDS == g_iServerType)
		{
			CIndun* pIndun = GetIndunMgr()->Find(pActPC->GetIndunID());
			if(pIndun)
			{
				INDUNIN *pIndunIn = pIndun->GetIndunIn();
				if(pIndunIn)
				{
					if(pIndunIn->byType == INDUN_TYPE_CHATROOM)	// 기존에 입장한 대화방에서 퇴장 처리.
					{
#ifdef __TEST_CASTING
						CChatRoomIndun *pChatRoomIndun = dynamic_cast<CChatRoomIndun*>(pIndun);
#else
						CChatRoomIndun *pChatRoomIndun = static_cast<CChatRoomIndun*>(pIndun);
#endif
						if(pChatRoomIndun)
						{
							if(pChatRoomIndun->FindRoomMember(pActPC->GetCharID()))
							{
								CPCMain::CHATROOM_Out_Processing(pActPC, 1, pIndun);
								//CHATROOM_INFO *pChatRoomInfo = pChatRoomIndun->GetChatRoomInfo();
								//if(pChatRoomInfo)
								//{
								//	//pChatRoomInfo->iCurrentNum -= 1;
								//	CPCMain::SendPacket_CHATROOM_GR_OUT(pActPC, pIndun->GetID(), pChatRoomInfo->iCategory, 1);
								//}
							}
						}
					}
				}
			}
		}

		if(PEERTYPE_SERVER_PS == g_iServerType)
		{
			// 로그 아웃시 자동 패배 처리 됨.
		}

		CPCMain::SendPacket_CHATROOM_SC_JOIN(pActPC, ErrorID, stIndunIn.uiID, stIndunIn.wServerID, &stChatRoomInfo/*, iNowNum*/);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC3(CHATROOM_RG_MODIFY)
{
	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
	GLOBAL_STRING_ID	ErrorID = 0;
	CHATROOM_INFO		stChatRoomInfo = {0, };
	//UINT8				iNowNum = 0;						// 현재 인원수

	GETVALUE(ActPCIID);
	GETVALUE(ErrorID);
	GETDATA(&stChatRoomInfo, sizeof(CHATROOM_INFO));

	CPC* pActPC = GetPCMgr()->Find(ActPCIID);
	CLTAutoPtr<CPC> apActPC(pActPC);
	if(!pActPC)
	{
		char szError[512] = {0,};
		sprintf(szError, "DispatchPacketChunk(CHATROOM_RG_MODIFY) -- if(!pActPC) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
		SC_ERROR(szError);
		return;
	}

	if(0 == ErrorID)										// 성공
	{
		CIndun *pIndun = GetIndunMgr()->Find(stChatRoomInfo.uiID);
		if( INDUN_TYPE_CHATROOM != pIndun->GetType() )
		{
			char szError[512] = {0,};
			sprintf(szError, "DispatchPacketChunk(CHATROOM_RG_MODIFY) -- if( INDUN_TYPE_CHATROOM != pIndun->GetType() ) \n");
			SC_ERROR(szError);
			sprintf(szError, "    ActPCIID = %u, ErrorID = %u \n", ActPCIID, ErrorID);
			SC_ERROR(szError);
			return;
		}
		CChatRoomIndun* pChatRoomIndun = NULL;
#ifdef __TEST_CASTING
		pChatRoomIndun = dynamic_cast<CChatRoomIndun*>(pIndun);
#else
		pChatRoomIndun = static_cast<CChatRoomIndun*>(pIndun);
#endif
		if(!pIndun || !pChatRoomIndun) 
		{
			char szError[512] = {0,};
			sprintf(szError, "DispatchPacketChunk(CHATROOM_RG_MODIFY) -- if(!pIndun || !pChatRoomIndun)  \n");
			SC_ERROR(szError);
			sprintf(szError, "    ActName = %s[%d], IndunID = %d \n", pActPC->GetName(), pActPC->GetCharID(), stChatRoomInfo.uiID);
			SC_ERROR(szError);

			CPCMain::SendPacket_CHATROOM_SC_MODIFY(pActPC, DEFAULT_ERROR_ID);
		}

		// 방정보 수정 가능 목록 만 카피하자!
		CHATROOM_INFO* pChatRoomInfo = pChatRoomIndun->GetChatRoomInfo();
		if(pChatRoomInfo)
		{
			// 비밀번호만 변경시를 제외한 경우 강퇴 리스트 초기화!
			if(pChatRoomInfo->iSex != stChatRoomInfo.iSex || 
				pChatRoomInfo->iAge != stChatRoomInfo.iAge ||
				pChatRoomInfo->iLimitNum != stChatRoomInfo.iLimitNum ||
				_tcscmp(pChatRoomInfo->szTitle, stChatRoomInfo.szTitle) != 0)
			{
				pChatRoomIndun->ClearBanMember();
			}

			memcpy(pChatRoomInfo, &stChatRoomInfo, sizeof(CHATROOM_INFO));
			
			// 보안을 위한 대화방 패스워드 임의 변경..-_-;;
			// stChatRoomInfo.szPassword 변조해서 보내야 하나?
			int nPasswordLen = min(_tcslen(stChatRoomInfo.szPassword), MAX_CHATROOM_PASSWORD_LEN);
			if(0 < nPasswordLen)
			{
				_tcscpy(stChatRoomInfo.szPassword, "****");// 보안을 위한 대화방 패스워드 임의 변경..-_-;;
			}
		}

		STL_RoomMemberList *pRoomMemberList;
		pRoomMemberList = pChatRoomIndun->GetSTLRoomMember();
		if(pRoomMemberList)
		{
			for(STL_RoomMemberList_i it = pRoomMemberList->begin(); it != pRoomMemberList->end(); ++it)
			{
				ROOM_MEMBER* pRoomMember = (*it).second;
				if(pRoomMember)
				{
					if(pRoomMember->uiCharID == pActPC->GetCharID())
					{
						CPCMain::SendPacket_CHATROOM_SC_MODIFY(pActPC, ErrorID, &stChatRoomInfo);
					}
					else
					{
						CPC *pPC = GetPCMgr()->FindByCharID(pRoomMember->uiCharID);
						CLTAutoPtr <CPC> apPC(pPC);
						if(pPC)
						{
							CPCMain::SendPacket_CHATROOM_SC_MODIFY(pPC, ErrorID, &stChatRoomInfo);
						}
					}
				}
			}
		}
	}
	else	// 실패. (실패의 원인은 ?? 방이 목록에 없다?? .)
		CPCMain::SendPacket_CHATROOM_SC_MODIFY(pActPC, ErrorID);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC3(CHATROOM_RG_ROOMLIST)
{
	UINT32 ActPCIID = 0;
	GLOBAL_STRING_ID ErrorID = 0;
	UINT8 iResetFlag, iType;

	CPacketComposer packet(CHATROOM_SC_ROOMLIST);
//	packet.PushBack(pPacketMsg->GetPacketBuffer(), sizeof(pPacketMsg->GetDataLength()));

	GETVALUE(ActPCIID);
	GETVALUE(ErrorID);
	

	CPC* pActPC = GetPCMgr()->Find(ActPCIID);
	CLTAutoPtr<CPC> apActPC(pActPC);
	if(!pActPC)
	{
		char szError[512] = {0,};
		sprintf(szError, "DispatchPacketChunk(CHATROOM_RG_ROOMLIST) -- if(!pActPC) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiID = %u, wServerID = %d \n", ActPCIID, g_ServerID);
		SC_ERROR(szError);
		return;
	}

	packet.PushBack(pActPC->GetGUID());
	packet.PushBack(ErrorID);

	UINT32 uiCount = 0;
	if(0 == ErrorID)
	{
		GETVALUE(iResetFlag);
		packet.PushBack(iResetFlag);
		GETVALUE(iType);
		packet.PushBack(iType);
		CHATROOM_INFO	stChatRoomInfo[CHATROOM_MAX_PERPACKET];
		GETVALUE(uiCount);
		packet.PushBack(uiCount);
		for (int i=0; i<uiCount; i++)
		{
			GETDATA(&stChatRoomInfo[i], sizeof(CHATROOM_INFO));
			packet.PushBack(&stChatRoomInfo[i], sizeof(CHATROOM_INFO));
		}
	}

	SENDPACKET2(pActPC, packet);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC3(CHATROOM_RG_USERLIST)
{
	UINT32 ActPCIID = 0;
	GLOBAL_STRING_ID ErrorID = 0;
	CPacketComposer packet(CHATROOM_SC_USERLIST);
//	packet.PushBack(pPacketMsg->GetPacketBuffer(), sizeof(pPacketMsg->GetDataLength()));

	GETVALUE(ActPCIID);
	GETVALUE(ErrorID);

	CPC* pActPC = GetPCMgr()->Find(ActPCIID);
	CLTAutoPtr<CPC> apActPC(pActPC);
	if(!pActPC)
	{
		char szError[512] = {0,};
		sprintf(szError, "DispatchPacketChunk(CHATROOM_RG_USERLIST) -- if(!pActPC) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiID = %u, wServerID = %d \n", ActPCIID, g_ServerID);
		SC_ERROR(szError);
		return;
	}

	packet.PushBack(pActPC->GetGUID());
	packet.PushBack(ErrorID);

	UINT32 uiCount = 0;
	if(0 == ErrorID)
	{
		CHARACTER_BASICINFO	stCharInfo = {0, };
		GETVALUE(uiCount);
		packet.PushBack(uiCount);
		for (int i=0; i<uiCount; i++)
		{
			GETDATA(&stCharInfo, sizeof(CHARACTER_BASICINFO));
			packet.PushBack(&stCharInfo, sizeof(CHARACTER_BASICINFO));
		}
	}

	SENDPACKET2(pActPC, packet);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC3(CHATROOM_RG_OBJECT)
{
	UINT32 uiID = 0;
	UINT8 iCategory = 0;
	SERVER_ID iServerID = 0, iIndunServerID = 0;
	GU_ID uiObjectID = 0;

	GETVALUE(uiID);
	GETVALUE(iCategory);
	GETVALUE(iServerID);
	GETVALUE(iIndunServerID);
	GETVALUE(uiObjectID);

	CIndun *pIndun = GetIndunMgr()->Find(uiID);
	if( INDUN_TYPE_CHATROOM != pIndun->GetType() )
	{
		char szError[512] = {0,};
		sprintf(szError, "DispatchPacketChunk(CHATROOM_RG_OBJECT) -- if( INDUN_TYPE_CHATROOM != pIndun->GetType() )  \n");
		SC_ERROR(szError);
		sprintf(szError, "    IndunID = %d \n", uiID);
		SC_ERROR(szError);
		return;
	}
	CChatRoomIndun* pChatRoomIndun = NULL;
#ifdef __TEST_CASTING
	pChatRoomIndun = dynamic_cast<CChatRoomIndun*>(pIndun);
#else
	pChatRoomIndun = static_cast<CChatRoomIndun*>(pIndun);
#endif
	if(!pIndun || !pChatRoomIndun) 
	{
		char szError[512] = {0,};
		sprintf(szError, "DispatchPacketChunk(CHATROOM_RG_OBJECT) -- if(!pIndun || !pChatRoomIndun)  \n");
		SC_ERROR(szError);
		sprintf(szError, "    IndunID = %d \n", uiID);
		SC_ERROR(szError);
		return;
	}

	pChatRoomIndun->SetObject(uiID, iCategory, iServerID, iIndunServerID, uiObjectID);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC3(CHATROOM_RG_OBJECT_MODIFY)
{
	GU_ID iObjectID;
	UINT32 uiNowNum;
	CHATROOM_INFO stRoomInfo;

	GETVALUE(iObjectID);
	GETVALUE(uiNowNum);
	GETDATA(&stRoomInfo, sizeof(CHATROOM_INFO));

	CChatRoom_Object *pChatRoomObj = (CChatRoom_Object*)GetDynamicObjectManager()->Find(GetGUID2InstanceID(iObjectID));
	CLTAutoPtr<CChatRoom_Object> apChatRoomObj(pChatRoomObj);
	if(pChatRoomObj)
	{
		pChatRoomObj->SetInfo(&stRoomInfo, (UINT8)uiNowNum);
		pChatRoomObj->ShowOnMap();
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC3(CHATROOM_RG_OBJECT_DESTROY)
{
	GU_ID iObjectID;

	GETVALUE(iObjectID);

	CChatRoom_Object *pChatRoomObj = (CChatRoom_Object*)GetDynamicObjectManager()->Find(GetGUID2InstanceID(iObjectID));
	
	if(pChatRoomObj)
	{
		pChatRoomObj->LeaveMap();
		GetDynamicObjectManager()->Release(pChatRoomObj);
	}
}
DEFINE_PACKET_END()

//DEFINE_PACKET_PROC3()
//{
//}
//DEFINE_PACKET_END()
