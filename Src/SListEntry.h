#pragma once

template<class T>
class CSListEntry
{
	SLIST_ENTRY m_ItemEntry;
	T m_pItemData;

public:
	CSListEntry(void);
	virtual ~CSListEntry(void);
};

#include "SListEntry.inl"
