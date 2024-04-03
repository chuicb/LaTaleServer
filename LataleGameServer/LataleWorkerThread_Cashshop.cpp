// LataleWorkerThread_Cashshop.cpp

#include "stdafx.h"

#include "LataleGameLogicThread.h"
#include "LT_Error.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"
#include "LTAutoPtr.h"

#include "CPacketComposer.h"
#include "../LataleGameLogic/CashJobMsg.h"
#include "../LataleGameLogic/CashJobManager.h"

#include "ConnectorGS2MS.h"
#include "../LataleGameLogic/Localize.h"
#include "../LataleGameLogic/GlobalSys.h"
#include "../LataleGameLogic/quickbuyinfolist.h"
#include "../LataleGameLogic/MailNotifyList.h"
#include "../LataleGameLogic/ServerNotice.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern CConnectorGS2MS g_Connector2MS;
extern CThread_DynamicLoading* g_pThread_DynamicLoading;

DEFINE_PACKET_PROC(CASHSHOP_SS_RELOAD)
{
	GLOBAL_STRING_ID uiErrorID = 0;
	UINT32				uiSessionIDForTS = 0;
	UINT32				uiSessionID = 0;	// ¼¼¼Ç¾ÆÀÌµð(ÅøÅ¬¶óÀÌ¾ðÆ®ÀÇ ¼¼¼Ç¾ÆÀÌµð)
	UINT16				worldID = 0;				// 0(all)
	UINT16				serverID = g_ServerID;			// 0(all)
	UINT8				optionFlags = 0;			// 0: Ä³½¬¼¥´Ý±â 1: Ä³½¬¼¥ ¹öÀü ¾÷µ¥ÀÌÆ® 2: Ä³½¬¼¥¿­±â 3: ÃßÃµ»óÇ° ´Ý±â 4: ÃßÃµ»óÇ° ¹öÀü ¾÷µ¥ÀÌÆ® 5: ÃßÃµ»óÇ° ¿­±â 

	GETVALUE(uiSessionIDForTS); 
	GETVALUE(uiSessionID);
	GETVALUE(worldID);
	GETVALUE(serverID);
	GETVALUE(optionFlags);
	GETVALUE(uiErrorID);

	// Log
	char szError[512] = {0,};
	sprintf(szError, "CASHSHOP_SS_RELOAD %d %d %d\n",uiErrorID, GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_MAJOR), GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_MINOR) );
	SC_ERROR(szError);

	if(!uiErrorID) 
	{
		if(optionFlags == 1) //1: Ä³½¬¼¥ ¹öÀü ¾÷µ¥ÀÌÆ®
			GetCashShopInfoManager()->SetStatus(1);
		else if(optionFlags == 4) //4: ÃßÃµ»óÇ° ¹öÀü ¾÷µ¥ÀÌÆ®
			GetCashShopInfoManager()->SetHotStatus(1);
	}

	CPCMain::SendPacket_TOOL_GM_CASHSHOP(uiSessionIDForTS, uiSessionID, worldID, serverID, optionFlags,uiErrorID);
	SAFE_DELETE(g_pThread_DynamicLoading);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(CASHSHOP_CS_COUPON,pPC)
{
	UINT8 len = 0;
	DECLARE_VAR(TCHAR,szCouponCode,LEN_COUPON_CODE);
	GETVALUE(len);
	len = BETWEEN(0,len,LEN_COUPON_CODE);
	if(len > 0)
		GETDATA(szCouponCode,len);

	int iError = CPCMain::Proc_CASHSHOP_CS_COUPON(pPC,szCouponCode,len);
	if(pPC->IsBlock()){
	Log_WriteToFile(CLogManager2::LOG_START,"ËûÏçS1¼àÊÓ IsBlock--0008 True \n ");
	}
	if(iError)
	{
		GLOBAL_STRING_ID iErrorMsg = DEFAULT_ERROR_ID;
		char szError[512] = {0,};
		sprintf(szError, "CASHSHOP_CS_COUPON %d [%d,%d,%s] %d %d %d %d %d\n", iError, pPC->GetUserID(), pPC->GetCharID(), pPC->GetName(), pPC->GetDoing(), pPC->IsBlock(), pPC->GetStageID(), pPC->GetMapGroupID(), pPC->IsSetCounter(MASK(BATTLE)));
		SC_ERROR(szError);

		CPacketComposer packet(CASHSHOP_SC_COUPON);
		packet << iErrorMsg;
		SENDPACKET2(pPC, packet);
	}
}
DEFINE_PACKET_END()

// µðºñ¿¡¼­ ·Îµù.(Ä³¸¯ÅÍ Á¤º¸ ·Îµù¶§ ÀÌ¿ë)
DEFINE_PACKET_PROC(WORLD_DS_ENTER_CASH_ITEM)
{
	USERID		iUserID = 0;
	int		iNumOfDBPCItem = 0;
	DBPCItem	tPCItem = {0,};
	CHAR	CharName[LEN_NAME+1] ={0,};

	GETVALUE(iUserID);
	GETDATA(CharName, LEN_NAME);
	GETVALUE(iNumOfDBPCItem);

	if(iNumOfDBPCItem > 0)
	{
		CPC *pPC = GetPCMgr()->Find(CharName);
		CLTAutoPtr<CPC> apPC(pPC);
		if(pPC)
		{
			for(int i= 0; i< iNumOfDBPCItem; ++i)
			{
				GETDATA(&tPCItem, sizeof(DBPCItem));
				pPC->SetItemInfo(&tPCItem);
			}
		}
	}
}
DEFINE_PACKET_END()

// Ä³½¬¼¥¿¡ ÁøÀÔ
DEFINE_PACKET_PROC2(CASHSHOP_CS_IN,pPC)
{
	int		iMajorVer		= 0;	
	int		iMinorVer		= 0;	

	GETVALUE(iMajorVer		);				
	GETVALUE(iMinorVer		);				

#ifdef __USE_FIELD_CASH
	int		iHotVer		= 0;
	GETVALUE(iHotVer		);
#endif

	CLTAutoPtr <CPC> apPC(pPC);
	if(!pPC) return;

#ifndef __USE_FIELD_CASH
	int iError = CPCMain::Proc_CASHSHOP_CS_IN(pPC, iMajorVer, iMinorVer);
#else
	int iError = CPCMain::Proc_CASHSHOP_CS_IN(pPC, iMajorVer, iMinorVer, iHotVer);
#endif
if(pPC->IsBlock()){
	Log_WriteToFile(CLogManager2::LOG_START,"ËûÏçS1¼àÊÓ IsBlock--0009 True \n ");
	}
	if(iError)
	{
		TCHAR szError[512] = {0,};
		sprintf(szError, "CASHSHOP_CS_IN %d [%d,%d,%s] %d %d %d %d %d %d %d\n", iError, pPC->GetUserID(), pPC->GetCharID(), pPC->GetName(), pPC->GetDoing(), pPC->IsBlock(), pPC->GetStageID(), pPC->GetMapGroupID(), pPC->IsSetCounter(MASK(BATTLE)), iMajorVer, iMinorVer);
		SC_ERROR(szError);
		GLOBAL_STRING_ID iErrMsg = DEFAULT_ERROR_ID;

		if(iError == ErrNotOpenCashShop)
			iErrMsg = CASHSHOP_ERROR_NOT_OPENED;
		else if(iError == ErrIsBattle) 
			iErrMsg = DEFAULT_ERROR_FAIL_BY_BATTLE;
		else if (iError == ErrCashShopMajorVer)
			iErrMsg = 9009004;

		CPCMain::SendPacket_CASHSHOP_SC_IN(pPC, iErrMsg);
	}
}
DEFINE_PACKET_END()

// Ä³½¬¼¥ ³ª¿À±â

DEFINE_PACKET_PROC2(CASHSHOP_CS_OUT,pPC)
{
	CLTAutoPtr <CPC> apPC(pPC);
	if(!pPC) return;

	int		iTryCount		= 0;	
	ITEMID	TryItems[40]	= {0};	

	GETVALUE(iTryCount);				
	GETDATA(TryItems, sizeof(ITEMID)*iTryCount);	
	pPC->SetTryRecords(iTryCount, TryItems);

	int iError = CPCMain::Proc_CASHSHOP_CS_OUT(pPC);
if(pPC->IsBlock()){
	Log_WriteToFile(CLogManager2::LOG_START,"ËûÏçS1¼àÊÓ IsBlock--0010 True \n ");
	}
	if(iError)
	{
		char szError[512] = {0,};
		sprintf(szError, "CASHSHOP_CS_OUT %d [%d,%d,%s %d %d] %d %d \n",iError,  pPC->GetUserID(), pPC->GetCharID(), pPC->GetName(), pPC->GetDoing(), pPC->IsBlock(), pPC->GetStageID(), pPC->GetMapGroupID());
		SC_ERROR(szError);

		GLOBAL_STRING_ID iErrMsg = DEFAULT_ERROR_ID;
		if(iError == ErrNotOpenCashShop) iErrMsg = CASHSHOP_ERROR_NOT_OPENED;

		CPCMain::SendPacket_CASHSHOP_SC_OUT(pPC, iErrMsg);
	}

}
DEFINE_PACKET_END()

// Ä³½¬¼¥ Á¤º¸ ¿äÃ»½ÃÀÌ¿ë
DEFINE_PACKET_PROC2(CASHSHOP_CS_INFO,pPC)
{
	CLTAutoPtr <CPC> apPC(pPC);
	if(!pPC) return;

	int iError = CPCMain::Proc_CASHSHOP_CS_INFO(pPC);
	if(pPC->IsBlock()){
	Log_WriteToFile(CLogManager2::LOG_START,"ËûÏçS1¼àÊÓ IsBlock--0011 True \n ");
	}
	if(iError)
	{
		char szError[512] = {0,};
		sprintf(szError, "CASHSHOP_CS_INFO %d [%d,%d,%s] %d %d\n", iError, pPC->GetUserID(), pPC->GetCharID(), pPC->GetName(), pPC->GetDoing(), pPC->IsBlock());
		SC_ERROR(szError);

		GLOBAL_STRING_ID iErrMsg = DEFAULT_ERROR_ID;
		if(iError == ErrNotOpenCashShop) iErrMsg = CASHSHOP_ERROR_NOT_OPENED;

		CPCMain::SendPacket_CASHSHOP_SC_INFO(pPC, iErrMsg);
	}
	
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(CASHSHOP_CS_CASH,pPC)
{
	CLTAutoPtr <CPC> apPC(pPC);
	if(!pPC) return;

	Log_WriteToFile(CLogManager2::LOG_START,"ËûÏçS1¼àÊÓ DEFINE_PACKET_PROC2(CASHSHOP_CS_CASH,pPC)--0001 \n ");
	if(pPC->IsBlock()){
	Log_WriteToFile(CLogManager2::LOG_START,"ËûÏçS1¼àÊÓ IsBlock--0001 True \n ");
	}
	int iError = CPCMain::Proc_CASHSHOP_CS_CASH(pPC);
	if(iError)
	{
		char szError[512] = {0,};
		sprintf(szError, "CASHSHOP_CS_CASH %d [%d,%d,%s] %d %d\n", iError, pPC->GetUserID(), pPC->GetCharID(), pPC->GetName(), pPC->GetDoing(), pPC->IsBlock());
		SC_ERROR(szError);

		GLOBAL_STRING_ID iErrMsg = DEFAULT_ERROR_ID;
		if(iError == ErrNotOpenCashShop) iErrMsg = CASHSHOP_ERROR_NOT_OPENED;

		CPCMain::SendPacket_CASHSHOP_SC_CASH(pPC, iErrMsg);
	}

}
DEFINE_PACKET_END()


// Ä³½¬¼¥¿¡¼­ »ç±â
DEFINE_PACKET_PROC2(CASHSHOP_CS_BUY,pPC)
{
	int		iPackageID		= 0;	//CASH_SHOP.LDT::ItemID
	int		iShopPrice		= 0;	//CASH_SHOP.LDT::_CashPrice
	int		iSalePrice		= 0;	//CASH_SHOP.LDT::_SaleRate
	int		iMaxOz			= 0;	//CASH_SHOP.LDT::_MaxOz
	int		iMaxMileage		= 0;	//CASH_SHOP.LDT::_MaxMileage
	int		iBuyOz			= 0;	// Çö±ÝÅõÀÚ°¡.
	int		iBuyMileage		= 0;	// ¸¶ÀÏ¸®Áö ÅõÀÚ°¡.

	GETVALUE(iPackageID		);				
	GETVALUE(iShopPrice		);				
	GETVALUE(iSalePrice		);				
	GETVALUE(iMaxOz			);					
	GETVALUE(iMaxMileage	);			
	GETVALUE(iBuyOz			);				
	GETVALUE(iBuyMileage	);			

	CLTAutoPtr <CPC> apPC(pPC);
	if(!pPC) return;

	CCashShopInfo *pPackageInfo = GetCashShopInfoManager()->GetPackageInfo(iPackageID);

	int iError = LT_NO_ERROR;
	if(pPackageInfo )
	{
		//	1. iPackageID °¡ ÀÖ´ÂÁö°ËÁõ
		//  2. Client Á¤º¸°¡ ¼­¹ö¿¡ ÀÖ´Â µ¥ÀÌÅ¸ Á¤º¸¿Í ÀÏÄ¡ÇÏ´ÂÁö °ËÁõ
		if(pPackageInfo->CheckInfo(iShopPrice, iSalePrice, iMaxOz, iMaxMileage))
		{
#ifdef __USE_FIELD_CASH
			if(!pPC->CheckDoing(DOING_CASHSHOP))
				iError = CPCMain::Proc_CASHSHOP_CS_BUY(pPC, pPackageInfo, iBuyOz, iBuyMileage, 1);
			else
				iError = CPCMain::Proc_CASHSHOP_CS_BUY(pPC, pPackageInfo, iBuyOz, iBuyMileage);
#else
			iError = CPCMain::Proc_CASHSHOP_CS_BUY(pPC, pPackageInfo,iBuyOz,iBuyMileage);
#endif
		}
		else
			iError = ErrDiffCashPackageInfo;
	}
	else
		iError = ErrInvalidPackageInfo;
if(pPC->IsBlock()){
	Log_WriteToFile(CLogManager2::LOG_START,"ËûÏçS1¼àÊÓ IsBlock--0002 True \n ");
	}
	if(iError)
	{
		char szError[1000] = {0,};
		sprintf(szError, "CASHSHOP_CS_BUY %d [%d,%d,%s %d %d] [%d,%d,%d,%d,%d,%d,%d]\n", iError, pPC->GetUserID(), pPC->GetCharID(), pPC->GetName(), pPC->GetDoing(), pPC->IsBlock(),
			iPackageID,iShopPrice, iSalePrice, iMaxOz	,iMaxMileage, iBuyOz, iBuyMileage	);
		SC_ERROR(szError);

		// ¿¡·¯ÆÐÅ¶
		GLOBAL_STRING_ID iErrorMsg = LT_NO_ERROR;
		if(iError == ErrInventoryFull) iErrorMsg = 9001003;
		else if(iError == ErrDiffCashPackageInfo)
#ifdef __USE_FIELD_CASH
		{
			if(pPC->CheckDoing(DOING_CASHSHOP))
				iErrorMsg = 9000003;
			else
				iErrorMsg = 9001014;
		}
#else
			iErrorMsg = 9000003;
#endif
		else if(iError == ErrNotOpenCashShop)
			iErrorMsg = CASHSHOP_ERROR_NOT_OPENED;
		else
			iErrorMsg = DEFAULT_ERROR_ID;

		CPCMain::SendPacket_CASHSHOP_SC_BUY(pPC, iErrorMsg);
	}
}
DEFINE_PACKET_END()

// Ä³½¬¼¥¿¡¼­ »ç±â
DEFINE_PACKET_PROC2(CASHSHOP_CS_BUY_PRESENT,pPC)
{
	TCHAR	szTargetCharName[LEN_NAME +1] = {0,};
	int		iPackageID			= 0;	//CASH_SHOP.LDT::ItemID
	int		iShopPrice			= 0;	//CASH_SHOP.LDT::_CashPrice
	int		iSalePrice			= 0;	//CASH_SHOP.LDT::_SaleRate
	int		iMaxOz				= 0;	//CASH_SHOP.LDT::_MaxOz
	int		iMaxMileage			= 0;	//CASH_SHOP.LDT::_MaxMileage
		int		iBuyOz				= 0;	// Çö±ÝÅõÀÚ°¡.
		int		iBuyMileage			= 0;	// ¸¶ÀÏ¸®Áö ÅõÀÚ°¡.
	TCHAR	szComment[MAX_MAIl_BODY_LEN + 1]= {0,};

	GETDATA(szTargetCharName,LEN_NAME	);
	GETVALUE(iPackageID					);	
	GETVALUE(iShopPrice					);	
	GETVALUE(iSalePrice					);	
	GETVALUE(iMaxOz						);	
	GETVALUE(iMaxMileage				);	
	GETVALUE(iBuyOz						);	
	GETVALUE(iBuyMileage				);	
	GETDATA(szComment,MAX_MAIl_BODY_LEN	); 

	CLTAutoPtr <CPC> apPC(pPC);
	if(!pPC) return;

	CCashShopInfo *pPackageInfo = GetCashShopInfoManager()->GetPackageInfo(iPackageID);

	int iError = LT_NO_ERROR;
	if(pPackageInfo )
	{
		if(pPackageInfo->CheckInfo(iShopPrice, iSalePrice, iMaxOz, iMaxMileage))
		{
			iError = CPCMain::Proc_CASHSHOP_CS_BUY_PRESENT(pPC, pPackageInfo,iBuyOz,iBuyMileage, szTargetCharName, szComment);
		}
		else
			iError = ErrDiffCashPackageInfo;
	}
	else
		iError = ErrInvalidPackageInfo;
if(pPC->IsBlock()){
	Log_WriteToFile(CLogManager2::LOG_START,"ËûÏçS1¼àÊÓ IsBlock--0003 True \n ");
	}
	if(iError)
	{
		{
			char szError[2000] = {0,};
			sprintf(szError, "CASHSHOP_CS_BUY_FOR_PRESENT %d [%d,%d,%s %d %d] [%s %d,%d,%d,%d,%d,%d,%d %s]\n", iError, pPC->GetUserID(), pPC->GetCharID(), pPC->GetName(), pPC->GetDoing(), pPC->IsBlock(),
				szTargetCharName,iPackageID,iShopPrice, iSalePrice, iMaxOz	,iMaxMileage, iBuyOz, iBuyMileage,szComment);
			SC_ERROR(szError);
		}

		GLOBAL_STRING_ID iErrorMsg = LT_NO_ERROR;
		if(iError == ErrInventoryFull) iErrorMsg = 9001003;
		else if(iError == ErrDiffCashPackageInfo)
			iErrorMsg = 9000003;
		else if(iError == ErrNotAvailablePresentToMyself)
			iErrorMsg = 9004004;
		else if(iError == ErrNotOpenCashShop)
			iErrorMsg = CASHSHOP_ERROR_NOT_OPENED;
		else
			iErrorMsg = DEFAULT_ERROR_ID;

		CPCMain::SendPacket_CASHSHOP_SC_BUY_PRESENT(pPC, iErrorMsg);
	}

}
DEFINE_PACKET_END()


// Ä³½¬¼¥¿¡ µÇÆÈ±â
DEFINE_PACKET_PROC2(CASHSHOP_CS_SELL,pPC)
{
	CONTAINER_ITEM tContainerItem = {CONTAINER_TYPE_INVALID,0,0};

	GETDATA(&tContainerItem, sizeof(CONTAINER_ITEM));

	CLTAutoPtr <CPC> apPC(pPC);
	if(!pPC) return;

	int iError = CPCMain::Proc_CASHSHOP_CS_SELL(pPC, &tContainerItem);
if(pPC->IsBlock()){
	Log_WriteToFile(CLogManager2::LOG_START,"ËûÏçS1¼àÊÓ IsBlock--0004 True \n ");
	}
	if(iError)
	{
		{
			char szError[1000] = {0,};
			sprintf(szError, "CASHSHOP_CS_SELL %d [%d,%d,%s %d %d] [%d,%d,%d,%d,%d,%I64d,%d]\n", 
				iError, pPC->GetUserID(), pPC->GetCharID(), pPC->GetName(), pPC->GetDoing(), pPC->IsBlock(),
				tContainerItem.SlotInfo.ContainerType,tContainerItem.SlotInfo.SlotIndex,
				tContainerItem.Item.iItemID,	tContainerItem.Item.iStackCount,
				tContainerItem.Item.iRare,		tContainerItem.Item.iItemNo,			tContainerItem.Item.iBackPrice	);
			SC_ERROR(szError);
		}

		GLOBAL_STRING_ID iErrorMsg = DEFAULT_ERROR_ID;
		if(iError == ErrNotOpenCashShop)
			iErrorMsg = CASHSHOP_ERROR_NOT_OPENED;


		CPCMain::SendPacket_CASHSHOP_SC_SELL(pPC, iErrorMsg);
	}

}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(CASHSHOP_DS_BUY)
{
	CHARID		iCharID		= 0;
	int			iPackageID	= 0;
	int			iOz			= 0;
	int			iMileage	= 0;
	int			iTotalItem	= 0; 
	CASHITEM	CashItem[MAX_CASHSHOP_TRADE_ITEM] ;
	UINT8		uiResult	= 0;

	GETVALUE(uiResult	);
	GETVALUE(iCharID	);
	GETVALUE(iPackageID	);
	GETVALUE(iOz		);
	GETVALUE(iMileage	);
	GETVALUE(iTotalItem	);
	GETDATA(CashItem, sizeof(CASHITEM)*iTotalItem);

	CPC *pPC = GetPCMgr()->FindByCharID(iCharID);
	CLTAutoPtr <CPC> apPC(pPC);

	if(pPC)
	{
		pPC->UnsetBlock();
		if(!uiResult)
			CPCMain::SendPacket_CASHSHOP_SC_BUY(pPC, CASHSHOP_ERROR_FAIL);
		else
			CPCMain::Proc_CASHSHOP_DS_BUY(pPC, iPackageID, iOz, iMileage, iTotalItem, CashItem);
	}

}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CASHSHOP_DS_CHECK_PRESENT)
{
	UINT8		uiResult					= 0;
	CHARID		iCharID						= 0;
	int			iPackageID					= 0;
	int			iBuyOz						= 0;
	int			iBuyMileage					= 0;
	GLOBAL_STRING_ID iErrorMsg				= LT_NO_ERROR;
	DECLARE_VAR(TCHAR,szTargetAccountID,MAX_LEN_ID);
	DECLARE_VAR(TCHAR,szTargetCharName,LEN_NAME);
	//--
	int			iTotalItem				= 0;
	PRESENT_CASHITEM	CashItem[MAX_CASHSHOP_TRADE_ITEM] ;
	//--
	DECLARE_VAR(TCHAR,szComment,MAX_MAIl_BODY_LEN);

	GETVALUE(uiResult);
	GETVALUE(iCharID);
	GETDATA(szTargetAccountID, MAX_LEN_ID);
	GETDATA(szTargetCharName, LEN_NAME);
	GETVALUE(iPackageID);
	GETVALUE(iBuyOz);
	GETVALUE(iBuyMileage);
	//--
	GETVALUE(iTotalItem);
	GETDATA(CashItem, sizeof(PRESENT_CASHITEM)*iTotalItem);
	//--
	GETDATA(szComment, sizeof(TCHAR)*MAILBOX_MAX_SUBJECT_LEN);

	CPC *pPC = GetPCMgr()->FindByCharID(iCharID);
	CLTAutoPtr <CPC> apPC(pPC);

	if(!pPC) return ;
	if(uiResult)
	{
		// ºí·°À» ÇØÁ¦ÇØ¼­´Â ¾ÈµÊ.
		CCashShopInfo *pPackageInfo = GetCashShopInfoManager()->GetPackageInfo(iPackageID);
		if(pPackageInfo)
			iErrorMsg = CPCMain::Proc_CASHSHOP_DS_CHECK_PRESENT(pPC, pPackageInfo, iBuyOz,iBuyMileage, szTargetAccountID, szTargetCharName,iTotalItem, CashItem, szComment );
		else
			iErrorMsg = 9000003;
	}
	else
		iErrorMsg = 9004002;


	if(iErrorMsg != LT_NO_ERROR)
	{
		pPC->UnsetBlock();
		CPCMain::SendPacket_CASHSHOP_SC_BUY_PRESENT(pPC, iErrorMsg); // ¼±¹°º¸³»±â ½ÇÆÐ
	}
	return;

}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CASHSHOP_DS_BUY_PRESENT)
{
	UINT8		uiResult					= 0;
	CHARID		iCharID						= 0;
	TCHAR		szCharName[LEN_NAME+1]		= {0,};
	USERID		iTargetUserID				= 0;
	CHARID		iTargetCharID				= 0;
	TCHAR		szTargetCharName[LEN_NAME+1]= {0,};
	int			iPackageID					= 0;
	int			iOz							= 0;
	int			iMileage					= 0;
	int			iTotalItem					= 0; 
	PRESENT_CASHITEM		tCashItem[MAX_CASHSHOP_TRADE_ITEM] ;
	TCHAR		szComment[MAX_MAIl_BODY_LEN+1] = {0,};
	TIMESTAMP_STRUCT	SendTime = {0,};

	// ¼Û½ÅÀÚ
	GETVALUE(uiResult);
	GETVALUE(iCharID);
	GETDATA(szCharName, LEN_NAME);

    // ¼ö½ÅÀÚ
	GETVALUE(iTargetUserID);
	GETVALUE(iTargetCharID);
	GETDATA(szTargetCharName, LEN_NAME);

	// ¾ÆÀÌÅÛ
	GETVALUE(iPackageID);
	GETVALUE(iOz);
	GETVALUE(iMileage);
	GETVALUE(iTotalItem);
	GETDATA(tCashItem, sizeof(PRESENT_CASHITEM)*iTotalItem);
	GETDATA(szComment, sizeof(TCHAR)*MAILBOX_MAX_SUBJECT_LEN);
	GETDATA(&SendTime, sizeof(TIMESTAMP_STRUCT));

	CPC *pPC = GetPCMgr()->FindByCharID(iCharID);
	CLTAutoPtr <CPC> apPC(pPC);

	if(pPC)
	{
		pPC->UnsetBlock();	

		if(!uiResult)
			CPCMain::SendPacket_CASHSHOP_SC_BUY_PRESENT(pPC, CASHSHOP_ERROR_FAIL);
		else
		{
			// ¼ö½ÅÀÚ¿¡°Ô ¸ÞÀÏ¾Ë¶÷
			for(int i =0 ; i < iTotalItem; ++i)
			{
				MAIL_HEADER_ATTACHMENT_SS tMail;
				ZeroMemory(&tMail, sizeof(MAIL_HEADER_ATTACHMENT_SS));
				
				tMail.uiMailID = tCashItem[i].iMailID;
				_tcsncpy(tMail.szSender, szCharName, LEN_NAME);
				tMail.tmSendTime = SendTime;

				tMail.uiItemID			= tCashItem[i].DBItem.ItemData.iItemID;				// Ã·ºÎµÈ Item Type (tbluItem2::TypeID)
				tMail.uiItemNo			= tCashItem[i].DBItem.ItemData.iItemNo;				// Ã·ºÎµÈ Item NO (tbluItem2::ItemNo)
				tMail.uiItemCount		= tCashItem[i].DBItem.ItemData.iStackCount;			// Ã·ºÎµÈ Item °¹¼ö (tbluItem2::cnt)
				tMail.uiContainerType	= (UINT8)tCashItem[i].DBItem.ContainerInfo.ContainerType;		// Ã·ºÎµÈ ItemÀÇ ÀÎº¥Åä¸® Å¸ÀÔ
				tMail.uiContainerSlot	= (UINT8)tCashItem[i].DBItem.ContainerInfo.SlotIndex;		// Ã·ºÎµÈ ItemÀÇ ÀÎº¥Åä¸®³»ÀÇ À§Ä¡

				_tcsncpy(tMail.szSubject, tCashItem[i].szSubject, MAILBOX_MAX_SUBJECT_LEN);

				CONTAINER_ITEM containerItem;
				containerItem.SlotInfo.ContainerType = (CONTAINER_TYPE)tCashItem[i].DBItem.ContainerInfo.ContainerType;
				containerItem.SlotInfo.SlotIndex = (UINT8)tCashItem[i].DBItem.ContainerInfo.SlotIndex;
				CPCMain::ConvertItemDataToItem(&tCashItem[i].DBItem.ItemData, &containerItem.Item);

				CPCMain::SendPacket_MAILBOX_SC_NEWMAIL(LT_NO_ERROR, iTargetUserID, iTargetCharID, tMail,containerItem) ;

				// Ä³½Ã ¾ÆÀÌÅÛ ·Î±× 
				CONTAINER_ITEM tSrcItem = {CONTAINER_TYPE_INVALID,0,0,};
				int iCount = tCashItem[i].DBItem.ItemData.iStackCount ;
				if(pPC->MakeContainerItem((CONTAINER_TYPE)tCashItem[i].DBItem.ContainerInfo.ContainerType, tCashItem[i].DBItem.ContainerInfo.SlotIndex, &tSrcItem))
				{
					iCount = iCount - tSrcItem.Item.iStackCount;
				}

				CPCMain::Logging_CashItem(pPC, &tCashItem[i].DBItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_BUY, iCount, tCashItem[i].iCashPrice ,tCashItem[i].iMileagePrice, szTargetCharName);
				CPCMain::Logging_CashItem(pPC, &tCashItem[i].DBItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_MAIL_ATTACHMENT,iCount, 0, 0, szTargetCharName);
			}

#if 1
			// add by zjp 2008-10-22
			for (UINT n = 0; n < sizeof(tCashItem)/sizeof(tCashItem[0]); ++n)
			{
				if (tCashItem[n].DBItem.ItemData.iItemID == 0)
					continue;

				MAILNOTIFY*	pMailNotify		= GetMailNotifyList()->Find(tCashItem[n].DBItem.ItemData.iItemID);
				if (pMailNotify == NULL)
					continue;

				RESULTCODE		resultCode = LT_NO_ERROR;
				CPacketComposer packet(MSG_SC_NOTICE);
				char	szMsg[256];

				_snprintf(szMsg, sizeof(szMsg), pMailNotify->szMessage, szCharName, szTargetCharName, tCashItem[n].DBItem.ItemData.iStackCount);
				szMsg[sizeof(szMsg)-1]		= 0;

				UINT16 len = 0;
				len			= (UINT16)strlen(szMsg);

				if (pMailNotify->uiBroadcastType)
				{
					CPCMain::SendPacket_GM_Notice(0, 0, pMailNotify->uiDelayTime, pMailNotify->uiOptionFlags, len, szMsg);
				}
				else
				{
					packet << resultCode << pMailNotify->uiDelayTime << pMailNotify->uiOptionFlags << len;
					packet.PushBack(szMsg, len);
					GetPCMgr()->BroadcastPacket(packet);
				}
			}
#endif

			// ¼±¹°º¸³ÂÀ½À» ¼Û½ÅÀÚ¿¡°Ô ¾Ë¸²
			CPCMain::Proc_CASHSHOP_DS_BUY_PRESENT(pPC, iPackageID, iOz, iMileage,szTargetCharName);
		}

		return;
	}
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(CASHSHOP_DS_SELL)
{
	int			iResult		= 0;
	CHARID		iCharID		= 0;
	int			iMileage	= 0;
	DBPCItem	tDBPCItem	= {0,};
	TRASH_ITEM	tTrashItem	= {CONTAINER_TYPE_INVALID,0,0};

	DECLARE_VAR(TCHAR,szAccountID,MAX_LEN_ID);
	DECLARE_VAR(TCHAR,szCharName,MAX_LEN_NAME);

	GETVALUE(iResult);
	GETVALUE(iCharID);
	GETDATA(szAccountID, MAX_LEN_ID);
	GETDATA(szCharName, sizeof(TCHAR)*LEN_NAME);
	GETVALUE(iMileage);
	GETDATA(&tDBPCItem,sizeof(DBPCItem));
	GETDATA(&tTrashItem,sizeof(TRASH_ITEM));

	CPC *pPC = GetPCMgr()->FindByCharID(iCharID);
	CLTAutoPtr <CPC> apPC(pPC);

	if(!iResult ) // ½ÇÆÐ
	{
		// ¾ÆÀÌÅÛÀ» Áö¿ì¶ó°í µðºñ¿¡ º¸³ÂÀ¸³ª µðºñ¿¡¼­ Áö¿ì´Ù°¡ ½ÇÆÐ°¡ ³­°æ¿ì
		CPCMain::LogWrite_CASHSHOP_DS_SELL( pPC, (int)ErrDBQuery, szAccountID, szCharName, iMileage, tDBPCItem, tTrashItem);

		if(pPC)
		{
			pPC->UnsetBlock();
			CPCMain::SendPacket_CASHSHOP_SC_SELL(pPC, CASHSHOP_ERROR_FAIL);
		}
		return;
	}
	
	int iError = CPCMain::Proc_CASHSHOP_DS_SELL(pPC, szAccountID, szCharName, iMileage, tDBPCItem,tTrashItem);
	if(iError != LT_NO_ERROR)
	{
		CPCMain::LogWrite_CASHSHOP_DS_SELL( pPC, iError, szAccountID, szCharName, iMileage, tDBPCItem, tTrashItem);
		SC_ERROR("CASHSHOP_DS_SELL critical Error \n");
	}

}
DEFINE_PACKET_END()

//////////////////////////////////////////////////////////////////////////
//
//	OSP->CANNEL
//


//////////////////////////////////////////////////////////////////////////
// ¿À·ù Ã³¸® : OSP´Ü¿¡¼­ÀÇ ½Ã½ºÅÛÀûÀÎ ¿À·ù½Ã ¶Ç´Â  timeout(1ºÐ)µÇ´Â °æ¿ì

DEFINE_PACKET_PROC(CASHSHOP_OS_ERROR)
{
	GLOBAL_STRING_ID	iErrorMsg		= 0;
	UINT32				uiSequenceID	= 0;

	GETVALUE(iErrorMsg);
	GETVALUE(uiSequenceID);

	CCashJobMsg tCashJob;
	if(GetCashJobManager()->PopCashJob(uiSequenceID, &tCashJob))
	{
		CPC *pPC = GetPCMgr()->FindByCharID(tCashJob.GetCharID());
		CLTAutoPtr <CPC> apPC(pPC);
		if(pPC)
		{
			CPacketComposer packet(CASHSHOP_SC_COUPON);

			switch(tCashJob.GetJobType()) 
			{
				case CASHSHOP_JOB_CASH:
					packet.Init(CASHSHOP_SC_COUPON);
					break;
				case CASHSHOP_JOB_SELL:
					packet.Init(CASHSHOP_SC_SELL);
					break;
				case CASHSHOP_JOB_BUY:
					packet.Init(CASHSHOP_SC_BUY);
					break;
				case CASHSHOP_JOB_BUY_PRESENT:
					packet.Init(CASHSHOP_SC_BUY_PRESENT);
					break;
				case CASHSHOP_JOB_COUPON:
					packet.Init(CASHSHOP_SC_COUPON);
					break;
				case CASHSHOP_JOB_INFO:
				default:
					packet.Init(CASHSHOP_SC_INFO);
					break;
			}

			// 9000001										// Ä³½Ã¼¥ ÀÌ¿ëÁß ¿À·ù ¹ß»ý (ÀÏ¹ÝÀûÀÎ ¿À·ù). ¿À·ù Define Á¤¸® ÇÊ¿ä ¤¾¤¾ !!! 
			packet << (GLOBAL_STRING_ID)9000001;			//CASHSHOP_DEFAULT_ERROR_ID;
			SENDPACKET2(pPC, packet);
			pPC->UnsetBlock();
		}
	}	

	// OSP ¿¡ Ä³½¬Á¤º¸¸¦ ¿äÃ»ÈÄ ³ª°£°æ¿ì
	// ÆËµÈµ¥ÀÌÅ¸°¡ ÇØ´çÀâ°ú ¸ÂÁö ¾ÊÀº °æ¿ì 
	TCHAR szError[1000] = {0,};
	sprintf(szError, "CASHSHOP_OS_ERROR [%d %d][%d %d %s %d]\n", iErrorMsg, uiSequenceID, tCashJob.GetSeqID(), tCashJob.GetJobType(), tCashJob.GetAccountID(), tCashJob.GetCharID() );
	SC_ERROR(szError);
}
DEFINE_PACKET_END()


//////////////////////////////////////////////////////////////////////////
// ÀÜ°í Á¤º¸
DEFINE_PACKET_PROC(CASHSHOP_OS_CASHINFO)
{
	GLOBAL_STRING_ID	iErrorMsg		= 0;
	UINT32				uiSequenceID	= 0;
	int					iOz				= 0;
	int					iMilage			= 0;

	GETVALUE(iErrorMsg		);
	GETVALUE(uiSequenceID	);
	GETVALUE(iOz			);
	GETVALUE(iMilage		);

	CCashJobMsg tCashJob;
	if(GetCashJobManager()->PopCashJob(uiSequenceID, &tCashJob))
	{
		CPC *pPC = GetPCMgr()->FindByCharID(tCashJob.GetCharID());
		CLTAutoPtr <CPC> apPC(pPC);

		// PC °¡ Á¸ÀçÇÏ´Â °æ¿ì
		if(pPC)
		{
			if(tCashJob.GetJobType() == CASHSHOP_JOB_INFO)
				return CPCMain::Proc_CASHSHOP_JOB_INFO(pPC, iErrorMsg, iOz, iMilage, tCashJob.GetDataBuffer());
			else if (tCashJob.GetJobType() == CASHSHOP_JOB_CASH)
				return CPCMain::Proc_CASHSHOP_JOB_CASH(pPC, iErrorMsg, iOz, iMilage, tCashJob.GetDataBuffer());
			else if(tCashJob.GetJobType() == CASHSHOP_JOB_UPDATE_CASH)// mijin ÇÊµå³» Ä³½¬Á¤º¸ °»½Å
				return CPCMain::Proc_CASHSHOP_JOB_UPDATE_CASH(pPC, iErrorMsg, iOz, iMilage, tCashJob.GetDataBuffer());
		}
	}	

	// OSP ¿¡ Ä³½¬Á¤º¸¸¦ ¿äÃ»ÈÄ ³ª°£°æ¿ì
	// ÆËµÈµ¥ÀÌÅ¸°¡ ÇØ´çÀâ°ú ¸ÂÁö ¾ÊÀº °æ¿ì 
	TCHAR szError[1000] = {0,};
	sprintf(szError, "CASHSHOP_OS_CASHINFO [%d %d %d %d][%d %d %s %d]\n", iErrorMsg, uiSequenceID, iOz, iMilage, tCashJob.GetSeqID(), tCashJob.GetJobType(), tCashJob.GetAccountID(), tCashJob.GetCharID() );
	SC_ERROR(szError);

}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CASHSHOP_OS_BUY)
{
	// ÀÜ°í Á¤º¸
	GLOBAL_STRING_ID	iErrorMsg		= 0;
	UINT32				uiSequenceID	= 0;
	int					iOz				= 0;
	int					iMilage			= 0;

	GETVALUE(iErrorMsg		);
	GETVALUE(uiSequenceID	);
	GETVALUE(iOz			);
	GETVALUE(iMilage		);

	CCashJobMsg tCashJob;

	if(GetCashJobManager()->PopCashJob(uiSequenceID, &tCashJob))
	{
		CPC *pPC = GetPCMgr()->FindByCharID(tCashJob.GetCharID());
		CLTAutoPtr <CPC> apPC(pPC);

		if(pPC)
		{
			if(tCashJob.GetJobType() == CASHSHOP_JOB_BUY)
				return CPCMain::Proc_CASHSHOP_JOB_BUY(pPC, iErrorMsg, iOz, iMilage, tCashJob.GetDataBuffer());
			else if(tCashJob.GetJobType() == CASHSHOP_JOB_BUY_PRESENT)
				return CPCMain::Proc_CASHSHOP_JOB_BUY_PRESENT(pPC, iErrorMsg, iOz, iMilage, tCashJob.GetDataBuffer());
			else if (tCashJob.GetJobType() == CASHSHOP_JOB_DIRECT_BUY)		//	2008£­8£­18 ÎÂÊ¤Ãû£¬Ö±½ÓÊ¹ÓÃµã¾í¹ºÂòÓÎÏ·¹¦ÄÜ
				return CPCMain::Proc_CASHSHOP_JOB_DIRECT_BUY(pPC, iErrorMsg, iOz, iMilage, tCashJob.GetDataBuffer());
			///add by chenhao 08.7.25
			else if (tCashJob.GetJobType() == CASHSHOP_JOB_EFFECT)
				return CPCMain::Proc_CASHSHOP_JOB_EFFECT(pPC, iErrorMsg, iOz, iMilage, tCashJob.GetDataBuffer());
		}
	}

	// ÀÌ¹Ì ³ª°¬°Å³ª ÀâÅ¸ÀÔÀÌ ´Ù¸¥°æ¿ì
	TCHAR szError[1000] = {0,};
	sprintf(szError, "CASHSHOP_OS_BUY [%d %d %d %d][%d %d %s %d]\n", iErrorMsg, uiSequenceID, iOz, iMilage, tCashJob.GetSeqID(), tCashJob.GetJobType(), tCashJob.GetAccountID(), tCashJob.GetCharID() );
	SC_ERROR(szError);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CASHSHOP_OS_SELL)
{
	// È¯¸Å½Ã Áõ°¡ °á°ú
	GLOBAL_STRING_ID	iErrorMsg = 0;
	UINT32				uiSequenceID = 0;
	int					iRemainMilage = 0;		

	GETVALUE(iErrorMsg);
	GETVALUE(uiSequenceID);
	GETVALUE(iRemainMilage);

	CCashJobMsg tCashJob;
	if(GetCashJobManager()->PopCashJob(uiSequenceID, &tCashJob))
	{
		CPC *pPC = GetPCMgr()->FindByCharID(tCashJob.GetCharID());
		CLTAutoPtr <CPC> apPC(pPC);

		if(pPC && tCashJob.GetJobType() == CASHSHOP_JOB_SELL)
			return CPCMain::Proc_CASHSHOP_JOB_SELL(pPC, iErrorMsg, iRemainMilage, tCashJob.GetDataBuffer());
	}

	TCHAR szError[1000] = {0,};
	sprintf(szError, "CASHSHOP_OS_SELL [%d %d %d ][%d %d %s %d]\n",iErrorMsg, uiSequenceID, iRemainMilage, tCashJob.GetSeqID(), tCashJob.GetJobType(), tCashJob.GetAccountID(),tCashJob.GetCharID() );
	SC_ERROR(szError);
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(CASHSHOP_OS_COUPON)
{
	GLOBAL_STRING_ID	iErrorMsg = 0;
	UINT32				uiSequenceID = 0;
	UINT8				uiType = 0;					// 'M'ilage, 'I'tem, 'C'ash
	int					iRemainValue = 0;		
	int					iAdditionalValue = 0;		
	UINT32				uiGiftID = 0;
	int					iCount = 0;		

	GETVALUE(iErrorMsg);
	GETVALUE(uiSequenceID);
	GETVALUE(uiType);
	GETVALUE(iRemainValue);
	GETVALUE(iAdditionalValue);
	GETVALUE(uiGiftID);
	GETVALUE(iCount);

	CCashJobMsg tCashJob;
	if(GetCashJobManager()->PopCashJob(uiSequenceID, &tCashJob))
	{
		CPC *pPC = GetPCMgr()->FindByCharID(tCashJob.GetCharID());
		CLTAutoPtr <CPC> apPC(pPC);

		if(pPC && tCashJob.GetJobType() == CASHSHOP_JOB_COUPON)
		{
			return CPCMain::Proc_CASHSHOP_JOB_COUPON(pPC,iErrorMsg,uiType,iRemainValue,iAdditionalValue,uiGiftID,iCount, tCashJob.GetDataBuffer());
		}
	}

	TCHAR szError[1000] = {0,};
	sprintf(szError, "CASHSHOP_OS_COUPON [%d %d %d %d %d %d %d ] [%d %d %s %d]\n",
		iErrorMsg, uiSequenceID,uiType, iRemainValue,  iAdditionalValue, uiGiftID, iCount,
		tCashJob.GetSeqID(), tCashJob.GetJobType(), tCashJob.GetAccountID(), tCashJob.GetCharID() );
	SC_ERROR(szError);
}

DEFINE_PACKET_END()

// Âò Ãß°¡
//CASHSHOP_CS_WISH_ADD,
// int			iPackageID;		// ÆÐÅ°Áö¾ÆÀÌµð
DEFINE_PACKET_PROC2(CASHSHOP_CS_WISH_ADD,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	int			iPackageID;		// ÆÐÅ°Áö¾ÆÀÌµð

	GETVALUE(iPackageID);

	CPCMain::Proc_CASHSHOP_CS_WISH_ADD(pPC, iPackageID);
}
DEFINE_PACKET_END()

// Âò »èÁ¦
//CASHSHOP_CS_WISH_DEL,
// int			iPackageID;		// ÆÐÅ°Áö¾ÆÀÌµð
DEFINE_PACKET_PROC2(CASHSHOP_CS_WISH_DEL,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	int			iPackageID;		// ÆÐÅ°Áö¾ÆÀÌµð

	GETVALUE(iPackageID);

	CPCMain::Proc_CASHSHOP_CS_WISH_DEL(pPC, iPackageID);
}
DEFINE_PACKET_END()


// 20080318 mijin
DEFINE_PACKET_PROC(CASHSHOP_OS_TRADE)
{
	// ÀÜ°í Á¤º¸
	int					iErrorMsg			= 0;
	UINT32				uiSequenceID		= 0;
	DECLARE_VAR(TCHAR, szBillingKey, LEN_BILLING_KEY);
	UINT32				uiPlayerID			= 0;
	int					iOz					= 0;
	int					iMilage				= 0;
	UINT32				uiRecvPlayerID		= 0;
	int					iRecvRemainOz		= 0;
	int					iRecvRemainMilage	= 0;

	GETVALUE(iErrorMsg			);
	GETVALUE(uiSequenceID		);
	GETDATA(szBillingKey, LEN_BILLING_KEY);
	GETVALUE(uiPlayerID			);
	GETVALUE(iOz				);
	GETVALUE(iMilage			);
	GETVALUE(uiRecvPlayerID		);
	GETVALUE(iRecvRemainOz		);
	GETVALUE(iRecvRemainMilage	);

	CCashJobMsg tCashJob;

	if(GetCashJobManager()->PopCashJob(uiSequenceID, &tCashJob))
	{
		CPC *pUsePC = GetPCMgr()->FindByCharID(tCashJob.GetCharID());
		CLTAutoPtr <CPC> apPC(pUsePC);

		UINT32 uiRecvCharID;
        memcpy(&uiRecvCharID,tCashJob.GetDataBuffer(),sizeof(uiRecvCharID));

		CPC *pRecvPC = GetPCMgr()->FindByCharID(uiRecvCharID);
		CLTAutoPtr <CPC> apPC1(pRecvPC);


		if(pUsePC && pRecvPC && tCashJob.GetJobType() == TRADE_JOB)
			return CPCMain::Proc_CASHSHOP_JOB_TRADE(pUsePC, iOz, iMilage, pRecvPC, iRecvRemainOz, iRecvRemainMilage, iErrorMsg, tCashJob.GetDataBuffer());
	}

	// ÀÌ¹Ì ³ª°¬°Å³ª ÀâÅ¸ÀÔÀÌ ´Ù¸¥°æ¿ì
	TCHAR szError[1000] = {0,};
	sprintf(szError, "CASHSHOP_OS_TRADE [%d %d %d %d][%d %d %s %d]\n", iErrorMsg, uiSequenceID, iOz, iMilage, tCashJob.GetSeqID(), tCashJob.GetJobType(), tCashJob.GetAccountID(), tCashJob.GetCharID() );
	SC_ERROR(szError);
}
DEFINE_PACKET_END()


// Ä³½¬¼¥¹öÀü, ÃßÃµ»óÇ°¹öÀü Ã¼Å©
// int					iMajor;  				//Ä³½¬¼¥ Major¹öÀü
// int					iMinor;  				//Ä³½¬¼¥ Minor¹öÀü
// int					iHotVer;				//ÃßÃµ»óÇ° ¹öÀü
DEFINE_PACKET_PROC2(CASHSHOP_CS_VERSION,pPC)
{
	int		iMajorVer		= 0;	
	int		iMinorVer		= 0;	
	int		iHotVer			= 0;

	GETVALUE(iMajorVer		);				
	GETVALUE(iMinorVer		);				
	GETVALUE(iHotVer		);	

	CLTAutoPtr <CPC> apPC(pPC);
	if(!pPC) return;

	int iError = CPCMain::Proc_CASHSHOP_CS_VERSION(pPC, iMajorVer, iMinorVer, iHotVer);
if(pPC->IsBlock()){
	Log_WriteToFile(CLogManager2::LOG_START,"ËûÏçS1¼àÊÓ IsBlock--0005 True \n ");
	}
	if(iError)
	{
		TCHAR szError[512] = {0,};
		sprintf(szError, "CASHSHOP_CS_VERSION %d [%d,%d,%s] %d %d %d %d %d %d %d\n", iError, pPC->GetUserID(), pPC->GetCharID(), pPC->GetName(), pPC->GetDoing(), pPC->IsBlock(), pPC->GetStageID(), pPC->GetMapGroupID(), pPC->IsSetCounter(MASK(BATTLE)), iMajorVer, iMinorVer);
		SC_ERROR(szError);
		GLOBAL_STRING_ID iErrMsg = DEFAULT_ERROR_ID;

		if(iError == ErrNotOpenCashShop)
			iErrMsg = CASHSHOP_ERROR_NOT_OPENED;
		else if(iError == ErrIsBattle) 
			iErrMsg = DEFAULT_ERROR_FAIL_BY_BATTLE;
		else if (iError == ErrCashShopMajorVer)
			iErrMsg = 9009004;

		CPCMain::SendPacket_CASHSHOP_SC_VERSION(pPC, iErrMsg);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(CASHSHOP_CS_PRICE,pPC)
{
	int		iHotVer			= 0;	//ÃßÃµ»óÇ° ¹öÀü
	int		iPackageID		= 0;	//CASH_SHOP.LDT::ItemID
	int		iShopPrice		= 0;	//CASH_SHOP.LDT::_CashPrice
	int		iSalePrice		= 0;	//CASH_SHOP.LDT::_SaleRate
	int		iMaxOz			= 0;	//CASH_SHOP.LDT::_MaxOz
	int		iMaxMileage		= 0;	//CASH_SHOP.LDT::_MaxMileage

	GETVALUE(iHotVer		);				
	GETVALUE(iPackageID		);				
	GETVALUE(iShopPrice		);				
	GETVALUE(iSalePrice		);				
	GETVALUE(iMaxOz			);					
	GETVALUE(iMaxMileage	);			

	CLTAutoPtr <CPC> apPC(pPC);
	if(!pPC) return;


	int iError = CPCMain::Proc_CASHSHOP_CS_PRICE(pPC, iHotVer, iPackageID, iShopPrice, iSalePrice, iMaxOz, iMaxMileage);
if(pPC->IsBlock()){
	Log_WriteToFile(CLogManager2::LOG_START,"ËûÏçS1¼àÊÓ IsBlock--0006 True \n ");
	}
	if(iError != LT_NO_ERROR)
	{
		char szError[1000] = {0,};
		sprintf(szError, "CASHSHOP_CS_PRICE %d [%d,%d,%s %d %d] [%d,%d,%d,%d,%d], %d\n", iError, pPC->GetUserID(), pPC->GetCharID(), pPC->GetName(), pPC->GetDoing(), pPC->IsBlock(),
			iPackageID,iShopPrice, iSalePrice, iMaxOz	,iMaxMileage, iHotVer);
		SC_ERROR(szError);

		// ¿¡·¯ÆÐÅ¶
		GLOBAL_STRING_ID iErrorMsg = LT_NO_ERROR;
		
		if(iError == ErrNotOpenCashShop)
			iErrorMsg = CASHSHOP_ERROR_NOT_OPENED;
		else
			iErrorMsg = DEFAULT_ERROR_ID;

		CPCMain::SendPacket_CASHSHOP_SC_PRICE(pPC, iErrorMsg, GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_HOT));
	}
}
DEFINE_PACKET_END()

//	ÎÂÊ¤Ãû ¿ìËÙ¹ºÂò£¬2008£­8£­26
DEFINE_PACKET_PROC2(CASHSHOP_CS_GET_QUICK_BUY_INFO, pPC)
	CLTAutoPtr <CPC> apPC(pPC);
	if(!pPC) return;
	vector<t_QuickBuyInfo> vecInfo;
	vecInfo.clear();
	
	CPacketComposer packet(CASHSHOP_SC_GET_QUICK_BUY_INFO);

	if (!GetQuickBuyInfoList()->GetQuickBuyListInfo(pPC->GetLevel(), vecInfo))
	{
		packet << DEFAULT_ERROR_ID;
		packet << 0;
		SENDPACKET2(pPC, packet);
		return ;
	}
	packet << LT_NO_ERROR;
	packet << (int)vecInfo.size();
	for (size_t sIndex = 0; sIndex < vecInfo.size(); sIndex++)
	{
		t_QuickBuyInfo info = vecInfo.at(sIndex);
		packet.PushBack(&info, sizeof(info));
	}
	SENDPACKET2(pPC, packet);

DEFINE_PACKET_END()

//	ÎÂÊ¤Ãû ¿ìËÙ¹ºÂò£¬2008£­8£­26
DEFINE_PACKET_PROC2(CASHSHOP_CS_QUICK_BUY_BUY_ITEM, pPC)
	int		iPackageID		= 0;
	int		iShopPrice		= 0;	//CASH_SHOP.LDT::_CashPrice
	int		iSalePrice		= 0;	//CASH_SHOP.LDT::_SaleRate
	int		iMaxOz			= 0;	//CASH_SHOP.LDT::_MaxOz
	int		iMaxMileage		= 0;	//CASH_SHOP.LDT::_MaxMileage
	int		iBuyOz			= 0;	// Çö±ÝÅõÀÚ°¡.
	int		iBuyMileage		= 0;	// ¸¶ÀÏ¸®Áö ÅõÀÚ°¡.
	

	GETVALUE(iPackageID		);				
	GETVALUE(iShopPrice		);				
	GETVALUE(iSalePrice		);				
	GETVALUE(iMaxOz			);					
	GETVALUE(iMaxMileage	);			
	GETVALUE(iBuyOz			);				
	GETVALUE(iBuyMileage	);		
	
	CLTAutoPtr <CPC> apPC(pPC);
	if(!pPC) return;

	CCashShopInfo *pPackageInfo = GetCashShopInfoManager()->GetPackageInfo(iPackageID);


	int iError = LT_NO_ERROR;
	if(pPackageInfo )
	{
		//	1. iPackageID °¡ ÀÖ´ÂÁö°ËÁõ
		//  2. Client Á¤º¸°¡ ¼­¹ö¿¡ ÀÖ´Â µ¥ÀÌÅ¸ Á¤º¸¿Í ÀÏÄ¡ÇÏ´ÂÁö °ËÁõ
		if(pPackageInfo->CheckInfo(iShopPrice, iSalePrice, iMaxOz, iMaxMileage))
		{
			iError = CPCMain::Proc_CASHSHOP_CS_BUY(pPC, pPackageInfo, iBuyOz, iBuyMileage, 1);
		}
		else
		{
			iError = ErrDiffCashPackageInfo;
		}
	}
	else
	{
		iError = ErrInvalidPackageInfo;
	}
if(pPC->IsBlock()){
	Log_WriteToFile(CLogManager2::LOG_START,"ËûÏçS1¼àÊÓ IsBlock--0007 True \n ");
	}
	if(iError)
	{
		char szError[1000] = {0,};
		sprintf(szError, "CASHSHOP_CS_QUICK_BUY_BUY_ITEM %d [%d,%d,%s %d %d] [%d]\n", iError, 
			pPC->GetUserID(), pPC->GetCharID(), pPC->GetName(), pPC->GetDoing(), pPC->IsBlock(), iPackageID);
		SC_ERROR(szError);

		// ¿¡·¯ÆÐÅ¶
		GLOBAL_STRING_ID iErrorMsg = LT_NO_ERROR;
		if(iError == ErrInventoryFull) iErrorMsg = 9001003;
		else if(iError == ErrDiffCashPackageInfo)
#ifdef __USE_FIELD_CASH
		{
			if(pPC->CheckDoing(DOING_CASHSHOP))
				iErrorMsg = 9000003;
			else
				iErrorMsg = 9001014;
		}
#else
			iErrorMsg = 9000003;
#endif
		else if(iError == ErrNotOpenCashShop)
			iErrorMsg = CASHSHOP_ERROR_NOT_OPENED;
		else
			iErrorMsg = DEFAULT_ERROR_ID;

		CPCMain::SendPacket_CASHSHOP_SC_BUY(pPC, iErrorMsg);
	}
DEFINE_PACKET_END()


///add by chenhao 08.7.25
DEFINE_PACKET_PROC2(CASHSHOP_CS_EFFECT,pPC)
{
	//int					iSeqID;						//¿Í»§¶ËSeqID
	//int					iID;						//CASH_EFFECT.LDT::nID
	//UINT8					iOptLen;					//¸½¼þÐÅÏ¢³¤¶È
	//TCHAR					szOpt[];					//¸½¼þÐÅÏ¢

	///¹¦ÄÜÔÝÊ±²»¿ª·Å£¡

	int				iSeqID		= 0;
	int				iID			= 0;
	UINT8			iOptLen;
	DECLARE_VAR(TCHAR,szOpt,MAX_CHATMSG_LEN);

	GETVALUE(iSeqID);
	GETVALUE(iID);
	GETVALUE(iOptLen);

	BETWEEN(0,iOptLen,MAX_CHATMSG_LEN);

	if (iOptLen >0)
	{
		GETDATA(&szOpt,iOptLen);
		Trim(szOpt);
	}

	CLTAutoPtr <CPC> apPC(pPC);
	if(!pPC) return;

	CPacketComposer packet(CASHSHOP_SC_EFFECT);
	packet << iSeqID;
	packet << (GLOBAL_STRING_ID)DEFAULT_ERROR_ID;
	SENDPACKET2(pPC, packet);

	return;

/*
	CASH_EFFECT *pCashEffect = GetCashEffectMgr()->GetCashEffectInfo(iID);

	if(pCashEffect)
	{
		GLOBAL_STRING_ID  iError = CPCMain::Proc_CASHSHOP_CS_EFFECT(pPC, iSeqID, pCashEffect, szOpt, iOptLen);
		if ( ErrNoError != iError)
		{
			CPacketComposer packet(CASHSHOP_SC_EFFECT);
			packet << iSeqID;
			packet << iError;
			SENDPACKET2(pPC, packet);
		}
	}
*/
}
DEFINE_PACKET_END()

// {{{ add by zjp 2008-08-28
// ÏòºÃÓÑË÷Òª
DEFINE_PACKET_PROC2(CASHSHOP_CS_ASK_BUY,pPC)
{
	UINT8			nPackageID		= 0;
	// int				iPackageID		= 0;	//CASH_SHOP.LDT::ItemID
	UINT8			len;						// ¸Þ¼¼Áö ±æÀÌ
	UINT8			nCharName		= 0;
	DECLARE_VAR(int, iPackageID, 20);
	DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);
	DECLARE_VAR(TCHAR,szReceiverName,MAX_LEN_NAME);

	GETVALUE(nPackageID);
	BETWEEN(0, nPackageID, 20);
	if (nPackageID <= 0)
		return;
	GETDATA(iPackageID, sizeof(iPackageID[0]) * nPackageID);

	GETVALUE(len);

	BETWEEN(0,len,MAX_CHATMSG_LEN);
	if(len <= 0) 
		return;

	GETDATA(&szMsg,len);

	Trim(szMsg);

	// if(_tcslen(szMsg) < 1) 
	//	return;

	GETVALUE(nCharName);
	BETWEEN(0,nCharName,LEN_NAME);
	if(nCharName < 1)
		return;

	GETDATA(&szReceiverName,nCharName);

	CLTAutoPtr <CPC> apPC(pPC);
	if(!pPC) return;

	CCashShopInfo *pPackageInfo = NULL;
	for (int n = 0; n < nPackageID; ++n)
	{
		pPackageInfo	= GetCashShopInfoManager()->GetPackageInfo(iPackageID[n]);
		if (pPackageInfo == NULL)
		{
			// ÎÞÐ§µÄÉÌÆ·ID
			return;
		}
	}

	CPCMain::Proc_CASHSHOP_CS_ASK_BUY(pPC, szReceiverName, szMsg, nPackageID, iPackageID);
}
DEFINE_PACKET_END()
/// }}} add by zjp 2008-08-28
