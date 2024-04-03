#pragma once

#include "ItemStruct.h"
#define LEN_BEAUTY_SHOP_NAME	50
#define MAX_BEAUTY_SHOP_ITEM	2
#define MAX_BEAUTY_SHOP_REQ		2

class CBeautyShopInfo
{
public:
	CBeautyShopInfo();
	~CBeautyShopInfo();

	void Reset();
	bool IsValid();
	int  GetUseItemCount()	{ return m_iUseItemCount;}

public:
	int		m_iBeautyShopID;					//BEAUTY_SHOP.LDT::Item ID #
	int		m_iServiceType;						//BEAUTY_SHOP.LDT::ServiceType 0: 형태 1: 색깔 2: 전문
	int		m_iFigureSlotIndex;					//BEAUTY_SHOP.LDT::
	TCHAR	m_szName[LEN_BEAUTY_SHOP_NAME+1];
  	int		m_iResultValue;							//BEAUTY_SHOP.LDT::_ItemID
	int		m_iUseItemCount;
	int		m_iUseItemID[MAX_BEAUTY_SHOP_ITEM];					//BEAUTY_SHOP.LDT::_Require_Item1~2

private:

};