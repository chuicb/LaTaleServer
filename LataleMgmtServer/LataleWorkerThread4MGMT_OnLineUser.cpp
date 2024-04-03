// // LataleWorkerThread4MGMT_OnlineUser.cpp

#include "stdafx.h"
#include "ServerMainThread.h"
#include "FunctionDebugger.h"
#include "ServerManager.h"

#include "CPacketComposer.h"
#include "SessionManager2.h"

#include "GlobalDefines_Share.h"
#include "GuildManager.h"
#include "../LataleGameLogic/TeamManager.h"

#ifdef _AS_SUPPORTED
	#include "ConnectorMS2AS.h"	
	extern CConnectorMS2AS g_ConnectorMS2AS;
#endif

#include "PCMain.h"
#include "PVPWaitManager.h"

extern int g_iCheckDuplicationMode;

DEFINE_PACKET_PROC(USER_GM_IN)
{
	ONLINE_USER_INFO	stUser = {0,};

	GETDATA(&stUser, sizeof(ONLINE_USER_INFO));

	GLOBAL_STRING_ID	uiErrorID = DEFAULT_ERROR_USERIN;

	// 테스트의 편의성을 위해서 g_iDupCheck를 사용하여 중복검사를 피하는 방법추가
	if(!g_iCheckDuplicationMode)
	{
		// 성공송신
		uiErrorID = 0;
		CPacketComposer packet(USER_MG_IN);
		packet << stUser.uiSessionID;
		packet << uiErrorID;
		packet.PushBack(&stUser, sizeof(ONLINE_USER_INFO));
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// AS서버에 문의
	CPacketComposer packet(USER_MA_IN);
	packet << pSessionContext->GetSessionID(); // uiSessionIDForGS
	packet.PushBack(&stUser, sizeof(ONLINE_USER_INFO));
	g_ConnectorMS2AS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(USER_GM_MOVE)
{
	UINT32				uiUserID;
	UINT16				wServerID;
	UINT32				uiSessionID;
	UINT16				wDstServerID;

	GETVALUE(uiUserID);
	GETVALUE(wServerID);
	GETVALUE(uiSessionID);
	GETVALUE(wDstServerID);

	GLOBAL_STRING_ID	uiErrorID = DEFAULT_ERROR_USERIN;

	// 테스트의 편의성을 위해서 g_iDupCheck를 사용하여 중복검사를 피하는 방법추가
	if(!g_iCheckDuplicationMode)
	{
		// 성공 송신
		uiErrorID = 0;
		CPacketComposer packet(USER_MG_MOVE);
		packet << uiSessionID;
		packet << uiErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 2007.06.22 dhpark 이동상태로 변경합니다. 원래는 USER_AM_MOVE에서 처리해야하지만 기존구조 수정이 싫어서 패스함. ^^;
	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiUserID);
	if(pUser)
	{
		pUser->SetStatus(USERIN_STATUS_MOVE);
		pUser->SetDstServerID(wDstServerID);
	}

	// AS서버에 문의
	CPacketComposer packet(USER_MA_MOVE);
	packet << pSessionContext->GetSessionID(); // uiSessionIDForGS
	packet << uiUserID;
	packet << wServerID;
	packet << uiSessionID;
	packet << wDstServerID;
	g_ConnectorMS2AS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(USER_GM_OUT)
{
	UINT32				uiUserID;
	UINT16				wServerID;
	UINT32				uiSessionID;

	GETVALUE(uiUserID);
	GETVALUE(wServerID);
	GETVALUE(uiSessionID);

	// 테스트의 편의성을 위해서 g_iDupCheck를 사용하여 중복검사를 피하는 방법추가
	if(!g_iCheckDuplicationMode)
	{
		return;
	}

	// AS서버에 통보
	CPacketComposer packet(USER_MA_OUT);
	packet << uiUserID;
	packet << wServerID;
	packet << uiSessionID;
	g_ConnectorMS2AS.SendBufferEx(packet.GetBuffer(),packet.GetLength());

	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiUserID);
	if(!pUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "** DEFINE_PACKET_PROC(USER_GM_OUT) -- if(!pUser)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u\n", uiUserID);
		SC_ERROR(szError);
		return;
	}

	// 2007.12.06 dhpark 유저가 채널이동이나 로그아웃시 PVP신청자리스트에 존재하면 PVP신청을 취소합니다.
	GetPVPWaitMgr()->DeleteRegist(uiUserID);

#ifdef __ADD_WORLDTEAM
	// 2007.06.22 dhpark 이동중 상태면 삭제하지 않도록 변경합니다. 팀정보 유지를 위해서 변경함.
	if(USERIN_STATUS_MOVE != pUser->GetStatus()) // 이동중 상태가 아니면
	{
		if(0 != pUser->GetTeamID())
		{
			CPCMain::Proc_TEAM_GM_SECEDE(pSessionContext, pUser->GetTeamID(), pUser->GetCharID());
		}

		// 삭제
		GetOnlineUserListManager()->Unregister(0, 0, uiUserID);
	}
	else
	{
		// 상태 설정(아웃상태)
		pUser->SetStatus(USERIN_STATUS_OUT);

		// 2007.09.16 dhpark 채널이동요청후 일정시간동안 재로그인 하지 않으면 제거/파티에서 제외하기 위해서 추가합니다.
		// 아웃타임설정 (일정시간이 지나도 로그인하지 않으면 제거할 목적임)
		time_t tmCurTime;
		time(&tmCurTime);
		pUser->UpdateLatestLogoutTime(tmCurTime);

		// 대상서버가 게임서버,인던서버가 아니면 유저정보를 삭제합니다.
		CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pUser->GetDstServerID());
		if(pServerInfo)
		{
			if(PEERTYPE_SERVER_GS != pServerInfo->GetServerType()
				&& PEERTYPE_SERVER_IDS != pServerInfo->GetServerType()
				&& PEERTYPE_SERVER_PS != pServerInfo->GetServerType())
			{
				if(0 != pUser->GetTeamID())
				{
					CPCMain::Proc_TEAM_GM_SECEDE(pSessionContext, pUser->GetTeamID(), pUser->GetCharID());
				}

				// 삭제
				GetOnlineUserListManager()->Unregister(0, 0, uiUserID);
			}
		}
		else // 대상서버를 못찾아도 유저정보를 삭제합니다.(로그인서버로 이동)
		{
			if(0 != pUser->GetTeamID())
			{
				CPCMain::Proc_TEAM_GM_SECEDE(pSessionContext, pUser->GetTeamID(), pUser->GetCharID());
			}

			// 삭제
			GetOnlineUserListManager()->Unregister(0, 0, uiUserID);
		}
	}
#else
	// 삭제
	GetOnlineUserListManager()->Unregister(0, 0, uiUserID);
#endif
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(USER_GM_FIND)
{
	UINT32				uiSessionIDForLS;
	ONLINE_USER_INFO	stUser = {0,};
	UINT8				byValid;
	ONLINE_USER_INFO	stOldUser = {0,}; // 좀비로 추정되는 유저정보(변경여부를 비교하기 위한값. MOVE중이었을때를 고려함.) 

	GETVALUE(uiSessionIDForLS);
	GETDATA(&stUser, sizeof(ONLINE_USER_INFO));
	GETVALUE(byValid);
	GETDATA(&stOldUser, sizeof(ONLINE_USER_INFO));

	// AS서버에 통보
	CPacketComposer packet(USER_MA_FIND);
	packet << uiSessionIDForLS; // uiSessionIDForGS
	packet.PushBack(&stUser, sizeof(ONLINE_USER_INFO));
	packet << byValid;
	packet.PushBack(&stOldUser, sizeof(ONLINE_USER_INFO));
	g_ConnectorMS2AS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(USER_GM_REGISTER)
{
	int					iCnt = 0;
	ONLINE_USER_INFO	stUser = {0,};

	GETVALUE(iCnt);
	if(iCnt > USER_MAX_PERPACKET) return; // 안전장치

	for(int i=0; i<iCnt; i++)
	{
		GETDATA(&stUser, sizeof(ONLINE_USER_INFO));

		// 등록
		COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(stUser.uiUserID);
		if(pUser)
		{
			char szError[512] = {0,};
			sprintf(szError, "*** REGISTER failed... DEFINE_PACKET_PROC(USER_GM_REGISTER)\n");
			SC_ERROR(szError);
			sprintf(szError, "    uiUserID = %u, ServerID = %u, CharName = %s\n", stUser.uiUserID, stUser.uiServerID, stUser.szCharName);
			SC_ERROR(szError);
			continue;
		}
		
		pUser = GetOnlineUserListManager()->New();
		if(!pUser) continue;

		// 데이터 설정
		pUser->Set(&stUser);

		if(!GetOnlineUserListManager()->Register(pUser->GetUserID(), pUser)) continue;

#ifdef _DEBUG
		DebugPrint("USER_GM_REGISTER: serverID=[%d] userID=[%d] szID=[%s] charName=[%s]\n",pUser->GetServerID(),pUser->GetUserID(),pUser->GetID(),pUser->GetCharName());
#endif

#ifdef __ADD_GUILD
		// MS가 재시작시 채널의 유저정보를 받으면 길드정보의 채널정보도 다시 설정함.
		if(0 != pUser->GetGNum())
		{
			CGuild* pGuild = GetGuildMgr()->Find(pUser->GetGNum());
			if(pGuild)
			{
				GUILD_MEMBER* pGuildMember = pGuild->GetGuildMemberMgr()->Find((INT32)pUser->GetCharID());
				if(pGuildMember)
				{
					pGuildMember->wServerID = pUser->GetServerID();
				}
			}
		}
#endif
	}
}
DEFINE_PACKET_END()

// 전직시 / 레벨업시 해당 패킷으로 들어옴
DEFINE_PACKET_PROC(USER_GM_UPDATE_LEVELUP)
{
	UINT32				uiUserID;
	ONLINE_USER_INFO	stUser = {0,};

	GETVALUE(uiUserID);
	GETDATA(&stUser, sizeof(ONLINE_USER_INFO));

	// 테스트의 편의성을 위해서 g_iDupCheck를 사용하여 중복검사를 피하는 방법추가
	if(!g_iCheckDuplicationMode)
	{
		return;
	}

	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiUserID);
	if(!pUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_GM_UPDATE_LEVELUP) -- if(!pUser)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u\n", uiUserID);
		SC_ERROR(szError);
		return;	
	}

	// 변경정보만 설정
	pUser->SetLevel(stUser.wPCLv);
	pUser->SetStageID(stUser.uiStageID);
	pUser->SetMapGroupID(stUser.uiMapGroupID);
	pUser->SetClassType(stUser.byPCClass);

#ifdef __ADD_GUILD
	// 길드원 정보 변경
	if(0 != pUser->GetGNum())
	{
		CGuild* pGuild = GetGuildMgr()->Find(pUser->GetGNum());
		if(pGuild)
		{
			GUILD_MEMBER* pGuildMember = pGuild->GetGuildMemberMgr()->Find((INT32)pUser->GetCharID());
			if(pGuildMember)
			{
				pGuildMember->wLevel = pUser->GetLevel();
				pGuildMember->byClass = pUser->GetClassType();
			}
		}
	}
#endif
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(USER_GM_UPDATE_PORTAL)
{
	UINT32				uiUserID;
	ONLINE_USER_INFO	stUser = {0,};

	GETVALUE(uiUserID);
	GETDATA(&stUser, sizeof(ONLINE_USER_INFO));

	// 테스트의 편의성을 위해서 g_iDupCheck를 사용하여 중복검사를 피하는 방법추가
	if(!g_iCheckDuplicationMode)
	{
		return;
	}

	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiUserID);
	if(!pUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_GM_UPDATE_PORTAL) -- if(!pUser)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u\n", uiUserID);
		SC_ERROR(szError);
		return;	
	}

	// 변경정보만 설정
	pUser->SetLevel(stUser.wPCLv);
	pUser->SetStageID(stUser.uiStageID);
	pUser->SetMapGroupID(stUser.uiMapGroupID);

#ifdef __ADD_WORLDTEAM
	// 포탈시 팀원 정보 변경 / 갱신된 정보 송신
	if(0 != pUser->GetTeamID())
	{
		CTeam* pTeam = GetTeamMgr()->Find(pUser->GetTeamID());
		if(pTeam)
		{
			// 팀원들의 정보 갱신
			CPCMain::RefreshTeamMembers(pTeam);

			TEAM_MEMBER_FORSERVER* pMember = pTeam->FindMember(pUser->GetCharID());
			if(pMember)
			{
				// 팀원의 변경된 정보를 모든 팀원에게 송신
				CPCMain::SendPacket_TEAM_MG_UPDATEMEMBER(pTeam->GetID(), pMember, pTeam);
			}
		}
	}
#endif
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(USER_GM_UPDATE_WORLDENTER)
{
	UINT32				uiUserID;
	ONLINE_USER_INFO	stUser = {0,};

	GETVALUE(uiUserID);
	GETDATA(&stUser, sizeof(ONLINE_USER_INFO));


	// USER_GM_UPDATE_WORLDENTER : 채널에서 DB로부터의 로딩이 완료된 상태. 게임 시작 시점 
	//{




	//}


	// 테스트의 편의성을 위해서 g_iDupCheck를 사용하여 중복검사를 피하는 방법추가
	if(!g_iCheckDuplicationMode)
	{
		return;
	}

	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiUserID);
	if(!pUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_GM_UPDATE_WORLDENTER) -- if(!pUser)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u\n", uiUserID);
		SC_ERROR(szError);
		return;	
	}
	
	// 변경정보 설정
	pUser->SetLevel(stUser.wPCLv);
	pUser->SetStageID(stUser.uiStageID);
	pUser->SetMapGroupID(stUser.uiMapGroupID);
	pUser->SetIndunID(stUser.uiIndunID);

#ifdef __ADD_GUILD
	// 채널변경시 길드원 정보 변경(WORLD_GM_ENTER에서 이미 길드넘버 설정함)
	if(0 != pUser->GetGNum())
	{
		CGuild* pGuild = GetGuildMgr()->Find(pUser->GetGNum());
		if(pGuild)
		{
			GUILD_MEMBER* pGuildMember = pGuild->GetGuildMemberMgr()->Find((INT32)pUser->GetCharID());
			if(pGuildMember)
			{
				pGuildMember->wServerID = pUser->GetServerID();
			}
		}
	}
#endif

#ifdef __ADD_WORLDTEAM
	// 채널변경시 팀원 정보 변경
	if(0 != pUser->GetTeamID())
	{
		CTeam* pTeam = GetTeamMgr()->Find(pUser->GetTeamID());
		if(pTeam)
		{
			// 팀원들의 정보 갱신
			CPCMain::RefreshTeamMembers(pTeam);

			TEAM_MEMBER_FORSERVER* pMember = pTeam->FindMember(pUser->GetCharID());
			if(pMember)
			{
				// 팀원의 변경된 정보를 모든 팀원에게 송신
				CPCMain::SendPacket_TEAM_MG_UPDATEMEMBER(pTeam->GetID(), pMember, pTeam);
			}
		}
	}
#endif
}
DEFINE_PACKET_END()
