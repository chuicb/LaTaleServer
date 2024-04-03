#pragma once
class CPacketComposer;
class CPC;

#define GAMBLE_MAX  400
typedef struct _Gamble_Info
{
	int			nStep;		//	购买的步骤
	ITEMID		itemID;		//	购买后商品的ID
	UINT32		uSetID;		//	奖品的Set的ID
}t_Gamble_Info;

typedef struct _Gamble_Name
{
	char szName[LEN_NAME+1];
	_Gamble_Name()
	{
		memset(szName, 0, sizeof(szName));
	}
}t_Gamble_Name;

class CGambleManagerCH
{
public:
	static CGambleManagerCH* Instance()
	{
		if (!m_pInstance)
		{
			m_pInstance = new CGambleManagerCH;
		}
		return m_pInstance;
	}
	~CGambleManagerCH(void);
public:
	inline bool IsInitialized()
	{
		return m_bInitialized;
	}
	
	//	重置百宝箱信息
	inline void ResetGambleInfo()
	{
		memset(m_GambleInfo, 0, sizeof(m_GambleInfo));
		memset(m_GambleName, 0, sizeof(m_GambleName));
		m_IsGambleServerPoint = 0;
		m_bInitialized = true;
	}
	inline void RefreshGambleInfo()
	{
		memset(m_GambleInfo, 0, sizeof(m_GambleInfo));
		memset(m_GambleName, 0, sizeof(m_GambleName));
		m_IsGambleServerPoint = 0;
		m_bInitialized = false;
	}
	//	给在玩百宝箱的玩家广播消息
	void BroadcastMsg(CPacketComposer& packet);

	bool GetStatusGettedData();
	void SetStatusGettedData(bool bResult);
	bool GetDataFromMgmt();
	void Process();
public:
	//	获取对应的百宝箱信息
	int GetGambleInfo(UINT64 uGambleVersion, UINT uIndex, t_Gamble_Info& Info);
	//	设置百宝箱信息
	int SetGambleInfo(UINT64 uGambleVersion, UINT uIndex, t_Gamble_Info& Info, bool bRefreshFinished = false);
	//	设置百宝箱信息
	int UpdateGambleInfo(UINT64 uGambleVersion, UINT uIndex, t_Gamble_Info& Info);
	//	更新对应序号的物品
	int UpdateGambleItem(UINT64 uGambleVersion, UINT uIndex, ITEMID itemID, UINT32 uSetID);
	int UpdateGambleName(UINT uIndex, char szName[LEN_NAME+1]);
	//	取消购买某个物品
	int UnBuyGamble(UINT64 uGambleVersion, UINT uIndex);

	//	获取设置百宝箱的版本号
	UINT64	GetGambleVersion();
	void	SetGambleVersion(UINT64 GambleVersion);

	//	获得奖品的玩家的名字
	t_Gamble_Name	 m_GambleName[GAMBLE_MAX];

	unsigned short GetIsServerPoint();
	void SetIsServerPoint(unsigned short usServerPoint);

private:
	CGambleManagerCH(void);
	CGambleManagerCH(const CGambleManagerCH&);
	CGambleManagerCH& operator=(const CGambleManagerCH&);
	static CGambleManagerCH* m_pInstance;
private:
	bool			m_bInitialized;			//	是否已经初始化
	t_Gamble_Info	m_GambleInfo[GAMBLE_MAX];
	UINT64			m_GambleVersion;

	//	是否已经向mgmt请求过初始化数据
	bool			m_bGambleGettedData;
	unsigned short  m_IsGambleServerPoint; 

	//	管理百宝箱的玩家
public:
	bool EnterGamble(CPC* pPC);
	bool LeaveGamble(CPC* pPC);
	void OnLeaveGS(CPC* pPC);	
		
private:
	//	第一个为玩家的charID，pPC->GetCharID(),第二个为玩家的charID，pPC->GetCharID()
	//	主要用来向玩百宝箱的玩家发送百宝箱更新的数据
	map<UINT32, UINT32> m_mapGamblePCManager;
};
