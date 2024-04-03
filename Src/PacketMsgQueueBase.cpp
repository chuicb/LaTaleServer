// PacketMsgQueueBase.cpp

#include "stdafx.h"

#include "PacketMsg.h"
#include "PacketMsgQueueBase.h"

#include "GuardLock.h"

bool CPacketMsgQueueBase::Init(int nDefaultQueueSize)
{
	CPacketMsg* pEntry = NULL;
	for(int i=0;i<nDefaultQueueSize;++i)
	{
		pEntry = new CPacketMsg;
		m_qDirtyList_MsgQueueEntry.push(pEntry);
	}

	assert(nDefaultQueueSize == (int)m_qDirtyList_MsgQueueEntry.size());

	return true;
}

// MessageQueue 내용을 비운다
//
void CPacketMsgQueueBase::Reset()
{
	CGuardLock guardLock(&m_LockObject);

	CPacketMsg* pEntry = NULL;
	if(!m_qDirtyList_MsgQueueEntry.empty())
	{
		pEntry = m_qDirtyList_MsgQueueEntry.front();

		while(!m_qDirtyList_MsgQueueEntry.empty())
		{
			SAFE_DELETE(pEntry);
			m_qDirtyList_MsgQueueEntry.pop();
			pEntry = m_qDirtyList_MsgQueueEntry.front();
		}
	}

	mmapMsgQueueList::iterator pos = m_mmapMsgQueueList.begin();
	while(pos!=m_mmapMsgQueueList.end())
	{
		pEntry = (*pos).second;
		SAFE_DELETE(pEntry);
		++pos;
	}
	m_mmapMsgQueueList.clear();
}

// 빈 MessageQueueEntry를 할당받음
CPacketMsg* CPacketMsgQueueBase::Alloc()
{
	CGuardLock lock(&m_LockObject);

	CPacketMsg* pEntry = NULL;

	if(m_qDirtyList_MsgQueueEntry.size() > 0)
	{
		pEntry = m_qDirtyList_MsgQueueEntry.front();
		m_qDirtyList_MsgQueueEntry.pop();

		if(!pEntry)
		{
			assert(false && "CPacketMsgQueueBase::AllocMsgQueueEntry() : FAILED");
			return NULL;
		}
	}
	else
	{
		pEntry = new CPacketMsg;
		if(!pEntry)
		{
			assert(false && "CPacketMsgQueueBase::AllocMsgQueueEntry() : pEntry == NULL");
			return NULL;
		}
	}

	//pEntry->Init();

	return pEntry;
}

void CPacketMsgQueueBase::Free(CPacketMsg* pEntry)
{
	CGuardLock lock(&m_LockObject);

	m_qDirtyList_MsgQueueEntry.push(pEntry);
}

// MessageQueue에 새로운 데이터 추가
//
bool CPacketMsgQueueBase::PushBack(CPacketMsg* pEntry)
{
	CGuardLock lock(&m_LockObject);

	if(pEntry)
	{
		++m_uiNextMsgQueueID;
		pEntry->SetMsgID(m_uiNextMsgQueueID);

		DWORD dwCreateTime = /*latale::*/GetTickCount();
		pEntry->SetCreateTime(dwCreateTime);

		m_mmapMsgQueueList.insert(mmapMsgQueueList::value_type(dwCreateTime,pEntry));
	}
	else return false;

	return true;
}

// MessageQueue에서 하나의 데이터를 pop
//
bool CPacketMsgQueueBase::PopHead(CPacketMsg** pEntry)
{
	CGuardLock guardLock(&m_LockObject);

	*pEntry = NULL;
	if(m_mmapMsgQueueList.empty())
	{
		return false;
	}
	else
	{
		mmapMsgQueueList::iterator pos = m_mmapMsgQueueList.begin();
		if(pos == m_mmapMsgQueueList.end())
		{
			return false;
		}

		*pEntry = (*pos).second;
		pos = m_mmapMsgQueueList.erase(pos);
	}

	return true;
}
