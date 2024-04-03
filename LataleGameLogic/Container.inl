inline
UINT8		CContainer::GetTakeOffSlot(UINT8 iSlot ) 	
{ 
	return m_TakeOffSlot[iSlot]; 
}

inline
bool		CContainer::SetTakeOffSlot(UINT8 iTargetSlot, UINT8 iSlotValue) 
{
	if(!IsValidSlot(iTargetSlot)) return false;
	m_TakeOffSlot[iTargetSlot]= iSlotValue;
	return true;
}

inline
CItem*		CContainer::GetSlotItem(UINT8 iSlot) 
{ 
	return GetItem(iSlot);
}

inline
UINT8		CContainer::GetMaxSlot()	
{ 
	return m_iLastSlot;
} // 최대

inline
UINT8		CContainer::GetTotalSlot()	
{ 
	return m_iTotalSlot - SLOT_START_INDEX;
} // 갯수

inline
bool		CContainer::IsEffectSlot(UINT8 /* iSlot */)
{ 
	return false;
} 

inline
bool		CContainer::AvailableSlotChangeInSelf(UINT8 /*iSrcSlot*/, UINT8 /*iDestSlot*/)	
{ 
	return true;
}	// 인벤기준이므로 슬랏변경 가능.

//inline
//bool		CContainer::AvailableItemInstanceCreate()							
//{ 
//	return true;
//}
inline
bool		CContainer::SetSlotInfo(UINT8 iTotalCount)	
{ 
	if( MAX_CONTAINER_SLOT < iTotalCount + SLOT_START_INDEX)
	{
		SC_ERROR("DEFAULT SIZE OVER MAX_CONTAINER_SLOT\n");	
		return false;
	}

	m_iTotalSlot = iTotalCount + SLOT_START_INDEX;
	m_iLastSlot = m_iTotalSlot - SLOT_START_INDEX;
	return true;
}

inline
bool CContainer::CheckExtendedFlag() // 확장 가능이면 : true, 아니라면 false
{
	return m_bExtendedSlot;
}

inline
void CContainer::Set(UINT8 iDestSlot, ITEMNO iItemNo)
{
	m_ItemList[iDestSlot] = iItemNo;
}

inline
void CContainer::SetExtendedFlag(bool bExtendable) // 확장 가능이면 : true, 아니라면 false
{
	m_bExtendedSlot = bExtendable;
}


inline
CItem* CContainer::GetItem(UINT8 iDestSlot)
{
	//if(iDestSlot > GetMaxSlot())  return NULL;
	if(!IsValidSlot(iDestSlot)) return NULL;
	if(!m_ItemList[iDestSlot]) return NULL;

	CItem *pItem = GetItemManager()->Find(m_ItemList[iDestSlot]);
	return pItem;
}

inline
UINT8 CContainer::ReserveSlot(ITEMID iItemID, int iCount)
{
	UINT8 iSlot = GetValidSlot(iItemID, (UINT8)iCount);

	// 기존 예약된 카운트에다가 입력될 카운팅을 넣는다.
	m_ReservedCount[iSlot] = m_ReservedCount[iSlot] + static_cast<UINT8>(iCount);
	return iSlot;
}
inline
bool CContainer::RemoveSlotItem(UINT8 iSlot)
{
	// 메모리까지 정리
	ITEMNO iItemNo = Del(iSlot);			
	//if(pItem->GetItemNo()) GetTimerQueue64()->KillTimer((UINT64)pItem->GetItemNo());
	GetItemManager()->Release(iItemNo);
	return true;
}

inline
bool CContainer::Add(UINT8 iDestSlot, CItem *pItem) // 나눠서 하나의 인스턴스를 미리 만들어 들어온다.
{

	if( !GetItemNo(iDestSlot) ) // 아무것도 없는 상태의 슬롯에
	{
		if(pItem)
			Set(iDestSlot,pItem->GetItemNo());
		else
			Set(iDestSlot, 0);

		return true;
	}
	else 
		return false;

}

// pc 마다 리셋 될 정보들
inline
void CContainer::Reset()
{
	ZeroMemory(m_ItemList,sizeof(ITEMNO)*MAX_CONTAINER_SLOT);
	ZeroMemory(m_TakeOffSlot,sizeof(UINT8)*MAX_CONTAINER_SLOT);
	ZeroMemory(m_bEnabledStatus,sizeof(bool)*MAX_CONTAINER_SLOT);

	InitReservedCount();

	// 디폴트 갯수로 만든다
	if(!SetSlotInfo(ContainerInfo[m_ContainerType].iSlotCount))
	{
		assert(false && "default size over");
	}
}

//////////////////////////////////////////////////////////////////////////
// 창고
//

inline
CStorageContainer::CStorageContainer(CONTAINER_TYPE ContainerType )
{
	Init(	ContainerType, 
			ContainerInfo[ContainerType].iSlotCount, 
			(char*)ContainerInfo[ContainerType].szName,ContainerInfo[ContainerType].Kind );
}


// 창고는 창고에 들어올수있는 아이템만 가능
inline
bool CStorageContainer::AvailableItemIn(CItem *pItem, UINT8 /*iDestSlot*/)
{
	if(!pItem) return false;
	CItemInfo *pInfo = GetItemInfoManager()->GetInfo(pItem->GetItemID());
	if(!pInfo) return false;
//	if(pInfo->m_iTimeType > 0) return false;

	if(!pInfo->CheckAvailable(ITEM_AVAILABLE_STORAGE))	return false;

	return true;
}


//////////////////////////////////////////////////////////////////////////
//
//	장착
//
inline
CFigureContainer::CFigureContainer(CONTAINER_TYPE ContainerType)
{
	Init(	ContainerType, 
			ContainerInfo[ContainerType].iSlotCount, 
			(char*)ContainerInfo[ContainerType].szName,ContainerInfo[ContainerType].Kind );
}

inline
bool CFigureContainer::Init(CONTAINER_TYPE ContainerType, UINT8 iTotalSlot, char *szName, CONTAINER_KIND ContainerKind)
{
	if(CContainer::Init(ContainerType, iTotalSlot, szName,ContainerKind))
	{
		SetExtendedFlag(false);
		// 창고가능
		// 파괴/트레이드/팔기 불가

		m_bAvailables[CONTAINER_AVAILABLE_SELL] = false;
		m_bAvailables[CONTAINER_AVAILABLE_TRADE] = false;
		m_bAvailables[CONTAINER_AVAILABLE_DESTROY] = false;

		return true;
	}

	return false;
}

inline
bool CFigureContainer::AvailableItemIn(CItem *pItem, UINT8 iDestSlot)
{
	CItemInfo *pInfo = GetItemInfoManager()->GetInfo(pItem->GetItemID());
	if(m_ContainerType == pInfo->GetEffectContainer())
	{
		if (pInfo->ValidEffectPos(iDestSlot))
		{
			return true;	
		}
	}
	return false;
}

// 이미 존재하는 아이템에 카운트를 추가하는게 가능한가.
inline
bool	CFigureContainer::AvailableAddCount(UINT8 /*iSlot*/, ITEMID /*iItemID*/, UINT8 /*iCount*/)
{ 
	return false; 
} 

// 컨테이너내에서 해당스랏교체가 가능 한가.
inline
bool	CFigureContainer::AvailableSlotChangeInSelf(UINT8 /*iSrcSlot*/, UINT8 /*iDestSlot*/)
{ 
	return false; 
}// 일단 모두 불가	

// 컨테이너내에서 Instance 생성이 가능한가.
//inline
//bool	CFigureContainer::AvailableItemInstanceCreate()
//{ 
//	return false;
//}  

inline
bool CFigureContainer::Add(UINT8 iDestSlot, CItem *pItem) // 나눠서 하나의 인스턴스를 미리 만들어 들어온다.
{
	UINT8 iSlot;
	if( !GetItemNo(iDestSlot) ) // 아무것도 없는 상태의 슬롯에
	{

		if(pItem)
		{
			CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pItem->GetItemID());

			for(UINT8 i=0; MAX_USE_POS > i ; ++i)
			{
				if(iDestSlot == pItemInfo->GetPosID(i,MAIN_PART))
				{
					iSlot = pItemInfo->GetPosID(i,1);
					SetTakeOffSlot(iSlot, iDestSlot);
					iSlot = pItemInfo->GetPosID(i,2);
					SetTakeOffSlot(iSlot, iDestSlot);

					break;
				}
			}
			Set(iDestSlot,pItem->GetItemNo());
		}
		else
			Set(iDestSlot,0);

		return true;
	}
	else 
		return false;
}

// 배열의 인덱스 및 각종 유효성 검사를 하고 추가
inline
ITEMNO CFigureContainer::Del(UINT8 iDestSlot)
{

	ITEMNO iItemNo = GetItemNo(iDestSlot);
	CItem *pResultItem = GetItem(iDestSlot);
	if(pResultItem)
	{
		CItemInfo *pItemInfo  = GetItemInfoManager()->GetInfo(pResultItem->GetItemID());
		UINT8 iSlot;

		for(UINT8 i=0; MAX_USE_POS > i ; ++i)
		{
			if(iDestSlot == pItemInfo->GetPosID(i,MAIN_PART))
			{
				iSlot = pItemInfo->GetPosID(i,1);
				SetTakeOffSlot(iSlot, 0);
				iSlot = pItemInfo->GetPosID(i,2);
				SetTakeOffSlot(iSlot, 0);

				break;
			}
		}
	}

	Set(iDestSlot, 0);
	return iItemNo;
}

inline
bool CFigureContainer::IsEffectSlot(UINT8 iSlot )
{ 
	if(!IsValidSlot(iSlot)) return false;

	return true;
}

// 세트아이템 갯수
inline
UINT8 CFigureContainer::GetSetItemCount(int iSetID)
{
	UINT8 iSetCount = 0;
	for(UINT8 i=SLOT_START_INDEX ; GetMaxSlot() >= i ; ++i)
	{
		CItem* pItem = GetItem(i);
		if(pItem)
		{
			CItemInfo* pItemInfo= GetItemInfoManager()->GetInfo(pItem->GetItemID());
			if(pItemInfo && pItemInfo->m_iSetID == iSetID)
			{
				if(0 < pItemInfo->m_iTimeType)
				{
					if(0 < pItem->GetLifeTime())
					{
						iSetCount ++;	
					}
				}
				else
				{
					iSetCount ++;
				}
			}
		}
	}

	return iSetCount;
}
//////////////////////////////////////////////////////////////////////////
//
//  전투 장비창
//
inline
CEquipContainer::CEquipContainer(CONTAINER_TYPE ContainerType )
{
	Init(	ContainerType, 
			ContainerInfo[ContainerType].iSlotCount, 
			(char*)ContainerInfo[ContainerType].szName,ContainerInfo[ContainerType].Kind );
}
inline
void CEquipContainer::Reset()
{
	CContainer::Reset();
	m_iEnableWeaponSet = 0; 
	m_iSetSlot[0][WEAPON_SET_WEAPON] = EQUIP_SLOT_WEAPON1;
	m_iSetSlot[0][WEAPON_SET_BUCKLER] = EQUIP_SLOT_BUCKLER1;
	m_iSetSlot[1][WEAPON_SET_WEAPON] = EQUIP_SLOT_WEAPON2;
	m_iSetSlot[1][WEAPON_SET_BUCKLER] = EQUIP_SLOT_BUCKLER2;

}

// Weapon Set Slot
inline
UINT8	CEquipContainer::GetEnableSet()  
{
	if(!(m_iEnableWeaponSet <= 1))
		m_iEnableWeaponSet = 0;

	return m_iEnableWeaponSet;
}


//
inline
void CEquipContainer::ToggleWeaponSet(UINT8 &iEnableWeapon, UINT8 &iEnableBuckler)
{

	if(m_iEnableWeaponSet == 0 ) 
		m_iEnableWeaponSet = 1;
	else 
		m_iEnableWeaponSet = 0;

	iEnableWeapon = GetEnableWeaponSlot(); //m_iEnableWeaponSlot[WEAPON_SET_WEAPON];
	iEnableBuckler = GetEnableBucklerSlot(); //m_iEnableWeaponSlot[WEAPON_SET_BUCKLER];
}

inline
bool CEquipContainer::IsEffectSlot(UINT8 iSlot )
{ 

	if(!IsValidSlot(iSlot)) return false;

	if( iSlot < EQUIP_SLOT_WEAPON1 || 
		iSlot == GetEnableWeaponSlot() || 
		iSlot == GetEnableBucklerSlot()) 
		return true;

	return false;
}

inline
CItem * CEquipContainer::GetBuckler()	
{
	return GetValidSlotItem(GetEnableBucklerSlot());
}

inline
CItem * CEquipContainer::GetWeapon()
{
	return GetValidSlotItem(GetEnableWeaponSlot());
}

inline
UINT8 CEquipContainer::GetEnableBucklerSlot()	
{
	return m_iSetSlot[GetEnableSet()][WEAPON_SET_BUCKLER];

}

inline
UINT8 CEquipContainer::GetEnableWeaponSlot()
{
	return m_iSetSlot[GetEnableSet()][WEAPON_SET_WEAPON];;

}

// 배열의 인덱스 및 각종 유효성 검사를 하고 추가
inline
ITEMNO CContainer::Del(UINT8 iSlot)
{
	ITEMNO iItemNo = GetItemNo(iSlot);
	Set(iSlot, 0);
	return iItemNo;
}

//////////////////////////////////////////////////////////////////////////
// 캐쉬인벤
//

inline
CCashContainer::CCashContainer(CONTAINER_TYPE ContainerType )
{
	Init(	ContainerType, 
		ContainerInfo[ContainerType].iSlotCount, 
		(char*)ContainerInfo[ContainerType].szName,ContainerInfo[ContainerType].Kind );
}

// 창고는 창고에 들어올수있는 아이템만 가능
inline
bool CCashContainer::AvailableItemIn(CItem *pItem, UINT8 /*iDestSlot*/)
{
	if(!pItem) return false;
	CItemInfo *pInfo = GetItemInfoManager()->GetInfo(pItem->GetItemID());
	if(!pInfo) return false;
	//if( pInfo->m_iTimeType > 0) return false;

	if(!pInfo->CheckAvailable(ITEM_AVAILABLE_STORAGE)) return false;
	if(!pInfo->m_bCash) return false;

	return true;
}
inline
ITEMNO	CContainer::GetItemNo(UINT8 iSlot) 
{
	if(!IsValidSlot(iSlot)) return 0;
	return m_ItemList[iSlot];
}
