#pragma once

#include "MovingObject.h"
#include "../LataleGameLogic/DynamicObjectManager.h"

//////////////////////////////////////////////////////////////////////////
// 
//	臂肺国 窍霸 包府登绰 object  
//


class CGeoObject: public CMovingObject
{
public:
	CGeoObject(void){;}
	virtual ~CGeoObject(void){;}

protected:
public:
};


class CPacketComposer;


////////////////////////////////////////////////////////////////////////////////////////////////////
class CLootingBag : public CGeoObject
{
public:
	CLootingBag() : m_dwExpireTime(0)
	{
		SetTotalItem(0);
	}

	virtual ~CLootingBag()
	{
		SAFE_DELETE(m_pkCoordPhysics );
	}
	
private:
	GU_ID	m_arrOwner[TEAM_MAX_MEMBER];
	int		m_iTotalItem;
	CItem	m_GiveItem[MAX_MOB_LOOT_ITEM];

	DWORD	m_dwExpireTime;
	// 2008-11-19 zjp 公共包袱
	bool	m_bPublic;

public:
	GU_ID GetOwner(int iIndex)				{ if(0 > iIndex || TEAM_MAX_MEMBER <= iIndex) return 0; return m_arrOwner[iIndex]; }
	void SetOwner(GU_ID* pOwner)			{ memcpy(m_arrOwner, pOwner, sizeof(GU_ID)*TEAM_MAX_MEMBER); }
	void SetPublic(bool bPublic)			{	m_bPublic	= bPublic;	}
	bool CheckOwner(CHARID CharID)
	{
		if (0 == CharID) return false;
		if (m_bPublic)	return true;		// 是公共包袱，任何人都可以
		for(int i=0; i<TEAM_MAX_MEMBER; i++)
		{  
			if(GetGUID2InstanceID(m_arrOwner[i]) == CharID) return true;
		}
		return false;
	}
	bool CheckDBWorking(UINT8 bySlot)
	{
		if(MAX_MOB_LOOT_ITEM <= bySlot) return true;
		return m_GiveItem[bySlot].CheckDBWorking();
	}
	void SetDBWorking(UINT8 bySlot, bool bDBWorking)
	{
		if(MAX_MOB_LOOT_ITEM <= bySlot) return;
		m_GiveItem[bySlot].SetDBWorking(bDBWorking);
	}
	void  SetTotalItem( UINT8 iTotalItem )	{ ::InterlockedExchange( reinterpret_cast<LPLONG>(&m_iTotalItem),iTotalItem); }
	UINT8 GetTotalItem(	void			 )	{ return (UINT8)m_iTotalItem;       }

	bool GetGiveItem(ITEM &ItemData, UINT8 iSlot = 0 )
	{
		if(iSlot >= MAX_MOB_LOOT_ITEM) return false;
		if(!GetItemInfoManager()->GetInfo(m_GiveItem[iSlot].GetItemID()))	
		{
			return false;
		}
		m_GiveItem[iSlot].MakeITEM(&ItemData);
		return true;
	}

	// Bag Slot
	bool IsValidSlot(UINT8 iBagSlot)	
	{
		if(iBagSlot >= 0 && iBagSlot < MAX_MOB_LOOT_ITEM) 
			return true;
		else 
			return false;
	}
	bool SetGiveItem(ITEM_DATA* pItemData, UINT8 iNumOfITEM = 1 )
	{
		if( MAX_MOB_LOOT_ITEM < iNumOfITEM ) return false;
		for(int i = 0; i<iNumOfITEM; ++i)
		{
			m_GiveItem[i].SetInfo(pItemData[i]);
		}
		SetTotalItem(iNumOfITEM);
		return true;
	}

	bool RemoveItem(UINT8 iSlot)
	{
		if(iSlot >= MAX_MOB_LOOT_ITEM) return false;
		m_GiveItem[iSlot].Reset();
		::InterlockedDecrement(reinterpret_cast<LPLONG>(&m_iTotalItem));
		return true;
	}


	void SetExpireTime(DWORD dwtime)
	{
		m_dwExpireTime = dwtime;
	}


	virtual bool Init(void);
	virtual void Process(const float& fElapsedTime);			// unit = second
	virtual void SendSynchPacket(CSessionContext* pSessionContext,const PACKETID& packetID);

	bool MakePacket(PACKETID packetID,CPacketComposer& packet);

	void EnterMap(UINT uiStageID,UINT uiMapGroupID,UINT uiPosX,UINT uiPosY, UINT32 uiIndunID);
	void LeaveMap(UINT uiStageID,UINT uiMapGroupID,UINT uiPosX,UINT uiPosY, UINT32 uiIndunID);
};