// PCMain_Festival.cpp

#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"
#include "PCMain.h"

#include "TimerQueue.h"
#include "../LataleGameLogic/FestivalManager.h"
#include "../LataleGameLogic/GiftManager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

//////////////////////////////////////////////////////////////////////////
//
// LoginEvent Section
//
//

bool CPCMain::OnLoginEvent(CPC *pPC)
{
	if(!pPC->IsPC()) return false;

	// 오늘 첫접속인지를 체크
	// 기록된 날짜가 서버날짜보다 작은 경우. 
	
	if( pPC->GetFestivalHandler().m_iAppliedLoginEvent > 0)
	{
		// 이팩트 발동
		CLoginEventInfo *pInfo = GetFestivalMgr()->GetLoginEventInfo(pPC->GetClass(), pPC->GetGender());

		int iEffectID = pInfo->GetEffectID(pPC->GetLevel());
		const int iEffectLv = 1;

		if(iEffectID > 0)
		{
			CPC *pChar  = pPC;
			//CPCMain pcMain;
			CEffectInfo *pEffectInfo ;

			EFFECT_DATA tmpEffectData = {0,};

			pEffectInfo = GetEffectManager()->GetEffectInfo(iEffectID);

			// 1. Effect 등록 판단.
			if(!pEffectInfo) return false;

			tmpEffectData.iInstanceID	= 0;
			tmpEffectData.iEffectID		= pEffectInfo->m_EffectID;
			tmpEffectData.iEffectLv		= iEffectLv;
			tmpEffectData.iRemainTime	= (pEffectInfo->m_iApplyTime + pEffectInfo->m_iApplyTimeElv * iEffectLv);
			tmpEffectData.iCasterID		= pChar->GetGUID();

			if(!CheckEffect(pChar, pEffectInfo, tmpEffectData.iEffectLv)) return false;
			if(ApplyEffect(NULL, pChar, pEffectInfo, tmpEffectData,0,false))
			{
				if(pChar->IsPC() && pEffectInfo->m_bKeep )
				{
					SendPacket_EFFECT_SD_SET((CPC*)pChar,1, &tmpEffectData);
				}
			}
		}
	}

#ifdef _ADD_WEDDING
	//로그인시 일정 애정도 증가
	if(pPC->GetWedding()->GetLPMUpdateDay() > 0 && pPC->GetWedding()->GetStatus() != WEDDING_STATUS_NONE)
	{
		CPC* pPartPC = GetPCMgr()->FindByCharID(pPC->GetWedding()->GetPartCharID());
		CLTAutoPtr<CPC> apPartPC(pPartPC);

		if(pPartPC)
		{
			AddLovePointMax(pPC, GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOGIN_LP), true, true);
		}
		else
		{
			//MS에 패킷보낸다
			SendPacket_WEDDING_GM_PARTLOGIN(pPC->GetWedding()->GetID(), pPC, pPC->GetWedding()->GetPartCharID());
		}
	}
#endif
	return true;
}

bool CPCMain::SendSaveLastLoginTime(CPC *pPC)
{
	//// DB Sending
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return false ;

	//FESTIVAL tFestival = {0,};
	//tFestival.tmLastLoginTime = pPC->GetLoginTime();
	pMsg->Init(FESTIVAL_SD_LAST_LOGIN);
	*pMsg << pPC->GetCharID();
	//pMsg->PushBack(&tFestival, sizeof(FESTIVAL));

	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);

		/** Logging */
		return false;

	}

	return true;

}

//////////////////////////////////////////////////////////////////////////
//
//	Gift Box Section
//

GLOBAL_STRING_ID CPCMain::Proc_GIFT_CS_LIST(CPC *pPC)
{

	// 리스트 요청
	// 시스템상태 검사
	if(!pPC->CheckDoing(DOING_CUTIN) || pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GIFT_CS_LIST() -- PC %s(%d)  iDoing : %d, IsBlock() : %d \n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing(), pPC->IsBlock());
		SC_ERROR(szError);
		return DEFAULT_ERROR_ID;	
	}

	if(pPC->GetGiftReqCount() > 2 )
	{
		// 요청 시간 체크해서 실패 시킴
		// 2008.04.15 dhpark 클라이언트 시간과 불일치했던것을 일치시킴 30 -> 3
		if(pPC->GetGiftReqDBTime() + (3*1000) > GetCurrentTime() )
		{
			return DEFAULT_ERROR_ID;
		}
		pPC->SetGiftReqCount(3);
	}
	pPC->SetGiftReqDBTime(GetCurrentTime());
	pPC->SetGiftReqCount(pPC->GetGiftReqCount()+1);


	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return DEFAULT_ERROR_ID;

	pMsg->Init(GIFT_SD_LIST);
	pMsg->PushBack(pPC->GetLoginID(),MAX_LEN_ID);
	*pMsg << pPC->GetCharID();
	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);

		// 미결 
		// Packet Send
		/** Logging */
		return DEFAULT_ERROR_ID;
	}

	return 0;
}

// 자기 인벤으로 가져오기
int CPCMain::Proc_GIFT_CS_GET(CPC *pPC, __int64 iGiftNO)
{
	// 리스트 요청
	// 시스템상태 검사
	if(!pPC->CheckDoing(DOING_CUTIN) || pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GIFT_CS_GET() -- PC %s(%d)  iDoing : %d, IsBlock() : %d \n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing(), pPC->IsBlock());
		SC_ERROR(szError);
		return ErrFatalError;
	}
	
	// Gift 정보 얻기
	//--------------------------------------------------------------//
	int iGiftID = pPC->m_GiftBox.GetGiftID(iGiftNO); // 해당 Gift 정보가 내 박스안에 있는지 체크
	if(!iGiftID) return ErrInvalidGift;
	CGiftInfo *pGiftInfo = GetGiftInfoManager()->GetGiftInfo(iGiftID);
	if(!pGiftInfo) return ErrInvalidGiftInfo;

	int iItemGiftCnt = 0;
	bool bMoneyChange = false;
	ITEM	tGiftItem = {0,};
	DBPCItem DBItem = {0,};

	if(pGiftInfo->m_GiftItem.iItemID)
	{
		CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pGiftInfo->m_GiftItem.iItemID);
		if(!pItemInfo) return ErrInvalidItemInfo;
		
		// 옵션 붙이기
		tGiftItem = pGiftInfo->m_GiftItem;
		tGiftItem.iOptPoint = pItemInfo->GetOptPoint();
		MakeItemOption(tGiftItem.iItemID,tGiftItem.iRare, &tGiftItem, pItemInfo); 

		if(pPC->ReserveContainerSlotItem(1, &tGiftItem, &DBItem) > 0)
		{
			iItemGiftCnt = 1;
		}
		else
		{
			return ErrInventoryFull;
		}
	}

	// 돈변화.
	__int64 iResultGMoney = pPC->GetMoney();
	if(pGiftInfo->m_iGiftEly > 0)
	{
		iResultGMoney = pPC->GetMoney() + pGiftInfo->m_iGiftEly;
		if( iResultGMoney <= MAX_MONEY)
		{
			bMoneyChange = true;
		}
		else
		{
			return ErrMaxMoney;
		}
	}

	if( (iItemGiftCnt >0) || bMoneyChange )
	{
		//// DB Sending
		CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(!pMsg) return ErrPostDBJob;

		pMsg->Init(GIFT_SD_GET);
		*pMsg << pPC->GetCharID();
		pMsg->PushBack(pPC->GetName(), LEN_NAME);
		*pMsg << pPC->GetUserID();
		//-------------------------------- 거래 슬롯 관련 정보
		*pMsg << iGiftNO;
		*pMsg << iGiftID;
		*pMsg << iResultGMoney;
		*pMsg << iItemGiftCnt;
		pMsg->PushBack(&DBItem, sizeof(DBPCItem));

		if(!GetDBJobQueueEx()->AddDBJob(pMsg))
		{
			GetDBJobQueueEx()->Free(pMsg);
			return ErrPostDBJob;
		}
		pPC->SetBlock();
	}

	return ErrNoError;
}

// 디비에 의해서 받은 데이타 내 보관함에 재세팅.
void CPCMain::Proc_GIFT_DS_LIST(CPC *pPC, int iNumGift, USER_GIFT tUserGift[])
{
	pPC->m_GiftBox.SetList(iNumGift, tUserGift);
	
	// 클라이언트에 패킷 보내기
	CPacketComposer packet(GIFT_SC_LIST);
	packet << pPC->GetGUID();
	packet << (GLOBAL_STRING_ID)0;
	packet << iNumGift;
	for(int i = 0; i < iNumGift; ++i)
	{
		packet << tUserGift[i].iGiftNO;
		packet << tUserGift[i].iGiftID;
	}

	SENDPACKET2(pPC,packet);
	return ;
}

void CPCMain::Proc_GIFT_DS_GET(CPC *pPC, __int64 iGiftNO,  __int64 iGMoney, int iNum, DBPCItem *pDBItem)
{
	CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pDBItem->ItemData.iItemID);
	if(!pItemInfo)
	{
		/** 로그 */ 
	}

	// 박스 정리
	pPC->m_GiftBox.Remove(iGiftNO);

	// 돈가져오기
	pPC->SetMoney(iGMoney);

	
	// 클라이언트에 패킷 보내기
	CPacketComposer packet(GIFT_SC_GET);
	packet << pPC->GetGUID();
	packet << LT_NO_ERROR;
	packet << iGiftNO;
	packet << iGMoney;
	packet << (UINT8)iNum;

	if(iNum > 0)
	{
		CONTAINER_ITEM tContainerItem;
		int iCreateCount = pDBItem->ItemData.iStackCount;

		CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pDBItem->ItemData.iItemID);
		if(pItemInfo)
		{
			CItem *pItem = pPC->GetItem((CONTAINER_TYPE)pDBItem->ContainerInfo.ContainerType, (UINT8)pDBItem->ContainerInfo.SlotIndex);
			if(pItem)
			{
				// 갱신.
				if(pItem->GetItemNo() == pDBItem->ItemData.iItemNo)
				{	
					iCreateCount = iCreateCount - pItem->GetStackNow();
				}
			}

			if(pPC->SetItemInfo(pDBItem))
			{
				if(pItemInfo->m_bCash)
				{
					Logging_CashItem(pPC, &pDBItem->ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_GIFT, iCreateCount,0,0, NULL);
				}
				else
				{
					Logging_Item(pPC, &pDBItem->ItemData, COSPPacket4Log::LOGTYPE_ITEM::GIFT, iCreateCount);
					//LoggingCreateItem(pPC, pDBItem->ItemData, ITEM_CREATE_TYPE_GIFT ,iCreateCount);
				}
			}

			pPC->MakeContainerItem((CONTAINER_TYPE)pDBItem->ContainerInfo.ContainerType, pDBItem->ContainerInfo.SlotIndex,&tContainerItem);
			packet.PushBack(&tContainerItem,sizeof(CONTAINER_ITEM));

		}
	}

	SENDPACKET2(pPC,packet);
	return ;
}