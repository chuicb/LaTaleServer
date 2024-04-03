#include "stdafx.h"

#include "LataleGameLogicThread.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// 팀초대
// TEAM_CS_REQUEST = 550,
// char				szRcvCharName[LEN_NAME+1];	// 대상자이름
DEFINE_PACKET_PROC2(TEAM_CS_REQUEST,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	char			szRcvCharName[LEN_NAME+1];	// 대상자이름

	GETDATA(szRcvCharName, LEN_NAME+1);
	szRcvCharName[LEN_NAME] = '\0';

#ifdef __ADD_WORLDTEAM
	CPCMain::Proc_TEAM_CS_REQUEST2(pPC, szRcvCharName);
#else
	CPCMain::Proc_TEAM_CS_REQUEST(pPC, szRcvCharName);
#endif

}
DEFINE_PACKET_END()

// 팀참여응답
// TEAM_CS_JOIN,
// char				szActCharName[LEN_NAME+1];	// 요청자이름
DEFINE_PACKET_PROC2(TEAM_CS_JOIN,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	char			szActCharName[LEN_NAME+1];	// 요청자이름

	GETDATA(szActCharName, LEN_NAME+1);
	szActCharName[LEN_NAME] = '\0';

#ifdef __ADD_WORLDTEAM
	CPCMain::Proc_TEAM_CS_JOIN2(pPC, szActCharName);
#else
	CPCMain::Proc_TEAM_CS_JOIN(pPC, szActCharName);
#endif
}
DEFINE_PACKET_END()

// 팀탈퇴
// TEAM_CS_SECEDE,
DEFINE_PACKET_PROC2(TEAM_CS_SECEDE,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

#ifdef __ADD_WORLDTEAM
	CPCMain::Proc_TEAM_CS_SECEDE2(pPC);
#else
	CPCMain::Proc_TEAM_CS_SECEDE(pPC);
#endif
}
DEFINE_PACKET_END()

// 강퇴
// TEAM_CS_EXPEL,
// GU_ID			RcvCharGUID;				// 강퇴자
DEFINE_PACKET_PROC2(TEAM_CS_EXPEL,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

#ifdef __ADD_WORLDTEAM
	INT32			iRcvCharID;					// 새팀장

	GETVALUE(iRcvCharID);

	CPCMain::Proc_TEAM_CS_EXPEL2(pPC, iRcvCharID);
#else
	GU_ID			RcvCharGUID;				// 강퇴자

	GETVALUE(RcvCharGUID);

	CPCMain::Proc_TEAM_CS_EXPEL(pPC, RcvCharGUID);
#endif
}
DEFINE_PACKET_END()

// 팀장위임
// TEAM_CS_CHANGECAPTAIN,
// GU_ID			RcvCharGUID;				// 새팀장
DEFINE_PACKET_PROC2(TEAM_CS_CHANGECAPTAIN,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

#ifdef __ADD_WORLDTEAM
	INT32			iRcvCharID;					// 새팀장

	GETVALUE(iRcvCharID);

	CPCMain::Proc_TEAM_CS_CHANGECAPTAIN2(pPC, iRcvCharID);
#else
	GU_ID			RcvCharGUID;				// 새팀장

	GETVALUE(RcvCharGUID);

	CPCMain::Proc_TEAM_CS_CHANGECAPTAIN(pPC, RcvCharGUID);
#endif
}
DEFINE_PACKET_END()

// 루팅룰변경
// TEAM_CS_CHANGELOOTINGRULE,
// UINT8			byLootingRule;				// 새루팅룰
DEFINE_PACKET_PROC2(TEAM_CS_CHANGELOOTINGRULE,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT8			byLootingRule;				// 새루팅룰

	GETVALUE(byLootingRule);

#ifdef __ADD_WORLDTEAM
	CPCMain::Proc_TEAM_CS_CHANGELOOTINGRULE2(pPC, byLootingRule);
#else
	CPCMain::Proc_TEAM_CS_CHANGELOOTINGRULE(pPC, byLootingRule);
#endif
}
DEFINE_PACKET_END()

// 팀원정보갱신 요청. 월드맵을 열고 있는 팀원은 일정주기마다 다른팀원의 정보를 요청합니다.
// TEAM_CS_UPDATEMEMBER,
// GU_ID			RcvCharGUID;				// 정보가 갱신될 팀원
DEFINE_PACKET_PROC2(TEAM_CS_UPDATEMEMBER,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	GU_ID			RcvCharGUID;				// 정보가 갱신될 팀원

	GETVALUE(RcvCharGUID);

	CPCMain::Proc_TEAM_CS_UPDATEMEMBER(pPC, RcvCharGUID);
}
DEFINE_PACKET_END()
