#include "StdAfx.h"
#include ".\pc.h"
#include ".\petmanager.h"
#include ".\pcmain.h"

CPetManager::CPetManager(void)
{
	m_pParent = NULL;
	m_mapPetManager.clear();
}

CPetManager::~CPetManager(void)
{
	m_pParent = NULL;
	for (map<ITEMNO, CPet*>::iterator _ito = m_mapPetManager.begin(); _ito != m_mapPetManager.end(); ++_ito)
	{
		CPet* pPet = _ito->second;
		delete pPet;
	}
	m_mapPetManager.clear();
}
void CPetManager::SetPC(CPC* pPC)
{
	m_pParent = pPC;
}
CPC* CPetManager::GetPC(CPC* pPC)
{
	return m_pParent;
}

bool CPetManager::AddPet(t_Pet_Attr& petAttr)
{
	if (petAttr.m_ItemNo == 0)
	{
		return false;
	}
	if (petAttr.m_nSlotIndex < 0)
	{
		return false;
	}	
	map<ITEMNO, CPet*>::iterator _ito = m_mapPetManager.find(petAttr.m_ItemNo);
	if (_ito != m_mapPetManager.end())	//	该宠物已经装备在宠物栏上，是错误的指定
	{
		return false;
	}

	CPet *pPet = new CPet();
	pPet->SetUserID(m_pParent->GetUserID());
	pPet->SetCharID(m_pParent->GetCharID());
	pPet->SetPetAttr(petAttr);
	m_mapPetManager[petAttr.m_ItemNo] = pPet;

	//	广播玩家的宠物信息给周围的玩家
	CPacketComposer packetPetAttrToClient(PET_SC_PET_ATTR_CHANGE);
	packetPetAttrToClient << m_pParent->GetGUID();
	packetPetAttrToClient << (UINT8)petAttr.m_nSlotIndex;
	packetPetAttrToClient << petAttr.m_ItemNo;
	t_PetAttr_Info petAttrInfoToclient;
	memset(&petAttrInfoToclient, 0, sizeof(petAttrInfoToclient));
	petAttrInfoToclient.exp = petAttr.m_nExp;
	petAttrInfoToclient.hp  = petAttr.m_nHp;
	petAttrInfoToclient.lv	= petAttr.m_nLevel;
	petAttrInfoToclient.sp	= petAttr.m_nSp;
	petAttrInfoToclient.ssp	= petAttr.m_nSSp;

	memset(petAttrInfoToclient.szPetName, 0, sizeof(petAttrInfoToclient.szPetName));
	memcpy(petAttrInfoToclient.szPetName, petAttr.m_szName, LEN_NAME);
	petAttrInfoToclient.uPetStatus = petAttr.m_ePetStatus;
	petAttrInfoToclient.uStayServerID = petAttr.m_nShopInServerID;

	packetPetAttrToClient.PushBack(&petAttrInfoToclient, sizeof(petAttrInfoToclient));

	CPCMain::BroadCastPacket(m_pParent, packetPetAttrToClient);

	return true;
}

CPet* CPetManager::GetPet(ITEMNO itemNo)
{
	map<ITEMNO, CPet*>::iterator _ito = m_mapPetManager.find(itemNo);
	if (_ito != m_mapPetManager.end())
	{
		return _ito->second;
	}
	return NULL;
}
size_t CPetManager::GetPetCount()
{
	return m_mapPetManager.size();
}

//	此函数成功返回之后，pPet指针已经无效，不可以再使用
int  CPetManager::RemovePet(CPet* pPet)
{
	if (pPet == NULL)
	{
		return -1;
	}
	t_Pet_Attr petAttr = pPet->GetPetAttr();
	//	摆摊和非正常的状态都不可以移除宠物,如果在摆摊状态，需要先结束摆摊，然后才可以移除宠物
	if (petAttr.m_ePetStatus == enum_pet_shop || petAttr.m_ePetStatus == enum_pet_none || petAttr.m_ePetStatus == enum_pet_shop_closing)
	{
		return 1;
	}

	CPacketComposer packet(PET_SC_PET_TAKE_OFF);
	packet << m_pParent->GetGUID();
	packet << (UINT8)petAttr.m_nSlotIndex;
	packet << petAttr.m_ItemNo;
	CPCMain::BroadCastPacket(m_pParent, packet);

	map<ITEMNO, CPet*>::iterator _ito = m_mapPetManager.find(petAttr.m_ItemNo);
	if (_ito != m_mapPetManager.end())
	{
		delete _ito->second;
		m_mapPetManager.erase(_ito);
		return 0;
	}
	return 2;	//	没有找到要删除的宠物
}

void CPetManager::ClearPet()
{
	for (map<ITEMNO, CPet*>::iterator _ito = m_mapPetManager.begin(); _ito != m_mapPetManager.end(); ++_ito)
	{
		CPet* pPet = _ito->second;
		delete pPet;
	}
	m_mapPetManager.clear();	
}

bool CPetManager::GetPetAttr(UINT8 uSlotIndex, t_PetAttr_Info &tpetAttr, ITEMNO& itemNo)
{
	for (map<ITEMNO, CPet*>::iterator _ito = m_mapPetManager.begin(); _ito != m_mapPetManager.end(); ++_ito)
	{
		CPet* pPet = _ito->second;
		if (pPet == NULL)
		{
			continue;
		}
		t_Pet_Attr petAttrTemp = pPet->GetPetAttr();
		if (petAttrTemp.m_nSlotIndex == uSlotIndex)
		{
			tpetAttr.exp = petAttrTemp.m_nExp;
			tpetAttr.hp = petAttrTemp.m_nHp;
			tpetAttr.lv = petAttrTemp.m_nLevel;
			tpetAttr.sp = petAttrTemp.m_nSp;
			tpetAttr.ssp = petAttrTemp.m_nSSp;
			memcpy(tpetAttr.szPetName, petAttrTemp.m_szName, LEN_NAME);
			tpetAttr.uPetStatus = petAttrTemp.m_ePetStatus;
			tpetAttr.uStayServerID = petAttrTemp.m_nShopInServerID;
			itemNo = petAttrTemp.m_ItemNo;
			return true;
		}
	}
	return false;
}
