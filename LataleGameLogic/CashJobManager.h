#pragma once

#include "CashJobMsg.h"

#include <hash_map>
#include <queue>
// 캐쉬샵관련 행위들을 OSP 갔다가 돌아올때까지 관리.
// PC에 Object로 두지 않고 Global로 두는 이유는 해당 PC가 나가서 CPC Object 가 이미 소멸 되기 때문에 해당 로그를 남겨야 하므로 글로벌로 관리한다.

#define MAX_DEFAULE_CASHJOB_QUEUE_ENTRY	100


class CCashJobManager
{
public:
	CCashJobManager();
	~CCashJobManager();

	bool Init(int nDefaultQueueSize = MAX_DEFAULE_CASHJOB_QUEUE_ENTRY);

	CCashJobMsg* AllocCashJobMsg();
	void Free(CCashJobMsg* pMsg);
	bool AddCashJob(CCashJobMsg* pMsg);
	bool PopCashJob(unsigned int iSeqID, CCashJobMsg *pResultMsg);
	void FreeCashJobByCharID(CHARID CharID);

private:
	CLockObject m_LockObject;

	typedef queue<CCashJobMsg*>	qDirtyList_Msg;
	qDirtyList_Msg m_qDirtyList_Msg;

	typedef hash_map<UINT32, CCashJobMsg*>	hmCashJobList;
	hmCashJobList m_hmCashJobList;

public:
	static CCashJobManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CCashJobManager;
		}
		return m_pInstance;
	}

private:
	static CCashJobManager* m_pInstance;

	CCashJobManager(const CCashJobManager&);					// 복사본 생성 방지
	CCashJobManager& operator=(const CCashJobManager&);		// 대입에 의한 생성 방지

};

#define GetCashJobManager()	(CCashJobManager::GetInstance())