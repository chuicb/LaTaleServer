// DBJobQueueEx.h

#pragma once

#include <map>
#include <queue>

#define MAX_DEFAULE_DBJOBQUEUE_ENTRY	100

using namespace std;

class CLockObject;
class CPCmain;

//class CODBC4UserDB;
//class CODBC4GameDB;
class CDBJobMsg;

//namespace latale
//{
class CDBJobQueueEx
{
public:

	enum DBJOB_TYPE{						
		DBJOB_TYPE_NULL,

		MAX_DBJOB_TYPE
	};

	CDBJobQueueEx(void);
	~CDBJobQueueEx(void);

	bool Init(int nDefaultQueueSize = MAX_DEFAULE_DBJOBQUEUE_ENTRY);
	void Process();

	void ProcessAll();					

	CDBJobMsg* AllocDBJobMsg();
	void Free(CDBJobMsg* pMsg);

	bool AddDBJob(CDBJobMsg* pMsg);

	//// CPCMain::OnDBJobProc()에서 사용됨
	////{
	//	CODBC4UserDB* GetUserDB(){ return m_pUserDB; }
	//	CODBC4GameDB* GetGameDB(){ return m_pGameDB; }

	//	void SetUserDB(CODBC4UserDB* pUserDB){m_pUserDB = pUserDB;}
	//	void SetGameDB(CODBC4GameDB* pGameDB){m_pGameDB = pGameDB;}
	////}

private:

	//CODBC4UserDB* m_pUserDB;
	//CODBC4GameDB* m_pGameDB;

private:
	CLockObject m_LockObject;

	UINT32	m_uiMsgID;

	typedef queue<CDBJobMsg*>	qDirtyList_Msg;
	qDirtyList_Msg m_qDirtyList_Msg;

	typedef queue<CDBJobMsg*>	qDBJobList;
	qDBJobList m_qDBJobList;

	static CDBJobQueueEx* m_pInstance;

	CDBJobQueueEx(const CDBJobQueueEx&);					// 복사본 생성 방지
	CDBJobQueueEx& operator=(const CDBJobQueueEx&);			// 대입에 의한 생성 방지

public:
	static CDBJobQueueEx* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CDBJobQueueEx;
		}
		return m_pInstance;
	}

};


//}

#define GetDBJobQueueEx() (CDBJobQueueEx::GetInstance())
