#pragma once

#include "SListEntry.h"

template<class T>
class CSList
{
public:
	CSList(void);
	virtual ~CSList(void);
private:
	SLIST_HEADER m_SListHead;
	PSLIST_ENTRY m_pFirstEntry;
	PSLIST_ENTRY m_pItemEntry;
public:
	void PushHead(CSListEntry<T>* pListEntry);		// pListEntry는 반드시 Heap영역에 할당되어야 한다.
	CSListEntry<T>* PopHead(void);
	void RemoveAll();
};

#include "SList.inl"