// CStaticManager.cpp: implementation of the CStaticManager class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "CStaticManager.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

template<class T,UINT32 MaxSize>
inline CStaticManager<T,MaxSize>::CStaticManager()
{
	m_pData = (T*) new T[MaxSize];
}

template<class T,UINT32 MaxSize>
inline CStaticManager<T,MaxSize>::~CStaticManager()
{
	if(m_pData) SAFE_DELETE_ARRAY(m_pData);
}
