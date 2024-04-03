#pragma once

#ifndef MAX_SLOT
#define MAX_SLOT	16
#endif

typedef struct _Pet_Shop_Pos
{
	UINT	m_iStageID;
	UINT	m_iMapGroupID;
	UINT32	m_iIndunID;
	INT		m_PosX;
	INT		m_PosY;
	UINT32	m_uiRegionID;
	_Pet_Shop_Pos()
	{
		m_iStageID		= 0;
		m_iMapGroupID	= 0;
		m_iIndunID		= 0;
		m_PosX			= 0;
		m_PosY			= 0;
		m_uiRegionID	= 0;
	}
}t_Pet_Shop_Pos;

typedef struct _Pet_Shop_Frame
{
	char szShopName[LEN_NAME + 1];
	int nStyleType;
}t_Pet_Shop_Frame;

class CPetShop : public CBaseEntity
{
public:
	CPetShop(void);
	~CPetShop(void);

	void ReSet();

public:	//	位置
	t_Pet_Shop_Pos GetShopPos();
	void SetShopPos(t_Pet_Shop_Pos& shopPos);

	t_Pet_Shop_Frame GetShopFram();
	void SetShopFrame(t_Pet_Shop_Frame& Frame);
	
public:	//	主人
	void SetUserID(USERID uID);
	USERID GetUserID();
	void SetCharID(CHARID charID);
	CHARID GetCharID();
	void SetItemNo(ITEMNO itemNo);
	ITEMNO GetItemNo();

	void SetPetItemID(ITEMID itemID);
	void SetPetLevel(int nLevel);
	ITEMID GetPetItemID();
	int GetPetLevel();

	int GetCurSSP();
	void SetCurSSP(int nSSP);

	void SetShopDeduceTime(time_t time_d);
	time_t GetShopDeduceTime();

	void SetPetName (char m_szPetName[LEN_NAME]);
	void SetCharName(char m_szCharName[LEN_NAME]);
public:	//	物品
	bool AddShopItem (FM_VIEWITEM& item, UINT8 uIndex);
	bool RemoveShopItem(UINT8 uIndex);
	bool UpdateShopItem(FM_VIEWITEM& item, UINT8 uIndex);
	bool SetShopItems(FM_VIEWITEM item[], UINT8 uItemCount);
	bool GetShopItems(FM_VIEWITEM item[MAX_SLOT]);
	bool GetShopItem(FM_VIEWITEM& item, UINT8 uIndex);
	bool UpdateSelledFlag(UINT8 uIndex);
	bool GetSelledFlag(UINT8 uIndex, bool& bSelledFlag);

	
public:
	bool EnterMap();
	void LeaveMap();

	virtual void Process(const float& fElapsedTime);
	virtual void SendSynchPacket(CSessionContext* pSessionContext,const PACKETID& packetID);

	bool MakePacket(PACKETID packetID,CPacketComposer& packet);
public:
	void BroadCastMsg(CPacketComposer& packet);
	bool EnterShop(CHARID charID);
	bool LeaveShop(CHARID charID);
public:
	//	宠物喊话
	void Shout(char szContent[50]);
private:	
	t_Pet_Shop_Pos m_ShopPos;
	t_Pet_Shop_Frame m_ShopFrame;
private:	
	vector<CHARID> m_vecBuyers;

	FM_VIEWITEM	m_ShopItems[MAX_SLOT];
	bool   m_SelledFlag[MAX_SLOT];
	UINT8  m_itemCount;
	USERID m_userID;
	CHARID m_charID;
	ITEMNO m_itemNo;
	//	摆摊的宠物的物品ID号和等级
	ITEMID m_petitemID;
	int	   m_petLevel;
	time_t	m_timeShopDeductSsp;

	int    m_nCurSSP;			//	当前的SSP值，用来做判断用，收到数据库更新时，更新该数据

	char m_szPetName[LEN_NAME];
	char m_szCharName[LEN_NAME];
};
