#pragma once
#include "GlobalSys.h"

//	百宝箱，2008－9－2，温胜名
typedef struct _Gamble_Struct
{
	int		nBuyStep;	//	购买的阶段，0未被购买，1为已经购买，但是没有更新物品，2为已经购买并且已经更新物品信息
	ITEMID	itemID;		//	已经购买之后的itemID
	UINT32  SetID;		//	奖品的类别ID
	_Gamble_Struct()
	{
		nBuyStep	= 0;
		itemID		= 0;
		SetID		= 0;
	}
}t_Gamble_Struct;

typedef struct _Gamble_Name
{
	char szName[LEN_NAME+1];
	_Gamble_Name()
	{
		memset(szName, 0, sizeof(szName));
	}
}t_Gamble_Name;
//	可以购买的最大个数
#define GAMBLE_MAX  400


extern int GAMBLE_SERVER_POINT_NUM;

class CGambleManager
{
public:
	static CGambleManager* Instance()
	{
		if (m_pInstance == NULL)
		{
			m_pInstance = new CGambleManager;
		}
		return m_pInstance;
	}

	~CGambleManager(void);

	//	查看是否需要刷新,如果刷新，向各个GS发送刷新的消息
	void Process();

public:
	//	初始化百宝箱
	bool InitialGamble();
	//	刷新百宝箱
	bool RefreshGamble();
	//	是否需要刷新百宝箱
	bool NeedRefresh();
public:
	//	购买的索引号
	int BuyItem(UINT uIndex, UINT64 uGambleVersion, bool& bIsServerBuyFlag);
	//	购买后更新对应的物品
	int UpdateBuyItem(UINT uIndex, ITEMID itemID, UINT32 uSetID);

	//	更新获得物品的玩家的名字
	int UpdateBuyName(UINT uIndex, char szName[LEN_NAME + 1]);

	//	更新购买的状态, 玩家取消购买百宝箱
	int ResetBuyStep(UINT uIndex);

	//	获取对应Index的GambleStatus
	bool GetGambleStatus(UINT uIndex, t_Gamble_Struct& status);
	//	获取百宝箱的总的个数
	UINT GetGambleCount();

	//	获取当前百宝箱的序列号
	UINT64 GetGambleVersion();

	//	获得奖品的玩家的名字
	t_Gamble_Name	 m_GambleName[GAMBLE_MAX];

private:
	static CGambleManager* m_pInstance;

	CGambleManager(void);
	CGambleManager(const CGambleManager&);
	CGambleManager& operator=(const CGambleManager&);
	//	所有的百宝箱信息
	t_Gamble_Struct  m_gambleAll[GAMBLE_MAX];
	//	已经购买的次数
	UINT			 m_uBuyedCount;
	//	最后一次购买的时间
	time_t			 m_timeLastBuy;
	//	当前百宝箱的序列号，服务器刚启动时，百宝箱的序列号为1，每刷新一次，百宝箱的序列号加1
	UINT64			 m_uSequenceID;
	//	每天18点更新
	time_t			 m_timeUpdate;    
};
