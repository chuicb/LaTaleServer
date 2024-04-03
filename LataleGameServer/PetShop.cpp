#include "StdAfx.h"
#include ".\petshop.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"
#include "EntityFactory.h"
#include "./pet.h"
#include "ConnectorGS2MS.h"
//////////////////////////////////////////////////////////////////////////
//
// 酒捞袍 风泼
extern CConnectorGS2MS g_Connector2MS;

CPetShop::CPetShop(void)
{
	memset(&m_ShopPos, 0, sizeof(m_ShopPos));
	memset(&m_ShopItems, 0, sizeof(m_ShopItems));
	memset(&m_SelledFlag, 0, sizeof(m_SelledFlag));
	m_vecBuyers.clear();
	m_userID = 0;
	m_charID = 0;
	m_itemNo = 0;
	m_itemCount = 0;
	m_petitemID = 0;
	m_petLevel	= 0;
	m_timeShopDeductSsp = 0;
	m_nCurSSP = 0;

	memset(m_szPetName, 0, sizeof(m_szPetName));
	memset(m_szCharName, 0, sizeof(m_szCharName));

}

CPetShop::~CPetShop(void)
{
}
void CPetShop::ReSet()
{
	memset(&m_ShopPos, 0, sizeof(m_ShopPos));
	memset(&m_ShopItems, 0, sizeof(m_ShopItems));
	memset(&m_SelledFlag, 0, sizeof(m_SelledFlag));
	m_vecBuyers.clear();

	m_userID = 0;
	m_charID = 0;
	m_itemNo = 0;
	m_itemCount = 0;
	m_petitemID = 0;
	m_petLevel	= 0;
	SetClassID(CLASS_ID_PET_SHOP_OBJECT);
	m_timeShopDeductSsp = 0;
	m_nCurSSP = 0;

	memset(m_szPetName, 0, sizeof(m_szPetName));
	memset(m_szCharName, 0, sizeof(m_szCharName));
}

t_Pet_Shop_Pos CPetShop::GetShopPos()
{
	return m_ShopPos;
}
void CPetShop::SetShopPos(t_Pet_Shop_Pos& shopPos)
{
	m_ShopPos = shopPos;
}
t_Pet_Shop_Frame CPetShop::GetShopFram()
{
	return m_ShopFrame;
}
void CPetShop::SetShopFrame(t_Pet_Shop_Frame& Frame)
{
	m_ShopFrame.nStyleType = Frame.nStyleType;
	memcpy(m_ShopFrame.szShopName, Frame.szShopName, LEN_NAME);
}
//	主人
void CPetShop::SetUserID(USERID uID)
{
	m_userID = uID;
}
USERID CPetShop::GetUserID()
{
	return m_userID;
}
void CPetShop::SetCharID(CHARID charID)
{
	m_charID = charID;
}
CHARID CPetShop::GetCharID()
{	
	return m_charID;
}
void CPetShop::SetItemNo(ITEMNO itemNo)
{
	m_itemNo = itemNo;
}
ITEMNO CPetShop::GetItemNo()
{
	return m_itemNo;
}

//	物品
bool CPetShop::AddShopItem(FM_VIEWITEM& item, UINT8 uIndex)
{
	if (uIndex > MAX_SLOT)
	{
		return false;
	}
	if (m_ShopItems[uIndex].stItem.iItemID > 0)
	{
		return false;
	}
	m_ShopItems[uIndex] = item;
	return true;
}
bool CPetShop::GetShopItem(FM_VIEWITEM& item, UINT8 uIndex)
{
	if (uIndex > MAX_SLOT)
	{
		return false;
	}
	item = m_ShopItems[uIndex];
	return true;
}
bool CPetShop::RemoveShopItem(UINT8 uIndex)
{
	if (uIndex > MAX_SLOT)
	{
		return false;
	}
	if (m_ShopItems[uIndex].stItem.iItemID == 0)
	{
		return false;
	}
	memset(&m_ShopItems[uIndex], 0, sizeof(m_ShopItems[uIndex]));
	return true;
}
bool CPetShop::UpdateShopItem(FM_VIEWITEM& item, UINT8 uIndex)
{
	if (uIndex > MAX_SLOT)
	{
		return false;
	}
	if (m_ShopItems[uIndex].stItem.iItemID != item.stItem.iItemID)
	{
		return false;
	}	
	m_ShopItems[uIndex] = item;
	return true;
}
bool CPetShop::SetShopItems(FM_VIEWITEM item[], UINT8 uItemCount)
{
	if (uItemCount > MAX_SLOT)
	{
		return false;
	}
	memcpy(m_ShopItems, item, sizeof(m_ShopItems));
	m_itemCount = uItemCount;
	return true;
}
bool CPetShop::GetShopItems(FM_VIEWITEM item[MAX_SLOT])
{
	for (int n = 0; n < MAX_SLOT; ++n)
	{
		if (m_SelledFlag[n] != 1)
		{
			memcpy(&item[n], &m_ShopItems[n], sizeof(m_ShopItems[0]));
		}
	}
	return true;
}
bool CPetShop::UpdateSelledFlag(UINT8 uIndex)
{
	if (uIndex > MAX_SLOT)
	{
		return false;
	}
	m_SelledFlag[uIndex] = 1;

	//	判断商品是否卖完，卖完之后就关商店
	bool bCanCloseShop = true;
	for (int i = 0; i < MAX_SLOT; ++i)
	{
		if (m_ShopItems[i].stItem.iItemID > 0 && m_SelledFlag[i] == 0)
		{
			bCanCloseShop = false;
			break;
		}
	}

	if (bCanCloseShop)
	{
		//	关闭宠物商店
		CPacketComposer packetToMGMT(GM_CLOSE_PET_SHOP);
		packetToMGMT << m_itemNo;
		packetToMGMT << m_userID;
		packetToMGMT << m_charID;
		if(g_Connector2MS.IsConnected())
		{
			g_Connector2MS.SendBufferEx(packetToMGMT.GetBuffer(), packetToMGMT.GetLength());		
		}		
	}
	return true;
}
bool CPetShop::GetSelledFlag(UINT8 uIndex, bool& bSelledFlag)
{
	if (uIndex > MAX_SLOT)
	{
		return false;
	}
	bSelledFlag = m_SelledFlag[uIndex] == 1 ? true : false;
	return true;
}
//===========================================
bool CPetShop::EnterMap()
{
	CSynchMap* pSynchMap = GetSynchManager()->GetSynchMap(m_ShopPos.m_iStageID, m_ShopPos.m_iMapGroupID, m_ShopPos.m_iIndunID);
	if(pSynchMap)
	{
		m_ShopPos.m_uiRegionID = pSynchMap->CalcRegion(m_ShopPos.m_PosX, m_ShopPos.m_PosY);
		if(m_ShopPos.m_uiRegionID > 0)
		{
			CCharacter* pTarget = NULL;
			UINT32 targetID = 0;

			SynchRegionSet aroundRegions;
			OBJECT_LIST	vObjects = {0,};
			UINT16 pos = 0;
			CSessionContext* pSessionContext = NULL;
			GU_ID guid = 0;

			pSynchMap->CalcAroundRegions(m_ShopPos.m_uiRegionID,aroundRegions,true);
			for(register int i=0;i<9;++i)
			{
				pSynchMap->GetBelongedObjects(aroundRegions.elements[i],CLASS_ID_AVATAR,vObjects);
				for(pos = vObjects.begin();pos < vObjects.end();++pos)
				{
					targetID = vObjects.uiObjectList[pos];

					if(targetID < 1) continue;
					pTarget = GetPCMgr()->Find(targetID);
					CLTAutoPtr<CCharacter> apEvent2(pTarget);
					if(pTarget)
					{
						pSessionContext = pTarget->GetSocketContext();
						if(pSessionContext && pSessionContext->IsValidSocketHandle())
						{
							SendSynchPacket(pTarget->GetSocketContext(), NAV_SC_INSIGHT);
						}
						else
						{
							guid = GetGlobalID(CLASS_ID_AVATAR,targetID);
							pSynchMap->Delete(aroundRegions.elements[i],guid);
						}
					}
					else
					{
						guid = GetGlobalID(CLASS_ID_AVATAR,targetID);
						pSynchMap->Delete(aroundRegions.elements[i],guid);
					}
				}
				vObjects.clear();
			}

			pSynchMap->Insert(m_ShopPos.m_uiRegionID,GetGUID());

			return true;
		}

		return false;
	}

	return false;
}
void CPetShop::LeaveMap()
{
	CSynchMap* pSynchMap = GetSynchManager()->GetSynchMap(m_ShopPos.m_iStageID, m_ShopPos.m_iMapGroupID, m_ShopPos.m_iIndunID);
	if(pSynchMap)
	{
		if(m_ShopPos.m_uiRegionID > 0)
		{
			CCharacter* pTarget = NULL;
			UINT32 targetID = 0;

			SynchRegionSet aroundRegions;
			OBJECT_LIST	vObjects = {0,};
			UINT16 pos = 0;
			CSessionContext* pSessionContext = NULL;
			GU_ID guid = 0;

			pSynchMap->CalcAroundRegions(m_ShopPos.m_uiRegionID,aroundRegions,true);
			for(register int i=0;i<9;++i)
			{
				pSynchMap->GetBelongedObjects(aroundRegions.elements[i],CLASS_ID_AVATAR,vObjects);
				for(pos = vObjects.begin();pos < vObjects.end();++pos)
				{
					targetID = vObjects.uiObjectList[pos];

					if(targetID < 1) continue;
					pTarget = GetPCMgr()->Find(targetID);
					CLTAutoPtr<CCharacter> apEvent2(pTarget);
					if(pTarget)
					{
						pSessionContext = pTarget->GetSocketContext();
						if(pSessionContext && pSessionContext->IsValidSocketHandle())
						{
							SendSynchPacket(pTarget->GetSocketContext(), NAV_SC_OUTOFSIGHT);
						}
						else
						{
							guid = GetGlobalID(CLASS_ID_AVATAR,targetID);
							pSynchMap->Delete(aroundRegions.elements[i],guid);
						}
					}
					else
					{
						guid = GetGlobalID(CLASS_ID_AVATAR,targetID);
						pSynchMap->Delete(aroundRegions.elements[i],guid);
					}
				}
				vObjects.clear();
			}

			pSynchMap->Delete(m_ShopPos.m_uiRegionID,GetGUID());
			m_ShopPos.m_uiRegionID = INVALID_REGIONID;
		}
	}
}

void CPetShop::Process(const float& fElapsedTime)
{

}
void CPetShop::SendSynchPacket(CSessionContext* pSessionContext,const PACKETID& packetID)
{
	if(!pSessionContext) return;

	SENDPACKET_WITH_SENDQUEUE_BEGIN(packetID)
		if(!MakePacket(packetID,packet))
			return ;
	SENDPACKET_WITH_SENDQUEUE_END(pSessionContext)
}

bool CPetShop::MakePacket(PACKETID packetID,CPacketComposer& packet)
{
	if(packetID == NAV_SC_INSIGHT)
	{
		packet << GetGUID();				//	(GU_ID, unsigned __int64)
		//	加入宠物商店的内容,暂时就这样设置
		packet << m_ShopFrame.nStyleType;	//	(int)
		//	商店的名字
		packet.PushBack(m_ShopFrame.szShopName, LEN_NAME);
		//	商城的位置
		packet << m_ShopPos.m_iIndunID;		//	UINT32
		packet << m_ShopPos.m_iMapGroupID;	//	UINT
		packet << m_ShopPos.m_iStageID;		//	UINT
		packet << m_ShopPos.m_PosX;			//	INT
		packet << m_ShopPos.m_PosY;			//	INT
		packet << m_ShopPos.m_uiRegionID;	//	UINT32
		//	摆摊商店的宠物
		packet << m_petitemID;				//	ITEMID,UINT32
		packet << m_petLevel;				//	INT
		packet.PushBack(m_szPetName, LEN_NAME);
		packet.PushBack(m_szCharName, LEN_NAME);
	}
	else if(packetID == NAV_SC_OUTOFSIGHT)
	{
		packet << GetGUID();
	}
	else 
	{
		return false;
	}

	return true;
}
void CPetShop::BroadCastMsg(CPacketComposer& packet)
{
	for (size_t sIndex = 0; sIndex < m_vecBuyers.size(); ++sIndex)
	{
		CHARID charID = m_vecBuyers.at(sIndex);
		CPC *pPC = GetPCMgr()->FindByCharID(charID);
		if (pPC != NULL)
		{
			SENDPACKET2(pPC, packet);
		}
	}
}

bool CPetShop::EnterShop(CHARID charID)
{
	m_vecBuyers.push_back(charID);
	return true;
}
bool CPetShop::LeaveShop(CHARID charID)
{
	for (vector<CHARID>::iterator _ito = m_vecBuyers.begin(); _ito != m_vecBuyers.end(); ++_ito)
	{
		if (*_ito == charID)
		{
			m_vecBuyers.erase(_ito);
			return true;
		}
	}
	return false;
}

void CPetShop::SetPetItemID(ITEMID itemID)
{
	m_petitemID = itemID;
}
void CPetShop::SetPetLevel(int nLevel)
{
	m_petLevel = nLevel;
}
ITEMID CPetShop::GetPetItemID()
{
	return m_petitemID;
}
int CPetShop::GetPetLevel()
{
	return m_petLevel;
}

int CPetShop::GetCurSSP()
{
	return m_nCurSSP;
}
void CPetShop::SetCurSSP(int nSSP)
{
	m_nCurSSP = nSSP;
}

void CPetShop::SetShopDeduceTime(time_t time_d)
{
	m_timeShopDeductSsp = time_d;
}

time_t CPetShop::GetShopDeduceTime()
{
	return m_timeShopDeductSsp;
}

void CPetShop::Shout(char szContent[50])
{
	int nUseSSP = GET_GLOBAL_VALUE(LOGIC_VALUE_PET_SHOUT_USE_SSP);
	if (nUseSSP == 0)
	{
		nUseSSP = 20;
	}

	int nCurSSP = GetCurSSP();
	if (nCurSSP < nUseSSP)
	{
		return ;
	}

	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) 
	{
		return;
	}
	BYTE byType = 3;
	pMsg->Init(ITEM_SD_PET_DEDUCT_SSP);
	*pMsg << GetItemNo();
	*pMsg << nUseSSP;
	*pMsg << GetCharID();
	*pMsg << byType;	
	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		return;
	}

	GLOBAL_STRING_ID error = 0;
	UINT8 uSlotIndex = 0;
	CPacketComposer packet(PET_SC_SHOUT);
	packet << this->GetGUID();
	packet << error;
	packet << uSlotIndex;
	packet.PushBack(szContent, 50); 

	//	向周边的玩家发送信息
	CSynchMap* pSynchMap = GetSynchManager()->GetSynchMap(m_ShopPos.m_iStageID, m_ShopPos.m_iMapGroupID, m_ShopPos.m_iIndunID);
	if(pSynchMap)
	{
		if(m_ShopPos.m_uiRegionID > 0)
		{
			CCharacter* pTarget = NULL;
			UINT32 targetID = 0;

			SynchRegionSet aroundRegions;
			OBJECT_LIST	vObjects = {0,};
			UINT16 pos = 0;
			CSessionContext* pSessionContext = NULL;
			GU_ID guid = 0;

			pSynchMap->CalcAroundRegions(m_ShopPos.m_uiRegionID,aroundRegions,true);
			for(register int i=0;i<9;++i)
			{
				pSynchMap->GetBelongedObjects(aroundRegions.elements[i],CLASS_ID_AVATAR,vObjects);
				for(pos = vObjects.begin();pos < vObjects.end();++pos)
				{
					targetID = vObjects.uiObjectList[pos];

					if(targetID < 1) continue;
					pTarget = GetPCMgr()->Find(targetID);
					CLTAutoPtr<CCharacter> apEvent2(pTarget);
					if(pTarget)
					{
						pSessionContext = pTarget->GetSocketContext();
						if(pSessionContext && pSessionContext->IsValidSocketHandle())
						{
							SENDPACKET2(pTarget, packet);
						}
					}	
				}
				vObjects.clear();
			}			
		}
	}
}

void CPetShop::SetPetName(char szPetName[LEN_NAME])
{
	memcpy(m_szPetName, szPetName, LEN_NAME);
}
void CPetShop::SetCharName(char szCharName[LEN_NAME])
{
	memcpy(m_szCharName, szCharName, LEN_NAME);
}