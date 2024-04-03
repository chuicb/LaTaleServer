// SList.inl

template<class T>
CSList<T>::CSList(void)
{
	::InitializeSListHead(&m_SListHead);
}

template<class T>
CSList<T>::~CSList(void)
{
	RemoveAll();
}

template<class T>
void CSList<T>::PushHead(CSListEntry<T>* pListEntry)
{
	m_pFirstEntry = ::InterlockedPushEntrySList(&m_SListHead,pListEntry);	// The return value is the previous first entry pointer.
}

template<class T>
CSListEntry<T>* CSList<T>::PopHead(void)
{
	return ::InterlockedPopEntrySList(&m_SListHead);
}

template<class T>
void CSList<T>::RemoveAll()
{
	m_pItemEntry = ::InterlockedPopEntrySList(&m_SListHead);
	while(m_pItemEntry)
	{
		free(m_pItemEntry);
		m_pItemEntry = ::InterlockedPopEntrySList(&m_SListHead);
	}
	::InterlockedFlushSList(&m_SListHead);
}