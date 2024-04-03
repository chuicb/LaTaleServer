// // LataleWorkerThread4MGMT_proc.cpp

#include "stdafx.h"
#include "ServerMainThread.h"
#include "FunctionDebugger.h"
#include "ServerManager.h"

#include "CPacketComposer.h"
#include "SessionManager2.h"

#ifdef _AS_SUPPORTED
	#include "ConnectorMS2AS.h"	
	extern CConnectorMS2AS g_ConnectorMS2AS;
#endif

#include "IndunInManager.h"
//#include "GuildManager.h"
#include "../LataleGameLogic/TeamManager.h"
//#include "PVPInManager.h"
#include "../LataleGameLogic/ItemMixManager.h"				// 2008.04.04 by Hoony



DEFINE_PACKET_PROC(CHATROOM_GM_CREATE)
{
	UINT16				wActPCWorldID;						// 요청자의 월드아이디
	UINT16				wActPCServerID;						// 요청자의 서버아이디
	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
	INDUNIN				stIndunIn;							// 인던입장 정보
	memset(&stIndunIn, 0, sizeof(INDUNIN));
	CHATROOM_INFO		stChatRoomInfo;						// 인던입장 정보
	memset(&stChatRoomInfo, 0, sizeof(CHATROOM_INFO));

	UINT8	iAdvert = 0;
	TRASH_ITEM	stConsumeItem;
	UINT8	iAdvertLen = 0;
	TCHAR	szAdvert[MAX_CHATROOM_ADVERT_LEN+1] = {0, };


	GETVALUE(wActPCWorldID);
	GETVALUE(wActPCServerID);
	GETVALUE(ActPCIID);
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

	GLOBAL_STRING_ID	ErrorID = 0;
	BYTE				byIsCreate = 0;

	// 무결성검사
	//if(stChatRoomInfo.uiLDTID)

	UINT16 wBestIndunServerID = GetServerManager()->GetBestIndunServerID(wActPCWorldID);
	if(0 == wBestIndunServerID)
	{
		char szError[512] = {0,};
		sprintf(szError, "CHATROOM_GM_CREATE -- if(0 == wBestIndunServerID) \n");
		SC_ERROR(szError);
		sprintf(szError, "    new failed... \n");
		SC_ERROR(szError);

		// 5008104 : 더 이상 방을 만들 수 없습니다.. 
		ErrorID = 5008104;
		CPacketComposer packet(CHATROOM_MG_CREATE);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	CIndunIn* pIndunIn = NULL;
	// 중복되지않는 인던아이디 생성
	pIndunIn = GetIndunInMgr()->New();
	if(!pIndunIn)
	{
		char szError[512] = {0,};
		sprintf(szError, "CHATROOM_GM_CREATE -- if(!pIndunIn) \n");
		SC_ERROR(szError);
		sprintf(szError, "    new failed... \n");
		SC_ERROR(szError);

		// 5008104 : 더 이상 방을 만들 수 없습니다.. 
		ErrorID = 5008104;
		CPacketComposer packet(CHATROOM_MG_CREATE);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 생성된 아이디로 설정하고 인던인정보를 저장합니다. *** 주의 : 인던아이디를 저장하지 않고 SetData()를 사용하면 아이디가 수정되는 비극이 벌어집니다. 
	// 인던인클래스 생성시 예약상태와 예약시간은 자동으로 설정됩니다.
	stIndunIn.uiID = pIndunIn->GetID();
	pIndunIn->SetData(&stIndunIn);

	// 인던입장정보추가
	if(!GetIndunInMgr()->Add(pIndunIn->GetID(), pIndunIn))
	{
		char szError[512] = {0,};
		sprintf(szError, "CHATROOM_GM_CREATE -- if(!GetIndunInMgr()->Add()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiID = %u, byStatus = %d \n", pIndunIn->GetID(), pIndunIn->GetStatus());
		SC_ERROR(szError);
		
		delete pIndunIn;

		ErrorID = DEFAULT_ERROR_ID; // 에러 : New 실패
		CPacketComposer packet(CHATROOM_MG_CREATE);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}
	// 방 정보 에도 추가..
	stChatRoomInfo.uiID = stIndunIn.uiID;

	// 인던 생성 여부 설정
	byIsCreate = 1;

	// 선택된 인던서버 아이디 설정
	stIndunIn.wServerID = wBestIndunServerID;
	pIndunIn->GetData()->wServerID = stIndunIn.wServerID;

	// 예약 요청 송신
	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(stIndunIn.wServerID);
	if(!pServerInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "CHATROOM_GM_CREATE -- if(!pServerInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiID = %u, wServerID = %d \n", stIndunIn.uiID, stIndunIn.wServerID);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID; // 에러 : 아직 안만들어졌습니다. 잠시 후 다시 시도하세요.
		CPacketComposer packet(CHATROOM_MG_CREATE);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 예약요청
	CPacketComposer packet(CHATROOM_MG_RESERVE);
	packet << wActPCServerID;
	packet << ActPCIID;
	packet.PushBack(&stIndunIn, sizeof(INDUNIN));
	packet << byIsCreate;
	packet.PushBack(&stChatRoomInfo, sizeof(CHATROOM_INFO));
	packet << iAdvert;
	if(0 != iAdvert)
	{
		packet.PushBack(&stConsumeItem, sizeof(TRASH_ITEM));
		packet << iAdvertLen;
		packet.PushBack(szAdvert, iAdvertLen);
	}
	CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHATROOM_GM_RESERVE)
{
	UINT16				wActPCServerID;						// 요청자의 서버아이디
	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
	UINT8				byIsCreate = 0;
	INDUNIN				stIndunIn;							// 인던입장 정보
	GLOBAL_STRING_ID	ErrorID = 0;
	CHATROOM_INFO		stChatRoomInfo;

	UINT8	iAdvert = 0;
	TRASH_ITEM	stConsumeItem;
	UINT8	iAdvertLen = 0;
	TCHAR	szAdvert[MAX_CHATROOM_ADVERT_LEN+1] = {0, };

	GETVALUE(wActPCServerID);
	GETVALUE(ActPCIID);
	GETVALUE(byIsCreate);
	GETDATA(&stIndunIn, sizeof(INDUNIN));
	GETVALUE(ErrorID);
	GETDATA(&stChatRoomInfo, sizeof(CHATROOM_INFO));
	GETVALUE(iAdvert);

	if(0 != iAdvert)
	{
		GETDATA(&stConsumeItem, sizeof(TRASH_ITEM));
		GETVALUE(iAdvertLen);
		if(iAdvertLen >= MAX_CHATROOM_ADVERT_LEN) iAdvertLen = MAX_CHATROOM_ADVERT_LEN;
		GETDATA(szAdvert, iAdvertLen);
	}

	CIndunIn* pIndunIn = GetIndunInMgr()->Find(stIndunIn.uiID);
	if(!pIndunIn)
	{
		// *** 치명적인 오류
		char szError[512] = {0,};
		sprintf(szError, "CHATROOM_GM_RESERVE -- if(!pIndunIn) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiID = %u \n", stIndunIn.uiID);
		SC_ERROR(szError);
		return;
	}
	
	if(0 != ErrorID) // 결과가 실패면서 인던입장정보의 상태가 예약중이면 인던입장정보 삭제
	{
		if(INDUNIN_STATUS_RESERVE == pIndunIn->GetStatus())
		{
			GetIndunInMgr()->Delete(stIndunIn.uiID);
		}
	}
	else // 결과가 성공이면서 인던입장정보의 상태가 예약중이면 생성완료상태로 수정
	{
		if(INDUNIN_STATUS_RESERVE == pIndunIn->GetStatus())
		{
			pIndunIn->SetStatus(INDUNIN_STATUS_CREATE);
		}
	}

	// 인던입장요청자의 서버정보를 가져옴
	CServerInfo* pActPCServerInfo = GetServerManager()->GetServerInfo(wActPCServerID);
	if(!pActPCServerInfo)
	{
		// 이 경우 예약관련 상태를 남겨놓으면 실패인경우는 일정시간후 CheckTimeout()에 의해서 인던입장정보가 삭제되고 
		// 성공인 경우는 인던서버에서 인던생성후 입장예약자가 일정시간까지 안오면 CheckTimeout()에 의해서 입장예약자를 삭제하고 Process()에 의해서
		// 인던에 아무도 없는것이 확인되면 일정시간후 인던이 삭제됩니다. 이때 INDUN_GM_DESTROY 패킷에 의해서 인던입장정보도 삭제됩니다.
		char szError[512] = {0,};
		sprintf(szError, "CHATROOM_GM_RESERVE -- if(!pActPCServerInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiID = %u, wActPCServerID = %d \n", stIndunIn.uiID, wActPCServerID);
		SC_ERROR(szError);
		return;
	}

	// 인던생성요청 결과
	if(1 == byIsCreate)
	{
		CPacketComposer packet(CHATROOM_MG_CREATE);
		packet << ActPCIID;
		packet << ErrorID;
		packet << byIsCreate;
		packet.PushBack(&stIndunIn, sizeof(INDUNIN));
		packet.PushBack(&stChatRoomInfo, sizeof(CHATROOM_INFO));
		packet << iAdvert;
		if(0 != iAdvert)
		{
			packet.PushBack(&stConsumeItem, sizeof(TRASH_ITEM));
			packet << iAdvertLen;
			packet.PushBack(szAdvert, iAdvertLen);
		}
		CIOCPThread2::SendPacket_PlainText(pActPCServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	}
	else// if(0 == byIsCreate)	// 인던입장요청 결과
	{
		CPacketComposer packet(CHATROOM_MG_JOIN);
		packet << ActPCIID;
		packet << ErrorID;
		packet << byIsCreate;
		packet.PushBack(&stIndunIn, sizeof(INDUNIN));
		packet.PushBack(&stChatRoomInfo, sizeof(CHATROOM_INFO));
		CIOCPThread2::SendPacket_PlainText(pActPCServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	}
	//else // ?? 여기 걸리면 안됨 ??
	//{
	//	char szError[512] = {0,};
	//	sprintf(szError, "CHATROOM_GM_RESERVE -- byIsCreate != 1 && byIsCreate != 0 \n");
	//	SC_ERROR(szError);
	//	sprintf(szError, "    uiID = %u, wActPCServerID = %d \n", stIndunIn.uiID, wActPCServerID);
	//	SC_ERROR(szError);
	//}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHATROOM_GM_JOIN)
{
	UINT16				wActPCWorldID;						// 요청자의 월드아이디
	UINT16				wActPCServerID;						// 요청자의 서버아이디
	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
	INDUNIN				stIndunIn;							// 인던입장 정보
	memset(&stIndunIn, 0, sizeof(INDUNIN));
	CHATROOM_INFO		stChatRoomInfo;						// 인던입장 정보
	memset(&stChatRoomInfo, 0, sizeof(CHATROOM_INFO));

	GETVALUE(wActPCWorldID);
	GETVALUE(wActPCServerID);
	GETVALUE(ActPCIID);
	GETDATA(&stIndunIn, sizeof(INDUNIN));
	GETDATA(&stChatRoomInfo, sizeof(CHATROOM_INFO));

	GLOBAL_STRING_ID	ErrorID = 0;
	BYTE				byIsCreate = 0;

	// 무결성검사
	//if(stChatRoomInfo.uiLDTID)

	CIndunIn* pIndunIn = GetIndunInMgr()->Find(stIndunIn.uiID);
	if(pIndunIn) // 있으면 입장자 예약
	{
		if(INDUNIN_STATUS_CREATE != pIndunIn->GetStatus())
		{
			char szError[512] = {0,};
			sprintf(szError, "CHATROOM_GM_JOIN -- if(INDUNIN_STATUS_CREATE != pIndunIn->GetStatus()) \n");
			SC_ERROR(szError);
			sprintf(szError, "    uiID = %u, byStatus = %d \n", pIndunIn->GetID(), pIndunIn->GetStatus());
			SC_ERROR(szError);

			ErrorID = 50000009; //50000009 : 인던을 생성하고 있습니다. 잠시후 입장해 주시기 바랍니다. 
			CPacketComposer packet(CHATROOM_MG_JOIN);
			packet << ActPCIID;
			packet << ErrorID;
			SENDPACKET_PLAINTEXT(packet);
			return;
		}

		// 인던 생성 여부 설정
		byIsCreate = 0;

		// 기존 서버 아이디 설정
		stIndunIn.wServerID = pIndunIn->GetData()->wServerID;
		// 인던 아이디 설정
		stIndunIn.uiID = pIndunIn->GetID();
	}
	else // 없으면 Error
	{
		char szError[512] = {0,};
		sprintf(szError, "CHATROOM_GM_JOIN -- pIndunIn is NULL!!! \n");
		SC_ERROR(szError);
		sprintf(szError, "    byType = %u, uiID = %d \n", stIndunIn.byType, stIndunIn.uiLDTID);
		SC_ERROR(szError);

		ErrorID = 5008106; //5008106 : 해당 대화방이 존재하지 않습니다. 새로고침으로 방 정보를 갱신하세요.
		CPacketComposer packet(CHATROOM_MG_JOIN);
		packet << ActPCIID;
		packet << ErrorID;
		packet.PushBack(&stChatRoomInfo, sizeof(CHATROOM_INFO));
		SENDPACKET_PLAINTEXT(packet);
		return;
	}


	// 예약 요청 송신
	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(stIndunIn.wServerID);
	if(!pServerInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "CHATROOM_GM_JOIN -- if(!pServerInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiID = %u, wServerID = %d \n", stIndunIn.uiID, stIndunIn.wServerID);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID; // 에러 : 아직 안만들어졌습니다. 잠시 후 다시 시도하세요.
		CPacketComposer packet(CHATROOM_MG_JOIN);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 예약요청
	CPacketComposer packet(CHATROOM_MG_RESERVE);
	packet << wActPCServerID;
	packet << ActPCIID;
	packet.PushBack(&stIndunIn, sizeof(INDUNIN));
	packet << byIsCreate;
	packet.PushBack(&stChatRoomInfo, sizeof(CHATROOM_INFO));
	packet << (UINT8)0;
	CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHATROOM_GM_OTHERPC_INFO_REQ)
{
	UINT16				wActPCWorldID;						// 요청자의 월드아이디
	UINT16				wActPCServerID;						// 요청자의 서버아이디
	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
	TCHAR				szTargetName[LEN_NAME+1];			// 대상의 이름

	GETVALUE(wActPCWorldID);
	GETVALUE(wActPCServerID);
	GETVALUE(ActPCIID);
	GETDATA(&szTargetName, LEN_NAME+1);
	szTargetName[LEN_NAME] = '\0';

	// 대상 정보를 얻기
	COnlineUserInfo* pTarget = GetOnlineUserListManager()->FindByCharName(szTargetName);
	if(!pTarget)
	{
		char szError[512] = {0,};
		sprintf(szError, "CHATROOM_GM_OTHERPC_INFO_REQ -- if(!pTarget) \n");
		SC_ERROR(szError);
		sprintf(szError, "    szTargetName = %s\n", szTargetName);
		SC_ERROR(szError);

		// GS 에 유저없음 결과 보내기
		CPacketComposer packet(CHATROOM_MG_OTHERPC_INFO_ANS);
		packet << ActPCIID;
		packet << (GLOBAL_STRING_ID) DEFAULT_ERROR_ID; 
		//packet.PushBack(szTargetName, LEN_NAME);
		SENDPACKET_PLAINTEXT(packet);
		return;	
	}

	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pTarget->GetServerID());
	if(!pServerInfo/* || pServerInfo->GetServerType() != PEERTYPE_SERVER_GS*/)
	{
		char szError[512] = {0,};
		sprintf(szError, "CHATROOM_GM_OTHERPC_INFO_REQ -- if(!pServerInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "   ActPCIID = %d, szTargetName = %s \n", ActPCIID, szTargetName);
		SC_ERROR(szError);

		// GS 에 유저없음 결과 보내기
		CPacketComposer packet(CHATROOM_MG_OTHERPC_INFO_ANS);
		packet << ActPCIID;
		packet << (GLOBAL_STRING_ID) DEFAULT_ERROR_ID; 
		// packet.PushBack(szTargetName, LEN_NAME);
		SENDPACKET_PLAINTEXT(packet);
		return ;
	}

	// MG->GS 대상에게 요청 패킷 보내기
	CPacketComposer packet(CHATROOM_MG_OTHERPC_INFO_REQ);
	packet << wActPCWorldID;
	packet << wActPCServerID;
	packet << ActPCIID;
	packet.PushBack(szTargetName, LEN_NAME+1);
	CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHATROOM_GM_OTHERPC_INFO_ANS)
{
	GLOBAL_STRING_ID	ErrorID = 0;
	UINT16				wActPCWorldID;						// 요청자의 월드아이디
	UINT16				wActPCServerID;						// 요청자의 서버아이디
	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
	
	GU_ID				TargetID;
	CHARACTER_INFO2		charInfo2 = {0, };
	UINT16				iTotalSize;
	FIGURE_ITEM			stFigureItemList[MAX_FIGURE_SIZE + MAX_EQUIP_SIZE + MAX_FASHION_SIZE + MAX_PET_SIZE];
	/*UINT16				iTotalResult;
	EFFECT_DATA			stEffectData = {0, };*/
	PCSTATUS_STYLE		stStyle = {0, };

	GETVALUE(ErrorID);
	GETVALUE(wActPCWorldID);
	GETVALUE(wActPCServerID);
	GETVALUE(ActPCIID);
	if(0 == ErrorID)
	{
		GETVALUE(TargetID);
		GETDATA(&charInfo2, sizeof(CHARACTER_INFO2));
		GETVALUE(iTotalSize);
		GETDATA(stFigureItemList,sizeof(FIGURE_ITEM)*iTotalSize);
		GETDATA(&stStyle, sizeof(PCSTATUS_STYLE));

		CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(wActPCServerID);
		if(!pServerInfo/* || pServerInfo->GetServerType() != PEERTYPE_SERVER_GS*/)
		{
			char szError[512] = {0,};
			sprintf(szError, "CHATROOM_GM_OTHERPC_INFO_ANS -- if(!pServerInfo) \n");
			SC_ERROR(szError);
			sprintf(szError, "   ActPCIID = %d, TargetID = %d \n", ActPCIID, TargetID);
			SC_ERROR(szError);
			return ;				// 치명적인 오류.(정보요청한 사이에 서버가 사라졌다??)
		}

		// MG->GS 대상에게 요청 패킷 보내기
		CPacketComposer packet(CHATROOM_MG_OTHERPC_INFO_ANS);
		packet << ActPCIID;
		packet << ErrorID;
		packet << TargetID;
		packet.PushBack(&charInfo2, sizeof(CHARACTER_INFO2));
		packet << iTotalSize;
		packet.PushBack(stFigureItemList, sizeof(FIGURE_ITEM)*iTotalSize);
		packet.PushBack(&stStyle, sizeof(PCSTATUS_STYLE));
		CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	}
	else
	{
		CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(wActPCServerID);
		if(!pServerInfo/* || pServerInfo->GetServerType() != PEERTYPE_SERVER_GS*/)
		{
			char szError[512] = {0,};
			sprintf(szError, "CHATROOM_GM_OTHERPC_INFO_ANS -- if(!pServerInfo) \n");
			SC_ERROR(szError);
			sprintf(szError, "   ActPCIID = %d, TargetID = %d \n", ActPCIID, TargetID);
			SC_ERROR(szError);
			return ;				// 치명적인 오류.(정보요청한 사이에 서버가 사라졌다??)
		}

		CPacketComposer packet(CHATROOM_MG_OTHERPC_INFO_ANS);
		packet << ActPCIID;
		packet << ErrorID;
		CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHATROOM_GM_INVITE_REQ)
{
	UINT16				wActPCWorldID;						// 요청자의 월드아이디
	UINT16				wActPCServerID;						// 요청자의 서버아이디
	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
	//UINT32				uiTargetCharID = 0;
	TCHAR				szActorName[LEN_NAME+1];			// 초대 요청자의 이름
	TCHAR				szTargetName[LEN_NAME+1];			// 초대 대상의 이름
	CHATROOM_INFO		stChatRoomInfo = {0, };

	GETVALUE(wActPCWorldID);
	GETVALUE(wActPCServerID);
	GETVALUE(ActPCIID);
	//GETVALUE(uiTargetCharID);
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

	// 대상 정보를 얻기
	//COnlineUserInfo* pTarget = GetOnlineUserListManager()->FindByCharID(uiTargetCharID);
	COnlineUserInfo* pTarget = GetOnlineUserListManager()->FindByCharName(szTargetName);
	if(!pTarget)
	{
		char szError[512] = {0,};
		sprintf(szError, "CHATROOM_GM_INVITE_REQ -- if(!pTarget) \n");
		SC_ERROR(szError);
		sprintf(szError, "    szTargetName = %s\n", szTargetName);
		SC_ERROR(szError);

		// GS 에 유저없음 결과 보내기
		CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
		packet.PushBack(ActPCIID);
		//packet.PushBack(uiTargetCharID);
		packet.PushBack(szTargetName, LEN_NAME+1);
		packet.PushBack((GLOBAL_STRING_ID) 5008110); 
		SENDPACKET_PLAINTEXT(packet);
		return;	
	}

	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pTarget->GetServerID());
	if(!pServerInfo/* || pServerInfo->GetServerType() != PEERTYPE_SERVER_GS*/)
	{
		char szError[512] = {0,};
		sprintf(szError, "CHATROOM_GM_INVITE_REQ -- if(!pServerInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "   ActPCIID = %d, szTargetName = %s \n", ActPCIID, szTargetName);
		SC_ERROR(szError);

		// GS 에 유저없음 결과 보내기
		CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
		packet.PushBack(ActPCIID);
		//packet.PushBack(uiTargetCharID);
		packet.PushBack(szTargetName, LEN_NAME+1);
		packet.PushBack((GLOBAL_STRING_ID) 5008110); 
		SENDPACKET_PLAINTEXT(packet);
		return ;
	}

	// MG->GS 대상에게 초대 패킷 보내기
	CPacketComposer packet(CHATROOM_MG_INVITE_REQ);
	packet << wActPCWorldID;
	packet << wActPCServerID;
	packet << ActPCIID;
	//packet << uiTargetCharID;
	packet.PushBack(szActorName, LEN_NAME+1);
	packet.PushBack(szTargetName, LEN_NAME+1);
	/*packet << iInRoom;
	if(1 == iInRoom)
	{
		packet << uiRoomID;
		packet << uiRoomNo;
		packet << iPassword;
		if(1 == iPassword)
			packet.PushBack(szPassword, MAX_CHATROOM_PASSWORD_LEN);
	}*/
	packet.PushBack(&stChatRoomInfo, sizeof(CHATROOM_INFO));
	CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHATROOM_GM_INVITE_CHECK)
{
	UINT16				wWorldID;						// 월드아이디
	UINT16				wServerID;						// 서버아이디
	INSTANCE_ID			PCIID = 0;						// InstanceID
	TCHAR				szActorName[LEN_NAME+1];		// 초대 요청자의 이름
	TCHAR				szTargetName[LEN_NAME+1];		// 초대 대상의 이름

	GLOBAL_STRING_ID	ErrorID = 0;
	CHATROOM_INFO		stChatRoomInfo = {0, };

	GETVALUE(wWorldID);
	GETVALUE(wServerID);
	GETVALUE(PCIID);
	GETDATA(&szTargetName, LEN_NAME+1);
	szTargetName[LEN_NAME] = '\0';
	GETDATA(&szActorName, LEN_NAME+1);
	szActorName[LEN_NAME] = '\0';
	GETVALUE(ErrorID);

	if(0 == ErrorID)
	{
		GETDATA(&stChatRoomInfo, sizeof(CHATROOM_INFO));
	}

	COnlineUserInfo* pTarget = GetOnlineUserListManager()->FindByCharName(szTargetName);
	if(!pTarget)
	{
		char szError[512] = {0,};
		sprintf(szError, "CHATROOM_GM_INVITE_CHECK -- if(!pTarget) \n");
		SC_ERROR(szError);
		sprintf(szError, "    szTargetName = %s\n", szTargetName);
		SC_ERROR(szError);

		// 초대자의 서버에 유저없음 결과 보내기  Global String ID: 5008109 - 대화신청을 받을 수 없는 상태입니다. 잠시 후에 다시 시도 하세요.
		CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
		packet.PushBack(PCIID);
		//packet.PushBack(pTarget->GetCharID());
		packet.PushBack(szTargetName, LEN_NAME+1);
		packet.PushBack((GLOBAL_STRING_ID) 5008109);
		SENDPACKET_PLAINTEXT(packet);
		return;	
	}

	CServerInfo* pTargetServerInfo = GetServerManager()->GetServerInfo(pTarget->GetServerID());
	if(!pTargetServerInfo/* || pTargetServerInfo->GetServerType() != PEERTYPE_SERVER_GS*/)
	{
		char szError[512] = {0,};
		sprintf(szError, "CHATROOM_GM_INVITE_CHECK -- if(!pTargetServerInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "   ActPCIID = %d, szTargetName = %s \n", PCIID, szTargetName);
		SC_ERROR(szError);

		// 초대자의 서버에 유저없음 결과 보내기  Global String ID: 5008109 - 대화신청을 받을 수 없는 상태입니다. 잠시 후에 다시 시도 하세요.
		CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
		packet.PushBack(PCIID);
		//packet.PushBack(pTarget->GetCharID());
		packet.PushBack(szTargetName, LEN_NAME+1);
		packet.PushBack((GLOBAL_STRING_ID) 5008109);
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	if(0 != ErrorID)
	{
		CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
		packet.PushBack(PCIID);
		//packet.PushBack(pTarget->GetCharID());
		packet.PushBack(szActorName, LEN_NAME+1);
		packet.PushBack(ErrorID);
		CIOCPThread2::SendPacket_PlainText(pTargetServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
		return;
	}

	COnlineUserInfo* pActor = GetOnlineUserListManager()->FindByCharName(szActorName);
	if(!pActor)
	{
		char szError[512] = {0,};
		sprintf(szError, "CHATROOM_GM_INVITE_CHECK -- if(!pActor) \n");
		SC_ERROR(szError);
		sprintf(szError, "    szActorName = %s\n", szActorName);
		SC_ERROR(szError);

		// GS 에 유저없음 결과 보내기  Global String ID: 5008116 - 이미 지난 초대 메시지 입니다.
		CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
		packet.PushBack(PCIID);
		//packet.PushBack(pTarget->GetCharID());
		packet.PushBack(szActorName, LEN_NAME+1);
		packet.PushBack((GLOBAL_STRING_ID) 5008116);
		CIOCPThread2::SendPacket_PlainText(pTargetServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
		return;
	}

	CServerInfo* pActorServerInfo = GetServerManager()->GetServerInfo(pActor->GetServerID());
	if(!pActorServerInfo/* || pActorServerInfo->GetServerType() != PEERTYPE_SERVER_GS*/)
	{
		char szError[512] = {0,};
		sprintf(szError, "CHATROOM_GM_INVITE_CHECK -- if(!pActorServerInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "   ActPCIID = %d, szTargetName = %s \n", pActor->GetPCInstanceID(), szTargetName);
		SC_ERROR(szError);

		// GS 에 유저없음 결과 보내기  Global String ID: 5008116 - 이미 지난 초대 메시지 입니다.
		CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
		packet.PushBack(PCIID);
		//packet.PushBack(pTarget->GetCharID());
		packet.PushBack(szActorName, LEN_NAME+1);
		packet.PushBack((GLOBAL_STRING_ID) 5008116);
		CIOCPThread2::SendPacket_PlainText(pTargetServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
		return;
	}
	
	if(0 != stChatRoomInfo.uiID && 0 != stChatRoomInfo.uiRoomNo)
	{
		//// 인던인정보 구성
		//INDUNIN				stIndunIn;							// 인던입장정보
		//stIndunIn.uiLDTID = stChatRoomInfo.iCategory + CHATROOM_CATEGORY_NORMAL/*uiIndunLDTID*/;
		//stIndunIn.byType = INDUN_TYPE_CHATROOM;
		//stIndunIn.iGuildNum = 0; //_pActPC->GetGuild()->iGNum;
		//stIndunIn.uiTeamID = stChatRoomInfo.iCategory; //_pActPC->GetTeamID();
		//stIndunIn.iCharID = pTarget->GetCharID();
		//stIndunIn.uiID = stChatRoomInfo.uiID;

		//CIndunIn* pIndunIn = GetIndunInMgr()->Find(stChatRoomInfo.uiID);
		//if(pIndunIn) // 있으면 입장자 예약
		//{
		//	if(INDUNIN_STATUS_CREATE != pIndunIn->GetStatus())
		//	{
		//		char szError[512] = {0,};
		//		sprintf(szError, "CHATROOM_GM_INVITE_CHECK -- if(INDUNIN_STATUS_CREATE != pIndunIn->GetStatus()) \n");
		//		SC_ERROR(szError);
		//		sprintf(szError, "    uiID = %u, byStatus = %d \n", pIndunIn->GetID(), pIndunIn->GetStatus());
		//		SC_ERROR(szError);

				CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
				packet.PushBack(PCIID);
				//packet.PushBack(pTarget->GetCharID());
				packet.PushBack(szActorName, LEN_NAME+1);
				packet.PushBack((GLOBAL_STRING_ID) 5008116);
				CIOCPThread2::SendPacket_PlainText(pTargetServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
				//CIOCPThread2::SendPacket_PlainText(pActorServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
				return;
		//	}
		//	// 기존 서버 아이디 설정
		//	stIndunIn.wServerID = pIndunIn->GetData()->wServerID;
		//	// 인던 아이디 설정
		//	stIndunIn.uiID = pIndunIn->GetID();
		//}
		//else // 없으면 Error
		//{
		//	char szError[512] = {0,};
		//	sprintf(szError, "CHATROOM_GM_INVITE_CHECK -- pIndunIn is NULL!!! \n");
		//	SC_ERROR(szError);
		//	sprintf(szError, "    byType = %u, uiID = %d \n", stIndunIn.byType, stIndunIn.uiLDTID);
		//	SC_ERROR(szError);

		//	CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
		//	packet.PushBack(PCIID);
		//	packet.PushBack(szActorName, LEN_NAME+1);
		//	packet.PushBack((GLOBAL_STRING_ID) 5008116);
		//	CIOCPThread2::SendPacket_PlainText(pTargetServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
		//	return;
		//}

		//// 예약 요청 송신
		//CServerInfo* pIndunSv = GetServerManager()->GetServerInfo(stIndunIn.wServerID);
		//if(!pIndunSv)
		//{
		//	char szError[512] = {0,};
		//	sprintf(szError, "CHATROOM_GM_INVITE_CHECK -- if(!pIndunSv) \n");
		//	SC_ERROR(szError);
		//	sprintf(szError, "    uiID = %u, wServerID = %d \n", stIndunIn.uiID, stIndunIn.wServerID);
		//	SC_ERROR(szError);

		//	CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
		//	packet.PushBack(PCIID);
		//	packet.PushBack(szActorName, LEN_NAME+1);
		//	packet.PushBack((GLOBAL_STRING_ID) 5008116);
		//	CIOCPThread2::SendPacket_PlainText(pTargetServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
		//	return;
		//}

		//// 예약요청
		//CPacketComposer packet(CHATROOM_MG_RESERVE);
		//packet << pTargetServerInfo->GetServerID();
		//packet << PCIID;
		//packet.PushBack(&stIndunIn, sizeof(INDUNIN));
		//packet << byIsCreate;
		//packet.PushBack(&stChatRoomInfo, sizeof(CHATROOM_INFO));
		//packet << (UINT8)0;
		//CIOCPThread2::SendPacket_PlainText(pIndunSv->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	}
	else
	{
		// 인던인정보 구성
		INDUNIN stIndunIn = {0, };
		stIndunIn.uiLDTID = stChatRoomInfo.iCategory + CHATROOM_CATEGORY_NORMAL/*uiIndunLDTID*/;
		stIndunIn.byType = INDUN_TYPE_CHATROOM;
		stIndunIn.iGuildNum = 0; //_pActPC->GetGuild()->iGNum;
		stIndunIn.uiTeamID = stChatRoomInfo.iCategory; //_pActPC->GetTeamID();
		stIndunIn.iCharID = stChatRoomInfo.iMasterCharID;

		//
		UINT16 wBestIndunServerID = GetServerManager()->GetBestIndunServerID(wWorldID);
		if(0 == wBestIndunServerID)
		{
			char szError[512] = {0,};
			sprintf(szError, "CHATROOM_GM_INVITE_CHECK -- if(0 == wBestIndunServerID) \n");
			SC_ERROR(szError);
			sprintf(szError, "    new failed... \n");
			SC_ERROR(szError);

			// 5008104 : 더 이상 방을 만들 수 없습니다.. 
			/*ErrorID = 5008104;
			CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
			packet.PushBack(pActor->GetPCInstanceID());
			packet.PushBack(szTargetName, LEN_NAME+1);
			packet.PushBack(ErrorID);
			CIOCPThread2::SendPacket_PlainText(pActorServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());*/

			CPacketComposer packet2(CHATROOM_MG_INVITE_ANS);
			packet2.PushBack(PCIID);
			//packet.PushBack(pTarget->GetCharID());
			packet2.PushBack(szActorName, LEN_NAME+1);
			packet2.PushBack((GLOBAL_STRING_ID) 5008116);
			CIOCPThread2::SendPacket_PlainText(pTargetServerInfo->GetSocketContext(),packet2.GetBuffer(),packet2.GetLength());
			return;
		}

		CIndunIn* pIndunIn = NULL;
		// 중복되지않는 인던아이디 생성
		pIndunIn = GetIndunInMgr()->New();
		if(!pIndunIn)
		{
			char szError[512] = {0,};
			sprintf(szError, "CHATROOM_GM_INVITE_CHECK -- if(!pIndunIn) \n");
			SC_ERROR(szError);
			sprintf(szError, "    new failed... \n");
			SC_ERROR(szError);

			// 5008104 : 더 이상 방을 만들 수 없습니다.. 
			/*ErrorID = 5008104;
			CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
			packet.PushBack(pActor->GetPCInstanceID());
			packet.PushBack(szTargetName, LEN_NAME+1);
			packet.PushBack(ErrorID);
			CIOCPThread2::SendPacket_PlainText(pActorServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());*/

			CPacketComposer packet2(CHATROOM_MG_INVITE_ANS);
			packet2.PushBack(PCIID);
			//packet.PushBack(pTarget->GetCharID());
			packet2.PushBack(szActorName, LEN_NAME+1);
			packet2.PushBack((GLOBAL_STRING_ID) 5008116);
			CIOCPThread2::SendPacket_PlainText(pTargetServerInfo->GetSocketContext(),packet2.GetBuffer(),packet2.GetLength());
			return;
		}

		// 생성된 아이디로 설정하고 인던인정보를 저장합니다. *** 주의 : 인던아이디를 저장하지 않고 SetData()를 사용하면 아이디가 수정되는 비극이 벌어집니다. 
		// 인던인클래스 생성시 예약상태와 예약시간은 자동으로 설정됩니다.
		stIndunIn.uiID = pIndunIn->GetID();
		pIndunIn->SetData(&stIndunIn);

		// 인던입장정보추가
		if(!GetIndunInMgr()->Add(pIndunIn->GetID(), pIndunIn))
		{
			char szError[512] = {0,};
			sprintf(szError, "CHATROOM_GM_INVITE_CHECK -- if(!GetIndunInMgr()->Add()) \n");
			SC_ERROR(szError);
			sprintf(szError, "    uiID = %u, byStatus = %d \n", pIndunIn->GetID(), pIndunIn->GetStatus());
			SC_ERROR(szError);

			delete pIndunIn;

			//ErrorID = DEFAULT_ERROR_ID; // 에러 : New 실패
			//CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
			//packet.PushBack(pActor->GetPCInstanceID());
			//packet.PushBack(szTargetName, LEN_NAME+1);
			//packet.PushBack(ErrorID);
			//CIOCPThread2::SendPacket_PlainText(pActorServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());

			CPacketComposer packet2(CHATROOM_MG_INVITE_ANS);
			packet2.PushBack(PCIID);
			//packet.PushBack(pTarget->GetCharID());
			packet2.PushBack(szActorName, LEN_NAME+1);
			packet2.PushBack((GLOBAL_STRING_ID) 5008116);
			CIOCPThread2::SendPacket_PlainText(pTargetServerInfo->GetSocketContext(),packet2.GetBuffer(),packet2.GetLength());
			return;
		}

		// 방 정보 에도 추가..
		stChatRoomInfo.uiID = stIndunIn.uiID;

		// 인던 생성 여부 설정
		//UINT8 byIsCreate = 1;

		// 선택된 인던서버 아이디 설정
		stIndunIn.wServerID = wBestIndunServerID;
		pIndunIn->GetData()->wServerID = stIndunIn.wServerID;

		// 예약 요청 송신
		CServerInfo* pIndunServerInfo = GetServerManager()->GetServerInfo(stIndunIn.wServerID);
		if(!pIndunServerInfo)
		{
			char szError[512] = {0,};
			sprintf(szError, "CHATROOM_GM_INVITE_CHECK -- if(!pServerInfo) \n");
			SC_ERROR(szError);
			sprintf(szError, "    uiID = %u, wServerID = %d \n", stIndunIn.uiID, stIndunIn.wServerID);
			SC_ERROR(szError);

			ErrorID = DEFAULT_ERROR_ID; // 에러 : 아직 안만들어졌습니다. 잠시 후 다시 시도하세요.
			/*CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
			packet.PushBack(pActor->GetPCInstanceID());
			packet.PushBack(szTargetName, LEN_NAME+1);
			packet.PushBack(ErrorID);
			CIOCPThread2::SendPacket_PlainText(pActorServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());*/

			CPacketComposer packet2(CHATROOM_MG_INVITE_ANS);
			packet2.PushBack(PCIID);
			//packet.PushBack(pTarget->GetCharID());
			packet2.PushBack(szActorName, LEN_NAME+1);
			packet2.PushBack((GLOBAL_STRING_ID) 5008116);
			CIOCPThread2::SendPacket_PlainText(pTargetServerInfo->GetSocketContext(),packet2.GetBuffer(),packet2.GetLength());
			return;
		}

		COnlineUserInfo* pTarget = GetOnlineUserListManager()->FindByCharName(szTargetName);
		if(!pTarget)
		{
			char szError[512] = {0,};
			sprintf(szError, "CHATROOM_GM_INVITE_CHECK -- if(!pTarget) \n");
			SC_ERROR(szError);
			sprintf(szError, "    szTargetName = %s\n", szTargetName);
			SC_ERROR(szError);

			/*CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
			packet.PushBack(pActor->GetPCInstanceID());
			packet.PushBack(szTargetName, LEN_NAME+1);
			packet.PushBack(ErrorID);
			CIOCPThread2::SendPacket_PlainText(pActorServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());*/
			return;	
		}

		// 예약요청
		CPacketComposer packet(CHATROOM_MG_RESERVE);
		packet << pActorServerInfo->GetServerID();
		packet << pActor->GetPCInstanceID();
		packet.PushBack(&stIndunIn, sizeof(INDUNIN));
		packet << (UINT8)1/*byIsCreate*/;
		packet.PushBack(&stChatRoomInfo, sizeof(CHATROOM_INFO));
		packet << (UINT8)0;
		CIOCPThread2::SendPacket_PlainText(pIndunServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());

		// 예약요청
		stIndunIn.iCharID = pTarget->GetCharID();
		CPacketComposer packet2(CHATROOM_MG_RESERVE);
		packet2 << wServerID;
		packet2 << PCIID;
		packet2.PushBack(&stIndunIn, sizeof(INDUNIN));
		packet2 << (UINT8)0/*byIsCreate*/;
		packet2.PushBack(&stChatRoomInfo, sizeof(CHATROOM_INFO));
		packet2 << (UINT8)0;
		CIOCPThread2::SendPacket_PlainText(pIndunServerInfo->GetSocketContext(),packet2.GetBuffer(),packet2.GetLength());
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHATROOM_GM_INVITE_ANS)
{
	UINT16				wWorldID;						// 월드아이디
	UINT16				wServerID;						// 서버아이디
	INSTANCE_ID			PCIID = 0;						// InstanceID
	TCHAR				szActorName[LEN_NAME+1];		// 초대 요청자의 이름
	//UINT32				uiTargetCharID = 0;
	TCHAR				szTargetName[LEN_NAME+1];		// 초대 대상의 이름

	UINT8 iAllowed;
	CHATROOM_INFO		stChatRoomInfo = {0, };
	GLOBAL_STRING_ID	ErrorID = 0;

	GETVALUE(wWorldID);
	GETVALUE(wServerID);
	GETVALUE(PCIID);
	GETDATA(&szTargetName, LEN_NAME+1);
	szTargetName[LEN_NAME] = '\0';
	GETVALUE(iAllowed);
	GETDATA(&szActorName, LEN_NAME+1);
	szActorName[LEN_NAME] = '\0';
	GETDATA(&stChatRoomInfo, sizeof(CHATROOM_INFO)); // 만들어야할 방의 디폴트 정보(게임서버가 LDT 로부터 읽어 보냄.)
	GETVALUE(ErrorID);

	COnlineUserInfo* pActor = GetOnlineUserListManager()->FindByCharName(szActorName);
	if(!pActor)
	{
		char szError[512] = {0,};
		sprintf(szError, "CHATROOM_GM_INVITE_ANS -- if(!pActor) \n");
		SC_ERROR(szError);
		sprintf(szError, "    szTargetName = %s\n", szTargetName);
		SC_ERROR(szError);

		// GS 에 유저없음 결과 보내기  Global String ID: 5008116 - 이미 지난 초대 메시지 입니다.
		CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
		packet.PushBack(PCIID);
		//packet.PushBack(uiTargetCharID);
		packet.PushBack(szActorName, LEN_NAME+1);
		packet.PushBack((GLOBAL_STRING_ID) 5008116);
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pActor->GetServerID());
	if(!pServerInfo/* || pServerInfo->GetServerType() != PEERTYPE_SERVER_GS*/)
	{
		char szError[512] = {0,};
		sprintf(szError, "CHATROOM_GM_INVITE_ANS -- if(!pServerInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "   ActPCIID = %d, szTargetName = %s \n", pActor->GetPCInstanceID(), szTargetName);
		SC_ERROR(szError);

		// GS 에 유저없음 결과 보내기  Global String ID: 5008116 - 이미 지난 초대 메시지 입니다.
		CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
		packet.PushBack(PCIID);
		//packet.PushBack(uiTargetCharID);
		packet.PushBack(szActorName, LEN_NAME+1);
		packet.PushBack((GLOBAL_STRING_ID) 5008116);
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	if(0 != ErrorID)
	{
		CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
		packet.PushBack(pActor->GetPCInstanceID());
		//packet.PushBack(uiTargetCharID);
		packet.PushBack(szTargetName, LEN_NAME+1);
		packet.PushBack((GLOBAL_STRING_ID)ErrorID);
		CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
		return;
	}

	if(0 == iAllowed)						// 초대 거부.
	{
		// Global String ID: 5008108 - [%s]은(는) 대화방 초대를 거부하였습니다.
		CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
		packet.PushBack(pActor->GetPCInstanceID());
		//packet.PushBack(uiTargetCharID);
		packet.PushBack(szTargetName, LEN_NAME+1);
		packet.PushBack((GLOBAL_STRING_ID)5008108);
		CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
		return;
	}
	else
	{
		if(PEERTYPE_SERVER_PS == pServerInfo->GetServerType())
		{
			CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
			packet.PushBack(PCIID);
			//packet.PushBack(uiTargetCharID);
			packet.PushBack(szActorName, LEN_NAME+1);
			packet.PushBack((GLOBAL_STRING_ID) 5008116);						// 이미 지난 초대 메세지 입니다.
			SENDPACKET_PLAINTEXT(packet);
			return;
		}
		else if(PEERTYPE_SERVER_GS == pServerInfo->GetServerType())	// B가 수락하여 A가 위치한 채널서버에 A가 방을 생성하고 대화방에 진입시킨다..
		{
			CPacketComposer packet(CHATROOM_MG_INVITE_CHECK);
			packet.PushBack(wWorldID);
			packet.PushBack(wServerID);
			packet.PushBack(PCIID);
			//packet.PushBack(uiTargetCharID);
			packet.PushBack(szTargetName, LEN_NAME+1);
			packet.PushBack(iAllowed);
			packet.PushBack(szActorName, LEN_NAME+1);
			packet.PushBack(&stChatRoomInfo, sizeof(CHATROOM_INFO));
			CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
			return;
		}
		else			// if(PEERTYPE_SERVER_IDS == pServerInfo->GetServerType())
		{
			CIndunIn* pTemp = GetIndunInMgr()->Find(stChatRoomInfo.uiID);
			INDUNIN* pIndunIn = pTemp->GetData();
			if(!pIndunIn)
			{
				CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
				packet.PushBack(PCIID);
				//packet.PushBack(uiTargetCharID);
				packet.PushBack(szActorName, LEN_NAME+1);
				packet.PushBack((GLOBAL_STRING_ID) 5008116);						// 이미 지난 초대 메세지 입니다.
				SENDPACKET_PLAINTEXT(packet);
				return;
			}

			if(pActor->GetIndunID() == stChatRoomInfo.uiID && pActor->GetServerID() == pIndunIn->wServerID)
			{
				COnlineUserInfo* pTarget = GetOnlineUserListManager()->FindByCharName(szTargetName);
				if(!pTarget)
				{
					char szError[512] = {0,};
					sprintf(szError, "CHATROOM_GM_INVITE_CHECK -- if(!pTarget) \n");
					SC_ERROR(szError);
					sprintf(szError, "    szTargetName = %s\n", szTargetName);
					SC_ERROR(szError);

					/*CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
					packet.PushBack(pActor->GetPCInstanceID());
					packet.PushBack(szTargetName, LEN_NAME+1);
					packet.PushBack(ErrorID);
					CIOCPThread2::SendPacket_PlainText(pActorServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());*/
					return;	
				}
				// 예약요청
				INDUNIN stIndunIn;
				memcpy(&stIndunIn, pIndunIn, sizeof(INDUNIN));
				stIndunIn.iCharID = pTarget->GetCharID();
				CPacketComposer packet(CHATROOM_MG_RESERVE);
				packet << wServerID;
				packet << PCIID;
				packet.PushBack(&stIndunIn, sizeof(INDUNIN));
				packet << (UINT8)0/*byIsCreate*/;
				packet.PushBack(&stChatRoomInfo, sizeof(CHATROOM_INFO));
				packet << (UINT8)0;
				CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
			}
			else
			{
				CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
				packet.PushBack(PCIID);
				//packet.PushBack(uiTargetCharID);
				packet.PushBack(szActorName, LEN_NAME+1);
				packet.PushBack((GLOBAL_STRING_ID) 5008116);						// 이미 지난 초대 메세지 입니다.
				SENDPACKET_PLAINTEXT(packet);
				return;
			}
		//	// 인던인정보 구성
		//	INDUNIN stIndunIn;
		//	memset(&stIndunIn, 0, sizeof(INDUNIN));
		//	stIndunIn.uiLDTID = stChatRoomInfo.iCategory + CHATROOM_CATEGORY_NORMAL/*uiIndunLDTID*/;
		//	stIndunIn.byType = INDUN_TYPE_CHATROOM;
		//	stIndunIn.iGuildNum = 0; //_pActPC->GetGuild()->iGNum;
		//	stIndunIn.uiTeamID = stChatRoomInfo.iCategory; //_pActPC->GetTeamID();
		//	stIndunIn.iCharID = pActor->GetCharID();

		//	//
		//	UINT16 wBestIndunServerID = GetServerManager()->GetBestIndunServerID(wWorldID);
		//	if(0 == wBestIndunServerID)
		//	{
		//		char szError[512] = {0,};
		//		sprintf(szError, "CHATROOM_GM_INVITE_ANS -- if(0 == wBestIndunServerID) \n");
		//		SC_ERROR(szError);
		//		sprintf(szError, "    new failed... \n");
		//		SC_ERROR(szError);

		//		// 5008104 : 더 이상 방을 만들 수 없습니다.. 
		//		ErrorID = 5008104;
		//		CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
		//		packet << pActor->GetPCInstanceID();
		//		packet.PushBack(szTargetName, LEN_NAME);
		//		packet << ErrorID;
		//		CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());

		//		CPacketComposer packet2(CHATROOM_MG_INVITE_ANS);
		//		packet2 << PCIID;
		//		packet2.PushBack(szActorName, LEN_NAME);
		//		packet2 << (GLOBAL_STRING_ID) 5008116;
		//		SENDPACKET_PLAINTEXT(packet2);
		//		return;
		//	}

		//	CIndunIn* pIndunIn = NULL;
		//	// 중복되지않는 인던아이디 생성
		//	pIndunIn = GetIndunInMgr()->New();
		//	if(!pIndunIn)
		//	{
		//		char szError[512] = {0,};
		//		sprintf(szError, "CHATROOM_GM_INVITE_ANS -- if(!pIndunIn) \n");
		//		SC_ERROR(szError);
		//		sprintf(szError, "    new failed... \n");
		//		SC_ERROR(szError);

		//		// 5008104 : 더 이상 방을 만들 수 없습니다.. 
		//		ErrorID = 5008104;
		//		CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
		//		packet << pActor->GetPCInstanceID();
		//		packet.PushBack(szTargetName, LEN_NAME);
		//		packet << ErrorID;
		//		CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());

		//		CPacketComposer packet2(CHATROOM_MG_INVITE_ANS);
		//		packet2 << PCIID;
		//		packet2.PushBack(szActorName, LEN_NAME);
		//		packet2 << (GLOBAL_STRING_ID) 5008116;
		//		SENDPACKET_PLAINTEXT(packet2);
		//		return;
		//	}

		//	// 생성된 아이디로 설정하고 인던인정보를 저장합니다. *** 주의 : 인던아이디를 저장하지 않고 SetData()를 사용하면 아이디가 수정되는 비극이 벌어집니다. 
		//	// 인던인클래스 생성시 예약상태와 예약시간은 자동으로 설정됩니다.
		//	stIndunIn.uiID = pIndunIn->GetID();
		//	pIndunIn->SetData(&stIndunIn);

		//	// 인던입장정보추가
		//	if(!GetIndunInMgr()->Add(pIndunIn->GetID(), pIndunIn))
		//	{
		//		char szError[512] = {0,};
		//		sprintf(szError, "CHATROOM_GM_INVITE_ANS -- if(!GetIndunInMgr()->Add()) \n");
		//		SC_ERROR(szError);
		//		sprintf(szError, "    uiID = %u, byStatus = %d \n", pIndunIn->GetID(), pIndunIn->GetStatus());
		//		SC_ERROR(szError);

		//		delete pIndunIn;

		//		ErrorID = DEFAULT_ERROR_ID; // 에러 : New 실패
		//		CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
		//		packet << pActor->GetPCInstanceID();
		//		packet.PushBack(szTargetName, LEN_NAME);
		//		packet << ErrorID;
		//		CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());

		//		CPacketComposer packet2(CHATROOM_MG_INVITE_ANS);
		//		packet2 << PCIID;
		//		packet2.PushBack(szActorName, LEN_NAME);
		//		packet2 << (GLOBAL_STRING_ID) 5008116;
		//		SENDPACKET_PLAINTEXT(packet2);
		//		return;
		//	}

		//	// 방 정보 에도 추가..
		//	stChatRoomInfo.uiID = stIndunIn.uiID;

		//	// 인던 생성 여부 설정
		//	UINT8 byIsCreate = 1;

		//	// 선택된 인던서버 아이디 설정
		//	stIndunIn.wServerID = wBestIndunServerID;
		//	pIndunIn->GetData()->wServerID = stIndunIn.wServerID;

		//	// 예약 요청 송신
		//	CServerInfo* pIndunServerInfo = GetServerManager()->GetServerInfo(stIndunIn.wServerID);
		//	if(!pIndunServerInfo)
		//	{
		//		char szError[512] = {0,};
		//		sprintf(szError, "CHATROOM_GM_INVITE_ANS -- if(!pServerInfo) \n");
		//		SC_ERROR(szError);
		//		sprintf(szError, "    uiID = %u, wServerID = %d \n", stIndunIn.uiID, stIndunIn.wServerID);
		//		SC_ERROR(szError);

		//		ErrorID = DEFAULT_ERROR_ID; // 에러 : 아직 안만들어졌습니다. 잠시 후 다시 시도하세요.
		//		CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
		//		packet << pActor->GetPCInstanceID();
		//		packet.PushBack(szTargetName, LEN_NAME);
		//		packet << ErrorID;
		//		CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());

		//		CPacketComposer packet2(CHATROOM_MG_INVITE_ANS);
		//		packet2 << PCIID;
		//		packet2.PushBack(szActorName, LEN_NAME);
		//		packet2 << (GLOBAL_STRING_ID) 5008116;
		//		SENDPACKET_PLAINTEXT(packet2);
		//		return;
		//	}

		//	// 예약요청
		//	CPacketComposer packet(CHATROOM_MG_RESERVE);
		//	packet << pServerInfo->GetServerID();
		//	packet << pActor->GetPCInstanceID();
		//	packet.PushBack(&stIndunIn, sizeof(INDUNIN));
		//	packet << (UINT8)1/*byIsCreate*/;
		//	packet.PushBack(&stChatRoomInfo, sizeof(CHATROOM_INFO));
		//	packet << (UINT8)0;
		//	CIOCPThread2::SendPacket_PlainText(pIndunServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());

		//	COnlineUserInfo* pTarget = GetOnlineUserListManager()->FindByCharName(szTargetName);
		//	if(!pTarget)
		//	{
		//		char szError[512] = {0,};
		//		sprintf(szError, "CHATROOM_GM_INVITE_ANS -- if(!pTarget) \n");
		//		SC_ERROR(szError);
		//		sprintf(szError, "    szTargetName = %s\n", szTargetName);
		//		SC_ERROR(szError);

		//		CPacketComposer packet(CHATROOM_MG_INVITE_ANS);
		//		packet << pActor->GetPCInstanceID();
		//		packet.PushBack(szTargetName, LEN_NAME);
		//		packet << ErrorID;
		//		CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
		//		return;	
		//	}

		//	// 예약요청
		//	stIndunIn.iCharID = pTarget->GetCharID();
		//	CPacketComposer packet2(CHATROOM_MG_RESERVE);
		//	packet2 << wServerID;
		//	packet2 << PCIID;
		//	packet2.PushBack(&stIndunIn, sizeof(INDUNIN));
		//	packet2 << (UINT8)0/*byIsCreate*/;
		//	packet2.PushBack(&stChatRoomInfo, sizeof(CHATROOM_INFO));
		//	packet2 << (UINT8)0;
		//	CIOCPThread2::SendPacket_PlainText(pIndunServerInfo->GetSocketContext(),packet2.GetBuffer(),packet2.GetLength());
		}
	}
}
DEFINE_PACKET_END()

//DEFINE_PACKET_PROC(INDUN_GM_DESTROY)
//{
//	UINT32				uiIndunID;							// 인던아이디
//
//	GETVALUE(uiIndunID);
//
//	CIndunIn* pIndunIn = GetIndunInMgr()->Find(uiIndunID);
//	if(!pIndunIn)
//	{
//		// *** 치명적인 오류
//		char szError[512] = {0,};
//		sprintf(szError, "INDUN_GM_DESTROY -- if(!pIndunIn) \n");
//		SC_ERROR(szError);
//		sprintf(szError, "    uiID = %u \n", uiIndunID);
//		SC_ERROR(szError);
//		return;
//	}
//
//	// 파괴되는 인던의 정보를 로그로 남깁니다. 임시코드
//	{
//		char szError[512] = {0,};
//		sprintf(szError, "INDUN_GM_DESTROY -- Log \n");
//		SC_ERROR(szError);
//		sprintf(szError, "    uiID = %u, uiLDTID = %u, byType = %d, iGuildNum = %d \n", uiIndunID, pIndunIn->GetData()->uiLDTID, pIndunIn->GetData()->byType, pIndunIn->GetData()->iGuildNum);
//		SC_ERROR(szError);
//		sprintf(szError, "    uiTeamID = %u, iCharID = %d, wServerID = %d \n", pIndunIn->GetData()->uiTeamID, pIndunIn->GetData()->iCharID, pIndunIn->GetData()->wServerID);
//		SC_ERROR(szError);
//	}
//
//	GetIndunInMgr()->Delete(uiIndunID);
//}
//DEFINE_PACKET_END()
//
//// 인던 초기화 요청
////INDUN_GM_INIT,
//// UINT16			wActPCServerID;						// 요청자의 서버아이디
//// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
//// INT32			iActCharID;							// 요청자의 캐릭터 DB키
//// UINT32			uiActTeamID;						// 요청자의 팀아이디
//DEFINE_PACKET_PROC(INDUN_GM_INIT)
//{
//	UINT16				wActPCServerID;						// 요청자의 서버아이디
//	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
//	INT32				iActCharID;							// 요청자의 캐릭터 DB키
//	UINT32				uiActTeamID;						// 요청자의 팀아이디
//
//	GETVALUE(wActPCServerID);
//	GETVALUE(ActPCIID);
//	GETVALUE(iActCharID);
//	GETVALUE(uiActTeamID);
//
//	GLOBAL_STRING_ID	ErrorID = 0;
//	bool bHaveIndun = false; // 인던소유여부
//
//	CIndunIn* pIndunIn = NULL;
//	for(STL_IndunInList_i it = GetIndunInMgr()->GetIndunInList()->begin(); it != GetIndunInMgr()->GetIndunInList()->end();)
//	{
//		pIndunIn = (*it).second;
//		if(pIndunIn)
//		{
//			if(INDUN_TYPE_SOLO == pIndunIn->GetData()->byType && pIndunIn->GetData()->iCharID == iActCharID)
//			{
//				CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pIndunIn->GetData()->wServerID);
//				if(!pServerInfo)
//				{
//					char szError[512] = {0,};
//					sprintf(szError, "INDUN_GM_INIT -- if(!pServerInfo) \n");
//					SC_ERROR(szError);
//					sprintf(szError, "    uiID = %u, wServerID = %d, byType = %d, uiLDTID = %u \n", pIndunIn->GetID(), pIndunIn->GetData()->wServerID, pIndunIn->GetData()->byType, pIndunIn->GetData()->uiLDTID);
//					SC_ERROR(szError);
//
//					delete pIndunIn;
//					it = GetIndunInMgr()->GetIndunInList()->erase(it);
//					continue;
//				}
//
//				bHaveIndun = true;
//
//				// 인던초기화요청
//				CPacketComposer packet(INDUN_MG_INIT_RECV);
//				packet << wActPCServerID;
//				packet << ActPCIID;
//				packet << pIndunIn->GetID();
//				CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
//			}
//			else if(INDUN_TYPE_TEAM == pIndunIn->GetData()->byType && 0 < uiActTeamID && pIndunIn->GetData()->uiTeamID == uiActTeamID)
//			{
//				CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pIndunIn->GetData()->wServerID);
//				if(!pServerInfo)
//				{
//					char szError[512] = {0,};
//					sprintf(szError, "INDUN_GM_INIT -- if(!pServerInfo) \n");
//					SC_ERROR(szError);
//					sprintf(szError, "    uiID = %u, wServerID = %d, byType = %d, uiLDTID = %u \n", pIndunIn->GetID(), pIndunIn->GetData()->wServerID, pIndunIn->GetData()->byType, pIndunIn->GetData()->uiLDTID);
//					SC_ERROR(szError);
//
//					delete pIndunIn;
//					it = GetIndunInMgr()->GetIndunInList()->erase(it);
//					continue;
//				}
//
//				bHaveIndun = true;
//
//				// 인던초기화요청
//				CPacketComposer packet(INDUN_MG_INIT_RECV);
//				packet << wActPCServerID;
//				packet << ActPCIID;
//				packet << pIndunIn->GetID();
//				CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
//			}
//		}
//		++it;
//	}
//
//	if(!bHaveIndun) // 소유인던이 없으면 초기화할 인던 없다는 메세지필요
//	{
//		ErrorID = DEFAULT_ERROR_ID;
//		CPacketComposer packet(INDUN_MG_INIT);
//		packet << ActPCIID;
//		packet << 0;
//		packet << 50000007; // 현재 소유한 인던이 존재 하지 않습니다
//		SENDPACKET_PLAINTEXT(packet);
//	}
//}
//DEFINE_PACKET_END()
//
//// 인던 초기화 요청 결과
////INDUN_GM_INIT_RECV,
//// UINT16			wActPCServerID;						// 요청자의 서버아이디
//// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
//// UINT32			uiIndunID;							// 인던아이디
//// GLOBAL_STRING_ID	ErrorID;							// 에러아이디
//DEFINE_PACKET_PROC(INDUN_GM_INIT_RECV)
//{
//	UINT16				wActPCServerID;						// 요청자의 서버아이디
//	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
//	UINT32				uiIndunID;							// 인던아이디
//	GLOBAL_STRING_ID	ErrorID;							// 에러아이디
//
//	GETVALUE(wActPCServerID);
//	GETVALUE(ActPCIID);
//	GETVALUE(uiIndunID);
//	GETVALUE(ErrorID);
//
//	UINT32 uiIndunLDTID = 0;
//	
//	if(0 != ErrorID) // 실패인경우
//	{
//		if(0 < uiIndunID)
//		{
//			CIndunIn* pIndunIn = GetIndunInMgr()->Find(uiIndunID);
//			if(!pIndunIn)
//			{
//				// *** 치명적인 오류
//				char szError[512] = {0,};
//				sprintf(szError, "INDUN_GM_INIT_RECV -- if(!pIndunIn) \n");
//				SC_ERROR(szError);
//				sprintf(szError, "    uiID = %u \n", uiIndunID);
//				SC_ERROR(szError);
//				return;
//			}
//
//			uiIndunLDTID = pIndunIn->GetData()->uiLDTID;
//		}
//	}
//	else // 성공인경우(인던입장정보삭제)
//	{
//		if(0 < uiIndunID)
//		{
//			CIndunIn* pIndunIn = GetIndunInMgr()->Find(uiIndunID);
//			if(!pIndunIn)
//			{
//				// *** 치명적인 오류
//				char szError[512] = {0,};
//				sprintf(szError, "INDUN_GM_INIT_RECV -- if(!pIndunIn) \n");
//				SC_ERROR(szError);
//				sprintf(szError, "    uiID = %u \n", uiIndunID);
//				SC_ERROR(szError);
//				return;
//			}
//
//			uiIndunLDTID = pIndunIn->GetData()->uiLDTID;
//
//			// 파괴되는 인던의 정보를 로그로 남깁니다. 임시코드
//			{
//				char szError[512] = {0,};
//				sprintf(szError, "INDUN_GM_INIT_RECV -- Log \n");
//				SC_ERROR(szError);
//				sprintf(szError, "    uiID = %u, uiLDTID = %u, byType = %d, iGuildNum = %d \n", uiIndunID, pIndunIn->GetData()->uiLDTID, pIndunIn->GetData()->byType, pIndunIn->GetData()->iGuildNum);
//				SC_ERROR(szError);
//				sprintf(szError, "    uiTeamID = %u, iCharID = %d, wServerID = %d \n", pIndunIn->GetData()->uiTeamID, pIndunIn->GetData()->iCharID, pIndunIn->GetData()->wServerID);
//				SC_ERROR(szError);
//			}
//
//			GetIndunInMgr()->Delete(uiIndunID);
//		}
//	}
//
//	// 인던입장요청자의 서버정보를 가져옴
//	CServerInfo* pActPCServerInfo = GetServerManager()->GetServerInfo(wActPCServerID);
//	if(!pActPCServerInfo)
//	{
//		char szError[512] = {0,};
//		sprintf(szError, "INDUN_GM_INIT_RECV -- if(!pActPCServerInfo) \n");
//		SC_ERROR(szError);
//		sprintf(szError, "    uiID = %u, wActPCServerID = %d \n", uiIndunID, wActPCServerID);
//		SC_ERROR(szError);
//		return;
//	}
//
//	// 인던입장요청결과
//	CPacketComposer packet(INDUN_MG_INIT);
//	packet << ActPCIID;
//	packet << uiIndunLDTID;
//	packet << ErrorID;
//	CIOCPThread2::SendPacket_PlainText(pActPCServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
//}
//DEFINE_PACKET_END()
//
//DEFINE_PACKET_PROC(INDUNIN_GM_REGISTER)
//{
//	int					iCnt = 0;
//	INDUNIN				stIndunIn = {0,};
//
//	GETVALUE(iCnt);
//	if(iCnt > INDUNIN_MAX_PERPACKET) return; // 안전장치
//
//	for(int i=0; i<iCnt; i++)
//	{
//		GETDATA(&stIndunIn, sizeof(INDUNIN));
//
//		// 등록.
//		GetIndunInMgr()->Add(&stIndunIn);
//	}
//}
//DEFINE_PACKET_END()
//
//DEFINE_PACKET_PROC(PVPIN_GM_REGISTER)
//{
//	int					iCnt = 0;
//	PVPIN				stPVPIn = {0,};
//
//	GETVALUE(iCnt);
//	if(iCnt > PVPIN_MAX_PERPACKET) return; // 안전장치
//
//	for(int i=0; i<iCnt; i++)
//	{
//		GETDATA(&stPVPIn, sizeof(PVPIN));
//
//		// 등록.
//		GetPVPInMgr()->Add(&stPVPIn);
//	}
//}
//DEFINE_PACKET_END()
