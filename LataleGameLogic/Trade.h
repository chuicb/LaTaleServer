#pragma once
#include "ItemStruct.h"

// 서버에서 저장용으로 사용할 구조체
typedef struct _TRADE_SLOT
{
	DBPCItem		stDBPCItem;

	CONTAINER_SLOT GetSlotInfo() { CONTAINER_SLOT stSlotInfo; stSlotInfo.ContainerType = (CONTAINER_TYPE)stDBPCItem.ContainerInfo.ContainerType; stSlotInfo.SlotIndex = (SLOT_INDEX)stDBPCItem.ContainerInfo.SlotIndex; return stSlotInfo; }

} TRADE_SLOT, *PTRADE_SLOT;

enum TRADE_STEP
{
	TRADE_STEP_NONE,	// None
#ifdef __ADD_PCTRADE
	TRADE_STEP_WAIT,	// 교환물품을 확정하고 대기하고 있는 상태
	TRADE_STEP_ALLWAIT,	// 대기완료상태 -- 이상태이후는 수락 / 거절만 가능
#endif
	TRADE_STEP_ACCEPT,	// 교환물품을 확정하고 수락한 상태
	TRADE_STEP_FINISH,	// 거래완료상태 -- 이상태이후의 거래관련 행동은 모두 무효
	TRADE_STEP_MAX		// 교환단계의 수
};

#define MAX_TRADE_SLOT 4

class CTrade
{
private:
	TRADE_STEP	m_Step;
	CHARID		m_RcvCharID;
	UINT64		m_uiMoney;
	TRADE_SLOT	m_arrItem[MAX_TRADE_SLOT];

	//20080310 mijin 캐쉬거래
	int			m_iCash;
	int			m_iMile;
	int			m_iCashComm;
	int			m_iMileComm;

public:
	void Init(CHARID RcvCharID);
	void SetStep(TRADE_STEP Step) { m_Step = Step; }
	void SetRcvCharID(CHARID RcvCharID) { m_RcvCharID = RcvCharID; }
	void SetMoney(INT64 uiMoney) { m_uiMoney = uiMoney; }
	TRADE_STEP GetStep() { return m_Step; }
	CHARID GetRcvCharID() { return m_RcvCharID; }
	UINT64 GetMoney() { return m_uiMoney; }
	TRADE_SLOT* GetItem(SLOT_INDEX SlotIndex) { if(0 > SlotIndex-1 || MAX_TRADE_SLOT < SlotIndex) return NULL; return &m_arrItem[SlotIndex-1]; }
	bool CheckBlankSlot(SLOT_INDEX SlotIndex) { if(0 > SlotIndex-1 || MAX_TRADE_SLOT < SlotIndex) return false; return 0 == m_arrItem[SlotIndex-1].stDBPCItem.ItemData.iItemID; }
	void SetItem(SLOT_INDEX SlotIndex, DBPCItem* pDBPCItem) { TRADE_SLOT* pTradeSlot = GetItem(SlotIndex); if(!pTradeSlot) return; pTradeSlot->stDBPCItem = *pDBPCItem; }
	void ClearSlot(SLOT_INDEX SlotIndex) { TRADE_SLOT* pTradeSlot = GetItem(SlotIndex); if(!pTradeSlot) return; ZeroMemory(pTradeSlot, sizeof(TRADE_SLOT)); }
	void GetCheckItemList(DBPCItem arrDBPCItem[], UINT8& byDBPCItemCnt);
	bool CheckItem(CONTAINER_SLOT* pSlotInfo);

	//20080310 mijin 캐쉬거래
	void SetCash(int iCash, int iMile) { m_iCash = iCash; m_iMile = iMile; }
	int GetCash() {return m_iCash;}
	int GetMile() {return m_iMile;}
	bool CheckCash() {return (m_iCash > 0 ? true : (m_iMile > 0 ? true : false));}
	
	//20080312 mijin 수수료
	void SetCommission(int iCashComm, int iMileComm) {m_iCashComm = iCashComm; m_iMileComm = iMileComm;}
	int GetCashComm() {return m_iCashComm;}
	int GetMileComm() {return m_iMileComm;}

public:
	CTrade(void);
	~CTrade(void);
};
