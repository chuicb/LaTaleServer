#pragma once

#include "GuildMemberManager.h"
#include "ServerMainThread.h"

class CGuild
{
private:
	DBGUILD				m_stDBGuild;
	CGuildMemberManager	m_objGuildMemberMgr;
	UINT8				m_byFullGrown;

public:
	CGuild(void);
	~CGuild(void);

public:
	void SetDBGuild(DBGUILD* pDBGuild);
	DBGUILD* GetDBGuild();
	CGuildMemberManager* GetGuildMemberMgr();
	STL_GuildMemberList* GetGuildMemberList() { return GetGuildMemberMgr()->GetGuildMemberList(); } // 외부에서 사용하도록 만듬.

	INT32 GetGNum() { return m_stDBGuild.iGNum; }
	void SetGNum(INT32 iGNum) { m_stDBGuild.iGNum = iGNum; }
	char* GetGName() { return m_stDBGuild.szGName; }
	void SetGName(char* pszGName) { strcpy(m_stDBGuild.szGName, pszGName); }
	INT8 GetGMark1() { return m_stDBGuild.arrGMark[0]; }
	void SetGMark1(INT8 byGMark1) { m_stDBGuild.arrGMark[0] = byGMark1; }
	INT8 GetGMark2() { return m_stDBGuild.arrGMark[1]; }
	void SetGMark2(INT8 byGMark2) { m_stDBGuild.arrGMark[1] = byGMark2; }
#ifdef __ADD_GUILD_MARK
	INT8 GetGMark3() { return m_stDBGuild.arrGMark[2]; }
	void SetGMark3(INT8 byGMark3) { m_stDBGuild.arrGMark[2] = byGMark3; }
#endif
	INT8 GetGType() { return m_stDBGuild.byGType; }
	void SetGType(INT8 byGType) { m_stDBGuild.byGType = byGType; }
	INT8 GetGRank() { return m_stDBGuild.byGRank; }
	void SetGRank(INT8 byGRank) { m_stDBGuild.byGRank = byGRank; }
	char* GetGSlogan() { return m_stDBGuild.szGSlogan; }
	void SetGSlogan(char* pszGSlogan) { strcpy(m_stDBGuild.szGSlogan, pszGSlogan); }
	UINT32 GetCropID() { return m_stDBGuild.uiCropID; }
	void SetCropID(UINT32 uiCropID) { m_stDBGuild.uiCropID = uiCropID; }
	UINT32 GetRemainTime() { return m_stDBGuild.uiRemainTime; }
	void SetRemainTime(UINT32 uiRemainTime) { m_stDBGuild.uiRemainTime = uiRemainTime; }
	UINT32 GetNourishTime() { return m_stDBGuild.uiNourishTime; }
	void SetNourishTime(UINT32 uiNourishTime) { m_stDBGuild.uiNourishTime = uiNourishTime; }
	UINT32 GetHastenSumTime() { return m_stDBGuild.uiHastenSumTime; }
	void SetHastenSumTime(UINT32 uiHastenSumTime) { m_stDBGuild.uiHastenSumTime = uiHastenSumTime; }

	// 서버용 정보들
	INT32 GetOriginRemainTime() { return m_stDBGuild.iOriginRemainTime; }
	void SetOriginRemainTime(INT32 iOriginRemainTime) { m_stDBGuild.iOriginRemainTime = iOriginRemainTime; }
	INT32 GetOriginNourishTime() { return m_stDBGuild.iOriginNourishTime; }
	void SetOriginNourishTime(INT32 iOriginNourishTime) { m_stDBGuild.iOriginNourishTime = iOriginNourishTime; }
	time_t GetMemLoadTime() { return m_stDBGuild.tmMemLoadTime; }
	void SetMemLoadTime(time_t tmMemLoadTime) { m_stDBGuild.tmMemLoadTime = tmMemLoadTime; }
	TIMESTAMP_STRUCT* GetDBLoadTime() { return &m_stDBGuild.stDBLoadTime; }
	void SetDBLoadTime(TIMESTAMP_STRUCT* pDBLoadTime) { if(!pDBLoadTime) return; memcpy(&m_stDBGuild.stDBLoadTime, pDBLoadTime, sizeof(TIMESTAMP_STRUCT)); }
	TIMESTAMP_STRUCT* GetNourishStartTime() { return &m_stDBGuild.stNourishStartTime; }
	void SetNourishStartTime(TIMESTAMP_STRUCT* pNourishStartTime) { if(!pNourishStartTime) return; memcpy(&m_stDBGuild.stNourishStartTime, pNourishStartTime, sizeof(TIMESTAMP_STRUCT)); }
	INT32 GetEventID() { return m_stDBGuild.iEventID; }
	void SetEventID(INT32 iEventID) { m_stDBGuild.iEventID = iEventID; }
	UINT8 GetIndunFinish() { return m_stDBGuild.byIndunFinish; }
	void SetIndunFinish(UINT8 byIndunFinish) { m_stDBGuild.byIndunFinish = byIndunFinish; }
	UINT8 GetFullGrown() { return m_byFullGrown; }
	void SetFullGrown(UINT8 byFullGrown) { m_byFullGrown = byFullGrown; }

	void GetGuildBroadCast(GUILD_BROADCAST* pGuildBroadCast);
	void GetGuildCommon(GUILD_COMMON* pGuildCommon);
	void CalcRemainTime();
	void Plant(UINT32 uiCropID, INT32 iRemainTime);
	void Grub();
	INT32 GetTotalPoint();

	void Process(CServerMainThread* pServerMainThread);
	void GrowthCrop(CServerMainThread* pServerMainThread);

};
