// // LataleWorkerThread4MGMT_proc.cpp

#include "stdafx.h"
#include "ServerMainThread.h"
#include "FunctionDebugger.h"
#include "ServerManager.h"

#include "CPacketComposer.h"
#include "SessionManager2.h"

#ifdef _AS_SUPPORTED
	#include "ConnectorMS2AS.h"	
	extern CConnectorMS2AS g_ConnectorMS2AS;
#endif

#include "PCMain.h"
#include "PVPInManager.h"


// PVP 등록
//PVP_GM_REGIST = PI_SS_PVP,
// PVPWAIT			stActPVPWait;						// 요청자의 PVP대기자정보
// UINT8			byPVPType;							// (1:FDEATH, 2:FTIME, 3:PDEATH, 4:PTIME, 5:GDEATH, 6:GTIME)
// UINT32			uiPVPScale;							// 몇인용인지. (1:2인용, 2:4인용, 4:6인용, 8:8인용)
DEFINE_PACKET_PROC(PVP_GM_REGIST)
{
	PVPWAIT			stActPVPWait;						// 요청자의 PVP대기자정보
	UINT8			byPVPType;							// (1:FDEATH, 2:FTIME, 3:PDEATH, 4:PTIME, 5:GDEATH, 6:GTIME)
	UINT32			uiPVPScale;							// 몇인용인지. (1:2인용, 2:4인용, 4:6인용, 8:8인용)

	GETDATA(&stActPVPWait, sizeof(PVPWAIT));
	GETVALUE(byPVPType);
	GETVALUE(uiPVPScale);

	CPCMain::Proc_PVP_GM_REGIST(pSessionContext, &stActPVPWait, byPVPType, uiPVPScale);
}
DEFINE_PACKET_END()

// PVP 등록 취소
//PVP_GM_CANCEL,
// PVPWAIT			stActPVPWait;						// 요청자의 PVP대기자정보
DEFINE_PACKET_PROC(PVP_GM_CANCEL)
{
	PVPWAIT			stActPVPWait;						// 요청자의 PVP대기자정보

	GETDATA(&stActPVPWait, sizeof(PVPWAIT));

	CPCMain::Proc_PVP_GM_CANCEL(pSessionContext, &stActPVPWait);
}
DEFINE_PACKET_END()

// PVP서버에 인던 생성 / 대기자 입장 예약 결과
//PVP_GM_RESERVE,
// PVPIN			stPVPIn;							// PVP입장정보
// INT32			iMemberCnt;							// 대기자 수
// PVPWAIT			stPVPWait;							// PVP대기자정보
// ...
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디
DEFINE_PACKET_PROC(PVP_GM_RESERVE)
{
	PVPIN				stPVPIn;							// PVP입장정보
	INT32				iMemberCnt;							// 대기자 수
	PVPWAIT				arrPVPWait[PVP_MAX_ROOMUSER];		// PVP대기자정보
	GLOBAL_STRING_ID	ErrorID;							// 에러아이디

	memset(&stPVPIn, 0, sizeof(PVPIN));
	memset(arrPVPWait, 0, sizeof(PVPWAIT)*PVP_MAX_ROOMUSER);

	GETDATA(&stPVPIn, sizeof(PVPIN));
	GETVALUE(iMemberCnt);
	for(int i=0; i<iMemberCnt; i++)
	{
		GETDATA(&arrPVPWait[i], sizeof(PVPWAIT));
	}
	GETVALUE(ErrorID);

	CPCMain::Proc_PVP_GM_RESERVE(pSessionContext, &stPVPIn, iMemberCnt, arrPVPWait, ErrorID);
}
DEFINE_PACKET_END()

// PVP방파괴통보
//PVP_GM_DESTROY,
// UINT32			uiIndunID;							// PVP방 인스턴트 아이디
DEFINE_PACKET_PROC(PVP_GM_DESTROY)
{
	UINT32				uiIndunID;							// 인던아이디

	GETVALUE(uiIndunID);

	CPVPIn* pPVPIn = GetPVPInMgr()->Find(uiIndunID);
	if(!pPVPIn)
	{
		// *** 치명적인 오류
		char szError[512] = {0,};
		sprintf(szError, "PVP_GM_DESTROY -- if(!pPVPIn) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiID = %u \n", uiIndunID);
		SC_ERROR(szError);
		return;
	}

	// 파괴되는 인던의 정보를 로그로 남깁니다. 임시코드
	{
		char szError[512] = {0,};
		sprintf(szError, "PVP_GM_DESTROY -- Log \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiID = %u, uiLDTID = %u, byType = %d, uiScale = %u \n", uiIndunID, pPVPIn->GetData()->uiLDTID, pPVPIn->GetData()->byType, pPVPIn->GetData()->uiScale);
		SC_ERROR(szError);
		sprintf(szError, "    wServerID = %d \n", pPVPIn->GetData()->wServerID);
		SC_ERROR(szError);
	}

	GetPVPInMgr()->Delete(uiIndunID);
}
DEFINE_PACKET_END()