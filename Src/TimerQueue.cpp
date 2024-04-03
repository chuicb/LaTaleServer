// TimerQueue.cpp

#include "StdAfx.h"

#include <assert.h>

#include "LockObject.h"
#include "GuardLock.h"

#include "TimerQueue.h"

#include "DebugPrint.h"
#include "Timer.h"

CTimerQueue* CTimerQueue::m_pInstance = NULL;

CTimerQueue::CTimerQueue(void) : m_bProcessing(false)
{
}

CTimerQueue::~CTimerQueue(void)
{
	PTIMER_ENTRY pTimer = NULL;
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

	mmapActiveTimerList::iterator pos = m_mmapActiveTimerList.begin();
	while(pos!=m_mmapActiveTimerList.end())
	{
		pTimer = (*pos).second;
		SAFE_DELETE(pTimer);
		++pos;
	}
	m_mmapActiveTimerList.clear();
}

bool CTimerQueue::Init(int nDefaultQueueSize)
{
	CGuardLock lock(&m_LockObject);
	PTIMER_ENTRY pTimer = NULL;
	for(int i=0;i<nDefaultQueueSize;++i)
	{
		pTimer = new TIMER_ENTRY;
		m_queueDirtyList.push(pTimer);
	}

	assert(nDefaultQueueSize == (int)m_queueDirtyList.size());

#ifdef __USE_UINT64_TIMER
	curTimerTick = 0;
	preTick = latale::GetTickCount();
#endif

	return true;
}


// 최초 lpCallback 호출은 dwElapseTime 후(dwExpireTime = dwCreateTime + dwElapseTime). 
// 그후 dwPeriodicTime != 0 이면, 주기적으로 dwPeriodicTime시간 후에 lpCallback가 호출됨.
// 해당 타이어는 총 dwTotalLifeDuration 시간 동안 유효하며, 이 시간이 지나면 소멸된다.
bool CTimerQueue::SetTimer(UINT64 uiTimerID,UINT64 owerID,UINT32 charID,DWORD dwElapseTime,LPVOID lpData,TIMER_CALLBACK lpCallback,DWORD dwPeriodicTime/* = 0L*/,int iTotalLifeDuration/* = INT_MAX*/,int iTotalCount/* = INT_MAX*/)
{
	CGuardLock lock(&m_LockObject);

	PTIMER_ENTRY pTimer = NULL;

	if(m_queueDirtyList.size() > 0)
	{
		pTimer = m_queueDirtyList.front();
		m_queueDirtyList.pop();

		if(!pTimer)
		{
			assert(false && "CTimerQueue::SetTimer() : FAILED");
			return false;
		}
	}
	else
	{
		pTimer = new TIMER_ENTRY;
		if(!pTimer)
		{
			assert(false && "CTimerQueue::SetTimer() : pTIMER == NULL");
			return false;
		}
	}

	if(pTimer)
	{
		pTimer->uiTimerID = uiTimerID;
		pTimer->dwCreateTime = TimerGetTickCount();//latale::GetTickCount();
		pTimer->guidOwnerID = owerID;
		pTimer->charID = charID;
		pTimer->lpData = lpData;
		pTimer->lpCallbackProc = lpCallback;
		pTimer->dwElapseTime = dwElapseTime;
		pTimer->dwPeriodicTime = dwPeriodicTime;
		pTimer->iTotalLifeDuration = iTotalLifeDuration;			// 이 시간 동안만 살아있어라!
		pTimer->iTotalCount = iTotalCount;							// 특정 횟수 실행형 타이머 (예, 10번만 실행하라!)

#ifdef __USE_UINT64_TIMER
		UINT64 dwEventRaiseTime = pTimer->dwCreateTime + pTimer->dwElapseTime;
#else
		DWORD dwEventRaiseTime = pTimer->dwCreateTime + pTimer->dwElapseTime;
#endif

		m_mmapActiveTimerList.insert(mmapActiveTimerList::value_type(dwEventRaiseTime,pTimer));
	}

	return true;
}

void CTimerQueue::Process()
{
	if(m_mmapActiveTimerList.empty())
		return;

	CGuardLock guardLock(&m_LockObject);

	m_bProcessing = true;

	int nPeriodicTimerLoopCount = 0;

	bool bProcessed = false;
#ifdef __USE_UINT64_TIMER
	UINT64 dwCurtime  = 0L;
	UINT64 dwElapsedTime  = 0L;
#else
	DWORD dwCurtime  = 0L;
	DWORD dwElapsedTime  = 0L;
#endif
	PTIMER_ENTRY pTimer = NULL;

	m_pos = m_mmapActiveTimerList.begin();
	while(m_pos != m_mmapActiveTimerList.end())
	{
		if(nPeriodicTimerLoopCount > 1000)			// 동시에 처리될 PeriodicTimer 갯수 제한
		{
			assert(false && "nPeriodicTimerLoopCount > 1000");
			break;
		}

		pTimer = (*m_pos).second;

		dwCurtime = TimerGetTickCount();//latale::GetTickCount();
		dwElapsedTime = dwCurtime - pTimer->dwCreateTime;

		if(pTimer && dwElapsedTime > pTimer->dwElapseTime)
		{
			bProcessed = pTimer->lpCallbackProc(pTimer->lpData,pTimer->uiTimerID,pTimer);
			if(pTimer->dwPeriodicTime == 0L)		// once
			{
				// 일회성 타이머
				m_pos = m_mmapActiveTimerList.erase(m_pos);
				m_queueDirtyList.push(pTimer);
				continue;
			}
			else									// repeatly
			{
				// 주기(반복)형 타이머 : dwPeriodicTime > 0
				//
				//			. 무한 반복형 : iTotalLifeDuration == INT_MAX
				//			. 유한 반복형 : (timeout형)	: iTotalLifeDuration > 0 (&& iTotalLifeDuration != INT_MAX)
				//						  : (count형)	: 미지원
				//

				++nPeriodicTimerLoopCount;
				m_pos = m_mmapActiveTimerList.erase(m_pos);

				// 반복형이 정상적으로 처리된 경우에만 재등록한다.
				if(bProcessed)
				{
					pTimer->dwElapseTime = pTimer->dwPeriodicTime;
					pTimer->dwCreateTime = dwCurtime;

					// 조건 체크 : Life time && Count
					if(pTimer->iTotalLifeDuration != INT_MAX)
						pTimer->iTotalLifeDuration -= pTimer->dwPeriodicTime;
					if(pTimer->iTotalCount != INT_MAX)
						--pTimer->iTotalCount;

					if(pTimer->iTotalLifeDuration > 0)
					{
						if(pTimer->iTotalCount > 0)
						{
							// 총 유효시간내, 다음 주기 재설정
#ifdef __USE_UINT64_TIMER
							UINT64 dwEventRaiseTime = pTimer->dwCreateTime + pTimer->dwElapseTime;
#else
							DWORD dwEventRaiseTime = pTimer->dwCreateTime + pTimer->dwElapseTime;
#endif
							m_mmapActiveTimerList.insert(mmapActiveTimerList::value_type(dwEventRaiseTime,pTimer));
						}
						else
						{
							// 총 실행 횟수 초과 ==> 소멸
						}
					}
					else
					{
						// 총 유효시간 경과 ==> 소멸
					}
				}

				m_pos = m_mmapActiveTimerList.begin();
				continue;
			}
		}
		else
		{
			break;
		}

		//++m_pos;
	}

	m_bProcessing = false;
}

// TIMER_CALLBACK 함수내에서 KillTimer사용 금지
bool CTimerQueue::KillTimer(UINT64 uiTimerID)
{
	if(m_mmapActiveTimerList.empty() || m_bProcessing)		// 현재 Process() 호출중인 경우, callback 함수내에서 KillTimer 호출된 경우, iterator의 invalid position오류 방지책
		return false;

	CGuardLock guardLock(&m_LockObject);

	PTIMER_ENTRY pTimer = NULL;
	mmapActiveTimerList::iterator pos = m_mmapActiveTimerList.begin();
	while(pos != m_mmapActiveTimerList.end())
	{
		pTimer = (*pos).second;
		if(pTimer && pTimer->uiTimerID == uiTimerID)
		{
			m_mmapActiveTimerList.erase(pos);
			m_queueDirtyList.push(pTimer);
			return true;
		}
		++pos;
	}
	return false;
}

// 해당  charID 소유의 모든 timer kill
void CTimerQueue::KillTimerByCharID(UINT32 charID)
{
	if(m_mmapActiveTimerList.empty())
		return;

	CGuardLock guardLock(&m_LockObject);

	PTIMER_ENTRY pTimer = NULL;
	mmapActiveTimerList::iterator pos = m_mmapActiveTimerList.begin();
	while(pos != m_mmapActiveTimerList.end())
	{
		pTimer = (*pos).second;
		if(pTimer && pTimer->charID == charID)
		{
			pos = m_mmapActiveTimerList.erase(pos);
			m_queueDirtyList.push(pTimer);
			continue;
		}
		++pos;
	}
}

// 해당  uiGUID 소유의 모든 timer kill
void CTimerQueue::KillTimerByGUID(UINT64 uiGUID)
{
	if(m_mmapActiveTimerList.empty())
		return;

	CGuardLock guardLock(&m_LockObject);

	PTIMER_ENTRY pTimer = NULL;
	mmapActiveTimerList::iterator pos = m_mmapActiveTimerList.begin();
	while(pos != m_mmapActiveTimerList.end())
	{
		pTimer = (*pos).second;
		if(pTimer && pTimer->guidOwnerID == uiGUID)
		{
			pos = m_mmapActiveTimerList.erase(pos);
			m_queueDirtyList.push(pTimer);
			continue;
		}
		++pos;
	}
}


#ifdef __USE_UINT64_TIMER
UINT64 CTimerQueue::TimerGetTickCount()
{
	DWORD tmpTick = latale::GetTickCount();

	if(tmpTick > preTick) //일반
	{
		curTimerTick += (tmpTick - preTick);
	}
	else if(tmpTick < preTick) //overflow
	{
		curTimerTick += ( INT_MAX*2 + tmpTick - preTick);
	}

	preTick = tmpTick;

	return curTimerTick;
}
#else
DWORD CTimerQueue::TimerGetTickCount()
{
	return latale::GetTickCount();
}
#endif