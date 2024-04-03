#include "StdAfx.h"
#include "BaseAbility.h"

#include "../LataleGameLogic/Item.h"
#include "../LataleGameLogic/ItemInfo.h"
#include "../LataleGameLogic/ItemManager.h"
#include "../LataleGameLogic/Container.h"

#include "pc.h"
#include "PCMain.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

bool CPC::CreateContainers()
{
	//////////////////////////////////////////////////////////////////////////
	// Container

	memset(m_Containers,NULL,sizeof(CContainer *) * CONTAINER_MAX);

	// 인벤토리6개
	for(UINT8 iType=INVENTORY_EQUIP; FIGURE_EQUIP > iType ; ++iType)
	{
		m_Containers[iType] = new CContainer((CONTAINER_TYPE)iType);
	}

	m_Containers[FIGURE_EQUIP]		= new CEquipContainer(FIGURE_EQUIP);		// 전투장비
	m_Containers[FIGURE_FASHION]	= new CFigureContainer(FIGURE_FASHION);		// 패션 장비
	m_Containers[FIGURE_BASIC]		= new CContainer(FIGURE_BASIC);				// 기본장비( 속옷/얼굴)
	m_Containers[STORAGE]			= new CStorageContainer(STORAGE);			// 창고
	m_Containers[INVENTORY_CASH]    = new CCashContainer(INVENTORY_CASH);
	m_Containers[FIGURE_PET]		= new CFigureContainer(FIGURE_PET);			// 펫장비
	m_Containers[INVENTORY_WEAR]	= new CContainer(INVENTORY_WEAR);			// 桿누션쩌
	m_Containers[FIGURE_EFFECT]		= new CFigureContainer(FIGURE_EFFECT);		// 景槻
	
	return true;
}



// 컨테이너 타입과 슬롯 인덱스의 유효성 검증
bool CPC::IsValidContainerSlot( CONTAINER_TYPE tContainerType, UINT8 iSlot)
{
	if(IsValidContainerType(tContainerType))
	{
		CContainer *pConatainer = GetContainer(tContainerType);
		if(pConatainer)
		{
			if(pConatainer->IsValidSlot(iSlot))
				return true;
		}
	}
	return false;
}


bool CPC::IsValidContainerType( CONTAINER_TYPE type)
{	
	return (type < 0 || type >= CONTAINER_MAX)?false:true;
}


bool CPC::CheckEquipItem(ITEM_KIND iItemKind, UINT8 iSlot /* = EQUIP_SLOT_WEAPON1 */)  
{
	// 장비중에서 무기/방패슬롯인 경우 두세트가 있어서
	// 두세트중 인에이블 되어 있는 세트슬롯으로 교체해서 비교 해야 하며
	// 기획쪽에서 값은 13/14 까지만 넣어주기로 약속함.. 
	// 별로 마음에는 안드는 방법이나 이미 클라이언트랑 그렇게 약속이 되어 있는 관계로 어쩔수 없는 상황임.

	CEquipContainer *pContainer = (CEquipContainer *)GetContainer(FIGURE_EQUIP);

	if(pContainer)
	{
		if(iSlot == EQUIP_SLOT_WEAPON1)
			iSlot = pContainer->GetEnableWeaponSlot();
		else if (iSlot == EQUIP_SLOT_BUCKLER1)
			iSlot = pContainer->GetEnableBucklerSlot();

	}


	CItem *pItem = GetItem(FIGURE_EQUIP,iSlot);
	if(!pItem) 
	{
//		assert(false);
		return false;
	}


	//CItemInfo *pItemInfo = pItem->GetItemInfo();
	CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pItem->GetItemID());
	if(!pItemInfo) 
	{
//		assert(false);
		return false;
	}

	// 2006.10.26 dhpark 유효기간 만료 아이템 제외
	if(0 < pItemInfo->m_iTimeType && 0 >= pItem->GetLifeTime()) return false;

	if(pItemInfo->m_Kind != iItemKind) return false; 
	return true;
}

bool CPC::CheckItemKind(ITEM_KIND iItemKind, UINT8 iSlot)  
{
	if(iItemKind && iSlot)
		return CheckEquipItem(iItemKind, iSlot);

	return true;
}

bool CPC::MakeItem(CONTAINER_TYPE ContainerType,UINT8 iSlot, ITEM &rItem)
{
	if(!IsValidContainerType(ContainerType)) return false;
	if(!m_Containers[ContainerType]) return false;

	return m_Containers[ContainerType]->MakeITEM(iSlot,rItem);
}

// 복제한 데이타와 정확히 일치 하는지 확인
bool	CPC::CheckCloneContainerItem(DBPCItem *pDBItem)
{
	CItemInfo *pItemInfo = NULL;
	CONTAINER_TYPE tType = (CONTAINER_TYPE)pDBItem->ContainerInfo.ContainerType;
	UINT8 iSlot			 = (UINT8)pDBItem->ContainerInfo.SlotIndex;

	// 유효성 검증
	// 해당 아이템 슬롯과 인덱스가 유효한지 검증
	if(!IsValidContainerSlot( tType, iSlot )) return false;

	// 슬롯과 인덱스가 유효하다면 해당 위치에 있는 아이템이 유효한지 검증
	CItem *pItem = GetItem( tType, iSlot);
	if( !pItem || !pItem->IsValid()) return false;

	pItemInfo = GetItemInfoManager()->GetInfo(pItem->GetItemID());
	if( !pItemInfo ) return false;


	// ITEM_DATA의 기본값 비교

	if( pDBItem->ItemData.iItemNo	!= pItem->GetItemNo() || 
		pDBItem->ItemData.iItemID	!= pItem->GetItemID() || 			
		pDBItem->ItemData.iStackCount != pItem->GetStackNow() ||		
		pDBItem->ItemData.iRare		!= pItem->GetRare() ||
		pDBItem->ItemData.iBackPrice != pItem->GetBackPrice()) 
	{
		return false;
	}

	// ITEM_DATA 의 옵션 비교
	for(int i=0; i < MAX_ITEM_OPT; ++i)
	{
		PACK_OPT *tOpt = pItem->GetOpt((UINT8)i);
		if( pDBItem->ItemData.Opt[i].iID != tOpt->iID || pDBItem->ItemData.Opt[i].iValue != tOpt->iValue)
			return false;
	}
	
	return true;

}

// Packet Data Make
bool CPC::MakeContainerItem(CONTAINER_TYPE ContainerType,UINT8 iSlot,CONTAINER_ITEM *tContainerItem)
{
	if(!IsValidContainerType(ContainerType)) return false;
	if(!m_Containers[ContainerType]) return false;

	return m_Containers[ContainerType]->MakeSlotInfo(iSlot,tContainerItem);
}

// DB Data Make
int CPC::TrashItem(CONTAINER_TYPE ContainerType, UINT8 iSlotIndex,UINT8 iCount)
{
	if(!m_Containers[ContainerType]) return -99;
	return m_Containers[ContainerType]->Trash(iSlotIndex, iCount);
}

CItem *CPC::GetItem(CONTAINER_TYPE ContainerType, UINT8 iSlot)
{
	if(!IsValidContainerType(ContainerType)) return NULL;
	if(!m_Containers[ContainerType]) return NULL;
	return m_Containers[ContainerType]->GetValidSlotItem(iSlot);
}

bool CPC::ChangeItemPosition( const CONTAINER_TYPE SrcContainerType, const UINT8 iSrcSlot, CItem *pSrcItem,
							 const CONTAINER_TYPE DestContainerType, const UINT8 iDestSlot, CItem *pDestItem)
{

	CContainer *pDestContainer = GetContainer(DestContainerType);
	CContainer *pSrcContainer = GetContainer(SrcContainerType);

	if(!pDestContainer || !pSrcContainer) return false;
	if(pDestItem)
	{
		CItemInfo *pDestInfo = GetItemInfoManager()->GetInfo(pDestItem->GetItemID());
		if(!pDestInfo)
			SC_ERROR("ChangeItemPosition ItemInfo is null\n");

		if(!pSrcContainer->AvailableItemIn(pDestItem,iSrcSlot)) 
			return false;

		CPCMain::Logging_Storage(this, pDestContainer, pSrcContainer, pDestItem,pDestInfo,pDestItem->GetStackNow()); // 창고캐쉬인벤로그

	}

	if(pSrcItem) 
	{
		CItemInfo *pSrcInfo = GetItemInfoManager()->GetInfo(pSrcItem->GetItemID());
		if(!pSrcInfo)
			SC_ERROR("ChangeItemPosition ItemInfo is null\n");


		if(!pDestContainer->AvailableItemIn(pSrcItem,iDestSlot)) 
			return false;

		CPCMain::Logging_Storage(this, pSrcContainer, pDestContainer, pSrcItem,pSrcInfo,pSrcItem->GetStackNow()); // 창고캐쉬인벤로그

	}

	UnSetItem(pDestContainer->m_ContainerType, iDestSlot);
	UnSetItem(pSrcContainer->m_ContainerType,iSrcSlot);
	SetItem(pDestContainer->m_ContainerType, iDestSlot, pSrcItem);
	SetItem(pSrcContainer->m_ContainerType, iSrcSlot, pDestItem);

	return true;

}

CContainer* CPC::GetContainer(CONTAINER_TYPE ContainerType)
{
	if(!IsValidContainerType(ContainerType)) return NULL;
	return m_Containers[ContainerType];
}

UINT8 CPC::GetMaxSlot(CONTAINER_TYPE ContainerType)
{ 
	if(!IsValidContainerType(ContainerType)) return 0;
	if(!m_Containers[ContainerType]) return 0;
	return m_Containers[ContainerType]->GetMaxSlot();
}
void CPC::SetTestContainer()
{
	
	DebugContainer();
}

void CPC::ResetContainer()
{
	for(UINT8 iContainer = INVENTORY_EQUIP; iContainer < CONTAINER_MAX ; ++iContainer)
	{
		if(m_Containers[iContainer])
			m_Containers[iContainer]->Reset();

	}
}

void CPC::DebugContainer()
{
	for(UINT8 iContainer = INVENTORY_EQUIP; iContainer < CONTAINER_MAX ; ++iContainer)
	{
		if(m_Containers[iContainer])
			m_Containers[iContainer]->Debug();
		
	}
}

void CPC::OnItemEquipStatus(CONTAINER_TYPE ContainerType, UINT8 iContainerSlot, CItem *pItem)
{
	
	if( !pItem ) return ;
	OPT_INFO *pOptInfo = NULL;
	CItemInfo *pInfo = GetItemInfoManager()->GetInfo(pItem->GetItemID());
	if( !pInfo || !pItem->IsValid()) return ;

	if(0 < pInfo->m_iTimeType && 0 >= pItem->GetLifeTime()) return;

	if( pInfo->GetEffectContainer() == ContainerType && 
		m_Containers[ContainerType]->IsEffectSlot(iContainerSlot) && 
		(CheckRequire(pInfo->m_RequireList, pInfo->m_iTotalRequireCnt) >=  LT_COMMAND_NO_ERR )		)
	{
		if(!pItem || !pItem->IsValid()) return ;

		m_Containers[ContainerType]->SetEnableStatus(iContainerSlot);
		int iTot = pInfo->m_iTotalStatusCnt; 
		STATUS_CMD tStatCmd[MAX_ITEM_STATUS + MAX_ITEM_OPT] = {0,};
		memcpy(tStatCmd,pInfo->m_StatusList,sizeof(STATUS_CMD)*iTot);

		// 옵션효과 추가하기
		
		for(UINT8 i=0; i < MAX_ITEM_OPT;++i)
		{
			PACK_OPT *pOpt = pItem->GetOpt(i);
			pOptInfo = GetItemInfoManager()->GetOptInfo(pOpt->iID);
			if(pOptInfo && pOptInfo->Type == 1)
			{
				tStatCmd[iTot].CommandID = pOptInfo->SubType;
				tStatCmd[iTot].Param.iValue[0] = pOpt->iValue;
				++iTot;
			}
		}

		// 아이템을 추가하기전 세트아이템인 경우효과씌우기. 
		if(pInfo->m_iSetID)
		{
			ITEM_SET* pSetInfo = GetItemInfoManager()->GetSetInfo(pInfo->m_iSetID);
			if(pSetInfo)
			{
				int iSetCount = m_Containers[ContainerType]->GetSetItemCount(pInfo->m_iSetID);
				if(iSetCount > 0 && iSetCount < pSetInfo->iMaxSetCount )
				{
					int iArrayPos = iSetCount - 1;
					SET_EFFECT stSetEffect = pSetInfo->stSetEffect[iArrayPos];
					if(stSetEffect.iKind == 2) //  effect
					{
						CPCMain::Effect(this, this, 1, &stSetEffect.iTypeID, 0, 1);
					}
					else if(stSetEffect.iKind == 1) // status
					{
						STATUS_CMD tSetStatus = {0,};
						tSetStatus.CommandID = MakeApplyCmdID(STAT_CMD, stSetEffect.iTypeID);
						tSetStatus.Param.iValue[0] = stSetEffect.iValue;
						EffectStatus(&tSetStatus, 1);
					}
				}
				// 풀세트인경우
				if(iSetCount == pSetInfo->iMaxSetCount-1)
				{
					for(int i = 0; i < MAX_ITEM_STATUS; ++i)
					{
						SET_EFFECT stSetEffect = pSetInfo->stFullSetEffect[i];
						if(stSetEffect.iKind == 2) //  effect
						{
							CPCMain::Effect(this, this, 1, &stSetEffect.iTypeID, 0, 1);
						}
						else if(stSetEffect.iKind == 1) // status
						{
							STATUS_CMD tSetStatus = {0,};
							tSetStatus.CommandID = MakeApplyCmdID(STAT_CMD, stSetEffect.iTypeID);
							tSetStatus.Param.iValue[0] = stSetEffect.iValue;
							EffectStatus(&tSetStatus, 1);
						}
					}
				}
			}
		}
		//
		EffectStatus(tStatCmd, iTot);

		CPCMain::Effect(this, this,pInfo->m_iTotalEffect, pInfo->m_EffectList, pInfo->GetLevel(),1);
		CPCMain::EnableEffectByItemChange	(this, iContainerSlot, pInfo->m_Kind);
	}
	return ;
}

void CPC::OffItemEquipStatus(CONTAINER_TYPE ContainerType, UINT8 iContainerSlot)
{
	
	CItem *pItem = GetItem(ContainerType, iContainerSlot);
	if( !pItem || !pItem->IsValid())
	{
		m_Containers[ContainerType]->SetDisableStatus(iContainerSlot);
		return ;
	}

	CItemInfo *pInfo = GetItemInfoManager()->GetInfo(pItem->GetItemID());
	
	if( pInfo && pInfo->GetEffectContainer() == ContainerType && 
		m_Containers[ContainerType]->IsEffectSlot(iContainerSlot) &&
		m_Containers[ContainerType]->CheckEnabledStatus(iContainerSlot) 	)
	{
		int iTot = 0;
		OPT_INFO *pOptInfo = NULL;

		STATUS_CMD tStatCmd[MAX_ITEM_STATUS + MAX_ITEM_OPT ] = {0,};
		memcpy(tStatCmd,pInfo->m_StatusList,sizeof(STATUS_CMD)*pInfo->m_iTotalStatusCnt);
		for(int i= 0; i<pInfo->m_iTotalStatusCnt; ++i)
		{
			tStatCmd[i].Param.iValue[0] = -tStatCmd[i].Param.iValue[0];	
			tStatCmd[i].Param.iValue[1] = -tStatCmd[i].Param.iValue[1];	
		}

		// 옵션효과 추가하기
		iTot = pInfo->m_iTotalStatusCnt;

		for(UINT8 i=0; i < MAX_ITEM_OPT;++i)
		{
			PACK_OPT *pOpt = pItem->GetOpt(i);
			pOptInfo = GetItemInfoManager()->GetOptInfo(pOpt->iID);
			if(pOptInfo && pOptInfo->Type == 1)
			{
				tStatCmd[iTot].CommandID = pOptInfo->SubType;
				tStatCmd[iTot].Param.iValue[0] = -pOpt->iValue;
				++iTot;
			}
		}

		// 아이템을 추가하기전 세트아이템인 경우효과씌우기. 

		if(pInfo->m_iSetID)
		{
			ITEM_SET* pSetInfo = GetItemInfoManager()->GetSetInfo(pInfo->m_iSetID);
			if(pSetInfo)
			{
				int iSetCount = m_Containers[ContainerType]->GetSetItemCount(pInfo->m_iSetID);
				if(iSetCount >= MIN_SET_ITEM_COUNT && iSetCount <= pSetInfo->iMaxSetCount )
				{
					int iArrayPos = iSetCount - MIN_SET_ITEM_COUNT;
					SET_EFFECT stSetEffect = pSetInfo->stSetEffect[iArrayPos];
					if(stSetEffect.iKind == 2) //  effect
					{
						CPCMain::RemoveEffectByEffectID(this, 1, &stSetEffect.iTypeID);
					}
					else if(stSetEffect.iKind == 1) // status
					{
						STATUS_CMD tSetStatus = {0,};
						tSetStatus.CommandID = MakeApplyCmdID(STAT_CMD, stSetEffect.iTypeID);
						tSetStatus.Param.iValue[0] = - stSetEffect.iValue;
						EffectStatus(&tSetStatus, 1);
					}
				}

				// 풀세트인경우
				if(iSetCount == pSetInfo->iMaxSetCount)
				{
					for(int i = 0; i < MAX_ITEM_STATUS; ++i)
					{
						SET_EFFECT stSetEffect = pSetInfo->stFullSetEffect[i];
						if(stSetEffect.iKind == 2) //  effect
						{
							CPCMain::RemoveEffectByEffectID(this, 1, &stSetEffect.iTypeID);
						}
						else if(stSetEffect.iKind == 1) // status
						{
							STATUS_CMD tSetStatus = {0,};
							tSetStatus.CommandID = MakeApplyCmdID(STAT_CMD, stSetEffect.iTypeID);
							tSetStatus.Param.iValue[0] = - stSetEffect.iValue;
							EffectStatus(&tSetStatus, 1);
						}
					}
				}
			}
		}

		// 효과 벗기기
		EffectStatus(tStatCmd, iTot);

		CPCMain::RemoveEffectByEffectID(this, pInfo->m_iTotalEffect, pInfo->m_EffectList);
		CPCMain::RemoveEffectByItemChange(this, iContainerSlot, pInfo->m_Kind);
		CPCMain::DisableEffectByItemChange(this, iContainerSlot, pInfo->m_Kind);
		// 2006.11.23 dhpark 아이템 탈착시 아이템스킬중 토글형스킬이 있을경우 버프를 지워줘야함.
		CPCMain::RemoveEffectByToggleItemSkill(this, pInfo);
	}

	m_Containers[ContainerType]->SetDisableStatus(iContainerSlot);
}

int CPC::SetItem(CONTAINER_TYPE ContainerType, UINT8 iContainerSlot, CItem* pItem)
{
	
	OnItemEquipStatus(ContainerType, iContainerSlot, pItem);
	if(pItem)
	{
		pItem->SetOwner(GetCharID());
		pItem->SetPosContainer(ContainerType);
		pItem->SetPosSlot(iContainerSlot);
	}
	return m_Containers[ContainerType]->AddItem(pItem, iContainerSlot);
}

bool CPC::UnSetItem(CONTAINER_TYPE ContainerType, UINT8 iContainerSlot)
{

	OffItemEquipStatus(ContainerType, iContainerSlot);
	ITEMNO iItemNo = m_Containers[ContainerType]->Del(iContainerSlot);
	CItem *pItem = GetItemManager()->Find(iItemNo);
	if(pItem)
	{
		pItem->SetOwner(0);
		pItem->SetPosContainer(CONTAINER_TYPE_INVALID);
		pItem->SetPosSlot(0);
	}
	return true;
}

int	 CPC::GetAttackMotionTypeID ()
{

	int iMotionID = 0;

	CItem *pWeaponItem = ((CEquipContainer *)m_Containers[FIGURE_EQUIP])->GetWeapon();
	if(pWeaponItem)
	{
		CItemInfo *pInfo = GetItemInfoManager()->GetInfo(pWeaponItem->GetItemID());
		CItem *pBucklerItem = ((CEquipContainer *)m_Containers[FIGURE_EQUIP])->GetBuckler();
		if(pBucklerItem)
		{
			iMotionID = pInfo->m_WeaponMotionID[WEAPON_SET_BUCKLER];
			m_bBucklerEquip = true;
		}
		else
		{
			iMotionID = pInfo->m_WeaponMotionID[WEAPON_SET_WEAPON];
			m_bBucklerEquip = false;
		}

	}

	return iMotionID;
}

// DB->Memory
bool CPC::LoadItem(DBPCItem *tPCItemData, TIMESTAMP_STRUCT&	CurrTime )
{
	int Error = ErrNoError ;
	if(!tPCItemData) return false;

	CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(tPCItemData->ItemData.iItemID);
	if(pItemInfo)
	{
		// 신규 로딩할 아이템이 다른 누군가에 의해서 세팅 되어 있는지 검사
		CItem *pItem = GetItemManager()->Find(tPCItemData->ItemData.iItemNo);
		if(pItem)
		{
			Error = ErrInvalidItem;
		}
		else
		{
			// 이미 다른 놈이 해당 위치를 차지 하고 잇는지 체크
			if(GetItem((CONTAINER_TYPE)tPCItemData->ContainerInfo.ContainerType, (UINT8)tPCItemData->ContainerInfo.SlotIndex))
			{
				Error = ErrInvalidContainerInfo;
			}
			else
			{
				// 실제 아이템 로딩
				pItem = GetItemManager()->New(tPCItemData->ItemData);
				if(pItem)
				{
					// 만들어진 완전한 아이템 인스턴스를 PC에 적용 하여 준다.
					// 이단계에서 이팩트값을 적용 시킨다.
					if(SetItem((CONTAINER_TYPE)tPCItemData->ContainerInfo.ContainerType, tPCItemData->ContainerInfo.SlotIndex, pItem) < 0)
					{
						//pItem->Release(); 
						GetItemManager()->Release(tPCItemData->ItemData.iItemNo);
						Error = ErrInvalidContainerInfo;
					}
					else
						CPCMain::ReserveTimeTypeItemExpire(pItem, this, 0); // 반드시 주인과 위치를 세팅후
				}
				else
					Error = ErrMemoryAllocation;
			}
		}
	}
	else
	{
		// 해당아이템 데이타는 있지만 LDT가 수정되거나 버그로 인하여 ItemID가 존재하지 않는 경우 
		Error = ErrInvalidItemInfo ;
	}

	if(Error != ErrNoError)
	{
		char szError[512] = {0,};
		sprintf(szError, 
			"Error[%d] : %d %s SetItemInfo [%I64d %d %d] To ContainerInfo(%d,%d) \n", 
			Error, GetCharID(), GetName(),
			tPCItemData->ItemData.iItemNo, 
			tPCItemData->ItemData.iItemID, 
			tPCItemData->ItemData.iStackCount,
			tPCItemData->ContainerInfo.ContainerType,
			tPCItemData->ContainerInfo.SlotIndex
			);
		SC_ERROR(szError);

		return false;
	}
	return true;
}

//////////////////////////////////////////////////////////////////////////
//
//  PC가 아이템을 생성하는 행위의 경우만 사용. ( 로딩/루팅/구매등등)
//
//	- 해당 위치에 인스턴스가 있는 경우: 해당 인스턴스를 얻어서 카운트만갱신 세팅
//  - 해당 위치에 인스턴스가 없는 경우: 인스턴스를 생성한후 데이타를 세팅

bool CPC::SetItemInfo(DBPCItem *tPCItemData)
{
	int Error = ErrNoError ;
	if(!tPCItemData) return false;

	CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(tPCItemData->ItemData.iItemID);
	if(pItemInfo)
	{
		CItem *pItem = GetItem((CONTAINER_TYPE)tPCItemData->ContainerInfo.ContainerType, (UINT8)tPCItemData->ContainerInfo.SlotIndex);
		if(pItem)
		{
			// 갱신.
			if(pItem->GetItemNo() == tPCItemData->ItemData.iItemNo)
			{
				pItem->SetCount(tPCItemData->ItemData.iStackCount);

				// 만들어진 완전한 아이템 인스턴스를 PC에 적용 하여 준다.
				// 이단계에서 이팩트값을 적용 시킨다.
				if(SetItem((CONTAINER_TYPE)tPCItemData->ContainerInfo.ContainerType, tPCItemData->ContainerInfo.SlotIndex, pItem) < 0)
				{
					Error = ErrInvalidContainerInfo;
				}
			}
			else
				Error = ErrMemoryAllocation;
		}
		else
		{
			// 신규 생성 추가.
			pItem = GetItemManager()->New(tPCItemData->ItemData);
			if(pItem)
			{
				// 만들어진 완전한 아이템 인스턴스를 PC에 적용 하여 준다.
				// 이단계에서 이팩트값을 적용 시킨다.
				if(SetItem((CONTAINER_TYPE)tPCItemData->ContainerInfo.ContainerType, tPCItemData->ContainerInfo.SlotIndex, pItem) < 0)
				{
					GetItemManager()->Release(tPCItemData->ItemData.iItemNo);
					Error = ErrInvalidContainerInfo;
				}
				else
					CPCMain::ReserveTimeTypeItemExpire(pItem, this, 0); // 반드시 주인과 위치를 세팅후
			}
			else
				Error = ErrMemoryAllocation;
		}
	}
	else
	{
		// 해당아이템 데이타는 있지만 LDT가 수정되거나 버그로 인하여 ItemID가 존재하지 않는 경우 
		Error = ErrInvalidItemInfo ;
	}

	if(Error != ErrNoError)
	{
		char szError[512] = {0,};
		sprintf(szError, 
			"Error[%d] : %d %s SetItemInfo [%I64d %d %d] To ContainerInfo(%d,%d) \n", 
			Error, GetCharID(), GetName(),
			tPCItemData->ItemData.iItemNo, 
			tPCItemData->ItemData.iItemID, 
			tPCItemData->ItemData.iStackCount,
			tPCItemData->ContainerInfo.ContainerType,
			tPCItemData->ContainerInfo.SlotIndex);
		SC_ERROR(szError);

		return false;
	}

	return true;
}


bool CPC::MakeContainerDBItem(CONTAINER_TYPE ContainerType,UINT8 iSlot, DBPCItem *pDBItem)
{
	if(!IsValidContainerType(ContainerType)) return false;
	return m_Containers[ContainerType]->MakeSlotInfoDBData(iSlot, pDBItem);
}

// 디비로 갱신할 아이템에 대해서 디비로 보내야 할 정보를 만들어 낼때 이용.
// Return : 수의 변경된 갯수 리턴.
int CPC::MakeContainerDBItem2(
					const CONTAINER_TYPE ContainerType, 
					const UINT8 iSlot, 
					const ITEM &SrcItem, 
					DBPCItem *pResultDBItem
					)
{
	UINT8 iCount = SrcItem.iStackCount;

	CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(SrcItem.iItemID);
	if(pItemInfo)
	{
		
		if(!IsValidContainerType(ContainerType)) return false;
		if(MakeContainerDBItem(ContainerType, iSlot, pResultDBItem)) // 있는 경우 // 스택형 아이템
		{
			// 혹시 안맞을지 모를 정보가 있을수 잇으므로
			int iRemainCount = pItemInfo->GetStackMax() - pResultDBItem->ItemData.iStackCount;
			if(pResultDBItem->ItemData.iItemID == SrcItem.iItemID)
			{
				if( iCount >  iRemainCount)
					iCount = iRemainCount;

				// 카운트와 위치만 변경
				pResultDBItem->ContainerInfo.ContainerType = (UINT8)ContainerType;
				pResultDBItem->ContainerInfo.SlotIndex = iSlot;
				pResultDBItem->ItemData.iStackCount += iCount;
				memcpy(pResultDBItem->ItemData.Opt, SrcItem.Opt, sizeof(PACK_OPT)*MAX_ITEM_OPT);
				pResultDBItem->ItemData.iBackPrice  = SrcItem.iBackPrice;
				pResultDBItem->ItemData.IsCash		= pItemInfo->m_bCash;
				pResultDBItem->ItemData.iTimeType	= 0;
				pResultDBItem->ItemData.iLifeTime	= 0;
			}
			else
				return 0;
		}
		else // 기존에 해당 위치에 아이템이 없다면
		{
			pResultDBItem->ContainerInfo.ContainerType = (UINT8)ContainerType;
			pResultDBItem->ContainerInfo.SlotIndex = iSlot;

			// Item
			pResultDBItem->ItemData.iItemNo		= SrcItem.iItemNo;
			pResultDBItem->ItemData.iItemID		= SrcItem.iItemID;
			pResultDBItem->ItemData.iStackCount	= SrcItem.iStackCount;
			pResultDBItem->ItemData.iRare		= SrcItem.iRare;

			pResultDBItem->ItemData.iOptPoint	= SrcItem.iOptPoint;
			pResultDBItem->ItemData.iBackPrice  = SrcItem.iBackPrice;
			pResultDBItem->ItemData.IsCash		= pItemInfo->m_bCash;
			pResultDBItem->ItemData.iTimeType   = pItemInfo->m_iTimeType;
			pResultDBItem->ItemData.iLifeTime	= pItemInfo->m_iLifeTime;
			// opt
			memcpy(pResultDBItem->ItemData.Opt, SrcItem.Opt, sizeof(PACK_OPT)*MAX_ITEM_OPT);
		}

	}

	return iCount;
}



bool CPC::AvailableItemChange(CONTAINER_TYPE ContainerType)
{
	if(IsValidContainerType(ContainerType))
	{
		if( ( ContainerType == FIGURE_EQUIP		||	// FINGURE kind 인거 기준으로 모두 잠그자.
			  ContainerType == FIGURE_FASHION	||	
			  ContainerType == FIGURE_PET		) )	
		{
			return IsWeaponChange();
		}
	}

	return true;
}


//// 실패한 경우 예약한 카운팅을 제거 해야 한다.
bool CPC::InitReservedCount(CONTAINER_TYPE ContainerType)
{
	if(IsValidContainerType(ContainerType))
	{
		m_Containers[ContainerType]->InitReservedCount();
		return true;
	}
	
	return false;
	
}

// 빈자리를 얻고 예약 한 후 해당 슬롯을 리턴한다.
UINT8 CPC::ReserveContainerSlot(CONTAINER_TYPE tType, ITEMID iItemID, int iCount)
{
	if(!IsValidContainerType(tType)) return 0;
	return m_Containers[tType]->ReserveSlot(iItemID, iCount);
}

// 아이템을 신규로 생성하는 단계쪽에서 이용.
// return : 옮겨지는 StackCount
// 위치가 결정되지 않은경우는 가능한 곳을 찾아서 넣어야 한다.
int CPC::ReserveItemToDest (ITEM &tSrcItem, 
							DBPCItem &tDestContainerItem, 
							CONTAINER_TYPE iDestType,
							UINT8 iDestSlot	)
{

	//bool bError = false;
	int iMovingCount = 0;
	CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(tSrcItem.iItemID);

	if(pItemInfo)
	{
		if(IsValidContainerSlot(iDestType, iDestSlot))
		{
			iMovingCount = MakeContainerDBItem2(
				iDestType, 
				iDestSlot, 
				tSrcItem, 
				&tDestContainerItem);
			if( iMovingCount == 0)
			{
				return 0;		
			}
		
		}
		else
			return 0;
	}
	else
		return 0;

	/** Logging */
	return iMovingCount;
}

// 아이템을 신규로 생성하는 단계쪽에서 이용.
// return tDestContainerItem: 결과 갯수
// 위치가 결정되지 않은경우는 가능한 곳을 찾아서 넣어야 한다.
int CPC::ReserveContainerSlotItem (int iNumOfSrc, ITEM tSrcItemPack[], 
									DBPCItem tDestContainerItem[], bool bClear)
{

	LogicError Error = ErrNoError;
	int iNumOfDest = 0;
	CItemInfo *pItemInfo;
	CONTAINER_TYPE  iDestType = CONTAINER_TYPE_INVALID;
	UINT8			iDestSlot = 0;


	for(int i=0; i < iNumOfSrc; ++i)
	{
		pItemInfo = GetItemInfoManager()->GetInfo(tSrcItemPack[i].iItemID);
		if(pItemInfo)
		{
			iDestType = pItemInfo->m_InventoryType;
			// 가능한 슬롯을 얻기.
			iDestSlot = ReserveContainerSlot( pItemInfo->m_InventoryType, tSrcItemPack[i].iItemID, tSrcItemPack[i].iStackCount);

			if(IsValidContainerSlot(iDestType, iDestSlot))
			{
				if( MakeContainerDBItem2(
					iDestType, 
					iDestSlot, 
					tSrcItemPack[i], 
					&tDestContainerItem[i]) > 0 )
				{
					++iNumOfDest;		
				}
				else
					Error = ErrInvalidItem;
			}
			else
				Error = ErrInvalidContainerInfo;
		}
		else
			Error = ErrInvalidItemInfo;
			

		if(Error != ErrNoError)
		{
			char szError[512] = {0,};
			sprintf(szError, 
				"Error[%d] : %d  ReserveContainerSlotItem [%d %d] To ContainerInfo(%d,%d) \n", 
				Error, GetCharID(), 
				tSrcItemPack[i].iItemID, tSrcItemPack[i].iStackCount,
				iDestType,iDestSlot);
			SC_ERROR(szError);

			break;
		}
	}

	// 예약 슬롯 카운트 리셋 하기
	
	if (bClear == true)
	{
		for(int i=0; i < CONTAINER_MAX; ++i)
		{
			InitReservedCount((CONTAINER_TYPE)i);
		}
	}

	//if(bError) return 0;

	return iNumOfDest;
}

int CPC::ReserveCashInventoryItem (int iNumOfSrc, CASHITEM tCashItem[])
{

	LogicError Error = ErrNoError;
	int iNumOfDest = 0;
	CItemInfo *pItemInfo;
	CONTAINER_TYPE  iDestType = CONTAINER_TYPE_INVALID;
	UINT8			iDestSlot = 0;


	for(int i=0; i < iNumOfSrc; ++i)
	{
		ITEM_DATA tSrcItemPack = tCashItem[i].DBItem.ItemData;
		pItemInfo = GetItemInfoManager()->GetInfo(tCashItem[i].DBItem.ItemData.iItemID);
		if(pItemInfo)
		{
			iDestType = INVENTORY_CASH;
			// 가능한 슬롯을 얻기.
			iDestSlot = ReserveContainerSlot( iDestType, tSrcItemPack.iItemID, tSrcItemPack.iStackCount);

			if(IsValidContainerSlot(iDestType, iDestSlot))
			{
				if( MakeContainerDBItem2(
					iDestType, 
					iDestSlot, 
					tSrcItemPack, 
					&tCashItem[i].DBItem) > 0 )
				{
					++iNumOfDest;		
				}
				else
					Error = ErrInvalidItem;
			}
			else
				Error = ErrInvalidContainerInfo;
		}
		else
			Error = ErrInvalidItemInfo;


		if(Error != ErrNoError)
		{
			char szError[512] = {0,};
			sprintf(szError, 
				"Error[%d] : %d  ReserveCashInventoryItem [%d %d] To ContainerInfo(%d,%d) \n", 
				Error, GetCharID(), 
				tSrcItemPack.iItemID, tSrcItemPack.iStackCount,
				iDestType,iDestSlot);
			SC_ERROR(szError);

			break;
		}
	}

	// 예약 슬롯 카운트 리셋 하기

	for(int i=0; i < CONTAINER_MAX; ++i)
	{
		InitReservedCount((CONTAINER_TYPE)i);
	}

	//if(bError) return 0;

	return iNumOfDest;
}

// 20080422 mijin
// 필드캐쉬아이템구매시 캐쉬인벤에 들어가는게 아니라 아이템인벤으로 들어가게 된다
int CPC::ReserveCashContainerSlotItem (int iNumOfSrc, CASHITEM tCashItem[])
{

	LogicError Error = ErrNoError;
	int iNumOfDest = 0;
	CItemInfo *pItemInfo;
	CONTAINER_TYPE  iDestType = CONTAINER_TYPE_INVALID;
	UINT8			iDestSlot = 0;


	for(int i=0; i < iNumOfSrc; ++i)
	{
		ITEM_DATA tSrcItemPack = tCashItem[i].DBItem.ItemData;
		pItemInfo = GetItemInfoManager()->GetInfo(tCashItem[i].DBItem.ItemData.iItemID);

		if(pItemInfo)
		{
			iDestType = pItemInfo->m_InventoryType;
			// 가능한 슬롯을 얻기.
			iDestSlot = ReserveContainerSlot( pItemInfo->m_InventoryType, tSrcItemPack.iItemID, tSrcItemPack.iStackCount);

			if(IsValidContainerSlot(iDestType, iDestSlot))
			{
				if( MakeContainerDBItem2(
					iDestType, 
					iDestSlot, 
					tSrcItemPack, 
					&tCashItem[i].DBItem) > 0 )
				{
					++iNumOfDest;		
				}
				else
					Error = ErrInvalidItem;
			}
			else
				Error = ErrInvalidContainerInfo;
		}
		else
			Error = ErrInvalidItemInfo;


		if(Error != ErrNoError)
		{
			char szError[512] = {0,};
			sprintf(szError, 
				"Error[%d] : %d  ReserveCashInventoryItem [%d %d] To ContainerInfo(%d,%d) \n", 
				Error, GetCharID(), 
				tSrcItemPack.iItemID, tSrcItemPack.iStackCount,
				iDestType,iDestSlot);
			SC_ERROR(szError);

			break;
		}
	}

	// 예약 슬롯 카운트 리셋 하기

	for(int i=0; i < CONTAINER_MAX; ++i)
	{
		InitReservedCount((CONTAINER_TYPE)i);
	}

	//if(bError) return 0;

	return iNumOfDest;
}


int CPC::MakeCashPresentItem (int iNumOfSrc, PRESENT_CASHITEM* tCashItem)
{

	LogicError Error = ErrNoError;
	int iNumOfDest = 0;
	CItemInfo *pItemInfo = NULL;

	for(int i=0; i < iNumOfSrc; ++i)
	{
		pItemInfo = GetItemInfoManager()->GetInfo(tCashItem[i].DBItem.ItemData.iItemID);
		if(pItemInfo)
		{

			tCashItem[i].DBItem.ContainerInfo.ContainerType	= CONTAINER_MAILBOX;
			tCashItem[i].DBItem.ContainerInfo.SlotIndex		= 0;

			tCashItem[i].DBItem.ItemData.iTimeType			= pItemInfo->m_iTimeType;
			tCashItem[i].DBItem.ItemData.iLifeTime			= pItemInfo->m_iLifeTime; 
			tCashItem[i].DBItem.ItemData.IsCash				= pItemInfo->m_bCash;

			_tcsncpy(tCashItem[i].szSubject, pItemInfo->m_strItemName, sizeof(TCHAR)*MAILBOX_MAX_SUBJECT_LEN); 
			++iNumOfDest;

		}
		else
			Error = ErrInvalidItemInfo;


		if(Error != ErrNoError)
		{
			char szError[512] = {0,};
			sprintf(szError, 
				"Error[%d] : %d  MakeCashPresentItem To ContainerInfo(%d,%d) \n", 
				Error, GetCharID(), 
				tCashItem[i].DBItem.ItemData.iItemID, tCashItem[i].DBItem.ItemData.iStackCount);
			SC_ERROR(szError);

			break;
		}
	}

	return iNumOfDest;
}

int CPC::AddContainerSlotCount(CONTAINER_TYPE tType, UINT8 iSlot, int iCount)
{
	if(IsValidContainerType(tType))
	{
		m_Containers[tType]->AddSlotCount(iSlot,iCount);
	}
	return 0;
}

// 아이템 카운팅을 삭제하는 임시로 데이타 만들때 이용.
// return tDestContainerItem: 결과 갯수
int CPC::MakeContainerSlotItemForTrash (int iNumOfSrc, TRASH_ITEM tTrashItem[], 
								   DBPCItem tDestContainerItem[])
{

	bool bError = false;
	int iNumOfDest = 0;
	//UINT iDestSlot = 0;
	CItemInfo *pItemInfo;
	CONTAINER_TYPE ContainerType;
	UINT8 iSlot ;
	//int iCount;

	for(int i=0; i < iNumOfSrc; ++i)
	{
			
		ContainerType = tTrashItem[i].iContainerSlot.ContainerType;
		iSlot = tTrashItem[i].iContainerSlot.SlotIndex;
		//iCount = tTrashItem[i].iCount;
		if(IsValidContainerSlot(ContainerType, iSlot))
		{
			if( MakeContainerDBItem(ContainerType,iSlot,&tDestContainerItem[i]))
			{
				pItemInfo = GetItemInfoManager()->GetInfo(tDestContainerItem[i].ItemData.iItemID);
				if(pItemInfo)
				{
					++iNumOfDest;		
				}
				else
					bError = true;

			}
			else 
				bError = true;
		}
		else
			bError = true;


		if(bError)
		{
			break;
		}
	}

	if(iNumOfDest != iNumOfSrc) return 0;

	//	얻어온 데이타를 디비에 반영하기 위하여 삭제 결과값으로 임시로 만들기
	UINT8 iNowCount = 0;
	UINT8 iTrashCount = 0;
	for(int i=0; i<iNumOfDest; ++i)
	{
		iNowCount = tDestContainerItem[i].ItemData.iStackCount;
		iTrashCount	=  tTrashItem[i].iCount;	

		if(iNowCount < iTrashCount)
		{
			return 0;
		}

		tDestContainerItem[i].ItemData.iStackCount = iNowCount - iTrashCount;
	}

	return iNumOfDest;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.30 dhpark
// Note		: 아이템이 수량만큼 존재하는지 검사(미션완료검사시 사용)
// Update	: 2005.10.04 dhpark
// Note		: 분할가능개수 추가(입력받은 수 만큼만 검사, 0이면 전부검사)
///////////////////////////////////////////////////////////////////////////////
bool CPC::CheckHaveItem(UINT8 uiContainerType, ITEMID ItemID, UINT8 uiStackCount, UINT8 uiMaxDivideItem)
{
	CContainer* pContainer = GetContainer((CONTAINER_TYPE)uiContainerType);
	if(!pContainer) return false;
	return pContainer->CheckHaveItem(ItemID, uiStackCount, uiMaxDivideItem);
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2005.10.05 dhpark
// Note		: 가지고 있는 아이템(분할되어있더라도)을 삭제아이템구조체에 세팅합니다.
//			: 같은 아이템이 분할될수있는 최대값(컨테이너의 최대값으로 설정)은 80입니다.
// Update	: 2007.01.22 dhpark
// Note		: pTrashItem의 크기가 결정되어야하므로 uiMaxDivideItem의 기본값을 제거합니다.
///////////////////////////////////////////////////////////////////////////////
bool CPC::MakeHaveItem2TrashItem(UINT8 uiContainerType, ITEMID ItemID, UINT8 uiStackCount, int* pItemCnt, TRASH_ITEM* pTrashItem, UINT8 uiMaxDivideItem)
{
	CContainer* pContainer = GetContainer((CONTAINER_TYPE)uiContainerType);
	if(!pContainer) return false;
	return pContainer->MakeHaveItem2TrashItem(ItemID, uiStackCount, pItemCnt, pTrashItem, uiMaxDivideItem);
}

//////////////////////////////////////////////////////////////////////////
// Note: 입력된 컨테이너 정보와 PC가 가진 ㅈ정보가 정확히 일치하는지 체크
//
bool CPC::CheckContainrItem(CONTAINER_ITEM *pContainerItem)
{
	if(!IsValidContainerSlot((CONTAINER_TYPE)pContainerItem->SlotInfo.ContainerType, pContainerItem->SlotInfo.SlotIndex)) return false;
	return m_Containers[pContainerItem->SlotInfo.ContainerType]->CheckSlotItem(pContainerItem->SlotInfo.SlotIndex, &pContainerItem->Item);

}

bool CPC::CheckItem(UINT8 iContainerType, UINT8 iContainerSlot, ITEMNO iItemNo)
{
	if(!IsValidContainerSlot((CONTAINER_TYPE)iContainerType, iContainerSlot)) return false;
	return m_Containers[iContainerType]->CheckSlotItemNO(iContainerSlot, iItemNo);
}

//////////////////////////////////////////////////////////////////////////
// Note: 인벤타입별로 빈슬롯을 찾아서 빈슬롯이 하나라도 없으면 실패

bool CPC::CheckEmptySlotInInventory(const UINT8 iReqCount)
{
	//CONTAINER_TYPE_INVALID = -1,
	//INVENTORY_EQUIP=0,
	//INVENTORY_CONSUME,
	//INVENTORY_ETC,
	//INVENTORY_EVENT,
	//INVENTORY_PET,
	//INVENTORY_HOUSING,
	//FIGURE_EQUIP,

	for(int iInventoryType = INVENTORY_EQUIP; iInventoryType< FIGURE_EQUIP ; ++iInventoryType)
	{
		CContainer *pDestPCContainer = GetContainer((CONTAINER_TYPE)iInventoryType);			
		if(iReqCount > pDestPCContainer->GetEmptySlotCount())
		{
			return false;
			break;
		}
	}
	return true;
}

bool CPC::CheckEmptySlot(CONTAINER_TYPE tContainerType, const UINT8 iReqCount)
{
	CContainer *pDestPCContainer = GetContainer(tContainerType);
	if (pDestPCContainer == NULL)
	{
		return false;
	}

	if(iReqCount > pDestPCContainer->GetEmptySlotCount())
	{
		return false;
	}
	return true;
}

// itemID인 아이템이 웨딩아이템인지 체크
// itemID가 0이면 전체슬롯중에 웨딩아이템이 있는지 체크
bool CPC::CheckHaveWeddingItem(UINT8 uiContainerType, ITEMID ItemID)
{
	CContainer* pContainer = GetContainer((CONTAINER_TYPE)uiContainerType);
	if(!pContainer) return false;
	return pContainer->CheckHaveWeddingItem(ItemID);
}

void CPC::OffWeddingItemStatus(UINT8 uiContainerType)
{
	CContainer* pContainer = GetContainer((CONTAINER_TYPE)uiContainerType);
	if(!pContainer) return;

	for(int i=SLOT_START_INDEX; i<=pContainer->GetMaxSlot(); i++)
	{
		if(pContainer->CheckHaveWeddingItemSlot(i))
		{
			OffItemEquipStatus((CONTAINER_TYPE)uiContainerType, i);
		}
	}
}
