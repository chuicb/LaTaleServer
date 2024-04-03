#pragma once


//	快速购买的商品的信息
typedef struct _QuickBuyInfo
{
	int  m_iPackageID;			//	商城的ID
	int  m_nLevel;				//	玩家的等级
	int  m_nOrder;				//	摆放的位置
}t_QuickBuyInfo;

//	温胜名 快速购买，2008－8－26
class CQuickBuyInfoList
{
public:
	~CQuickBuyInfoList(void);
public:
	//	加载快速购买的物品信息
	bool LoadLDT();

	bool SetQuickBuyInfo(t_QuickBuyInfo info);

	bool GetQuickBuyListInfo(int nLevel, vector<t_QuickBuyInfo>& vecInfo);

	static CQuickBuyInfoList* GetInstance()
	{
		if (m_pQuickBuyInfo == NULL)
		{
			m_pQuickBuyInfo = new CQuickBuyInfoList;
		}
		return m_pQuickBuyInfo;
	}
#ifdef _DEBUG
	void Dump();
#endif
private:
	//	快速购买的物品的信息
	vector<t_QuickBuyInfo> m_VecQuickBuyInfoList;
	
private:
	CQuickBuyInfoList(void);
	static CQuickBuyInfoList* m_pQuickBuyInfo;
	CQuickBuyInfoList(const CQuickBuyInfoList&);
	CQuickBuyInfoList& operator=(const CQuickBuyInfoList&);
};


#define GetQuickBuyInfoList() (CQuickBuyInfoList::GetInstance())