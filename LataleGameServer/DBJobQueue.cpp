// DBJobQueue.cpp

#include "StdAfx.h"

#include "Timer.h"

#include "LockObject.h"
#include "GuardLock.h"

#include "DBJobQueue.h"

CDBJobQueue* CDBJobQueue::m_pInstance = NULL;

CDBJobQueue::CDBJobQueue(void) : m_bProcessing(false)
{
}

CDBJobQueue::~CDBJobQueue(void)
{
	PDBJOBQUEUE_ENTRY pDBJobEntry = NULL;
	if(!m_queueDirtyList.empty())
	{
		pDBJobEntry = m_queueDirtyList.front();

		while(!m_queueDirtyList.empty())
		{
			SAFE_DELETE(pDBJobEntry);
			m_queueDirtyList.pop();
			pDBJobEntry = m_queueDirtyList.front();
		}
	}

	mmapDBJobList::iterator pos = m_mmapDBJobList.begin();
	while(pos!=m_mmapDBJobList.end())
	{
		pDBJobEntry = (*pos).second;
		SAFE_DELETE(pDBJobEntry);
		++pos;
	}
	m_mmapDBJobList.clear();
}

bool CDBJobQueue::Init(int nDefaultQueueSize)
{
	CGuardLock lock(&m_LockObject);
	PDBJOBQUEUE_ENTRY pDBJobEntry = NULL;
	for(int i=0;i<nDefaultQueueSize;++i)
	{
		pDBJobEntry = new DBJOBQUEUE_ENTRY;
		m_queueDirtyList.push(pDBJobEntry);
	}

	assert(nDefaultQueueSize == (int)m_queueDirtyList.size());

	return true;
}

void CDBJobQueue::Process()
{
	if(m_mmapDBJobList.empty())
		return;

	CGuardLock guardLock(&m_LockObject);

	m_bProcessing = true;

	DWORD dwCurtime = latale::GetTickCount();
	PDBJOBQUEUE_ENTRY pDBJobEntry = NULL;
	m_pos = m_mmapDBJobList.begin();
	while(m_pos != m_mmapDBJobList.end())
	{
		pDBJobEntry = (*m_pos).second;
		if(pDBJobEntry && pDBJobEntry->dwExpireTime < dwCurtime)
		{
			if(pDBJobEntry->lpCallbackProc)
				pDBJobEntry->lpCallbackProc(pDBJobEntry);

			m_pos = m_mmapDBJobList.erase(m_pos);
			m_queueDirtyList.push(pDBJobEntry);
			continue;
		}
		else
		{
			break;
		}
		//++m_pos;
	}

	m_bProcessing = false;
}

bool CDBJobQueue::AddDBJob(int iDBJobType,UINT32 uiInstanceID,CHARID charID,DWORD dwElapseTime,LPVOID lpData,DBJOB_CALLBACK lpCallback)
{
	CGuardLock lock(&m_LockObject);

	PDBJOBQUEUE_ENTRY pDBJobEntry = NULL;

	if(m_queueDirtyList.size() > 0)
	{
		pDBJobEntry = m_queueDirtyList.front();
		m_queueDirtyList.pop();

		if(!pDBJobEntry)
		{
			assert(false && "CDBJobQueue::AddDBJob() : FAILED");
			return false;
		}
	}
	else
	{
		pDBJobEntry = new DBJOBQUEUE_ENTRY;
		if(!pDBJobEntry)
		{
			assert(false && "CDBJobQueue::AddDBJob() : pDBJobEntry == NULL");
			return false;
		}
	}

	if(pDBJobEntry)
	{
		pDBJobEntry->iDBJobType = iDBJobType;
		pDBJobEntry->dwCreateTime = latale::GetTickCount();
		pDBJobEntry->dwExpireTime = pDBJobEntry->dwCreateTime + dwElapseTime;
		pDBJobEntry->uiInstanceID = uiInstanceID;
		pDBJobEntry->charID = charID;
		pDBJobEntry->lpData = lpData;
		pDBJobEntry->lpCallbackProc = lpCallback;

		m_mmapDBJobList.insert(mmapDBJobList::value_type(pDBJobEntry->dwExpireTime,pDBJobEntry));
	}

	return true;
}