#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"
#include "PCMain.h"

#include "GeoObject.h"
#include "../LataleGameLogic/SystemManager.h"

#include "../LataleGameLogic/CashShopInfo.h"
#include "../LataleGameLogic/CashShopInfoManager.h"
#include "../LataleGameLogic/CashJobManager.h"
#include "../LataleGameLogic/GiftManager.h"
#include "../LataleGameLogic/Localize.h"

#include "OSPConnectorThread.h"

#include "Connector2OSP.h"
#include "../ospapi/OSPAPI.h"
#include "../ospapi/OSPPacket.h"

#include "MovingObject.h"
#include "../LataleGameLogic/GlobalSys.h"
#include "../LataleGameLogic/Localize.h"

#include "Thread_DynamicLoading.h"
#include "../LataleGameLogic/BugleInfoList.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern int g_iOSPCashShopMode;
extern int g_iOSPMode;

extern int g_iHotCashShopMode;

extern CConnector2OSP g_Connector2OSP;
extern WORLD_ID g_WorldID;
#include "ConnectorGS2MS.h"
extern CConnectorGS2MS g_Connector2MS;

extern CThread_DynamicLoading* g_pThread_DynamicLoading;
extern int g_iServerType;

void CPCMain::SendPacket_TOOL_GM_CASHSHOP(UINT32 uiSessionIDForTS, UINT32 uiSessionID, UINT16 worldID, UINT16 serverID, UINT8 optionFlags, UINT uiErrorID)
{
	CPacketComposer packet(TOOL_GM_CASHSHOP);
	packet << uiSessionIDForTS;
	packet << uiSessionID;
	packet << worldID;
	packet << serverID;
	packet << optionFlags;
	packet << uiErrorID;
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// Ä³½¬¼¥ ¿­±â
bool CPCMain::OpenCashShop()
{
	// ¿ÀÇÂ
	if(GetCashShopInfoManager()->GetStatus()== 0) // ¸®·Îµù ÁßÀÌ¸é
	{
		g_iOSPCashShopMode = 0; // ¿ø·¡ºÎÅÍ 0 ÀÌ°Ú¸¸ È¤½Ã ¸ô¶ó¼­
		return false;
	}

	g_iOSPCashShopMode = 1;
	return true;
}

// Ä³½¬¼¥ ´Ý±â
void CPCMain::CloseCashShop()
{
	// Ä³½¬¼¥ºí·°Å·
	g_iOSPCashShopMode = 0;

#ifdef __USE_FIELD_CASH
	// 20080416 mijin ÃßÃµ»óÇ° ºí·°Å·
	// Ä³½¬¼¥ÀÌ ´ÝÀ¸¸é ÃßÃµ»óÇ°µµ ´ÝÈù´Ù
	g_iHotCashShopMode = 0;
#endif

	// ¸ðµç À¯Àú¸¦ DOING_CASHSHOP -> DOING_CASHSHOP_OUT
	GetPCMgr()->GoOutCashShop();

#ifdef __USE_FIELD_CASH
	//Áö¿¥Åø¿¡ ÀÇÇÑ ÃßÃµ»óÇ° º¯°æ»óÅÂ¸¦ ¸ðµç pcµé¿¡°Ô Àü¼Û
	CPacketComposer packet(CASHSHOP_SC_HOT_STATUS);
	packet << g_iHotCashShopMode;

	GetPCMgr()->BroadcastPacket(packet);
#endif
}


bool CPCMain::ReLoadCashShop( UINT32 uiSessionIDForTS, UINT32 uiSessionID, UINT16 worldID, UINT16 serverID, UINT8 optionFlags)
{
	// ºí·°Å·
	g_iOSPCashShopMode = 0;

	//// Ä³½¬¼¥ ¸®·Îµù Áß...

	// °ÅÀÇ ´Ù¸¥ ¸í·É¾î¿¡ ÀÇÇØ¼­ ½º·¹µå°¡ ÀÌ¿ëÁßÀÎ »óÅÂ...  
	if(g_pThread_DynamicLoading)
	{
		TCHAR szError[1000];
		sprintf(szError, "[CASH SHOP] (%d %d %d %d %d) g_pThread_DynamicLoading (true), g_iOSPCashShopMode(%d), Status (%d) \n", uiSessionIDForTS, uiSessionID, worldID, serverID, optionFlags, g_iOSPCashShopMode, GetCashShopInfoManager()->GetStatus());
		SC_ERROR(szError);

		assert(false && "Already the thread was created.");
		return false;
	}

	g_pThread_DynamicLoading = new CThread_DynamicLoading;
	if(!g_pThread_DynamicLoading)
	{
		TCHAR szError[1000];
		sprintf(szError, "CPCMain::ReLoadCashShop (%d %d %d %d %d) g_pThread_DynamicLoading (NULL), g_iOSPCashShopMode(%d), Status (%d) \n", uiSessionIDForTS, uiSessionID, worldID, serverID, optionFlags, g_iOSPCashShopMode, GetCashShopInfoManager()->GetStatus());
		SC_ERROR(szError);

		assert(false && "g_pThread_DynamicLoading == NULL");
		return false;
	}

	if(!g_pThread_DynamicLoading->Create())
	{
		Log_WriteToFile(CLogManager2::LOG_START,"CThread_DynamicLoading::Create(CASHSHOP) : %s",STRING_FAILED);
		assert(false && "g_pThread_DynamicLoading->Create() was failed.");
		return false;
	}
	else
		Log_WriteToFile(CLogManager2::LOG_START,"CThread_DynamicLoading::Create(%d,CASHSHOP) : %s",g_pThread_DynamicLoading->GetThreadID(),STRING_OK);

	CDynamicLoadingJobMsg* pMsg = g_pThread_DynamicLoading->GetJobMsg();
	pMsg->Init(1); // 1: Cashshop 2:..... 
	*pMsg << uiSessionIDForTS; 
	*pMsg << uiSessionID;
	*pMsg << worldID;
	*pMsg << serverID;
	*pMsg << optionFlags;

	// Ä³½¬¼¥µ¥ÀÌÅ¸ ´ë±â»óÅÂ
	GetCashShopInfoManager()->SetStatus(0);

	// ¸ðµç À¯Àú¸¦ DOING_CASHSHOP -> DOING_CASHSHOP_OUT
	GetPCMgr()->GoOutCashShop();

	g_pThread_DynamicLoading->Run();
	
	return true;
}

int CPCMain::FieldOutForCashShop(CPC* pPC)
{
	CSynchMap* pSynchMapGroup = GetSynchManager()->GetSynchMap(pPC->GetStageID(), pPC->GetMapGroupID(),pPC->GetIndunID());
	if(!pSynchMapGroup)	 return ErrFatalError;

	SynchRegionSet outofsight;
	pSynchMapGroup->CalcAroundRegions(pPC->GetRegionID(),outofsight,true);

	OBJECT_LIST	vTemp = {0,};
	for(register int i=0;i<9;++i) 
	{
		if(outofsight.elements[i]>0)
		{
			pSynchMapGroup->GetBelongedObjects(outofsight.elements[i],CLASS_ID_AVATAR,vTemp);
			if(!vTemp.empty())
			{
				UINT16 pos;
				UINT32 targetID;

				for(pos = vTemp.begin();pos!=vTemp.end();++pos)
				{
					targetID = vTemp.uiObjectList[pos];
					if(targetID == pPC->GetID()) continue; 

					CPC* pTarget = GetPCMgr()->Find(targetID);								// PC ¸ñ·Ï °ü¸®
					CLTAutoPtr<CPC> apPC2(pTarget);
					if(pTarget)
					{
						pPC->SendSynchPacket(pTarget->GetSocketContext(),NAV_SC_OUTOFSIGHT);			// ME ==OUTOFSIGHT==> TARGET
					}
				}
				vTemp.clear();
			}
		}
	}
	return ErrNoError;
}

#ifndef __USE_FIELD_CASH
int CPCMain::Proc_CASHSHOP_CS_IN(CPC *pPC, int iMajorVer, int iMinorVer)
{
	// »óÅÂÃ¼Å·
	if(pPC->GetPermission() == 0)
	{
		if(!g_iOSPCashShopMode) return ErrNotOpenCashShop;
	}

	if(!GetCashShopInfoManager()->GetStatus()) return ErrNotOpenCashShop;

	if(GetLocalizationManager()->GetFlag(LOCAL_DEFINE_CASHSHOP)) return ErrNotOpenCashShop;

	if(!pPC->CheckDoing(DOING_PLAY)) return ErrInvalidDoing;
	if(pPC->IsBlock()) return ErrInvalidBlocking;
	if(pPC->IsSetCounter(MASK(BATTLE))) return ErrIsBattle;

	if (PEERTYPE_SERVER_IDS == g_iServerType || PEERTYPE_SERVER_PS == g_iServerType) return ErrInvalidDoing;
	
	// ¹öÀüÃ¼Å©
	if(GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_MAJOR) != iMajorVer) return ErrCashShopMajorVer; 

	if(GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_MINOR) != iMinorVer) 
	{
		// Minor µ¥ÀÌÅ¸ ÃÊ±âÈ­
		SendPacket_CASHSHOP_SC_MINOR_INFO(pPC, 0);
	}
	
	// ´Ù¸¥ À¯Àú¿¡°Ô ³ª¸¦ Áö¿ì¶ó°í ÇÑ´Ù
	FieldOutForCashShop(pPC);

	// »óÅÂ¼¼ÆÃ
	pPC->SetCounter(CASHSHOP_STATUS);
	pPC->SetDoing(DOING_CASHSHOP);
	
	SendPacket_CASHSHOP_SC_IN(pPC, LT_NO_ERROR, GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_MINOR));
	
	// ÆÀ¿øÁ¤º¸¸¦ °»½ÅÇÕ´Ï´Ù.
	if(0 < pPC->GetTeamID())
	{
		UpdateMemberForTeam(pPC);
	}

	return ErrNoError;
}

#else
int CPCMain::Proc_CASHSHOP_CS_IN(CPC *pPC, int iMajorVer, int iMinorVer, int iHotVer)
{
	// »óÅÂÃ¼Å·
	if(pPC->GetPermission() == 0)
	{
		if(!g_iOSPCashShopMode) return ErrNotOpenCashShop;
	}

	if(!GetCashShopInfoManager()->GetStatus()) return ErrNotOpenCashShop;

	if(GetLocalizationManager()->GetFlag(LOCAL_DEFINE_CASHSHOP)) return ErrNotOpenCashShop;

	if(!pPC->CheckDoing(DOING_PLAY)) return ErrInvalidDoing;
	if(pPC->IsBlock()) return ErrInvalidBlocking;
	if(pPC->IsSetCounter(MASK(BATTLE))) return ErrIsBattle;
	if (PEERTYPE_SERVER_IDS == g_iServerType || PEERTYPE_SERVER_PS == g_iServerType) return ErrInvalidDoing;

	// ¹öÀüÃ¼Å©
	if(GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_MAJOR) != iMajorVer) return ErrCashShopMajorVer; 

	if(GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_MINOR) != iMinorVer) 
	{
		// Minor µ¥ÀÌÅ¸ ÃÊ±âÈ­
		SendPacket_CASHSHOP_SC_MINOR_INFO(pPC, 0);
	}

	if(GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_HOT) != iHotVer) 
	{
		// ÃßÃµ»óÇ° µ¥ÀÌÅ¸ ÃÊ±âÈ­
		SendPacket_CASHSHOP_SC_HOT_INFO(pPC, 0);
	}

	
	// ´Ù¸¥ À¯Àú¿¡°Ô ³ª¸¦ Áö¿ì¶ó°í ÇÑ´Ù
	FieldOutForCashShop(pPC);

	// »óÅÂ¼¼ÆÃ
	pPC->SetCounter(CASHSHOP_STATUS);
	pPC->SetDoing(DOING_CASHSHOP);
	
	SendPacket_CASHSHOP_SC_IN(pPC, LT_NO_ERROR, GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_MINOR), GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_HOT));
	
	// ÆÀ¿øÁ¤º¸¸¦ °»½ÅÇÕ´Ï´Ù.
	if(0 < pPC->GetTeamID())
	{
		UpdateMemberForTeam(pPC);
	}

	return ErrNoError;
}
#endif
void CPCMain::SendPacket_CASHSHOP_SC_MINOR_INFO(CPC *pPC, GLOBAL_STRING_ID iErrorMsg)
{

	//// Ãß°¡
	//CASHSHOP_SC_MINOR_INIT,
	//// GLOBAL_STRING_ID		iErrorMsg;
	//// GU_ID				globalID;
	CPacketComposer packet(CASHSHOP_SC_MINOR_INIT);
	packet << (GLOBAL_STRING_ID) 0;
	packet << pPC->GetGUID();
	SENDPACKET2(pPC, packet);

	//// Ãß°¡
	//CASHSHOP_SC_MINOR_INFO,
	//// GLOBAL_STRING_ID		iErrorMsg;
	//// GU_ID				globalID;
	//// UINT16				nShopInfo;
	//// CASHSHOP_INFO		ShopInfos[];		

	if(iErrorMsg != LT_NO_ERROR)
	{
		CPacketComposer packet(CASHSHOP_SC_MINOR_INFO);
		packet << iErrorMsg;
		SENDPACKET2(pPC, packet);
	}
	else
	{

		const UINT16 iMaxCount = 20;
		UINT16 iCurrCount = 0;
		CASHSHOP_INFO* pMinorInfo[iMaxCount] = {NULL,};
		CCashShopInfoManager::hmCashShopMinorList::iterator pos2 = GetCashShopInfoManager()->m_hmCashShopMinorList.begin();

		while(pos2 != GetCashShopInfoManager()->m_hmCashShopMinorList.end())
		{
			pMinorInfo[iCurrCount] = (*pos2).second;
			++iCurrCount;

			if(iCurrCount == iMaxCount )
			{
				// ÆÐÅ¶ º¸³»±â
				CPacketComposer packet(CASHSHOP_SC_MINOR_INFO);
				packet << (GLOBAL_STRING_ID)0;
				packet << pPC->GetGUID();
				packet << iCurrCount;
				for(int i = 0; i < iCurrCount ; ++i)
				{
					packet.PushBack(pMinorInfo[i], sizeof(CASHSHOP_INFO));
				}
				iCurrCount = 0;
				ZeroMemory(pMinorInfo,sizeof(PCASHSHOP_INFO)*iMaxCount);
				SENDPACKET2(pPC, packet);
			}
			++pos2;
		}	

		if(iCurrCount > 0)
		{
			// ÆÐÅ¶ º¸³»±â
			CPacketComposer packet(CASHSHOP_SC_MINOR_INFO);
			packet << (GLOBAL_STRING_ID)0;
			packet << pPC->GetGUID();
			packet << iCurrCount;
			for(int i = 0; i < iCurrCount ; ++i)
			{
				packet.PushBack(pMinorInfo[i], sizeof(CASHSHOP_INFO));
			}
			SENDPACKET2(pPC, packet);
		}
	}
}
#ifndef __USE_FIELD_CASH
void CPCMain::SendPacket_CASHSHOP_SC_IN(CPC *pPC, GLOBAL_STRING_ID iErrorMsg, int iMinorVer /* = 0 */)
{
	CPacketComposer packet(CASHSHOP_SC_IN);
	packet << iErrorMsg;

	if(iErrorMsg == LT_NO_ERROR)
	{
		packet << pPC->GetGUID();
		packet << iMinorVer;

		if(g_iOSPMode == SITE_GAMEPOT)		// SSN --> Token
		{
			UINT8 uiTokenLen = _tcslen(pPC->GetSSN());
			if(uiTokenLen > 0)
			{
				uiTokenLen += 1;		// for NULL
				packet << uiTokenLen;
				packet.PushBack(pPC->GetSSN(),uiTokenLen);
			}
		}
		else // 2008.07.07 dhpark SITE_OGPÃß°¡¿¡ µû¶ó¼­ À§ÀÇ °æ¿ì¿Ü¿¡´Â ¸ðµÎ iDID¸¦ ÇÊ¿ä·ÎÇÏ°Ô ¼öÁ¤ÇÕ´Ï´Ù.
		{
			packet.PushBack(pPC->GetDID());
		}

		if(g_iOSPMode == SITE_SANDA)
		{
			USER_EXTEND_DATA *ptExtendData = pPC->GetExtendData();
			packet << ptExtendData->nTryItemCount;
			packet.PushBack(ptExtendData->tTryItem, sizeof(ITEMID)*(ptExtendData->nTryItemCount));
		}
	}

	SENDPACKET2(pPC, packet);
}
#else
void CPCMain::SendPacket_CASHSHOP_SC_IN(CPC *pPC, GLOBAL_STRING_ID iErrorMsg, int iMinorVer /* = 0 */, int iHotVer)
{
	CPacketComposer packet(CASHSHOP_SC_IN);
	packet << iErrorMsg;

	if(iErrorMsg == LT_NO_ERROR)
	{
		packet << pPC->GetGUID();
		packet << iMinorVer;
		packet << iHotVer;

		if(g_iOSPMode == SITE_GAMEPOT)		// SSN --> Token
		{
			UINT8 uiTokenLen = _tcslen(pPC->GetSSN());
			if(uiTokenLen > 0)
			{
				uiTokenLen += 1;		// for NULL
				packet << uiTokenLen;
				packet.PushBack(pPC->GetSSN(),uiTokenLen);
			}
		}
		else // 2008.07.07 dhpark SITE_OGPÃß°¡¿¡ µû¶ó¼­ À§ÀÇ °æ¿ì¿Ü¿¡´Â ¸ðµÎ iDID¸¦ ÇÊ¿ä·ÎÇÏ°Ô ¼öÁ¤ÇÕ´Ï´Ù.
		{
			packet.PushBack(pPC->GetDID());
		}

		if(g_iOSPMode == SITE_SANDA)
		{
			USER_EXTEND_DATA *ptExtendData = pPC->GetExtendData();
			packet << ptExtendData->nTryItemCount;
			packet.PushBack(ptExtendData->tTryItem, sizeof(ITEMID)*(ptExtendData->nTryItemCount));
		}
	}

	SENDPACKET2(pPC, packet);
}
#endif
//////////////////////////////////////////////////////////////////////////

int CPCMain::Proc_CASHSHOP_CS_OUT(CPC *pPC)
{
	// »óÅÂÃ¼Å·
	{
		if(!pPC->CheckDoing(DOING_CASHSHOP) && !pPC->CheckDoing(DOING_CASHSHOP_OUT) ) return ErrInvalidDoing;
	}

	// ´Ù¸¥À¯Àú¿¡°Ô pPCÀÇ Á¤º¸¸¦ ´Ù½Ã ³¯·ÁÁÜ.
	CSynchMap* pSynchMapGroup = GetSynchManager()->GetSynchMap(pPC->GetStageID(), pPC->GetMapGroupID(), pPC->GetIndunID());
	if(!pSynchMapGroup)	return ErrFatalError;

	SynchRegionSet insight;
	pSynchMapGroup->CalcAroundRegions(pPC->GetRegionID(),insight,true);

	pPC->UnsetCounter(CASHSHOP_STATUS);
	OBJECT_LIST	vTemp = {0,};

	for(register int i=0;i<9;++i) 
	{
		// me == NAV_SC_INSIGHT==> aroundObjects
		if(insight.elements[i]>0)
		{
			pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_AVATAR,vTemp);
			pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_MOB_FIRST,vTemp);
			pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_MAPEVENT_FIRST,vTemp);
			pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_LOOTING_BAG,vTemp);
#ifdef __ADD_CHATROOM
			pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_CHATROOM_OBJECT,vTemp);
#endif
			pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_MSGBOARD_OBJECT,vTemp);
			pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_PET_SHOP_OBJECT,vTemp);
			if(!vTemp.empty())
			{
				pPC->SendInsightPacket2(pPC->GetSocketContext(),vTemp,pPC->GetID());
				vTemp.clear();
			}
		}
	}

	// Á×Àº »óÅÂÀÌ¸é Revival Time Àç»õÆÃ
	if(pPC->IsDead())
		pPC->SetRevivalTime(GetTickCount() + 5*60*1000);			// 3ºÐÈÄ ÀÚµ¿ ºÎÈ° ÇÁ·Î¼¼½º ½ÃÀÛ

	// »óÅÂÇØÁ¦
	{
		pPC->SetDoing(DOING_PLAY);
		SendPacket_CASHSHOP_SC_OUT(pPC, LT_NO_ERROR);
		// ÆÀ¿øÁ¤º¸¸¦ °»½ÅÇÕ´Ï´Ù.
		if(0 < pPC->GetTeamID())
		{
			UpdateMemberForTeam(pPC);
		}
	}

	return ErrNoError;
}

void CPCMain::SendPacket_CASHSHOP_SC_OUT(CPC *pPC, GLOBAL_STRING_ID iErrorMsg)
{
	CPacketComposer packet(CASHSHOP_SC_OUT);
	packet << iErrorMsg;

	if(iErrorMsg == LT_NO_ERROR)
	{
		packet << pPC->GetGUID();
	}

	SENDPACKET2(pPC, packet);
}

//////////////////////////////////////////////////////////////////////////
// Ä³½¬¼¥ ±âº» Á¤º¸
int CPCMain::Proc_CASHSHOP_CS_INFO(CPC *pPC)
{
	// »óÅÂÃ¼Å·
	if(pPC->GetPermission() == 0)
	{
		if(!g_iOSPCashShopMode) return ErrNotOpenCashShop;
	}

	if(!GetCashShopInfoManager()->GetStatus()) return ErrNotOpenCashShop;
	if(GetLocalizationManager()->GetFlag(LOCAL_DEFINE_CASHSHOP)) return ErrNotOpenCashShop;
	if(!pPC->CheckDoing(DOING_CASHSHOP)) return ErrInvalidDoing;
	if(pPC->IsBlock()) return ErrInvalidBlocking;

	CCashJobMsg *pMsg = NULL;
	unsigned int iSeqID = 0;

	// Ä³½¬Àâ µî·Ï
	pMsg = GetCashJobManager()->AllocCashJobMsg();
	if(!pMsg) return ErrMemoryAllocation;

	iSeqID = g_Connector2OSP.GetNextSequenceID(); 
	pMsg->Init(iSeqID,CASHSHOP_JOB_INFO, pPC->GetLoginID(), pPC->GetCharID());
	if(!GetCashJobManager()->AddCashJob(pMsg))
	{
		GetCashJobManager()->Free(pMsg);
		return ErrFatalError;
	}

	// OSP ¿¡ Ä³½¬ Á¤º¸ ¿äÃ»
	TCHAR szReservedFields[1024] = {0,};
	g_Connector2OSP.ReservedFields_Add(szReservedFields,"DID=",pPC->GetDID());					// OSP¿¡¼­ °ñ¶ó¾²ÀÌ°Ô µÊ.
	g_Connector2OSP.ReservedFields_Add(szReservedFields,":UIP=",pPC->GetPeerIPAddress());

	if(!g_Connector2OSP.CMD_G2O_GET_MONEY(pPC->GetLoginID(),iSeqID,szReservedFields))
	{
		CCashJobMsg tCashJob;
		GetCashJobManager()->PopCashJob(iSeqID, &tCashJob);

		TCHAR szError[1000]= {0,};
		sprintf(szError,"Proc_CASHSHOP_CS_INFO  [CMD_G2O_GET_MONEY] [%d %d %s %d %d] \n", pPC->GetUserID(), pPC->GetCharID(), pPC->GetName(), pPC->GetDoing(), pPC->IsBlock());
		SC_ERROR(szError);

		return ErrFailSendOSP;
	}

	// ºí·°¼¼ÆÃ
	Log_WriteToFile(CLogManager2::LOG_START,"ËûÏçS1¼àÊÓ--0002 \n");
	pPC->SetBlock();

	return ErrNoError;
}

void CPCMain::Proc_CASHSHOP_JOB_INFO(CPC *pPC, int iError, int iOz, int iMileage,const TCHAR *pBuffer)
{
	UNREFERENCED_PARAMETER(pBuffer);

	// ºí·°ÇØÁ¦
	pPC->UnsetBlock();

	pPC->SetCash(iOz, iMileage);

	if(!iError)
	{
		int iNumOfContainerItems = 0;
		CONTAINER_ITEM tContainerItem[MAX_CONTAINER_SLOT] = {CONTAINER_TYPE_INVALID,0,0,};

		for(UINT8 iSlot = SLOT_START_INDEX; pPC->GetMaxSlot((CONTAINER_TYPE)INVENTORY_CASH) >= iSlot ; ++iSlot)
		{
			if(pPC->MakeContainerItem((CONTAINER_TYPE)INVENTORY_CASH,iSlot,&tContainerItem[iNumOfContainerItems]))
			{
				++iNumOfContainerItems;
			}
		}

		SendPacket_CASHSHOP_SC_INFO(pPC, LT_NO_ERROR, iOz, iMileage ,(UINT16)iNumOfContainerItems, tContainerItem);
		SendPacket_CASHSHOP_SC_WISH_LIST(pPC);
		return ;
	}
	else
	{
		TCHAR szError[1000]= {0,};
		sprintf(szError,"CASHSHOP_JOB_INFO %d [%d %d %s %d %d] %d %d\n", iError, pPC->GetUserID(), pPC->GetCharID(), pPC->GetName(), pPC->GetDoing(), pPC->IsBlock(),iOz , iMileage);
		SC_ERROR(szError);

		SendPacket_CASHSHOP_SC_INFO(pPC, iError);
	}

	return ;
}

void CPCMain::SendPacket_CASHSHOP_SC_INFO(CPC *pPC, GLOBAL_STRING_ID iErrorMsg, unsigned int iOz, unsigned int iMileage,UINT16 iNumOfItem, CONTAINER_ITEM tContainerItems[])
{
	CPacketComposer packet(CASHSHOP_SC_INFO);
	packet << iErrorMsg;

	if(iErrorMsg == LT_NO_ERROR)
	{
		DECLARE_VAR(TCHAR,szID,MAX_LEN_ID);

		_tcsncpy(szID,pPC->GetLoginID(),MAX_LEN_ID);

		packet << pPC->GetGUID();
		packet.PushBack(iOz);
		packet.PushBack(iMileage);
		packet.PushBack(iNumOfItem);
		packet.PushBack(tContainerItems, sizeof(CONTAINER_ITEM)*iNumOfItem);
	}

	if(pPC->CheckDoing(DOING_CASHSHOP)) // Å¬¶óÀÌ¾ðÆ® ¿äÃ»
		SENDPACKET2(pPC, packet);
	return;
}

//////////////////////////////////////////////////////////////////////////
// Ä³½¬¼¥ °»½Å¹öÆ°¿¡¼­ ¹ß»ý
int CPCMain::Proc_CASHSHOP_CS_CASH(CPC *pPC)
{
	// »óÅÂÃ¼Å·
	if(!g_iOSPCashShopMode) return ErrNotOpenCashShop;
	if(GetLocalizationManager()->GetFlag(LOCAL_DEFINE_CASHSHOP)) return ErrNotOpenCashShop;
	if(!pPC->CheckDoing(DOING_CASHSHOP)) return ErrInvalidDoing;
	if(pPC->IsBlock()) return ErrInvalidBlocking;

	// Ä³½¬Àâ µî·Ï
	CCashJobMsg *pMsg = GetCashJobManager()->AllocCashJobMsg();
	if(!pMsg) return ErrMemoryAllocation;

	unsigned int iSeqID = g_Connector2OSP.GetNextSequenceID(); //
	pMsg->Init(iSeqID,CASHSHOP_JOB_CASH, pPC->GetLoginID(), pPC->GetCharID());
	if(!GetCashJobManager()->AddCashJob(pMsg))
	{
		GetCashJobManager()->Free(pMsg);
		return ErrFatalError;
	}

	TCHAR szReservedFields[1024] = {0,};
	g_Connector2OSP.ReservedFields_Add(szReservedFields,"DID=",pPC->GetDID());					// OSP¿¡¼­ °ñ¶ó¾²ÀÌ°Ô µÊ.
	g_Connector2OSP.ReservedFields_Add(szReservedFields,":UIP=",pPC->GetPeerIPAddress());

	if(!g_Connector2OSP.CMD_G2O_GET_MONEY(pPC->GetLoginID(),iSeqID,szReservedFields))
	{
		CCashJobMsg tCashJob;
		GetCashJobManager()->PopCashJob(iSeqID, &tCashJob);

		TCHAR szError[1000]= {0,};
		sprintf(szError,"Proc_CASHSHOP_CS_CASH  [CMD_G2O_GET_MONEY] [%d %d %s %d %d] \n", pPC->GetUserID(), pPC->GetCharID(), pPC->GetName(), pPC->GetDoing(), pPC->IsBlock());
		SC_ERROR(szError);

		return ErrFailSendOSP;
	}

	// ºí·°¼¼ÆÃ
	//pPC->SetBlock();
	return ErrNoError;
}


void CPCMain::Proc_CASHSHOP_JOB_CASH(CPC *pPC, int iError, int iOz, int iMileage, const TCHAR* /*pBuffer*/)
{
	// ºí·°ÇØÁ¦
	//pPC->UnsetBlock();

	pPC->SetCash(iOz, iMileage);

	if(!iError)
	{
		SendPacket_CASHSHOP_SC_CASH(pPC, LT_NO_ERROR, iOz , iMileage );
	}
	else
	{
		TCHAR szError[1000] = {0,};
		sprintf(szError,"CASHSHOP_JOB_CASH %d [%d %d %s %d %d] %d %d\n",iError, pPC->GetUserID(), pPC->GetCharID(), pPC->GetName(), pPC->GetDoing(), pPC->IsBlock(), iOz,iMileage);
		SC_ERROR(szError);

		SendPacket_CASHSHOP_SC_CASH(pPC, iError);
	}

	return ;
}

void CPCMain::SendPacket_CASHSHOP_SC_CASH(CPC *pPC, GLOBAL_STRING_ID iErrorMsg, int iOz, int iMileage)
{
	CPacketComposer packet(CASHSHOP_SC_CASH);
	packet << iErrorMsg;

	if(iErrorMsg == LT_NO_ERROR)
	{
		packet << pPC->GetGUID();
		packet << iOz;
		packet << iMileage;
	}

	if(pPC->CheckDoing(DOING_CASHSHOP))
		SENDPACKET2(pPC, packet);

	SENDPACKET2(pPC, packet);
	return;
}



//////////////////////////////////////////////////////////////////////////
// ÇÊµå»óÅÂÀÎÁö Ä³½¬¼¥ »óÅÂÀÎÁö º¸³»ÁÖ°í ±×¿¡µû¸¥ ¿¡·¯Ã¼Å©¸¦ ÇÑ´Ù
// ÇÊµå±¸ÀÔ»óÅÂ¸¦ µû·Î Ãß°¡ÇÏÁö ¾ÊÀºÀÌÀ¯´Â ±¸ÀÔÈÄ µÇµ¹¾Æ ¿À´Â»óÅÂ¸¦ ÀúÀåÇØ¾ßµÇ¸ç,
// ºí·°»óÅÂ·Î ¸·À»¼ö ÀÖ±â¶§¹®¿¡ ´Ù¸¥ »óÅÂ¸¦ ÀúÀåÇÏÁö ¾Ê¾Ò½À´Ï´Ù
int CPCMain::Proc_CASHSHOP_CS_BUY(CPC *pPC,	CCashShopInfo *pPackageInfo, int iBuyOz, int iBuyMileage, UINT8 uiBuyType)
{	
	// »óÅÂÃ¼Å·
	if(!g_iOSPCashShopMode) return ErrNotOpenCashShop;
	if(GetLocalizationManager()->GetFlag(LOCAL_DEFINE_CASHSHOP)) return ErrNotOpenCashShop;

	if(uiBuyType == 0){ //Ä³½¬¼¥ ±¸¸Å
		if(!pPC->CheckDoing(DOING_CASHSHOP)) return ErrInvalidDoing;
	}
	else{ //ÇÊµå ±¸¸Å		

		if(pPC->CheckDoing(DOING_CASHSHOP)) return ErrInvalidDoing;

		// ºäÆ¼¼¥(20080509 ¾ÆÁ÷ Àû¿ë¾ÈµÊ) ÄÆÀÎÀÏ¶§ ±¸¸Å°¡´É
		if( !pPC->CheckDoing(DOING_PLAY)/* && !pPC->CheckDoing(DOING_CUTIN)*/) return ErrInvalidDoing;

		// ÀüÅõÁßÀÏ¶§ 
		if(pPC->IsSetCounter(MASK(BATTLE))) return ErrIsBattle;

		// Á×¾ú´ÂÁö
		if(pPC->IsDead()) return ErrInvalidDoing;
	}

	if(pPC->IsBlock()) return ErrInvalidBlocking;

	// À¯Àú°¡ ¼±ÅÃÇÑ °¡°ÝÀÌ ÃÖÁ¾°¡°Ý°ú ¸Â´ÂÁö Ã¼Å©
	int iError = pPackageInfo->CheckPrice(iBuyOz, iBuyMileage);
	if(iError) return iError;

	CASHITEM	CashItem[MAX_CASHSHOP_TRADE_ITEM]	;
	ZeroMemory(CashItem, sizeof(CASHITEM)*MAX_CASHSHOP_TRADE_ITEM);

	int iTotalItem = pPackageInfo->GetItems(CashItem, iBuyOz, iBuyMileage);
	
	if(iTotalItem > 0)
	{
		int iResultItem;

		if(uiBuyType == 0) //Ä³½¬¼¥ ±¸¸Å
			iResultItem = pPC->ReserveCashInventoryItem(iTotalItem, CashItem);
		else
			iResultItem = pPC->ReserveCashContainerSlotItem(iTotalItem, CashItem);

		if(iTotalItem != iResultItem) return ErrInventoryFull;

		/// CashJob µî·Ï
		CCashJobMsg *pMsg = GetCashJobManager()->AllocCashJobMsg();
		if(!pMsg) return ErrFatalError;

		unsigned int iSeqID = g_Connector2OSP.GetNextSequenceID(); //
		pMsg->Init(iSeqID,CASHSHOP_JOB_BUY,pPC->GetLoginID(),pPC->GetCharID());
		//-------------------------------- °Å·¡ ½½·Ô °ü·Ã Á¤º¸
		*pMsg << pPackageInfo->m_iPackageID;
		*pMsg << iBuyOz;
		*pMsg << iBuyMileage;
		//-------------------------------- ¾ÆÀÌÅÛ »ý¼º(°»½Å) Á¤º¸	
		*pMsg << iTotalItem;
		pMsg->PushBack(CashItem, sizeof(CASHITEM)*iTotalItem);

		if(!GetCashJobManager()->AddCashJob(pMsg))
		{
			GetCashJobManager()->Free(pMsg);
			return ErrFatalError;
		}

		{
			int iListCnt = 1;
			TCHAR szReservedFields[1024] = {0,};

			g_Connector2OSP.ReservedFields_Start(szReservedFields,g_WorldID,"-",pPC->GetName(),"-");
			g_Connector2OSP.ReservedFields_Add(szReservedFields,":UIP=",pPC->GetPeerIPAddress());
			g_Connector2OSP.ReservedFields_Add(szReservedFields,":DCnt=",iListCnt);

			_tcscat(szReservedFields,":IList=");

			// È®Àå °í·Á ÄÚµå
			//for(int i=0;i<iListCnt;++i)
			//{
				g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields,pPackageInfo->m_iPackageID);	_tcscat(szReservedFields,";");
				g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields,pPackageInfo->m_szName);		_tcscat(szReservedFields,";");
				g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields,1);

				//if(i<iListCnt-1)
				//{
				//	_tcscat(szReservedFields,";");
				//}
			//}

			if(g_iOSPMode == SITE_BUDDYBUDDY)
			{
				g_Connector2OSP.ReservedFields_Add(szReservedFields,":Sex=",pPC->GetRealGender());
				g_Connector2OSP.ReservedFields_Add(szReservedFields,":Birth=",pPC->GetSSN());
			}
			else if(g_iOSPMode == SITE_SANDA)
			{
				g_Connector2OSP.ReservedFields_Add(szReservedFields,":DID=",pPC->GetDID());
			}

			// 2007.10.29 dhpark ±¸¸Åµµ ¼±¹°ÇÏ±âÃ³·³ TCName Ãß°¡.
			// ¹öµð´Â ÀÚ±âÀÌ¸§, ³ª¸ÓÁö´Â - ¸¦ º¸³À´Ï´Ù. OSP´Ü°úÀÇ ¾à¼Ó(OSP ³»ºÎÁ¤º¸°ü¸®¶§¹®¿¡ ÀÌ·¸°Ô ÇØ´Þ¶ó°í ¿äÃ»¹ÞÀ½)
			if(g_iOSPMode == SITE_BUDDYBUDDY)
			{
				g_Connector2OSP.ReservedFields_Add(szReservedFields,":TCName=",pPC->GetName());				// receiver's CharName
			}
			else
			{
				g_Connector2OSP.ReservedFields_Add(szReservedFields,":TCName=", "-");
			}

			if(!g_Connector2OSP.CMD_G2O_USE_MONEY_v21(pPC->GetLoginID(),iSeqID,iBuyOz,iBuyMileage,szReservedFields))
			{
				CCashJobMsg tCashJob;
				GetCashJobManager()->PopCashJob(iSeqID, &tCashJob);

				TCHAR szError[1000]= {0,};
				sprintf(szError,"Proc_CASHSHOP_CS_BUY  [CMD_G2O_USE_MONEY_v21] [ %s %s %d %d %d %d ]\n", 
					pPC->GetLoginID(),pPC->GetName(),pPackageInfo->m_iPackageID, iBuyOz, iBuyMileage, iTotalItem);
				SC_ERROR(szError);

				return CASHSHOP_ERROR_NOT_OPENED;
			}
		}

		// ºí·°¼¼ÆÃ
		Log_WriteToFile(CLogManager2::LOG_START,"ËûÏçS1¼àÊÓ--0003 \n ");
		pPC->SetBlock();

	}
	else 
		return ErrInventoryFull;

	return ErrNoError;

}

//Ê¹ÓÃµã¾íÖ±½Ó¹ºÂòÓÎÏ·¹¦ÄÜ £¬2008£­8£­18  ÎÂÊ¤Ãû
//	pData ÎªÉÌ³Ç·µ»ØÖ®ºó£¬ÐèÒª×öµÄÊÂÇéµÄÊý¾Ý
//	uDataLen ÎªÊý¾ÝµÄ³¤¶È
int CPCMain::PROC_CASHSHOP_CS_DIRECT_BUY(CPC *pPC, int iBuyOz, int iBuyMileage, void *pData, UINT uDataLen, ITEMID itemID, TCHAR* pszItemName)
{
	if(!g_iOSPCashShopMode) return ErrNotOpenCashShop;
	if(GetLocalizationManager()->GetFlag(LOCAL_DEFINE_CASHSHOP)) return ErrNotOpenCashShop;		

	//if(pPC->CheckDoing(DOING_CASHSHOP)) return ErrInvalidDoing; // ¿ÉÒÔÔÚÉÌ³ÇÀïÃæÖ±½ÓÊ¹ÓÃ¸Ã¹¦ÄÜ

	// ºäÆ¼¼¥(20080509 ¾ÆÁ÷ Àû¿ë¾ÈµÊ) ÄÆÀÎÀÏ¶§ ±¸¸Å°¡´É
	if( !pPC->CheckDoing(DOING_PLAY)/* && !pPC->CheckDoing(DOING_CUTIN)*/) return ErrInvalidDoing;

	// ÀüÅõÁßÀÏ¶§ 
	//if(pPC->IsSetCounter(MASK(BATTLE))) return ErrIsBattle;
	// Á×¾ú´ÂÁö
	if(pPC->IsDead()) return ErrInvalidDoing;

	//  if(pPC->IsBlock()) return ErrInvalidBlocking;  // Ö±½ÓÊ¹ÓÃµã¾í²»ÐèÒªÉèÖÃ×èµ²Î»

	// ÏÞÖÆÒ»ÏÂÊý¾ÝµÄ´óÐ¡£¬Êý¾Ý²»ÒªÌ«´ó£¬Õâ¸öÊý¾ÝµÄ´óÐ¡×î´ó¿ÉÒÔÎª8K£¬ÏÖÔÚÏÞÖÆÎª4K
	if (uDataLen >= 4 * 1024) return ErrFatalError;

	/// CashJob µî·Ï
	CCashJobMsg *pMsg = GetCashJobManager()->AllocCashJobMsg();
	if(!pMsg) return ErrFatalError;

	unsigned int iSeqID = g_Connector2OSP.GetNextSequenceID(); //
	pMsg->Init(iSeqID,CASHSHOP_JOB_DIRECT_BUY,pPC->GetLoginID(),pPC->GetCharID());
	//-------------------------------- °Å·¡ ½½·Ô °ü·Ã Á¤º¸
	*pMsg << iBuyOz;
	*pMsg << iBuyMileage;
	//-------------------------------- ¾ÆÀÌÅÛ »ý¼º(°»½Å) Á¤º¸	
	*pMsg << uDataLen;
	pMsg->PushBack(pData, uDataLen);

	if(!GetCashJobManager()->AddCashJob(pMsg))
	{
		GetCashJobManager()->Free(pMsg);
		return ErrFatalError;
	}

	{
		int iListCnt = 1;
		TCHAR szReservedFields[1024] = {0,};

		g_Connector2OSP.ReservedFields_Start(szReservedFields,g_WorldID,"-",pPC->GetName(),"-");
		g_Connector2OSP.ReservedFields_Add(szReservedFields,":UIP=",pPC->GetPeerIPAddress());
		g_Connector2OSP.ReservedFields_Add(szReservedFields,":DCnt=",iListCnt);

		_tcscat(szReservedFields,":IList=");

		//	ÕâÀïÃ»ÓÐÉÌÆ·ÐÅÏ¢£¬²»ÐèÒªÌîÐ´ÉÌÆ·
		// È®Àå °í·Á ÄÚµå
		//for(int i=0;i<iListCnt;++i)
		//{
		if (itemID == 0)
		{
			g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields,10000);			_tcscat(szReservedFields,";");
		}
		else
		{
			g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields,(int)itemID);			_tcscat(szReservedFields,";");
		}
		if (pszItemName == NULL)
		{
			g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields,_T("Direct Buy"));	_tcscat(szReservedFields,";");
		}
		else
		{
			g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields,pszItemName);	_tcscat(szReservedFields,";");
		}
		g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields,1);
			//if(i<iListCnt-1)
			//{
			//	_tcscat(szReservedFields,";");
			//}
		//}

		if(g_iOSPMode == SITE_BUDDYBUDDY)
		{
			g_Connector2OSP.ReservedFields_Add(szReservedFields,":Sex=",pPC->GetRealGender());
			g_Connector2OSP.ReservedFields_Add(szReservedFields,":Birth=",pPC->GetSSN());
		}
		else if(g_iOSPMode == SITE_SANDA)
		{
			g_Connector2OSP.ReservedFields_Add(szReservedFields,":DID=",pPC->GetDID());
		}

		// 2007.10.29 dhpark ±¸¸Åµµ ¼±¹°ÇÏ±âÃ³·³ TCName Ãß°¡.
		// ¹öµð´Â ÀÚ±âÀÌ¸§, ³ª¸ÓÁö´Â - ¸¦ º¸³À´Ï´Ù. OSP´Ü°úÀÇ ¾à¼Ó(OSP ³»ºÎÁ¤º¸°ü¸®¶§¹®¿¡ ÀÌ·¸°Ô ÇØ´Þ¶ó°í ¿äÃ»¹ÞÀ½)
		if(g_iOSPMode == SITE_BUDDYBUDDY)
		{
			g_Connector2OSP.ReservedFields_Add(szReservedFields,":TCName=",pPC->GetName());				// receiver's CharName
		}
		else
		{
			g_Connector2OSP.ReservedFields_Add(szReservedFields,":TCName=", "-");
		}

		if(!g_Connector2OSP.CMD_G2O_USE_MONEY_v21(pPC->GetLoginID(),iSeqID,iBuyOz,iBuyMileage,szReservedFields))
		{
			CCashJobMsg tCashJob;
			GetCashJobManager()->PopCashJob(iSeqID, &tCashJob);

			TCHAR szError[1000]= {0,};
			sprintf(szError,"PROC_CASHSHOP_CS_DIRECT_BUY  [CMD_G2O_USE_MONEY_v21] [ %s %s %d %d ]\n", 
				pPC->GetLoginID(),pPC->GetName(), iBuyOz, iBuyMileage);
			SC_ERROR(szError);

			return CASHSHOP_ERROR_NOT_OPENED;
		}

		//	·¢ËÍ³É¹¦£¬ÄÇÃ´ÏÈÔÚGSÉÏ¿ÛÇ®
		int nCash	= pPC->GetCash();
		nCash		= nCash - iBuyOz;
		//pPC->SetCash(nCash, pPC->GetMile());
		//	·¢ËÍ¿Û·ÑµÄ°ü¸ø¿Í»§¶Ë
		AddCash(pPC, nCash, pPC->GetMile());
	}

	// ºí·°¼¼ÆÃ
	// pPC->SetBlock();

	return ErrNoError;
}


void CPCMain::Proc_CASHSHOP_JOB_BUY(CPC *pPC, GLOBAL_STRING_ID iError, int iOz, int iMileage, const TCHAR *pBuffer)
{
	if(!pPC) return ;

	int iPackageID		= 0;
	int iOSPBuyOz		= 0;
	int iOSPBuyMileage	= 0;
	int iTotalItem		= 0;
	CASHITEM CashItem[MAX_CASHSHOP_TRADE_ITEM] ;

	GETVALUE2(iPackageID);
	GETVALUE2(iOSPBuyOz);
	GETVALUE2(iOSPBuyMileage);
	GETVALUE2(iTotalItem);
	GETDATA2(CashItem, sizeof(CASHITEM)*iTotalItem);

	pPC->SetCash(iOz, iMileage);

	if(iError == LT_NO_ERROR)
	{

		CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(pMsg)
		{
			pMsg->Init(CASHSHOP_SD_BUY);
			*pMsg << pPC->GetCharID();
			*pMsg << pPC->GetUserID();
			*pMsg << iPackageID;
			*pMsg << iOz;
			*pMsg << iMileage;
			*pMsg << iTotalItem;
			pMsg->PushBack(CashItem, sizeof(CASHITEM)*iTotalItem);
			if(!GetDBJobQueueEx()->AddDBJob(pMsg))
			{
				GetDBJobQueueEx()->Free(pMsg);
				iError = CASHSHOP_ERROR_FAIL;
			}
		}
		else
			iError = CASHSHOP_ERROR_FAIL;
			
	}

	if(iError)
	{
		TCHAR szError[1000] = {0,};
		sprintf(szError, "CASHSHOP_JOB_BUY %d [ %s %s %d %d %d %d %d %d]\n",
			iError,pPC->GetLoginID(),pPC->GetName(),iPackageID,iOz, iMileage, iOSPBuyOz,iOSPBuyMileage,iTotalItem);
		SC_ERROR(szError);

		for(int i = 0; i < iTotalItem; ++i)
		{
			TCHAR szError[1000] = {0,};
			sprintf(szError, " BuyItem [%d %d %I64d %d %d %d %d]\n",
				CashItem[i].DBItem.ContainerInfo.ContainerType,
				CashItem[i].DBItem.ContainerInfo.SlotIndex,
				CashItem[i].DBItem.ItemData.iItemNo,
				CashItem[i].DBItem.ItemData.iItemID,
				CashItem[i].DBItem.ItemData.iRare,
				CashItem[i].DBItem.ItemData.iStackCount,
				CashItem[i].DBItem.ItemData.IsCash
				);
			SC_ERROR(szError);
		}

		// ºí·° ÇØÁ¦
		pPC->UnsetBlock();
		SendPacket_CASHSHOP_SC_BUY(pPC, iError,iPackageID,iOz,iMileage,0,NULL);
	}

	return ;
}
//	2008£­8£­18ÎÂÊ¤Ãû,Ö±½ÓÊ¹ÓÃµã¾í¹ºÂòÓÎÏ·¹¦ÄÜ
void CPCMain::Proc_CASHSHOP_JOB_DIRECT_BUY(CPC *pPC, GLOBAL_STRING_ID iError, int iOz, int iMileage, const TCHAR *pBuffer)
{
	if(!pPC) return ;

	int iOSPBuyOz		= 0;
	int iOSPBuyMileage	= 0;
	UINT uDataLen		= 0;
	char szData[4 * 1024];
	memset(szData, 0, sizeof(szData));

	t_Cash_Direct_Buy_Doing cashDirectBuyDoing;
	memset(&cashDirectBuyDoing, 0, sizeof(cashDirectBuyDoing));
	
	GETVALUE2(iOSPBuyOz);
	GETVALUE2(iOSPBuyMileage);
	GETVALUE2(uDataLen);
	if (uDataLen > 4 * 1024 - 1)
	{
		TCHAR szError[1000] = {0,};
		sprintf(szError, "Proc_CASHSHOP_JOB_DIRECT_BUY  [ %s %s %d %d %d %d] Error Data Len\n",
			pPC->GetLoginID(),pPC->GetName(),iOz, iMileage, iOSPBuyOz,iOSPBuyMileage);
		SC_ERROR(szError);
		iError = CASHSHOP_ERROR_FAIL;		
	}
	GETDATA2(szData, uDataLen);
	pPC->SetCash(iOz, iMileage);

	//  ÌîÐ´pBufferÊ±£¬ÏÈÌîÐ´t_Cash_Direct_Buy_Doing½á¹¹£¬È»ºóÌîÐ´ÊÂÎñµÄÊý¾Ý
	//	pBufferÎªCashJobµÄÊý¾Ý²¿·Ö,ÔÚPROC_CASHSHOP_CS_DIRECT_BUYº¯ÊýÖÐÌîÈëµÄ

	//	´¦Àí¶ÔÓ¦µÄÊÂÎñ
	cashDirectBuyDoing = *((t_Cash_Direct_Buy_Doing*)szData);
	if (cashDirectBuyDoing.uFollowingDataLen + sizeof(t_Cash_Direct_Buy_Doing) > uDataLen)
	{
		TCHAR szError[1000] = {0,};
		sprintf(szError, "Proc_CASHSHOP_JOB_DIRECT_BUY  [ %s %s %d %d %d %d] Error MSG Data Len\n",
			pPC->GetLoginID(),pPC->GetName(),iOz, iMileage, iOSPBuyOz,iOSPBuyMileage);
		SC_ERROR(szError);
		iError = CASHSHOP_ERROR_FAIL;			
	}

	if (iError == LT_NO_ERROR)
	{
		if (cashDirectBuyDoing.enumDoingType == DOING_BROADCAST_MSG) // ¹ã²¥ÏûÏ¢
		{
			// Ê¹ÓÃÊý¾ÝÄÚÈÝ¹ã²¥ÏûÏ¢
			BroadCastMsgUseCash(szData, uDataLen);	
		}
		else if (cashDirectBuyDoing.enumDoingType == DOING_BUY_GAMBLE_FIRST)
		{
            BuyGambleUsingCashFirst(pPC, szData, uDataLen);			
		}
		else if (cashDirectBuyDoing.enumDoingType == DOING_BUY_GAMBLE_SECOND)
		{
			BuyGambleUsingCashSecond(pPC, szData, uDataLen);
		}
		else
		{

		}
	}

	if(iError)
	{
		TCHAR szError[1000] = {0,};
		sprintf(szError, "Proc_CASHSHOP_JOB_DIRECT_BUY %d [ %s %s %d %d %d %d]\n",
			iError,pPC->GetLoginID(),pPC->GetName(),iOz, iMileage, iOSPBuyOz,iOSPBuyMileage);
		SC_ERROR(szError);
		
		//	·¢ËÍÊ§°ÜµÄÏûÏ¢,ÐèÒªÓë¿Í»§¶ËÌÖÂÛ
		//SendPacket_CASHSHOP_SC_BUY(pPC, iError,iPackageID,iOz,iMileage,0,NULL);
		if (cashDirectBuyDoing.enumDoingType == DOING_BUY_GAMBLE_FIRST)	//	µÚÒ»´Î¹ºÂò£¬¿ÛµãÊ§°Ü£¬ÄÇÃ´ÉèÖÃÍæ¼ÒÎªÎ´¹ºÂò×´Ì¬
		{
			pPC->GetGambleInfo().ResetBuyStep();
		}
		else if (cashDirectBuyDoing.enumDoingType == DOING_BUY_GAMBLE_SECOND)
		{
			//	µÚ¶þ´Î¹ºÂò£¬ÄÇÃ´½«µÚÒ»´Î¹ºÂòµÄÎïÆ·Ìí¼Ó¸øÍæ¼Ò£¬·¢ËÍÏûÏ¢¸øÍæ¼Ò£¬µÚ¶þ´Î¹ºÂòÊ§°Ü
			//	´¦ÀíÍêºó£¬ÉèÖÃÍæ¼ÒÎªÎ´¹ºÂò×´Ì¬
			
			//	·¢ËÍµÚ¶þ´Î¹ºÂòÊ§°ÜÏûÏ¢
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << DEFAULT_ERROR_ID;
			packet << pPC->GetCharID();
			packet << 0;
			packet << 0;
			packet << 0;
			SENDPACKET2(pPC, packet);

			//	·¢ËÍµÚÒ»´ÎÎïÆ·»ñµÃÏûÏ¢£¬½«ÎïÆ··Åµ½Íæ¼ÒµÄ²Ö¿âÀïÃæ
			CPCMain::CheckGambleResultAndGiveItemToPC(pPC);

			//	ÉèÖÃ¹ºÂòµÄ×´Ì¬
			pPC->GetGambleInfo().ResetBuyStep();
		}
		else
		{
		}
	}

	return ;
}
void CPCMain::Proc_CASHSHOP_DS_BUY(CPC *pPC, int iPackageID, int iOz, int iMileage, int iTotalItem, CASHITEM CashItem[])
{

	CONTAINER_ITEM tContainerItem[MAX_CASHSHOP_TRADE_ITEM] ;
	ZeroMemory(tContainerItem, sizeof(CONTAINER_ITEM)*iTotalItem);

	for(int i = 0; i < iTotalItem; ++i)
	{
		CONTAINER_ITEM tSrcItem = {CONTAINER_TYPE_INVALID,0,0,};
		int iCount = CashItem[i].DBItem.ItemData.iStackCount ;
		if(pPC->MakeContainerItem((CONTAINER_TYPE)CashItem[i].DBItem.ContainerInfo.ContainerType, CashItem[i].DBItem.ContainerInfo.SlotIndex, &tSrcItem))
		{
			iCount = iCount - tSrcItem.Item.iStackCount;
		}

		Logging_CashItem(pPC, &CashItem[i].DBItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_BUY, iCount, CashItem[i].iCashPrice, CashItem[i].iMileagePrice, NULL);
		pPC->SetItemInfo(&CashItem[i].DBItem);
		pPC->MakeContainerItem((CONTAINER_TYPE)CashItem[i].DBItem.ContainerInfo.ContainerType, CashItem[i].DBItem.ContainerInfo.SlotIndex, &tContainerItem[i]);
	}

	SendPacket_CASHSHOP_SC_BUY(pPC, 0, iPackageID, iOz, iMileage,(UINT16)iTotalItem,tContainerItem);

	return ;
}

void CPCMain::SendPacket_CASHSHOP_SC_BUY(CPC *pPC, GLOBAL_STRING_ID iErrorMsg, int iPackageID, int iOz, int iMileage, UINT16 iNumOfItem, CONTAINER_ITEM tContainerItems[])
{
	CPacketComposer packet(CASHSHOP_SC_BUY);
	packet << iErrorMsg;

	if(pPC && (iErrorMsg == LT_NO_ERROR || iErrorMsg == 9001001 ))
	{
		packet << pPC->GetGUID();
		packet << iPackageID;
		packet << iOz;
		packet << iMileage;
		packet << iNumOfItem;
		if(iNumOfItem > 0)
			packet.PushBack(tContainerItems, sizeof(CONTAINER_ITEM)*iNumOfItem);
	}

#ifndef __USE_FIELD_CASH
	if(pPC->CheckDoing(DOING_CASHSHOP))
#endif
	SENDPACKET2(pPC, packet);
	return;

}

//////////////////////////////////////////////////////////////////////////

int CPCMain::Proc_CASHSHOP_CS_BUY_PRESENT(CPC *pPC,	CCashShopInfo *pPackageInfo, int iBuyOz, int iBuyMileage, TCHAR *pTargetCharName,  TCHAR *pszComment)
{
	if(pTargetCharName[0] == '\0' ) return ErrNotAvailablePresentToMyself;
	if(!strncmp(pPC->GetName(), pTargetCharName,LEN_NAME)) 
		return ErrNotAvailablePresentToMyself;

	// »óÅÂÃ¼Å·
	if(!g_iOSPCashShopMode) return ErrNotOpenCashShop;
	if(GetLocalizationManager()->GetFlag(LOCAL_DEFINE_CASHSHOP)) return ErrNotOpenCashShop;
#ifndef __USE_FIELD_CASH
	if(!pPC->CheckDoing(DOING_CASHSHOP)) return ErrInvalidDoing;
#endif
	if(pPC->IsBlock()) return ErrInvalidBlocking;

	// À¯Àú°¡ ¼±ÅÃÇÑ °¡°ÝÀÌ ÃÖÁ¾°¡°Ý°ú ¸Â´ÂÁö Ã¼Å©
	int iError = pPackageInfo->CheckPrice(iBuyOz, iBuyMileage);
	if(iError) return iError;

	// ÀÎº¥Åä¸® °ËÁõ
	PRESENT_CASHITEM CashItem[MAX_CASHSHOP_TRADE_ITEM] ;
	ZeroMemory(CashItem, sizeof(PRESENT_CASHITEM)*MAX_CASHSHOP_TRADE_ITEM);


	// ¾ÆÀÌÅÛº° Oz °è»ê
	int iTotalItem = pPackageInfo->GetItems(CashItem, iBuyOz, iBuyMileage);

	if(iTotalItem > 0 && (pPC->MakeCashPresentItem(iTotalItem, CashItem) > 0))
	{
		
		/// ´ë»ó Ä³¸¯ÅÍ Á¸Àç Ã¼Å©
		CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(!pMsg) return ErrFatalError;

		pMsg->Init(CASHSHOP_SD_CHECK_PRESENT);
		*pMsg << pPC->GetCharID();
		pMsg->PushBack(pTargetCharName, LEN_NAME);
		*pMsg << pPackageInfo->m_iPackageID;
		*pMsg << iBuyOz;
		*pMsg << iBuyMileage;
		//------------------
		*pMsg << iTotalItem;
		pMsg->PushBack(CashItem, sizeof(PRESENT_CASHITEM)*iTotalItem);
		//------------------
		pMsg->PushBack(pszComment, sizeof(TCHAR)*MAX_MAIl_BODY_LEN);

		if(!GetDBJobQueueEx()->AddDBJob(pMsg))
		{
			GetDBJobQueueEx()->Free(pMsg);
			return ErrFatalError;
		}

		// ºí·°¼¼ÆÃ
		Log_WriteToFile(CLogManager2::LOG_START,"ËûÏçS1¼àÊÓ--0004 \n ");
		pPC->SetBlock();
	}
	else 
		return ErrInvalidItem;

	return ErrNoError;
}

//-----
//
// ÁÖÀÇ : pPackageInfo ´Â ÀÌ¸§°ú ¾ÆÀÌµð ¿ÜÀÇ Á¤º¸´Â Àý´ë »ç¿ëÇØ¼­´Â ¾ÈµÊ.
//
//-----
GLOBAL_STRING_ID CPCMain::Proc_CASHSHOP_DS_CHECK_PRESENT(CPC *pPC, CCashShopInfo *pPackageInfo, int iBuyOz, int iBuyMileage,TCHAR* pTargetAccountID ,TCHAR *pTargetCharName, int iTotalItem, PRESENT_CASHITEM CashItem[], TCHAR *pszComment)
{
	if(!g_iOSPCashShopMode) return CASHSHOP_ERROR_NOT_OPENED;

	/// CashJob µî·Ï
		CCashJobMsg *pMsg = GetCashJobManager()->AllocCashJobMsg();
		if(!pMsg) return CASHSHOP_ERROR_NOT_OPENED;

		unsigned int iSeqID = g_Connector2OSP.GetNextSequenceID(); 
		pMsg->Init(iSeqID,CASHSHOP_JOB_BUY_PRESENT,pPC->GetLoginID(), pPC->GetCharID());
		pMsg->PushBack(pPC->GetName(), LEN_NAME);
		pMsg->PushBack(pTargetCharName, LEN_NAME);
		//-------------------------------- °Å·¡ ½½·Ô °ü·Ã Á¤º¸
		*pMsg << pPackageInfo->m_iPackageID;
		*pMsg << iBuyOz;
		*pMsg << iBuyMileage;
		//-------------------------------- ¾ÆÀÌÅÛ »ý¼º(°»½Å) Á¤º¸	
		*pMsg << iTotalItem;
		pMsg->PushBack(CashItem, sizeof(PRESENT_CASHITEM)*iTotalItem);
		pMsg->PushBack(pszComment, sizeof(TCHAR)*MAX_MAIl_BODY_LEN);

		if(!GetCashJobManager()->AddCashJob(pMsg))
		{
			GetCashJobManager()->Free(pMsg);
			return CASHSHOP_ERROR_NOT_OPENED;
		}
		
		int iListCnt = 1;
		TCHAR szReservedFields[1024] = {0,};

		g_Connector2OSP.ReservedFields_Start(szReservedFields,g_WorldID,pTargetAccountID,pPC->GetName(),pszComment);
		g_Connector2OSP.ReservedFields_Add(szReservedFields,":UIP=",pPC->GetPeerIPAddress());
		g_Connector2OSP.ReservedFields_Add(szReservedFields,":DCnt=",iListCnt);

		_tcscat(szReservedFields,":IList=");

		// È®Àå °í·Á ÄÚµå
		//for(int i=0;i<iListCnt;++i)
		//{
			g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields,pPackageInfo->m_iPackageID);	_tcscat(szReservedFields,";");
			g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields,pPackageInfo->m_szName);		_tcscat(szReservedFields,";");
			g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields,1);

			//if(i<iListCnt-1)
			//{
			//	_tcscat(szReservedFields,";");
			//}
		//}

		if(g_iOSPMode == SITE_BUDDYBUDDY)
		{
			g_Connector2OSP.ReservedFields_Add(szReservedFields,":Sex=",pPC->GetRealGender());
			g_Connector2OSP.ReservedFields_Add(szReservedFields,":Birth=",pPC->GetSSN());
		}
		else if(g_iOSPMode == SITE_SANDA)
		{
			g_Connector2OSP.ReservedFields_Add(szReservedFields,":DID=",pPC->GetDID());
		}

		// 2007-5-3 GamePot¿ä±¸·Î ¸ðµç site¿¡ Àû¿ëÇÏ±â·Î ÇÔ. OSP ÂÊÀ¸·Î Àü´ÞÇÏ±â·Î ÇÔ. OSP ¿¡¼­ ÆÇ´ÜÇÏ¿© »ç¿ë.
		//			±âÁ¸¿¡´Â BUDDY¸¸ Àû¿ëÇß¾úÀ½.
		g_Connector2OSP.ReservedFields_Add(szReservedFields,":TCName=",pTargetCharName);		// receiver's CharName

		if(!g_Connector2OSP.CMD_G2O_USE_MONEY_v21(pPC->GetLoginID(),iSeqID,iBuyOz,iBuyMileage,szReservedFields))
		{
			CCashJobMsg tCashJob;
			GetCashJobManager()->PopCashJob(iSeqID, &tCashJob);

			TCHAR szError[1000]= {0,};
			sprintf(szError,"Proc_CASHSHOP_DS_CHECK_PRESENT  [CMD_G2O_USE_MONEY_v21] [ %s %s %d %d %d %d %s]\n", 
				pPC->GetLoginID(),pPC->GetName(),pPackageInfo->m_iPackageID, iBuyOz, iBuyMileage, iTotalItem, pTargetCharName);
			SC_ERROR(szError);

			return CASHSHOP_ERROR_NOT_OPENED;
		}

	return LT_NO_ERROR;
}

//GLOBAL_STRING_ID CPCMain::Proc_CASHSHOP_DS_CHECK_PRESENT(CPC *pPC,	CCashShopInfo *pPackageInfo, int iBuyOz, int iBuyMileage,TCHAR* pTargetAccountID ,TCHAR *pTargetCharName,  TCHAR *pszComment)
//{
//	if(!g_iOSPCashShopMode) return CASHSHOP_ERROR_NOT_OPENED;
//
//	// ÀÎº¥Åä¸® °ËÁõ
//	DBPCItem DBItem[MAX_CASHSHOP_TRADE_ITEM] = {0,};
//	TCHAR szSubject[MAX_CASHSHOP_TRADE_ITEM][MAILBOX_MAX_SUBJECT_LEN] = {0,};
//	ZeroMemory(DBItem,sizeof(DBPCItem)*MAX_CASHSHOP_TRADE_ITEM);
//
//	// ¾ÆÀÌÅÛº° Oz °è»ê
//	ITEM tItem[MAX_CASHSHOP_TRADE_ITEM] = {0,0};
//	int iCashPrice[MAX_CASHSHOP_TRADE_ITEM] = {0,};
//	int iMileagePrice[MAX_CASHSHOP_TRADE_ITEM] = {0,};
//
//	int iTotalItem = pPackageInfo->GetItems(tItem, iCashPrice, iBuyOz, iMileagePrice, iBuyMileage);
//
//	if((iTotalItem > 0)  && (pPC->MakeCashPresentItem(iTotalItem, tItem, DBItem,szSubject) > 0))
//	{
//		/// CashJob µî·Ï
//		CCashJobMsg *pMsg = GetCashJobManager()->AllocCashJobMsg();
//		if(!pMsg) return CASHSHOP_ERROR_NOT_OPENED;
//
//		unsigned int iSeqID = g_Connector2OSP.GetNextSequenceID(); 
//		pMsg->Init(iSeqID,CASHSHOP_JOB_BUY_PRESENT,pPC->GetLoginID(), pPC->GetCharID());
//		pMsg->PushBack(pPC->GetName(), LEN_NAME);
//		pMsg->PushBack(pTargetCharName, LEN_NAME);
//		//-------------------------------- °Å·¡ ½½·Ô °ü·Ã Á¤º¸
//		*pMsg << pPackageInfo->m_iPackageID;
//		*pMsg << iBuyOz;
//		*pMsg << iBuyMileage;
//		//-------------------------------- ¾ÆÀÌÅÛ »ý¼º(°»½Å) Á¤º¸	
//		*pMsg << iTotalItem;
//		pMsg->PushBack(DBItem, sizeof(DBPCItem)*iTotalItem);
//		pMsg->PushBack(iCashPrice, sizeof(int)*iTotalItem);
//		pMsg->PushBack(iMileagePrice, sizeof(int)*iTotalItem);
//		for(int i = 0; i< iTotalItem ; ++i)
//		{
//			pMsg->PushBack(&szSubject[i], sizeof(TCHAR)*MAILBOX_MAX_SUBJECT_LEN);
//		}
//		pMsg->PushBack(pszComment, sizeof(TCHAR)*MAX_MAIl_BODY_LEN);
//
//		if(!GetCashJobManager()->AddCashJob(pMsg))
//		{
//			GetCashJobManager()->Free(pMsg);
//			return CASHSHOP_ERROR_NOT_OPENED;
//		}
//
//		//if(g_iOSPMode == SITE_ACTOZ)
//		//{
//		//	if(!g_Connector2OSP.CMD_G2O_USE_MONEY(pPC->GetLoginID(),iSeqID,iBuyOz,iBuyMileage, pPC->GetName(), pPackageInfo->m_szName, 1))
//		//	{
//		//		GetCashJobManager()->Free(pMsg);
//		//		return CASHSHOP_ERROR_NOT_OPENED;
//		//	}
//		//}
//		//else
//		{
//			int iListCnt = 1;
//			TCHAR szReservedFields[1024] = {0,};
//
//			g_Connector2OSP.ReservedFields_Start(szReservedFields,g_WorldID,pTargetAccountID,pPC->GetName(),pszComment);
//			g_Connector2OSP.ReservedFields_Add(szReservedFields,":UIP=",pPC->GetPeerIPAddress());
//			g_Connector2OSP.ReservedFields_Add(szReservedFields,":DCnt=",iListCnt);
//
//			_tcscat(szReservedFields,":IList=");
//
//			// È®Àå °í·Á ÄÚµå
//			//for(int i=0;i<iListCnt;++i)
//			//{
//				g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields,pPackageInfo->m_iPackageID);	_tcscat(szReservedFields,";");
//				g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields,pPackageInfo->m_szName);		_tcscat(szReservedFields,";");
//				g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields,1);
//
//				//if(i<iListCnt-1)
//				//{
//				//	_tcscat(szReservedFields,";");
//				//}
//			//}
//
//			if(g_iOSPMode == SITE_BUDDYBUDDY)
//			{
//				g_Connector2OSP.ReservedFields_Add(szReservedFields,":Sex=",pPC->GetRealGender());
//				g_Connector2OSP.ReservedFields_Add(szReservedFields,":Birth=",pPC->GetSSN());
//			}
//			else if(g_iOSPMode == SITE_SANDA)
//			{
//				g_Connector2OSP.ReservedFields_Add(szReservedFields,":DID=",pPC->GetDID());
//			}
//
//			// 2007-5-3 GamePot¿ä±¸·Î ¸ðµç site¿¡ Àû¿ëÇÏ±â·Î ÇÔ. OSP ÂÊÀ¸·Î Àü´ÞÇÏ±â·Î ÇÔ. OSP ¿¡¼­ ÆÇ´ÜÇÏ¿© »ç¿ë.
//			//			±âÁ¸¿¡´Â BUDDY¸¸ Àû¿ëÇß¾úÀ½.
//			g_Connector2OSP.ReservedFields_Add(szReservedFields,":TCName=",pTargetCharName);		// receiver's CharName
//
//			if(!g_Connector2OSP.CMD_G2O_USE_MONEY_v21(pPC->GetLoginID(),iSeqID,iBuyOz,iBuyMileage,szReservedFields))
//			{
//				GetCashJobManager()->Free(pMsg);
//				return CASHSHOP_ERROR_NOT_OPENED;
//			}
//		}
//	}
//	else 
//		return DEFAULT_ERROR_ID;
//
//	return LT_NO_ERROR;
//}
//
void CPCMain::Proc_CASHSHOP_JOB_BUY_PRESENT(CPC *pPC, GLOBAL_STRING_ID iError, int iOz,  int iMileage, const TCHAR *pBuffer)
{
	if(!pPC) return;

	TCHAR	szCharName[LEN_NAME+1]				= {0,};
	TCHAR	szTargetCharName[LEN_NAME+1]		= {0,};
	int		iPackageID							= 0;
	int		iOSPBuyOz							= 0;
	int		iOSPBuyMileage						= 0;
	int		iTotalItem							= 0;
	PRESENT_CASHITEM CashItem[MAX_CASHSHOP_TRADE_ITEM]	;
	TCHAR szComment[MAX_MAIl_BODY_LEN+1]		= {0,};

	GETDATA2(szCharName, LEN_NAME);
	GETDATA2(szTargetCharName, LEN_NAME);
	GETVALUE2(iPackageID);
	GETVALUE2(iOSPBuyOz);
	GETVALUE2(iOSPBuyMileage);
	GETVALUE2(iTotalItem);
	GETDATA2(CashItem, sizeof(PRESENT_CASHITEM)*iTotalItem);
	GETDATA2(szComment, sizeof(TCHAR)*MAX_MAIl_BODY_LEN);

	//mijin 20080320
	//AddCash(pPC, iOz, iMileage);

	pPC->SetCash(iOz, iMileage);


	if(iError == LT_NO_ERROR) // ¼º°ø : Ä³½¬ÇàÀ§¿¡ ´ëÇÑ Á¾Á¡ÀÌ ¾Æ´Ï¹Ç·Î ºí·°ÇØÁ¦ ÇÏ¸é ¾ÈµÈ´Ù.
	{
		CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(pMsg)
		{
			pMsg->Init(CASHSHOP_SD_BUY_PRESENT);
			*pMsg << pPC->GetUserID();
			*pMsg << pPC->GetCharID();
			pMsg->PushBack(szCharName, LEN_NAME);
			pMsg->PushBack(szTargetCharName, LEN_NAME);
			*pMsg << iPackageID;
			*pMsg << iOz ;
			*pMsg << iMileage;
			*pMsg << iTotalItem;
			pMsg->PushBack(CashItem, sizeof(PRESENT_CASHITEM)*iTotalItem);
			pMsg->PushBack(szComment, sizeof(TCHAR)*MAX_MAIl_BODY_LEN);

			if(!GetDBJobQueueEx()->AddDBJob(pMsg))
			{
				GetDBJobQueueEx()->Free(pMsg);
				iError = CASHSHOP_ERROR_FAIL;
			}
		}
		else
			iError = CASHSHOP_ERROR_FAIL;
	}

	if(iError != LT_NO_ERROR)
	{
		TCHAR szError[1000] = {0,};
		sprintf(szError, "CASHSHOP_JOB_BUY_PRESENT %d [%s %s %d %d %d %d %d %d %s ]\n",
			iError, pPC->GetLoginID(), szCharName, iPackageID, iOz, iMileage, iOSPBuyOz,iOSPBuyMileage,iTotalItem, szTargetCharName);
		SC_ERROR(szError);

		for(int i = 0; i < iTotalItem; ++i)
		{
			TCHAR szError1[1000] = {0,};
			sprintf(szError1, " BuyPresentItem [%d %d %I64d %d %d %d %d]\n",
				CashItem[i].DBItem.ContainerInfo.ContainerType,
				CashItem[i].DBItem.ContainerInfo.SlotIndex,
				CashItem[i].DBItem.ItemData.iItemNo,
				CashItem[i].DBItem.ItemData.iItemID,
				CashItem[i].DBItem.ItemData.iRare,
				CashItem[i].DBItem.ItemData.iStackCount,
				CashItem[i].DBItem.ItemData.IsCash );
			SC_ERROR(szError1);
		}

		SendPacket_CASHSHOP_SC_BUY_PRESENT(pPC,iError,iPackageID,iOz, iMileage, szTargetCharName);
		pPC->UnsetBlock();

	}

	return ;
}
void CPCMain::Proc_CASHSHOP_DS_BUY_PRESENT(CPC *pPC, int iPackageID, int iOz, int iMileage, TCHAR *szTargetCharName)
{
	// ¼º°ø
	SendPacket_CASHSHOP_SC_BUY_PRESENT(pPC, 0, iPackageID, iOz, iMileage,szTargetCharName);
	return ;
}


void CPCMain::SendPacket_CASHSHOP_SC_BUY_PRESENT(CPC *pPC, GLOBAL_STRING_ID iErrorMsg, int iPackageID, int iOz, int iMileage, TCHAR *pszTargetCharName)
{
	CPacketComposer packet(CASHSHOP_SC_BUY_PRESENT);
	packet << iErrorMsg;

	if( pPC && (iErrorMsg == 9001001 || iErrorMsg == LT_NO_ERROR ))
	{
		packet << pPC->GetGUID();
		packet.PushBack(pszTargetCharName, LEN_NAME);
		packet << iPackageID;
		packet << iOz;
		packet << iMileage;
	}

#ifndef __USE_FIELD_CASH
	if(pPC->CheckDoing(DOING_CASHSHOP))
#endif
	SENDPACKET2(pPC, packet);
	return;

}

//////////////////////////////////////////////////////////////////////////

int CPCMain::Proc_CASHSHOP_CS_SELL(CPC *pPC, CONTAINER_ITEM *pSellItem)
{
	CItemInfo *pItemInfo	= NULL;
	CDBJobMsg *pMsg			= NULL;

	// »óÅÂÃ¼Å·
	{
		if(!g_iOSPCashShopMode) return ErrNotOpenCashShop;
		if(!pPC->CheckDoing(DOING_CASHSHOP)) return ErrInvalidDoing;
		if(pPC->IsBlock()) return ErrInvalidBlocking;
	}

	if(!pPC->CheckContainrItem(pSellItem)) return ErrInvalidItem;
	pItemInfo = GetItemInfoManager()->GetInfo(pSellItem->Item.iItemID);
	if(!pItemInfo) return ErrInvalidItemInfo;
	if(!pItemInfo->CheckSellToCashShop()) return ErrNotAvailableSell; // Ä³½¬¼¥¿¡ ÆÈ±â ºÒ°¡

	// 2006.10.20 dhpark ¸¶ÀÏ¸®Áö¸¦ µ¹·ÁÁÖ´Â ¾ÆÀÌÅÛÀÎÁö °Ë»çÇÏ´Â ºÎºÐÀ» Ãß°¡ÇÕ´Ï´Ù.
	int iRewardMileage = 0;
	if(pItemInfo->CheckBackPrice())
	{
		iRewardMileage = pSellItem->Item.iBackPrice;
	}
	else if(pItemInfo->m_bCash && pItemInfo->m_iMileage && pItemInfo->m_iTimeType == 0 ) 
	{
		iRewardMileage = pItemInfo->m_iMileage*pSellItem->Item.iStackCount;
	}

	if(iRewardMileage > 100000)
	{
		TCHAR szError[1000] = {0,};
		sprintf(szError,"CASHSHOP_CS_SELL %d [%d %d %s %d %d] %d \n",ErrChangeMoney, pPC->GetUserID(), pPC->GetCharID(), pPC->GetName(), pPC->GetDoing(), pPC->IsBlock(), iRewardMileage);
		SC_ERROR(szError);
	}

	TRASH_ITEM tTrashItem = {pSellItem->SlotInfo,pSellItem->Item.iStackCount};
	DBPCItem SrcDBItem = {0,};

	if(pPC->MakeContainerSlotItemForTrash(1,&tTrashItem, &SrcDBItem) > 0)
	{
		//// DB Sending Start ////
		pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(!pMsg) return ErrMemoryAllocation;

		pMsg->Init(CASHSHOP_SD_SELL);
		*pMsg << pPC->GetCharID();
		pMsg->PushBack(pPC->GetLoginID(), MAX_LEN_ID);
		pMsg->PushBack(pPC->GetName(), sizeof(TCHAR)*LEN_NAME);
		*pMsg << iRewardMileage;
		pMsg->PushBack(&SrcDBItem, sizeof(DBPCItem));
		pMsg->PushBack(&tTrashItem, sizeof(TRASH_ITEM));

		if(!GetDBJobQueueEx()->AddDBJob(pMsg))
		{
			GetDBJobQueueEx()->Free(pMsg);
			return ErrPostDBJob;
		}
		/// DB Sending End ///

		// ºí·°¼¼ÆÃ
		Log_WriteToFile(CLogManager2::LOG_START,"ËûÏçS1¼àÊÓ--0005 \n ");
		pPC->SetBlock();
	}
	else 
		return ErrMakeTrashDBData;

	return ErrNoError;
}

int CPCMain::Proc_CASHSHOP_DS_SELL(CPC *pPC, TCHAR* pszAccountID, TCHAR* pszCharName, unsigned int iMileage, DBPCItem &tDBPCItem, TRASH_ITEM &tTrashItem)
{
	
	CCashJobMsg *pCashJobMsg = NULL;
	unsigned int iSeqID = g_Connector2OSP.GetNextSequenceID();  ;
	if(pPC)
	{
		// ¾ÆÀÌÅÛ »èÁ¦
		if(!pPC->TrashItem(tTrashItem.iContainerSlot.ContainerType, tTrashItem.iContainerSlot.SlotIndex, tTrashItem.iCount))
		{
			return ErrNotAvailableSell;
		}

		if(iMileage > 0 ) 
		{
			/// CashJob µî·Ï
			pCashJobMsg = GetCashJobManager()->AllocCashJobMsg();
			if(!pCashJobMsg) return ErrFatalError;

			pCashJobMsg->Init(iSeqID,CASHSHOP_JOB_SELL,pPC->GetLoginID(), pPC->GetCharID());
			pCashJobMsg->PushBack(&tDBPCItem, sizeof(DBPCItem));
			pCashJobMsg->PushBack(&tTrashItem, sizeof(TRASH_ITEM));

			// 20080314 mijin ¹Þ´Â ¸¶ÀÏ¸®Áö º¸³»ÁØ´Ù
			// osp¿¡ ·Î±×¸¦ ³²±â±â À§ÇØ
			*pCashJobMsg << iMileage;

			if(!GetCashJobManager()->AddCashJob(pCashJobMsg))
			{
				GetCashJobManager()->Free(pCashJobMsg);
				return ErrFatalError;
			}
		}
	}
	else
	{
		// ·Î±×
		LogWrite_CASHSHOP_DS_SELL(pPC, ErrAlreadyLogout, pszAccountID, pszCharName, iMileage, tDBPCItem, tTrashItem);
	}

	if(iMileage > 0 ) 
	{

		TCHAR szReservedFields[1024] = {0,};
		if(g_iOSPMode == SITE_SANDA) 
		{
			g_Connector2OSP.ReservedFields_Add(szReservedFields,"DID=",pPC->GetDID());			
			g_Connector2OSP.ReservedFields_Add(szReservedFields,":UIP=",pPC->GetPeerIPAddress());

			_tcscat(szReservedFields,":IList=");
			//{
				g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields,(int)tDBPCItem.ItemData.iItemID);			_tcscat(szReservedFields,";");
			//	g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields,tDBPCItem.ItemData.iBackPrice);			_tcscat(szReservedFields,";");
				g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields,(int)iMileage);			_tcscat(szReservedFields,";");

				g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields,(int)tTrashItem.iCount);					// °ÅÀÇ Ç×»ó 1
			//}

		}
		else
		{
			g_Connector2OSP.ReservedFields_Add(szReservedFields,":SID=",g_WorldID);
			g_Connector2OSP.ReservedFields_Add(szReservedFields,":CName=",pPC->GetName());
		}

		TCHAR szSetType[2] = "R";
		CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(tDBPCItem.ItemData.iItemID);
		if(pItemInfo && pItemInfo->m_iMileage)
		{
			strcpy(szSetType, "I");
		}
		if(!g_Connector2OSP.CMD_G2O_SET_MILE_v21(pszAccountID,iSeqID,iMileage,szReservedFields, szSetType))
		{
			if(pCashJobMsg) GetCashJobManager()->Free(pCashJobMsg);
			return ErrFailSendOSP;
		}
	}
	else if(iMileage == 0 )
	{
		Logging_CashItem(pPC, &tDBPCItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_SELL, tTrashItem.iCount, 0,0, NULL);	
		SendPacket_CASHSHOP_SC_SELL(pPC, LT_NO_ERROR, iMileage, &tTrashItem, true);
		// ºí·°ÇØÁ¦
		pPC->UnsetBlock();
	}
	else
	{	
		return ErrFatalError;
	}
	
	return ErrNoError;
}

void CPCMain::LogWrite_CASHSHOP_DS_SELL(CPC* pPC, int iError, TCHAR* pszAccountID, TCHAR* pszCharName, unsigned int iMileage, DBPCItem &tDBPCItem, TRASH_ITEM &tTrashItem)
{
	int iDoing = 0 ;
	bool bBlock = false;
	if(pPC)
	{
		iDoing = pPC->GetDoing();
		bBlock = pPC->IsBlock();
	}

	char szError[2000] = {0,};
	sprintf(szError, "CASHSHOP_DS_SELL %d [%s %s %d %d ] [%d] [%d,%d,%d,%d,%d,%I64d,%d] [%d %d %d]\n", 
		iError, pszAccountID, pszCharName, iDoing, bBlock,
		iMileage,
		tDBPCItem.ContainerInfo.ContainerType,
		tDBPCItem.ContainerInfo.SlotIndex,
		tDBPCItem.ItemData.iItemID,			
		tDBPCItem.ItemData.iStackCount,
		tDBPCItem.ItemData.iRare,		
		tDBPCItem.ItemData.iItemNo,			
		tDBPCItem.ItemData.iBackPrice,
		tTrashItem.iContainerSlot.ContainerType,
		tTrashItem.iContainerSlot.SlotIndex,
		tTrashItem.iCount);

	SC_ERROR(szError);
}

void CPCMain::Proc_CASHSHOP_JOB_SELL(CPC *pPC, int iError, int iMileage, const TCHAR *pBuffer)
{
	if(!pPC) return;

	DBPCItem SellItem			= {0,} ;
	TRASH_ITEM	TrashItem		= {CONTAINER_TYPE_INVALID, 0,0};
	int iBackMileage; // µÇµ¹·Á¹Þ´Â ¸¶ÀÏ¸®Áö 20080311 mijin

	GETDATA2(&SellItem, sizeof(DBPCItem));
	GETDATA2(&TrashItem, sizeof(TRASH_ITEM));

	GETVALUE2(iBackMileage); // µÇµ¹·Á¹Þ´Â ¸¶ÀÏ¸®Áö 20080311 mijin

	//AddMile(pPC, iMileage);

	if(iError)
	{
		TCHAR szError[1000] = {0,};
		sprintf(szError, "CASHSHOP_JOB_SELL %d [%s %s][%d][ %d %d %d ][ %d %d %I64d %d %d %d %d]\n",
			iError,pPC->GetLoginID(), pPC->GetName(),iMileage,

			TrashItem.iContainerSlot.ContainerType,
			TrashItem.iContainerSlot.SlotIndex,
			TrashItem.iCount,

			SellItem.ContainerInfo.ContainerType,
			SellItem.ContainerInfo.SlotIndex,
			SellItem.ItemData.iItemNo,
			SellItem.ItemData.iItemID,
			SellItem.ItemData.iRare,
			SellItem.ItemData.iStackCount,
			SellItem.ItemData.IsCash);
		SC_ERROR(szError);

		SendPacket_CASHSHOP_SC_SELL(pPC, iError);
	}
	else
	{
		//mijin 20080320
		pPC->SetMile(iMileage);

		// 20080314 mijin µÇÆÈ±â½Ã ¸¶ÀÏ¸®Áö ·Î±×°¡ 0À¸·Î ¼ÂÆÃµÇ¾îÀÖ¾î¼­ ¸¶ÀÏ¸®Áö »ðÀÔÇÔ
		Logging_CashItem(pPC, &SellItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_SELL, TrashItem.iCount, 0,iBackMileage, NULL);	
		SendPacket_CASHSHOP_SC_SELL(pPC, LT_NO_ERROR, iMileage, &TrashItem);
	}
	// ºí·°ÇØÁ¦
	if(pPC) pPC->UnsetBlock();

	return ;
}

void CPCMain::SendPacket_CASHSHOP_SC_SELL(CPC *pPC, GLOBAL_STRING_ID iErrorMsg, int iMileage, TRASH_ITEM *pTrashItem, bool bSkipUpdate /* = false */)
{
	CPacketComposer packet(CASHSHOP_SC_SELL);
	packet << iErrorMsg;

	if(iErrorMsg == LT_NO_ERROR)
	{
		packet << pPC->GetGUID();
		packet << iMileage;
		packet.PushBack(pTrashItem, sizeof(TRASH_ITEM));
		packet << (UINT8)bSkipUpdate;
	}

	if(pPC->CheckDoing(DOING_CASHSHOP))
	SENDPACKET2(pPC, packet);
}

// {{{ add by zjp 2008-08-28
void CPCMain::SendPacket_CASHSHOP_SC_ASK_BUY(CPC* pPC, GLOBAL_STRING_ID iErrorMsg, int nPackageID, int iPackageID[], TCHAR* pszRcvCharName)
{
	if(iErrorMsg == LT_NO_ERROR)
		return;
	if (nPackageID <= 0)
		return;

	CPacketComposer packet(CASHSHOP_SC_ASK_BUY);

	UINT8 iLen = min(strlen(pszRcvCharName), LEN_NAME);

	packet	<< iErrorMsg;
	packet	<< (UINT8)nPackageID;
	packet.PushBack(iPackageID, sizeof(int)*nPackageID);
	packet	<< iLen;
	packet.PushBack(pszRcvCharName, iLen);

	SENDPACKET2(pPC, packet);
}
// }}} add by zjp 2008-08-28

// {{{ add by zjp 2008-08-28
void CPCMain::SendPacket_CASHSHOP_SC_ASK_BUY_RECV(CPC* pPC, TCHAR* szRequestName,TCHAR* pszMsg, int nPackageID, int iPackageID[])
{
	UINT8		nMsg	= (UINT8)min(MAX_CHATMSG_LEN,_tcslen(pszMsg));
	UINT8		iLen	= (UINT8)min(strlen(szRequestName), LEN_NAME);

	if (nPackageID <= 0)
		return;

	CPacketComposer packet(CASHSHOP_SC_ASK_BUY_RECV);

	packet		<< (UINT8)nPackageID;
	packet.PushBack(iPackageID, sizeof(int)*nPackageID);
	packet		<< iLen;
	packet.PushBack(szRequestName, iLen);
	packet		<< nMsg;
	packet.PushBack(pszMsg,(USHORT)nMsg);

	SENDPACKET2(pPC, packet);
}
// }}} add by zjp 2008-08-28

//////////////////////////////////////////////////////////////////////////

int CPCMain::Proc_CASHSHOP_CS_COUPON(CPC *pPC,TCHAR* pszCouponCode,int iCodeLen)
{
	// »óÅÂÃ¼Å·
	{
		if(!g_iOSPCashShopMode) return ErrNotOpenCashShop;
		if(!pPC->CheckDoing(DOING_CASHSHOP)) return ErrInvalidDoing;
		if(pPC->IsBlock()) return ErrInvalidBlocking;
	}

	unsigned int iSeqID = g_Connector2OSP.GetNextSequenceID(); //

	/// CashJob µî·Ï
	CCashJobMsg *pCashJobMsg = GetCashJobManager()->AllocCashJobMsg();
	if(!pCashJobMsg) return ErrFatalError;

	pCashJobMsg->Init(iSeqID,CASHSHOP_JOB_COUPON,pPC->GetLoginID(),pPC->GetCharID());
	pCashJobMsg->PushBack(iCodeLen);
	pCashJobMsg->PushBack(pszCouponCode,iCodeLen);

	if(!GetCashJobManager()->AddCashJob(pCashJobMsg))
	{
		GetCashJobManager()->Free(pCashJobMsg);
		return ErrFatalError;
	}

	TCHAR szReservedFields[1024] = {0,};
	if(g_iOSPMode == SITE_SANDA) 
	{
		g_Connector2OSP.ReservedFields_Add(szReservedFields,"DID=",pPC->GetDID());				
		g_Connector2OSP.ReservedFields_Add(szReservedFields,":UIP=",pPC->GetPeerIPAddress());
	}
	else
	{
		g_Connector2OSP.ReservedFields_Add(szReservedFields,":SID=",g_WorldID);
		g_Connector2OSP.ReservedFields_Add(szReservedFields,":CName=",pPC->GetName());
	}

	if(!g_Connector2OSP.CMD_G2O_USE_COUPON_v21(pPC->GetLoginID(),iSeqID,pszCouponCode,szReservedFields))
	{
		GetCashJobManager()->Free(pCashJobMsg);
		return ErrFailSendOSP;
	}

	// ºí·°¼¼ÆÃ
	Log_WriteToFile(CLogManager2::LOG_START,"ËûÏçS1¼àÊÓ--0006 \n ");
	pPC->SetBlock();

	return ErrNoError;
}

void CPCMain::Proc_CASHSHOP_JOB_COUPON(CPC *pPC,GLOBAL_STRING_ID iErrorMsg,UINT8 uiRewardType,int iRemainValue,int iAdditionalValue, UINT32 uiGiftID,int iCount, const TCHAR *pBuffer)
{
	UNREFERENCED_PARAMETER(iCount);

	if(!pPC) return ;

	// ºí·°ÇØÁ¦
	pPC->UnsetBlock();

	int iCodeLen					= 0;
	TCHAR szCouponCode[LEN_COUPON_CODE+1] = {0,};

	GETVALUE2(iCodeLen);
	if(iCodeLen > LEN_COUPON_CODE) iCodeLen = LEN_COUPON_CODE;
	GETDATA2(szCouponCode,iCodeLen);

	CPacketComposer packet(CASHSHOP_SC_COUPON);

	if(iErrorMsg == 0)
	{
		if(uiRewardType == 'M')
		{
			pPC->SetMile(iRemainValue);

			iErrorMsg = 9002003;			// iMilage ¸¶ÀÏ¸®Áö¸¦ È¹µæÇÏ¼Ì½À´Ï´Ù.
			packet << iErrorMsg;
			packet << iAdditionalValue << iRemainValue;
		}
		else if(uiRewardType == 'C')
		{
			pPC->SetOz(iRemainValue);

			iErrorMsg = 9002010;			// iOz ¸¦ È¹µæÇÏ¼Ì½À´Ï´Ù.
			packet << iErrorMsg;
			packet << iAdditionalValue << iRemainValue;
		}
		else if(uiRewardType == 'I')
		{
			CGiftInfo *pGiftInfo = GetGiftInfoManager()->GetGiftInfo(uiGiftID);
			if(!pGiftInfo)
			{
				iErrorMsg = 9002009;

				TCHAR szError[1000] = {0,};
				sprintf(szError, "CASHSHOP_JOB_COUPON %d [%s %s] Coupon NO: %s, GiftID : %d RewardType : %c\n", iErrorMsg,pPC->GetLoginID(), pPC->GetName(),szCouponCode, uiGiftID, uiRewardType);
				SC_ERROR(szError);
			}
			else
			{
				// Database Packet
				USER_GIFT tUserGift = { 0, uiGiftID };

				CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
				if(!pMsg) return ;

				pMsg->Init(GIFT_SD_ADD);
				*pMsg << pPC->GetCharID();
				pMsg->PushBack(pPC->GetLoginID(), MAX_LEN_ID);
				pMsg->PushBack(&tUserGift, sizeof(USER_GIFT));

				if(!GetDBJobQueueEx()->AddDBJob(pMsg))
				{
					TCHAR szError[1000] = {0,};
					sprintf(szError, "CASHSHOP_JOB_COUPON %d [%s %s] Coupon NO: %s, GiftID : %d RewardType : %c\n", iErrorMsg,pPC->GetLoginID(), pPC->GetName(),szCouponCode, uiGiftID, uiRewardType);
					SC_ERROR(szError);

					GetDBJobQueueEx()->Free(pMsg);
					return ;
				}

				// Client Packet
				iErrorMsg = 9002004;			// uiGiftIDÀ» È¹µæÇÏ¼Ì½À´Ï´Ù. Gift ¸¦ È®ÀÎÇÏ¼¼¿ä....
			}

			packet << iErrorMsg;
			packet << uiGiftID;

		}
		else
		{
			packet << (UINT32)DEFAULT_ERROR_ID << (int)0;
	
			TCHAR szError[1000] = {0,};
			sprintf(szError, "CASHSHOP_JOB_COUPON %d [%s %s] Coupon NO: %s, GiftID : %d RewardType : %c\n", iErrorMsg,pPC->GetLoginID(), pPC->GetName(),szCouponCode, uiGiftID, uiRewardType);
			SC_ERROR(szError);
		}
	}
	else
	{
		packet << iErrorMsg;
		TCHAR szError[1000] = {0,};
		sprintf(szError, "CASHSHOP_JOB_COUPON %d [%s %s] Coupon NO: %s, GiftID : %d RewardType : %c\n", iErrorMsg,pPC->GetLoginID(), pPC->GetName(),szCouponCode, uiGiftID, uiRewardType);
		SC_ERROR(szError);

	}
	SENDPACKET2(pPC, packet);

	return ;
}


//////////////////////////////////////////////////////////////////////////

// Âò¸®½ºÆ® ¼Û½Å(CASHSHOP_CS_INFO¿¡ ÀÇÇØ¼­ ÀÚµ¿À¸·Î Å¬¶óÀÌ¾ðÆ®¿¡ ¼Û½Å)
//CASHSHOP_SC_WISH_LIST,
// int					iCnt;			// Âò°³¼ö
// int					iPackageID;		// ÆÐÅ°Áö¾ÆÀÌµð
// ...									// Âò°³¼ö¸¸Å­
void CPCMain::SendPacket_CASHSHOP_SC_WISH_LIST(CPC* pPC)
{
	STL_WishList* pSTL = pPC->GetWishList()->GetSTL();
	if(!pSTL) return;

	int iCount = 0;
	int iPackageID = 0;
	int arrPackageID[CASHSHOP_MAX_WISH];
	for(STL_WishList_i it = pSTL->begin(); it != pSTL->end(); ++it)
	{
		iPackageID = (*it);
		arrPackageID[iCount++] = iPackageID;
		if(CASHSHOP_MAX_WISH <= iCount) break;
	}

	// µ¥ÀÌÅÍ¸¦ ¼Û½Å
	if(0 < iCount)
	{
		CPacketComposer objPacket(CASHSHOP_SC_WISH_LIST);
		objPacket.PushBack(iCount);
		for(int i=0; i<iCount; i++)
		{
			objPacket.PushBack(arrPackageID[i]);
		}
		SENDPACKET2(pPC, objPacket);
	}	
}

// ÂòÃß°¡(DB)
//CASHSHOP_SD_WISH_ADD,
// USERID				uiUserID;		// À¯Àú¾ÆÀÌµð
// int					iPackageID;		// ÆÐÅ°Áö¾ÆÀÌµð
void CPCMain::SendPacket_CASHSHOP_SD_WISH_ADD(CPC* pPC, int iPackageID)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(CASHSHOP_SD_WISH_ADD);
	pMsg->PushBack(pPC->GetUserID());
	pMsg->PushBack(iPackageID);
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// ÂòÃß°¡
//CASHSHOP_SC_WISH_ADD,
// GLOBAL_STRING_ID		iErrorMsg;
// int					iPackageID;		// ÆÐÅ°Áö¾ÆÀÌµð(¼º°øÀÏ¶§¸¸)
void CPCMain::SendPacket_CASHSHOP_SC_WISH_ADD(CPC *pPC, GLOBAL_STRING_ID iErrorMsg, int iPackageID)
{
	CPacketComposer objPacket(CASHSHOP_SC_WISH_ADD);
	objPacket.PushBack(iErrorMsg);
	objPacket.PushBack(iPackageID);
	SENDPACKET2(pPC, objPacket);
}

// Âò»èÁ¦(DB)
//CASHSHOP_SD_WISH_DEL,
// USERID				uiUserID;		// À¯Àú¾ÆÀÌµð
// int					iPackageID;		// ÆÐÅ°Áö¾ÆÀÌµð
void CPCMain::SendPacket_CASHSHOP_SD_WISH_DEL(CPC* pPC, int iPackageID)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(CASHSHOP_SD_WISH_DEL);
	pMsg->PushBack(pPC->GetUserID());
	pMsg->PushBack(iPackageID);
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// Âò»èÁ¦
//CASHSHOP_SC_WISH_DEL,
// GLOBAL_STRING_ID		iErrorMsg;
// int					iPackageID;		// ÆÐÅ°Áö¾ÆÀÌµð(¼º°øÀÏ¶§¸¸)
void CPCMain::SendPacket_CASHSHOP_SC_WISH_DEL(CPC *pPC, GLOBAL_STRING_ID iErrorMsg, int iPackageID)
{
	CPacketComposer objPacket(CASHSHOP_SC_WISH_DEL);
	objPacket.PushBack(iErrorMsg);
	objPacket.PushBack(iPackageID);
	SENDPACKET2(pPC, objPacket);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.04.12 dhpark
// Note		: Âò Ãß°¡
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_CASHSHOP_CS_WISH_ADD(CPC* pPC, int iPackageID)
{
	if(!g_iOSPCashShopMode)
	{
		SendPacket_CASHSHOP_SC_WISH_ADD(pPC, CASHSHOP_ERROR_NOT_OPENED, 0);
	}

#ifndef __USE_FIELD_CASH
	// »óÅÂ °Ë»ç
	if(!pPC->CheckDoing(DOING_CASHSHOP))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CASHSHOP_CS_WISH_ADD() -- if(!pPC->CheckDoing(DOING_CASHSHOP))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);

		SendPacket_CASHSHOP_SC_WISH_ADD(pPC, DEFAULT_ERROR_ID, 0);
		return;
	}
#endif

	// ºí·ÏÁßÀÎÁö °Ë»ç
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CASHSHOP_CS_WISH_ADD() -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);

		SendPacket_CASHSHOP_SC_WISH_ADD(pPC, DEFAULT_ERROR_ID, 0);
		return;
	}

	CCashShopInfo* pPackageInfo = GetCashShopInfoManager()->GetPackageInfo(iPackageID);
	if(!pPackageInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CASHSHOP_CS_WISH_ADD() -- if(!pPackageInfo)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iPackageID = %d\n", pPC->GetName(), pPC->GetCharID(), iPackageID);
		SC_ERROR(szError);

		SendPacket_CASHSHOP_SC_WISH_ADD(pPC, DEFAULT_ERROR_ID, 0);
		return;
	}
	
	if(CASHSHOP_MAX_WISH <= pPC->GetWishList()->GetCount())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CASHSHOP_CS_WISH_ADD() -- if(CASHSHOP_MAX_WISH <= pPC->GetWishList()->GetCount())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iPackageID = %d, iCnt = %d\n", pPC->GetName(), pPC->GetCharID(), iPackageID, pPC->GetWishList()->GetCount());
		SC_ERROR(szError);

		SendPacket_CASHSHOP_SC_WISH_ADD(pPC, 9005003, 0); // ¿¡·¯ - MAX¸¦ ³Ñ¾ú´Ù
		return;
	}

	if(!pPC->GetWishList()->Add(iPackageID))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CASHSHOP_CS_WISH_ADD() -- if(!pPC->GetWishList()->Add(iPackageID))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iPackageID = %d\n", pPC->GetName(), pPC->GetCharID(), iPackageID);
		SC_ERROR(szError);

		SendPacket_CASHSHOP_SC_WISH_ADD(pPC, 9005001, 0); // ¿¡·¯ - Âò¸®½ºÆ®¿¡ ÀÌ¹Ì ÀÖ´Ù
		return;
	}

	SendPacket_CASHSHOP_SD_WISH_ADD(pPC, iPackageID);		// DBÀúÀå
	SendPacket_CASHSHOP_SC_WISH_ADD(pPC, 0, iPackageID);	// Client¼Û½Å
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.04.12 dhpark
// Note		: Âò Ãß°¡(DB)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_CASHSHOP_SD_WISH_ADD(USERID uiUserID, int iPackageID)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CASHSHOP_SD_WISH_ADD() -- if(!pGameDB)\n");
		SC_ERROR(szError);
		assert(pGameDB);
		return;
	}

	if(!pGameDB->Ex_Wish_Insert(uiUserID, iPackageID))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CASHSHOP_SD_WISH_ADD() -- if(!pGameDB->Ex_Wish_Insert())\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %d, iPackageID = %d\n", uiUserID, iPackageID);
		SC_ERROR(szError);
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.04.12 dhpark
// Note		: Âò »èÁ¦
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_CASHSHOP_CS_WISH_DEL(CPC* pPC, int iPackageID)
{
	if(!g_iOSPCashShopMode)
	{
		SendPacket_CASHSHOP_SC_WISH_DEL(pPC, CASHSHOP_ERROR_NOT_OPENED, 0);
	}
	// »óÅÂ °Ë»ç
	if(!pPC->CheckDoing(DOING_CASHSHOP))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CASHSHOP_CS_WISH_DEL() -- if(!pPC->CheckDoing(DOING_CASHSHOP))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);

		SendPacket_CASHSHOP_SC_WISH_DEL(pPC, DEFAULT_ERROR_ID, 0);
		return;
	}

	// ºí·ÏÁßÀÎÁö °Ë»ç
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CASHSHOP_CS_WISH_DEL() -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);

		SendPacket_CASHSHOP_SC_WISH_DEL(pPC, DEFAULT_ERROR_ID, 0);
		return;
	}

	CCashShopInfo* pPackageInfo = GetCashShopInfoManager()->GetPackageInfo(iPackageID);
	if(!pPackageInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CASHSHOP_CS_WISH_DEL() -- if(!pPackageInfo)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iPackageID = %d\n", pPC->GetName(), pPC->GetCharID(), iPackageID);
		SC_ERROR(szError);

		SendPacket_CASHSHOP_SC_WISH_DEL(pPC, DEFAULT_ERROR_ID, 0);
		return;
	}

	if(!pPC->GetWishList()->Delete(iPackageID))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CASHSHOP_CS_WISH_DEL() -- if(!pPC->GetWishList()->Delete(iPackageID))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iPackageID = %d\n", pPC->GetName(), pPC->GetCharID(), iPackageID);
		SC_ERROR(szError);

		SendPacket_CASHSHOP_SC_WISH_DEL(pPC, 9005004, 0); // ¿¡·¯ - Âò¸®½ºÆ®¿¡ ¾ø´Ù
		return;
	}

	SendPacket_CASHSHOP_SD_WISH_DEL(pPC, iPackageID);		// DBÀúÀå
	SendPacket_CASHSHOP_SC_WISH_DEL(pPC, 0, iPackageID);	// Client¼Û½Å
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.04.12 dhpark
// Note		: Âò »èÁ¦(DB)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_CASHSHOP_SD_WISH_DEL(USERID uiUserID, int iPackageID)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CASHSHOP_SD_WISH_DEL() -- if(!pGameDB)\n");
		SC_ERROR(szError);
		assert(pGameDB);
		return;
	}

	if(!pGameDB->Ex_Wish_Delete(uiUserID, iPackageID))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CASHSHOP_SD_WISH_DEL() -- if(!pGameDB->Ex_Wish_Delete())\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %d, iPackageID = %d\n", uiUserID, iPackageID);
		SC_ERROR(szError);
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.11 mijin
// Note		: Ä³½¬ À¯Àú°£ °Å·¡
//
// Âü°í : Áß±¹¿¡¼­´Â ¾ÆÀÌÅÛ¾ÆÀÌµð°¡ ÇÏ³ªÀÌ»óÀº Á¸ÀçÇØ¾ßµÇ¹Ç·Î(OSP) µðÆúÆ®°¡
//			g_Connector2OSP.ReservedFields_Add(szReservedFields,":ICNT=", "1");
//			_tcscat(szReservedFields,":IList=");
//
//			g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 0);		_tcscat(szReservedFields,";");
//			g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 0);		_tcscat(szReservedFields,";");
//			g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 1);
//ÀÌ·¸°Ô µË´Ï´Ù
////////////////////////////////////////////////////////////////////////////////
int CPCMain::Proc_CASHSHOP_CS_TRADE(CPC *pActPC, UINT8 byActDBPCItemCnt, DBPCItem arrActDBPCItem[], CPC *pRcvPC, UINT8 byRcvDBPCItemCnt, DBPCItem arrRcvDBPCItem[])
{
	if(!g_iOSPCashShopMode) return ErrNotOpenCashShop;
	if(GetLocalizationManager()->GetFlag(LOCAL_DEFINE_CASHSHOP)) return ErrNotOpenCashShop;
	if(pActPC->IsBlock()) return ErrInvalidBlocking;

	// Ä³½¬Àâ µî·Ï
	CCashJobMsg *pMsg = GetCashJobManager()->AllocCashJobMsg();
	if(!pMsg) return ErrMemoryAllocation;

	unsigned int iSeqID = g_Connector2OSP.GetNextSequenceID();

	TCHAR szReservedFields[1024] = {0,};

	g_Connector2OSP.ReservedFields_Add(szReservedFields,"SID=", g_WorldID);
	g_Connector2OSP.ReservedFields_Add(szReservedFields,":GID=", g_ServerID);
	g_Connector2OSP.ReservedFields_Add(szReservedFields,":BillingKey=", "-");

	int uiFee;

	if( pActPC->GetTrade()->CheckCash() ) // ¿äÃ»ÀÚ°¡ Ä³½¬ »ç¿ëÀÚÀÏ°æ¿ì
	{
		pMsg->Init(iSeqID, TRADE_JOB, pActPC->GetLoginID(), pActPC->GetCharID());
		*pMsg  << pRcvPC->GetCharID();

		if(!GetCashJobManager()->AddCashJob(pMsg))
		{
			GetCashJobManager()->Free(pMsg);
			return ErrFatalError;
		}

		uiFee = (pActPC->GetTrade()->GetCashComm() > 0 ? pActPC->GetTrade()->GetCashComm() : pActPC->GetTrade()->GetMileComm());

		g_Connector2OSP.ReservedFields_Add(szReservedFields,":RecvID=", pRcvPC->GetLoginID());
		g_Connector2OSP.ReservedFields_Add(szReservedFields,":RecvFee=", uiFee);		
		g_Connector2OSP.ReservedFields_Add(szReservedFields,":UIP=", pActPC->GetPeerIPAddress());
		g_Connector2OSP.ReservedFields_Add(szReservedFields,":Desc=", "-");		
		
		if(byActDBPCItemCnt <= 0)
		{

			g_Connector2OSP.ReservedFields_Add(szReservedFields,":ICNT=", "1");
			_tcscat(szReservedFields,":IList=");

			g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 0);		_tcscat(szReservedFields,";");
			g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 0);		_tcscat(szReservedFields,";");
			g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 1);
		}
		else
		{
			g_Connector2OSP.ReservedFields_Add(szReservedFields,":ICNT=", byActDBPCItemCnt);

			_tcscat(szReservedFields,":IList=");

			for(int i=0; i<byActDBPCItemCnt; i++)
			{
				g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, (int)arrActDBPCItem[i].ItemData.iItemID);		_tcscat(szReservedFields,";");
				g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 0);										_tcscat(szReservedFields,";");
				g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, arrActDBPCItem[i].ItemData.iStackCount);
			}
		}
		//g_Connector2OSP.ReservedFields_Add(szReservedFields,":RecvICNT=", byRcvDBPCItemCnt);

		if(byRcvDBPCItemCnt <= 0)
		{
			g_Connector2OSP.ReservedFields_Add(szReservedFields,":RecvICNT=", "1");
			_tcscat(szReservedFields,":RecvIList=");

			g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 0);		_tcscat(szReservedFields,";");
			g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 0);		_tcscat(szReservedFields,";");
			g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 1);
		}
		else
		{
			g_Connector2OSP.ReservedFields_Add(szReservedFields,":RecvICNT=", byRcvDBPCItemCnt);
			_tcscat(szReservedFields,":RecvIList=");

			for(int i=0; i<byRcvDBPCItemCnt; i++)
			{
				g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, (int)arrRcvDBPCItem[i].ItemData.iItemID);		_tcscat(szReservedFields,";");
				g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 0);										_tcscat(szReservedFields,";");
				g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, arrRcvDBPCItem[i].ItemData.iStackCount);
			}
		}

		if(!g_Connector2OSP.CMD_G2O_USE_TRADE(iSeqID, TRADE_TYPE_USER, pActPC->GetLoginID(), pActPC->GetTrade()->GetCash(), pActPC->GetTrade()->GetMile(), 0, 3, szReservedFields))
		{
			CCashJobMsg tCashJob;
			GetCashJobManager()->PopCashJob(iSeqID, &tCashJob);

			TCHAR szError[1000] = {0,};
			sprintf(szError, "Proc_CASHSHOP_CS_TRADE [CMD_G2O_USE_TRADE][ ActPC %s %s %d %d ][ RcvPC %s %s ] \n",
				pActPC->GetLoginID(),pActPC->GetName(), pActPC->GetTrade()->GetCash(), pActPC->GetTrade()->GetMile(),
				pRcvPC->GetLoginID(),pRcvPC->GetName());
			SC_ERROR(szError);

			return ErrFailSendOSP;
		}
	}
	else // ´ë»óÀÚ°¡ Ä³½¬ »ç¿ëÀÚÀÏ°æ¿ì
	{
		pMsg->Init(iSeqID, TRADE_JOB, pRcvPC->GetLoginID(), pRcvPC->GetCharID());
		*pMsg  << pActPC->GetCharID();

		if(!GetCashJobManager()->AddCashJob(pMsg))
		{
			GetCashJobManager()->Free(pMsg);
			return ErrFatalError;
		}


		uiFee = (pRcvPC->GetTrade()->GetCashComm() > 0 ? pRcvPC->GetTrade()->GetCashComm() : pRcvPC->GetTrade()->GetMileComm());

		g_Connector2OSP.ReservedFields_Add(szReservedFields,":RecvID=", pActPC->GetLoginID());
		g_Connector2OSP.ReservedFields_Add(szReservedFields,":RecvFee=", uiFee);		
		g_Connector2OSP.ReservedFields_Add(szReservedFields,":UIP=", pRcvPC->GetPeerIPAddress());
		g_Connector2OSP.ReservedFields_Add(szReservedFields,":Desc=", "-");
		//g_Connector2OSP.ReservedFields_Add(szReservedFields,":ICNT=", byRcvDBPCItemCnt);
		
		if(byRcvDBPCItemCnt <= 0)
		{
			g_Connector2OSP.ReservedFields_Add(szReservedFields,":ICNT=", "1");
			_tcscat(szReservedFields,":IList=");

			g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 0);		_tcscat(szReservedFields,";");
			g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 0);		_tcscat(szReservedFields,";");
			g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 1);
		}
		else
		{
			g_Connector2OSP.ReservedFields_Add(szReservedFields,":ICNT=", byRcvDBPCItemCnt);
			_tcscat(szReservedFields,":IList=");

			for(int i=0; i<byRcvDBPCItemCnt; i++)
			{
				g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, (int)arrRcvDBPCItem[i].ItemData.iItemID);		_tcscat(szReservedFields,";");
				g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 0);										_tcscat(szReservedFields,";");
				g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, arrRcvDBPCItem[i].ItemData.iStackCount);
			}
		}
		//g_Connector2OSP.ReservedFields_Add(szReservedFields,":RecvICNT=", byActDBPCItemCnt);

		if(byActDBPCItemCnt <= 0)
		{
			g_Connector2OSP.ReservedFields_Add(szReservedFields,":RecvICNT=", "1");
			_tcscat(szReservedFields,":RecvIList=");

			g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 0);		_tcscat(szReservedFields,";");
			g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 0);		_tcscat(szReservedFields,";");
			g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 1);
		}
		else
		{
			g_Connector2OSP.ReservedFields_Add(szReservedFields,":RecvICNT=", byActDBPCItemCnt);
			_tcscat(szReservedFields,":RecvIList=");

			for(int i=0; i<byActDBPCItemCnt; i++)
			{
				g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, (int)arrActDBPCItem[i].ItemData.iItemID);		_tcscat(szReservedFields,";");
				g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 0);										_tcscat(szReservedFields,";");
				g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, arrActDBPCItem[i].ItemData.iStackCount);
			}
		}


		if(!g_Connector2OSP.CMD_G2O_USE_TRADE(iSeqID, TRADE_TYPE_USER, pRcvPC->GetLoginID(), pRcvPC->GetTrade()->GetCash(), pRcvPC->GetTrade()->GetMile(), 0, 3 /* Á÷°Å·¡ÀÏ¶§´Â 3ÃÊ·Î*/, szReservedFields))
		{
			CCashJobMsg tCashJob;
			GetCashJobManager()->PopCashJob(iSeqID, &tCashJob);

			TCHAR szError[1000] = {0,};
			sprintf(szError, "Proc_CASHSHOP_CS_TRADE [CMD_G2O_USE_TRADE][ ActPC %s %s ][ RcvPC %s %s %d %d ] \n",
				pActPC->GetLoginID(),pActPC->GetName(),
				pRcvPC->GetLoginID(),pRcvPC->GetName(), pRcvPC->GetTrade()->GetCash(), pRcvPC->GetTrade()->GetMile());
			SC_ERROR(szError);

			return ErrFailSendOSP;
		}

	}

#ifdef __USE_LOGOUT_BLOCK
	// ·Î±×¾Æ¿ôºí·°¼¼ÆÃ
	pActPC->SetLogoutBlock(30000);
	pRcvPC->SetLogoutBlock(30000);
#endif

	// ºí·°¼¼ÆÃ
	pActPC->SetBlock();
	pRcvPC->SetBlock();

	return ErrNoError;
}


void CPCMain::Proc_CASHSHOP_JOB_TRADE(CPC *pActPC, int iActCash, int iActMile, CPC *pRcvPC, int iRcvCash, int iRcvMile, int iError, const TCHAR *pBuffer)
{
	// ºí·° ÇØÁ¦
	pActPC->UnsetBlock();
	pRcvPC->UnsetBlock();

	//20080312 mijin Ä³½¬µ¿±âÈ­
	if(pActPC)
		AddCash(pActPC, iActCash, iActMile);
	if(pRcvPC)
		AddCash(pRcvPC, iRcvCash, iRcvMile);

	if(iError == LT_NO_ERROR)
	{
		UINT8 byActDBPCItemCnt = 0, byRcvDBPCItemCnt = 0;
		DBPCItem arrActDBPCItem[MAX_TRADE_SLOT], arrRcvDBPCItem[MAX_TRADE_SLOT];
		ZeroMemory(arrActDBPCItem, sizeof(DBPCItem)*MAX_TRADE_SLOT);
		ZeroMemory(arrRcvDBPCItem, sizeof(DBPCItem)*MAX_TRADE_SLOT);
		GetCheckItemListForTrade(pActPC, arrActDBPCItem, byActDBPCItemCnt, pRcvPC, arrRcvDBPCItem, byRcvDBPCItemCnt);

		// µ·±³È¯ÇÔ¼ö È£Ãâ
		//AddMoney(pActPC, pRcvPC->GetTrade()->GetMoney() - pActPC->GetTrade()->GetMoney());
		//AddMoney(pRcvPC, pActPC->GetTrade()->GetMoney() - pRcvPC->GetTrade()->GetMoney());

		// Ely °Å·¡ ·Î±×
		if(pActPC->GetTrade()->GetMoney() > 0)
			Log_Ely(pActPC,COSPPacket4Log::LOGTYPE_ITEM::GIVE_TRADE,pActPC->GetTrade()->GetMoney(),pRcvPC);
		if(pRcvPC->GetTrade()->GetMoney() > 0)
			Log_Ely(pRcvPC,COSPPacket4Log::LOGTYPE_ITEM::GIVE_TRADE,pRcvPC->GetTrade()->GetMoney(),pActPC);


		// *** ¾ÆÀÌÅÛ±³È¯À» ÇÏ±âÀü¿¡ ·Î±×¸¦ º¸³»¾ßÇÕ´Ï´Ù. ·Î±×ÇÔ¼ö°¡ CItem*ÇüÀ» ¿øÇÏ¹Ç·Î ½ÇÁ¦ º¯°æÇÑÈÄ¿¡ ·Î±×¸¦ ³²±æ¼ö¾ø½À´Ï´Ù.
		for(int i=0; i<byActDBPCItemCnt; i++)
		{
//			CItem* pItem = pActPC->GetItem((CONTAINER_TYPE)arrActDBPCItem[i].ContainerInfo.ContainerType, arrActDBPCItem[i].ContainerInfo.SlotIndex);
//			if(pItem)
//			{
				CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(arrActDBPCItem[i].ItemData.iItemID);
				if(pItemInfo && pItemInfo->m_bCash) 
					Logging_CashItem(pActPC, &arrActDBPCItem[i].ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_GIVE_TRADE, arrActDBPCItem[i].ItemData.iStackCount, 0, 0, pRcvPC->GetName());
				else
					Logging_Item(pActPC, &arrActDBPCItem[i].ItemData, COSPPacket4Log::LOGTYPE_ITEM::GIVE_TRADE, arrActDBPCItem[i].ItemData.iStackCount, pRcvPC);
					
//			}
		}
		for(int i=0; i<byRcvDBPCItemCnt; i++)
		{
//			CItem* pItem = pRcvPC->GetItem((CONTAINER_TYPE)arrRcvDBPCItem[i].ContainerInfo.ContainerType, arrRcvDBPCItem[i].ContainerInfo.SlotIndex);
//			if(pItem)
//			{
				CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(arrRcvDBPCItem[i].ItemData.iItemID);
				if(pItemInfo && pItemInfo->m_bCash) 
					Logging_CashItem(pRcvPC, &arrRcvDBPCItem[i].ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_GIVE_TRADE, arrRcvDBPCItem[i].ItemData.iStackCount, 0, 0, pActPC->GetName());
				else
					Logging_Item(pRcvPC, &arrRcvDBPCItem[i].ItemData, COSPPacket4Log::LOGTYPE_ITEM::GIVE_TRADE, arrRcvDBPCItem[i].ItemData.iStackCount, pActPC);
//			}
		}

		// ¾ÆÀÌÅÛ±³È¯ÇÔ¼ö È£Ãâ
		MoveItemsToEmptySlot(pActPC, byActDBPCItemCnt, arrActDBPCItem, pRcvPC);
		MoveItemsToEmptySlot(pRcvPC, byRcvDBPCItemCnt, arrRcvDBPCItem, pActPC);


		// Ä³½¬°Å·¡½Ã ·Î±×
		if(pActPC->GetTrade()->CheckCash())
		{
			if(pActPC->GetTrade()->GetCash() > 0)
				Log_CashItem(pActPC, OSP_ITEMID_CASH, 0, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_GIVE_TRADE, pActPC->GetTrade()->GetCash(), pActPC->GetTrade()->GetCash(), 0, pRcvPC->GetName());
			else if(pActPC->GetTrade()->GetMile() > 0)
				Log_CashItem(pActPC, OSP_ITEMID_MILE, 0, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_GIVE_TRADE, pActPC->GetTrade()->GetMile(), 0, pActPC->GetTrade()->GetMile(), pRcvPC->GetName());
		}
		if(pRcvPC->GetTrade()->CheckCash())
		{
			if(pRcvPC->GetTrade()->GetCash() > 0)
				Log_CashItem(pRcvPC, OSP_ITEMID_CASH, 0, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_GIVE_TRADE, pRcvPC->GetTrade()->GetCash(), pRcvPC->GetTrade()->GetCash(), 0, pActPC->GetName());
			else if(pRcvPC->GetTrade()->GetMile() > 0)
				Log_CashItem(pRcvPC, OSP_ITEMID_MILE, 0, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_GIVE_TRADE, pRcvPC->GetTrade()->GetMile(), 0, pRcvPC->GetTrade()->GetMile(), pActPC->GetName());
		}

		SendPack_CASHSHOP_SC_TRADE(iError, pActPC, pRcvPC, arrActDBPCItem, byActDBPCItemCnt, arrRcvDBPCItem, byRcvDBPCItemCnt);
	}
	else
	{
		//»©ÁØ ¿¤¸® ·Ñ¹é
		AddMoney(pActPC, pActPC->GetTrade()->GetMoney() - pRcvPC->GetTrade()->GetMoney());
		AddMoney(pRcvPC, pRcvPC->GetTrade()->GetMoney() - pActPC->GetTrade()->GetMoney());

		TCHAR szError[1000] = {0,};
		sprintf(szError, "CASHSHOP_JOB_TRADE %d [ ActPC %s %s %d %d %I64u][ RcvPC %s %s %d %d %I64u] \n",
			iError, pActPC->GetLoginID(),pActPC->GetName(), iActCash, iActMile, pActPC->GetMoney(),
			pRcvPC->GetLoginID(),pRcvPC->GetName(), iRcvCash, iRcvMile, pRcvPC->GetMoney());
		SC_ERROR(szError);

		SendPack_CASHSHOP_SC_TRADE(iError, pActPC, pRcvPC);
	}
}

void CPCMain::SendPack_CASHSHOP_SC_TRADE(int iError, CPC *pActPC, CPC *pRcvPC, DBPCItem arrActDBPCItem[], UINT8 byActDBPCItemCnt, DBPCItem arrRcvDBPCItem[], UINT8 byRcvDBPCItemCnt )
{
	if(iError == LT_NO_ERROR)
	{
		// DBÀúÀå
		// *** ÁÖÀÇ *** DBÀúÀå½Ã´Â ±³È¯ÀÌ ¿Ï·áµÈ »óÅÂÀÇ µ¥ÀÌÅÍ¸¦ ¸Å°³º¯¼ö·Î ÀÔ·ÂÇØ¾ßÇÕ´Ï´Ù.
		SendPacket_TRADE_SD_ACCEPT(pActPC, pActPC->GetMoney(), byRcvDBPCItemCnt, arrRcvDBPCItem, pRcvPC, pRcvPC->GetMoney(), byActDBPCItemCnt, arrActDBPCItem);	// Send To DB

		// Å¬¶óÀÌ¾ðÆ®¿¡ ¼Û½Å
		SendPacket_TRADE_SC_ACCEPT(pActPC, pActPC->GetGUID(), 1); // ¿äÃ»ÀÚ¿¡°Ô ¼Û½Å
		SendPacket_TRADE_SC_ACCEPT(pRcvPC, pActPC->GetGUID(), 1); // ´ë»óÀÚ¿¡°Ô ¼Û½Å
	}
	else
	{
		SendPacket_TRADE_SC_ACCEPT(pActPC, pActPC->GetGUID(), 1, iError); // ¿äÃ»ÀÚ¿¡°Ô ¼Û½Å
		SendPacket_TRADE_SC_ACCEPT(pRcvPC, pActPC->GetGUID(), 1, iError); // ´ë»óÀÚ¿¡°Ô ¼Û½Å
	}

#ifdef __USE_LOGOUT_BLOCK
	// ·Î±×¾Æ¿ôºí·° ÇØÁ¦
	pActPC->UnsetLogoutBlock();
	pRcvPC->UnsetLogoutBlock();
#endif

	pActPC->SetDoing(DOING_PLAY); // ¿äÃ»ÀÚ ·ÎÁ÷»óÅÂÇØÁ¦
	pRcvPC->SetDoing(DOING_PLAY); // ´ë»óÀÚ ·ÎÁ÷»óÅÂÇØÁ¦
}


////////////////////////////////////////////////////////////////////////////////
// Create	: 2008.04.07 mijin
// Note		: Ä³½¬,ÃßÃµ»óÇ° ¹öÀüÃ¼Å©, ·Îµù½Ã¿¡¸¸ º¸³¿
////////////////////////////////////////////////////////////////////////////////
int CPCMain::Proc_CASHSHOP_CS_VERSION(CPC *pPC, int iMajorVer, int iMinorVer, int iHotVer)
{
	//if(!g_iOSPCashShopMode) return ErrNotOpenCashShop;
	//if(!GetCashShopInfoManager()->GetStatus()) return ErrNotOpenCashShop;
	//if(GetLocalizationManager()->GetFlag(LOCAL_DEFINE_CASHSHOP)) return ErrNotOpenCashShop;

	// ¹öÀüÃ¼Å©
	if(GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_MAJOR) != iMajorVer) return ErrCashShopMajorVer; 

	if(GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_MINOR) != iMinorVer) 
	{
		// Minor µ¥ÀÌÅ¸ ÃÊ±âÈ­
		SendPacket_CASHSHOP_SC_MINOR_INFO(pPC, 0);
	}

	if(GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_HOT) != iHotVer)
	{
		// ÃßÃµ»óÇ° µ¥ÀÌÅ¸ ÃÊ±âÈ­
		SendPacket_CASHSHOP_SC_HOT_INFO(pPC, 0);
	}
	
	// »óÅÂ¼¼ÆÃ
	//pPC->SetCounter(CASHSHOP_STATUS);
	
	SendPacket_CASHSHOP_SC_VERSION(pPC, LT_NO_ERROR, GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_MINOR), GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_HOT));
	

	return ErrNoError;
}


void CPCMain::SendPacket_CASHSHOP_SC_HOT_INFO(CPC *pPC, GLOBAL_STRING_ID iErrorMsg)
{

	//// Ãß°¡
	//CASHSHOP_SC_HOT_INFO,
	// GLOBAL_STRING_ID			iErrorMsg;
	// GU_ID					globalID;
	// UINT16					nHotInfo;
	// int						HotInfos[];
	if(iErrorMsg != LT_NO_ERROR)
	{
		CPacketComposer packet(CASHSHOP_SC_HOT_INFO);
		packet << iErrorMsg;
		SENDPACKET2(pPC, packet);
	}
	else
	{
		//ÇöÀç ÃßÃµ»óÇ°¸®½ºÆ®´Â 4°³·Î µÇ¾îÀÖÀ¸³ª MAX·Î 10·Î Àâ¾Æ³õÀ½
		CASHSHOP_HOT_INFO* pHotInfo[10] = {0,};
		UINT16 iCurrCount = 0;
		CCashShopInfoManager::mCashShopHotList::iterator pos = GetCashShopInfoManager()->m_mCashShopHotList.begin();

		while(pos != GetCashShopInfoManager()->m_mCashShopHotList.end())
		{
			pHotInfo[iCurrCount] = (*pos).second;
			iCurrCount++;

			++pos;
		}

		// ÆÐÅ¶ º¸³»±â
		CPacketComposer packet(CASHSHOP_SC_HOT_INFO);
		packet << (GLOBAL_STRING_ID)0;
		packet << pPC->GetGUID();
		packet << iCurrCount;
		for(int i = 0; i < iCurrCount ; ++i)
		{
			packet.PushBack(pHotInfo[i], sizeof(CASHSHOP_HOT_INFO));
			//packet << iShopID[i];
		}

		SENDPACKET2(pPC, packet);			
	}
}

void CPCMain::SendPacket_CASHSHOP_SC_VERSION(CPC *pPC, GLOBAL_STRING_ID iErrorMsg, int iMinorVer /* = 0 */, int iHotVer /* = 0 */)
{
	CPacketComposer packet(CASHSHOP_SC_VERSION);
	packet << iErrorMsg;

	if(iErrorMsg == LT_NO_ERROR)
	{
		packet << pPC->GetGUID();
		packet << iMinorVer;
		packet << iHotVer;
	}

	SENDPACKET2(pPC, packet);
}

//ÃßÃµ»óÇ° ¿­±â
bool CPCMain::OpenHotCashShop()
{
	// ¿ÀÇÂ
	if(GetCashShopInfoManager()->GetHotStatus()== 0) // ¸®·Îµù ÁßÀÌ¸é
	{
		g_iHotCashShopMode = 0; // ¿ø·¡ºÎÅÍ 0 ÀÌ°Ú¸¸ È¤½Ã ¸ô¶ó¼­
		return false;
	}

	g_iHotCashShopMode = 1;

	//Áö¿¥Åø¿¡ ÀÇÇÑ ÃßÃµ»óÇ° º¯°æ»óÅÂ¸¦ ¸ðµç pcµé¿¡°Ô Àü¼Û
	CPacketComposer packet(CASHSHOP_SC_HOT_STATUS);
	packet << g_iHotCashShopMode;

	GetPCMgr()->BroadcastPacket(packet);

	return true;
}


// ÃßÃµ»óÇ° ´Ý±â
void CPCMain::CloseHotCashShop()
{
	// ºí·°Å·
	g_iHotCashShopMode = 0;

	//Áö¿¥Åø¿¡ ÀÇÇÑ ÃßÃµ»óÇ° º¯°æ»óÅÂ¸¦ ¸ðµç pcµé¿¡°Ô Àü¼Û
	CPacketComposer packet(CASHSHOP_SC_HOT_STATUS);
	packet << g_iHotCashShopMode;

	GetPCMgr()->BroadcastPacket(packet);
}



bool CPCMain::ReLoadHotCashShop( UINT32 uiSessionIDForTS, UINT32 uiSessionID, UINT16 worldID, UINT16 serverID, UINT8 optionFlags)
{
	// ºí·°Å·
	g_iHotCashShopMode = 0;

	//// Ä³½¬¼¥ ¸®·Îµù Áß...

	// °ÅÀÇ ´Ù¸¥ ¸í·É¾î¿¡ ÀÇÇØ¼­ ½º·¹µå°¡ ÀÌ¿ëÁßÀÎ »óÅÂ...  
	if(g_pThread_DynamicLoading)
	{
		TCHAR szError[1000];
		sprintf(szError, "[HOT CASH SHOP] (%d %d %d %d %d) g_pThread_DynamicLoading (true), g_iHotCashShopMode(%d), Status (%d) \n", uiSessionIDForTS, uiSessionID, worldID, serverID, optionFlags, g_iHotCashShopMode, GetCashShopInfoManager()->GetHotStatus());
		SC_ERROR(szError);

		assert(false && "Already the thread was created.");
		return false;
	}

	g_pThread_DynamicLoading = new CThread_DynamicLoading;
	if(!g_pThread_DynamicLoading)
	{
		TCHAR szError[1000];
		sprintf(szError, "CPCMain::ReLoadHotCashShop (%d %d %d %d %d) g_pThread_DynamicLoading (NULL), g_iHotCashShopMode(%d), Status (%d) \n", uiSessionIDForTS, uiSessionID, worldID, serverID, optionFlags, g_iHotCashShopMode, GetCashShopInfoManager()->GetHotStatus());
		SC_ERROR(szError);

		assert(false && "g_pThread_DynamicLoading == NULL");
		return false;
	}

	if(!g_pThread_DynamicLoading->Create())
	{
		Log_WriteToFile(CLogManager2::LOG_START,"CThread_DynamicLoading::Create(CASHSHOP) : %s",STRING_FAILED);
		assert(false && "g_pThread_DynamicLoading->Create() was failed.");
		return false;
	}
	else
		Log_WriteToFile(CLogManager2::LOG_START,"CThread_DynamicLoading::Create(%d,CASHSHOP) : %s",g_pThread_DynamicLoading->GetThreadID(),STRING_OK);

	CDynamicLoadingJobMsg* pMsg = g_pThread_DynamicLoading->GetJobMsg();
	pMsg->Init(3); // 1: Cashshop 2:..... 3: Hot Cashshop
	*pMsg << uiSessionIDForTS; 
	*pMsg << uiSessionID;
	*pMsg << worldID;
	*pMsg << serverID;
	*pMsg << optionFlags;

	// Ä³½¬¼¥µ¥ÀÌÅ¸ ´ë±â»óÅÂ
	GetCashShopInfoManager()->SetHotStatus(0);

	// ¸ðµç À¯Àú¸¦ DOING_CASHSHOP -> DOING_CASHSHOP_OUT
	//GetPCMgr()->GoOutCashShop();

	g_pThread_DynamicLoading->Run();
	
	return true;
}



int CPCMain::Proc_CASHSHOP_CS_PRICE(CPC *pPC, int iHotVer, int iPackageID, int iShopPrice, int iSalePrice, int iMaxOz, int iMaxMileage)
{
	if(!g_iOSPCashShopMode) return ErrNotOpenCashShop; 
	if(!GetCashShopInfoManager()->GetStatus()) return ErrNotOpenCashShop; //Ä³½¬¼¥ ¸®·ÎµùÁß¿¡ ¸øÇÏ°ÔÇÑ´Ù
	//if(!g_iHotCashShopMode) return ErrNotOpenHotCashShop; //ÃßÃµ»óÇ° ¸®·ÎµùÁß¿¡µµ ÇÒ¼öÀÖ°ÔÇÑ´Ù
	if(GetLocalizationManager()->GetFlag(LOCAL_DEFINE_CASHSHOP)) return ErrNotOpenCashShop;
	//if(!pPC->CheckDoing(DOING_CASHSHOP)) return ErrInvalidDoing; //ÇÊµå¿¡¼­ Ã¼Å©ÇÏ±â ¶§¹®
	//if(pPC->IsBlock()) return ErrInvalidBlocking; // CASHSHOP_CS_BUY ÀÏ¶§ Ã¼Å©
	//if(pPC->IsSetCounter(MASK(BATTLE))) return ErrIsBattle; //ÀüÅõÁßÀÏ¶§ ºÒ°¡
	
	if(pPC->IsDead()) return ErrCheckDead; // Á×¾ú´ÂÁö °Ë»ç
	if(!(pPC->CheckDoing(DOING_PLAY) || pPC->CheckDoing(DOING_CUTIN)) ) return ErrInvalidDoing; //ÄÆÀÎ»óÅÂ¿¡¼­µµ ÇÊµå±¸¸Å°¡ °¡´ÉÇÏ°Ô µÈ´Ù

	// Ä³½¬ µ¿±âÈ­
	Proc_CASHSHOP_SS_CASH_INFO(pPC);

	// ÃßÃµ»óÇ° ¹öÀü Ã¼Å©
	if(GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_HOT) != iHotVer) 
	{
		// ÃßÃµ»óÇ° µ¥ÀÌÅ¸ ÃÊ±âÈ­
		SendPacket_CASHSHOP_SC_HOT_INFO(pPC, 0);		
	}


	// ÆÐÅ°Áö Á¤º¸ Ã¼Å©
	CCashShopInfo *pPackageInfo = GetCashShopInfoManager()->GetPackageInfo(iPackageID);

	GLOBAL_STRING_ID iError = LT_NO_ERROR;

	if( pPackageInfo )
	{
		// mijin ¿¡·¯ÄÚµå¾øÀÌ º¸³»¸é Å¬¶óÀÌ¾ðÆ®¿¡¼­ °¡°ÝÃ¼Å©ÈÄ ´Ù¸£¸é °æ°íÃ¢ µð½ºÇÃ·¹ÀÌ
		//if(!pPackageInfo->CheckInfo(iShopPrice, iSalePrice, iMaxOz, iMaxMileage))
		//{
			//iError = 9001012; //°áÁ¦±Ý¾×ÀÌ °»½ÅµÇ¾ú½À´Ï´Ù ´Ù½Ã È®ÀÎÇÏ¼¼¿ä (9001012)
		//}
		SendPacket_CASHSHOP_SC_PRICE(pPC, iError, GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_HOT),
			iPackageID, pPackageInfo->m_iCashPrice, pPackageInfo->m_iSalePrice, pPackageInfo->m_iMaxOz, pPackageInfo->m_iMaxMileage);
	}
	else
	{
		SendPacket_CASHSHOP_SC_PRICE(pPC, DEFAULT_ERROR_ID, GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_HOT));
	}

	return iError;
}


void CPCMain::SendPacket_CASHSHOP_SC_PRICE(CPC *pPC, GLOBAL_STRING_ID iErrorMsg, int iHotVer, int iPackageID, int iShopPrice, int iSalePrice, int iMaxOz, int iMaxMileage)
{
	CPacketComposer packet(CASHSHOP_SC_PRICE);
	packet << iErrorMsg;
	packet << pPC->GetGUID();
	packet << iHotVer;

	if(pPC && iErrorMsg == LT_NO_ERROR)
	{		
		packet << iPackageID;
		packet << iShopPrice;
		packet << iSalePrice;
		packet << iMaxOz;
		packet << iMaxMileage;
	}

	if( pPC->CheckDoing(DOING_PLAY) || pPC->CheckDoing(DOING_CUTIN) )
		SENDPACKET2(pPC, packet);
	return;
}


//////////////////////////////////////////////////////////////////////////
// ÇÊµå³» Ä³½¬Á¤º¸ °»½Å
int CPCMain::Proc_CASHSHOP_SS_CASH_INFO(CPC *pPC)
{
	// »óÅÂÃ¼Å·
	if(!g_iOSPCashShopMode) return ErrNotOpenCashShop;
	if(GetLocalizationManager()->GetFlag(LOCAL_DEFINE_CASHSHOP)) return ErrNotOpenCashShop;
	if(pPC->IsBlock()) return ErrInvalidBlocking;

	// Ä³½¬Àâ µî·Ï
	CCashJobMsg *pMsg = GetCashJobManager()->AllocCashJobMsg();
	if(!pMsg) return ErrMemoryAllocation;

	unsigned int iSeqID = g_Connector2OSP.GetNextSequenceID(); //
	pMsg->Init(iSeqID,CASHSHOP_JOB_UPDATE_CASH, pPC->GetLoginID(), pPC->GetCharID());
	if(!GetCashJobManager()->AddCashJob(pMsg))
	{
		GetCashJobManager()->Free(pMsg);
		return ErrFatalError;
	}

	TCHAR szReservedFields[1024] = {0,};
	g_Connector2OSP.ReservedFields_Add(szReservedFields,"DID=",pPC->GetDID());					// OSP¿¡¼­ °ñ¶ó¾²ÀÌ°Ô µÊ.
	g_Connector2OSP.ReservedFields_Add(szReservedFields,":UIP=",pPC->GetPeerIPAddress());

	if(!g_Connector2OSP.CMD_G2O_GET_MONEY(pPC->GetLoginID(),iSeqID,szReservedFields))
	{
		CCashJobMsg tCashJob;
		GetCashJobManager()->PopCashJob(iSeqID, &tCashJob);

		TCHAR szError[1000]= {0,};
		sprintf(szError,"Proc_CASHSHOP_SS_CASH_INFO [CMD_G2O_GET_MONEY] [%d %d %s %d %d] \n", pPC->GetUserID(), pPC->GetCharID(), pPC->GetName(), pPC->GetDoing(), pPC->IsBlock());
		SC_ERROR(szError);


		return ErrFailSendOSP;
	}

	// ºí·°¼¼ÆÃ
	//pPC->SetBlock();
	return ErrNoError;
}

//////////////////////////////////////////////////////////////////////////
// Å¬¶óÀÌ¾ðÆ®¿¡ µû·Î ÆÐÅ¶À» º¸³»Áö ¾Ê°í
// Ä³½¬¿¡ °ü·ÃµÈ ½ºÅÈ¸¸ ¾÷µ¥ÀÌÆ®ÇÏµµ·Ï º¸³½´Ù
// ¿¡·¯°¡ ¾Æ´Ò¶§¸¸ ¾÷µ¥ÀÌÆ®ÇÑ´Ù
void CPCMain::Proc_CASHSHOP_JOB_UPDATE_CASH(CPC *pPC, int iError, int iOz, int iMileage, const TCHAR* /*pBuffer*/)
{
	// ºí·°ÇØÁ¦
	//pPC->UnsetBlock();

	if(!iError)
	{
		//mijin 200803423
		AddCash(pPC, iOz, iMileage);
	}
	return ;
}

// ÏòMGMT·þÎñÆ÷·¢ËÍÏûÏ¢»òÕßÏò±¾GS·¢ËÍÏûÏ¢£¬2008£­8£­18 £¬ÎÂÊ¤Ãû
void CPCMain::BroadCastMsgUseCash(char *pszData, UINT uDataLen)
{
	if (pszData == NULL)
	{
		return ;
	}
	if (uDataLen < sizeof(t_Cash_Direct_Buy_Doing))
	{
		return ;
	}

	t_Cash_Direct_Buy_Doing cdbd;
	cdbd = *((t_Cash_Direct_Buy_Doing *)pszData);
	pszData += sizeof(t_Cash_Direct_Buy_Doing);
	if (cdbd.uFollowingDataLen + sizeof(t_Cash_Direct_Buy_Doing) != uDataLen)
	{
		return ;
	}
	ITEMID itemID;
	itemID = *((ITEMID*)pszData);
	pszData += sizeof(ITEMID);

	BROADCAST_SCOPE iScope;
	iScope = *((BROADCAST_SCOPE*)pszData);
	pszData += sizeof(BROADCAST_SCOPE);
	if (iScope != SCOPE_WORLD && iScope != SCOPE_CHANNEL)
	{
		return ;
	}

	UINT8 uMsgLen = 0;
	uMsgLen = *((UINT8*)pszData);
	pszData += sizeof(uMsgLen);

	char szMsg[MAX_CHATMSG_LEN * 2];
	memset(szMsg, 0, sizeof(szMsg));
	if (uMsgLen > MAX_CHATMSG_LEN)
	{
		return ;
	}
	memcpy(szMsg, pszData, uMsgLen);
	pszData += uMsgLen;

	UINT8 nBugleType = 0;
	BUGLEINFO *pBugleInfo = GetBugleInfoList()->Find(itemID);
	if (pBugleInfo == NULL)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error Cannot GetBugleInfoList()->Find CashShop");
		SC_ERROR(szError);
		return ;
	}
	nBugleType = pBugleInfo->byType;
	if (nBugleType == 1)
	{
		UINT8 uNameLen = 0;
		uNameLen = *((UINT8*)pszData);
		pszData += sizeof(uNameLen);
		char szName[LEN_NAME * 2];
		memset(szName, 0, sizeof(szName));
		if (uNameLen > LEN_NAME * 2)
		{
			return;
		}
		memcpy(szName, pszData, uNameLen);
		pszData += uNameLen;
		
		GU_ID id ;
		id = *((GU_ID*)pszData);
		pszData += sizeof(id);

		//	·¢ËÍÏûÏ¢
		if (iScope == SCOPE_WORLD)
		{
			if(g_Connector2MS.IsConnected())
			{
				UINT8 uiFontColor		= 0;		// ±âº»¼³Á¤  CHAT_COLOR.LDT::ItemID
				UINT8 uiOptions			= 0;
				// MS ¼­¹ö¿¡ ¸Þ¼¼Áö Áß°è ¿äÃ»
				CPacketComposer packet(GM_CHAT_MSG_ROUTE_MONEY);
				packet << (BROADCAST_SCOPE) iScope;
				packet << uiFontColor << uiOptions;
				packet << itemID;
				packet << uMsgLen;
				packet.PushBack(szMsg,uMsgLen);
				packet << uNameLen;							// ¼Û½ÅÀÚ Á¤º¸
				packet.PushBack(szName,uNameLen);
				packet << g_WorldID;
				packet << (UINT16)(g_ServerID % 100);
				g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
			}
		}
		else
		{
			UINT8 uiFontColor		= 0;		// ±âº»¼³Á¤  CHAT_COLOR.LDT::ItemID
			UINT8 uiOptions			= 0;
			GLOBAL_STRING_ID uiGlobalStringID = 0;			// for error or notice string

			CPacketComposer packet(CHAT_SC_MSG_MONEY);
			packet << uiGlobalStringID;
			if(uMsgLen > 0)
			{
				packet << (BROADCAST_SCOPE) iScope;
				packet << uiFontColor << uiOptions;
				packet << itemID;
				packet << uMsgLen;										// ¸Þ¼¼Áö Á¤º¸
				packet.PushBack(szMsg,uMsgLen);
				packet << id;											// ¼Û½ÅÀÚ Á¤º¸
				packet << uNameLen;
				packet.PushBack(szName, uNameLen);
				packet << (UINT16)(g_ServerID % 100);
			}
			//  ·¢ËÍÊý¾Ý
			GetPCMgr()->BroadcastPacket(packet);
		}
	}
	else if (nBugleType == 2)
	{
		CHARACTER_INFO2 pcinfo;
		pcinfo = *((CHARACTER_INFO2*)pszData);
		pszData += sizeof(pcinfo);

		UINT16 iTotalSize = 0;
		iTotalSize = *((UINT16*)pszData);
		pszData += sizeof(iTotalSize);

		FIGURE_ITEM tFigureItemList[MAX_FIGURE_SIZE + MAX_EQUIP_SIZE + MAX_FASHION_SIZE + MAX_EFFECT_SIZE] ;
		memcpy(tFigureItemList, pszData, iTotalSize * sizeof(FIGURE_ITEM));
		pszData += iTotalSize * sizeof(FIGURE_ITEM);

		//	·¢ËÍÊý¾Ý
		if (iScope == SCOPE_WORLD)
		{
			if(!g_Connector2MS.IsConnected())
			{
				return ;
			}
			UINT8 uiFontColor		= 0;		// ±âº»¼³Á¤  CHAT_COLOR.LDT::ItemID
			UINT8 uiOptions			= 0;

			CPacketComposer packetchatpcinfo(GM_CHAT_MSG_PCINFO);
			if (uMsgLen > 0)
			{
				packetchatpcinfo << (BROADCAST_SCOPE) iScope;
				packetchatpcinfo << uiFontColor << uiOptions;
				packetchatpcinfo << itemID;
				packetchatpcinfo.PushBack(&pcinfo, sizeof(pcinfo));
				packetchatpcinfo << iTotalSize;
				packetchatpcinfo.PushBack(tFigureItemList, iTotalSize * sizeof(FIGURE_ITEM));
				packetchatpcinfo << uMsgLen;
				packetchatpcinfo.PushBack(szMsg,uMsgLen);
				packetchatpcinfo << (UINT16)(g_ServerID % 100);
			}
			g_Connector2MS.SendBufferEx(packetchatpcinfo.GetBuffer(),packetchatpcinfo.GetLength());
		}
		else
		{
			GLOBAL_STRING_ID uiGlobalStringID = 0;			// for error or notice string

			UINT8 uiFontColor		= 0;		// ±âº»¼³Á¤  CHAT_COLOR.LDT::ItemID
			UINT8 uiOptions			= 0;

			CPacketComposer packetchatpcinfo(CHAT_SC_MSG_PCINFO);
			packetchatpcinfo << (GLOBAL_STRING_ID)uiGlobalStringID;
			if (uMsgLen > 0)
			{
				packetchatpcinfo << (BROADCAST_SCOPE) iScope;
				packetchatpcinfo << uiFontColor << uiOptions;
				packetchatpcinfo << itemID;
				packetchatpcinfo.PushBack(&pcinfo, sizeof(pcinfo));
				packetchatpcinfo << iTotalSize;
				packetchatpcinfo.PushBack(tFigureItemList, iTotalSize * sizeof(FIGURE_ITEM));
				packetchatpcinfo << uMsgLen;
				packetchatpcinfo.PushBack(szMsg, uMsgLen);
				packetchatpcinfo << (UINT16)(g_ServerID % 100);
			}
			GetPCMgr()->BroadcastPacket(packetchatpcinfo);
		}
	}
	else
	{
		return ;
	}
}

int CPCMain::Proc_CASHSHOP_CS_EFFECT(CPC *pPC, int iCliSeqID, CASH_EFFECT *pCashEffect, TCHAR* pszOpt, int iOptLen)
{	
	if(!g_iOSPCashShopMode) return ErrNotOpenCashShop;
	if(GetLocalizationManager()->GetFlag(LOCAL_DEFINE_CASHSHOP)) return ErrNotOpenCashShop;
	if(!pPC->CheckDoing(DOING_CASHSHOP)) return ErrInvalidDoing;
	if(pPC->IsBlock()) return ErrInvalidBlocking;

	//	·¢ËÍ³É¹¦£¬ÄÇÃ´ÏÈÔÚGSÉÏ¿ÛÇ®
	int nCash	= pPC->GetCash();
	if (nCash < pCashEffect->nCashPoint)
	{
		return CASHSHOP_ERROR_FAIL;
	}

	nCash		= nCash - pCashEffect->nCashPoint;
	//·¢ËÍ¿Û·ÑµÄ°ü¸ø¿Í»§¶Ë
	AddCash(pPC, nCash, pPC->GetMile());

	CCashJobMsg *pMsg = GetCashJobManager()->AllocCashJobMsg();
	if(!pMsg) return ErrFatalError;

	unsigned int iSeqID = g_Connector2OSP.GetNextSequenceID();
	pMsg->Init(iSeqID,CASHSHOP_JOB_EFFECT,pPC->GetLoginID(),pPC->GetCharID());
	*pMsg << iCliSeqID;
	*pMsg << iOptLen;
	pMsg->PushBack(pCashEffect, sizeof(CASH_EFFECT));
	pMsg->PushBack(pszOpt, iOptLen);

    if(!GetCashJobManager()->AddCashJob(pMsg))
	{
		GetCashJobManager()->Free(pMsg);
		return ErrFatalError;
	}

	int iListCnt = 1;
	TCHAR szReservedFields[1024] = {0,};

	g_Connector2OSP.ReservedFields_Start(szReservedFields,g_WorldID,"-",pPC->GetName(),"-");
	g_Connector2OSP.ReservedFields_Add(szReservedFields,":UIP=",pPC->GetPeerIPAddress());
	g_Connector2OSP.ReservedFields_Add(szReservedFields,":DCnt=",iListCnt);

	_tcscat(szReservedFields,":IList=");

	g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields,10000);			_tcscat(szReservedFields,";");
	g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields,_T("Direct Buy"));	_tcscat(szReservedFields,";");
	g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields,1);

	if(g_iOSPMode == SITE_BUDDYBUDDY)
	{
		g_Connector2OSP.ReservedFields_Add(szReservedFields,":Sex=",pPC->GetRealGender());
		g_Connector2OSP.ReservedFields_Add(szReservedFields,":Birth=",pPC->GetSSN());
	}
	else if(g_iOSPMode == SITE_SANDA)
	{
		g_Connector2OSP.ReservedFields_Add(szReservedFields,":DID=",pPC->GetDID());
	}

	// 2007.10.29 dhpark ±¸¸Åµµ ¼±¹°ÇÏ±âÃ³·³ TCName Ãß°¡.
	// ¹öµð´Â ÀÚ±âÀÌ¸§, ³ª¸ÓÁö´Â - ¸¦ º¸³À´Ï´Ù. OSP´Ü°úÀÇ ¾à¼Ó(OSP ³»ºÎÁ¤º¸°ü¸®¶§¹®¿¡ ÀÌ·¸°Ô ÇØ´Þ¶ó°í ¿äÃ»¹ÞÀ½)
	if(g_iOSPMode == SITE_BUDDYBUDDY)
	{
		g_Connector2OSP.ReservedFields_Add(szReservedFields,":TCName=",pPC->GetName());				// receiver's CharName
	}
	else
	{
		g_Connector2OSP.ReservedFields_Add(szReservedFields,":TCName=", "-");
	}

	if(!g_Connector2OSP.CMD_G2O_USE_MONEY_v21(pPC->GetLoginID(),iSeqID,pCashEffect->nCashPoint,0,szReservedFields))
	{
		GetCashJobManager()->Free(pMsg);
		return CASHSHOP_ERROR_NOT_OPENED;
	}
Log_WriteToFile(CLogManager2::LOG_START,"ËûÏçS1¼àÊÓ--0001 \n");
	pPC->SetBlock();

	return ErrNoError;
}


void CPCMain::Proc_CASHSHOP_JOB_EFFECT(CPC *pPC, GLOBAL_STRING_ID iError, int iOz, int iMileage, const TCHAR *pBuffer)
{
	if(!pPC) return ;

	int iCliSeqID		= 0;
	int iOptLen			= 0;
	CASH_EFFECT tCashEffect = {0};
	TCHAR szOptMsg[MAX_CHATMSG_LEN] = {0};

	GETVALUE2(iCliSeqID);
	GETVALUE2(iOptLen);
	GETDATA2(&tCashEffect, sizeof(CASH_EFFECT));
	GETDATA2(szOptMsg, MAX_CHATMSG_LEN);

	pPC->UnsetBlock();
	pPC->SetCash(iOz, iMileage);

	if(iError == LT_NO_ERROR)
	{
		if(!CPCMain::Effect(NULL, pPC, tCashEffect.nCount, tCashEffect.nEffectID, 1, 1))
		{
			iError = (GLOBAL_STRING_ID) DEFAULT_ERROR_ID;
		}
	}

	if(iError)
	{
		///add by chenhao È·ÈÏÈçºÎÍËÇ®¡£
		///¼ÇÂ¼ÈÕÖ¾£¡
		char szError[512] = {0,};
		sprintf(szError, "Proc_CASHSHOP_JOB_EFFECT Error %d", iError);
		SC_ERROR(szError);
	}

	CPacketComposer packet(CASHSHOP_SC_EFFECT);
	packet << iCliSeqID;
	packet << iError;
	SENDPACKET2(pPC, packet);

	return ;
}

// {{{ add by zjp 2008-08-28
void CPCMain::Proc_CASHSHOP_CS_ASK_BUY(CPC* pPC,TCHAR* pszRcvCharName,TCHAR* pszMsg, int nPackageID, int iPackageID[])
{
	// ²»ÊÇºÃÓÑ·µ»Ø
	CFriendList&		frdLst	= pPC->GetFriendList();
	PFRIEND_INFO		pFriend	= frdLst.GetFrindInfo(pszRcvCharName);
	CPC*				pTarget = NULL;

	if (nPackageID <= 0)
		return;

	if (NULL == pFriend)
	{
		// 4000001,ÎÞ·¨ÕÒµ½¶Ô·½
		SendPacket_CASHSHOP_SC_ASK_BUY(pPC, 4000001, nPackageID, iPackageID, pszRcvCharName);
		return;
	}
	// Èç¹ûºÃÓÑÔÚ±»·þÎñÆ÷ÉÏ
	pTarget = GetPCMgr()->Find(pszRcvCharName);
	CLTAutoPtr<CPC> apPC2(pTarget);
	if(pTarget)
	{ 
		if(!pTarget->CheckDoing(DOING_PLAY | DOING_TRADE | DOING_RCVTRADE) )
		{
			// DEFAULT_ERROR_ID_TARGET=4000003	¶Ô·½µ±Ç°ÎÞ·¨Ö´ÐÐ´Ë²Ù×÷
			SendPacket_CASHSHOP_SC_ASK_BUY(pPC, DEFAULT_ERROR_ID_TARGET, nPackageID, iPackageID, pszRcvCharName);
			return;
		}
		// ·¢ËÍÇëÇó¸øÄ¿±êÍæ¼Ò
		SendPacket_CASHSHOP_SC_ASK_BUY_RECV(pTarget, pPC->GetName(), pszMsg, nPackageID, iPackageID);
		return;
	}

	// ·¢ËÍµ½mgmt
	CPacketComposer packet(GM_CASHSHOP_ASK_BUY);

	UINT8		nMsg = (UINT8)min(MAX_CHATMSG_LEN,_tcslen(pszMsg));
	packet		<< (UINT8)nPackageID;
	packet.PushBack(iPackageID, sizeof(iPackageID[0])*nPackageID);
	packet		<< nMsg;
	packet.PushBack(pszMsg,(USHORT)nMsg);
	packet.PushBack(pPC->GetName(), LEN_NAME+1);
	packet.PushBack(pszRcvCharName, LEN_NAME+1);

	g_Connector2MS.SendBufferEx(packet.GetBuffer(), packet.GetLength());
}
// }}} add by zjp 2008-08-28


//	2008-9-18 ¹ºÂò°Ù±¦Ïä£¬ÎÂÊ¤Ãû
void CPCMain::BuyGambleUsingCashFirst(CPC *pPC, char *pszData, UINT uDataLen)
{
	if (pPC == NULL)
	{
		return ;
	}
	if (uDataLen < sizeof(t_Cash_Direct_Buy_Doing))
	{
		return ;
	}

	t_Cash_Direct_Buy_Doing cdbd;
	cdbd = *((t_Cash_Direct_Buy_Doing *)pszData);
	pszData += sizeof(t_Cash_Direct_Buy_Doing);
	if (cdbd.uFollowingDataLen + sizeof(t_Cash_Direct_Buy_Doing) != uDataLen)
	{
		return ;
	}

	UINT64 uGambleVersion			= 0;
	UINT uIndex						= GAMBLE_MAX + 1;
	unsigned short usServerPoint	= 0;
	
	uGambleVersion = *((UINT64*)pszData);
	pszData += sizeof(uGambleVersion);

	uIndex = *((UINT*)pszData);
	pszData += sizeof(uIndex);

	usServerPoint = *((unsigned short*)pszData);
	pszData += sizeof(usServerPoint);

	pPC->GetGambleInfo().SetGambleVersion(uGambleVersion);
	pPC->GetGambleInfo().SetGambleIndex(uIndex);
	pPC->GetGambleInfo().SetBuyStep(2);		//	¹ºÂòÒÑ¾­¸¶·Ñ£¬µ«ÊÇÎ´Éú³ÉµÚÒ»¸öÎïÆ·

	//	Ôö¼ÓÍæ¼ÒµÄ¹ºÂòµÄ´ÎÊý
	pPC->GetGambleInfo().IncrementBuyCount(1);

	//	Íæ¼Ò¹ºÂò
	t_Gamble_Getted_Item_Personal	getteditemID;
	memset(&getteditemID, 0, sizeof(getteditemID));
	pPC->GetGambleInfo().GenerateItemID(getteditemID, pPC->GetGambleInfo().GetBuyCount(), usServerPoint == 1 ? 1 :0);

	//	ÉèÖÃÍæ¼ÒµÄ¹ºÂòµÄ×´Ì¬£¬
	pPC->GetGambleInfo().SetBuyStep(3);		//	¹ºÂòÒÑ¾­¸¶·Ñ²¢ÇÒÉú³ÉÁËµÚÒ»¸öÎïÆ·
	pPC->GetGambleInfo().SetItemID(getteditemID);	//	ÉèÖÃ½±ÀøÎïÆ·

	//	ÏòÍæ¼Ò·¢ËÍ°Ù±¦ÏäµÄ½±Æ·ËùµÃ
	t_Gamble_Getted_Item gettedItemForBuy;
	memset(&gettedItemForBuy, 0, sizeof(gettedItemForBuy));
	gettedItemForBuy.itemID		= getteditemID.itemID;
	gettedItemForBuy.usCount	= getteditemID.uCount;
	gettedItemForBuy.uSetID		= getteditemID.uSetID;

	CPacketComposer packet(GAMBLE_SC_BUY);
	packet << 0;
	packet << pPC->GetCharID();
	packet << uGambleVersion;
	packet.PushBack(&gettedItemForBuy, sizeof(gettedItemForBuy));
	packet << usServerPoint;
	UINT8 uCount = 8;
	packet << uCount;
	for (UINT8 uIndex = 0; uIndex < uCount; ++uIndex)
	{
		t_Gamble_Getted_Item_Personal itemTempID;		
		pPC->GetGambleInfo().GetSecondItemID(uIndex, itemTempID);

		t_Gamble_Getted_Item itemGettedTemp;
		itemGettedTemp.itemID	= itemTempID.itemID;
		itemGettedTemp.usCount	= itemTempID.uCount;
		itemGettedTemp.uSetID	= itemTempID.uSetID;
		packet.PushBack(&itemGettedTemp, sizeof(itemGettedTemp));
	}
	SENDPACKET2(pPC, packet);
	//	ÊÇ·ñÐèÒª¹ã²¥½Úµã½±Àø
	if (usServerPoint == 1)
	{

	}
}

//	2008-9-18 ¹ºÂò°Ù±¦Ïä£¬ÎÂÊ¤Ãû
void CPCMain::BuyGambleUsingCashSecond(CPC *pPC, char *pszData, UINT uDataLen)
{
	if (pPC == NULL)
	{
		return ;
	}
	if (uDataLen < sizeof(t_Cash_Direct_Buy_Doing))
	{
		return ;
	}

	t_Cash_Direct_Buy_Doing cdbd;
	cdbd = *((t_Cash_Direct_Buy_Doing *)pszData);
	pszData += sizeof(t_Cash_Direct_Buy_Doing);
	if (cdbd.uFollowingDataLen + sizeof(t_Cash_Direct_Buy_Doing) != uDataLen)
	{
		return ;
	}

	UINT64 uGambleVersion			= 0;
	UINT uIndex						= GAMBLE_MAX + 1;
	unsigned short usServerPoint	= 0;
	
	uGambleVersion = *((UINT64*)pszData);
	pszData += sizeof(uGambleVersion);

	uIndex = *((UINT*)pszData);
	pszData += sizeof(uIndex);

	usServerPoint = *((unsigned short*)pszData);
	pszData += sizeof(usServerPoint);

	pPC->GetGambleInfo().SetGambleVersion(uGambleVersion);
	pPC->GetGambleInfo().SetGambleIndex(uIndex);
	pPC->GetGambleInfo().SetBuyStep(4);		//	¹ºÂòÒÑ¾­¸¶·Ñ,µ«ÊÇÎ´Éú³ÉµÚ¶þ´ÎÎïÆ·

	//	Íæ¼ÒµÚ¶þ´Î¹ºÂò
	t_Gamble_Getted_Item_Personal	getteditemID;
	getteditemID = pPC->GetGambleInfo().GetItemSecond();
	//	²»ÓÃÔÙ´Îµ÷ÓÃÁË£¬ÒòÎªÒÑ¾­Éú³ÉÁËÎïÆ·
	//pPC->GetGambleInfo().GenerateItemID(getteditemID, pPC->GetGambleInfo().GetBuyCount(), usServerPoint == 1 ? 1 :0);

	//	ÉèÖÃÍæ¼ÒµÄ¹ºÂòµÄ×´Ì¬£¬
	pPC->GetGambleInfo().SetBuyStep(5);		//	¹ºÂòÒÑ¾­¸¶·Ñ²¢ÇÒÉú³ÉÁËµÚ¶þ¸öÎïÆ·
	pPC->GetGambleInfo().SetItemIDSecond(getteditemID);	//	ÉèÖÃ½±ÀøÎïÆ·

	//	·¢ËÍµÚ¶þ´ËµÄÎïÆ·
	UINT8 uAccept = 2;
	UINT8 uCount  = 8;
	GLOBAL_STRING_ID sID = 0;

	t_Gamble_Getted_Item acceptItem;
	acceptItem.itemID	= getteditemID.itemID;
	acceptItem.usCount	= getteditemID.uCount;
	acceptItem.uSetID	= getteditemID.uSetID;

	CPacketComposer packet(GAMBLE_SC_ACCEPT_ITEM);
	packet << sID;
	packet << uAccept;
	packet.PushBack(&acceptItem, sizeof(acceptItem));
	SENDPACKET2(pPC, packet);

	//	ÏòÍæ¼Ò·¢ËÍ°Ù±¦ÏäµÄ½±Æ·ËùµÃ
	//CPacketComposer packet(GAMBLE_SC_BUY);
	//packet << 0;
	//packet << pPC->GetCharID();
	//packet << uGambleVersion;
	//packet << getteditemID;
	//packet << usServerPoint;
	//SENDPACKET2(pPC, packet);

	////	½«Íæ¼ÒµÄÎïÆ·Ìí¼Óµ½²Ö¿â
	//CPCMain::CheckGambleResultAndGiveItemToPC(pPC);

	////	Ïòmgmt·¢ËÍ¸üÐÂµÀ¾ßµÄÍ¨Öª°ü
	//CPacketComposer packetToMgmt(GM_GAMBLE_STATUS_UPDATE);
	//packetToMgmt << g_WorldID;
	//packetToMgmt << g_ServerID;
	//packetToMgmt << uGambleVersion;
	//packetToMgmt << uIndex;
	//packetToMgmt << getteditemID;
	//if (g_Connector2MS.IsConnected())
	//{
	//	g_Connector2MS.SendBufferEx(packetToMgmt.GetBuffer(), packetToMgmt.GetLength());
	//}
	////	¹ºÂòÍê³É£¬¸øÍæ¼Ò°ü¹üÌí¼ÓÎïÆ·
	//pPC->GetGambleInfo().ResetBuyStep();

	//	ÊÇ·ñÐèÒª¹ã²¥½Úµã½±Àø
	if (usServerPoint == 1)
	{

	}
}
