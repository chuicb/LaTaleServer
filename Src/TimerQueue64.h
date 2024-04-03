// TimerQueue64.h

/*

	기능
		- 최소 단위 : 초,분,시,일 단위로 체크 주기를 설정할 수 있다.
		- 매 틱마다 체크되지 않고 일정 주기로 process가 호출된다.
		- 속도 최적화 시도

	Timer 종류 

		일회성 타이머 (지원)
		반복형 타이머
			무한 반복형 : 일정 주기로 무한 반복(지원)
			유한 반복형 : timeout형(미지원), 횟수보장형(미지원)
*/

#pragma once

#include <map>
#include <queue>

using namespace std;

class CLockObject;

class CTimerQueue64
{
public:

	#define MAX_DEFAULE_TIMERQUEUE_ENTRY	100

	// 반복형이면서 returnValue == false이면, 해당 타이머는 강제 소멸 처리됨
	typedef bool (*TIMER_CALLBACK_64)(LPVOID pData,UINT64 uiTimerID,LPVOID pExtraData);

	typedef struct _TIMER_ENTRY_64
	{
		UINT64	uiTimerID;					// timer id
		UINT64	uiOwnerID;					// InstanceID of Owner
		UINT32	uiCharID;					// CharID of Owner
		int		eTimerType;

		LPVOID	lpData;						// User Data
		TIMER_CALLBACK_64 lpfnCallback;		// Callback Function


		__time64_t tmCreateTime;			// 시작 시각
		__time64_t tmExpireTime;			// 종료 시각
		__time64_t tmPeriodicTime;			// 반복 주기
		__time64_t tmDurationTime;			// 바로 다음 주기

	}TIMER_ENTRY_64,*PTIMER_ENTRY_64;

	// <tmExpireTime,pTimer>
	typedef multimap<__time64_t,PTIMER_ENTRY_64> mmapActiveTimerList;	

	// 체크 단위 : 초,분,시,일
	enum {
		TIMER_TYPE_NONE
		,TIMER_TYPE_SEC_1			// 1 초
		,TIMER_TYPE_SEC_5
		,TIMER_TYPE_SEC_10
		,TIMER_TYPE_SEC_30
		,TIMER_TYPE_MINUTE_1		// 1분
		,TIMER_TYPE_MINUTE_5
		,TIMER_TYPE_MINUTE_10
		,TIMER_TYPE_MINUTE_30
		,TIMER_TYPE_HOUR			// 1시간
		,TIMER_TYPE_DAY				// 하루
		,MAX_TIMER_TYPE
	};

	typedef struct _TIMER_QUEUE
	{
		int eTimerType;
		__time64_t tmCheckTime_Sec;
		__time64_t tmLastCheckTime;		// previous check time

		mmapActiveTimerList mmapActiveTimerList;

	}TIMER_QUEUE;

	CTimerQueue64(void);
	~CTimerQueue64(void);

	bool Init(int nDefaultQueueSize = MAX_DEFAULE_TIMERQUEUE_ENTRY);

	bool SetTimer(UINT64 uiTimerID,UINT64 uiOwnerID,UINT32 uiCharID,TIMER_CALLBACK_64 lpfnCallback,LPVOID lpData,__time64_t tmDuration,__time64_t tmPeriodic = 0);

	// TIMER_CALLBACK 함수내에서 KillTimer사용 금지
	int KillTimer(UINT64 uiTimerID);
	int KillTimer(UINT32 uiCharID);
	int KillTimerByOwnerID(UINT64 uiOwnerID);

	void Process_All();

private:

	__time64_t CalcCheckTime(int eTimerType);
	int DecideTimerType(__time64_t tmDuration);

	void Process(int iTimerQueue);

	CLockObject m_LockObject;
	bool m_bProcessing;

	typedef queue<PTIMER_ENTRY_64>	queueDirtyList;
	queueDirtyList m_queueDirtyList;

	TIMER_QUEUE m_tqActiveTimerList[MAX_TIMER_TYPE];

	CTimerQueue64(const CTimerQueue64&);					// 복사본 생성 방지
	CTimerQueue64& operator=(const CTimerQueue64&);			// 대입에 의한 생성 방지

	static CTimerQueue64* m_pInstance;

public:
	static CTimerQueue64* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CTimerQueue64;
		}
		return m_pInstance;
	}
};

#define GetTimerQueue64() (CTimerQueue64::GetInstance())

/*
 *	
Usage:


	#include "LockObject.h"
	#include "TimerQueue64.h"


	bool g_Timer_1(LPVOID pData,UINT64 uiTimerID,LPVOID pExtraData)
	{
		static DWORD dwTime[3] = {0,};

		DebugPrint("g_Timer_1(%I64d) : %d\n",uiTimerID,GetTickCount() - dwTime[uiTimerID-1]);

		dwTime[uiTimerID-1] = GetTickCount();

		return true;
	}

	int _tmain(int argc, _TCHAR* argv[])
	{
		DebugInit();

		CTimerQueue64 tq;

		tq.Init();

		UINT64 uiTimerID = 0;
		tq.SetTimer(++uiTimerID,0,0,g_Timer_1,NULL,1,0);
		tq.SetTimer(++uiTimerID,0,0,g_Timer_1,NULL,7,7);
		tq.SetTimer(++uiTimerID,0,0,g_Timer_1,NULL,10,0);
		tq.SetTimer(++uiTimerID,0,0,g_Timer_1,NULL,30,0);

		while (1) 
		{
			tq.Process_All();

			Sleep(100);
		}

	}
 */