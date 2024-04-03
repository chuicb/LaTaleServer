#include "stdafx.h"

#include "LataleGameLogicThread.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// 개인상점 열기
//FREEMARKET_CS_OPEN = FREEMARKET_BASE,
// UINT8			byType;			// 상점타입(이값에 해당하는 조건검사/페이지수등을 검사합니다.)
// char				szFMName[FM_MAX_NAME+1]; // 상점명
// int				iCnt;			// 판매아이템 개수
// FM_SELLITEM		stFM_SellItem;	// 판매아이템 정보
// ...								// 판매아이템 개수만큼
DEFINE_PACKET_PROC2(FREEMARKET_CS_OPEN,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT8			byType;									// 상점타입(이값에 해당하는 조건검사/페이지수등을 검사합니다.)
	char			szFMName[FM_MAX_NAME+1] = {0,};			// 상점명
	int				iCnt = 0;								// 판매아이템 개수
	FM_SELLITEM		arrFM_SellItem[FM_MAX_SELLITEM] = {0,};	// 판매아이템 정보

	GETVALUE(byType);
	GETDATA(szFMName, sizeof(char)*(FM_MAX_NAME+1));
	szFMName[FM_MAX_NAME] = '\0';
	GETVALUE(iCnt);
	
	if(FM_MAX_SELLITEM < iCnt)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(FREEMARKET_CS_OPEN) -- if(FM_MAX_SELLITEM < iCnt)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iCnt = %d\n", pPC->GetName(), pPC->GetCharID(), iCnt);
		SC_ERROR(szError);
		return;
	}
	
	for(int i=0; i<iCnt; i++)
	{
		GETDATA(&arrFM_SellItem[i], sizeof(FM_SELLITEM));
	}

	CPCMain::Proc_FREEMARKET_CS_OPEN(pPC, byType, szFMName, iCnt, arrFM_SellItem);
}
DEFINE_PACKET_END()

// 개인상점 닫기
//FREEMARKET_CS_CLOSE,
DEFINE_PACKET_PROC2(FREEMARKET_CS_CLOSE,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	CPCMain::Proc_FREEMARKET_CS_CLOSE(pPC);
}
DEFINE_PACKET_END()

// 개인상점에 들어가기
//FREEMARKET_CS_IN,
// GU_ID			FMGUID;			// 상점주인의 게임오브젝트아이디
DEFINE_PACKET_PROC2(FREEMARKET_CS_IN,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	GU_ID	FMGUID = 0;

	GETVALUE(FMGUID);

	CPCMain::Proc_FREEMARKET_CS_IN(pPC, FMGUID);
}
DEFINE_PACKET_END()

// 개인상점에서 나가기
//FREEMARKET_CS_OUT,
DEFINE_PACKET_PROC2(FREEMARKET_CS_OUT,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	GU_ID	FMGUID = 0;

	GETVALUE(FMGUID);

	CPCMain::Proc_FREEMARKET_CS_OUT(pPC, FMGUID);
}
DEFINE_PACKET_END()

// 개인상점에서 물건 사기
//FREEMARKET_CS_BUY,
// GU_ID			FMGUID;			// 상점주인의 게임오브젝트아이디
// FM_ITEM			stFM_Item;		// 사고싶은 아이템 정보
DEFINE_PACKET_PROC2(FREEMARKET_CS_BUY,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	GU_ID			FMGUID = 0;
	FM_ITEM			stFM_Item = {0,};		// 사고싶은 아이템 정보

	GETVALUE(FMGUID);
	GETDATA(&stFM_Item, sizeof(FM_ITEM));

	CPCMain::Proc_FREEMARKET_CS_BUY(pPC, FMGUID, &stFM_Item);
}
DEFINE_PACKET_END()
