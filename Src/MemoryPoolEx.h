// CMemoryPoolEx.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CMemoryPoolEx
// Comment     : Memory Pool
//
// Creation    : hoshim 2004-11-24 ¿ÀÀü 1:52:00
//***************************************************************************

#pragma once

#include <vector>
#include "LockObject.h"

template<class T,UINT32 MaxSize>
class CMemoryPoolEx
{
public:
	CMemoryPoolEx(void);
	virtual ~CMemoryPoolEx(void);

	void Delete(T* ptr);
	T* New();

	bool IsEmpty() const;

	UINT32 Capacity() const;
	UINT32 AllocatedSpaces() const;

private:

#ifdef _USE_MEM_POOL_

	T* m_pData;
	std::vector<T*> m_DirtyList;
#endif

	int m_Used;
};

#include "MemoryPoolEx.inl"