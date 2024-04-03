#pragma once

#include "ItemStruct.h"
#define MAX_CASHSHOP_TRADE_ITEM 8
#define LEN_COUPON_CODE		30



// 2008－8－18 温胜名  直接使用点卷购买游戏功能后，数据结构包
enum DIRECT_BUY_DOING_NUM
{
	DOING_NOTHING = 0,				//  不做任何事情
	DOING_BROADCAST_MSG,			//	广播消息
	DOING_BUY_GAMBLE_FIRST,			//	第一次购买		//	2008-9-17 温胜名
	DOING_BUY_GAMBLE_SECOND,		//	第二次购买		//	2008-9-17 温胜名
	DOING_MAX,						//	事务的最大的ID号
};

typedef struct _CASH_DIRECT_BUY_DOING
{
	DIRECT_BUY_DOING_NUM	enumDoingType;					// 需要处理的事务的类型
	UINT					uFollowingDataLen;				// 事务内容的长度
	DWORD					dwReserved;						// 保留使用
}t_Cash_Direct_Buy_Doing;

typedef struct _CASH_ITEM
{
	ITEM_DATA Item;
	int	 iPriceRate;
	_CASH_ITEM()
	{
		ZeroMemory(&Item, sizeof(ITEM_DATA));
		iPriceRate = 0;
	}

} CASH_ITEM, *PCASH_ITEM;

class CCashShopInfo
{
public:
	CCashShopInfo();
	~CCashShopInfo();
	
	void Reset();
	bool IsValid();
	bool CheckInfo(int iCashPrice, int iSalePrice, int iMaxOz, int iMaxMileage);
	int CheckPrice(int iBuyOz, int iBuyMileage);
	bool SetItems(CASH_ITEM &tCashItem);
	void  GetItem(CASHITEM& stDestCashItem, const CASH_ITEM& stSrcCashItem, const int iBuyOz, const int iBuyMileage);
	int	 GetItems(CASHITEM tCashItem[], const int iBuyPrice, const int iBuyMileage);
	int	 GetItems(PRESENT_CASHITEM tCashItem[], const int iBuyPrice, const int iBuyMileage);
	
public:

	int  m_iPackageID;
	bool m_bEnable;

	TCHAR m_szName[MAX_ITEM_NAME+1];//_Name
	int	 m_iSalePrice;
	int	 m_iCashPrice; // 魄概啊
	int  m_iMaxOz; // OzRate
	int  m_iMaxMileage;
	int  m_iMinMileage;

	int  m_iItemCount;
	int	 m_iTotalPriceRate; // 酒捞袍 醚厚啦啊
	CASH_ITEM m_Items[MAX_CASHSHOP_TRADE_ITEM];

private:

};