#pragma once

#ifdef __NEW_ITEM_PROC
#else

#include "PacketID.h"

class CPC;
class CLootingBag;

class CItemProc
{
public:

	CItemProc();
/*	
	CIOCPThread *m_pThread;
	CItemProc(CIOCPThread *tThread)
	{
		m_pThread = tThread;
	}
*/
	~CItemProc();


public:
	bool Init(){return true;}

	static CItemProc* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CItemProc;
		}
		return m_pInstance;
	}

private:
	static CItemProc* m_pInstance;

	CItemProc(const CItemProc&);					// 복사본 생성 방지
	CItemProc& operator=(const CItemProc&);		// 대입에 의한 생성 방지


public:

	#define MAX_TRASH 4 // 아이템 사용/팔기/거래등에 의해서 한번에 만들어 질수 있는 최대 TRASH_ITEM 갯수. 현재는 유저간 거래가 가장 많다.

	
	bool IsEquipProc(CONTAINER_TYPE ContainerType);

	// Packet 보내기
	void SendPacket_ALARM			( CPC *pc,		const EXCEPTION_CODE iCode			);
	void SendPacket_CONTAINER_INFO	( CPC *pc,		CONTAINER_ITEM *					);
	void SendPacket_CONTAINER_INFOS	( CPC *pc,		CONTAINER_ITEM_LIST *pList			);
	void SendPacket_CHANGE_SLOT		( CPC *pc,		CHANGE_SLOT *tSlotItem				);
	void SendPacket_TRASH			( CPC *pc,		UINT8 iNumOfTrashItem, TRASH_ITEM pTrashItem[]);
	void SendPacket_FIGURE_INFOS	( CPC *pc,		CONTAINER_ITEM_LIST *pItemList		);
	void SendPacket_LOOTING			( CPC *pc,		GU_ID iBagID,UINT8,LOOTING_ITEM *pLootingItem	);
	void SendToggleWeaponSet		( CPC *pc, UINT8 iActiveWeaponSet);
	bool SendContainerSlotItemInfo	( CPC *pc,CONTAINER_TYPE ContainerType, UINT8 iSlot);


	//////////////////////////////////////////////////////////////////////////
	//
	// Logical 영역
	//
	// 

	// Worker Thread 에서 호출함.
	//
	void Test(CPC *pc);
	void MakeFigurePacket	( CPC *pc, CPacketComposer &);
	void MakeFigureInfo		( CPC *pPC, CONTAINER_ITEM_LIST &tFigureList );
	void InitItems			( CPC *pc );
	void Looting			( CPC *pc, CLootingBag *pLootingBag, UINT8 iNumOfLootingItem, LOOTING_ITEM *tLootingItem);
	int	 Trash				( CPC *pc, TRASH_ITEM *tTrashItem);
	bool ChangeSlot			( CPC *pc, CHANGE_SLOT *tChangeSlot);
	void DivideItem			( CPC *pc, CHANGE_SLOT *tChangeSlot);
	int  CreateItem			( CPC *pc, CONTAINER_TYPE ContainerType, ITEM &rItem, ITEM_CREATE_TYPE ItemCreatType );
	int  UseItem			( CPC *pc, CCharacter *pTargetChar, CONTAINER_SLOT &ContainerSlot); // 소비 아이템
	void EquipProc			( CPC *pPC,CHANGE_SLOT *tChangeInfo);
	void ToggleWeaponSet	( CPC *pc );
	bool ReqContainerInfos(CPC *pPC /* 요청자 */, CPC *pTargetPC, CONTAINER_TYPE iTargetContainer);
	bool ReqFigureInfos(CPC *pReqPC /* 요청자 */, CPC *pPC, INT8 iNumOfContainer , CONTAINER_TYPE iTargetContainer[]);
	
	bool Effect(CItem *pItem, CCharacter *pPC, bool bOn = true);
	bool AvailableMoveItemsToOtherPlayer( CPC *pSrcPC,UINT8 iSrcNumOfContainerSlot, CONTAINER_SLOT tSrcContainerSlot[], CPC *pDestPC);
	void MoveItemsToEmptySlot(CPC *pSrcPC,UINT8 iSrcNumOfContainerSlot, CONTAINER_SLOT tSrcContainerSlot[], CPC *pDestPC);
	bool  ChangeSlotPC2PC	( CPC *pPC1,UINT8 iNumOfContainerSlot1, CONTAINER_SLOT tChangeSlot1[], 
							  CPC *pPC2,UINT8 iNumOfContainerSlot2, CONTAINER_SLOT tChangeSlot2[] ); // pc 간 복수개의 아이템을 교환하고 싶을때.. 

	void SendFigureInfo(CPC *pPC);
	void SendEquip(CPC *pPC, CHANGE_SLOT *tChangeInfo, ITEMID tItemID);
};

#define GetItemProc()	(CItemProc::GetInstance())

#endif