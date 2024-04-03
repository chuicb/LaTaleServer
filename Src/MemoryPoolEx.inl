// MemoryPoolEx.inl

#include "GuardLock.h"

// 주의 : T가 클래스이면서 virtual function를 보유하고 있는 경우, memset를 통한 T의 초기화를 배제하도록 한다.

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

template<class T,UINT32 MaxSize>
inline CMemoryPoolEx<T,MaxSize>::CMemoryPoolEx() : m_Used(0)
{
#ifdef _USE_MEM_POOL_
	m_pData = new T[MaxSize];
	if(m_pData)
	{
		//memset(m_pData,0,sizeof(T)*MaxSize);
		for(UINT32 i=0;i<MaxSize;++i)
		{
			m_DirtyList.push_back(&m_pData[i]);
		}
	}
#endif
}

template<class T,UINT32 MaxSize>
inline CMemoryPoolEx<T,MaxSize>::~CMemoryPoolEx()
{
#ifdef _USE_MEM_POOL_
	if(!m_DirtyList.empty())
	{
		m_DirtyList.clear();
	}
	
	delete[] m_pData;

#endif
}

template<class T,UINT32 MaxSize>
inline UINT32 CMemoryPoolEx<T,MaxSize>::Capacity() const
{
	return MaxSize - m_Used;
}

template<class T,UINT32 MaxSize>
inline UINT32 CMemoryPoolEx<T,MaxSize>::AllocatedSpaces() const
{
	return m_Used;
}

template<class T,UINT32 MaxSize>
inline bool CMemoryPoolEx<T,MaxSize>::IsEmpty() const
{
	return (m_Used == MaxSize)?true:false;
}

template<class T,UINT32 MaxSize>
inline T* CMemoryPoolEx<T,MaxSize>::New()
{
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

/*
	버그 : class T가 virtual function를 갖고 있는 경우, 이 virtual table까지를 초기화해버림, 그래서 delete시 오류 발생
	if(ptr)
		memset(ptr,0,sizeof(T));
*/
	return ptr;
}

template<class T,UINT32 MaxSize>
inline void CMemoryPoolEx<T,MaxSize>::Delete(T* ptr)
{
	if(!ptr) return;

#ifdef _USE_MEM_POOL_
	//memset(ptr,0,sizeof(T));			// T가 class이면서 virtual fuction이 있으면, 문제 발생
	m_DirtyList.push_back(ptr);
	--m_Used;
#else
	delete ptr;
#endif
}