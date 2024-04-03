// TimerQueue64.cpp

#include "StdAfx.h"

#include <assert.h>

#include "LockObject.h"
#include "GuardLock.h"

#include "TimerQueue64.h"

#include "DebugPrint.h"
#include "Timer.h"

#define MINUTE	(60)
#define HOUR	(60*60)

const int g_iCheckTimes[CTimerQueue64::MAX_TIMER_TYPE] = 
{
	0,
	1,
	5,
	10,
	30,
	1*MINUTE,
	5*MINUTE,
	10*MINUTE,
	30*MINUTE,
	1*HOUR,
	24*HOUR,
};

CTimerQueue64* CTimerQueue64::m_pInstance = NULL;

CTimerQueue64::CTimerQueue64(void) : m_bProcessing(false)
{
}

CTimerQueue64::~CTimerQueue64(void)
{
	PTIMER_ENTRY_64 pTimer = NULL;
	if(!m_queueDirtyList.empty())
	{
		pTimer = m_queueDirtyList.front();

		while(!m_queueDirtyList.empty())
		{
			SAFE_DELETE(pTimer);
			m_queueDirtyList.pop();
			pTimer = m_queueDirtyList.front();
		}
	}

	mmapActiveTimerList::iterator pos;

	for(int i=0;i<MAX_TIMER_TYPE;++i)
	{
		pos = m_tqActiveTimerList[i].mmapActiveTimerList.begin();
		while(pos!=m_tqActiveTimerList[i].mmapActiveTimerList.end())
		{
			pTimer = (*pos).second;
			SAFE_DELETE(pTimer);
			++pos;
		}
		m_tqActiveTimerList[i].mmapActiveTimerList.clear();
	}
}

bool CTimerQueue64::Init(int nDefaultQueueSize)
{
	CGuardLock lock(&m_LockObject);
	PTIMER_ENTRY_64 pTimer = NULL;
	for(int i=0;i<nDefaultQueueSize;++i)
	{
		pTimer = new TIMER_ENTRY_64;
		m_queueDirtyList.push(pTimer);
	}

	assert(nDefaultQueueSize == (int)m_queueDirtyList.size());

	for(int i=0;i<MAX_TIMER_TYPE;++i)
	{
		m_tqActiveTimerList[i].eTimerType = i;
		m_tqActiveTimerList[i].tmCheckTime_Sec = CalcCheckTime(i);

		_time64(&m_tqActiveTimerList[i].tmLastCheckTime);
	}

	return true;
}

bool CTimerQueue64::SetTimer(UINT64 uiTimerID,UINT64 uiOwnerID,UINT32 uiCharID,TIMER_CALLBACK_64 lpfnCallback,LPVOID lpData,__time64_t tmDuration,__time64_t tmPeriodic)
{
	CGuardLock lock(&m_LockObject);

	PTIMER_ENTRY_64 pTimer = NULL;

	if(tmDuration < 1)
		return false;

	if(m_queueDirtyList.size() > 0)
	{
		pTimer = m_queueDirtyList.front();
		m_queueDirtyList.pop();

		if(!pTimer)
		{
			assert(false && "CTimerQueue64::SetTimer() : FAILED");
			return false;
		}
	}
	else
	{
		pTimer = new TIMER_ENTRY_64;
		if(!pTimer)
		{
			assert(false && "CTimerQueue64::SetTimer() : pTIMER == NULL");
			return false;
		}
	}

	if(pTimer)
	{
		memset(pTimer,0,sizeof(TIMER_ENTRY_64));

		pTimer->uiTimerID = uiTimerID;
		pTimer->uiOwnerID = uiOwnerID;
		pTimer->uiCharID = uiCharID;

		pTimer->lpData = lpData;
		pTimer->lpfnCallback= lpfnCallback;

		_time64(&pTimer->tmCreateTime);
		pTimer->tmExpireTime = pTimer->tmCreateTime + tmDuration;

		pTimer->tmDurationTime = tmDuration;
		pTimer->tmPeriodicTime = tmPeriodic;

		pTimer->eTimerType = DecideTimerType(tmDuration);

		m_tqActiveTimerList[pTimer->eTimerType].mmapActiveTimerList.insert(mmapActiveTimerList::value_type(pTimer->tmExpireTime,pTimer));
	}

	return true;
}

int CTimerQueue64::DecideTimerType(__time64_t tmDuration)
{
#define DECIDE_TIMER_TYPE_IF(TIMERTYPE,DURATION)  if(g_iCheckTimes[TIMERTYPE] <= DURATION){return TIMERTYPE;}
#define DECIDE_TIMER_TYPE_ELSEIF(TIMERTYPE,DURATION)  else if(g_iCheckTimes[TIMERTYPE] <= DURATION){return TIMERTYPE;}

	DECIDE_TIMER_TYPE_IF(TIMER_TYPE_DAY,tmDuration)
	DECIDE_TIMER_TYPE_ELSEIF(TIMER_TYPE_HOUR,tmDuration)
	DECIDE_TIMER_TYPE_ELSEIF(TIMER_TYPE_MINUTE_30,tmDuration)
	DECIDE_TIMER_TYPE_ELSEIF(TIMER_TYPE_MINUTE_10,tmDuration)
	DECIDE_TIMER_TYPE_ELSEIF(TIMER_TYPE_MINUTE_5,tmDuration)
	DECIDE_TIMER_TYPE_ELSEIF(TIMER_TYPE_MINUTE_1,tmDuration)
	DECIDE_TIMER_TYPE_ELSEIF(TIMER_TYPE_SEC_30,tmDuration)
	DECIDE_TIMER_TYPE_ELSEIF(TIMER_TYPE_SEC_10,tmDuration)
	DECIDE_TIMER_TYPE_ELSEIF(TIMER_TYPE_SEC_5,tmDuration)
	DECIDE_TIMER_TYPE_ELSEIF(TIMER_TYPE_SEC_1,tmDuration)
	
	return TIMER_TYPE_NONE;
}

__time64_t CTimerQueue64::CalcCheckTime(int eTimerType)
{
	if(eTimerType > TIMER_TYPE_NONE && eTimerType < MAX_TIMER_TYPE)
		return g_iCheckTimes[eTimerType];
	return 0;
}

void CTimerQueue64::Process_All()
{
	static DWORD dwCheckPeriod = g_iCheckTimes[1] * 1000;				// 최하위 체크 단위(기본 1초)마다 검사를 하도록 강제한다
	static DWORD dwLastTime = GetTickCount();

	DWORD dwCurTime = GetTickCount();

	if(dwCurTime - dwLastTime < dwCheckPeriod)	
		return;

	dwLastTime = dwCurTime;

	CGuardLock guardLock(&m_LockObject);

	m_bProcessing = true;

	for(int i=TIMER_TYPE_SEC_1;i<MAX_TIMER_TYPE;++i)
	{
		if(!m_tqActiveTimerList[i].mmapActiveTimerList.empty())
			Process(i);
	}
	m_bProcessing = false;
}

void CTimerQueue64::Process(int eTimerType)
{
	assert(eTimerType != TIMER_TYPE_NONE);

	__time64_t tmCurTime;
	_time64(&tmCurTime);

	// 일정 주기(m_tmCheckTime_Sec)로 체크하도록 제한
	if(tmCurTime - m_tqActiveTimerList[eTimerType].tmLastCheckTime < m_tqActiveTimerList[eTimerType].tmCheckTime_Sec)
	{
		return;
	}

#if 0	//def _DEBUG
	struct tm* pTM = _localtime64(&tmCurTime);

	DebugPrint("CTimerQueue64::Process(%02d) CheckTime=[%I64d] LastCheckTime=[%I64d] %s"
		,eTimerType
		,m_tqActiveTimerList[eTimerType].tmCheckTime_Sec
		,tmCurTime-m_tqActiveTimerList[eTimerType].tmLastCheckTime
		,_ctime64(&tmCurTime));
#endif

	m_tqActiveTimerList[eTimerType].tmLastCheckTime = tmCurTime;

	bool bProcessed = false;
	int nPeriodicTimerLoopCount = 0;

	PTIMER_ENTRY_64 pTimer = NULL;

	mmapActiveTimerList::iterator pos = m_tqActiveTimerList[eTimerType].mmapActiveTimerList.begin();
	while(pos != m_tqActiveTimerList[eTimerType].mmapActiveTimerList.end())
	{
		if(nPeriodicTimerLoopCount > 1000)			// 동시에 처리될 PeriodicTimer 갯수 제한
		{
			assert(false && "nPeriodicTimerLoopCount > 1000");
			break;
		}

		pTimer = (*pos).second;
        if(pTimer && (tmCurTime >= pTimer->tmExpireTime))
		{
			if(pTimer->lpfnCallback)
			{
				bProcessed = pTimer->lpfnCallback(pTimer->lpData,pTimer->uiTimerID,pTimer);
			
				// one-time timer
				if(pTimer->tmPeriodicTime == 0)
				{
					pos = m_tqActiveTimerList[eTimerType].mmapActiveTimerList.erase(pos);
					m_queueDirtyList.push(pTimer);
					continue;
				}
				else
				{
					// 주기(반복)형 타이머 : dwPeriodicTime > 0
					//
					//			. 무한 반복형 : 지원
					//			. 유한 반복형 : (timeout형)	: 미지원
					//						  : (count형)	: 미지원
					//

					++nPeriodicTimerLoopCount;
					pos = m_tqActiveTimerList[eTimerType].mmapActiveTimerList.erase(pos);

					// 반복형이 정상적으로 처리된 경우에만 재등록한다.
					if(bProcessed)
					{
						pTimer->tmExpireTime = pTimer->tmPeriodicTime + tmCurTime;
						pTimer->tmCreateTime = tmCurTime;

						pTimer->tmDurationTime = pTimer->tmPeriodicTime;

						m_tqActiveTimerList[eTimerType].mmapActiveTimerList.insert(mmapActiveTimerList::value_type(pTimer->tmExpireTime,pTimer));
					}

					pos = m_tqActiveTimerList[eTimerType].mmapActiveTimerList.begin();
					continue;
				}
			}
			else
			{
				pos = m_tqActiveTimerList[eTimerType].mmapActiveTimerList.erase(pos);
				m_queueDirtyList.push(pTimer);
			}
		}
		else
		{
#if 0
			break;
#else
			if(eTimerType == TIMER_TYPE_SEC_1)
			{
				break;
			}
			else
			{
				// timer type 보정 --> 보다 정확한 timing 설정
				__time64_t tmDiff = pTimer->tmExpireTime - tmCurTime;
				
				if(tmDiff < pTimer->tmDurationTime)		// 1주기 내, 고로 보다 하위단으로 이동 시킴
				{
					int eNewTT = DecideTimerType(tmDiff);

					if(eNewTT < eTimerType)
					{
						pos = m_tqActiveTimerList[eTimerType].mmapActiveTimerList.erase(pos);

						m_tqActiveTimerList[eNewTT].mmapActiveTimerList.insert(mmapActiveTimerList::value_type(pTimer->tmExpireTime,pTimer));

						continue;
					}
					else
					{
						break;
					}
				}
				else									// 1 주기(pTimer->tmDurationTime) 이상 남음		
				{
					break;
				}
			}

			++pos;
#endif
		}
	}
}

// TIMER_CALLBACK 함수내에서 KillTimer사용 금지
int CTimerQueue64::KillTimer(UINT64 uiTimerID)
{
	if(m_bProcessing)		// 현재 Process() 호출중인 경우, callback 함수내에서 KillTimer 호출된 경우, iterator의 invalid position오류 방지책
	{
		assert(!m_bProcessing);
		return 0;
	}

	CGuardLock guardLock(&m_LockObject);
	int nDeleted = 0;

	PTIMER_ENTRY_64 pTimer = NULL;
	mmapActiveTimerList::iterator pos;

	for(int i=0;i<MAX_TIMER_TYPE;++i)
	{
		pos = m_tqActiveTimerList[i].mmapActiveTimerList.begin();
		while(pos != m_tqActiveTimerList[i].mmapActiveTimerList.end())
		{
			pTimer = (*pos).second;
			if(pTimer && pTimer->uiTimerID == uiTimerID)
			{
				++nDeleted;
				pos = m_tqActiveTimerList[i].mmapActiveTimerList.erase(pos);
				m_queueDirtyList.push(pTimer);
				continue;
			}
			++pos;
		}
	}
	return nDeleted;
}

// 해당  charID 소유의 모든 timer kill
int CTimerQueue64::KillTimer(UINT32 uiCharID)
{
	if(m_bProcessing)		// 현재 Process() 호출중인 경우, callback 함수내에서 KillTimer 호출된 경우, iterator의 invalid position오류 방지책
	{
		assert(!m_bProcessing);
		return 0;
	}

	CGuardLock guardLock(&m_LockObject);
	int nDeleted = 0;

	PTIMER_ENTRY_64 pTimer = NULL;
	mmapActiveTimerList::iterator pos;

	for(int i=0;i<MAX_TIMER_TYPE;++i)
	{
		pos = m_tqActiveTimerList[i].mmapActiveTimerList.begin();
		while(pos != m_tqActiveTimerList[i].mmapActiveTimerList.end())
		{
			pTimer = (*pos).second;
			if(pTimer && pTimer->uiCharID == uiCharID)
			{
				++nDeleted;
				pos = m_tqActiveTimerList[i].mmapActiveTimerList.erase(pos);
				m_queueDirtyList.push(pTimer);
				continue;
			}
			++pos;
		}
	}
	return nDeleted;
}

// 해당  uiGUID 소유의 모든 timer kill
int CTimerQueue64::KillTimerByOwnerID(UINT64 uiOwnerID)
{
	if(m_bProcessing)		// 현재 Process() 호출중인 경우, callback 함수내에서 KillTimer 호출된 경우, iterator의 invalid position오류 방지책
	{
		assert(!m_bProcessing);
		return 0;
	}

	CGuardLock guardLock(&m_LockObject);
	int nDeleted = 0;

	PTIMER_ENTRY_64 pTimer = NULL;
	mmapActiveTimerList::iterator pos;

	for(int i=0;i<MAX_TIMER_TYPE;++i)
	{
		pos = m_tqActiveTimerList[i].mmapActiveTimerList.begin();
		while(pos != m_tqActiveTimerList[i].mmapActiveTimerList.end())
		{
			pTimer = (*pos).second;
			if(pTimer && pTimer->uiOwnerID == uiOwnerID)
			{
				++nDeleted;
				pos = m_tqActiveTimerList[i].mmapActiveTimerList.erase(pos);
				m_queueDirtyList.push(pTimer);
				continue;
			}
			++pos;
		}
	}
	return nDeleted;
}