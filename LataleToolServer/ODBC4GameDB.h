// ODBC4GameDB.h

#pragma once

#include "CODBCQuery.h"
#include "../LataleGameLogic/ItemStruct.h"

class CODBC4GameDB : public CODBCQuery
{
public:
	CODBC4GameDB(void);
	virtual ~CODBC4GameDB(void);

	bool GetData()
	{
		return Fetch();
	}

	bool GetUserIDByCharName(char* pszCharName, UINT32& rUserID);
	bool GetPCList(UINT32 uiUserID, GM_PC* pGM_PC);
	bool UPDATE_PC_PERMISSION(int iCharID, UINT8 byPermission);
	bool UPDATE_PC_CHARNAME(int iCharID, char* pszOldCharName, char* pszNewCharName);
#ifdef __ADD_CHARDELCOUNT
	bool GetStorage(UINT32 uiUserID, INT64& rStorageMoney, UINT8& rExpandSlot, UINT8& rCharDelCount);
#else
	bool GetStorage(UINT32 uiUserID, INT64& rStorageMoney, UINT8& rExpandSlot);
#endif
	bool GetExpandSlot(int iCharID, UINT8* pExpandSlot);
	bool GetItemList(UINT32 uiUserID, int iCharID, UINT8 byContainerType, GM_ITEM* pGM_Item);
	bool UPDATE_PC(int iCharID, GM_PC* pGM_PC);
	bool UPDATE_STORAGE_MONEY(UINT32 uiUserID, INT64 iStorageMoney);
	bool UPDATE_CHARDELCOUNT(UINT32 uiUserID, UINT8 byCharDelCount);
	bool UPDATE_STORAGE_EXPANDSLOT(UINT32 uiUserID, UINT8 byExpandSlot);
	bool UPDATE_EXPANDSLOT(int iCharID, UINT8 byContainerType, UINT8 byExpandSlot);
	bool UPDATE_ITEM(INT64 iItemNo, GM_ITEM* pGM_Item);
	bool CREATE_ITEM(GM_ITEM* pGM_Item);
	bool DELETE_ITEM(INT64 iItemNo);
	bool UPDATE_PC_DEL(int iCharID, int iWID, UINT8 byDel);
	bool GetSkillList(int iCharID, GM_SKILL* pGM_Skill);
	bool UPDATE_SKILL(GM_SKILL* pGM_Skill);
	bool CREATE_SKILL(GM_SKILL* pGM_Skill);
	bool DELETE_SKILL(GM_SKILL* pGM_Skill);
	bool GetQuestList(int iCharID, GM_QUEST* pGM_Quest);
	bool UPDATE_QUEST(GM_QUEST* pGM_Quest);
	bool CREATE_QUEST(GM_QUEST* pGM_Quest);
	bool DELETE_QUEST(GM_QUEST* pGM_Quest);
	bool GetMissionList(int iCharID, GM_MISSION* pGM_Mission);
	bool UPDATE_MISSION(GM_MISSION* pGM_Mission);
	bool CREATE_MISSION(GM_MISSION* pGM_Mission);
	bool DELETE_MISSION(GM_MISSION* pGM_Mission);
	bool GetMailList(int iCharID, GM_MAIL* pGM_Mail);
	bool DELETE_MAIL(GM_MAIL* pGM_Mail);
	bool UPDATE_MAIL(GM_MAIL* pGM_Mail);
	bool GetEffectList(int iCharID, GM_EFFECT* pGM_Effect);
	bool DELETE_EFFECT(GM_EFFECT* pGM_Effect);
	bool GetTitleList(int iCharID, GM_TITLE* pGM_Title);
	bool CREATE_TITLE(GM_TITLE* pGM_Title);
	bool DELETE_TITLE(GM_TITLE* pGM_Title);
	bool UPDATE_PC_TITLEID(int iCharID, int iTitleID);
	bool GetWayPointList(int iCharID, GM_WAYPOINT* pGM_WayPoint);
	bool UPDATE_WAYPOINT_SAVE(GM_WAYPOINT* pGM_WayPoint); //20071115 mijin 웨이포인트 저장기능 
	bool GetGuild(char* pszCharName, GM_GUILD* pGM_Guild);
	bool DELETE_GUILD(int iGNum);
	bool UPDATE_GUILD_GNAME(int iGNum, char* pszGName);
	bool UPDATE_GUILD_GSLOGAN(int iGNum, char* pszGSlogan);
	bool UPDATE_GUILD_CROPID(int iGNum, int iCropID);
	bool UPDATE_GUILD_REMAINTIME(int iGNum, int iRemainTime);
	bool UPDATE_GUILD_NOURISHTIME(int iGNum, int iNourishTime);
	bool UPDATE_GUILD_NOURISHSTARTTIME(int iGNum, TIMESTAMP_STRUCT stNourishStartTime);
	bool UPDATE_GUILD_HASTENSUMTIME(int iGNum, int iHastenSumTime);
	bool UPDATE_GUILD_INDUNEVENTID(int iGNum, int iIndunEventID);
	bool GetGuildMemberList(int iGNum, GM_GUILDMEMBER* pGM_GuildMember);
	bool DELETE_GUILDMEMBER(int iCharID);
	bool UPDATE_GUILDMEMBER_GRADE(int iCharID, UINT8 byGrade);

	// 20071113 mijin ability
	bool GetMixInfo(int iCharID, UINT32& rMixLv, UINT32& rMixExp);
	bool UPDATE_MIXINFO(int iCharID, int iMixLv, int iMixExp );

	bool GetPVPInfo(int iCharID, UINT32& iPVPLv, INT64& iPVPGlory, UINT32& iPVPPoint);
	bool UPDATE_PVPINFO(int iCharID, int iPVPLv, INT64 iPVPGlory, int iPVPPoint );

	//20071116 mijin event
	bool GetEventList(int iCharID, GM_EVENT* pGM_Event);
	bool UPDATE_EVENT_CHECK(GM_EVENT* pGM_Event);

	//mijin 길드 레벨 타입변경
	bool UPDATE_GUILD_GTYPE(int iGNum, int iNewGType);
};
