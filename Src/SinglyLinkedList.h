#pragma once

class CSinglyLinkedList
{
public:
	CSinglyLinkedList(void);
	virtual ~CSinglyLinkedList(void);

	bool Init(void);
	void Exit(void);

private:
	SLIST_HEADER m_SListHeader;
	PSLIST_ENTRY m_pFirst;
};
