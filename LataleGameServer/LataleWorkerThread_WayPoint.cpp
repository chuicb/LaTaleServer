#include "stdafx.h"

#include "LataleGameLogicThread.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// 새 웨이포인트 발견
// WAYPOINT_CS_FIND,
// int				iWayPointID;		// 웨이포인트아이디
DEFINE_PACKET_PROC2(WAYPOINT_CS_FIND,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	int				iWayPointID;		// 웨이포인트아이디

	GETVALUE(iWayPointID);

	CPCMain::Proc_WAYPOINT_CS_FIND(pPC, iWayPointID);
}
DEFINE_PACKET_END()

// 선택한 웨이포인트로 이동
// WAYPOINT_CS_MOVE,
// int				iWayPointID;		// 웨이포인트아이디
// UINT8			byRank;				// 0, 1
DEFINE_PACKET_PROC2(WAYPOINT_CS_MOVE,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	int				iWayPointID;		// 웨이포인트아이디
	UINT8			byRank;				// 0, 1

	GETVALUE(iWayPointID);
	GETVALUE(byRank);

	if(!pPC) return ;
	// 플레이어가 캐쉬샵 상태면 액션 불가
	if(pPC->CheckDoing(DOING_CASHSHOP))
	{
		char szError[512] = {0,};
		sprintf(szError, " CharName = %s[%d] CashShop 상태중\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	CPCMain::Proc_WAYPOINT_CS_MOVE(pPC, iWayPointID, byRank);
}
DEFINE_PACKET_END()
