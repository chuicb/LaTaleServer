// CMemoryPool.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CMemoryPool
// Comment     : Memory Pool
//
// Creation    : hoshim 2004-11-24 ¿ÀÀü 1:52:00
//***************************************************************************

#pragma once

#pragma warning(disable : 4100 4018 4663 4710 4512)
#include <vector>

class CLockObject;


template<class T,UINT32 MaxSize>
class CMemoryPool
{
public:
	CMemoryPool();
	virtual ~CMemoryPool();

	void Delete(T* ptr);
	T* New();

	bool IsEmpty() const;

	UINT32 Capacity() const;
	UINT32 AllocatedSpaces() const;

private:
	T* m_pData;
	std::vector<T*> m_DirtyList;
	int m_Used;
	CLockObject m_Lock;
};

#include "CMemoryPool.inl"

#pragma warning(default : 4100 4018 4663 4710 4512)
