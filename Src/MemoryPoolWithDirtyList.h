// MemoryPoolWithDirtyList.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CMemoryPoolWithDirtyList
// Comment     : Memory Pool with DirtyList
//
//					Dirty List를 이용한 Memory Pool 구현 버전
//
//
// Creation    : hoshim 2005-10-05 오후 4:07:00
//***************************************************************************

#pragma once

#include <vector>
#include "LockObject.h"

#include <queue>

using namespace std;

template<class T,UINT32 MaxSize>
class CMemoryPoolWithDirtyList
{
public:
	CMemoryPoolWithDirtyList(void);
	virtual ~CMemoryPoolWithDirtyList(void);

	bool Init(int nDefaultQueueSize = MaxSize);

	void Delete(T* pEntry);
	T* New();

	void SetLockObject(CLockObject& pLockObject){m_pLockObject = pLockObject;}

private:

	CLockObject*	m_pLockObject;

	typedef queue<T*>	qDirtyList;
	qDirtyList			m_qDirtyList;
};

#include "MemoryPoolWithDirtyList.inl"