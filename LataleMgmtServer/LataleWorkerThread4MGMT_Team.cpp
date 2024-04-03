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

#include "../LataleGameLogic/TeamManager.h"

#include "PCMain.h"

DEFINE_PACKET_PROC(TEAM_GM_REQUEST)
{
	char				szActCharName[LEN_NAME+1];		// 요청자캐릭터명
	char				szRcvCharName[LEN_NAME+1];		// 대상자캐릭터명
	UINT32				uiActTeamID;					// 요청자팀아이디(요청자가 팀이 없으면 0)
	INT32				iActCharID;						// 요청자캐릭터DB키
	UINT16				wActServerID;					// 요청자서버아이디
	INSTANCE_ID			ActPCIID;						// 요청자인스턴스아이디

	GETDATA(szActCharName, LEN_NAME+1);
	GETDATA(szRcvCharName, LEN_NAME+1);
	GETVALUE(uiActTeamID);
	GETVALUE(iActCharID);
	GETVALUE(wActServerID);
	GETVALUE(ActPCIID);

	CPCMain::Proc_TEAM_GM_REQUEST(pSessionContext, szActCharName, szRcvCharName, uiActTeamID, iActCharID, wActServerID, ActPCIID);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TEAM_GM_REQUEST_RECV)
{
	UINT16				wActServerID;					// 요청자서버아이디
	INSTANCE_ID			ActPCIID;						// 요청자인스턴스아이디
	char				szRcvCharName[LEN_NAME+1];		// 대상자캐릭터명
	GLOBAL_STRING_ID	ErrorID;						// 에러아이디

	GETVALUE(wActServerID);
	GETVALUE(ActPCIID);
	GETDATA(szRcvCharName, LEN_NAME+1);
	GETVALUE(ErrorID);

	CPCMain::Proc_TEAM_GM_REQUEST_RECV(pSessionContext, wActServerID, ActPCIID, szRcvCharName, ErrorID);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TEAM_GM_JOIN)
{
	char				szActCharName[LEN_NAME+1];		// 요청자캐릭터명
	char				szRcvCharName[LEN_NAME+1];		// 대상자캐릭터명
	INT32				iRcvUserID;						// 대상자유저DB키
	INT32				iRcvCharID;						// 대상자캐릭터DB키
	UINT16				wRcvServerID;					// 대상자서버아이디
	INSTANCE_ID			RcvPCIID;						// 대상자인스턴스아이디

	GETDATA(szActCharName, LEN_NAME+1);
	GETDATA(szRcvCharName, LEN_NAME+1);
	GETVALUE(iRcvUserID);
	GETVALUE(iRcvCharID);
	GETVALUE(wRcvServerID);
	GETVALUE(RcvPCIID);

	CPCMain::Proc_TEAM_GM_JOIN(pSessionContext, szActCharName, szRcvCharName, iRcvUserID, iRcvCharID, wRcvServerID, RcvPCIID);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TEAM_GM_SECEDE)
{
	UINT32					uiActTeamID;					// 요청자팀아이디
	INT32					iActCharID;						// 요청자캐릭터DB키

	GETVALUE(uiActTeamID);
	GETVALUE(iActCharID);

	CPCMain::Proc_TEAM_GM_SECEDE(pSessionContext, uiActTeamID, iActCharID);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TEAM_GM_EXPEL)
{
	UINT32					uiActTeamID;					// 요청자팀아이디
	INT32					iActCharID;						// 요청자캐릭터DB키
	INT32					iRcvCharID;						// 대상자캐릭터DB키

	GETVALUE(uiActTeamID);
	GETVALUE(iActCharID);
	GETVALUE(iRcvCharID);

	CPCMain::Proc_TEAM_GM_EXPEL(pSessionContext, uiActTeamID, iActCharID, iRcvCharID);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TEAM_GM_CHANGECAPTAIN)
{
	UINT32					uiActTeamID;					// 요청자팀아이디
	INT32					iActCharID;						// 요청자캐릭터DB키
	INT32					iRcvCharID;						// 대상자캐릭터DB키

	GETVALUE(uiActTeamID);
	GETVALUE(iActCharID);
	GETVALUE(iRcvCharID);

	CPCMain::Proc_TEAM_GM_CHANGECAPTAIN(pSessionContext, uiActTeamID, iActCharID, iRcvCharID);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TEAM_GM_CHANGELOOTINGRULE)
{
	UINT32					uiActTeamID;					// 요청자팀아이디
	INT32					iActCharID;						// 요청자캐릭터DB키
	UINT8					byLootingRule;					// 새루팅룰

	GETVALUE(uiActTeamID);
	GETVALUE(iActCharID);
	GETVALUE(byLootingRule);

	CPCMain::Proc_TEAM_GM_CHANGELOOTINGRULE(pSessionContext, uiActTeamID, iActCharID, byLootingRule);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TEAM_GM_REGISTER)
{
	int					iCnt = 0;
	TEAM_REGISTER		stTeamRegister = {0,};

	GETVALUE(iCnt);
	if(iCnt > TEAM_MAX_PERPACKET) return; // 안전장치

	for(int i=0; i<iCnt; i++)
	{
		GETDATA(&stTeamRegister, sizeof(TEAM_REGISTER));

		// 등록. 이미 있으면 내부에서 패스함.
		GetTeamMgr()->Add(&stTeamRegister);
	}
}
DEFINE_PACKET_END()
