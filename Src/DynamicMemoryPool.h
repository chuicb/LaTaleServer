// DynamicMemoryPool.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CDynamicMemoryPool
// Comment     : Dynamic Memory Pool
//
// Creation    : hoshim 2004-12-14 ¿ÀÀü 10:38:00
//***************************************************************************

#pragma once

#include <vector>

template<class T,int MaxSize>
class CDynamicMemoryPool
{
public:
	CDynamicMemoryPool(void);
	virtual ~CDynamicMemoryPool(void);

	void Delete(T* ptr);
	T* New();

	bool IsEmpty() const;

	int Capacity() const;

private:
	void Alloc(int nCount);
	std::vector<T*> m_DirtyList;
};

#include "DynamicMemoryPool.inl"