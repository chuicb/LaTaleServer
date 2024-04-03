#pragma once


#include <hash_map>

#include "ItemStruct.h"
#include "CommandManager.h"

class CEventMissionInfo
{
private:
public:

	CEventMissionInfo();
	~CEventMissionInfo();

	bool IsValid();
	void Init();
public:

	int				m_iMissionID;
	int				m_iMissionType;  // CP_EVENT_MISSION.LDT::_MissionType (1:퀘스트 2:아이템 3:효과)
	int				m_iItemCount;
	ITEM			m_arrItem[MAX_EVENT_MISSION_ITEM];	//
	int				m_iEffectCount;
	int				m_arrEffectID[MAX_EVENT_MISSION_EFFECT];
	int				m_iQuestID;
	
	int				m_iReqCount;
	REQUIRE_CMD		m_ReqCmd[MAX_EVENT_MISSION_REQUIRES];	//_Require1_Type~_Requie2_Value2
	int				m_iMissionFlag;		// CP_EVENT_MISSION.LDT::_Save
};

class CEventMissionInfoManager
{

public:
	CEventMissionInfoManager();
	~CEventMissionInfoManager();

public:	
	void Clear();
	bool Init();
	CEventMissionInfo* GetInfo(int iMissionID);
	bool SetData(CEventMissionInfo *pMissionInfo);
	bool LoadEventMission(TCHAR* pszDescriptor);

	// 조합테이블
	typedef hash_map<int, CEventMissionInfo* > EVENT_MISSION_LIST;
	EVENT_MISSION_LIST	m_EventMissionInfoList;

	// 조합 경험치 테이블
private:
	static CEventMissionInfoManager* m_pInstance;

	CEventMissionInfoManager(const CEventMissionInfoManager&);					// 복사본 생성 방지
	CEventMissionInfoManager& operator=(const CEventMissionInfoManager&);			// 대입에 의한 생성 방지

public:
	static CEventMissionInfoManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CEventMissionInfoManager;
		}
		return m_pInstance;
	}
};
#define GetEventMissionManager()	(CEventMissionInfoManager::GetInstance())