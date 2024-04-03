// CMemoryPool.inl: implementation of the CMemoryPool class.
//
//////////////////////////////////////////////////////////////////////

/*
	vector를 이용하여 미리 많은 량의 할당을 해놓고, New()가 호출될 때마다 하나씩 내준다.
	Delete()가 호출되면 다시 Pool에 집어 넣는다.
*/

#include "GuardLock.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

template<class T,UINT32 MaxSize>
inline CMemoryPool<T,MaxSize>::CMemoryPool() : m_Used(0),m_pData(NULL)
{
#ifdef _USE_MEM_POOL_
	CGuardLock guard(&m_Lock);

	m_pData = (T*) new T[MaxSize];
	if(m_pData)
	{
		memset(m_pData,0,sizeof(T)*MaxSize);
		for(UINT32 i=0;i<MaxSize;++i)
		{
			m_DirtyList.push_back(&m_pData[i]);
		}
	}
#endif
}

template<class T,UINT32 MaxSize>
inline CMemoryPool<T,MaxSize>::~CMemoryPool()
{
	CGuardLock guard(&m_Lock);
	if(!m_DirtyList.empty())
	{
		m_DirtyList.clear();
	}
	delete[] (T*)m_pData;
}

template<class T,UINT32 MaxSize>
inline UINT32 CMemoryPool<T,MaxSize>::Capacity() const
{
	return MaxSize - m_Used;
}

template<class T,UINT32 MaxSize>
inline UINT32 CMemoryPool<T,MaxSize>::AllocatedSpaces() const
{
	return m_Used;
}

template<class T,UINT32 MaxSize>
inline bool CMemoryPool<T,MaxSize>::IsEmpty() const
{
	return (m_Used == MaxSize)?true:false;
}

template<class T,UINT32 MaxSize>
inline T* CMemoryPool<T,MaxSize>::New()
{
	CGuardLock guard(&m_Lock);
	T* ptr = NULL;

#ifdef _USE_MEM_POOL_
	if(!IsEmpty())
	{
		ptr = m_DirtyList[0];
		m_DirtyList.erase(m_DirtyList.begin());
		++m_Used;
	}
	else
	{
		// 최대 용량 증가 코드 구현 필요
	}
#else
	ptr = (T*) new T;
#endif

	return ptr;
}

template<class T,UINT32 MaxSize>
inline void CMemoryPool<T,MaxSize>::Delete(T* ptr)
{
	if(!ptr) return;
	CGuardLock guard(&m_Lock);
#ifdef _USE_MEM_POOL_
	m_DirtyList.push_back(ptr);
	--m_Used;
#else
	delete ptr;
#endif
}