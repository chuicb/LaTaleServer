#pragma once 

#include "Item.h"
#include "PacketID.h"
#include "ItemStruct.h"
#include "ItemManager.h"
#include "LTAutoPtr2.h"

class CCharacter;

#ifdef _NEW_CONTAINER_SLOT
#define MAX_CONTAINER_SLOT ( 120 + SLOT_START_INDEX ) // 
#else
#define MAX_CONTAINER_SLOT ( 80 + SLOT_START_INDEX ) // 
#endif

// ÀÌµ¿ Á¦¾à »çÇ×
enum CONTAINER_AVAILABLE
{
	CONTAINER_AVAILABLE_NULL,
	CONTAINER_AVAILABLE_SELL, // Ãß°¡.
	CONTAINER_AVAILABLE_TRADE,
	CONTAINER_AVAILABLE_DESTROY,
	CONTAINER_AVAILABLE_STORAGE,
	CONTAINER_AVAILABLE_MAX,
};

#define MAX_CONTAINER_NAME 40


typedef struct _CONTAINER_INFO
{
	CONTAINER_KIND  Kind;
	char			szName[MAX_CONTAINER_NAME];
	UINT8			iSlotCount;
} CONTAINER_INFO;

const CONTAINER_INFO	ContainerInfo[CONTAINER_MAX] =
{
	{CONTAINER_INVENTORY,	"INVENTORY_EQUIP",		DEFAULT_MAX_INVENTORY_SIZE			}, 	// Inventory
	{CONTAINER_INVENTORY,	"INVENTORY_CONSUME",	DEFAULT_MAX_INVENTORY_SIZE			},	// Inventory
	{CONTAINER_INVENTORY,	"INVENTORY_ETC",		DEFAULT_MAX_INVENTORY_SIZE			},	// Inventory
	{CONTAINER_INVENTORY,	"INVENTORY_EVENT",		DEFAULT_MAX_INVENTORY_SIZE			},	// Inventory
	{CONTAINER_INVENTORY,	"INVENTORY_PET",		MAX_INVENTORY_PET_SIZE				},	// Inventory
	{CONTAINER_INVENTORY,	"INVENTORY_HOUSING",	DEFAULT_MAX_INVENTORY_SIZE			},	// Inventory
	{CONTAINER_FIGURE,	 	"FIGURE_EQUIP",			MAX_EQUIP_SIZE						}, 	// Figure
	{CONTAINER_FIGURE,	 	"FIGURE_FASHION",		MAX_FASHION_SIZE					}, 	// Figure
	{CONTAINER_FIGURE,	 	"FIGURE_BASIC",			MAX_FIGURE_SIZE						}, 	// Figure
	{CONTAINER_STORAGE,	 	"CONTAINER_STORAGE",	DEFAULT_MAX_STORAGE_SIZE			},	// Storage / bank
	{CONTAINER_STORAGE,	 	"CONTAINER_CASHSHOP",	DEFAULT_MAX_INVENTORY_CASH_SIZE		},	// CashShop 
	{CONTAINER_FIGURE,		"FIGURE_PET",			MAX_PET_SIZE						}, 	// Figure
	{CONTAINER_FIGURE,		"FIGURE_WARE",			0									}, 	// Figure
	{CONTAINER_FIGURE,		"FIGURE_EFFECT",		MAX_EFFECT_SIZE						}, 	// Figure
	// Ãß°¡»çÇ×Àº ¿©±â¿¡. {FIGURE_PET/FIGURE_BASIC}
};

class CContainer 
{
public:
	CContainer();
	CContainer(CONTAINER_TYPE ContainerType );
	CContainer(CONTAINER_TYPE ContainerType, UINT8 iTotalSlot,char *szName,CONTAINER_KIND ConainerKind);
	~CContainer();

	//////////////////////////////////////////////////////////////////
	//	¿ÜºÎ

	// °¡´ÉÇÑ À§Ä¡¸¦ ¾ò´Â´Ù.
	virtual bool		Add(UINT8 iDestSlot, CItem *pItem);
	virtual ITEMNO		Del(UINT8 iSlot);	// ¸®½ºÆ®¿¡¼­ Á¦°Å// ÇØ´ç½½·ÔÀ» °¡¿ë°ø°£À¸·Î µ¹·ÁÁØ´Ù.
	void Set(UINT8 iDestSlot, ITEMNO iItemNo);
	ITEMNO				GetItemNo(UINT8 iSlot); 

	virtual UINT8		GetValidSlot(ITEMID iItemID , UINT8 iCount);
	UINT8				GetEmptySlot();  

	//	½«slotµÄÊ£Óà¿ØÖÆÎ»ÖÃÉÏÎïÆ·ÊýÁ¿£¬±íÊ¾¸ÃÎ»ÖÃÒÑ¾­±»Õ¼ÓÃ£¬ÓÃÀ´½áËãÉÌµê	
	UINT8				GetEmptySlotForCircle();
	void				ClearEmptySlotForCircle();

	UINT8				GetEmptySlotCount();
	void				SetEnableStatus(UINT8 iSlot) { m_bEnabledStatus[iSlot] = true;}
	void				SetDisableStatus(UINT8 iSlot) { m_bEnabledStatus[iSlot] = false;}
	bool				CheckEnabledStatus(UINT8 iSlot) { return m_bEnabledStatus[iSlot] ;}
	bool				CheckSlotItem(UINT8 iSlot, ITEM *pItem);
	bool				CheckSlotItemNO(UINT8 iSlot, ITEMNO iItemNo);

	virtual void		Reset();
	virtual bool		RemoveSlotItem(UINT8 iSlot);
	virtual INT32		Trash(const UINT8 iSlot, int iCount); 

	virtual bool		MakeITEM(const UINT8 iSlot,ITEM &tItem);  
	virtual bool		MakeSlotInfo(const UINT8 iSlot,CONTAINER_ITEM *tContainerItem);
	virtual bool		MakeSlotInfoDBData(const UINT8 iSlot, DBPCItem *tContainerItem);
	virtual	void		MakeInfo(CONTAINER_SLOT_INFO &tContainterSlotInfo); // ÄÁÅ×ÀÌ³Ê ½½·Ô È®Àå Á¤º¸

	virtual int			AddItem( CItem *pItem, UINT8 iDest=ANYWHERE);


	// ÇöÀçÀÇ ¾ÆÀÌÅÛÀÌ iSlotÀÇ À§Ä¡·Î ÀÌµ¿ µÊÀ¸·Î ÀÎÇØ ÇØ´ç ÄÁÅ×ÀÌ³Ê¿¡¼­ Á¦°Å µÇ¾î¾ßÇÒ ½½·ÔÀÇ ¹øÈ£.
	virtual UINT8		GetTakeOffSlot(UINT8 iSlot ) 	;
	virtual bool		SetTakeOffSlot(UINT8 iTargetSlot, UINT8 iSlotValue) ;
	virtual int			AddSlotCount(UINT8 iSlot, int iCount);

	virtual bool		IsValidSlot(UINT8 iSlot); // ÀÎµ¦½º ¹üÀ§ Ã¼Å©
	virtual CItem*		GetSlotItem(UINT8 iSlot);
	bool CheckAvailable(CONTAINER_AVAILABLE eAvailable);
	
	virtual UINT8		FindSlotByRemainStackCount(ITEMID iItemID, UINT8 iCount);

	virtual UINT8		GetMaxSlot()	;
	virtual UINT8		GetTotalSlot()	;
	
	void				Debug();
	virtual bool		Init(CONTAINER_TYPE Type, UINT8 iTotalslot, char *szName,CONTAINER_KIND ConainerKind);
	virtual CItem*		GetValidSlotItem(UINT8 iSlot); // ½½·Ô ÀÎµ¦½º À¯È¿°Ë»ç
	
	bool				IsEmpty(UINT8 iSlot);
	virtual bool		IsEffectSlot(UINT8 /* iSlot */);

	// 2005.09.30 dhpark
	bool				CheckHaveItem(ITEMID ItemID, UINT8 uiStackCount, UINT8 uiMaxDivideItem = 0); // ¾ÆÀÌÅÛÀÌ ¼ö·®¸¸Å­ Á¸ÀçÇÏ´ÂÁö °Ë»ç
	// 2005.10.05 dhpark
	bool				MakeHaveItem2TrashItem(ITEMID ItemID, UINT8 uiStackCount, int* pItemCnt, TRASH_ITEM* pTrashItem, UINT8 uiMaxDivideItem);

	//mijin ¿þµù¾ÆÀÌÅÛ Ã¼Å©
	bool				CheckHaveWeddingItem(ITEMID ItemID);
	bool				CheckHaveWeddingItemSlot(UINT8 iSlot);

	// 
	// °ø°³ µÇ¾îµµ ¹«°üÇÑ ¸É¹ö.
	//

	UINT8 ReserveSlot(ITEMID iItemID, int iCount);

	CONTAINER_TYPE	m_ContainerType; // ID 
	CONTAINER_KIND  m_ContainerKind; // ±â´É¼º ºÐ·ù
	
	//virtual bool Change(UINT8 iSrcSlot, CContainer *pTargetConainter, UINT8 iDestSlot);
	void Destroy();


	//////////////////////////////////////////////////////////////////////////
	//
	// Member Function

	bool IsInvalid();
	
	virtual bool		AvailableSlotChange(CContainer *pTargetContainer, UINT8 iSrc, UINT8 iDest) ; // ÃÖ»óÀ§
	virtual bool		AvailableMoveToContainer(CContainer *pTargetContainer ) ; // ÄÁÅ×ÀÌ³Ê ¼Ó¼º Ã¼Å©
	virtual bool		AvailableItemIn(CItem *pItem, UINT8 iSlot);
	virtual bool		AvailableSlotChangeInSelf(UINT8 /*iSrc*/, UINT8 /*iDest*/);	// ÀÎº¥±âÁØÀÌ¹Ç·Î ½½¶ùº¯°æ °¡´É.
	virtual bool		AvailableAddCount(UINT8 iSlot, ITEMID iItemID, UINT8 iCount);
	bool				ExtendSlot(UINT8 iOptionalCount);
	bool				SetSlotInfo(UINT8 iTotalCount);
	bool				InitReservedCount();
	virtual UINT8		GetSetItemCount(int /*iSetID*/) { return 0;}



	// Basic
	
	char			m_ContainerName[MAX_CONTAINER_NAME + 1];
	bool			CheckExtendedFlag(); // È®Àå °¡´ÉÀÌ¸é : true, ¾Æ´Ï¶ó¸é false

private:

	UINT64			m_ItemList[MAX_CONTAINER_SLOT];		// º¸À¯ ½½·ÔÀÇ ¹è¿­. ºó ½½·Ô == NULL
	UINT8			m_TakeOffSlot[MAX_CONTAINER_SLOT];	// ÀåºñÃ¢¿¡¼­ ÀÌ¿ë. 
	bool			m_bEnabledStatus[MAX_CONTAINER_SLOT];// ÀåÂø È¿°ú ÄÑÁ® ÀÖ´ÂÁö ²¨Á® ÀÖ´ÂÁö ÀÌ¿ë. 
														// ¾ÆÀÌÅÛ ÀåÂø½Ã ¿¬°üµÇ¾î ÀåÂøÇØÁ¦ µÇ¾î¾ß ÇÏ´Â °æ¿ì¸¦ Ã¼Å©ÇØµÒ.

	UINT8			m_ReservedCount[MAX_CONTAINER_SLOT];// ½½·Ô¿¡ ¿¹¾à Á¤º¸°¡ ¼¼ÆÃµÊ. ÇØ´ç ½½·Ô°ªÀÌ 1ÀÌ¸é ¿¹¾àµÈ ½½·ÔÀÓ.

	bool			m_bUsedReservedForCircle;
	UINT8			m_ReservedForCircle[MAX_CONTAINER_SLOT];	//	¼ì²éEMPTYÊÇ·ñÒÑ¾­±»Õ¼ÓÃ¹ýÁË

	UINT8			m_iTotalSlot;		// ÄÁÅ×ÀÌ³ÊÀÇ º¸À¯ ½½·Ô ÃÑ¼ö
	UINT8			m_iLastSlot;		// ¹è¿­ÀÇ ¸¶Áö¸· Ã·ÀÚ (1 based index)

	// Index Section
	// ºó½½·Ô°ü¸®
	//
	bool			m_bExtendedSlot;		// È®Àå °¡´ÉÇÑ ÄÁÅ×ÀÌ³ÊÀÎÁ¦ Ã¼Å©.

protected:

	void SetExtendedFlag(bool bExtendable); // È®Àå °¡´ÉÀÌ¸é : true, ¾Æ´Ï¶ó¸é false

	CItem* GetItem(UINT8 iDestSlot);
	bool m_bAvailables[CONTAINER_AVAILABLE_MAX];

};
//////////////////////////////////////////////////////////////////////////
// Ã¢°í
//

class CStorageContainer : public CContainer
{
public:
	CStorageContainer(){;}
	CStorageContainer(CONTAINER_TYPE ContainerType );
	~CStorageContainer(){ Destroy(); }

	// Ã¢°í´Â Ã¢°í¿¡ µé¾î¿Ã¼öÀÖ´Â ¾ÆÀÌÅÛ¸¸ °¡´É
	bool AvailableItemIn(CItem *pItem, UINT8 /*iDestSlot*/);
};

//////////////////////////////////////////////////////////////////////////
//
//	ÀåÂø
//

class CFigureContainer : public CContainer
{
public:
	CFigureContainer(){;}
	CFigureContainer(CONTAINER_TYPE ContainerType);
	~CFigureContainer(){ Destroy();}

	// ¼¼Æ®¾ÆÀÌÅÛ
	UINT8	GetSetItemCount(int iSetID);// { return 0;}

	// ÇØ´ç ½½·ÔÀ» ¸µÅ©ÇÏ°í ÀÖÀ½
	// ¿ì¼± ¼øÀ§¸¦ ¹Ù²Ù¸é ¿©±â¸¸ ¹Ù²ñ.

	bool Init(CONTAINER_TYPE ContainerType, UINT8 iTotalSlot, char *szName, CONTAINER_KIND ContainerKind);
	bool AvailableItemIn(CItem *pItem, UINT8 iDestSlot);

	// ÀÌ¹Ì Á¸ÀçÇÏ´Â ¾ÆÀÌÅÛ¿¡ Ä«¿îÆ®¸¦ Ãß°¡ÇÏ´Â°Ô °¡´ÉÇÑ°¡.
	bool	AvailableAddCount(UINT8 /*iSlot*/, ITEMID /*iItemID*/, UINT8 /*iCount*/);

	// ÄÁÅ×ÀÌ³Ê³»¿¡¼­ ÇØ´ç½º¶ù±³Ã¼°¡ °¡´É ÇÑ°¡.
	virtual bool	AvailableSlotChangeInSelf(UINT8 /*iSrcSlot*/, UINT8 /*iDestSlot*/);

	// ÄÁÅ×ÀÌ³Ê³»¿¡¼­ Instance »ý¼ºÀÌ °¡´ÉÇÑ°¡.
	//bool	AvailableItemInstanceCreate();

	bool Add(UINT8 iDestSlot, CItem *pItem); // ³ª´²¼­ ÇÏ³ªÀÇ ÀÎ½ºÅÏ½º¸¦ ¹Ì¸® ¸¸µé¾î µé¾î¿Â´Ù.

	// ¹è¿­ÀÇ ÀÎµ¦½º ¹× °¢Á¾ À¯È¿¼º °Ë»ç¸¦ ÇÏ°í Ãß°¡
	ITEMNO Del(UINT8 iDestSlot);

	virtual bool	IsEffectSlot(UINT8 /* iSlot */);
};

//////////////////////////////////////////////////////////////////////////
//
//  ÀüÅõ ÀåºñÃ¢
//

class CEquipContainer : public CFigureContainer
{
public:
	CEquipContainer(){;}
	CEquipContainer(CONTAINER_TYPE ContainerType );
	~CEquipContainer(){ Destroy();;}


	void Reset();

	// Weapon Set Slot
	UINT8	GetEnableSet() ; 

	//
	void ToggleWeaponSet(UINT8 &iEnableWeapon, UINT8 &iEnableBuckler);

	bool IsEffectSlot(UINT8 iSlot );

	CItem* GetBuckler();	
	CItem* GetWeapon();
	UINT8 GetEnableBucklerSlot();	
	UINT8 GetEnableWeaponSlot();

private:
	UINT8 m_iSetSlot[2][WEAPON_SET_MAX];
	UINT8 m_iEnableWeaponSet ; // 0: 13,14 1:15,16


};

//////////////////////////////////////////////////////////////////////////
// Ã¢°í
//

class CCashContainer : public CContainer
{
public:
	CCashContainer(){;}
	CCashContainer(CONTAINER_TYPE ContainerType );
	~CCashContainer(){ Destroy(); }

	// Ã¢°í´Â Ã¢°í¿¡ µé¾î¿Ã¼öÀÖ´Â ¾ÆÀÌÅÛ¸¸ °¡´É
	bool AvailableItemIn(CItem *pItem, UINT8 /*iDestSlot*/);
};

#include "Container.inl"

