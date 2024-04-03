// MemoryPoolWithDirtyList.inl

#include "GuardLock.h"

template<class T,UINT32 MaxSize>
inline CMemoryPoolWithDirtyList<T,MaxSize>::CMemoryPoolWithDirtyList() : m_pLockObject(NULL)
{

}

template<class T,UINT32 MaxSize>
inline CMemoryPoolWithDirtyList<T,MaxSize>::~CMemoryPoolWithDirtyList()
{
	CGuardLock guardLock(m_pLockObject);

	T* pEntry = NULL;
	if(!m_qDirtyList.empty())
	{
		pEntry = m_qDirtyList.front();

		while(!m_qDirtyList.empty())
		{
			SAFE_DELETE(pEntry);
			m_qDirtyList.pop();
			pEntry = m_qDirtyList.front();
		}
	}
}

template<class T,UINT32 MaxSize>
inline bool CMemoryPoolWithDirtyList<T,MaxSize>::Init(int nDefaultQueueSize)
{
	CGuardLock guardLock(m_pLockObject);

	T* pEntry = NULL;
	for(int i=0;i<nDefaultQueueSize;++i)
	{
		pEntry = new T;
		m_qDirtyList.push(pEntry);
	}

	assert(nDefaultQueueSize == (int)m_qDirtyList.size());
}

template<class T,UINT32 MaxSize>
inline T* CMemoryPoolWithDirtyList<T,MaxSize>::New()
{
	CGuardLock lock(m_pLockObject);

	T* pEntry = NULL;

	if(m_qDirtyList.size() > 0)
	{
		pEntry = m_qDirtyList.front();
		m_qDirtyList.pop();

		if(!pEntry)
		{
			assert(false && "CMemoryPoolWithDirtyList<T,MaxSize>::New() : FAILED");
			return NULL;
		}
	}
	else
	{
		pEntry = new T;
		if(!pEntry)
		{
			assert(false && "CMemoryPoolWithDirtyList<T,MaxSize>::New() : pEntry == NULL");
			return NULL;
		}
	}
	
	return pEntry;
}

template<class T,UINT32 MaxSize>
inline void CMemoryPoolWithDirtyList<T,MaxSize>::Delete(T* pEntry)
{
	CGuardLock lock(m_pLockObject);

	m_qDirtyList.push(pEntry);
}
