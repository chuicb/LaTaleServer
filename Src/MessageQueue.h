// MessageQueue.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CMessageEntry
// Comment     : Message Entry
//
// Creation    : hoshim 2005-04-22 오후 21:14:00
//***************************************************************************

#pragma once

#error "NOT SUPPORT!!!"

#include <string>
#include <queue>
#include <time.h>
#include <assert.h>

#include "LockObject.h"
#include "GuardLock.h"

#define MAX_BYTEMSGENTRY_DATA_LEN	1023
using namespace std;

// string,숫자류의 메세지 저장 queue

// MessageEntry 실제 인자(lpData)에 대한 free는 상위 책임

template<class T>
class CMessageEntry
{
public:
	CMessageEntry() : m_tCreatedTime(0)
	{
	}
	virtual ~CMessageEntry()
	{
	}

	void Set(T data)
	{
		time(&m_tCreatedTime);
		m_Data = data;
	}

	T Get()
	{
		return m_Data;
	}

private:

	time_t m_tCreatedTime;
	T m_Data;
};

template<class T>
class CMessageQueue
{
public:
	CMessageQueue(void);
	virtual ~CMessageQueue(void);

	bool Init();
	bool Empty(){return m_qMessage.empty();}
	bool PushBack(T msgData);
	T PopHead();

	void Reset();
	size_t Size(){return m_qMessage.size();}

private:
	queue<CMessageEntry<T>*> m_qMessage;
	CLockObject m_LockObject;
};

template<class T>
inline CMessageQueue<T>::CMessageQueue(void)
{
}

template<class T>
inline CMessageQueue<T>::~CMessageQueue(void)
{
	Reset();
}

template<class T>
inline bool CMessageQueue<T>::Init()
{
	return true;
}

// MessageQueue 내용을 비운다
//
template<class T>
inline void CMessageQueue<T>::Reset()
{
	CGuardLock guardLock(&m_LockObject);

	if(!m_qMessage.empty())
	{
		CMessageEntry<T>* pEntry = m_qMessage.front();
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
template<class T>
inline bool CMessageQueue<T>::PushBack(T msgData)
{
	CGuardLock guardLock(&m_LockObject);

	CMessageEntry<T>* pEntry = new CMessageEntry<T>;
	assert(pEntry);

	if(pEntry)
	{
		pEntry->Set(msgData);
		m_qMessage.push(pEntry);
	}
	else return false;

	return true;
}

// MessageQueue에서 하나의 데이터를 pop
//
// PopHead()를 호출하기 전, 미리 Empty() 확인 필요
//
template<class T>
inline T CMessageQueue<T>::PopHead()
{
	CGuardLock guardLock(&m_LockObject);

	CMessageEntry<T>* pEntry = NULL;
	if(m_qMessage.empty())
	{
		assert(false && "First, use emtpy()!!!");
		return string("");
	}
	else
	{
		pEntry = m_qMessage.front();
		if(pEntry) 
			m_qMessage.pop();
	}
	T msgData = pEntry->Get();
	delete pEntry;
	return msgData;
}