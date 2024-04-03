#pragma once

class CGambleItemSet
{
public:
	CGambleItemSet();
	~CGambleItemSet();
public:
	void PushBackItem(ITEMID itemID);
	size_t GetCount();
	ITEMID GetItem(size_t sIndex);
private:
	vector<ITEMID> m_vecItemSet;
	UINT32		   m_uSetID;
};
class CGambleItemSetManager
{
public:
	CGambleItemSetManager(void);
	~CGambleItemSetManager(void);
public:
	static CGambleItemSetManager* Instance()
	{
		if (g_pGambleItemSet == NULL)
		{
			g_pGambleItemSet = new CGambleItemSetManager();
		}
		return g_pGambleItemSet;
	}
	bool Initial();

	void AddItemSet(UINT32 uSetID, CGambleItemSet *pItemSet);
	CGambleItemSet* GetItemSet(UINT32 uSetID);
private:
	map<UINT32, CGambleItemSet*> m_mapItemSet;
	static CGambleItemSetManager* g_pGambleItemSet;
};
