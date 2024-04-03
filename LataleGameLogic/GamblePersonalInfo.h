#pragma once
class CPC;
typedef struct _Gamble_Getted_Item_Personal
{
	ITEMID		itemID;
	UINT8		uCount;
	UINT32		uSetID;
}t_Gamble_Getted_Item_Personal;


extern int GAMBLE_PERSONAL_POINT;


class CGamblePersonalInfo
{
public:
	CGamblePersonalInfo(void);
	~CGamblePersonalInfo(void);

public:
	//	玩家信息
	CPC* GetPC();
	void SetPC(CPC* pParent);

	//	初始化
	void InitialInfo();

	//	设置购买步骤
	int GetBuyStep();
	int SetBuyStep(int nStep);
	
	//	重置玩家的购买步骤
	void ResetBuyStep();

	//	设置购买版本
	UINT64 GetGambleVersion();
	void SetGambleVersion(UINT64 uVersion);

	//	设置购买的索引
	UINT32	GetGambleIndex();
	int SetGambleIndex(UINT32 uIndex);

	//	设置购买的物品
	t_Gamble_Getted_Item_Personal GetItem();
	int SetItemID(t_Gamble_Getted_Item_Personal itemID);
	int GetItemLevel();
	size_t GetItemIndex();
	UINT32 GetItemSet();

	//	获取第二次的物品
	t_Gamble_Getted_Item_Personal GetItemSecond();
	int SetItemIDSecond(t_Gamble_Getted_Item_Personal itemID);
	int GetItemLevelSecond();
	size_t GetItemIndexSecond();
	UINT32 GetItemSetSecond();

	//	玩家购买次数
	UINT32 GetBuyCount();
	void  IncrementBuyCount(UINT32 uBuyNum);

	//	生成物品的ID
	int GenerateItemID(t_Gamble_Getted_Item_Personal& itemID,	UINT32 uBuyCount, bool bIsServerPoint = false);

	//	获取第二次的物品的ID
	bool GetSecondItemID(UINT8 uIndex, t_Gamble_Getted_Item_Personal& itemID);

	void OnLeaveGS(CPC *pPC);
private:
	CPC*	m_pParent;		//	玩家信息
	
	UINT64  m_GambleVersion;	//	版本信息
	UINT32  m_uIndex;			//	购买的索引
	int		m_nBuyStep;		//	0为未购买状态，
							//	1为购买状态，但没有扣费，
							//	2为购买状态，已经扣费，未生成第一次物品
							//	3为购买状态，已经扣费，已经生成第一次物品
							//	4为购买状态，已经扣费，未生成第二次物品
							//	5为购买状态，已经扣费，已经生成第二次物品
	t_Gamble_Getted_Item_Personal	m_itemID;		//	购买后生成的物品
	int		m_nItemLevel;	//	生成的物品的等级
	size_t  m_sItemIndex;	//	生成的物品的属性所在的Index
	UINT32	m_uSetID;		//	第一次物品的SETID

	UINT32	m_uBuyCount;	//	玩家购买百宝箱的总次数
	t_Gamble_Getted_Item_Personal  m_itemForShow[8];	//	用来摆设的奖励
	int		m_Index;		// 记录数组中的索引，填写摆设奖时使用
	t_Gamble_Getted_Item_Personal  m_itemIDSecond; // 玩家第二次获得的物品
	int		m_nItemLevelSecond;
	size_t  m_sItemIndexSecond;
	UINT32  m_uSetIDSecond;
};
