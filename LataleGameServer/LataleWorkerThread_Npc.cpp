#include "stdafx.h"

#include "LataleGameLogicThread.h"

#include "pc.h"
#include "PCManager.h"

#include "GeoObject.h"
#include "NPCManager.h"
#include "NPC.h"
#include "PCMain.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// NPC 대화창 열기(컷인상태)
// CUTIN_CS_OPEN,
// int				iNpcID;		// NPC
DEFINE_PACKET_PROC2(CUTIN_CS_OPEN,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	int				iNpcID;		// NPC

	GETVALUE(iNpcID);

	CPCMain::Proc_CUTIN_CS_OPEN(pPC, iNpcID);
}
DEFINE_PACKET_END()

// NPC 대화창 닫기(컷인상태해제)
// CUTIN_CS_CLOSE,
// int				iNpcID;		// NPC
DEFINE_PACKET_PROC2(CUTIN_CS_CLOSE,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	int				iNpcID;		// NPC

	GETVALUE(iNpcID);

	CPCMain::Proc_CUTIN_CS_CLOSE(pPC, iNpcID);
}
DEFINE_PACKET_END()

// NPC 포탈메뉴에서 선택하고 들어가기

DEFINE_PACKET_PROC2(NPC_CS_PORTAL,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);
	int				iNpcID		= 0;
	int				iNpcPortalGroupID = 0;
	int				iPortalIndex= 0;
	int				iPortalID	= 0;
	TRASH_ITEM		tTrashItem	   ;				// 사용할 아이템 위치정보
	ITEMNO			iUsingItemNo= 0;				// 사용할 아이템 키번호
	int				iUsingEly	= 0;					// 사용할 게임 머니	

	ZeroMemory(&tTrashItem, sizeof(TRASH_ITEM));

	GETVALUE(iNpcID);
	GETVALUE(iNpcPortalGroupID);
	GETVALUE(iPortalIndex);
	GETVALUE(iPortalID);
	GETDATA(&tTrashItem.iContainerSlot, sizeof(CONTAINER_SLOT));
	GETVALUE(iUsingItemNo);
	GETVALUE(iUsingEly);

	if(!CPCMain::Proc_NPC_CS_PORTAL(pPC, iNpcID, iNpcPortalGroupID, iPortalIndex, iPortalID, tTrashItem, iUsingItemNo, iUsingEly))
	{
		CPacketComposer packet(NPC_SC_PORTAL);
		packet << pPC->GetGUID();
		packet << DEFAULT_ERROR_ID;
		SENDPACKET2(pPC, packet);

		char szError[512] = {0,};
		sprintf(szError, "NPC_CS_PORTAL [%d,%d,%s] %d %d %d %d %d\n",  pPC->GetUserID(), pPC->GetCharID(), pPC->GetName(), pPC->GetDoing(), pPC->IsBlock(), pPC->GetStageID(), pPC->GetMapGroupID(), pPC->IsSetCounter(MASK(BATTLE)));
		SC_ERROR(szError);
	}
}
DEFINE_PACKET_END()

// 이벤트 진행시 npc로 아이템들 보상해주기

DEFINE_PACKET_PROC2(NPC_CS_REWARD,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);
	int				iNpcID				= 0;
	int				iNpcRewardGroupID	= 0;
	UINT8			iRewardIndex		= 0;
	UINT8			iNumOfReqItem		= 0;
	TRASH_ITEM		tTrashItem[MAX_NPC_REWARD_REQITEM_TOT]		;				// 사용할 아이템 위치정보
	ITEMNO			iUsingItemNo[MAX_NPC_REWARD_REQITEM_TOT]	= {0,};				// 사용할 아이템 키번호
	int				iUsingEly			= 0;					// 사용할 게임 머니	
	int				iUsingPVPPoint		= 0;

	ZeroMemory(&tTrashItem, sizeof(TRASH_ITEM));

	GETVALUE(iNpcID);
	GETVALUE(iNpcRewardGroupID);
	GETVALUE(iRewardIndex);
	GETVALUE(iNumOfReqItem);
	iNumOfReqItem = min(iNumOfReqItem, MAX_NPC_REWARD_REQITEM_TOT); 
	for(int i = 0; i < iNumOfReqItem; ++i)
	{
		GETDATA(&tTrashItem[i], sizeof(TRASH_ITEM));
		GETVALUE(iUsingItemNo[i]);
	}
	GETVALUE(iUsingEly);
#ifdef __ADD_PVP
	GETVALUE(iUsingPVPPoint);
#endif

	if(!CPCMain::Proc_NPC_CS_REWARD(pPC, iNpcID, iNpcRewardGroupID, iRewardIndex, iNumOfReqItem, tTrashItem, iUsingItemNo, iUsingEly, iUsingPVPPoint))
	{
		CPacketComposer packet(NPC_SC_REWARD);
		packet << pPC->GetGUID();
		packet << DEFAULT_ERROR_ID;
		SENDPACKET2(pPC, packet);

		char szError[512] = {0,};
		sprintf(szError, "NPC_CS_REWARD [%d,%d,%s] %d %d %d %d %d\n",  pPC->GetUserID(), pPC->GetCharID(), pPC->GetName(), pPC->GetDoing(), pPC->IsBlock(), pPC->GetStageID(), pPC->GetMapGroupID(), pPC->IsSetCounter(MASK(BATTLE)));
		SC_ERROR(szError);
	}


}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(NPC_DS_REWARD)
{
	int			iError		= LT_NO_ERROR;
	CHARID		uiCharID		= 0;
	__int64		iGMoney		= 0; // CurrentEly
	int			iNumOfRewardItem = 0;
	DBPCItem	tDBPCItem[4]	= {0,};
	int			iNumOfTrashItem = 0;
	TRASH_ITEM	tTrashItem[4]	;
	DBPCItem	tDBTrashItem[4]= {0,};
	int			iPVPPoint	= 0; // 20071128 mijin pvp포인트 추가
	
	ZeroMemory(&tTrashItem, sizeof(TRASH_ITEM));

	GETVALUE(iError);
	GETVALUE(uiCharID);

	CPC* pPC = GetPCMgr()->FindByCharID(uiCharID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		pPC->UnsetBlock();
		if(iError == LT_NO_ERROR )
		{
			GETVALUE(iGMoney);
			GETVALUE(iNumOfRewardItem);
			GETDATA(tDBPCItem, sizeof(DBPCItem)*iNumOfRewardItem);
			GETVALUE(iNumOfTrashItem);
			GETDATA(tTrashItem, sizeof(TRASH_ITEM)*iNumOfTrashItem);
			GETDATA(tDBTrashItem, sizeof(DBPCItem)*iNumOfTrashItem);
#ifdef __ADD_PVP
			GETVALUE(iPVPPoint); // 20071128 mijin pvp포인트 추가
#endif

			CPCMain::Proc_NPC_DS_REWARD(pPC,  iGMoney, iNumOfRewardItem, tDBPCItem, iNumOfTrashItem,tDBTrashItem, tTrashItem, iPVPPoint);
		}
		else
		{
			CPacketComposer packet(NPC_SC_REWARD);
			packet << pPC->GetGUID();
			packet << DEFAULT_ERROR_ID;
			SENDPACKET2(pPC, packet);
		}
	}
}
DEFINE_PACKET_END()