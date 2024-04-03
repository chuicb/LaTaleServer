// LataleWorkerThread_Event.cpp

#include "stdafx.h"

#include "LataleGameLogicThread.h"

#include "pc.h"
#include "PCManager.h"

#include "PCMain.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// 포털 준비 완료됨. 서버는 새로운 위치에 PC 위치시키고, 주위 PC 정보 전송
//
DEFINE_PACKET_PROC2(NAV_CS_ENTERSTAGE,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);
	SET_PLAYSTEP(pSessionContext,PLAYSTEP_PLAYING);

	//CPCMain pcMain;
	CPCMain::EnterStage(pPC);
}
DEFINE_PACKET_END()

// 2008.03.19 dhpark EVENT_SC_RAISE에 에러인 경우 GLOBAL_STRING_ID를 추가합니다.
// 기존코드와 패킷호환성을 유지하기 위해서 에러인경우만 GLOBAL_STRING_ID를 보내도록 수정합니다.
// 위 작업은 맵이벤트 사용회수 관리기능추가에 따라서 추가되었습니다.
DEFINE_PACKET_PROC2(EVENT_CS_RAISE,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	RESULTCODE resultCode		= LT_NO_ERROR;
	GLOBAL_STRING_ID ErrorID	= DEFAULT_ERROR_ID;
	UINT8	iEventType;
	int		iMapEventID;
	GETVALUE(iEventType);		//MAPEVENT.LDT :: EVENT_TYPE
	GETVALUE(iMapEventID);		// MAPEVENT.LDT :: ITEM_ID

	if(!pPC) return ;

	// 플레이어가 죽음 상태면 액션 불가
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, " CharName = %s[%d] 죽음 상태중\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 플레이어가 캐쉬샵 상태면 액션 불가
	if(pPC->CheckDoing(DOING_CASHSHOP | DOING_WEDDING))
	{
		char szError[512] = {0,};
		sprintf(szError, " CharName = %s[%d] CashShop 상태중\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	ErrorID = CPCMain::EventRaise(pPC,iEventType,iMapEventID);
	if(0 != ErrorID)
	{
		resultCode = LT_ERROR_FAILED;
		CPacketComposer packet(EVENT_SC_RAISE);
		packet << resultCode;
		packet << ErrorID;
		SENDPACKET2(pPC,packet);
	}
}
DEFINE_PACKET_END()

// 새 이벤트미션 발견
//,
// int				iMissionID;		// 미션아이디
DEFINE_PACKET_PROC2(EVENTMISSION_CS_RAISE, pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	int				iMisssionID;		// 미션아이디

	GETVALUE(iMisssionID);

	CPCMain::Proc_EVENTMISSION_CS_RAISE(pPC, iMisssionID);
}
DEFINE_PACKET_END()

// 이벤트미션 발견 결과(From DB)
//EVENTMISSION_DS_RAISE,
// INSTANCE_ID		InstanceID;			// PC의 키
// UINT8			uiResult;			// 성공/실패
// int				iMissionID;			// 이벤트미션아이디
// UINT8			iMissionType;		// 이벤트미션타입
// int				iMissionFlag;		// 이벤트미션플래그
// int				iItemCnt;			// 보상용 DB아이템 정보 개수
// DBPCItem			stDBPCItem;			// 보상용 DB아이템 정보
// DBPCItem			stDBPCItem;			// 보상용 DB아이템 정보
// DBPCItem			stDBPCItem;			// 보상용 DB아이템 정보
// ...									// 보상용 DB아이템 정보 개수만큼
DEFINE_PACKET_PROC(EVENTMISSION_DS_RAISE)
{
	INSTANCE_ID		InstanceID = 0;
	UINT8			uiResult;
	int				iMissionID;
	UINT8			iMissionType;
	int				iMissionFlag;
	int				iItemCnt;
	DBPCItem		arrDBPCItem[MAX_EVENT_MISSION_ITEM];
	
	ZeroMemory(arrDBPCItem, sizeof(DBPCItem)*MAX_EVENT_MISSION_ITEM);

	GETVALUE(InstanceID);
	GETVALUE(uiResult);
	GETVALUE(iMissionID);
	GETVALUE(iMissionType);
	GETVALUE(iMissionFlag);
	GETVALUE(iItemCnt);
	for(int i=0; i<iItemCnt; i++)
	{
		GETDATA(&arrDBPCItem[i], sizeof(DBPCItem));
	}

	CPC *pPC = GetPCMgr()->Find(InstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(EVENTMISSION_DS_RAISE) -- if(!pPC)\n");
		SC_ERROR(szError);
		sprintf(szError, "    InstanceID = %d, uiResult = %d, iMissionID = %d \n", InstanceID, uiResult, iMissionID);
		SC_ERROR(szError);
		return;
	}

	CPCMain::Proc_EVENTMISSION_DS_RAISE(pPC, uiResult, iMissionID, iMissionType, iMissionFlag, iItemCnt, arrDBPCItem);
}
DEFINE_PACKET_END()
