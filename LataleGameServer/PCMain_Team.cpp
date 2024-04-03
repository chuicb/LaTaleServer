#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"
#include "pcmain.h"

#include "../LataleGameLogic/QuestInfoList.h"
#include "NPCManager.h"

#include "../LataleGameLogic/TeamManager.h"
#include "../LataleGameLogic/MobLvFactorList.h"
#include "../LataleGameLogic/TeamFactorList.h"
#include "../LataleGameLogic/TeamLvFactorList.h"
#include "../LataleGameLogic/GlobalEventApplyManager.h"
#include "../LataleGameLogic/Localize.h"

#include "ConnectorGS2MS.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern CConnectorGS2MS g_Connector2MS;
extern SERVER_ID g_ServerID;
extern int g_iServerType;

// 팀초대. MS에 송신
// TEAM_GM_REQUEST,	// 요청자와 대상자에게 송신
// char				szActCharName[LEN_NAME+1];		// 요청자캐릭터명
// char				szRcvCharName[LEN_NAME+1];		// 대상자캐릭터명
// UINT32			uiActTeamID;					// 요청자팀아이디(요청자가 팀이 없으면 0)
// INT32			iActCharID;						// 요청자캐릭터DB키
// UINT16			wActServerID;					// 요청자서버아이디
// INSTANCE_ID		ActPCIID;						// 요청자인스턴스아이디
void CPCMain::SendPacket_TEAM_GM_REQUEST(CPC* pPC, char* pszRcvCharName)
{
	CPacketComposer objPacket(TEAM_GM_REQUEST);
	objPacket.PushBack(pPC->GetName(), LEN_NAME+1);
	objPacket.PushBack(pszRcvCharName, LEN_NAME+1);
	objPacket.PushBack(pPC->GetTeamID());
	objPacket.PushBack(pPC->GetCharID());
	objPacket.PushBack((UINT16)g_ServerID);
	objPacket.PushBack(pPC->GetGUID());
	g_Connector2MS.SendBufferEx(objPacket.GetBuffer(),objPacket.GetLength());
}

// 팀초대 결과. 에러일 경우만 사용됨.
//TEAM_GM_REQUEST_RECV,
// UINT16			wActServerID;					// 요청자서버아이디
// INSTANCE_ID		ActPCIID;						// 요청자인스턴스아이디
// char				szRcvCharName[LEN_NAME+1];		// 대상자캐릭터명
// GLOBAL_STRING_ID	ErrorID;						// 에러아이디
void CPCMain::SendPacket_TEAM_GM_REQUEST_RECV(UINT16 wActServerID, INSTANCE_ID ActPCIID, char* pszRcvCharName, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer objPacket(TEAM_GM_REQUEST_RECV);
	objPacket.PushBack(wActServerID);
	objPacket.PushBack(ActPCIID);
	objPacket.PushBack(pszRcvCharName, LEN_NAME+1);
	objPacket.PushBack(ErrorID);
	g_Connector2MS.SendBufferEx(objPacket.GetBuffer(),objPacket.GetLength());
}

// 팀초대 결과. 에러인경우는 요청자에게만 송신, 성공인경우는 대상자에게만 송신
// TEAM_SC_REQUEST,	// 요청자와 대상자에게 송신
// GU_ID			ObjectGUID;					// 게임오브젝트아이디
// char				szCharName[LEN_NAME+1];		// 이름
// GLOBAL_STRING_ID	ErrorID;					// 에러아이디(0이면 에러없음)
void CPCMain::SendPacket_TEAM_SC_REQUEST(CPC* pPC, char* pszCharName, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer objPacket(TEAM_SC_REQUEST);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(pszCharName, LEN_NAME+1);
	objPacket.PushBack(ErrorID);
	SENDPACKET2(pPC, objPacket);
}

// 팀초대 수락
//TEAM_GM_JOIN,
// char				szActCharName[LEN_NAME+1];		// 요청자캐릭터명
// char				szRcvCharName[LEN_NAME+1];		// 대상자캐릭터명
// INT32			iRcvUserID;						// 대상자유저DB키
// INT32			iRcvCharID;						// 대상자캐릭터DB키
// UINT16			wRcvServerID;					// 대상자서버아이디
// INSTANCE_ID		RcvPCIID;						// 대상자인스턴스아이디
void CPCMain::SendPacket_TEAM_GM_JOIN(CPC* pPC, char* pszActCharName)
{
	CPacketComposer objPacket(TEAM_GM_JOIN);
	objPacket.PushBack(pszActCharName, LEN_NAME+1);
	objPacket.PushBack(pPC->GetName(), LEN_NAME+1);
	objPacket.PushBack(pPC->GetUserID());
	objPacket.PushBack(pPC->GetCharID());
	objPacket.PushBack((UINT16)g_ServerID);
	objPacket.PushBack(pPC->GetGUID());
	g_Connector2MS.SendBufferEx(objPacket.GetBuffer(),objPacket.GetLength());
}

// 팀참여응답 결과
// TEAM_SC_JOIN,	// 실패면 대상자에게 송신, 성공이면 모든 팀원에게 송신
// GU_ID			ObjectGUID;					// 게임오브젝트아이디
// char				szActCharName[LEN_NAME+1];	// 요청자이름
// GU_ID			RcvCharGUID;				// 대상자
// char				szRcvCharName[LEN_NAME+1];	// 대상자이름
// GLOBAL_STRING_ID	ErrorID;					// 에러아이디(0이면 에러없음)
// UINT8			byLootingRule;				// 루팅룰(0:차례대로,1:랜덤,2:자유)
// int				iCnt;						// 팀원수
// TEAM_MEMBER		stTeam_Member;				// 팀원정보
// ...											// 팀원수만큼
void CPCMain::SendPacket_TEAM_SC_JOIN(CPC* pPC, char* pszActCharName, GU_ID RcvCharGUID, char* pszRcvCharName, GLOBAL_STRING_ID ErrorID, UINT8 byLootingRule, int iCnt, TEAM_MEMBER* pTeam_Member)
{
	CPacketComposer objPacket(TEAM_SC_JOIN);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(pszActCharName, LEN_NAME+1);
	objPacket.PushBack(RcvCharGUID);
	objPacket.PushBack(pszRcvCharName, LEN_NAME+1);
	objPacket.PushBack(ErrorID);
	if(0 == ErrorID) // 성공일때
	{
		objPacket.PushBack(byLootingRule);
		objPacket.PushBack(iCnt);
		for(int i=0; i<iCnt; i++)
		{
			objPacket.PushBack(&pTeam_Member[i], sizeof(TEAM_MEMBER));
		}
	}
	SENDPACKET2(pPC, objPacket);
}

// 팀탈퇴
//TEAM_GM_SECEDE,
// UINT32					uiActTeamID;					// 요청자팀아이디
// INT32					iActCharID;						// 요청자캐릭터DB키
void CPCMain::SendPacket_TEAM_GM_SECEDE(CPC* pPC)
{
	CPacketComposer objPacket(TEAM_GM_SECEDE);
	objPacket.PushBack(pPC->GetTeamID());
	objPacket.PushBack(pPC->GetCharID());
	g_Connector2MS.SendBufferEx(objPacket.GetBuffer(),objPacket.GetLength());
}

// 팀탈퇴 결과.
// TEAM_SC_SECEDE,		// 모든 팀원에게 송신, *** 주의 : 팀원이 2명인 경우에 패킷을 받으면 파티해제해야합니다.
// GU_ID			ObjectGUID;					// 게임오브젝트아이디
// GU_ID			ActCharGUID;				// 탈퇴자
void CPCMain::SendPacket_TEAM_SC_SECEDE(CPC* pPC, GU_ID ActCharGUID)
{
	CPacketComposer objPacket(TEAM_SC_SECEDE);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(ActCharGUID);
	SENDPACKET2(pPC, objPacket);
}

// 팀탈퇴 결과.(팀월드화)
// TEAM_SC_SECEDE,		// 모든 팀원에게 송신, *** 주의 : 팀원이 2명인 경우에 패킷을 받으면 파티해제해야합니다.
// GU_ID			ObjectGUID;					// 게임오브젝트아이디
// INT32			iActCharID;					// 탈퇴자캐릭터DB키
void CPCMain::SendPacket_TEAM_SC_SECEDE2(CPC* pPC, INT32 iActCharID)
{
	CPacketComposer objPacket(TEAM_SC_SECEDE);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(iActCharID);
	SENDPACKET2(pPC, objPacket);
}

// 강퇴
//TEAM_GM_EXPEL,
// UINT32					uiActTeamID;					// 요청자팀아이디
// INT32					iActCharID;						// 요청자캐릭터DB키
// INT32					iRcvCharID;						// 대상자캐릭터DB키
void CPCMain::SendPacket_TEAM_GM_EXPEL(CPC* pPC, INT32 iRcvCharID)
{
	CPacketComposer objPacket(TEAM_GM_EXPEL);
	objPacket.PushBack(pPC->GetTeamID());
	objPacket.PushBack(pPC->GetCharID());
	objPacket.PushBack(iRcvCharID);
	g_Connector2MS.SendBufferEx(objPacket.GetBuffer(),objPacket.GetLength());
}

// 강퇴결과
// TEAM_SC_EXPEL,		// 모든 팀원에게 송신, *** 주의 : 팀원이 2명인 경우에 패킷을 받으면 파티해제해야합니다.
// GU_ID			ObjectGUID;					// 게임오브젝트아이디
// GU_ID			RcvCharGUID;				// 강퇴자
void CPCMain::SendPacket_TEAM_SC_EXPEL(CPC* pPC, GU_ID RcvCharGUID)
{
	CPacketComposer objPacket(TEAM_SC_EXPEL);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(RcvCharGUID);
	SENDPACKET2(pPC, objPacket);
}

// 강퇴결과(팀월드화)
// TEAM_SC_EXPEL,		// 모든 팀원에게 송신, *** 주의 : 팀원이 2명인 경우에 패킷을 받으면 파티해제해야합니다.
// GU_ID			ObjectGUID;					// 게임오브젝트아이디
// INT32			iRcvCharID;					// 강퇴자캐릭터DB키
void CPCMain::SendPacket_TEAM_SC_EXPEL2(CPC* pPC, INT32 iRcvCharID)
{
	CPacketComposer objPacket(TEAM_SC_EXPEL);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(iRcvCharID);
	SENDPACKET2(pPC, objPacket);
}

// 팀장변경
//TEAM_GM_CHANGECAPTAIN,
// UINT32					uiActTeamID;					// 요청자팀아이디
// INT32					iActCharID;						// 요청자캐릭터DB키
// INT32					iRcvCharID;						// 대상자캐릭터DB키
void CPCMain::SendPacket_TEAM_GM_CHANGECAPTAIN(CPC* pPC, INT32 iRcvCharID)
{
	CPacketComposer objPacket(TEAM_GM_CHANGECAPTAIN);
	objPacket.PushBack(pPC->GetTeamID());
	objPacket.PushBack(pPC->GetCharID());
	objPacket.PushBack(iRcvCharID);
	g_Connector2MS.SendBufferEx(objPacket.GetBuffer(),objPacket.GetLength());
}

// 팀장위임 결과
// TEAM_SC_CHANGECAPTAIN,	// 모든 팀원에게 송신
// GU_ID			ObjectGUID;					// 게임오브젝트아이디
// GU_ID			RcvCharGUID;				// 새팀장
void CPCMain::SendPacket_TEAM_SC_CHANGECAPTAIN(CPC* pPC, GU_ID RcvCharGUID)
{
	CPacketComposer objPacket(TEAM_SC_CHANGECAPTAIN);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(RcvCharGUID);
	SENDPACKET2(pPC, objPacket);
}

// 팀장위임 결과(팀월드화)
// TEAM_SC_CHANGECAPTAIN,	// 모든 팀원에게 송신
// GU_ID			ObjectGUID;					// 게임오브젝트아이디
// INT32			iRcvCharID;					// 새팀장캐릭터DB키
void CPCMain::SendPacket_TEAM_SC_CHANGECAPTAIN2(CPC* pPC, INT32 iRcvCharID)
{
	CPacketComposer objPacket(TEAM_SC_CHANGECAPTAIN);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(iRcvCharID);
	SENDPACKET2(pPC, objPacket);
}

// 루팅룰변경
//TEAM_GM_CHANGELOOTINGRULE,
// UINT32					uiActTeamID;					// 요청자팀아이디
// INT32					iActCharID;						// 요청자캐릭터DB키
// UINT8					byLootingRule;					// 새루팅룰
void CPCMain::SendPacket_TEAM_GM_CHANGELOOTINGRULE(CPC* pPC, UINT8 byLootingRule)
{
	CPacketComposer objPacket(TEAM_GM_CHANGELOOTINGRULE);
	objPacket.PushBack(pPC->GetTeamID());
	objPacket.PushBack(pPC->GetCharID());
	objPacket.PushBack(byLootingRule);
	g_Connector2MS.SendBufferEx(objPacket.GetBuffer(),objPacket.GetLength());
}

// 루팅룰변경 결과
// TEAM_SC_CHANGELOOTINGRULE,	// 모든 팀원에게 송신
// GU_ID			ObjectGUID;					// 게임오브젝트아이디
// UINT8			byLootingRule;				// 새루팅룰
void CPCMain::SendPacket_TEAM_SC_CHANGELOOTINGRULE(CPC* pPC, UINT8 byLootingRule)
{
	CPacketComposer objPacket(TEAM_SC_CHANGELOOTINGRULE);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(byLootingRule);
	SENDPACKET2(pPC, objPacket);
}

// 팀원정보갱신 결과(서버에서 보내기만 함) : 어떤시점에 보낼것인지 필요
// TEAM_SC_UPDATEMEMBER,	// 모든 팀원에게 송신. *** 주의 : 브로드캐스팅영역 밖의 팀원만 갱신합니다. 영역안의 팀원은 브로드캐스팅정보가 더 정확합니다.
// GU_ID			ObjectGUID;					// 게임오브젝트아이디
// TEAM_MEMBER		stTeam_Member;				// 팀원정보
void CPCMain::SendPacket_TEAM_SC_UPDATEMEMBER(CPC* pPC, TEAM_MEMBER* pTeam_Member)
{
	CPacketComposer objPacket(TEAM_SC_UPDATEMEMBER);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(pTeam_Member, sizeof(TEAM_MEMBER));
	SENDPACKET2(pPC, objPacket);
}

// 팀정보송신(채널이동한 유저에게 팀정보 송신시 사용)
//TEAM_SC_INFO,
// GU_ID					ObjectGUID;						// 게임오브젝트아이디
// UINT8					byLootingRule;					// 루팅룰(0:차례대로,1:랜덤,2:자유)
// int						iCnt;							// 팀원수
// TEAM_MEMBER				stTeam_Member;					// 팀원정보
// ...														// 팀원수만큼
void CPCMain::SendPacket_TEAM_SC_INFO(CPC* pPC)
{
	// 팀검색
	CTeam* pActTeam = GetTeamMgr()->Find(pPC->GetTeamID());
	if(pActTeam) // 없으면 통과
	{
		// 클라이언트용 TEAM_MEMBER 정보 만들기
		TEAM_MEMBER arrTeam_Member[TEAM_MAX_MEMBER];
		memset(arrTeam_Member, 0, sizeof(TEAM_MEMBER)*TEAM_MAX_MEMBER);
		MakeTeamMemberInfo(pActTeam, arrTeam_Member);

		CPacketComposer objPacket(TEAM_SC_INFO);
		objPacket.PushBack(pPC->GetGUID());
		objPacket.PushBack(pActTeam->GetLootingRule());
		objPacket.PushBack(pActTeam->GetMemberCnt());
		for(int i=0; i<pActTeam->GetMemberCnt(); i++)
		{
			objPacket.PushBack(&arrTeam_Member[i], sizeof(TEAM_MEMBER));
		}
		SENDPACKET2(pPC, objPacket);
	}
}






////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.11.14 dhpark
// Note		: 팀요청
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TEAM_CS_REQUEST(CPC* pActPC, char* pszRcvCharName)
{
	CPC* pRcvPC = GetPCMgr()->Find(pszRcvCharName);
	CLTAutoPtr<CPC> apRcvPC(pRcvPC);
	if(!pRcvPC) // 대상자 상태검사 : 로그아웃
	{
		// GLOBAL_STRING_ID 5013000 : ## 님을 찾을 수 없습니다.
		SendPacket_TEAM_SC_REQUEST(pActPC, pszRcvCharName, 5013000); // 요청자에게 송신
		return;
	}

	// 상태 검사(Act)
	if(!pActPC->CheckDoing(DOING_PLAY | DOING_TRADE | DOING_RCVTRADE | DOING_RCVINVITE_CHATROOM))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_REQUEST() -- if(!pActPC->CheckDoing(DOING_PLAY | DOING_TRADE | DOING_RCVTRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 상태 검사(Rcv)
	if(!pRcvPC->CheckDoing(DOING_PLAY))
	{
		//char szError[512] = {0,};
		//sprintf(szError, "Proc_TEAM_CS_REQUEST() -- if(!pRcvPC->CheckDoing(DOING_PLAY | DOING_TRADE))\n");
		//SC_ERROR(szError);
		//sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetDoing());
		//SC_ERROR(szError);

		// GLOBAL_STRING_ID 4000003 : 상대방은 현재 그 일을 할 수 없습니다.
		SendPacket_TEAM_SC_REQUEST(pActPC, pRcvPC->GetName(), DEFAULT_ERROR_ID_TARGET); // 요청자에게 송신
		return;
	}

	// Game Option : 팀 요청 허용 상태인가?
	if(!pRcvPC->ActionRestrict_IsAllowed(SSO_REQ_TEAM))
	{
		//char szError[512] = {0,};
		//sprintf(szError, "Proc_TEAM_CS_REQUEST() -- if(!pRcvPC->ActionRestrict_IsAllowed(SSO_REQ_TEAM))\n");
		//SC_ERROR(szError);
		//sprintf(szError, "    CharName = %s[%d], iOptions = %d\n", pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetGameOptions());
		//SC_ERROR(szError);

		// GLOBAL_STRING_ID 4000003 : 상대방은 현재 그 일을 할 수 없습니다.
		SendPacket_TEAM_SC_REQUEST(pActPC, pRcvPC->GetName(), DEFAULT_ERROR_ID_TARGET); // 요청자에게 송신
		return;
	}

	// 2006.03.09 dhpark 요청자와 대상자가 동일인인지 검사
	if(pActPC->GetCharID() == pRcvPC->GetCharID())
	{
		// GLOBAL_STRING_ID 4000003 : 상대방은 현재 그 일을 할 수 없습니다.
		SendPacket_TEAM_SC_REQUEST(pActPC, pRcvPC->GetName(), DEFAULT_ERROR_ID_TARGET); // 요청자에게 송신
		return;
	}

	// 요청자가 팀에 속해있는 경우 최대 팀원수 검사
	CTeam* pActTeam = GetTeamMgr()->Find(pActPC->GetTeamID());
	if(pActTeam)
	{
		if(TEAM_MAX_MEMBER <= pActTeam->GetMemberCnt())
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_TEAM_CS_REQUEST() -- if(TEAM_MAX_MEMBER <= pActTeam->GetMemberCnt())\n");
			SC_ERROR(szError);
			sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], iMemberCnt = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActTeam->GetMemberCnt());
			SC_ERROR(szError);
			return;
		}
	}

	// 대상자가 팀에 가입되어 있는지 검사
	CTeam* pRcvTeam = GetTeamMgr()->Find(pRcvPC->GetTeamID());
	if(pRcvTeam)
	{
		// GLOBAL_STRING_ID 4002001 : ## 님은 이미 다른 팀에 가입되어 있습니다.
		SendPacket_TEAM_SC_REQUEST(pActPC, pRcvPC->GetName(), 4002001); // 요청자에게 송신
		return;
	}

	SendPacket_TEAM_SC_REQUEST(pRcvPC, pActPC->GetName(), 0); // 대상자에게 송신
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.20 dhpark
// Note		: 팀요청(팀 월드화용)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TEAM_CS_REQUEST2(CPC* pActPC, char* pszRcvCharName)
{
	// 2007.12.11 dhpark 자신이 PVP서버에 있는지 검사
	if(PEERTYPE_SERVER_PS == g_iServerType)
	{
		// GLOBAL_STRING_ID 51000021 : 격투장에 있는 캐릭터들은 사용할 수 없습니다.
		SendPacket_TEAM_SC_REQUEST(pActPC, pszRcvCharName, 51000021); // 요청자에게 송신
		return;
	}

	// 상태 검사(Act)
	if(!pActPC->CheckDoing(DOING_PLAY | DOING_TRADE | DOING_RCVTRADE | DOING_RCVINVITE_CHATROOM))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_REQUEST() -- if(!pActPC->CheckDoing(DOING_PLAY | DOING_TRADE | DOING_RCVTRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 2006.03.09 dhpark 요청자와 대상자가 동일인인지 검사
	if(0 == strcmp(pActPC->GetName(), pszRcvCharName))
	{
		// GLOBAL_STRING_ID 4000003 : 상대방은 현재 그 일을 할 수 없습니다.
		SendPacket_TEAM_SC_REQUEST(pActPC, pszRcvCharName, DEFAULT_ERROR_ID_TARGET); // 요청자에게 송신
		return;
	}

	// 요청자가 팀에 속해있는 경우 최대 팀원수 검사
	CTeam* pActTeam = GetTeamMgr()->Find(pActPC->GetTeamID());
	if(pActTeam)
	{
		if(TEAM_MAX_MEMBER <= pActTeam->GetMemberCnt())
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_TEAM_CS_REQUEST() -- if(TEAM_MAX_MEMBER <= pActTeam->GetMemberCnt())\n");
			SC_ERROR(szError);
			sprintf(szError, "    ActName = %s[%d], RcvName = %s, iMemberCnt = %d\n", pActPC->GetName(), pActPC->GetCharID(), pszRcvCharName, pActTeam->GetMemberCnt());
			SC_ERROR(szError);
			return;
		}
	}

	SendPacket_TEAM_GM_REQUEST(pActPC, pszRcvCharName); // MS에 송신
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.11.14 dhpark
// Note		: 팀참여응답
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TEAM_CS_JOIN(CPC* pRcvPC, char* pszActCharName)
{
	CPC* pActPC = GetPCMgr()->Find(pszActCharName);
	CLTAutoPtr<CPC> apActPC(pActPC);
	if(!pActPC) // 요청자 상태검사 : 로그아웃
	{
		// GLOBAL_STRING_ID 5013000 : ## 님을 찾을 수 없습니다.
		SendPacket_TEAM_SC_JOIN(pRcvPC, pszActCharName, pRcvPC->GetGUID(), pRcvPC->GetName(), 5013000); // 대상자에게 송신
		return;
	}

	// 대상자가 팀에 가입되어 있는지 검사
	CTeam* pRcvTeam = GetTeamMgr()->Find(pRcvPC->GetTeamID());
	if(pRcvTeam)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_JOIN() -- if(pRcvTeam)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetTeamID());
		SC_ERROR(szError);
		return;
	}

	CTeam* pActTeam = GetTeamMgr()->Find(pActPC->GetTeamID());
	if(pActTeam) // 요청자가 팀에 속해있는 경우
	{
		// AddMember() 함수 내에 최대 팀원수 검사가 포함되어 있습니다.
		if(!pActTeam->AddMember(pRcvPC->GetID(), pRcvPC->GetUserID(), pRcvPC->GetCharID(), g_ServerID))
		{
			// GLOBAL_STRING_ID 4002004 : ## 님의 팀에 가입하실 수 없습니다.
			SendPacket_TEAM_SC_JOIN(pRcvPC, pActPC->GetName(), pRcvPC->GetGUID(), pRcvPC->GetName(), 4002004); // 대상자에게 송신
			return;
		}
		pRcvPC->SetTeamID(pActTeam->GetID());
	}
	else // 팀이 없는 경우
	{
		// 팀을 만듭니다.
		pActTeam = new CTeam;
		pActTeam->AddMember(pActPC->GetID(), pActPC->GetUserID(), pActPC->GetCharID(), g_ServerID, TEAM_GRADE_CAPTAIN);
		pActTeam->AddMember(pRcvPC->GetID(), pRcvPC->GetUserID(), pRcvPC->GetCharID(), g_ServerID);
		if(!GetTeamMgr()->Add(pActTeam->GetID(), pActTeam))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_TEAM_CS_JOIN() -- if(!GetTeamMgr()->Add())\n");
			SC_ERROR(szError);
			sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActTeam->GetID());
			SC_ERROR(szError);

			delete pActTeam;
			return;
		}
		pActPC->SetTeamID(pActTeam->GetID());
		pRcvPC->SetTeamID(pActTeam->GetID());

		// 요청자의 오라이팩트 얻기
		EFFECT SelfAuraEff[MAX_CHAR_AURA_EFFECT] = {0,};
		int iSelfAuraCount = GetAllAuraEffect(pActPC, SelfAuraEff);
		GiveChildEffectByAllAura(pActPC, iSelfAuraCount, SelfAuraEff, pActPC);
	}

	// 클라이언트용 TEAM_MEMBER 정보 만들기
	TEAM_MEMBER arrTeam_Member[TEAM_MAX_MEMBER];
	memset(arrTeam_Member, 0, sizeof(TEAM_MEMBER)*TEAM_MAX_MEMBER);
	MakeTeamMemberInfo(pActTeam, arrTeam_Member);

	// 신규팀맴버의 오라이팩트 얻기
	EFFECT NewMemberAuraEff[MAX_CHAR_AURA_EFFECT] = {0,};
	EFFECT OldMemberAuraEff[MAX_CHAR_AURA_EFFECT] = {0,};
	
	int iNewMemberAuraCount = GetAllAuraEffect(pRcvPC, NewMemberAuraEff);

	// 팀원들에게 송신
	CPC* pSendPC = NULL;
	CEffectInfo* pEffectInfo = NULL;
	SynchRegionSet RegionSet;
	GetAroundRegions(pRcvPC, RegionSet);

	for(int i=0; i<pActTeam->GetMemberCnt(); i++)
	{
		// 채널이 다르면 패스(팀월드화)
		if(g_ServerID != pActTeam->GetMember(i)->wServerID) continue;
		pSendPC = GetPCMgr()->Find(pActTeam->GetMember(i)->uiInstanceID);
		CLTAutoPtr<CPC> apSendPC(pSendPC);
		if(pSendPC)
		{
			// 파티원 정보보내기
			SendPacket_TEAM_SC_JOIN(pSendPC, pActPC->GetName(), pRcvPC->GetGUID(), pRcvPC->GetName(), 0, pActTeam->GetLootingRule(), pActTeam->GetMemberCnt(), arrTeam_Member);
#if 1
			if(IsInRegions(pSendPC, pRcvPC->GetStageID(), pRcvPC->GetMapGroupID(), RegionSet)) 
			{
				// 신규맴버 -> 팀맴버
				GiveChildEffectByAllAura(pRcvPC, iNewMemberAuraCount, NewMemberAuraEff,pSendPC);

				// 팀맴버 -> 신규맴버
				if(pSendPC != pRcvPC )
				{
					int iOldMemberAuraCount = GetAllAuraEffect(pSendPC, OldMemberAuraEff);
					GiveChildEffectByAllAura(pSendPC, iOldMemberAuraCount, OldMemberAuraEff,pRcvPC);
				}
			}
#endif
		}
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.20 dhpark
// Note		: 팀참여응답(팀월드화용)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TEAM_CS_JOIN2(CPC* pRcvPC, char* pszActCharName)
{
	// 대상자가 팀에 가입되어 있는지 검사
	CTeam* pRcvTeam = GetTeamMgr()->Find(pRcvPC->GetTeamID());
	if(pRcvTeam)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_JOIN() -- if(pRcvTeam)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s, RcvName = %s[%d], uiTeamID = %u\n", pszActCharName, pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetTeamID());
		SC_ERROR(szError);
		return;
	}

	SendPacket_TEAM_GM_JOIN(pRcvPC, pszActCharName);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.11.14 dhpark
// Note		: 팀탈퇴
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TEAM_CS_SECEDE(CPC* pActPC)
{
	CTeam* pActTeam = GetTeamMgr()->Find(pActPC->GetTeamID());
	if(!pActTeam)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_SECEDE() -- if(!pActTeam)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetTeamID());
		SC_ERROR(szError);
		return;
	}

	TEAM_MEMBER_FORSERVER* pActMember = pActTeam->FindMember(pActPC->GetCharID());
	if(!pActMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_SECEDE() -- if(!pActMember)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pActTeam->GetID());
		SC_ERROR(szError);
		return;
	}


	// 파티탈퇴이므로 파티오라모두지우기
	RemoveAuraChildEffect(pActPC);

	// 탈퇴자가 준 오라를 팀원들에게서 제거
	SynchRegionSet RegionSet;
	GetAroundRegions(pActPC, RegionSet);
	RemoveAllAuraChildEffectInParty(pActPC, pActTeam, RegionSet);

	// 팀원들에게 팀탈퇴를 미리 알립니다.
	CPC* pSendPC = NULL;
	for(int i=0; i<pActTeam->GetMemberCnt(); i++)
	{
		// 채널이 다르면 패스(팀월드화)
		if(g_ServerID != pActTeam->GetMember(i)->wServerID) continue;
		pSendPC = GetPCMgr()->Find(pActTeam->GetMember(i)->uiInstanceID);
		CLTAutoPtr<CPC> apSendPC(pSendPC);
		if(pSendPC)
		{
			SendPacket_TEAM_SC_SECEDE(pSendPC, pActPC->GetGUID());
		}
	}

	// 실제처리
	if(TEAM_MIN_MEMBER >= pActTeam->GetMemberCnt()) // 2명중 한명이 탈퇴하여 팀을 해체해야하는 경우
	{
		// 팀해체를 위해서 팀원들의 PC정보중 TeamID 초기화
		for(int i=0; i<pActTeam->GetMemberCnt(); i++)
		{
			// 채널이 다르면 패스(팀월드화)
			if(g_ServerID != pActTeam->GetMember(i)->wServerID) continue;
			CPC* pPC = GetPCMgr()->Find(pActTeam->GetMember(i)->uiInstanceID);
			CLTAutoPtr<CPC> apPC(pPC);
			if(pPC)
			{
				pPC->SetTeamID(0);
				RemoveAuraChildEffect(pPC);
			}
		}

		// 팀관리자에서 팀삭제
		if(!GetTeamMgr()->Delete(pActTeam->GetID()))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_TEAM_CS_SECEDE() -- if(!GetTeamMgr()->Delete(pActTeam->GetID()))\n");
			SC_ERROR(szError);
			sprintf(szError, "    ActName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pActTeam->GetID());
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

		if(!pActTeam->DeleteMember(pActPC->GetCharID()))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_TEAM_CS_SECEDE() -- if(!pActTeam->DeleteMember())\n");
			SC_ERROR(szError);
			sprintf(szError, "    ActName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pActTeam->GetID());
			SC_ERROR(szError);
			return;
		}
		pActPC->SetTeamID(0);
		pActMember = NULL;

		//  팀장이었던 경우에는 팀장위임. 가장 오래된 유저를 새팀장으로 선정
		if(bCaptain)
		{
			// 새 팀장을 설정합니다. 권한을 모두 초기화하고 새팀장을 설정합니다.
			if(!pActTeam->SetCaptain(pActTeam->GetMember(0)->iCharID))
			{
				char szError[512] = {0,};
				sprintf(szError, "Proc_TEAM_CS_SECEDE() -- if(!pActTeam->SetCaptain())\n");
				SC_ERROR(szError);
				sprintf(szError, "    ActName = %s[%d], uiTeamID = %u, iNewCaptainID = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActTeam->GetID(), pActTeam->GetMember(0)->iCharID);
				SC_ERROR(szError);
				return;
			}

			CPC* pNewCaptainPC = GetPCMgr()->FindByCharID(pActTeam->GetCaptainID());
			CLTAutoPtr<CPC> apNewCaptainPC(pNewCaptainPC);
			if(!pNewCaptainPC)
			{
				char szError[512] = {0,};
				sprintf(szError, "Proc_TEAM_CS_SECEDE() -- if(!pNewCaptainPC)\n");
				SC_ERROR(szError);
				sprintf(szError, "    ActName = %s[%d], uiTeamID = %u, uiNewCaptainID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pActTeam->GetID(), pActTeam->GetCaptainID());
				SC_ERROR(szError);
				return;
			}

			// 팀원들에게 새팀장을 알립니다.
			for(int i=0; i<pActTeam->GetMemberCnt(); i++)
			{
				// 채널이 다르면 패스(팀월드화)
				if(g_ServerID != pActTeam->GetMember(i)->wServerID) continue;
				pSendPC = GetPCMgr()->Find(pActTeam->GetMember(i)->uiInstanceID);
				CLTAutoPtr<CPC> apSendPC(pSendPC);
				if(pSendPC)
				{
					SendPacket_TEAM_SC_CHANGECAPTAIN(pSendPC, pNewCaptainPC->GetGUID());
				}
			}
		}
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.20 dhpark
// Note		: 팀탈퇴(팀월드화용)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TEAM_CS_SECEDE2(CPC* pActPC)
{
	CTeam* pActTeam = GetTeamMgr()->Find(pActPC->GetTeamID());
	if(!pActTeam)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_SECEDE() -- if(!pActTeam)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetTeamID());
		SC_ERROR(szError);
		return;
	}

	TEAM_MEMBER_FORSERVER* pActMember = pActTeam->FindMember(pActPC->GetCharID());
	if(!pActMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_SECEDE() -- if(!pActMember)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pActTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	SendPacket_TEAM_GM_SECEDE(pActPC);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.11.14 dhpark
// Note		: 강퇴
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TEAM_CS_EXPEL(CPC* pActPC, GU_ID RcvCharGUID)
{
	// 요청자 팀정보
	CTeam* pActTeam = GetTeamMgr()->Find(pActPC->GetTeamID());
	if(!pActTeam)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_EXPEL() -- if(!pActTeam)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetTeamID());
		SC_ERROR(szError);
		return;
	}

	// 요청자 멤버정보
	TEAM_MEMBER_FORSERVER* pActMember = pActTeam->FindMember(pActPC->GetCharID());
	if(!pActMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_EXPEL() -- if(!pActMember)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pActTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	// 대상자 PC정보
	CPC* pRcvPC = GetPCMgr()->Find(GetGUID2InstanceID(RcvCharGUID));
	CLTAutoPtr<CPC> apRcvPC(pRcvPC);
	if(!pRcvPC)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_EXPEL() -- if(!pRcvPC)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvCharGUID = %I64u\n", pActPC->GetName(), pActPC->GetCharID(), RcvCharGUID);
		SC_ERROR(szError);
		return;
	}

	// 대상자 팀정보
	CTeam* pRcvTeam = GetTeamMgr()->Find(pRcvPC->GetTeamID());
	if(!pRcvTeam)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_EXPEL() -- if(!pRcvTeam)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetTeamID());
		SC_ERROR(szError);
		return;
	}

	// 대상자 멤버정보
	TEAM_MEMBER_FORSERVER* pRcvMember = pRcvTeam->FindMember(pRcvPC->GetCharID());
	if(!pRcvMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_EXPEL() -- if(!pRcvMember)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	// pActPC와 pRcvPC가 같은지 비교
	if(pActPC->GetID() == pRcvPC->GetID())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_EXPEL() -- if(pActPC->GetID() == pRcvPC->GetID())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 팀 비교
	if(pActTeam->GetID() != pRcvTeam->GetID())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_EXPEL() -- if(pActTeam->GetID() != pRcvTeam->GetID())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], uiActTeamID = %u, uiRcvTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActTeam->GetID(), pRcvTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	// 요청자 권한 검사
	if(pActTeam->GetCaptainID() != pActPC->GetCharID())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_EXPEL() -- if(pActTeam->GetCaptainID() != pActPC->GetCharID())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	// 해당유저의 모든 파티이팩트지우기
	RemoveAuraChildEffect(pRcvPC);

	// 강탈되는 맴버에 의해 걸린 파티 이팩트 지우기
	SynchRegionSet RegionSet;
	GetAroundRegions(pRcvPC, RegionSet);
	RemoveAllAuraChildEffectInParty(pRcvPC, pActTeam, RegionSet);

	// 강퇴
	// 팀원들에게 팀탈퇴를 미리 알립니다.
	CPC* pSendPC = NULL;
	for(int i=0; i<pActTeam->GetMemberCnt(); i++)
	{
		// 채널이 다르면 패스(팀월드화)
		if(g_ServerID != pActTeam->GetMember(i)->wServerID) continue;
		pSendPC = GetPCMgr()->Find(pActTeam->GetMember(i)->uiInstanceID);
		CLTAutoPtr<CPC> apSendPC(pSendPC);
		if(pSendPC)
		{
			SendPacket_TEAM_SC_EXPEL(pSendPC, pRcvPC->GetGUID());
		}
	}

	// 실제처리
	if(TEAM_MIN_MEMBER >= pActTeam->GetMemberCnt()) // 2명중 한명이 탈퇴하여 팀을 해체해야하는 경우
	{
		// 팀해체를 위해서 팀원들의 PC정보중 TeamID 초기화
		for(int i=0; i<pActTeam->GetMemberCnt(); i++)
		{
			// 채널이 다르면 패스(팀월드화)
			if(g_ServerID != pActTeam->GetMember(i)->wServerID) continue;
			CPC* pPC = GetPCMgr()->Find(pActTeam->GetMember(i)->uiInstanceID);
			CLTAutoPtr<CPC> apPC(pPC);
			if(pPC)
			{ 
				pPC->SetTeamID(0);
				RemoveAuraChildEffect(pPC);
			}
		}

		// 팀관리자에서 팀삭제
		if(!GetTeamMgr()->Delete(pActTeam->GetID()))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_TEAM_CS_EXPEL() -- if(!GetTeamMgr()->Delete(pActTeam->GetID()))\n");
			SC_ERROR(szError);
			sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActTeam->GetID());
			SC_ERROR(szError);
			return;
		}
		pActTeam = NULL;
		pActMember = NULL;
		pRcvMember = NULL;
	}
	else // 팀이 유지되는 경우
	{
		if(!pActTeam->DeleteMember(pRcvPC->GetCharID()))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_TEAM_CS_EXPEL() -- if(!pActTeam->DeleteMember())\n");
			SC_ERROR(szError);
			sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActTeam->GetID());
			SC_ERROR(szError);
			return;
		}
		pRcvPC->SetTeamID(0);
		pActMember = NULL;
		pRcvMember = NULL;
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.20 dhpark
// Note		: 강퇴(팀월드화용)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TEAM_CS_EXPEL2(CPC* pActPC, INT32 iRcvCharID)
{
	// 요청자 팀정보
	CTeam* pActTeam = GetTeamMgr()->Find(pActPC->GetTeamID());
	if(!pActTeam)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_EXPEL() -- if(!pActTeam)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetTeamID());
		SC_ERROR(szError);
		return;
	}

	// 요청자 멤버정보
	TEAM_MEMBER_FORSERVER* pActMember = pActTeam->FindMember(pActPC->GetCharID());
	if(!pActMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_EXPEL() -- if(!pActMember)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], iRcvCharID = %d, uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), iRcvCharID, pActTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	// 대상자 멤버정보
	TEAM_MEMBER_FORSERVER* pRcvMember = pActTeam->FindMember(iRcvCharID);
	if(!pRcvMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_EXPEL() -- if(!pRcvMember)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], iRcvCharID = %d, uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), iRcvCharID, pActTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	// pActPC와 pRcvPC가 같은지 비교
	if(pActPC->GetCharID() == iRcvCharID)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_EXPEL() -- if(pActPC->GetCharID() == iRcvCharID) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], iRcvCharID = %d, uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), iRcvCharID, pActTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	// 요청자 권한 검사
	if(pActTeam->GetCaptainID() != pActPC->GetCharID())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_EXPEL() -- if(pActTeam->GetCaptainID() != pActPC->GetCharID())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], iRcvCharID = %d, uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), iRcvCharID, pActTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	SendPacket_TEAM_GM_EXPEL(pActPC, iRcvCharID);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.11.14 dhpark
// Note		: 팀장위임
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TEAM_CS_CHANGECAPTAIN(CPC* pActPC, GU_ID RcvCharGUID)
{
	// 요청자 팀정보
	CTeam* pActTeam = GetTeamMgr()->Find(pActPC->GetTeamID());
	if(!pActTeam)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_CHANGECAPTAIN() -- if(!pActTeam)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetTeamID());
		SC_ERROR(szError);
		return;
	}

	// 요청자 멤버정보
	TEAM_MEMBER_FORSERVER* pActMember = pActTeam->FindMember(pActPC->GetCharID());
	if(!pActMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_CHANGECAPTAIN() -- if(!pActMember)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pActTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	// 대상자 PC정보
	CPC* pRcvPC = GetPCMgr()->Find(GetGUID2InstanceID(RcvCharGUID));
	CLTAutoPtr<CPC> apRcvPC(pRcvPC);
	if(!pRcvPC)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_CHANGECAPTAIN() -- if(!pRcvPC)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvCharGUID = %I64u\n", pActPC->GetName(), pActPC->GetCharID(), RcvCharGUID);
		SC_ERROR(szError);
		return;
	}

	// 대상자 팀정보
	CTeam* pRcvTeam = GetTeamMgr()->Find(pRcvPC->GetTeamID());
	if(!pRcvTeam)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_CHANGECAPTAIN() -- if(!pRcvTeam)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetTeamID());
		SC_ERROR(szError);
		return;
	}

	// 대상자 멤버정보
	TEAM_MEMBER_FORSERVER* pRcvMember = pRcvTeam->FindMember(pRcvPC->GetCharID());
	if(!pRcvMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_CHANGECAPTAIN() -- if(!pRcvMember)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	// 팀 비교
	if(pActTeam->GetID() != pRcvTeam->GetID())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_CHANGECAPTAIN() -- if(pActTeam->GetID() != pRcvTeam->GetID())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], uiActTeamID = %u, uiRcvTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActTeam->GetID(), pRcvTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	// 요청자 권한 검사
	if(pActTeam->GetCaptainID() != pActPC->GetCharID())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_CHANGECAPTAIN() -- if(pActTeam->GetCaptainID() != pActPC->GetCharID())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	// 팀장위임. 권한을 모두 초기화하고 새팀장을 설정합니다.
	if(!pActTeam->SetCaptain(pRcvPC->GetCharID()))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_CHANGECAPTAIN() -- if(!pActTeam->SetCaptain())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	// 팀원들에게 송신
	CPC* pSendPC = NULL;
	for(int i=0; i<pActTeam->GetMemberCnt(); i++)
	{
		// 채널이 다르면 패스(팀월드화)
		if(g_ServerID != pActTeam->GetMember(i)->wServerID) continue;
		pSendPC = GetPCMgr()->Find(pActTeam->GetMember(i)->uiInstanceID);
		CLTAutoPtr<CPC> apSendPC(pSendPC);
		if(pSendPC)
		{
			SendPacket_TEAM_SC_CHANGECAPTAIN(pSendPC, pRcvPC->GetGUID());
		}
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.20 dhpark
// Note		: 팀장위임(팀월드화용)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TEAM_CS_CHANGECAPTAIN2(CPC* pActPC, INT32 iRcvCharID)
{
	// 요청자 팀정보
	CTeam* pActTeam = GetTeamMgr()->Find(pActPC->GetTeamID());
	if(!pActTeam)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_CHANGECAPTAIN() -- if(!pActTeam)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u, iRcvCharID = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetTeamID(), iRcvCharID);
		SC_ERROR(szError);
		return;
	}

	// 요청자 멤버정보
	TEAM_MEMBER_FORSERVER* pActMember = pActTeam->FindMember(pActPC->GetCharID());
	if(!pActMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_CHANGECAPTAIN() -- if(!pActMember)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u, iRcvCharID = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetTeamID(), iRcvCharID);
		SC_ERROR(szError);
		return;
	}

	// 대상자 멤버정보
	TEAM_MEMBER_FORSERVER* pRcvMember = pActTeam->FindMember(iRcvCharID);
	if(!pRcvMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_CHANGECAPTAIN() -- if(!pRcvMember)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u, iRcvCharID = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetTeamID(), iRcvCharID);
		SC_ERROR(szError);
		return;
	}

	// pActPC와 pRcvPC가 같은지 비교
	if(pActPC->GetCharID() == iRcvCharID)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_CHANGECAPTAIN() -- if(pActPC->GetCharID() == iRcvCharID) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], iRcvCharID = %d, uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), iRcvCharID, pActTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	// 요청자 권한 검사
	if(pActTeam->GetCaptainID() != pActPC->GetCharID())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_CHANGECAPTAIN() -- if(pActTeam->GetCaptainID() != pActPC->GetCharID())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u, iRcvCharID = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetTeamID(), iRcvCharID);
		SC_ERROR(szError);
		return;
	}

	SendPacket_TEAM_GM_CHANGECAPTAIN(pActPC, iRcvCharID);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.11.14 dhpark
// Note		: 루팅룰변경
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TEAM_CS_CHANGELOOTINGRULE(CPC* pActPC, UINT8 byLootingRule)
{
	// 요청자 팀정보
	CTeam* pActTeam = GetTeamMgr()->Find(pActPC->GetTeamID());
	if(!pActTeam)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_CHANGELOOTINGRULE() -- if(!pActTeam)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetTeamID());
		SC_ERROR(szError);
		return;
	}

	// 요청자 멤버정보
	TEAM_MEMBER_FORSERVER* pActMember = pActTeam->FindMember(pActPC->GetCharID());
	if(!pActMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_CHANGELOOTINGRULE() -- if(!pActMember)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pActTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	// 요청자 권한 검사
	if(pActTeam->GetCaptainID() != pActPC->GetCharID())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_CHANGELOOTINGRULE() -- if(pActTeam->GetCaptainID() != pActPC->GetCharID())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pActTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	// 루팅타입 검사
	if(TEAM_LOOT_MAX <= byLootingRule)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_CHANGELOOTINGRULE() -- if(TEAM_LOOT_MAX <= byLootingRule)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u, byLootingRule = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActTeam->GetID(), byLootingRule);
		SC_ERROR(szError);
		return;
	}

	// 루팅룰 변경
	pActTeam->SetLootingRule(byLootingRule);

	// 팀원들에게 송신
	CPC* pSendPC = NULL;
	for(int i=0; i<pActTeam->GetMemberCnt(); i++)
	{
		// 채널이 다르면 패스(팀월드화)
		if(g_ServerID != pActTeam->GetMember(i)->wServerID) continue;
		pSendPC = GetPCMgr()->Find(pActTeam->GetMember(i)->uiInstanceID);
		CLTAutoPtr<CPC> apSendPC(pSendPC);
		if(pSendPC)
		{
			SendPacket_TEAM_SC_CHANGELOOTINGRULE(pSendPC, byLootingRule);
		}
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.20 dhpark
// Note		: 루팅룰변경(팀월드화용)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TEAM_CS_CHANGELOOTINGRULE2(CPC* pActPC, UINT8 byLootingRule)
{
	// 요청자 팀정보
	CTeam* pActTeam = GetTeamMgr()->Find(pActPC->GetTeamID());
	if(!pActTeam)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_CHANGELOOTINGRULE() -- if(!pActTeam)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetTeamID());
		SC_ERROR(szError);
		return;
	}

	// 요청자 멤버정보
	TEAM_MEMBER_FORSERVER* pActMember = pActTeam->FindMember(pActPC->GetCharID());
	if(!pActMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_CHANGELOOTINGRULE() -- if(!pActMember)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pActTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	// 요청자 권한 검사
	if(pActTeam->GetCaptainID() != pActPC->GetCharID())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_CHANGELOOTINGRULE() -- if(pActTeam->GetCaptainID() != pActPC->GetCharID())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pActTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	// 루팅타입 검사
	if(TEAM_LOOT_MAX <= byLootingRule)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_CHANGELOOTINGRULE() -- if(TEAM_LOOT_MAX <= byLootingRule)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u, byLootingRule = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActTeam->GetID(), byLootingRule);
		SC_ERROR(szError);
		return;
	}

	SendPacket_TEAM_GM_CHANGELOOTINGRULE(pActPC, byLootingRule);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.04.13 dhpark
// Note		: 팀원정보갱신 요청. 월드맵을 열고 있는 팀원은 일정주기마다 다른팀원의 정보를 요청합니다.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TEAM_CS_UPDATEMEMBER(CPC* pActPC, GU_ID RcvCharGUID)
{
	// 요청자 팀정보
	CTeam* pActTeam = GetTeamMgr()->Find(pActPC->GetTeamID());
	if(!pActTeam)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_UPDATEMEMBER() -- if(!pActTeam)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetTeamID());
		SC_ERROR(szError);
		return;
	}

	// 요청자 멤버정보
	TEAM_MEMBER_FORSERVER* pActMember = pActTeam->FindMember(pActPC->GetCharID());
	if(!pActMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_UPDATEMEMBER() -- if(!pActMember)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pActTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	// 대상자 PC정보
	CPC* pRcvPC = GetPCMgr()->Find(GetGUID2InstanceID(RcvCharGUID));
	CLTAutoPtr<CPC> apRcvPC(pRcvPC);
	if(!pRcvPC)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_UPDATEMEMBER() -- if(!pRcvPC)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvCharGUID = %I64u\n", pActPC->GetName(), pActPC->GetCharID(), RcvCharGUID);
		SC_ERROR(szError);
		return;
	}

	// 대상자 팀정보
	CTeam* pRcvTeam = GetTeamMgr()->Find(pRcvPC->GetTeamID());
	if(!pRcvTeam)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_UPDATEMEMBER() -- if(!pRcvTeam)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetTeamID());
		SC_ERROR(szError);
		return;
	}

	// 대상자 멤버정보
	TEAM_MEMBER_FORSERVER* pRcvMember = pRcvTeam->FindMember(pActPC->GetCharID());
	if(!pRcvMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_UPDATEMEMBER() -- if(!pRcvMember)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	// 팀 비교
	if(pActTeam->GetID() != pRcvTeam->GetID())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TEAM_CS_UPDATEMEMBER() -- if(pActTeam->GetID() != pRcvTeam->GetID())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], uiActTeamID = %u, uiRcvTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActTeam->GetID(), pRcvTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	// 대상자 팀원정보 만들기
	TEAM_MEMBER stTeam_Member;
	memset(&stTeam_Member, 0, sizeof(TEAM_MEMBER));
	if(!MakeTeamMemberInfo(pRcvPC, &stTeam_Member))
	{
		char szError[512] = {0,};
		sprintf(szError, "UpdateMemberForTeam() -- if(!MakeTeamMemberInfo())\n");
		SC_ERROR(szError);
		sprintf(szError, "    RcvName = %s[%d], uiTeamID = %u\n", pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	// 요청자에게 송신
	SendPacket_TEAM_SC_UPDATEMEMBER(pActPC, &stTeam_Member);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.11.16 dhpark
// Note		: 팀원정보 갱신. 레벨업다운시, 포탈시
////////////////////////////////////////////////////////////////////////////////
void CPCMain::UpdateMemberForTeam(CPC* pActPC)
{
	// 요청자 팀정보
	CTeam* pActTeam = GetTeamMgr()->Find(pActPC->GetTeamID());
	if(!pActTeam)
	{
		char szError[512] = {0,};
		sprintf(szError, "UpdateMemberForTeam() -- if(!pActTeam)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetTeamID());
		SC_ERROR(szError);
		return;
	}

	// 요청자 멤버정보
	TEAM_MEMBER_FORSERVER* pActMember = pActTeam->FindMember(pActPC->GetCharID());
	if(!pActMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "UpdateMemberForTeam() -- if(!pActMember)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pActTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	// 팀원정보 만들기
	TEAM_MEMBER stTeam_Member;
	memset(&stTeam_Member, 0, sizeof(TEAM_MEMBER));
	if(!MakeTeamMemberInfo(pActPC, &stTeam_Member))
	{
		char szError[512] = {0,};
		sprintf(szError, "UpdateMemberForTeam() -- if(!MakeTeamMemberInfo())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiTeamID = %u\n", pActPC->GetName(), pActPC->GetCharID(), pActTeam->GetID());
		SC_ERROR(szError);
		return;
	}

	// 팀원들에게 송신
	CPC* pSendPC = NULL;
	for(int i=0; i<pActTeam->GetMemberCnt(); i++)
	{
		// 채널이 다르면 패스(팀월드화)
		if(g_ServerID != pActTeam->GetMember(i)->wServerID) continue;
		pSendPC = GetPCMgr()->Find(pActTeam->GetMember(i)->uiInstanceID);
		CLTAutoPtr<CPC> apSendPC(pSendPC);
		if(pSendPC)
		{
			SendPacket_TEAM_SC_UPDATEMEMBER(pSendPC, &stTeam_Member);
		}
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.11.15 dhpark
// Note		: 클라이언트 송신용 팀원들의 정보를 만듭니다.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::MakeTeamMemberInfo(CTeam* pTeam, TEAM_MEMBER* pTeam_Member)
{
	CPC* pPC = NULL;
	for(int i=0; i<pTeam->GetMemberCnt(); i++)
	{
		// 채널이 다르면 PC를 찾지 않고 기본정보를 설정합니다.
		if(g_ServerID != pTeam->GetMember(i)->wServerID)
		{
			pTeam_Member[i].CharGUID = GetGlobalID(CLASS_ID_AVATAR, pTeam->GetMember(i)->uiInstanceID);
			pTeam_Member[i].byGrade = pTeam->GetMember(i)->byGrade;
			pTeam_Member[i].sLv = pTeam->GetMember(i)->sLv;
			pTeam_Member[i].byClass = pTeam->GetMember(i)->byClass;
			strcpy(pTeam_Member[i].szCharName, pTeam->GetMember(i)->szCharName);
			pTeam_Member[i].uiMaxHP = 0;
			pTeam_Member[i].uiHP = 0;
			pTeam_Member[i].uiMaxSP = 0;
			pTeam_Member[i].uiSP = 0;
			pTeam_Member[i].usStageID = pTeam->GetMember(i)->usStageID;
			pTeam_Member[i].usMapGroupID = pTeam->GetMember(i)->usMapGroupID;
			pTeam_Member[i].fPosX = 0.0f;
			pTeam_Member[i].fPosY = 0.0f;
			pTeam_Member[i].byWhere = 0;
#ifdef __ADD_WORLDTEAM
			pTeam_Member[i].iCharID = pTeam->GetMember(i)->iCharID;
			pTeam_Member[i].wServerID = pTeam->GetMember(i)->wServerID;
#endif
		}
		else
		{
			pPC = GetPCMgr()->Find(pTeam->GetMember(i)->uiInstanceID);
			CLTAutoPtr<CPC> apPC(pPC);
			if(pPC)
			{
				pTeam_Member[i].CharGUID = pPC->GetGUID();
				pTeam_Member[i].byGrade = pTeam->GetMember(i)->byGrade;
				pTeam_Member[i].sLv = pPC->GetLevel();
				pTeam_Member[i].byClass = (UINT8)pPC->GetClass();
				strcpy(pTeam_Member[i].szCharName, pPC->GetName());
				pTeam_Member[i].uiMaxHP = pPC->GetMaxHP();
				pTeam_Member[i].uiHP = pPC->GetHP();
				pTeam_Member[i].uiMaxSP = pPC->GetMaxSP();
				pTeam_Member[i].uiSP = pPC->GetSP();
				pTeam_Member[i].usStageID = (UINT16)pPC->GetStageID();
				pTeam_Member[i].usMapGroupID = (UINT16)pPC->GetMapGroupID();
				pTeam_Member[i].fPosX = pPC->GetPosX();
				pTeam_Member[i].fPosY = pPC->GetPosY();
				pTeam_Member[i].byWhere = (pPC->CheckDoing(DOING_CASHSHOP)) ? 1 : 0; // 현재는 캐쉬샵만 특수한 장소를 설정되어있어서 타입을 정의하지 않았습니다. 추가되면 정의필요. ^^; 
#ifdef __ADD_WORLDTEAM
				pTeam_Member[i].iCharID = pTeam->GetMember(i)->iCharID;
				pTeam_Member[i].wServerID = pTeam->GetMember(i)->wServerID;
#endif
			}
			else // 채널이동중인 경우는 기본정보를 설정합니다.
			{
				pTeam_Member[i].CharGUID = GetGlobalID(CLASS_ID_AVATAR, pTeam->GetMember(i)->uiInstanceID);
				pTeam_Member[i].byGrade = pTeam->GetMember(i)->byGrade;
				pTeam_Member[i].sLv = pTeam->GetMember(i)->sLv;
				pTeam_Member[i].byClass = pTeam->GetMember(i)->byClass;
				strcpy(pTeam_Member[i].szCharName, pTeam->GetMember(i)->szCharName);
				pTeam_Member[i].uiMaxHP = 0;
				pTeam_Member[i].uiHP = 0;
				pTeam_Member[i].uiMaxSP = 0;
				pTeam_Member[i].uiSP = 0;
				pTeam_Member[i].usStageID = pTeam->GetMember(i)->usStageID;
				pTeam_Member[i].usMapGroupID = pTeam->GetMember(i)->usMapGroupID;
				pTeam_Member[i].fPosX = 0.0f;
				pTeam_Member[i].fPosY = 0.0f;
				pTeam_Member[i].byWhere = 0;
#ifdef __ADD_WORLDTEAM
				pTeam_Member[i].iCharID = pTeam->GetMember(i)->iCharID;
				pTeam_Member[i].wServerID = pTeam->GetMember(i)->wServerID;
#endif
			}
		}
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.11.15 dhpark
// Note		: 클라이언트 송신용 팀원 정보를 만듭니다.
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::MakeTeamMemberInfo(CPC* pPC, TEAM_MEMBER* pTeam_Member)
{
	CTeam* pTeam = GetTeamMgr()->Find(pPC->GetTeamID());
	if(!pTeam) return false;

	TEAM_MEMBER_FORSERVER* pMember = pTeam->FindMember(pPC->GetCharID());
	if(!pMember) return false;

	// 채널이 다르면 PC를 찾지 않고 기본정보를 설정합니다.
	if(g_ServerID != pMember->wServerID)
	{
		pTeam_Member->CharGUID = GetGlobalID(CLASS_ID_AVATAR, pMember->uiInstanceID);
		pTeam_Member->byGrade = pMember->byGrade;
		pTeam_Member->sLv = pMember->sLv;
		pTeam_Member->byClass = pMember->byClass;
		strcpy(pTeam_Member->szCharName, pMember->szCharName);
		pTeam_Member->uiMaxHP = 0;
		pTeam_Member->uiHP = 0;
		pTeam_Member->uiMaxSP = 0;
		pTeam_Member->uiSP = 0;
		pTeam_Member->usStageID = pMember->usStageID;
		pTeam_Member->usMapGroupID = pMember->usMapGroupID;
		pTeam_Member->fPosX = 0.0f;
		pTeam_Member->fPosY = 0.0f;
		pTeam_Member->byWhere = 0;
#ifdef __ADD_WORLDTEAM
		pTeam_Member->iCharID = pMember->iCharID;
		pTeam_Member->wServerID = pMember->wServerID;
#endif
	}
	else
	{
		pTeam_Member->CharGUID = pPC->GetGUID();
		pTeam_Member->byGrade = pMember->byGrade;
		pTeam_Member->sLv = pPC->GetLevel();
		pTeam_Member->byClass = (UINT8)pPC->GetClass();
		strcpy(pTeam_Member->szCharName, pPC->GetName());
		pTeam_Member->uiMaxHP = pPC->GetMaxHP();
		pTeam_Member->uiHP = pPC->GetHP();
		pTeam_Member->uiMaxSP = pPC->GetMaxSP();
		pTeam_Member->uiSP = pPC->GetSP();
		pTeam_Member->usStageID = (UINT16)pPC->GetStageID();
		pTeam_Member->usMapGroupID = (UINT16)pPC->GetMapGroupID();
		pTeam_Member->fPosX = pPC->GetPosX();
		pTeam_Member->fPosY = pPC->GetPosY();
		pTeam_Member->byWhere = (pPC->CheckDoing(DOING_CASHSHOP)) ? 1 : 0; // 현재는 캐쉬샵만 특수한 장소를 설정되어있어서 타입을 정의하지 않았습니다. 추가되면 정의필요. ^^; 
#ifdef __ADD_WORLDTEAM
		pTeam_Member->iCharID = pMember->iCharID;
		pTeam_Member->wServerID = pMember->wServerID;
#endif
	}
	return true;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.07.01 dhpark
// Note		: 클라이언트 송신용 팀원 정보를 만듭니다.
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::MakeTeamMemberInfo(TEAM_MEMBER_FORSERVER* pMember, TEAM_MEMBER* pTeam_Member)
{
	if(!pMember) return false;

	// 채널이 다르면 PC를 찾지 않고 기본정보를 설정합니다.
	if(g_ServerID != pMember->wServerID)
	{
		pTeam_Member->CharGUID = GetGlobalID(CLASS_ID_AVATAR, pMember->uiInstanceID);
		pTeam_Member->byGrade = pMember->byGrade;
		pTeam_Member->sLv = pMember->sLv;
		pTeam_Member->byClass = pMember->byClass;
		strcpy(pTeam_Member->szCharName, pMember->szCharName);
		pTeam_Member->uiMaxHP = 0;
		pTeam_Member->uiHP = 0;
		pTeam_Member->uiMaxSP = 0;
		pTeam_Member->uiSP = 0;
		pTeam_Member->usStageID = pMember->usStageID;
		pTeam_Member->usMapGroupID = pMember->usMapGroupID;
		pTeam_Member->fPosX = 0.0f;
		pTeam_Member->fPosY = 0.0f;
		pTeam_Member->byWhere = 0;
#ifdef __ADD_WORLDTEAM
		pTeam_Member->iCharID = pMember->iCharID;
		pTeam_Member->wServerID = pMember->wServerID;
#endif
	}
	else
	{
		CPC* pPC = GetPCMgr()->Find(pMember->uiInstanceID);
		CLTAutoPtr<CPC> apPC(pPC);
		if(pPC)
		{
			pTeam_Member->CharGUID = pPC->GetGUID();
			pTeam_Member->byGrade = pMember->byGrade;
			pTeam_Member->sLv = pPC->GetLevel();
			pTeam_Member->byClass = (UINT8)pPC->GetClass();
			strcpy(pTeam_Member->szCharName, pPC->GetName());
			pTeam_Member->uiMaxHP = pPC->GetMaxHP();
			pTeam_Member->uiHP = pPC->GetHP();
			pTeam_Member->uiMaxSP = pPC->GetMaxSP();
			pTeam_Member->uiSP = pPC->GetSP();
			pTeam_Member->usStageID = (UINT16)pPC->GetStageID();
			pTeam_Member->usMapGroupID = (UINT16)pPC->GetMapGroupID();
			pTeam_Member->fPosX = pPC->GetPosX();
			pTeam_Member->fPosY = pPC->GetPosY();
			pTeam_Member->byWhere = (pPC->CheckDoing(DOING_CASHSHOP)) ? 1 : 0; // 현재는 캐쉬샵만 특수한 장소를 설정되어있어서 타입을 정의하지 않았습니다. 추가되면 정의필요. ^^; 
#ifdef __ADD_WORLDTEAM
			pTeam_Member->iCharID = pMember->iCharID;
			pTeam_Member->wServerID = pMember->wServerID;
#endif
		}
		else
		{
			pTeam_Member->CharGUID = GetGlobalID(CLASS_ID_AVATAR, pMember->uiInstanceID);
			pTeam_Member->byGrade = pMember->byGrade;
			pTeam_Member->sLv = pMember->sLv;
			pTeam_Member->byClass = pMember->byClass;
			strcpy(pTeam_Member->szCharName, pMember->szCharName);
			pTeam_Member->uiMaxHP = 0;
			pTeam_Member->uiHP = 0;
			pTeam_Member->uiMaxSP = 0;
			pTeam_Member->uiSP = 0;
			pTeam_Member->usStageID = pMember->usStageID;
			pTeam_Member->usMapGroupID = pMember->usMapGroupID;
			pTeam_Member->fPosX = 0.0f;
			pTeam_Member->fPosY = 0.0f;
			pTeam_Member->byWhere = 0;
#ifdef __ADD_WORLDTEAM
			pTeam_Member->iCharID = pMember->iCharID;
			pTeam_Member->wServerID = pMember->wServerID;
#endif
		}
	}
	return true;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.11.18 dhpark
// Note		: 루팅시 경험치 분배공식
////////////////////////////////////////////////////////////////////////////////
EXP CPCMain::CalcLootExp(CPC* pPC, CMonster* pMob, int iMobLv, int iLv, int iMemberCnt, int iTeamLv, int iDamage, int iMobMaxHP, EXP MonsterExp, int iMaxLv)
{
	if(0 >= iMobLv || 0 >= iLv || 0 >= iMemberCnt || 0 >= iTeamLv || 0 >= iDamage || 0 >= iMobMaxHP || 0 >= MonsterExp || 0 >= iMaxLv)
	{
		// 데미지가 0인 경우는 선공몹이 선택한 PC일 경우입니다.
		// 몬스터경험치가 0인것은 기획의도에 따릅니다. 
		// 이외의 경우는 모두 로그를 남기고 경험치를 0으로 리턴합니다.
		if(0 == iDamage || 0 == MonsterExp) return 0;
		
		char szError[512] = {0,};
		sprintf(szError, "CalcLootExp() -- if(0 >= iMobLv || 0 >= iLv || ...)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], MobName = %s[%d], iMobLv = %d, iLv = %d, iMemberCnt = %d, iTeamLv = %d, iDamage = %d, iMobMaxHP = %d, MonsterExp = %I64d\n", pPC->GetName(), pPC->GetCharID(), pMob->GetName(), pMob->GetID(), iMobLv, iLv, iMemberCnt, iTeamLv, iDamage, iMobMaxHP, MonsterExp);
		SC_ERROR(szError);
		return 0;
	}

	const float fMobLvFactorRatio = 0.01f;
	const float fTeamFactorRatio = 0.01f;
	const float fTeamLvFactorRatio = 0.01f;
	const float fXPFactorRatio = 0.01f;

	float fDmgFactor = (float)iDamage / (float)iMobMaxHP;
	if(1.0f < fDmgFactor) fDmgFactor = 1.0f;

	int iMobLvFactor = GetMobLvFactorList()->GetFactor(iMobLv, iLv);
	int iTeamFactor = GetTeamFactorList()->GetFactor(iMemberCnt);
	int iTeamLvFactor = 0;
#ifdef __ADD_CHANGE_EXPTHEORY
	if(SITE_SANDA == GetLocalizationManager()->GetFlag(LOCAL_DEFINE_SITE))
	{
		iTeamLvFactor = GetTeamLvFactorList()->GetFactor(iTeamLv, iLv);
	}
	else
	{
		iTeamLvFactor = GetTeamLvFactorList()->GetFactor(iMaxLv, iLv);
	}
#else
	iTeamLvFactor = GetTeamLvFactorList()->GetFactor(iTeamLv, iLv);
#endif
	int	iHitFactor	= pPC->GetCounter(ATTACK_HIT) * 0.3f;
	// 2008.03.20 dhpark 전역이벤트추가에 따른 공식변경. PC의 추가율 + 전역이벤트값
	int iXPFactor = pPC->GetCurrentValue(ABILITY_LOOTING_EXP) + GetGlobalEventApplyMgr()->GetExpRate() + 100 + iHitFactor; 
	int iFetigueFactor = pPC->GetFetigue(); 

	if(0 > iMobLvFactor || 0 > iTeamFactor || 0 > iTeamLvFactor || 0 > iFetigueFactor )
	{
		char szError[512] = {0,};
		sprintf(szError, "CalcLootExp() -- if(0 > iMobLvFactor || 0 > iTeamFactor || 0 > iTeamLvFactor)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], MobName = %s[%d], iMobLvFactor = %d, iTeamFactor = %d, iTeamLvFactor = %d, iFetigue = %d\n", pPC->GetName(), pPC->GetCharID(), pMob->GetName(), pMob->GetID(), iMobLvFactor, iTeamFactor, iTeamLvFactor, iFetigueFactor);
		SC_ERROR(szError);
		return 0;
	}

	return (EXP)((MonsterExp * fDmgFactor) * (iMobLvFactor * fMobLvFactorRatio) * (iTeamFactor * fTeamFactorRatio) * (iTeamLvFactor * fTeamLvFactorRatio) * (iXPFactor * fXPFactorRatio)*(iFetigueFactor*0.01));
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.11.18 dhpark
// Note		: 루팅시 돈 분배공식
////////////////////////////////////////////////////////////////////////////////
INT64 CPCMain::CalcLootMoney(CPC* pPC, CMonster* pMob, int iMobLv, int iLv, int iMemberCnt, INT64 iMonsterMoney)
{
	if(0 >= iMobLv || 0 >= iLv || 0 >= iMemberCnt || 0 >= iMonsterMoney)
	{
		// 몬스터돈이 0인 경우는 기획의도에 따릅니다.
		// 이외의 경우는 로그는 남깁니다.
		if(0 == iMonsterMoney) return 0;

		char szError[512] = {0,};
		sprintf(szError, "CalcLootMoney() -- if(0 >= iMobLv || 0 >= iLv || 0 >= iMemberCnt || 0 >= iMonsterMoney)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], MobName = %s[%d], iMobLv = %d, iLv = %d, iMemberCnt = %d, iMonsterMoney = %I64d\n", pPC->GetName(), pPC->GetCharID(), pMob->GetName(), pMob->GetID(), iMobLv, iLv, iMemberCnt, iMonsterMoney);
		SC_ERROR(szError);
		return 0;
	}

	const float fMobLvFactorRatio = 0.01f;
	const float fTeamFactorRatio = 0.01f;
	const float fElyFactorRatio = 0.01f;

	int iMobLvFactor = GetMobLvFactorList()->GetFactor(iMobLv, iLv);
	int iTeamFactor = GetTeamFactorList()->GetFactor(iMemberCnt);
	int	iHitFactor	= pPC->GetCounter(ATTACK_HIT) * 0.3f;
	// 2008.03.20 dhpark 전역이벤트추가에 따른 공식변경. PC의 추가율 + 전역이벤트값
	int iElyFactor = pPC->GetCurrentValue(ABILITY_LOOTING_MONEY) + GetGlobalEventApplyMgr()->GetElyRate() + 100 + iHitFactor;	// 2005.11.18 dhpark 현재 적용안됨
	int iFetigueFactor = pPC->GetFetigue(); 

	if(0 > iMobLvFactor || 0 > iTeamFactor)
	{
		char szError[512] = {0,};
		sprintf(szError, "CalcLootMoney() -- if(0 > iMobLvFactor || 0 > iTeamFactor || 0 > iFetigueFactor)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], MobName = %s[%d], iMobLvFactor = %d, iTeamFactor = %d\n", pPC->GetName(), pPC->GetCharID(), pMob->GetName(), pMob->GetID(), iMobLvFactor, iTeamFactor);
		SC_ERROR(szError);
		return 0;
	}

	INT64 iMoney = (INT64)(iMonsterMoney * (iMobLvFactor * fMobLvFactorRatio) * (iTeamFactor * fTeamFactorRatio) * (iElyFactor * fElyFactorRatio)* (iFetigueFactor*0.01));
	if(0 > iMoney)
	{
		char szError[512] = {0,};
		sprintf(szError, "CalcLootMoney() -- if(0 > iMoney) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], MobName = %s[%d], iMobLv = %d, iLv = %d, iMemberCnt = %d, iMonsterMoney = %I64d \n", pPC->GetName(), pPC->GetCharID(), pMob->GetName(), pMob->GetID(), iMobLv, iLv, iMemberCnt, iMonsterMoney);
		SC_ERROR(szError);
		sprintf(szError, "    iMobLvFactor = %d, iTeamFactor = %d, iElyFactor = %d, iFetigue = %d\n", iMobLvFactor, iTeamFactor, iElyFactor, iFetigueFactor);
		SC_ERROR(szError);
		return 0;
	}
	return iMoney;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.11.18 dhpark
// Note		: 두 PC간의 거리를 검사합니다.
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckDistance(CPC* pSrcPC, CPC* pDstPC, float fDistX, float fDistY)
{
	if(pSrcPC->GetStageID() != pDstPC->GetStageID()				// 스테이지
		|| pSrcPC->GetMapGroupID() != pDstPC->GetMapGroupID())	// 맵그룹
	{
		return false;
	}

	if(pDstPC->GetPosX() < pSrcPC->GetPosX() - fDistX		// 왼쪽
		|| pDstPC->GetPosX() > pSrcPC->GetPosX() + fDistX	// 오른쪽
		|| pDstPC->GetPosY() < pSrcPC->GetPosY() - fDistY	// 위
		|| pDstPC->GetPosY() > pSrcPC->GetPosY() + fDistY)	// 아래
	{
		return false;
	}

	return true;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.11.18 dhpark
// Note		: 유효한 팀원들을 구합니다.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::GetValidMembers(CPC* pSrcPC, CTeam* pTeam, VALID_MEMBER* pValid_Member)
{
	int iCnt = 0, iTeamTotalLv = 0, iTeamLv = 0, iMaxLv = 0;
	UINT32 arrCharID[TEAM_MAX_MEMBER] = {0,};
	for(int i=0; i<pTeam->GetMemberCnt(); i++)
	{
		// 채널이 다르면 패스(팀월드화)
		if(g_ServerID != pTeam->GetMember(i)->wServerID) continue;
		CPC* pPC = GetPCMgr()->Find(pTeam->GetMember(i)->uiInstanceID);
		CLTAutoPtr<CPC> apPC(pPC);
		if(!pPC) continue;

		// 상태 검사. 캐쉬샵에 들어가면 멀리있는것과 동일하게 처리합니다.
		if(pPC->CheckDoing(DOING_NOTPLAY | DOING_CASHSHOP)) continue;

		// 거리검사
		if(CheckDistance(pSrcPC, pPC, TEAM_DIST_X, TEAM_DIST_Y))
		{
			iTeamTotalLv += pPC->GetLevel();
			arrCharID[iCnt++] = pTeam->GetMember(i)->iCharID;
			// 2008.04.08 dhpark 국가별 경험치 계산공식분리를 위해서 추가합니다.
			if(iMaxLv < pPC->GetLevel()) iMaxLv = pPC->GetLevel();
		}
	}
	
	// 2006.07.12 dhpark 파티원이 모두 다른곳에 있는 경우가 있기때문에 0으로 나누는것을 막기 위해서 추가합니다.
	if(0 < iCnt) iTeamLv = iTeamTotalLv / iCnt;

	pValid_Member->iCnt = iCnt;
	pValid_Member->iTeamLv = iTeamLv;
	memcpy(pValid_Member->arrCharID, arrCharID, sizeof(INT32)*TEAM_MAX_MEMBER);
	pValid_Member->iMaxLv = iMaxLv;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.11.18 dhpark
// Note		: 루팅룰에 따라 아이템오너를 결정합니다.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::GetLootItemOwner(CTeam* pTeam, VALID_MEMBER* pValid_Member, CHARID arrCharID[])
{
	if(TEAM_LOOT_ORDER == pTeam->GetLootingRule())
	{
		int iLooterIndex = 0;
		UINT32 uiLootCharID = 0;
		UINT32 uiMinLootingOrder = 0xFFFFFFFF;
		TEAM_MEMBER_FORSERVER* pMember = NULL;
		for(int i=0; i<pValid_Member->iCnt; i++)
		{
			CPC* pTeamPC = GetPCMgr()->FindByCharID(pValid_Member->arrCharID[i]);
			CLTAutoPtr<CPC> apTeamPC(pTeamPC);
			if(!pTeamPC) continue;

			pMember = pTeam->FindMember(pValid_Member->arrCharID[i]);
			if(!pMember) continue;

			// 루팅순서가 가장먼저인 PC를 찾습니다.
			if(uiMinLootingOrder > pMember->uiLootingOrder)
			{
				iLooterIndex = i;
				uiLootCharID = pTeamPC->GetCharID();
				uiMinLootingOrder = pMember->uiLootingOrder;
			}
		}

		// 루팅순서가 가장 먼저인 PC에게 루팅권한을 주고 마지막루팅순서로 설정합니다.
		pMember = pTeam->FindMember(pValid_Member->arrCharID[iLooterIndex]);
		if(pMember)
		{
			arrCharID[0] = uiLootCharID;
			pMember->uiLootingOrder = pTeam->GetNextLootingOrder();
		}
	}
	else if(TEAM_LOOT_RANDOM == pTeam->GetLootingRule())
	{
		// 랜덤으로 후보중 하나를 선택합니다.
		int iLooterIndex = 0;
		if(0 != pValid_Member->iCnt) // 2007.04.27 dhpark 에러방지를 위한 코드.
		{
			iLooterIndex = rand() % pValid_Member->iCnt;
		}

		CPC* pTeamPC = GetPCMgr()->FindByCharID(pValid_Member->arrCharID[iLooterIndex]);
		CLTAutoPtr<CPC> apTeamPC(pTeamPC);
		if(pTeamPC)
		{
			arrCharID[0] = pTeamPC->GetCharID();
		}
	}
	else if(TEAM_LOOT_FREE == pTeam->GetLootingRule())
	{
		int iLootCnt = 0;
		for(int i=0; i<pValid_Member->iCnt; i++)
		{
			CPC* pTeamPC = GetPCMgr()->FindByCharID(pValid_Member->arrCharID[i]);
			CLTAutoPtr<CPC> apTeamPC(pTeamPC);
			if(!pTeamPC) continue;

			// 루팅후보들 모두에게 루팅권한을 줍니다.
			arrCharID[iLootCnt++] = pTeamPC->GetCharID();
		}
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.07.13 dhpark
// Note		: 채널을 나가는 자신을 제외하고 현재 채널에 존재하는 팀원이 없으면 팀삭제
////////////////////////////////////////////////////////////////////////////////
void CPCMain::CheckDeleteTeam(CPC* pPC)
{
	CTeam* pTeam = GetTeamMgr()->Find(pPC->GetTeamID());
	if(!pTeam) return;

	for(int i=0; i<pTeam->GetMemberCnt(); i++)
	{
		// 자신이 아니면서 채널에 존재하는 팀원이 있으면 리턴
		if(pPC->GetCharID() != pTeam->GetMember(i)->iCharID && g_ServerID == pTeam->GetMember(i)->wServerID) return;
	}

	// 자신을 제외한 팀원이 현재채널에 없으므로 팀삭제(자신은 나가는중이므로)
	GetTeamMgr()->Delete(pPC->GetTeamID());
}
