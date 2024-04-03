#pragma once
enum AwardType
{
	enum_Type_None = 0,
	enum_Low_Level,			//	普通主动奖励
	enum_Low_Level_Passive,		//	普通被动奖励
	enum_Low_Level_For_Show,	//	普通的摆设奖励
	enum_Personnal_Node,		//	个人节点主动奖励
	enum_Personnal_Node_Passive,	//	个人节点被动奖励
	enum_Personnal_Node_For_Show,	//	个人节点摆设奖励
	enum_Server_Node,			//	服务器节点主动奖励
	enum_Server_Node_Passive,	//	服务器节点被动奖励
	enum_Server_Node_For_Show,	//	服务器节点摆设奖励
};
typedef struct _Item_Probability
{
	int nProbability;
	int nLevel;
	int nMin;
	int nMax;
	ITEMID itemID;
	_Item_Probability()
	{
		nProbability	= 0;
		itemID			= 0;
		nLevel			= 0;
		nMin			= 0;
		nMax			= 0;
	}
}t_Item_Probability;

class GGambleProbabilityItem
{
public:
	GGambleProbabilityItem();
	~GGambleProbabilityItem();
	t_Item_Probability* GetItemProbability(size_t sIndex);
	void SetItemProbability(t_Item_Probability itemProbability);
	int GetTotalProbability();
	int GetTotalCount();
private:
	vector<t_Item_Probability> m_vecItemProbability;
	int m_nTotalProbability;
	int m_nTotalProbabilityCount;
};

class CGambleProbabilityCollection
{
public:
	CGambleProbabilityCollection();
	~CGambleProbabilityCollection();
public:
	GGambleProbabilityItem* GetItem(size_t sIndex);
	void SetItem(GGambleProbabilityItem* pItem);
	size_t Count();
private:
	vector<GGambleProbabilityItem*> m_vecColletion;	
};

class CGambleProbabiltyManagerCH
{
public:
	CGambleProbabiltyManagerCH(void);
	~CGambleProbabiltyManagerCH(void);
public:
	bool LoadLDT();
	CGambleProbabilityCollection* GetCollection(AwardType type);
	void SetCollection(AwardType type, CGambleProbabilityCollection* pCol);
	static CGambleProbabiltyManagerCH* Instance()
	{
		if (g_pGambleProbabilityManager == NULL)
		{
			g_pGambleProbabilityManager = new CGambleProbabiltyManagerCH;
		}
		return g_pGambleProbabilityManager;
	}
private:
	map<AwardType, CGambleProbabilityCollection*> m_mapProbability;
	static CGambleProbabiltyManagerCH* g_pGambleProbabilityManager;
};
