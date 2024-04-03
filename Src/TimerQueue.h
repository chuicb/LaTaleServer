// TimerQueue.h

/*
	Timer 종류

		일회성 타이머 (지원)
		반복형 타이머 
			무한 반복형 : 일정 주기로 무한 반복(지원)
			유한 반복형 : timeout형(지원), 횟수보장형(지원)
*/

#pragma once

#include <map>
#include <queue>

#define MAX_DEFAULE_TIMERQUEUE_ENTRY	100

using namespace std;

class CLockObject;

//namespace latale
//{
	// 반복형이면서 returnValue == false이면, 해당 타이머는 강제 소멸 처리됨
	typedef bool (*TIMER_CALLBACK)(LPVOID pData,UINT64 uiTimerID,LPVOID pExtraData);

	typedef struct _TIMER_ENTRY
	{
		UINT64	uiTimerID;					// timer id
		UINT64	guidOwnerID;				// InstanceID of Owner
		UINT32	charID;						// CharID of Owner

		LPVOID	lpData;						// User Data
		TIMER_CALLBACK lpCallbackProc;		// Callback Function

#ifdef __USE_UINT64_TIMER
		UINT64	dwCreateTime;				// 실행 요청 시각
#else
		DWORD	dwCreateTime;				// 실행 요청 시각
#endif
		DWORD	dwElapseTime;				// time-out 
		DWORD	dwPeriodicTime;				// 주기적으로 반복되는 타이머의 반복 시간

		int		iTotalLifeDuration;			// 해당 타이머의 총 생존(유효) 시간. 이 시간이후로 소멸됨

		int		iTotalCount;				// 특정 횟수 실행형 타이머 (예, 10번만 실행하라!)

	}TIMER_ENTRY,*PTIMER_ENTRY;

class CTimerQueue
{
public:
	CTimerQueue(void);
	~CTimerQueue(void);

	bool Init(int nDefaultQueueSize = MAX_DEFAULE_TIMERQUEUE_ENTRY);

	// 최초 lpCallback 호출은 dwElapseTime 후.
	// 그후 dwPeriodicTime != 0 이면, 주기적으로 dwPeriodicTime시간 후에 lpCallback가 호출됨.
	// 최대 iTotalLifeDuration 동안 살아 있고, 최대 iTotalCount 만큼만 실행되고 사라짐
	bool SetTimer(UINT64 uiTimerID,UINT64 owerID,UINT32 charID,DWORD dwElapseTime,LPVOID lpData,TIMER_CALLBACK lpCallback,DWORD dwPeriodicTime = 0L,int iTotalLifeDuration = INT_MAX,int iTotalCount = INT_MAX);
	
	// TIMER_CALLBACK 함수내에서 KillTimer사용 금지
	bool KillTimer(UINT64 uiTimerID);
	void KillTimerByCharID(UINT32 charID);		// 해당  charID 소유의 모든 timer kill
	void KillTimerByGUID(UINT64 uiGUID);		// 해당  GUID 소유의 모든 timer kill

	void Process();

#ifdef __USE_UINT64_TIMER
	UINT64 TimerGetTickCount();
	UINT64 curTimerTick;
	DWORD preTick;
#else
	DWORD TimerGetTickCount();
#endif

private:
	CLockObject m_LockObject;
	bool m_bProcessing;

	typedef queue<PTIMER_ENTRY>	queueDirtyList;
	queueDirtyList m_queueDirtyList;

#ifdef __USE_UINT64_TIMER
	typedef multimap<UINT64,PTIMER_ENTRY> mmapActiveTimerList;
#else
	typedef multimap<DWORD,PTIMER_ENTRY> mmapActiveTimerList;
#endif
	mmapActiveTimerList m_mmapActiveTimerList;
	mmapActiveTimerList::iterator m_pos;

	static CTimerQueue* m_pInstance;

	CTimerQueue(const CTimerQueue&);					// 복사본 생성 방지
	CTimerQueue& operator=(const CTimerQueue&);			// 대입에 의한 생성 방지

public:
	static CTimerQueue* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CTimerQueue;
		}
		return m_pInstance;
	}

};


//}

#define GetTimerQueue() (CTimerQueue::GetInstance())


/*
usage:

	* 주의 사항 : 
		1. TIMER_CALLBACK 함수내에서 KillTimer사용 금지
		2. TIMER_CALLBACK 함수내에서는 최대한 빨리 리턴하도록 한다. 오랜 시간이 걸리는 작업은 금물.


	int iDefaultTimerCount = 5000;
	GetTimerQueue()->Init(iDefaultTimerCount);

	//...


	GetTimerQueue()->SetTimer(...,CPCMain::OnTimer);



	//....

	bool CPCMain::OnTimer(LPVOID lpData,UINT64 uiTimerID,LPVOID lpExtraData)
	{
		CPC* pPC = (CPC*)lpData;
		if(pPC)
		{
			pPC->OnTimer(uiTimerID,lpExtraData);
		}

		//...
	}



EX 2)

	bool g_OnTimer(LPVOID lpData,UINT64 uiTimerID,LPVOID lpExtraData)
	{
		PTIMER_ENTRY pTimer = (PTIMER_ENTRY)lpExtraData;
		if(pTimer)
		{
			static int iCount = 0;

			DebugPrint("timerID=[%I64d] [%d]+[%d]=[%d][%d] nCallCount=[%d] \n",uiTimerID,pTimer->dwCreateTime,pTimer->dwElapseTime
				,GetTickCount(),GetTickCount()-pTimer->dwCreateTime,++iCount);
		}

		return true;
	}


	//...

	GetTimerQueue()->SetTimer(1,1,1,1000,NULL,(TIMER_CALLBACK)g_OnTimer,200,5000,20);


*/