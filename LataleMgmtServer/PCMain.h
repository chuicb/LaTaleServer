///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.28 dhpark
// Note		: 전역함수들의 묶음
///////////////////////////////////////////////////////////////////////////////
#pragma once

#include "GlobalDefines_Share.h"
#include "../LataleGameLogic/Team.h"
#include "PVPWaitManager.h"

class CPacketComposer;

class CPCMain
{
public:
	CPCMain(void);
	~CPCMain(void);

public:
	///////////////////////////////////////////////////////////////////////////
	//
	// Common
	//

	//
	// Common
	//
	///////////////////////////////////////////////////////////////////////////

	///////////////////////////////////////////////////////////////////////////
	//
	// Guild
	//
	static void SendPacket_TEAM_MG_REQUEST(CSessionContext* pSessionContext, INSTANCE_ID ActPCIID, char* pszRcvCharName, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_TEAM_MG_REQUEST_RECV(CSessionContext* pSessionContext, UINT16 wActServerID, INSTANCE_ID ActPCIID, INSTANCE_ID RcvPCIID, char* pszActCharName, char* pszRcvCharName);
	static void SendPacket_TEAM_MG_JOIN(CSessionContext* pSessionContext, UINT16 wActServerID, INSTANCE_ID ActPCIID, char* pszActCharName, UINT16 wRcvServerID, INSTANCE_ID RcvPCIID, char* pszRcvCharName, GLOBAL_STRING_ID ErrorID, CTeam* pActTeam = NULL);
	static void SendPacket_TEAM_MG_SECEDE(UINT32 uiActTeamID, INT32 iActCharID, CTeam* pActTeam);
	static void SendPacket_TEAM_MG_EXPEL(UINT32 uiActTeamID, INT32 iRcvCharID, CTeam* pActTeam);
	static void SendPacket_TEAM_MG_CHANGECAPTAIN(UINT32 uiActTeamID, INT32 iRcvCharID, CTeam* pActTeam);
	static void SendPacket_TEAM_MG_CHANGELOOTINGRULE(UINT32 uiActTeamID, UINT8 byLootingRule, CTeam* pActTeam);
	static void SendPacket_TEAM_MG_UPDATEMEMBER(UINT32 uiActTeamID, TEAM_MEMBER_FORSERVER* pMember, CTeam* pActTeam);
	static void SendPacket_WORLD_MG_ENTER_TEAM(CSessionContext* pSessionContext, INSTANCE_ID ActPCIID, CTeam* pActTeam);

	static void Proc_TEAM_GM_REQUEST(CSessionContext* pSessionContext, char* pszActCharName, char* pszRcvCharName, UINT32 uiActTeamID, INT32 iActCharID, UINT16 wActServerID, INSTANCE_ID ActPCIID);
	static void Proc_TEAM_GM_REQUEST_RECV(CSessionContext* pSessionContext, UINT16 wActServerID, INSTANCE_ID ActPCIID, char* pszRcvCharName, GLOBAL_STRING_ID ErrorID);
	static void Proc_TEAM_GM_JOIN(CSessionContext* pSessionContext, char* pszActCharName, char* pszRcvCharName, INT32 iRcvUserID, INT32 iRcvCharID, UINT16 wRcvServerID, INSTANCE_ID RcvPCIID);
	static void Proc_TEAM_GM_SECEDE(CSessionContext* pSessionContext, UINT32 uiActTeamID, INT32 iActCharID);
	static void Proc_TEAM_GM_EXPEL(CSessionContext* pSessionContext, UINT32 uiActTeamID, INT32 iActCharID, INT32 iRcvCharID);
	static void Proc_TEAM_GM_CHANGECAPTAIN(CSessionContext* pSessionContext, UINT32 uiActTeamID, INT32 iActCharID, INT32 iRcvCharID);
	static void Proc_TEAM_GM_CHANGELOOTINGRULE(CSessionContext* pSessionContext, UINT32 uiActTeamID, INT32 iActCharID, UINT8 byLootingRule);

	static bool CheckServerID(UINT16 arrServerID[], int iCnt, UINT16 wServerID);
	static void SendPacketToServerInTeam(CTeam* pActTeam, CPacketComposer& objPacket);
	static void SetTeamMember(TEAM_MEMBER_FORSERVER* pMember, COnlineUserInfo* pUser);
	static void SetTeamMember(TEAM_MEMBER_FORSERVER* pMember, COnlineUserInfo* pUser, UINT8 byGrade);
	static void RefreshTeamMembers(CTeam* pTeam);
	//
	// Guild
	//
	///////////////////////////////////////////////////////////////////////////

	///////////////////////////////////////////////////////////////////////////
	//
	// PVP
	//
	static void SendPacket_PVP_MG_REGIST(CSessionContext* pSessionContext, PVPWAIT* pActPVPWait, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_PVP_MG_CANCEL(CSessionContext* pSessionContext, PVPWAIT* pActPVPWait, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_PVP_MG_RESERVE(CSessionContext* pSessionContext, PVPIN* pPVPIn, STL_PVPWaitList* pPVPMemberList);
	static void SendPacket_PVP_MG_IN(CSessionContext* pSessionContext, INSTANCE_ID ActPCIID, GLOBAL_STRING_ID ErrorID, PVPIN* pPVPIn = NULL);
	static void SendPacket_PVP_MG_IN(INT32 iMemberCnt, PVPWAIT* pActPVPWait, GLOBAL_STRING_ID ErrorID, PVPIN* pPVPIn = NULL);
	static void SendPacket_PVP_MG_IN(STL_PVPWaitList* pPVPMemberList, GLOBAL_STRING_ID ErrorID, PVPIN* pPVPIn = NULL);

	static void Proc_PVP_GM_REGIST(CSessionContext* pSessionContext, PVPWAIT* pActPVPWait, UINT8 byPVPType, UINT32 uiPVPScale);
	static void Proc_PVP_GM_CANCEL(CSessionContext* pSessionContext, PVPWAIT* pActPVPWait);
	static void Proc_PVP_GM_RESERVE(CSessionContext* pSessionContext, PVPIN* pPVPInInfo, INT32 iMemberCnt, PVPWAIT* pActPVPWait, GLOBAL_STRING_ID ErrorID);

	static void RequestPVPIndun(UINT8 byPVPType, UINT32 uiPVPScale, STL_PVPWaitList* pPVPMemberList);
	//
	// PVP
	//
	///////////////////////////////////////////////////////////////////////////


	///////////////////////////////////////////////////////////////////////////
	//
	// Wedding
	//

	static void Proc_WEDDING_GM_REQUEST(CSessionContext* pSessionContext, char* pszActCharName, char* pszRcvCharName, INT32 iActCharID, UINT16 wActServerID, INSTANCE_ID ActPCIID, UINT8 ActGender);
	static void Proc_WEDDING_GM_REQUEST_RECV(CSessionContext* pSessionContext, UINT16 wActServerID, INSTANCE_ID ActPCIID, char* pszRcvCharName, GLOBAL_STRING_ID ErrorID);
	static void Proc_WEDDING_GM_RESPONSE(CSessionContext* pSessionContext, char* pszActCharName, char* pszRcvCharName, INT32 iRcvCharID, UINT16 wRcvServerID, INSTANCE_ID RcvPCIID, UINT8 iAccept);
	static void Proc_WEDDING_GM_RESPONSE_RECV(CSessionContext* pSessionContext, char* szRcvCharName, char* szActCharName, INT32 iActCharID, UINT16 wActServerID, INSTANCE_ID ActPCIID, GLOBAL_STRING_ID ErrorID, UINT64 iWeddingID = 0);
	static void Proc_WEDDING_GM_UPDATEMEMBER(CSessionContext* pSessionContext, INSTANCE_ID PCIID, CHARID PartCharID);
	static void Proc_WEDDING_GM_PARTING(CSessionContext* pSessionContext, CHARID ActCharID, CHARID PartCharID, TIMESTAMP_STRUCT partingTime);
	static void Proc_WEDDING_GM_PARTLOGIN(CSessionContext* pSessionContext, CHARID ActCharID, CHARID PartCharID);
	static void Proc_WEDDING_GM_UPDATE_LPM(CSessionContext* pSessionContext, CHARID ActCharID, CHARID PartCharID, UINT8 iLv, int iLPM);

	static void SendPacket_WEDDING_MG_REQUEST(CSessionContext* pSessionContext, INSTANCE_ID ActPCIID, char* pszRcvCharName, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_WEDDING_MG_REQUEST_RECV(CSessionContext* pSessionContext, UINT16 wActServerID, INSTANCE_ID ActPCIID, INSTANCE_ID RcvPCIID, char* pszActCharName, char* pszRcvCharName, UINT8 ActGender);
	static void SendPacket_WEDDING_MG_RESPONSE(CSessionContext* pSessionContext, UINT16 wActServerID, INSTANCE_ID ActPCIID, char* pszActCharName, UINT16 wRcvServerID, INSTANCE_ID RcvPCIID, CHARID RcvCharID, char* pszRcvCharName, UINT8 iAccept, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_WEDDING_MG_RESPONSE_RECV(CSessionContext* pSessionContext, UINT16 wActServerID, INSTANCE_ID ActPCIID, INSTANCE_ID RcvPCIID, char* pszActCharName, char* pszRcvCharName, CHARID iActCharID, GLOBAL_STRING_ID ErrorID, UINT64 iWeddingID);
	static void SendPacket_WEDDING_MG_UPDATEMEMBER(CSessionContext* pSessionContext, INSTANCE_ID PCIID, UINT16 wPartServerID);
	static void SendPacket_WEDDING_MG_PARTING(CSessionContext* pSessionContext, CHARID ActCharID, CHARID PartCharID, TIMESTAMP_STRUCT partingTime);
	static void SendPacket_WEDDING_MG_PARTLOGIN(CSessionContext* pSessionContext, CHARID ActCharID, CHARID PartCharID);
	static void SendPacket_WEDDING_MG_UPDATE_LPM(CSessionContext* pSessionContext, CHARID ActCharID, CHARID PartCharID, UINT8 iLv, int iLPM);

	//
	// Wedding
	//
	///////////////////////////////////////////////////////////////////////////

};
