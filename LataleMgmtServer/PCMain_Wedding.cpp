#include "StdAfx.h"
#include ".\pcmain.h"

#include "ServerMainThread.h"
#include "ServerManager.h"
#include "CPacketComposer.h"


// INSTANCE_ID		ActPCIID;						// 요청자인스턴스아이디
// char				szRcvCharName[LEN_NAME+1];		// 대상자캐릭터명
// GLOBAL_STRING_ID	ErrorID;						// 에러아이디
void CPCMain::SendPacket_WEDDING_MG_REQUEST(CSessionContext* pSessionContext, INSTANCE_ID ActPCIID, char* pszRcvCharName, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer objPacket(WEDDING_MG_REQUEST);
	objPacket.PushBack(ActPCIID);
	objPacket.PushBack(pszRcvCharName, LEN_NAME+1);
	objPacket.PushBack(ErrorID);
	SENDPACKET_PLAINTEXT(objPacket);
}

// UINT16			wActServerID;					// 요청자서버아이디
// INSTANCE_ID		ActPCIID;						// 요청자인스턴스아이디
// INSTANCE_ID		RcvPCIID;						// 대상자인스턴스아이디(대상자서버에서 검색용)
// char				szActCharName[LEN_NAME+1];		// 요청자캐릭터명
// char				szRcvCharName[LEN_NAME+1];		// 대상자캐릭터명
void CPCMain::SendPacket_WEDDING_MG_REQUEST_RECV(CSessionContext* pSessionContext, UINT16 wActServerID, INSTANCE_ID ActPCIID, INSTANCE_ID RcvPCIID, char* pszActCharName, char* pszRcvCharName, UINT8 ActGender)
{
	CPacketComposer objPacket(WEDDING_MG_REQUEST_RECV);
	objPacket.PushBack(wActServerID);
	objPacket.PushBack(ActPCIID);
	objPacket.PushBack(RcvPCIID);
	objPacket.PushBack(pszActCharName, LEN_NAME+1);
	objPacket.PushBack(pszRcvCharName, LEN_NAME+1);
	objPacket.PushBack(ActGender);
	SENDPACKET_PLAINTEXT(objPacket);
}

// UINT16					wActServerID;					// 요청자서버아이디
// INSTANCE_ID				ActPCIID;						// 요청자인스턴스아이디
// char						szActCharName[LEN_NAME+1];		// 요청자캐릭터명
// INSTANCE_ID				RcvPCIID;						// 대상자인스턴스아이디(대상자서버에서 검색용)
// CHARID					RcvCharID;						// 대상자 캐릭터아이디
// UINT16					wRcvServerID;					// 대상자서버아이디
// char						szRcvCharName[LEN_NAME+1];		// 대상자캐릭터명
// UINT8					iAccept;						// 수락여부
// GLOBAL_STRING_ID			ErrorID;						// 에러아이디
void CPCMain::SendPacket_WEDDING_MG_RESPONSE(CSessionContext* pSessionContext, UINT16 wActServerID, INSTANCE_ID ActPCIID, char* pszActCharName, UINT16 wRcvServerID, INSTANCE_ID RcvPCIID, CHARID RcvCharID, char* pszRcvCharName, UINT8 iAccept, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer objPacket(WEDDING_MG_RESPONSE);
	objPacket.PushBack(wActServerID);
	objPacket.PushBack(ActPCIID);
	objPacket.PushBack(pszActCharName, LEN_NAME+1);
	objPacket.PushBack(wRcvServerID);
	objPacket.PushBack(RcvPCIID);
	objPacket.PushBack(RcvCharID);
	objPacket.PushBack(pszRcvCharName, LEN_NAME+1);
	objPacket.PushBack(iAccept);
	objPacket.PushBack(ErrorID);
	SENDPACKET_PLAINTEXT(objPacket);
}

// UINT16			wActServerID;					// 요청자서버아이디
// INSTANCE_ID		ActPCIID;						// 요청자인스턴스아이디
// INSTANCE_ID		RcvPCIID;						// 대상자인스턴스아이디(대상자서버에서 검색용)
// char				szActCharName[LEN_NAME+1];		// 요청자캐릭터명
// char				szRcvCharName[LEN_NAME+1];		// 대상자캐릭터명
// CHARID			iActCharID;						// 요청자캐릭터아이디
void CPCMain::SendPacket_WEDDING_MG_RESPONSE_RECV(CSessionContext* pSessionContext, UINT16 wActServerID, INSTANCE_ID ActPCIID, INSTANCE_ID RcvPCIID, char* pszActCharName, char* pszRcvCharName, CHARID iActCharID, GLOBAL_STRING_ID ErrorID, UINT64 iWeddingID)
{
	CPacketComposer objPacket(WEDDING_MG_RESPONSE_RECV);
	objPacket.PushBack(wActServerID);
	objPacket.PushBack(ActPCIID);
	objPacket.PushBack(RcvPCIID);
	objPacket.PushBack(pszActCharName, LEN_NAME+1);
	objPacket.PushBack(pszRcvCharName, LEN_NAME+1);
	objPacket.PushBack(iActCharID);
	objPacket.PushBack(ErrorID);
	objPacket.PushBack(iWeddingID);
	SENDPACKET_PLAINTEXT(objPacket);
}

void CPCMain::SendPacket_WEDDING_MG_UPDATEMEMBER(CSessionContext* pSessionContext, INSTANCE_ID PCIID, UINT16 wPartServerID)
{
	CPacketComposer objPacket(WEDDING_MG_UPDATEMEMBER);
	objPacket.PushBack(PCIID);
	objPacket.PushBack(wPartServerID);
	SENDPACKET_PLAINTEXT(objPacket);
}

void CPCMain::SendPacket_WEDDING_MG_PARTING(CSessionContext* pSessionContext, CHARID ActCharID, CHARID PartCharID, TIMESTAMP_STRUCT partingTime)
{
	CPacketComposer objPacket(WEDDING_MG_PARTING);
	objPacket.PushBack(ActCharID);
	objPacket.PushBack(PartCharID);
	objPacket.PushBack(&partingTime, sizeof(TIMESTAMP_STRUCT));
	SENDPACKET_PLAINTEXT(objPacket);
}

void CPCMain::SendPacket_WEDDING_MG_PARTLOGIN(CSessionContext* pSessionContext, CHARID ActCharID, CHARID PartCharID)
{
	CPacketComposer objPacket(WEDDING_MG_PARTLOGIN);
	objPacket.PushBack(ActCharID);
	objPacket.PushBack(PartCharID);
	SENDPACKET_PLAINTEXT(objPacket);
}

void CPCMain::SendPacket_WEDDING_MG_UPDATE_LPM(CSessionContext* pSessionContext, CHARID ActCharID, CHARID PartCharID, UINT8 iLv, int iLPM)
{
	CPacketComposer objPacket(WEDDING_MG_UPDATE_LPM);
	objPacket.PushBack(ActCharID);
	objPacket.PushBack(PartCharID);
	objPacket.PushBack(iLv);
	objPacket.PushBack(iLPM);
	SENDPACKET_PLAINTEXT(objPacket);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: mijin
// Note		: 교제요청
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_WEDDING_GM_REQUEST(CSessionContext* pSessionContext, char* pszActCharName, char* pszRcvCharName, INT32 iActCharID, UINT16 wActServerID, INSTANCE_ID ActPCIID, UINT8 ActGender)
{
	GLOBAL_STRING_ID	ErrorID = 0;

	// 캐릭터명으로 대상자찾기
	COnlineUserInfo* pRcvUser = GetOnlineUserListManager()->FindByCharName(pszRcvCharName);
	if(!pRcvUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_GM_REQUEST -- if(!pRcvUser) \n");
		SC_ERROR(szError);
		sprintf(szError, "    pszActCharName = %s , pszRcvCharName = %s\n", pszActCharName, pszRcvCharName);
		SC_ERROR(szError);

		// GS 에 유저없음 결과 보내기
		ErrorID = 5006000; // 해당 캐릭터명을 찾을 수 없습니다.
		SendPacket_WEDDING_MG_REQUEST(pSessionContext, ActPCIID, pszRcvCharName, ErrorID);
		return;	
	}

	UINT16 wRcvServerID = pRcvUser->GetServerID();
	UINT32 RcvPCIID = pRcvUser->GetPCInstanceID(); // 대상자서버에서 검색의 용도로 사용

	// 대상자서버정보 검색
	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(wRcvServerID);
	if(!pServerInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_GM_REQUEST -- if(!pServerInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    pszActCharName = %s , pszRcvCharName = %s, wRcvServerID = %d \n", pszActCharName, pszRcvCharName, wRcvServerID);
		SC_ERROR(szError);

		// GS 에 유저없음 결과 보내기
		ErrorID = 5006000; // 해당 캐릭터명을 찾을 수 없습니다.
		SendPacket_WEDDING_MG_REQUEST(pSessionContext, ActPCIID, pszRcvCharName, ErrorID);
		return ;
	}

	// 대상자서버가 게임서버(GS, IDS, PS)가 아니면 없는것으로 처리
	if(!pServerInfo->IsGameServer())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_GM_REQUEST -- if(PEERTYPE_SERVER_GS != pServerInfo->GetServerType()...) \n");
		SC_ERROR(szError);
		sprintf(szError, "    pszActCharName = %s , pszRcvCharName = %s, wRcvServerID = %d \n", pszActCharName, pszRcvCharName, wRcvServerID);
		SC_ERROR(szError);

		// GS 에 유저없음 결과 보내기
		ErrorID = 5006000; // 해당 캐릭터명을 찾을 수 없습니다.
		SendPacket_WEDDING_MG_REQUEST(pSessionContext, ActPCIID, pszRcvCharName, ErrorID);
		return ;
	}
	
	// PVP인 경우 불가
	if(PEERTYPE_SERVER_PS == pServerInfo->GetServerType())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_GM_REQUEST -- if(PEERTYPE_SERVER_PS == pServerInfo->GetServerType()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    pszActCharName = %s , pszRcvCharName = %s, wRcvServerID = %d \n", pszActCharName, pszRcvCharName, wRcvServerID);
		SC_ERROR(szError);

		// GS 에 유저없음 결과 보내기
		ErrorID = 51000017; // GLOBAL_STRING_ID 51000017 : 격투장에 있는 캐릭터에게는 사용할 수 없습니다.
		SendPacket_WEDDING_MG_REQUEST(pSessionContext, ActPCIID, pszRcvCharName, ErrorID);
		return ;
	}

	// 대상자에게 교제요청 보내기
	SendPacket_WEDDING_MG_REQUEST_RECV(pServerInfo->GetSocketContext(), wActServerID, ActPCIID, RcvPCIID, pszActCharName, pszRcvCharName, ActGender);
}



void CPCMain::Proc_WEDDING_GM_REQUEST_RECV(CSessionContext* pSessionContext, UINT16 wActServerID, INSTANCE_ID ActPCIID, char* pszRcvCharName, GLOBAL_STRING_ID ErrorID)
{
	// 요청자서버정보 검색
	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(wActServerID);
	if(!pServerInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_GM_REQUEST_RECV -- if(!pServerInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    szRcvCharName = %s, wActServerID = %d \n", pszRcvCharName, wActServerID);
		SC_ERROR(szError);
		return ;
	}

	// 요청자에게 팀초대요청결과(에러) 보내기
	SendPacket_WEDDING_MG_REQUEST(pServerInfo->GetSocketContext(), ActPCIID, pszRcvCharName, ErrorID);
}



void CPCMain::Proc_WEDDING_GM_RESPONSE(CSessionContext* pSessionContext, char* pszActCharName, char* pszRcvCharName, INT32 iRcvCharID, UINT16 wRcvServerID, INSTANCE_ID RcvPCIID, UINT8	iAccept)
{
	GLOBAL_STRING_ID	ErrorID = 0;

	if(!iAccept) //거절
	{
		// 캐릭터명으로 요청자찾기
		COnlineUserInfo* pActUser = GetOnlineUserListManager()->FindByCharName(pszActCharName);
		if(!pActUser)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_GM_RESPONSE -- if(!pActUser) \n");
			SC_ERROR(szError);
			sprintf(szError, "    pszActCharName = %s , pszRcvCharName = %s\n", pszActCharName, pszRcvCharName);
			SC_ERROR(szError);
			return;	
		}

		UINT16 wActServerID = pActUser->GetServerID();
		UINT32 ActPCIID = pActUser->GetPCInstanceID(); // 요청자서버에서 검색의 용도로 사용
		//INT32 iActUserID = pActUser->GetUserID();
		//INT32 iActCharID = pActUser->GetCharID();

		// 요청자서버정보 검색
		CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(wActServerID);
		if(!pServerInfo)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_GM_RESPONSE -- if(!pServerInfo) \n");
			SC_ERROR(szError);
			sprintf(szError, "    pszActCharName = %s , pszRcvCharName = %s, wActServerID = %d \n", pszActCharName, pszRcvCharName, wActServerID);
			SC_ERROR(szError);
			return ;
		}

		// 요청자에게 교제응답 보내기
		SendPacket_WEDDING_MG_RESPONSE(pServerInfo->GetSocketContext(), wActServerID, ActPCIID, pszActCharName, wRcvServerID, RcvPCIID, iRcvCharID, pszRcvCharName, iAccept, ErrorID);
	}
	else //승락
	{
		// 캐릭터명으로 요청자찾기
		COnlineUserInfo* pActUser = GetOnlineUserListManager()->FindByCharName(pszActCharName);
		if(!pActUser)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_GM_RESPONSE -- if(!pActUser) \n");
			SC_ERROR(szError);
			sprintf(szError, "    pszActCharName = %s , pszRcvCharName = %s\n", pszActCharName, pszRcvCharName);
			SC_ERROR(szError);

			// GS 에 유저없음 결과 보내기
			ErrorID = 5006000; // 해당 캐릭터명을 찾을 수 없습니다.
			SendPacket_WEDDING_MG_RESPONSE(pSessionContext, wRcvServerID, RcvPCIID, pszActCharName, wRcvServerID, RcvPCIID, iRcvCharID, pszRcvCharName, iAccept, ErrorID);
			return;	
		}

		UINT16 wActServerID = pActUser->GetServerID();
		UINT32 ActPCIID = pActUser->GetPCInstanceID(); // 요청자서버에서 검색의 용도로 사용
		INT32 iActUserID = pActUser->GetUserID();
		INT32 iActCharID = pActUser->GetCharID();

		// 요청자서버정보 검색
		CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(wActServerID);
		if(!pServerInfo)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_GM_RESPONSE -- if(!pServerInfo) \n");
			SC_ERROR(szError);
			sprintf(szError, "    pszActCharName = %s , pszRcvCharName = %s, wActServerID = %d \n", pszActCharName, pszRcvCharName, wActServerID);
			SC_ERROR(szError);

			// GS 에 유저없음 결과 보내기
			ErrorID = 5006000; // 해당 캐릭터명을 찾을 수 없습니다.
			SendPacket_WEDDING_MG_RESPONSE(pSessionContext, wRcvServerID, RcvPCIID, pszActCharName, wRcvServerID, RcvPCIID, iRcvCharID, pszRcvCharName, iAccept, ErrorID);
			return ;
		}

		// 유저아이디로 대상자찾기
		COnlineUserInfo* pRcvUser = GetOnlineUserListManager()->FindByCharName(pszRcvCharName);
		if(!pRcvUser)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_GM_RESPONSE -- if(!pRcvUser) *** Error!!! \n");
			SC_ERROR(szError);
			sprintf(szError, "    pszActCharName = %s , pszRcvCharName = %s, iRcvUserID = %d \n", pszActCharName, pszRcvCharName, pRcvUser->GetUserID());
			SC_ERROR(szError);
			return;	
		}


		// 요청자에게 교제응답 보내기
		SendPacket_WEDDING_MG_RESPONSE(pServerInfo->GetSocketContext(), wActServerID, ActPCIID, pszActCharName, wRcvServerID, RcvPCIID, iRcvCharID, pszRcvCharName, iAccept, ErrorID);
	}
}


void CPCMain::Proc_WEDDING_GM_RESPONSE_RECV(CSessionContext* pSessionContext, char* szRcvCharName, char* szActCharName, INT32 iActCharID, UINT16 wActServerID, INSTANCE_ID ActPCIID, GLOBAL_STRING_ID ErrorID, UINT64 iWeddingID)
{
	//if(0 == ErrorID)
	//{
		// 캐릭터명으로 대상자찾기
		COnlineUserInfo* pRcvUser = GetOnlineUserListManager()->FindByCharName(szRcvCharName);
		if(!pRcvUser)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_GM_RESPONSE_RECV -- if(!pRcvUser) \n");
			SC_ERROR(szError);
			sprintf(szError, "    szActCharName = %s , szRcvCharName = %s\n", szActCharName, szRcvCharName);
			SC_ERROR(szError);

			//weddingID를 설정하기위함이니 대상자가 없으면 안보내준다
			return;	
		}

		UINT16 wRcvServerID = pRcvUser->GetServerID();
		UINT32 RcvPCIID = pRcvUser->GetPCInstanceID(); // 대상자서버에서 검색의 용도로 사용

		// 대상자서버정보 검색
		CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(wRcvServerID);
		if(!pServerInfo)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_GM_RESPONSE_RECV -- if(!pServerInfo) \n");
			SC_ERROR(szError);
			sprintf(szError, "    szActCharName = %s , szRcvCharName = %s, wRcvServerID = %d \n", szActCharName, szRcvCharName, wRcvServerID);
			SC_ERROR(szError);

			//weddingID를 설정하기위함이니 대상자가 없으면 안보내준다
			return ;
		}

		// 대상자에게 교제요청 보내기
		SendPacket_WEDDING_MG_RESPONSE_RECV(pServerInfo->GetSocketContext(), wActServerID, ActPCIID, RcvPCIID, szActCharName, szRcvCharName, iActCharID, ErrorID, iWeddingID);
	//}
	//else
	//{
	//	// 캐릭터명으로 대상자찾기
	//	COnlineUserInfo* pRcvUser = GetOnlineUserListManager()->FindByCharName(pszRcvCharName);
	//	if(!pRcvUser)
	//	{
	//		char szError[512] = {0,};
	//		sprintf(szError, "Proc_WEDDING_GM_RESPONSE_RECV -- if(!pRcvUser) \n");
	//		SC_ERROR(szError);
	//		sprintf(szError, "    pszActCharName = %s , pszRcvCharName = %s\n", pszActCharName, pszRcvCharName);
	//		SC_ERROR(szError);

	//		//weddingID를 설정하기위함이니 대상자가 없으면 안보내준다
	//		return;	
	//	}

	//	UINT16 wRcvServerID = pRcvUser->GetServerID();
	//	UINT32 RcvPCIID = pRcvUser->GetPCInstanceID(); // 대상자서버에서 검색의 용도로 사용

	//	// 대상자서버정보 검색
	//	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(wRcvServerID);
	//	if(!pServerInfo)
	//	{
	//		char szError[512] = {0,};
	//		sprintf(szError, "Proc_WEDDING_GM_RESPONSE_RECV -- if(!pServerInfo) \n");
	//		SC_ERROR(szError);
	//		sprintf(szError, "    pszActCharName = %s , pszRcvCharName = %s, wRcvServerID = %d \n", pszActCharName, pszRcvCharName, wRcvServerID);
	//		SC_ERROR(szError);

	//		//weddingID를 설정하기위함이니 대상자가 없으면 안보내준다
	//		return ;
	//	}

	//	// 대상자에게 교제요청 보내기
	//	SendPacket_WEDDING_MG_RESPONSE_RECV(pServerInfo->GetSocketContext(), wActServerID, ActPCIID, RcvPCIID, pszActCharName, pszRcvCharName, ErrorID);
	//}
}

void CPCMain::Proc_WEDDING_GM_UPDATEMEMBER(CSessionContext* pSessionContext, INSTANCE_ID PCIID, CHARID PartCharID)
{
	COnlineUserInfo* pPartUser = GetOnlineUserListManager()->FindByCharID(PartCharID);
	if(!pPartUser)
	{
		//로그오프
		SendPacket_WEDDING_MG_UPDATEMEMBER(pSessionContext, PCIID, 0);
		return;
	}

	UINT16 wPartServerID = pPartUser->GetServerID();

	// 요청자서버정보 검색
	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(wPartServerID);
	if(!pServerInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_GM_UPDATEMEMBER -- if(!pServerInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    PartCharID = %d, wPartServerID = %d \n", PartCharID, wPartServerID);
		SC_ERROR(szError);
		return ;
	}

	SendPacket_WEDDING_MG_UPDATEMEMBER(pSessionContext, PCIID, wPartServerID);
}


void CPCMain::Proc_WEDDING_GM_PARTING(CSessionContext* pSessionContext, CHARID ActCharID, CHARID PartCharID, TIMESTAMP_STRUCT partingTime)
{
	COnlineUserInfo* pPartUser = GetOnlineUserListManager()->FindByCharID(PartCharID);
	if(!pPartUser)
	{
		//로그오프
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_GM_PARTING -- if(!pPartUser) \n");
		SC_ERROR(szError);
		sprintf(szError, "    PartCharID = %d\n", PartCharID);
		SC_ERROR(szError);
		return ;
	}

	UINT16 wPartServerID = pPartUser->GetServerID();

	// 요청자서버정보 검색
	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(wPartServerID);
	if(!pServerInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_GM_PARTING -- if(!pServerInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    PartCharID = %d, wPartServerID = %d \n", PartCharID, wPartServerID);
		SC_ERROR(szError);
		return ;
	}

	SendPacket_WEDDING_MG_PARTING(pServerInfo->GetSocketContext(), ActCharID, PartCharID, partingTime);
}

void CPCMain::Proc_WEDDING_GM_PARTLOGIN(CSessionContext* pSessionContext, CHARID ActCharID, CHARID PartCharID)
{
	COnlineUserInfo* pPartUser = GetOnlineUserListManager()->FindByCharID(PartCharID);
	if(!pPartUser)
	{
		//로그오프
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_GM_PARTLOGIN -- if(!pPartUser) \n");
		SC_ERROR(szError);
		sprintf(szError, "    PartCharID = %d\n", PartCharID);
		SC_ERROR(szError);
		return ;
	}

	UINT16 wPartServerID = pPartUser->GetServerID();

	// 요청자서버정보 검색
	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(wPartServerID);
	if(!pServerInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_GM_PARTING -- if(!pServerInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    PartCharID = %d, wPartServerID = %d \n", PartCharID, wPartServerID);
		SC_ERROR(szError);
		return ;
	}

	SendPacket_WEDDING_MG_PARTLOGIN(pServerInfo->GetSocketContext(), ActCharID, PartCharID);
}

void CPCMain::Proc_WEDDING_GM_UPDATE_LPM(CSessionContext* pSessionContext, CHARID ActCharID, CHARID PartCharID, UINT8 iLv, int iLPM)
{
	COnlineUserInfo* pPartUser = GetOnlineUserListManager()->FindByCharID(PartCharID);
	if(!pPartUser)
	{
		//로그오프
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_GM_UPDATE_LPM -- if(!pPartUser) \n");
		SC_ERROR(szError);
		sprintf(szError, "    PartCharID = %d\n", PartCharID);
		SC_ERROR(szError);
		return ;
	}

	UINT16 wPartServerID = pPartUser->GetServerID();

	// 요청자서버정보 검색
	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(wPartServerID);
	if(!pServerInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_GM_UPDATE_LPM -- if(!pServerInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    PartCharID = %d, wPartServerID = %d \n", PartCharID, wPartServerID);
		SC_ERROR(szError);
		return ;
	}

	SendPacket_WEDDING_MG_UPDATE_LPM(pServerInfo->GetSocketContext(), ActCharID, PartCharID, iLv, iLPM);
}