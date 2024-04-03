#pragma once

typedef struct _Gamble_Item
{
	int nLevel;
	ITEMID itemID;
	int nRareLimit;
	int nOptMin;
	int nOptMax;
	int nCount;
	_Gamble_Item()
	{
		nLevel = 0;
		itemID = 0;
		nRareLimit = 0;
		nOptMin = 0;
		nOptMax = 0;
		nCount = 0;
	}
}t_Gamble_Item;

class CGambleItemCollection
{
public:
	CGambleItemCollection(void);
	~CGambleItemCollection(void);
public:
	void SetItem(t_Gamble_Item item);
	t_Gamble_Item* GetItem(size_t sIndex);
	
	size_t Count();

private:
	//	物品集合列表
	vector<t_Gamble_Item> m_vecItem;
};

class CGambleItemManagerCH
{
public:
	CGambleItemManagerCH(void);
	~CGambleItemManagerCH(void);
public:
	bool LoadLDT();

	CGambleItemCollection* GetItemCollection(int nLevel);

	void SetItemCollection(int nLevel, CGambleItemCollection* pCol);
	static CGambleItemManagerCH* Instance()
	{
		if (g_GambleItemManager == NULL)
		{
			g_GambleItemManager = new CGambleItemManagerCH;
		}
		return g_GambleItemManager;
	}
private:
	map<int, CGambleItemCollection*> m_mapItemManager;
	static CGambleItemManagerCH* g_GambleItemManager;
};
