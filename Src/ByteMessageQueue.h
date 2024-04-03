// ByteMessageQueue.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CByteMessageEntry
// Comment     : Message Entry for Byte Data 
//
// Creation    : hoshim 2005-04-22 오후 21:14:00
//***************************************************************************

#pragma once

#error "NOT SUPPORT!!!"

#include <queue>
#include <time.h>
#include <assert.h>

using namespace std;

#include "LockObject.h"
#include "GuardLock.h"

// BYTE 버퍼 사용하여 데이터 저장
class CByteMessageEntry
{
public:
	CByteMessageEntry() : m_nSize(0),m_pData(NULL),m_uiOwnerID(0)
	{
	}
	~CByteMessageEntry()
	{
		SAFE_DELETE(m_pData);
	}
	BYTE* Set(UINT uiOwnerID,BYTE* pData,int nSize)
	{
		if(!pData) return NULL;
		m_pData = new BYTE[nSize+1];
		if(!m_pData) 
		{
			SC_ASSERT("new : FAILED");
			return NULL;
		}
		m_nSize = nSize;
		m_uiOwnerID = uiOwnerID;
		memcpy(m_pData,pData,nSize);
		m_pData[nSize] = '\0';
		return m_pData;
	}
	BYTE* Get()
	{
		return m_pData;
	}
	int Size(){return m_nSize;}
	UINT GetOwnerID(){return m_uiOwnerID;}

private:
	int		m_nSize;
	BYTE*	m_pData;
	UINT	m_uiOwnerID;
};

// QueueEntry 타입이  BYTE 배열임

class CByteMessageQueue
{
public:
	CByteMessageQueue(void);
	virtual ~CByteMessageQueue(void);

	bool Init();
	bool Empty(){return m_qMessage.empty();}
	bool PushBack(UINT uiOwnerID,BYTE* pData,int nSize);
	bool PopHead(UINT& uiOwnerID,BYTE* pData,int& nSize,int nMaxSize);

	void Reset();
	int Size(){return (int)m_qMessage.size();}

private:
	queue<CByteMessageEntry*> m_qMessage;
	CLockObject m_LockObject;
};

inline CByteMessageQueue::CByteMessageQueue(void)
{
}

inline CByteMessageQueue::~CByteMessageQueue(void)
{
	Reset();
}

inline bool CByteMessageQueue::Init()
{
	return true;
}

// MessageQueue 내용을 비운다
//
inline void CByteMessageQueue::Reset()
{
	CGuardLock guardLock(&m_LockObject);

	if(!m_qMessage.empty())
	{
		CByteMessageEntry* pEntry = m_qMessage.front();
		while(!m_qMessage.empty())
		{
			delete pEntry;
			m_qMessage.pop();
			pEntry = m_qMessage.front();
		}
	}
}

// MessageQueue에 새로운 데이터 추가
//
inline bool CByteMessageQueue::PushBack(UINT uiOwnerID,BYTE* pData,int nSize)
{
	CGuardLock guardLock(&m_LockObject);

	CByteMessageEntry* pEntry = new CByteMessageEntry;
	assert(pEntry);

	if(pEntry)
	{
		pEntry->Set(uiOwnerID,pData,nSize);
		m_qMessage.push(pEntry);
	}
	else return false;

	return true;
}

// MessageQueue에서 하나의 데이터를 pop
//
inline bool CByteMessageQueue::PopHead(UINT& uiOwnerID,BYTE* pData,int& nSize,int nMaxSize)
{
	CGuardLock guardLock(&m_LockObject);

	uiOwnerID = 0;
	nSize = 0;
	CByteMessageEntry* pEntry = NULL;
	if(m_qMessage.empty())
	{
		return false;
	}
	else
	{
		pEntry = m_qMessage.front();
		if(pEntry) 
			m_qMessage.pop();
		else return false;
	}
	
	uiOwnerID = pEntry->GetOwnerID();
	nSize = pEntry->Size();
	int len = min(nSize,nMaxSize-1);
	memcpy(pData,pEntry->Get(),len);
	pData[len] = '\0';
	delete pEntry;

	return true;
}