// DynamicMemoryPool.inl

// 주의 : T가 클래스이면서 virtual function를 보유하고 있는 경우, memset를 통한 T의 초기화를 배제하도록 한다.

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

template<class T,int MaxSize>
inline CDynamicMemoryPool<T,MaxSize>::CDynamicMemoryPool()
{
#ifdef _USE_MEM_POOL_
	Alloc(MaxSize);
#endif
}

template<class T,int MaxSize>
inline CDynamicMemoryPool<T,MaxSize>::~CDynamicMemoryPool()
{
	if(!m_DirtyList.empty())
	{
		for(register int i=0;i<m_DirtyList.size();++i)
		{
			delete m_DirtyList[i];
		}
		m_DirtyList.clear();
	}
}


template<class T,int MaxSize>
inline void CDynamicMemoryPool<T,MaxSize>::Alloc(int nCount)
{
	for(register int i=0;i<nCount;++i)
		m_DirtyList.push_back(new T);
}

template<class T,int MaxSize>
inline int CDynamicMemoryPool<T,MaxSize>::Capacity() const
{
	return m_DirtyList.size();
}

template<class T,int MaxSize>
inline bool CDynamicMemoryPool<T,MaxSize>::IsEmpty() const
{
	return m_DirtyList.empty();
}

template<class T,int MaxSize>
inline T* CDynamicMemoryPool<T,MaxSize>::New()
{
	T* ptr = NULL;

#ifdef _USE_MEM_POOL_
	if(IsEmpty())
	{
		Alloc(MaxSize);
	}
	
	ptr = m_DirtyList[0];
	m_DirtyList.erase(m_DirtyList.begin());

#else
	ptr = (T*) new T;
#endif

	return ptr;
}

template<class T,int MaxSize>
inline void CDynamicMemoryPool<T,MaxSize>::Delete(T* ptr)
{
	if(!ptr) return;

#ifdef _USE_MEM_POOL_
	m_DirtyList.push_back(ptr);
#else
	delete ptr;
#endif
}