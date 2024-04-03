#include "StdAfx.h"
#include ".\petshopmanager.h"
#include "EntityFactory.h"
#include "../LataleGameLogic/globalsys.h"
CPetShopManager* CPetShopManager::g_pPetShopManager = NULL;

#include "ConnectorGS2MS.h"
extern CConnectorGS2MS g_Connector2MS;


CPetShopManager::CPetShopManager(void)
{
	m_pPetShopManager.clear();
	m_pPetShopManagerForItemID.clear();
}

CPetShopManager::~CPetShopManager(void)
{
	for (map<GU_ID, CPetShop*>::iterator _ito = m_pPetShopManager.begin(); _ito != m_pPetShopManager.end(); ++_ito)
	{
		delete _ito->second;
	}
	m_pPetShopManager.clear();
	m_pPetShopManagerForItemID.clear();
}


bool CPetShopManager::AddPetShop(USERID userID, CHARID charID, ITEMNO itemNo, ITEMID itemID, int nLevel, t_Pet_Shop_Pos& ShopPos, 
								 t_Pet_Shop_Frame& Frame, FM_VIEWITEM items[], UINT8 uItemCount, int nSSP, char szPetName[LEN_NAME], char szCharName[LEN_NAME])
{
	//	宠物是否可以摆摊，在调用该函数时判断，应该在数据库中判断

	//	添加宠物商店
	CBaseEntity *pObject	= NULL;
	CPetShop *pPetShop		= NULL;

	pObject = (CBaseEntity*)GetDynamicObjectManager()->New(ENTITY_PETSHOP_OBJECT);
	pPetShop = static_cast<CPetShop*>(pObject);

	CLTAutoPtr <CPetShop> apPetShopObject(pPetShop);
	if (NULL == pPetShop)
	{
		return false;
	}

	//	重置宠物商店
	pPetShop->ReSet();

	pPetShop->SetUserID(userID);
	pPetShop->SetCharID(charID);
	pPetShop->SetItemNo(itemNo);
	pPetShop->SetPetItemID(itemID);
	pPetShop->SetPetLevel(nLevel);

	pPetShop->SetShopPos(ShopPos);
	pPetShop->SetShopFrame(Frame);
	pPetShop->SetShopItems(items, uItemCount);
	pPetShop->SetCurSSP(nSSP);

	pPetShop->SetPetName(szPetName);
	pPetShop->SetCharName(szCharName);
	if(!pPetShop->EnterMap())
	{
		return false;
	}
	
	m_pPetShopManagerForItemID[itemNo] = pPetShop;
	m_pPetShopManager[pPetShop->GetGUID()] = pPetShop;
	//	设置宠物开始扣费的时间
	pPetShop->SetShopDeduceTime(time(NULL));
	return true;
}

bool CPetShopManager::ClosePetShop(ITEMNO m_itemNo)
{
	map<ITEMNO, CPetShop*>::iterator _ito = m_pPetShopManagerForItemID.find(m_itemNo);
	if (_ito != m_pPetShopManagerForItemID.end())
	{
		CPetShop *pPetShop = (CPetShop *)_ito->second;
		GU_ID guid = pPetShop->GetGUID();
		map<GU_ID, CPetShop*>::iterator _itoGUID = m_pPetShopManager.find(guid);
		if (_itoGUID != m_pPetShopManager.end())
		{
			m_pPetShopManager.erase(_itoGUID);
		}
		//	退出地图
		pPetShop->LeaveMap();

		//	发送消息给MGMT，通知玩家，商店已经关闭
		CPacketComposer packet(GM_PET_SHOP_CLOSED);
		packet << pPetShop->GetItemNo();
		packet << pPetShop->GetCharID();
		if(g_Connector2MS.IsConnected())
		{
			g_Connector2MS.SendBufferEx(packet.GetBuffer(), packet.GetLength());		
		} 

		GetDynamicObjectManager()->Release(pPetShop);

		m_pPetShopManagerForItemID.erase(_ito);
		return true;
	}
	return false;
}

bool CPetShopManager::ClosePetShop(GU_ID guid)
{
	map<GU_ID, CPetShop*>::iterator _ito = m_pPetShopManager.find(guid);
	if (_ito != m_pPetShopManager.end())
	{
		CPetShop *pPetShop = (CPetShop *)_ito->second;
		ITEMNO itemNo = pPetShop->GetItemNo();
		
		map<ITEMNO, CPetShop*>::iterator _itoitemNO = m_pPetShopManagerForItemID.find(itemNo);
		if (_itoitemNO != m_pPetShopManagerForItemID.end())
		{
			m_pPetShopManagerForItemID.erase(_itoitemNO);
		}
		//	退出地图
		pPetShop->LeaveMap();

		//	发送消息给MGMT，通知玩家，商店已经关闭
		CPacketComposer packet(GM_PET_SHOP_CLOSED);
		packet << pPetShop->GetItemNo();
		packet << pPetShop->GetCharID();
		if(g_Connector2MS.IsConnected())
		{
			g_Connector2MS.SendBufferEx(packet.GetBuffer(), packet.GetLength());		
		}  

		GetDynamicObjectManager()->Release(pPetShop);

		m_pPetShopManager.erase(_ito);
		return true;
	}
	return false;
}

void CPetShopManager::Process()
{
	vector<ITEMNO> vecPetShopToClose;
	vecPetShopToClose.clear();

	int nUseCheckTime = GET_GLOBAL_VALUE(LOGIC_VALUE_PET_SHOP_TIME);
	if (nUseCheckTime <= 0)
	{
		nUseCheckTime = 60;
	}

	for (map<ITEMNO, CPetShop*>::iterator _ito = m_pPetShopManagerForItemID.begin(); _ito != m_pPetShopManagerForItemID.end(); ++_ito)
	{
		CPetShop *pPetShop = _ito->second;
		if (pPetShop == NULL)
		{
			continue;
		}
		time_t timeNow = time(NULL);
		if (timeNow - pPetShop->GetShopDeduceTime() > nUseCheckTime)
		{
			int nCurSSP = pPetShop->GetCurSSP();

			int nUseSSP = GET_GLOBAL_VALUE(LOGIC_VALUE_PET_SHOP_USE_SSP);
			if (nUseSSP == 0)
			{
				nUseSSP = 60;
			}
			if (nCurSSP < nUseSSP)
			{
				vecPetShopToClose.push_back(pPetShop->GetItemNo());
				continue;
			}
			//	5分钟扣除一次SSP
			CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
			if(!pMsg) 
			{
				continue;
			}

			int nUsepoint = nUseSSP;
			BYTE byType = 1;
			pMsg->Init(ITEM_SD_PET_DEDUCT_SSP);
			*pMsg << pPetShop->GetItemNo();
			*pMsg << nUsepoint;
			*pMsg << pPetShop->GetCharID();
			*pMsg << byType;
			if(!GetDBJobQueueEx()->AddDBJob(pMsg))
			{
				GetDBJobQueueEx()->Free(pMsg);
				continue;
			}
			pPetShop->SetShopDeduceTime(time(NULL));
		}
	}

	for (size_t sIndex = 0; sIndex < vecPetShopToClose.size(); ++sIndex)
	{
		ITEMNO itemNo = vecPetShopToClose.at(sIndex);
		ClosePetShop(itemNo);
	}
}

CPetShop* CPetShopManager::GetPetShopByGUID(GU_ID guid)
{
	map<GU_ID, CPetShop*>::iterator _ito = m_pPetShopManager.find(guid);
	if (_ito != m_pPetShopManager.end())
	{
		return _ito->second;
	}
	return NULL;
}

CPetShop* CPetShopManager::GetPetShopByItemNo(ITEMNO itemNo)
{
	map<ITEMNO, CPetShop*>::iterator _ito = m_pPetShopManagerForItemID.find(itemNo);
	if (_ito != m_pPetShopManagerForItemID.end())
	{
		return _ito->second;
	}
	return NULL;
}