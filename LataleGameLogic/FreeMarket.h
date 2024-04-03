#pragma once
#pragma warning(disable:4996)

#include "ItemStruct.h"
#include <list>
using namespace std;

typedef list<UINT32>				STL_BuyerList;
typedef list<UINT32>::iterator		STL_BuyerList_i;

// 서버에서 저장용으로 사용할 구조체
typedef struct _tagFM_CHECKITEM
{
	FM_ITEM			stFM_Item;
	CONTAINER_SLOT	stInvenSlotInfo;
	ITEM			stItem;
	DBPCItem		stDBPCItem;

} FM_CHECKITEM, *PFM_CHECKITEM;

class CFreeMarket
{
private:
	UINT8			m_byType;
	char			m_szName[FM_MAX_NAME+1];
	UINT8			m_byMaxSlotCnt;
	FM_CHECKITEM	m_arrItem[FM_MAX_SELLITEM];
	STL_BuyerList	m_stlBuyerList;

public:
	void Init(UINT8 byType = 0, UINT8 byMaxSlotCnt = FM_BASE_SELLITEM);
	UINT8 GetType() { return m_byType; }
	void SetName(char* pszName) { strcpy(m_szName, pszName); }
	char* GetName() { return m_szName; }
	UINT8 GetMaxSlotCnt() { return m_byMaxSlotCnt; }
	bool SetItem(FM_CHECKITEM* pItem);
	FM_CHECKITEM* GetItem(UINT8 bySlot);
	bool ClearItem(UINT8 bySlot);
	bool AddBuyer(UINT32 uiID);
	bool DelBuyer(UINT32 uiID);
	bool FindBuyer(UINT32 uiID);
	STL_BuyerList* GetBuyerSTL() { return &m_stlBuyerList; }
	bool CheckBlankSlot(UINT8 bySlot);
	bool CheckUsedInven(CONTAINER_SLOT stInvenSlotInfo);
	int GetItemCnt();
	int GetViewItemList(FM_VIEWITEM arrFM_ViewItem[]);

public:
	CFreeMarket(void);
	~CFreeMarket(void);
};
