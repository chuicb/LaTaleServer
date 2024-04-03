#include "StdAfx.h"
#include ".\singlylinkedlist.h"

inline CSinglyLinkedList::CSinglyLinkedList(void)
{
}

inline CSinglyLinkedList::~CSinglyLinkedList(void)
{
}

inline bool CSinglyLinkedList::Init(void)
{
	::InitializeSListHead(&m_SListHeader);
	return false;
}

inline void  CSinglyLinkedList::Exit(void)
{
	::InterlockedFlushSList(&m_SListHeader);
}
