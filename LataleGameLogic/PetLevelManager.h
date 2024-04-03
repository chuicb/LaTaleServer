#pragma once

typedef struct _Pet_Level_Attr
{
	int m_nCurLevel;
	int m_nUpgradeLevelNeedExp;	
	int m_nCurLevelExp;
	_Pet_Level_Attr()
	{
		m_nCurLevel = 0;
		m_nUpgradeLevelNeedExp = 0;
		m_nCurLevelExp = 0;
	}
}t_Pet_Level_Attr;

class CPetLevelManager
{
public:
	CPetLevelManager(void);
	~CPetLevelManager(void);
public:
	static CPetLevelManager* Instance()
	{
		if (g_pPetLevelManager == NULL)
		{
			g_pPetLevelManager = new CPetLevelManager;
		}
		return g_pPetLevelManager;
	}
public:
	bool LoadLdt();
public:
	void AddPetLevel(t_Pet_Level_Attr petLevel);
	int  GetPetLevelUpgradeNeedExp(int nLevel);
	int  GetPetMaxExpToAdd(int nLevel);
private:
	static CPetLevelManager* g_pPetLevelManager;
	vector<t_Pet_Level_Attr> m_vecPetLevelAttr;
};
