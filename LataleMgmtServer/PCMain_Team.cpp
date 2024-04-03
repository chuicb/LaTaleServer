#include "StdAfx.h"
#include ".\pcmain.h"

#include "ServerMainThread.h"
#include "ServerManager.h"
#include "CPacketComposer.h"

#include "../LataleGameLogic/TeamManager.h"

// 팀초대 결과. 에러일 경우만 사용됨.
//TEAM_MG_REQUEST,
// INSTANCE_ID		ActPCIID;						// 요청자인스턴스아이디
// char				szRcvCharName[LEN_NAME+1];		// 대상자캐릭터명
// GLOBAL_STRING_ID	ErrorID;						// 에러아이디
void CPCMain::SendPacket_TEAM_MG_REQUEST(CSessionContext* pSessionContext, INSTANCE_ID ActPCIID, char* pszRcvCharName, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer objPacket(TEAM_MG_REQUEST);
	objPacket.PushBack(ActPCIID);
	objPacket.PushBack(pszRcvCharName, LEN_NAME+1);
	objPacket.PushBack(ErrorID);
	SENDPACKET_PLAINTEXT(objPacket);
}

// 팀초대. 대상자의 채널에 송신
//TEAM_MG_REQUEST_RECV,
// UINT16			wActServerID;					// 요청자서버아이디
// INSTANCE_ID		ActPCIID;						// 요청자인스턴스아이디
// INSTANCE_ID		RcvPCIID;						// 대상자인스턴스아이디(대상자서버에서 검색용)
// char				szActCharName[LEN_NAME+1];		// 요청자캐릭터명
// char				szRcvCharName[LEN_NAME+1];		// 대상자캐릭터명
void CPCMain::SendPacket_TEAM_MG_REQUEST_RECV(CSessionContext* pSessionContext, UINT16 wActServerID, INSTANCE_ID ActPCIID, INSTANCE_ID RcvPCIID, char* pszActCharName, char* pszRcvCharName)
{
	CPacketComposer objPacket(TEAM_MG_REQUEST_RECV);
	objPacket.PushBack(wActServerID);
	objPacket.PushBack(ActPCIID);
	objPacket.PushBack(RcvPCIID);
	objPacket.PushBack(pszActCharName, LEN_NAME+1);
	objPacket.PushBack(pszRcvCharName, LEN_NAME+1);
	SENDPACKET_PLAINTEXT(objPacket);
}

// 팀초대 수락 결과. 에러일 경우는 대상자에게만 송신. 성공이면 해당 채널의 멤버들에게 송신(채널마다 패킷을 1개만 받음)
//TEAM_MG_JOIN,
// UINT16					wActServerID;					// 요청자서버아이디
// INSTANCE_ID				ActPCIID;						// 요청자인스턴스아이디
// char						szActCharName[LEN_NAME+1];		// 요청자캐릭터명
// INSTANCE_ID				RcvPCIID;						// 대상자인스턴스아이디(대상자서버에서 검색용)
// UINT16					wRcvServerID;					// 대상자서버아이디
// char						szRcvCharName[LEN_NAME+1];		// 대상자캐릭터명
// GLOBAL_STRING_ID			ErrorID;						// 에러아이디
// UINT32					uiActTeamID;					// 요청자팀아이디
// UINT8					byLootingRule;					// 루팅룰(0:차례대로,1:랜덤,2:자유)
// int						iCnt;							// 팀원수
// TEAM_MEMBER_FORSERVER	stTeam_Member;					// 서버용팀원정보
// ...														// 팀원수만큼
void CPCMain::SendPacket_TEAM_MG_JOIN(CSessionContext* pSessionContext, UINT16 wActServerID, INSTANCE_ID ActPCIID, char* pszActCharName, UINT16 wRcvServerID, INSTANCE_ID RcvPCIID, char* pszRcvCharName, GLOBAL_STRING_ID ErrorID, CTeam* pActTeam)
{
	CPacketComposer objPacket(TEAM_MG_JOIN);
	objPacket.PushBack(wActServerID);
	objPacket.PushBack(ActPCIID);
	objPacket.PushBack(pszActCharName, LEN_NAME+1);
	objPacket.PushBack(wRcvServerID);
	objPacket.PushBack(RcvPCIID);
	objPacket.PushBack(pszRcvCharName, LEN_NAME+1);
	objPacket.PushBack(ErrorID);
	if(0 == ErrorID) // 성공이면 팀정보송신
	{
		objPacket.PushBack(pActTeam->GetID());
		objPacket.PushBack(pActTeam->GetLootingRule());
		objPacket.PushBack(pActTeam->GetMemberCnt());
		for(int i=0; i<pActTeam->GetMemberCnt(); i++)
		{
			objPacket.PushBack(pActTeam->GetMember(i), sizeof(TEAM_MEMBER_FORSERVER));
		}
		
		// 팀원들이 존재하는 서버들에게 패킷을 송신합니다.(중복하여 송신하지 않습니다. 한서버에 한번만 보냄)
		SendPacketToServerInTeam(pActTeam, objPacket);
	}
	else // 실패면 에러까지만 대상자에게 송신
	{
		SENDPACKET_PLAINTEXT(objPacket);
	}
}

// 팀탈퇴
//TEAM_MG_SECEDE,
// UINT32					uiActTeamID;					// 요청자팀아이디
// INT32					iActCharID;						// 요청자캐릭터DB키
void CPCMain::SendPacket_TEAM_MG_SECEDE(UINT32 uiActTeamID, INT32 iActCharID, CTeam* pActTeam)
{
	CPacketComposer objPacket(TEAM_MG_SECEDE);
	objPacket.PushBack(uiActTeamID);
	objPacket.PushBack(iActCharID);

	// 팀원들이 존재하는 서버들에게 패킷을 송신합니다.(중복하여 송신하지 않습니다. 한서버에 한번만 보냄)
	SendPacketToServerInTeam(pActTeam, objPacket);
}

// 강퇴
//TEAM_MG_EXPEL,
// UINT32					uiActTeamID;					// 요청자팀아이디
// INT32					iRcvCharID;						// 대상자캐릭터DB키
void CPCMain::SendPacket_TEAM_MG_EXPEL(UINT32 uiActTeamID, INT32 iRcvCharID, CTeam* pActTeam)
{
	CPacketComposer objPacket(TEAM_MG_EXPEL);
	objPacket.PushBack(uiActTeamID);
	objPacket.PushBack(iRcvCharID);

	// 팀원들이 존재하는 서버들에게 패킷을 송신합니다.(중복하여 송신하지 않습니다. 한서버에 한번만 보냄)
	SendPacketToServerInTeam(pActTeam, objPacket);
}

// 팀장변경
//TEAM_MG_CHANGECAPTAIN,
// UINT32					uiActTeamID;					// 요청자팀아이디
// INT32					iRcvCharID;						// 대상자캐릭터DB키
void CPCMain::SendPacket_TEAM_MG_CHANGECAPTAIN(UINT32 uiActTeamID, INT32 iRcvCharID, CTeam* pActTeam)
{
	CPacketComposer objPacket(TEAM_MG_CHANGECAPTAIN);
	objPacket.PushBack(uiActTeamID);
	objPacket.PushBack(iRcvCharID);

	// 팀원들이 존재하는 서버들에게 패킷을 송신합니다.(중복하여 송신하지 않습니다. 한서버에 한번만 보냄)
	SendPacketToServerInTeam(pActTeam, objPacket);
}

// 루팅룰변경
//TEAM_MG_CHANGELOOTINGRULE,
// UINT32					uiActTeamID;					// 요청자팀아이디
// UINT8					byLootingRule;					// 새루팅룰
void CPCMain::SendPacket_TEAM_MG_CHANGELOOTINGRULE(UINT32 uiActTeamID, UINT8 byLootingRule, CTeam* pActTeam)
{
	CPacketComposer objPacket(TEAM_MG_CHANGELOOTINGRULE);
	objPacket.PushBack(uiActTeamID);
	objPacket.PushBack(byLootingRule);

	// 팀원들이 존재하는 서버들에게 패킷을 송신합니다.(중복하여 송신하지 않습니다. 한서버에 한번만 보냄)
	SendPacketToServerInTeam(pActTeam, objPacket);
}

// 팀원정보갱신(팀원정보갱신을 MS가 감지하여 보냄) 채널이동, 포탈시(레벨업,캐쉬샵인시에는 채널내에만 알려줌)
//TEAM_MG_UPDATEMEMBER,
// UINT32					uiActTeamID;					// 요청자팀아이디
// TEAM_MEMBER_FORSERVER	stTeam_Member;					// 서버용팀원정보
void CPCMain::SendPacket_TEAM_MG_UPDATEMEMBER(UINT32 uiActTeamID, TEAM_MEMBER_FORSERVER* pMember, CTeam* pActTeam)
{
	CPacketComposer objPacket(TEAM_MG_UPDATEMEMBER);
	objPacket.PushBack(uiActTeamID);
	objPacket.PushBack(pMember, sizeof(TEAM_MEMBER_FORSERVER));

	// 팀원들이 존재하는 서버들에게 패킷을 송신합니다.(중복하여 송신하지 않습니다. 한서버에 한번만 보냄)
	SendPacketToServerInTeam(pActTeam, objPacket);
}

// 팀정보송신(채널이동한 유저에게 팀정보 송신시 사용)
//WORLD_MG_ENTER_TEAM,
// INSTANCE_ID				ActPCIID;						// 요청자인스턴스아이디
// UINT32					uiActTeamID;					// 요청자팀아이디
// UINT8					byLootingRule;					// 루팅룰(0:차례대로,1:랜덤,2:자유)
// int						iCnt;							// 팀원수
// TEAM_MEMBER_FORSERVER	stTeam_Member;					// 서버용팀원정보
// ...														// 팀원수만큼
void CPCMain::SendPacket_WORLD_MG_ENTER_TEAM(CSessionContext* pSessionContext, INSTANCE_ID ActPCIID, CTeam* pActTeam)
{
	CPacketComposer objPacket(WORLD_MG_ENTER_TEAM);
	objPacket.PushBack(ActPCIID);
	objPacket.PushBack(pActTeam->GetID());
	objPacket.PushBack(pActTeam->GetLootingRule());
	objPacket.PushBack(pActTeam->GetMemberCnt());
	for(int i=0; i<pActTeam->GetMemberCnt(); i++)
	{
		objPacket.PushBack(pActTeam->GetMember(i), sizeof(TEAM_MEMBER_FORSERVER));
	}
	SENDPACKET_PLAINTEXT(objPacket);
}






////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.28 dhpark
// Note		: 팀요청
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TEAM_GM_REQUEST(CSessionContext* pSessionContext, char* pszActCharName, char* pszRcvCharName, UINT32 uiActTeamID, INT32 iActCharID, UINT16 wActServerID, INSTANCE_ID ActPCIID)
{
	GLOBAL_STRING_ID	ErrorID = 0;

	// 요청자가 이미 팀이 있으면
	CTeam* pActTeam = GetTeamMgr()->Find(uiActTeamID);
	if(pActTeam)
	{
		// 요청자가 팀원인지 검사
		TEAM_MEMBER_FORSERVER* pTeamMember = pActTeam->FindMember(iActCharID);
		if(!pTeamMember)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_TEAM_GM_REQUEST -- if(!pTeamMember) \n");
			SC_ERROR(szError);
			sprintf(szError, "    pszActCharName = %s , pszRcvCharName = %s, uiActTeamID = %u \n", pszActCharName, pszRcvCharName, uiActTeamID);
			SC_ERROR(szError);

			ErrorID = DEFAULT_ERROR_ID;
			SendPacket_TEAM_MG_REQUEST(pSessionContext, ActPCIID, pszRcvCharName, ErrorID);
			return;	
		}

		// 최대인원 검사
		if(TEAM_MAX_MEMBER <= pActTeam->GetMemberCnt())
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_TEAM_GM_REQUEST -- if(TEAM_MAX_MEMBER <= pActTeam->GetMemberCnt()) \n");
			SC_ERROR(szError);
			sprintf(szError, "    pszActCharName = %s , pszRcvCharName = %s, uiActTeamID = %u, iMemberCnt = %d \n", pszActCharName, pszRcvCharName, uiActTeamID, pActTeam->GetMemberCnt());
			SC_ERROR(szError);

			ErrorID = DEFAULT_ERROR_ID;
			SendPacket_TEAM_MG_REQUEST(pSessionContext, ActPCIID, pszRcvCharName, ErrorID);
			return;	
		}
	}

	// 캐릭터명으로 대상자찾기
	COnlineUserInfo* pRcvUser = GetOnlineUserListManager()->FindByCharName(pszRcvCharName);
	if(!pRcvUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_REQUEST -- if(!pRcvUser) \n");
		SC_ERROR(szError);
		sprintf(szError, "    pszActCharName = %s , pszRcvCharName = %s\n", pszActCharName, pszRcvCharName);
		SC_ERROR(szError);

		// GS 에 유저없음 결과 보내기
		ErrorID = 5013000; // GLOBAL_STRING_ID 5013000 : ## 님을 찾을 수 없습니다.
		SendPacket_TEAM_MG_REQUEST(pSessionContext, ActPCIID, pszRcvCharName, ErrorID);
		return;	
	}

	UINT16 wRcvServerID = pRcvUser->GetServerID();
	UINT32 RcvPCIID = pRcvUser->GetPCInstanceID(); // 대상자서버에서 검색의 용도로 사용

	// 대상자서버정보 검색
	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(wRcvServerID);
	if(!pServerInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_REQUEST -- if(!pServerInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    pszActCharName = %s , pszRcvCharName = %s, wRcvServerID = %d \n", pszActCharName, pszRcvCharName, wRcvServerID);
		SC_ERROR(szError);

		// GS 에 유저없음 결과 보내기
		ErrorID = 5013000; // GLOBAL_STRING_ID 5013000 : ## 님을 찾을 수 없습니다.
		SendPacket_TEAM_MG_REQUEST(pSessionContext, ActPCIID, pszRcvCharName, ErrorID);
		return ;
	}

	// 대상자서버가 게임서버(GS, IDS, PS)가 아니면 없는것으로 처리
	if(!pServerInfo->IsGameServer())
	//if(PEERTYPE_SERVER_GS != pServerInfo->GetServerType()
	//	&& PEERTYPE_SERVER_IDS != pServerInfo->GetServerType()
	//	&& PEERTYPE_SERVER_PS != pServerInfo->GetServerType())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_REQUEST -- if(PEERTYPE_SERVER_GS != pServerInfo->GetServerType()...) \n");
		SC_ERROR(szError);
		sprintf(szError, "    pszActCharName = %s , pszRcvCharName = %s, wRcvServerID = %d \n", pszActCharName, pszRcvCharName, wRcvServerID);
		SC_ERROR(szError);

		// GS 에 유저없음 결과 보내기
		ErrorID = 5013000; // GLOBAL_STRING_ID 5013000 : ## 님을 찾을 수 없습니다.
		SendPacket_TEAM_MG_REQUEST(pSessionContext, ActPCIID, pszRcvCharName, ErrorID);
		return ;
	}
	
	// PVP인 경우 불가
	if(PEERTYPE_SERVER_PS == pServerInfo->GetServerType())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_REQUEST -- if(PEERTYPE_SERVER_PS == pServerInfo->GetServerType()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    pszActCharName = %s , pszRcvCharName = %s, wRcvServerID = %d \n", pszActCharName, pszRcvCharName, wRcvServerID);
		SC_ERROR(szError);

		// GS 에 유저없음 결과 보내기
		ErrorID = 51000017; // GLOBAL_STRING_ID 51000017 : 격투장에 있는 캐릭터에게는 사용할 수 없습니다.
		SendPacket_TEAM_MG_REQUEST(pSessionContext, ActPCIID, pszRcvCharName, ErrorID);
		return ;
	}

	// 대상자에게 팀초대요청 보내기
	SendPacket_TEAM_MG_REQUEST_RECV(pServerInfo->GetSocketContext(), wActServerID, ActPCIID, RcvPCIID, pszActCharName, pszRcvCharName);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.28 dhpark
// Note		: 팀초대 결과. 에러일 경우만 사용됨.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TEAM_GM_REQUEST_RECV(CSessionContext* pSessionContext, UINT16 wActServerID, INSTANCE_ID ActPCIID, char* pszRcvCharName, GLOBAL_STRING_ID ErrorID)
{
	// 요청자서버정보 검색
	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(wActServerID);
	if(!pServerInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_REQUEST_RECV -- if(!pServerInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    szRcvCharName = %s, wActServerID = %d \n", pszRcvCharName, wActServerID);
		SC_ERROR(szError);
		return ;
	}

	// 요청자에게 팀초대요청결과(에러) 보내기
	SendPacket_TEAM_MG_REQUEST(pServerInfo->GetSocketContext(), ActPCIID, pszRcvCharName, ErrorID);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.28 dhpark
// Note		: 팀초대 수락
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TEAM_GM_JOIN(CSessionContext* pSessionContext, char* pszActCharName, char* pszRcvCharName, INT32 iRcvUserID, INT32 iRcvCharID, UINT16 wRcvServerID, INSTANCE_ID RcvPCIID)
{
	GLOBAL_STRING_ID	ErrorID = 0;

	// 캐릭터명으로 요청자찾기
	COnlineUserInfo* pActUser = GetOnlineUserListManager()->FindByCharName(pszActCharName);
	if(!pActUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_JOIN -- if(!pActUser) \n");
		SC_ERROR(szError);
		sprintf(szError, "    pszActCharName = %s , pszRcvCharName = %s\n", pszActCharName, pszRcvCharName);
		SC_ERROR(szError);

		// 에러일 경우는 pszActCharName만 요청자 정보고 나머지는 대상자정보로 채웁니다.
		ErrorID = 5013000; // GLOBAL_STRING_ID 5013000 : ## 님을 찾을 수 없습니다.
		SendPacket_TEAM_MG_JOIN(pSessionContext, wRcvServerID, RcvPCIID, pszActCharName, wRcvServerID, RcvPCIID, pszRcvCharName, ErrorID);
		return;	
	}

	UINT16 wActServerID = pActUser->GetServerID();
	UINT32 ActPCIID = pActUser->GetPCInstanceID();
	INT32 iActUserID = pActUser->GetUserID();
	INT32 iActCharID = pActUser->GetCharID();
	UINT32 uiActTeamID = pActUser->GetTeamID();

	// 요청자서버정보 검색
	CServerInfo* pActServerInfo = GetServerManager()->GetServerInfo(wActServerID);
	if(!pActServerInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_JOIN -- if(!pActServerInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    pszActCharName = %s , pszRcvCharName = %s, wActServerID = %d \n", pszActCharName, pszRcvCharName, wActServerID);
		SC_ERROR(szError);

		// GS 에 유저없음 결과 보내기
		// 에러일 경우는 pszActCharName만 요청자 정보고 나머지는 대상자정보로 채웁니다.
		ErrorID = 5013000; // GLOBAL_STRING_ID 5013000 : ## 님을 찾을 수 없습니다.
		SendPacket_TEAM_MG_JOIN(pSessionContext, wRcvServerID, RcvPCIID, pszActCharName, wRcvServerID, RcvPCIID, pszRcvCharName, ErrorID);
		return;
	}

	// 유저아이디로 대상자찾기
	COnlineUserInfo* pRcvUser = GetOnlineUserListManager()->Find(iRcvUserID);
	if(!pRcvUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_JOIN -- if(!pRcvUser) *** Error!!! \n");
		SC_ERROR(szError);
		sprintf(szError, "    pszActCharName = %s , pszRcvCharName = %s, iRcvUserID = %d \n", pszActCharName, pszRcvCharName, iRcvUserID);
		SC_ERROR(szError);
		return;	
	}

	// 2007.09.16 dhpark 대상자 정보 검사(이미 팀원인지).
	UINT32 uiRcvTeamID = pRcvUser->GetTeamID();
	if(0 != uiRcvTeamID)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_JOIN -- if(!pActTeam->AddMember()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    pszActCharName = %s , pszRcvCharName = %s, uiRcvTeamID = %u \n", pszActCharName, pszRcvCharName, uiRcvTeamID);
		SC_ERROR(szError);

		// 에러일 경우는 pszActCharName만 요청자 정보고 나머지는 대상자정보로 채웁니다.
		// GLOBAL_STRING_ID 4002004 : ## 님의 팀에 가입하실 수 없습니다.
		ErrorID = 4002004;
		SendPacket_TEAM_MG_JOIN(pSessionContext, wRcvServerID, RcvPCIID, pszActCharName, wRcvServerID, RcvPCIID, pszRcvCharName, ErrorID);
		return;	
	}

	// 요청자가 이미 팀이 있으면
	CTeam* pActTeam = GetTeamMgr()->Find(uiActTeamID);
	if(pActTeam) // 요청자가 팀에 속해있는 경우
	{
		// 요청자가 팀원인지 검사
		TEAM_MEMBER_FORSERVER* pActMember = pActTeam->FindMember(iActCharID);
		if(!pActMember)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_TEAM_GM_JOIN -- if(!pActMember) \n");
			SC_ERROR(szError);
			sprintf(szError, "    pszActCharName = %s , pszRcvCharName = %s, uiActTeamID = %u \n", pszActCharName, pszRcvCharName, uiActTeamID);
			SC_ERROR(szError);

			// 에러일 경우는 pszActCharName만 요청자 정보고 나머지는 대상자정보로 채웁니다.
			ErrorID = DEFAULT_ERROR_ID_TARGET;
			SendPacket_TEAM_MG_JOIN(pSessionContext, wRcvServerID, RcvPCIID, pszActCharName, wRcvServerID, RcvPCIID, pszRcvCharName, ErrorID);
			return;	
		}

		TEAM_MEMBER_FORSERVER stRcvMember;
		memset(&stRcvMember, 0, sizeof(TEAM_MEMBER_FORSERVER));

		// 대상자 멤버정보 설정
		SetTeamMember(&stRcvMember, pRcvUser, (UINT8)TEAM_GRADE_NONE);

		// AddMember() 함수 내에 최대 팀원수 검사가 포함되어 있습니다.
		if(!pActTeam->AddMember(&stRcvMember))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_TEAM_GM_JOIN -- if(!pActTeam->AddMember()) \n");
			SC_ERROR(szError);
			sprintf(szError, "    pszActCharName = %s , pszRcvCharName = %s, uiActTeamID = %u, iMemberCnt = %d \n", pszActCharName, pszRcvCharName, uiActTeamID, pActTeam->GetMemberCnt());
			SC_ERROR(szError);

			// 에러일 경우는 pszActCharName만 요청자 정보고 나머지는 대상자정보로 채웁니다.
			// GLOBAL_STRING_ID 4002004 : ## 님의 팀에 가입하실 수 없습니다.
			ErrorID = 4002004;
			SendPacket_TEAM_MG_JOIN(pSessionContext, wRcvServerID, RcvPCIID, pszActCharName, wRcvServerID, RcvPCIID, pszRcvCharName, ErrorID);
			return;	
		}
		pRcvUser->SetTeamID(pActTeam->GetID());
	}
	else // 팀이 없는 경우
	{
		TEAM_MEMBER_FORSERVER stActMember, stRcvMember;
		memset(&stActMember, 0, sizeof(TEAM_MEMBER_FORSERVER));
		memset(&stRcvMember, 0, sizeof(TEAM_MEMBER_FORSERVER));

		// 요청자 멤버정보 설정
		SetTeamMember(&stActMember, pActUser, (UINT8)TEAM_GRADE_CAPTAIN);

		// 대상자 멤버정보 설정
		SetTeamMember(&stRcvMember, pRcvUser, (UINT8)TEAM_GRADE_NONE);

		// 팀을 만듭니다.
		pActTeam = GetTeamMgr()->New();
		if(!pActTeam)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_TEAM_GM_JOIN() -- if(!pActTeam) *** Error!!! \n");
			SC_ERROR(szError);
			sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d] \n", pszActCharName, iActCharID, pszRcvCharName, iRcvCharID);
			SC_ERROR(szError);
			return;
		}
		pActTeam->AddMember(&stActMember);
		pActTeam->AddMember(&stRcvMember);
		if(!GetTeamMgr()->Add(pActTeam->GetID(), pActTeam))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_TEAM_GM_JOIN() -- if(!GetTeamMgr()->Add()) *** Error!!! \n");
			SC_ERROR(szError);
			sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], uiActTeamID = %u\n", pszActCharName, iActCharID, pszRcvCharName, iRcvCharID, pActTeam->GetID());
			SC_ERROR(szError);

			delete pActTeam;
			return;
		}
		pActUser->SetTeamID(pActTeam->GetID());
		pRcvUser->SetTeamID(pActTeam->GetID());
	}

	// 팀멤버들의 정보를 최신으로 갱신
	RefreshTeamMembers(pActTeam);

	// 모든 팀원들이 있는 채널에 팀정보를 송신합니다. 팀원마다 보내지 않고 팀원이 있는 서버마다 1번씩만 보내야합니다. ^^;;
	ErrorID = 0;
	SendPacket_TEAM_MG_JOIN(pSessionContext, wActServerID, ActPCIID, pszActCharName, wRcvServerID, RcvPCIID, pszRcvCharName, ErrorID, pActTeam);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.28 dhpark
// Note		: 팀탈퇴
//			: pSessionContext를 사용하지 않습니다. NULL로도 들어옴. 사용금지
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TEAM_GM_SECEDE(CSessionContext* pSessionContext, UINT32 uiActTeamID, INT32 iActCharID)
{
	// 팀검색
	CTeam* pActTeam = GetTeamMgr()->Find(uiActTeamID);
	if(!pActTeam)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_SECEDE -- if(!pActTeam) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiActTeamID = %u, iActCharID = %d \n", uiActTeamID, iActCharID);
		SC_ERROR(szError);
		return;
	}

	// 요청자가 팀원인지 검사
	TEAM_MEMBER_FORSERVER* pActMember = pActTeam->FindMember(iActCharID);
	if(!pActMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_SECEDE -- if(!pActMember) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiActTeamID = %u, iActCharID = %d \n", uiActTeamID, iActCharID);
		SC_ERROR(szError);
		return;	
	}

	// 요청자 유저정보 검색
	COnlineUserInfo* pActUser = GetOnlineUserListManager()->Find(pActMember->iUserID);
	if(!pActUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_SECEDE -- if(!pActUser) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiActTeamID = %u, iActCharID = %d, iActUserID = %d \n", uiActTeamID, iActCharID, pActMember->iUserID);
		SC_ERROR(szError);
		return;	
	}

	// 미리송신. 탈퇴처리는 이후에 ^^
	// 모든 팀원들이 있는 채널에 팀정보를 송신합니다. 팀원마다 보내지 않고 팀원이 있는 서버마다 1번씩만 보내야합니다. ^^;;
	SendPacket_TEAM_MG_SECEDE(uiActTeamID, iActCharID, pActTeam);

	// 멤버에서 삭제처리
	if(TEAM_MIN_MEMBER >= pActTeam->GetMemberCnt()) // 2명중 한명이 탈퇴하여 팀을 해체해야하는 경우
	{
		// 팀해체를 위해서 팀원들의 유저정보중 TeamID 초기화
		for(int i=0; i<pActTeam->GetMemberCnt(); i++)
		{
			COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(pActTeam->GetMember(i)->iUserID);
			if(pUser)
			{
				pUser->SetTeamID(0);
			}
		}

		// 팀관리자에서 팀삭제
		if(!GetTeamMgr()->Delete(pActTeam->GetID()))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_TEAM_GM_SECEDE -- if(!GetTeamMgr()->Delete()) \n");
			SC_ERROR(szError);
			sprintf(szError, "    iActUserID = %d, szActCharName = %s[%d], uiActTeamID = %u \n", pActUser->GetUserID(), pActUser->GetCharName(), pActUser->GetCharID(), pActUser->GetTeamID());
			SC_ERROR(szError);
			return;
		}
		pActTeam = NULL;
		pActMember = NULL;	
	}
	else // 팀이 유지되는 경우
	{
		// 팀장여부 저장
		bool bCaptain = (TEAM_GRADE_CAPTAIN == pActMember->byGrade);

		if(!pActTeam->DeleteMember(iActCharID))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_TEAM_GM_SECEDE -- if(!pActTeam->DeleteMember()) \n");
			SC_ERROR(szError);
			sprintf(szError, "    iActUserID = %d, szActCharName = %s[%d], uiActTeamID = %u \n", pActUser->GetUserID(), pActUser->GetCharName(), pActUser->GetCharID(), pActUser->GetTeamID());
			SC_ERROR(szError);
			return;
		}
		pActUser->SetTeamID(0);
		pActMember = NULL;

		//  팀장이었던 경우에는 팀장위임. 가장 오래된 유저를 새팀장으로 선정
		if(bCaptain)
		{
			// 새 팀장을 설정합니다. 권한을 모두 초기화하고 새팀장을 설정합니다.
			if(!pActTeam->SetCaptain(pActTeam->GetMember(0)->iCharID))
			{
				char szError[512] = {0,};
				sprintf(szError, "Proc_TEAM_GM_SECEDE -- if(!pActTeam->SetCaptain())\n");
				SC_ERROR(szError);
				sprintf(szError, "    ActName = %s[%d], uiTeamID = %u, iNewCaptainID = %d \n", pActUser->GetCharName(), pActUser->GetCharID(), pActTeam->GetID(), pActTeam->GetMember(0)->iCharID);
				SC_ERROR(szError);
				return;
			}

			// 팀장변경알림
			// 모든 팀원들이 있는 채널에 팀정보를 송신합니다. 팀원마다 보내지 않고 팀원이 있는 서버마다 1번씩만 보내야합니다. ^^;;
			SendPacket_TEAM_MG_CHANGECAPTAIN(uiActTeamID, pActTeam->GetCaptainID(), pActTeam);
		}
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.28 dhpark
// Note		: 강퇴
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TEAM_GM_EXPEL(CSessionContext* pSessionContext, UINT32 uiActTeamID, INT32 iActCharID, INT32 iRcvCharID)
{
	// 팀검색
	CTeam* pActTeam = GetTeamMgr()->Find(uiActTeamID);
	if(!pActTeam)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_EXPEL -- if(!pActTeam) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiActTeamID = %u, iActCharID = %d, iRcvCharID = %d \n", uiActTeamID, iActCharID, iRcvCharID);
		SC_ERROR(szError);
		return;
	}

	// 요청자가 팀원인지 검사
	TEAM_MEMBER_FORSERVER* pActMember = pActTeam->FindMember(iActCharID);
	if(!pActMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_EXPEL -- if(!pActMember) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiActTeamID = %u, iActCharID = %d, iRcvCharID = %d \n", uiActTeamID, iActCharID, iRcvCharID);
		SC_ERROR(szError);
		return;	
	}

	// 요청자 유저정보 검색
	COnlineUserInfo* pActUser = GetOnlineUserListManager()->Find(pActMember->iUserID);
	if(!pActUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_EXPEL -- if(!pActUser) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiActTeamID = %u, iActCharID = %d, iActUserID = %d \n", uiActTeamID, iActCharID, pActMember->iUserID);
		SC_ERROR(szError);
		return;	
	}

	// 대상자가 팀원인지 검사
	TEAM_MEMBER_FORSERVER* pRcvMember = pActTeam->FindMember(iRcvCharID);
	if(!pRcvMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_EXPEL -- if(!pRcvMember) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiActTeamID = %u, iActCharID = %d, iRcvCharID = %d \n", uiActTeamID, iActCharID, iRcvCharID);
		SC_ERROR(szError);
		return;	
	}

	// 대상자 유저정보 검색
	COnlineUserInfo* pRcvUser = GetOnlineUserListManager()->Find(pRcvMember->iUserID);
	if(!pRcvUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_EXPEL -- if(!pRcvUser) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiActTeamID = %u, iRcvCharID = %d, iRcvUserID = %d \n", uiActTeamID, iRcvCharID, pRcvMember->iUserID);
		SC_ERROR(szError);
		return;	
	}

	// 요청자 권한 검사
	if(pActTeam->GetCaptainID() != iActCharID)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_EXPEL -- if(!pRcvMember) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiActTeamID = %u, iActCharID = %d, iRcvCharID = %d \n", uiActTeamID, iActCharID, iRcvCharID);
		SC_ERROR(szError);
		return;
	}

	// 미리송신. 강퇴처리는 이후에 ^^
	// 모든 팀원들이 있는 채널에 팀정보를 송신합니다. 팀원마다 보내지 않고 팀원이 있는 서버마다 1번씩만 보내야합니다. ^^;;
	SendPacket_TEAM_MG_EXPEL(uiActTeamID, iRcvCharID, pActTeam);

	// 멤버에서 삭제처리
	if(TEAM_MIN_MEMBER >= pActTeam->GetMemberCnt()) // 2명중 한명이 탈퇴하여 팀을 해체해야하는 경우
	{
		// 팀해체를 위해서 팀원들의 유저정보중 TeamID 초기화
		for(int i=0; i<pActTeam->GetMemberCnt(); i++)
		{
			COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(pActTeam->GetMember(i)->iUserID);
			if(pUser)
			{
				pUser->SetTeamID(0);
			}
		}

		// 팀관리자에서 팀삭제
		if(!GetTeamMgr()->Delete(pActTeam->GetID()))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_TEAM_GM_EXPEL -- if(!GetTeamMgr()->Delete()) \n");
			SC_ERROR(szError);
			sprintf(szError, "    iActUserID = %d, szActCharName = %s[%d], szRcvCharName = %s[%d], uiActTeamID = %u \n", pActUser->GetUserID(), pActUser->GetCharName(), pActUser->GetCharID(), pRcvUser->GetCharName(), pRcvUser->GetCharID(), pActUser->GetTeamID());
			SC_ERROR(szError);
			return;
		}
		pActTeam = NULL;
		pActMember = NULL;	
		pRcvMember = NULL;	
	}
	else // 팀이 유지되는 경우
	{
		if(!pActTeam->DeleteMember(iRcvCharID))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_TEAM_GM_EXPEL -- if(!pActTeam->DeleteMember()) \n");
			SC_ERROR(szError);
			sprintf(szError, "    iActUserID = %d, szActCharName = %s[%d], szRcvCharName = %s[%d], uiActTeamID = %u \n", pActUser->GetUserID(), pActUser->GetCharName(), pActUser->GetCharID(), pRcvUser->GetCharName(), pRcvUser->GetCharID(), pActUser->GetTeamID());
			SC_ERROR(szError);
			return;
		}
		pRcvUser->SetTeamID(0);
		pActMember = NULL;
		pRcvMember = NULL;	
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.28 dhpark
// Note		: 팀장변경
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TEAM_GM_CHANGECAPTAIN(CSessionContext* pSessionContext, UINT32 uiActTeamID, INT32 iActCharID, INT32 iRcvCharID)
{
	// 팀검색
	CTeam* pActTeam = GetTeamMgr()->Find(uiActTeamID);
	if(!pActTeam)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_CHANGECAPTAIN -- if(!pActTeam) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiActTeamID = %u, iActCharID = %d, iRcvCharID = %d \n", uiActTeamID, iActCharID, iRcvCharID);
		SC_ERROR(szError);
		return;
	}

	// 요청자가 팀원인지 검사
	TEAM_MEMBER_FORSERVER* pActMember = pActTeam->FindMember(iActCharID);
	if(!pActMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_CHANGECAPTAIN -- if(!pActMember) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiActTeamID = %u, iActCharID = %d, iRcvCharID = %d \n", uiActTeamID, iActCharID, iRcvCharID);
		SC_ERROR(szError);
		return;	
	}

	// 요청자 유저정보 검색
	COnlineUserInfo* pActUser = GetOnlineUserListManager()->Find(pActMember->iUserID);
	if(!pActUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_CHANGECAPTAIN -- if(!pActUser) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiActTeamID = %u, iActCharID = %d, iActUserID = %d \n", uiActTeamID, iActCharID, pActMember->iUserID);
		SC_ERROR(szError);
		return;	
	}

	// 대상자가 팀원인지 검사
	TEAM_MEMBER_FORSERVER* pRcvMember = pActTeam->FindMember(iRcvCharID);
	if(!pRcvMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_CHANGECAPTAIN -- if(!pRcvMember) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiActTeamID = %u, iActCharID = %d, iRcvCharID = %d \n", uiActTeamID, iActCharID, iRcvCharID);
		SC_ERROR(szError);
		return;	
	}

	// 대상자 유저정보 검색
	COnlineUserInfo* pRcvUser = GetOnlineUserListManager()->Find(pRcvMember->iUserID);
	if(!pRcvUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_CHANGECAPTAIN -- if(!pRcvUser) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiActTeamID = %u, iRcvCharID = %d, iRcvUserID = %d \n", uiActTeamID, iRcvCharID, pRcvMember->iUserID);
		SC_ERROR(szError);
		return;	
	}

	// 요청자 권한 검사
	if(pActTeam->GetCaptainID() != iActCharID)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_CHANGECAPTAIN -- if(!pRcvMember) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiActTeamID = %u, iActCharID = %d, iRcvCharID = %d \n", uiActTeamID, iActCharID, iRcvCharID);
		SC_ERROR(szError);
		return;
	}

	// 팀장위임. 권한을 모두 초기화하고 새팀장을 설정합니다.
	if(!pActTeam->SetCaptain(iRcvCharID))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_CHANGECAPTAIN() -- if(!pActTeam->SetCaptain())\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiActTeamID = %u, iActCharID = %d, iRcvCharID = %d \n", uiActTeamID, iActCharID, iRcvCharID);
		SC_ERROR(szError);
		return;
	}

	// 패킷송신
	// 모든 팀원들이 있는 채널에 팀정보를 송신합니다. 팀원마다 보내지 않고 팀원이 있는 서버마다 1번씩만 보내야합니다. ^^;;
	SendPacket_TEAM_MG_CHANGECAPTAIN(uiActTeamID, iRcvCharID, pActTeam);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.28 dhpark
// Note		: 루팅룰변경
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TEAM_GM_CHANGELOOTINGRULE(CSessionContext* pSessionContext, UINT32 uiActTeamID, INT32 iActCharID, UINT8 byLootingRule)
{
	// 팀검색
	CTeam* pActTeam = GetTeamMgr()->Find(uiActTeamID);
	if(!pActTeam)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_CHANGELOOTINGRULE -- if(!pActTeam) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiActTeamID = %u, iActCharID = %d, byLootingRule = %d \n", uiActTeamID, iActCharID, byLootingRule);
		SC_ERROR(szError);
		return;
	}

	// 요청자가 팀원인지 검사
	TEAM_MEMBER_FORSERVER* pActMember = pActTeam->FindMember(iActCharID);
	if(!pActMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_CHANGELOOTINGRULE -- if(!pActMember) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiActTeamID = %u, iActCharID = %d, byLootingRule = %d \n", uiActTeamID, iActCharID, byLootingRule);
		SC_ERROR(szError);
		return;	
	}

	// 요청자 유저정보 검색
	COnlineUserInfo* pActUser = GetOnlineUserListManager()->Find(pActMember->iUserID);
	if(!pActUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_CHANGELOOTINGRULE -- if(!pActUser) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiActTeamID = %u, iActCharID = %d, iActUserID = %d \n", uiActTeamID, iActCharID, pActMember->iUserID);
		SC_ERROR(szError);
		return;	
	}

	// 요청자 권한 검사
	if(pActTeam->GetCaptainID() != iActCharID)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_GM_CHANGELOOTINGRULE -- if(!pRcvMember) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiActTeamID = %u, iActCharID = %d, byLootingRule = %d \n", uiActTeamID, iActCharID, byLootingRule);
		SC_ERROR(szError);
		return;
	}

	// 루팅룰 변경
	pActTeam->SetLootingRule(byLootingRule);

	// 패킷송신
	// 모든 팀원들이 있는 채널에 팀정보를 송신합니다. 팀원마다 보내지 않고 팀원이 있는 서버마다 1번씩만 보내야합니다. ^^;;
	SendPacket_TEAM_MG_CHANGELOOTINGRULE(uiActTeamID, byLootingRule, pActTeam);
}





///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.29 dhpark
// Note		: 서버아이디가 있는지 검사합니다.
///////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckServerID(UINT16 arrServerID[], int iCnt, UINT16 wServerID)
{
	for(int i=0; i<iCnt; i++)
	{
		if(arrServerID[i] == wServerID) return true;
	}
	return false;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.28 dhpark
// Note		: 모든 팀원들이 있는 채널에 팀정보를 송신합니다. 
//			: 팀원마다 보내지 않고 팀원이 있는 서버마다 1번씩만 보내야합니다. ^^;;
///////////////////////////////////////////////////////////////////////////////
void CPCMain::SendPacketToServerInTeam(CTeam* pActTeam, CPacketComposer& objPacket)
{
	int iSendServerCnt = 0;
	UINT16 arrSendServerID[TEAM_MAX_MEMBER];
	memset(arrSendServerID, 0, sizeof(UINT16)*TEAM_MAX_MEMBER);

	for(int i=0; i<pActTeam->GetMemberCnt(); i++)
	{
		// 이미 보낸서버인지 검사
		if(CheckServerID(arrSendServerID, iSendServerCnt, pActTeam->GetMember(i)->wServerID)) continue;
		arrSendServerID[iSendServerCnt++] = pActTeam->GetMember(i)->wServerID;

		CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pActTeam->GetMember(i)->wServerID);
		if(pServerInfo)
		{
			CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),objPacket.GetBuffer(),objPacket.GetLength());
		}
	}
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.07.01 dhpark
// Note		: 유저정보로 팀원정보를 설정합니다.
///////////////////////////////////////////////////////////////////////////////
void CPCMain::SetTeamMember(TEAM_MEMBER_FORSERVER* pMember, COnlineUserInfo* pUser)
{
	if(!pMember || !pUser) return;
	// 2007.07.25 dhpark 채널이동중인 유저에 대한 정보는 갱신하지 않습니다.(PCIID가 0인 경우는 채널이동중)
	if(0 == pUser->GetPCInstanceID()) return;

	pMember->uiInstanceID = pUser->GetPCInstanceID();
	pMember->iUserID = pUser->GetUserID();
	pMember->iCharID = pUser->GetCharID();
	pMember->wServerID = pUser->GetServerID();
	pMember->sLv = pUser->GetLevel();
	pMember->byClass = pUser->GetClassType();
	strcpy(pMember->szCharName, pUser->GetCharName());
	pMember->usStageID = pUser->GetStageID();
	pMember->usMapGroupID = pUser->GetMapGroupID();
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.07.01 dhpark
// Note		: 유저정보로 팀원정보를 설정합니다. 직위포함
///////////////////////////////////////////////////////////////////////////////
void CPCMain::SetTeamMember(TEAM_MEMBER_FORSERVER* pMember, COnlineUserInfo* pUser, UINT8 byGrade)
{
	if(!pMember || !pUser) return;
	// 2007.07.25 dhpark 채널이동중인 유저에 대한 정보는 갱신하지 않습니다.(PCIID가 0인 경우는 채널이동중)
	if(0 == pUser->GetPCInstanceID()) return;

	pMember->uiInstanceID = pUser->GetPCInstanceID();
	pMember->iUserID = pUser->GetUserID();
	pMember->iCharID = pUser->GetCharID();
	pMember->wServerID = pUser->GetServerID();
	pMember->sLv = pUser->GetLevel();
	pMember->byClass = pUser->GetClassType();
	strcpy(pMember->szCharName, pUser->GetCharName());
	pMember->usStageID = pUser->GetStageID();
	pMember->usMapGroupID = pUser->GetMapGroupID();
	pMember->byGrade = byGrade;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.07.01 dhpark
// Note		: 유저정보로 팀원들의 정보를 갱신합니다.
///////////////////////////////////////////////////////////////////////////////
void CPCMain::RefreshTeamMembers(CTeam* pTeam)
{
	if(!pTeam) return;

	for(int i=0; i<pTeam->GetMemberCnt(); i++)
	{
		COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(pTeam->GetMember(i)->iUserID);
		if(pUser)
		{
			SetTeamMember(pTeam->GetMember(i), pUser);
		}
	}
}

