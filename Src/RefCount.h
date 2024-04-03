// RefCount.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CRefCount
// Comment     : Reference Count
//
// Creation    : hoshim 2005-04-22 오후 21:14:00
//***************************************************************************

#pragma once

class CRefCount
{
public:

	CRefCount(void) : m_lRefCount(0)
	{
	}

	virtual ~CRefCount(void)
	{
	}

	LONG ResetRef(LONG lRef)
	{
		return ::InterlockedExchange(&m_lRefCount,lRef);
		//return m_lRefCount = lRef;

	}

	LONG AddRef(void)
	{
		return ::InterlockedIncrement(&m_lRefCount);
		//return ++m_lRefCount;
	}

	LONG Release(void)
	{
		return ::InterlockedDecrement(&m_lRefCount);

		//LONG lRefCount = ::InterlockedDecrement(&m_lRefCount);
		//LONG lRefCount = --m_lRefCount;

		//// 자체적인 삭제는 지양, 외부에서 명시적으로 삭제 메카니즘 제공할 것
		////if(lRefCount < 1)
		////	delete this;
		//return lRefCount;
	}

private:
	LONG volatile m_lRefCount;
};
