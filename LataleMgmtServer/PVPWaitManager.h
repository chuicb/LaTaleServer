///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.16 dhpark
// Note		: PVP대기자 관리자
///////////////////////////////////////////////////////////////////////////////
#pragma once
#pragma warning(disable:4996)

#include <map>
#include <list>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef map<INT32, PVPREGIST>				STL_PVPRegistList;
typedef map<INT32, PVPREGIST>::iterator		STL_PVPRegistList_i;
typedef map<INT32, PVPREGIST>::value_type	STL_PVPRegistList_vt;
typedef pair<STL_PVPRegistList_i, bool>		STL_PVPRegistList_pr;

typedef list<PVPWAIT>				STL_PVPWaitList;
typedef list<PVPWAIT>::iterator		STL_PVPWaitList_i;

class CPVPWaitManager
{
private:
	STL_PVPRegistList m_stlPVPRegistList;
	STL_PVPWaitList	m_stlPVPWait_FTIME_2_List;
	STL_PVPWaitList	m_stlPVPWait_FTIME_4_List;
	STL_PVPWaitList	m_stlPVPWait_FTIME_6_List;
	STL_PVPWaitList	m_stlPVPWait_FTIME_8_List;
	time_t m_tmMatch_LastTime_FTIME_2;
	time_t m_tmMatch_LastTime_FTIME_4;
	time_t m_tmMatch_LastTime_FTIME_6;
	time_t m_tmMatch_LastTime_FTIME_8;

public:
	CPVPWaitManager(void);
	virtual ~CPVPWaitManager(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT8 byPVPType, UINT32 uiPVPScale, PVPWAIT* pPVPWait);
	bool AddAll(UINT8 byPVPType, UINT32 uiPVPScale, PVPWAIT* pPVPWait);
	bool Delete(UINT8 byPVPType, UINT32 uiPVPScale, INT32 iCharID);
	bool DeleteAll(UINT8 byPVPType, UINT32 uiPVPScale, INT32 iCharID);
	bool DeleteAll(INT32 iCharID);
	bool Find(UINT8 byPVPType, UINT32 uiPVPScale, INT32 iCharID);
	bool FindAll(UINT8 byPVPType, UINT32 uiPVPScale, INT32 iCharID);
	STL_PVPWaitList* GetPVPWait_FTIME_2_List() { return &m_stlPVPWait_FTIME_2_List; } // 외부에서 사용하도록 만듬.
	STL_PVPWaitList* GetPVPWait_FTIME_4_List() { return &m_stlPVPWait_FTIME_4_List; } // 외부에서 사용하도록 만듬.
	STL_PVPWaitList* GetPVPWait_FTIME_6_List() { return &m_stlPVPWait_FTIME_6_List; } // 외부에서 사용하도록 만듬.
	STL_PVPWaitList* GetPVPWait_FTIME_8_List() { return &m_stlPVPWait_FTIME_8_List; } // 외부에서 사용하도록 만듬.
	void DisconnectServer(UINT16 wServerID);
	void Process();
	bool PVPMatch(INT32 iMemberCnt, STL_PVPWaitList* pPVPWaitList, STL_PVPWaitList* pPVPMemberList);
	bool AddRegist(INT32 iUserID, PVPREGIST stPVPRegist);
	bool DeleteRegist(INT32 iUserID);
	bool FindRegist(INT32 iUserID);

	void SetMatch_LastTime_FTIME_2(time_t tmLastTime) { m_tmMatch_LastTime_FTIME_2 = tmLastTime; }
	void SetMatch_LastTime_FTIME_4(time_t tmLastTime) { m_tmMatch_LastTime_FTIME_4 = tmLastTime; }
	void SetMatch_LastTime_FTIME_6(time_t tmLastTime) { m_tmMatch_LastTime_FTIME_6 = tmLastTime; }
	void SetMatch_LastTime_FTIME_8(time_t tmLastTime) { m_tmMatch_LastTime_FTIME_8 = tmLastTime; }
	time_t GetMatch_LastTime_FTIME_2() { return m_tmMatch_LastTime_FTIME_2; }
	time_t GetMatch_LastTime_FTIME_4() { return m_tmMatch_LastTime_FTIME_4; }
	time_t GetMatch_LastTime_FTIME_6() { return m_tmMatch_LastTime_FTIME_6; }
	time_t GetMatch_LastTime_FTIME_8() { return m_tmMatch_LastTime_FTIME_8; }

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CPVPWaitManager*	m_pInstance;

public:
	static CPVPWaitManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CPVPWaitManager;
		}
		return m_pInstance;
	}
};

#define GetPVPWaitMgr()	(CPVPWaitManager::GetInstance())