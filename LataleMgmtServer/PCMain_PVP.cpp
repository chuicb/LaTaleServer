#include "StdAfx.h"
#include ".\pcmain.h"

#include "ServerMainThread.h"
#include "ServerManager.h"
#include "CPacketComposer.h"

#include "PVPInManager.h"
#include "PVPDivisionInfoList.h"


// PVP 등록 결과
//PVP_MG_REGIST,
// PVPWAIT			stActPVPWait;						// 요청자의 PVP대기자정보
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디
void CPCMain::SendPacket_PVP_MG_REGIST(CSessionContext* pSessionContext, PVPWAIT* pActPVPWait, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer objPacket(PVP_MG_REGIST);
	objPacket.PushBack(pActPVPWait, sizeof(PVPWAIT));
	objPacket.PushBack(ErrorID);
	SENDPACKET_PLAINTEXT(objPacket);
}

// PVP 등록 취소 결과
//PVP_MG_CANCEL,
// PVPWAIT			stActPVPWait;						// 요청자의 PVP대기자정보
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디
void CPCMain::SendPacket_PVP_MG_CANCEL(CSessionContext* pSessionContext, PVPWAIT* pActPVPWait, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer objPacket(PVP_MG_CANCEL);
	objPacket.PushBack(pActPVPWait, sizeof(PVPWAIT));
	objPacket.PushBack(ErrorID);
	SENDPACKET_PLAINTEXT(objPacket);
}

// PVP서버에 인던 생성 / 대기자 입장 예약(매칭이 되어서 PVP인던을 생성)
//PVP_MG_RESERVE,
// PVPIN			stPVPIn;							// PVP입장정보
// INT32			iMemberCnt;							// 대기자 수
// PVPWAIT			stPVPWait;							// PVP대기자정보
// ...
void CPCMain::SendPacket_PVP_MG_RESERVE(CSessionContext* pSessionContext, PVPIN* pPVPIn, STL_PVPWaitList* pPVPMemberList)
{
	CPacketComposer objPacket(PVP_MG_RESERVE);
	objPacket.PushBack(pPVPIn, sizeof(PVPIN));
	objPacket.PushBack((INT32)pPVPMemberList->size());
	for(STL_PVPWaitList_i it = pPVPMemberList->begin(); it != pPVPMemberList->end(); ++it)
	{
		objPacket.PushBack(&(*it), sizeof(PVPWAIT));
	}
	SENDPACKET_PLAINTEXT(objPacket);
}

// 매칭완료 / PVP방 생성후 대기자들에게 인던 입장 요청
//PVP_MG_IN,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디
// PVPIN			stPVPIn;							// PVP입장정보
void CPCMain::SendPacket_PVP_MG_IN(CSessionContext* pSessionContext, INSTANCE_ID ActPCIID, GLOBAL_STRING_ID ErrorID, PVPIN* pPVPIn)
{
	CPacketComposer objPacket(PVP_MG_IN);
	objPacket.PushBack(ActPCIID);
	objPacket.PushBack(ErrorID);
	if(0 == ErrorID) // 성공이면
	{
		objPacket.PushBack(pPVPIn, sizeof(PVPIN));
	}
	SENDPACKET_PLAINTEXT(objPacket);
}

// 대기자들에게 보내기
// 매칭완료 / PVP방 생성후 대기자들에게 인던 입장 요청
//PVP_MG_IN,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디
// PVPIN			stPVPIn;							// PVP입장정보
void CPCMain::SendPacket_PVP_MG_IN(INT32 iMemberCnt, PVPWAIT* pActPVPWait, GLOBAL_STRING_ID ErrorID, PVPIN* pPVPIn)
{
	for(int i=0; i<iMemberCnt; i++)
	{
		CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pActPVPWait[i].wServerID);
		if(pServerInfo)
		{
			SendPacket_PVP_MG_IN(pServerInfo->GetSocketContext(), pActPVPWait[i].PCIID, ErrorID, pPVPIn);
		}
	}
}

// 대기자들에게 보내기
// 매칭완료 / PVP방 생성후 대기자들에게 인던 입장 요청
//PVP_MG_IN,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디
// PVPIN			stPVPIn;							// PVP입장정보
void CPCMain::SendPacket_PVP_MG_IN(STL_PVPWaitList* pPVPMemberList, GLOBAL_STRING_ID ErrorID, PVPIN* pPVPIn)
{
	for(STL_PVPWaitList_i it = pPVPMemberList->begin(); it != pPVPMemberList->end(); ++it)
	{
		CServerInfo* pServerInfo = GetServerManager()->GetServerInfo((*it).wServerID);
		if(pServerInfo)
		{
			SendPacket_PVP_MG_IN(pServerInfo->GetSocketContext(), (*it).PCIID, ErrorID, pPVPIn);
		}
	}
}




////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.20 dhpark
// Note		: PVP 등록
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_PVP_GM_REGIST(CSessionContext* pSessionContext, PVPWAIT* pActPVPWait, UINT8 byPVPType, UINT32 uiPVPScale)
{
	GLOBAL_STRING_ID	ErrorID = 0;

	// 유효한 PVP서버가 없을경우 신청이 안되도록 처리
	UINT16 wBestPVPIndunServerID = GetServerManager()->GetBestPVPIndunServerID();
	if(0 == wBestPVPIndunServerID)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_PVP_GM_REGIST() -- if(0 == wBestPVPIndunServerID) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iCharID = %d, byPVPType = %d, uiPVPScale = %u \n", pActPVPWait->iCharID, byPVPType, uiPVPScale);
		SC_ERROR(szError);

		// 51000020: 더 이상 격투장을 생성 할 수 없습니다. 잠시 후 다시 시도해 주시기 바랍니다.
		ErrorID = 51000020;
		SendPacket_PVP_MG_REGIST(pSessionContext, pActPVPWait, ErrorID);
		return;
	}

	// 신청자리스트에 있는지 검사
	if(GetPVPWaitMgr()->FindRegist(pActPVPWait->iUserID))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_PVP_GM_REGIST() -- if(GetPVPWaitMgr()->FindRegist()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iUserID = %d, byPVPType = %d, uiPVPScale = %u \n", pActPVPWait->iUserID, byPVPType, uiPVPScale);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID; // 이미 등록되어있는 경우
		SendPacket_PVP_MG_REGIST(pSessionContext, pActPVPWait, ErrorID);
		return;
	}

	PVPREGIST stPVPRegist = {0,};
	stPVPRegist.byType = byPVPType;
	stPVPRegist.uiScale = uiPVPScale;
	stPVPRegist.stPVPWait = *pActPVPWait;

	// 신청자리스트에 추가
	if(!GetPVPWaitMgr()->AddRegist(stPVPRegist.stPVPWait.iUserID, stPVPRegist))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_PVP_GM_REGIST() -- if(!PVPWaitMgr()->AddRegist()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iUserID = %d, byPVPType = %d, uiPVPScale = %u \n", stPVPRegist.stPVPWait.iUserID, byPVPType, uiPVPScale);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID; // 있을수없음. 위에서 중복검사함.
		SendPacket_PVP_MG_REGIST(pSessionContext, pActPVPWait, ErrorID);
		return;
	}

	// 성공시 송신
	ErrorID = 0;
	SendPacket_PVP_MG_REGIST(pSessionContext, pActPVPWait, ErrorID);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.20 dhpark
// Note		: PVP 등록 취소
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_PVP_GM_CANCEL(CSessionContext* pSessionContext, PVPWAIT* pActPVPWait)
{
	GLOBAL_STRING_ID	ErrorID = 0;

	// 신청자리스트에서 삭제
	if(!GetPVPWaitMgr()->DeleteRegist(pActPVPWait->iUserID))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_PVP_GM_CANCEL() -- if(!PVPWaitMgr()->DeleteRegist()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iUserID = %d \n", pActPVPWait->iUserID);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID; // 있을수없음.
		SendPacket_PVP_MG_CANCEL(pSessionContext, pActPVPWait, ErrorID);
		return;
	}

	// 성공시 송신
	ErrorID = 0;
	SendPacket_PVP_MG_CANCEL(pSessionContext, pActPVPWait, ErrorID);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.21 dhpark
// Note		: PVP인던생성요청에 대한 결과
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_PVP_GM_RESERVE(CSessionContext* pSessionContext, PVPIN* pPVPInInfo, INT32 iMemberCnt, PVPWAIT* pActPVPWait, GLOBAL_STRING_ID ErrorID)
{
	CPVPIn* pPVPIn = GetPVPInMgr()->Find(pPVPInInfo->uiID);
	if(!pPVPIn)
	{
		// *** 치명적인 오류
		char szError[512] = {0,};
		sprintf(szError, "Proc_PVP_GM_RESERVE() -- if(!pPVPIn) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiID = %u \n", pPVPInInfo->uiID);
		SC_ERROR(szError);

		// 뽑힌 멤버들에게 에러송신
		SendPacket_PVP_MG_IN(iMemberCnt, pActPVPWait, DEFAULT_ERROR_ID, pPVPInInfo);
		return;
	}
	
	if(0 != ErrorID) // 결과가 실패면서 인던입장정보의 상태가 예약중이면 인던입장정보 삭제
	{
		if(PVPIN_STATUS_RESERVE == pPVPIn->GetStatus())
		{
			GetPVPInMgr()->Delete(pPVPInInfo->uiID);
		}
	}
	else // 결과가 성공이면서 인던입장정보의 상태가 예약중이면 생성완료상태로 수정
	{
		if(INDUNIN_STATUS_RESERVE == pPVPIn->GetStatus())
		{
			pPVPIn->SetStatus(PVPIN_STATUS_CREATE);
		}
	}

	// 결과송신
	SendPacket_PVP_MG_IN(iMemberCnt, pActPVPWait, ErrorID, pPVPInInfo);
}




///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.16 dhpark
// Note		: 매칭된 PVP대기자정보로 PVP인던 생성을 요청합니다.
///////////////////////////////////////////////////////////////////////////////
void CPCMain::RequestPVPIndun(UINT8 byPVPType, UINT32 uiPVPScale, STL_PVPWaitList* pPVPMemberList)
{
	GLOBAL_STRING_ID ErrorID = 0;

	// 랜덤하게 PVP인던LDT아이디 가져옴
	UINT32 uiRandomLDTID = GetPVPDivisionInfoList()->GetRandomPVPIndunLDTID(byPVPType);
	if(0 == uiRandomLDTID)
	{
		char szError[512] = {0,};
		sprintf(szError, "RequestPVPIndun() -- if(0 == uiRandomLDTID) \n");
		SC_ERROR(szError);
		sprintf(szError, "    byPVPType = %d, uiPVPScale = %u \n", byPVPType, uiPVPScale);
		SC_ERROR(szError);

		// 51000020: 더 이상 격투장을 생성 할 수 없습니다. 잠시 후 다시 시도해 주시기 바랍니다.
		ErrorID = 51000020;
		SendPacket_PVP_MG_IN(pPVPMemberList, ErrorID);
		return;
	}

	// 베스트PVP인던 검색
	UINT16 wBestPVPIndunServerID = GetServerManager()->GetBestPVPIndunServerID();
	if(0 == wBestPVPIndunServerID)
	{
		char szError[512] = {0,};
		sprintf(szError, "RequestPVPIndun() -- if(0 == wBestPVPIndunServerID) \n");
		SC_ERROR(szError);
		sprintf(szError, "    new failed... \n");
		SC_ERROR(szError);

		// 51000020: 더 이상 격투장을 생성 할 수 없습니다. 잠시 후 다시 시도해 주시기 바랍니다.
		ErrorID = 51000020;
		SendPacket_PVP_MG_IN(pPVPMemberList, ErrorID);
		return;
	}

	// 중복되지않는 인던아이디 생성
	CPVPIn* pPVPIn = GetPVPInMgr()->New();
	if(!pPVPIn)
	{
		char szError[512] = {0,};
		sprintf(szError, "RequestPVPIndun() -- if(!pPVPIn) \n");
		SC_ERROR(szError);
		sprintf(szError, "    new failed... \n");
		SC_ERROR(szError);

		// 51000020: 더 이상 격투장을 생성 할 수 없습니다. 잠시 후 다시 시도해 주시기 바랍니다.
		ErrorID = 51000020;
		SendPacket_PVP_MG_IN(pPVPMemberList, ErrorID);
		return;
	}

	PVPIN stPVPIn = {0,};
	stPVPIn.uiID = pPVPIn->GetID();
	stPVPIn.byType = byPVPType;
	stPVPIn.uiScale = uiPVPScale;
	stPVPIn.wServerID = wBestPVPIndunServerID;
	stPVPIn.uiLDTID = uiRandomLDTID;

	pPVPIn->SetData(&stPVPIn);

	// PVP인던입장정보추가
	if(!GetPVPInMgr()->Add(pPVPIn->GetID(), pPVPIn))
	{
		char szError[512] = {0,};
		sprintf(szError, "RequestPVPIndun() -- if(!GetPVPInMgr()->Add()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiID = %u \n", pPVPIn->GetID());
		SC_ERROR(szError);

		// 51000020: 더 이상 격투장을 생성 할 수 없습니다. 잠시 후 다시 시도해 주시기 바랍니다.
		ErrorID = 51000020;
		SendPacket_PVP_MG_IN(pPVPMemberList, ErrorID);
		return;
	}

	// PVP인던 생성 요청
	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(stPVPIn.wServerID);
	if(!pServerInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "RequestPVPIndun() -- if(!pServerInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    wBestServerID = %d \n", stPVPIn.wServerID);
		SC_ERROR(szError);

		// 51000020: 더 이상 격투장을 생성 할 수 없습니다. 잠시 후 다시 시도해 주시기 바랍니다.
		ErrorID = 51000020;
		SendPacket_PVP_MG_IN(pPVPMemberList, ErrorID);
		return;
	}

	// 예약요청
	SendPacket_PVP_MG_RESERVE(pServerInfo->GetSocketContext(), &stPVPIn, pPVPMemberList);
}

