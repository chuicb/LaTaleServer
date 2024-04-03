#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"
#include "pcmain.h"

#include "ConnectorGS2MS.h"
extern CConnectorGS2MS g_Connector2MS;

#include "../LataleGameLogic/PVPIndunInfoList.h"
#include "../LataleGameLogic/PVPIndunManager.h"
#include "../LataleGameLogic/SoloPVPIndun.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern WORLD_ID		g_WorldID;
extern SERVER_ID	g_ServerID;
extern int			g_iServerType;

// PVP 등록
//PVP_GM_REGIST = PI_SS_PVP,
// PVPWAIT			stActPVPWait;						// 요청자의 PVP대기자정보
// UINT8			byPVPType;							// (1:FDEATH, 2:FTIME, 3:PDEATH, 4:PTIME, 5:GDEATH, 6:GTIME)
// UINT32			uiPVPScale;							// 몇인용인지. (1:2인용, 2:4인용, 4:6인용, 8:8인용)
void CPCMain::SendPacket_PVP_GM_REGIST(CPC* pPC, PVPWAIT* pPVPWait, UINT8 byPVPType, UINT32 uiPVPScale)
{
	CPacketComposer packet(PVP_GM_REGIST);
	packet.PushBack(pPVPWait, sizeof(PVPWAIT));
	packet.PushBack(byPVPType);
	packet.PushBack(uiPVPScale);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// PVP 등록 결과
//PVP_SC_REGIST,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디
void CPCMain::SendPacket_PVP_SC_REGIST(CPC* pPC, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer packet(PVP_SC_REGIST);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	SENDPACKET2(pPC, packet);
}

// PVP 등록 취소
//PVP_GM_CANCEL,
// PVPWAIT			stActPVPWait;						// 요청자의 PVP대기자정보
void CPCMain::SendPacket_PVP_GM_CANCEL(CPC* pPC, PVPWAIT* pPVPWait)
{
	CPacketComposer packet(PVP_GM_CANCEL);
	packet.PushBack(pPVPWait, sizeof(PVPWAIT));
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// PVP 등록 취소 결과
//PVP_SC_CANCEL,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디
void CPCMain::SendPacket_PVP_SC_CANCEL(CPC* pPC, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer packet(PVP_SC_CANCEL);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	SENDPACKET2(pPC, packet);
}

// PVP서버에 인던 생성 / 대기자 입장 예약 결과
//PVP_GM_RESERVE,
// PVPIN			stPVPIn;							// PVP입장정보
// INT32			iMemberCnt;							// 대기자 수
// PVPWAIT			stPVPWait;							// PVP대기자정보
// ...
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디
void CPCMain::SendPacket_PVP_GM_RESERVE(PVPIN* pPVPIn, INT32 iMemberCnt, PVPWAIT* pPVPWait, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer packet(PVP_GM_RESERVE);
	packet.PushBack(pPVPIn, sizeof(PVPIN));
	packet.PushBack(iMemberCnt);
	for(int i=0; i<iMemberCnt; i++)
	{
		packet.PushBack(&pPVPWait[i], sizeof(PVPWAIT));
	}
	packet.PushBack(ErrorID);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// PVP 입장 결과(서버에서 매칭이 되면 보내줌)
//PVP_SC_IN,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디
// UINT32			uiIndunID;							// PVP방 인스턴트 아이디
// UINT16			wServerID;							// 인던 서버아이디
void CPCMain::SendPacket_PVP_SC_IN(CPC* pPC, GLOBAL_STRING_ID ErrorID, UINT32 uiIndunID, UINT16 wServerID)
{
	CPacketComposer packet(PVP_SC_IN);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	if(0 == ErrorID) // 성공이면
	{
		packet.PushBack(uiIndunID);
		packet.PushBack(wServerID);

		// (2008-05-29) - hoony
		SendPacket_MGMT_GM_BOOKING(pPC, wServerID);
	}
	SENDPACKET2(pPC, packet);
}

// PVP방파괴통보
//PVP_GM_DESTROY,
// UINT32			uiIndunID;							// PVP방 인스턴트 아이디
void CPCMain::SendPacket_PVP_GM_DESTROY(UINT32 uiIndunID)
{
	CPacketComposer packet(PVP_GM_DESTROY);
	packet.PushBack(uiIndunID);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 입장시 대기자들의 로딩상태를 알려줌(1명 로딩완료시마다 모든 대기자에게 송신)
//PVP_SC_LOADSTATUS,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// INT32			iMemberCnt;							// 대기자수
// PVPLOADSTATUS	stPVPLoadStatus;					// 대기자의 PVP로드상태
// ...
void CPCMain::SendPacket_PVP_SC_LOADSTATUS(CPC* pPC, INT32 iMemberCnt, PVPLOADSTATUS* pPVPLoadStatus)
{
	CPacketComposer packet(PVP_SC_LOADSTATUS);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(iMemberCnt);
	for(int i=0; i<iMemberCnt; i++)
	{
		packet.PushBack(&pPVPLoadStatus[i], sizeof(PVPLOADSTATUS));
	}
	SENDPACKET2(pPC, packet);
}

// 입장시 대기자들에게 PVP가 시작되었다고 알려줌
//PVP_SC_START,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// UINT32			uiLDTID;							// PVP LDT 아이디
void CPCMain::SendPacket_PVP_SC_START(CPC* pPC, UINT32 uiLDTID)
{
	CPacketComposer packet(PVP_SC_START);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(uiLDTID);
	SENDPACKET2(pPC, packet);
}

// 입장시 대기자들에게 PVP가 시작되었다고 알려줌. 복수처리
//PVP_SC_START,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// UINT32			uiLDTID;							// PVP LDT 아이디
void CPCMain::SendPacket_PVP_SC_START(STL_PVPIndunMemberList* pPVPIndunMemberList, UINT32 uiLDTID)
{
	CPC* pSendPC = NULL;
	INSTANCE_ID SendPCIID = 0;
	for(STL_PVPIndunMemberList_i it = pPVPIndunMemberList->begin(); it != pPVPIndunMemberList->end(); ++it)
	{
		SendPCIID = ((*it).second);
		pSendPC = GetPCMgr()->Find(SendPCIID);
		CLTAutoPtr<CPC> apSendPC(pSendPC);
		if(!pSendPC) continue;
		
		// 로딩상태 송신
		SendPacket_PVP_SC_START(pSendPC, uiLDTID);
	}
}

// PVP 퇴장요청 결과
//PVP_SC_OUT,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
void CPCMain::SendPacket_PVP_SC_OUT(CPC* pPC)
{
	CPacketComposer packet(PVP_SC_OUT);
	packet.PushBack(pPC->GetGUID());
	SENDPACKET2(pPC, packet);
}

// PVP성적을 송신합니다.
//PVP_SC_RANK,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// INT32			iMemberCnt;							// 대기자수
// PVPRANK			stPVPRank;							// 대기자의 PVP순위정보
// ...
void CPCMain::SendPacket_PVP_SC_RANK(CPC* pPC, INT32 iMemberCnt, PVPRANK* pPVPRank)
{
	CPacketComposer packet(PVP_SC_RANK);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(iMemberCnt);
	for(int i=0; i<iMemberCnt; i++)
	{
		packet.PushBack(&pPVPRank[i], sizeof(PVPRANK));
	}
	SENDPACKET2(pPC, packet);
}

// PVP성적을 송신합니다. 복수처리
//PVP_SC_RANK,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// INT32			iMemberCnt;							// 대기자수
// PVPRANK			stPVPRank;							// 대기자의 PVP순위정보
// ...
void CPCMain::SendPacket_PVP_SC_RANK(STL_PVPIndunMemberList* pPVPIndunMemberList, INT32 iMemberCnt, PVPRANK* pPVPRank)
{
	CPC* pSendPC = NULL;
	INSTANCE_ID SendPCIID = 0;
	for(STL_PVPIndunMemberList_i it = pPVPIndunMemberList->begin(); it != pPVPIndunMemberList->end(); ++it)
	{
		SendPCIID = ((*it).second);
		pSendPC = GetPCMgr()->Find(SendPCIID);
		CLTAutoPtr<CPC> apSendPC(pSendPC);
		if(!pSendPC) continue;
		
		// 로딩상태 송신
		SendPacket_PVP_SC_RANK(pSendPC, iMemberCnt, pPVPRank);
	}
}

// PVP종료를 송신합니다.
//PVP_SC_FINISH,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// INT32			iMemberCnt;							// 대기자수
// PVPRANK			stPVPRank;							// 대기자의 PVP순위정보
// ...
void CPCMain::SendPacket_PVP_SC_FINISH(CPC* pPC, INT32 iMemberCnt, PVPRANK* pPVPRank)
{
	CPacketComposer packet(PVP_SC_FINISH);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(iMemberCnt);
	for(int i=0; i<iMemberCnt; i++)
	{
		packet.PushBack(&pPVPRank[i], sizeof(PVPRANK));
	}
	SENDPACKET2(pPC, packet);
}

// PVP종료를 송신합니다. 복수처리
//PVP_SC_FINISH,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// INT32			iMemberCnt;							// 대기자수
// PVPRANK			stPVPRank;							// 대기자의 PVP순위정보
// ...
void CPCMain::SendPacket_PVP_SC_FINISH(STL_PVPIndunMemberList* pPVPIndunMemberList, INT32 iMemberCnt, PVPRANK* pPVPRank)
{
	CPC* pSendPC = NULL;
	INSTANCE_ID SendPCIID = 0;
	for(STL_PVPIndunMemberList_i it = pPVPIndunMemberList->begin(); it != pPVPIndunMemberList->end(); ++it)
	{
		SendPCIID = ((*it).second);
		pSendPC = GetPCMgr()->Find(SendPCIID);
		CLTAutoPtr<CPC> apSendPC(pSendPC);
		if(!pSendPC) continue;
		
		// 로딩상태 송신
		SendPacket_PVP_SC_FINISH(pSendPC, iMemberCnt, pPVPRank);
	}
}

// PVP결과 저장(DB). 복수처리
//PVP_SD_FINISH,
// CHARID			CharID;								// PC의 DB키
// PVP_STATUS		stPVPStatus;						// PC의 PVP정보
void CPCMain::SendPacket_PVP_SD_FINISH(STL_PVPIndunMemberList* pPVPIndunMemberList)
{
	CPC* pSendPC = NULL;
	INSTANCE_ID SendPCIID = 0;
	for(STL_PVPIndunMemberList_i it = pPVPIndunMemberList->begin(); it != pPVPIndunMemberList->end(); ++it)
	{
		SendPCIID = ((*it).second);
		pSendPC = GetPCMgr()->Find(SendPCIID);
		CLTAutoPtr<CPC> apSendPC(pSendPC);
		if(!pSendPC) continue;
		
		// 로딩상태 송신
		SendPacket_PVP_SD_FINISH(pSendPC, &pSendPC->GetPVPStat());
	}
}

// PVP결과 저장(DB)
//PVP_SD_FINISH,
// CHARID			CharID;								// PC의 DB키
// PVP_STATUS		stPVPStatus;						// PC의 PVP정보
void CPCMain::SendPacket_PVP_SD_FINISH(CPC* pPC, PVP_STATUS* pPVP_Status)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(PVP_SD_FINISH);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(pPVP_Status, sizeof(PVP_STATUS));
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}


////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.15 dhpark
// Note		: PVP 등록
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_PVP_CS_REGIST(CPC *pActPC, UINT8 byPVPType, UINT32 uiPVPScale)
{
	// 상태 검사(Act)
	if(!pActPC->CheckDoing(DOING_CUTIN))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_PVP_CS_REGIST() -- if(!pActPC->CheckDoing(DOING_CUTIN))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);

		SendPacket_PVP_SC_REGIST(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 블록중인지 검사
	if(pActPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_PVP_CS_REGIST() -- if(pActPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->IsBlock());
		SC_ERROR(szError);
		
		SendPacket_PVP_SC_REGIST(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 죽었는지 검사
	if(pActPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_PVP_CS_REGIST() -- if(pActPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);
		
		SendPacket_PVP_SC_REGIST(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 전투중인지 검사(전투중에는 인던입장불가). 전투중에 컷인상태로 들어갈수없지만 
	if(pActPC->IsSetCounter(MASK(BATTLE))) 
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_PVP_CS_REGIST() -- if(pActPC->IsSetCounter(STATUS_BATTLE)) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);
		
		SendPacket_PVP_SC_REGIST(pActPC, DEFAULT_ERROR_FAIL_BY_BATTLE);
		return;
	}

	// byPVPType 검사
	if(PVP_TYPE_NONE >= byPVPType || PVP_TYPE_MAX <= byPVPType)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_PVP_CS_REGIST() -- if(PVP_TYPE_NONE >= byPVPType || PVP_TYPE_MAX <= byPVPType) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], byPVPType = %d \n", pActPC->GetName(), pActPC->GetCharID(), byPVPType);
		SC_ERROR(szError);

		SendPacket_PVP_SC_REGIST(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// uiPVPScale 검사(1가지 타입이라도 신청해야함)
	if(PVP_SCALE_NONE == uiPVPScale)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_PVP_CS_REGIST() -- if(PVP_SCALE_NONE == uiPVPScale) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiPVPScale = %d \n", pActPC->GetName(), pActPC->GetCharID(), uiPVPScale);
		SC_ERROR(szError);

		SendPacket_PVP_SC_REGIST(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 탈영병디버프검사.
	INT32 iEffectID = GET_GLOBAL_VALUE(LOGIC_VALUE_PVP_ESCAPE);
	if(0 != iEffectID)
	{
		if(pActPC->GetEffectHandler().CheckHaveEffect(iEffectID))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_PVP_CS_REGIST() -- if(pActPC->GetEffectHandler().CheckHaveEffect()) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiPVPScale = %d, iEffectID = %d \n", pActPC->GetName(), pActPC->GetCharID(), uiPVPScale, iEffectID);
			SC_ERROR(szError);

			// 51000018 : 도망자 버프를 가진 사람은 신청이 불가능 합니다. 잠시 후 다시 시도하여 주시기 바랍니다.
			SendPacket_PVP_SC_REGIST(pActPC, 51000018);
			return;
		}
	}

	// PVP 대기자정보 구성
	PVPWAIT stPVPWait;
	memset(&stPVPWait, 0, sizeof(PVPWAIT));
	stPVPWait.iCharID = pActPC->GetCharID();
	stPVPWait.iUserID = pActPC->GetUserID();
	stPVPWait.wWorldID = (UINT16)g_WorldID;
	stPVPWait.wServerID = (UINT16)g_ServerID;
	stPVPWait.PCIID = pActPC->GetID();
	strcpy(stPVPWait.szCharName, pActPC->GetName());
	stPVPWait.wLv = pActPC->GetLevel();

	// PVP 등록 요청
	SendPacket_PVP_GM_REGIST(pActPC, &stPVPWait, byPVPType, uiPVPScale); // MS에 송신
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.15 dhpark
// Note		: PVP 등록 취소
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_PVP_CS_CANCEL(CPC *pActPC)
{
	// 죽었는지 검사
	if(pActPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_PVP_CS_CANCEL() -- if(pActPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);
		
		SendPacket_PVP_SC_CANCEL(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// PVP 대기자정보 구성
	PVPWAIT stPVPWait;
	memset(&stPVPWait, 0, sizeof(PVPWAIT));
	stPVPWait.iCharID = pActPC->GetCharID();
	stPVPWait.iUserID = pActPC->GetUserID();
	stPVPWait.wWorldID = (UINT16)g_WorldID;
	stPVPWait.wServerID = (UINT16)g_ServerID;
	stPVPWait.PCIID = pActPC->GetID();
	strcpy(stPVPWait.szCharName, pActPC->GetName());
	stPVPWait.wLv = pActPC->GetLevel();

	// PVP 등록 취소 요청
	SendPacket_PVP_GM_CANCEL(pActPC, &stPVPWait); // MS에 송신
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.22 dhpark
// Note		: PVP 퇴장요청
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_PVP_CS_OUT(CPC *pActPC)
{
	CPVPIndun* pPVPIndun = GetPVPIndunMgr()->Find(pActPC->GetIndunID());
	if(!pPVPIndun)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_PVP_CS_OUT() -- if(!pPVPIndun) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiPVPIndunID = %u \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetIndunID());
		SC_ERROR(szError);
		return;
	}

	PVPINDUNINFO* pPVPIndunInfo = GetPVPIndunInfoList()->Find(pPVPIndun->GetLDTID());
	if(!pPVPIndunInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_PVP_CS_OUT() -- if(!pPVPIndunInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiPVPIndunLDTID = %u \n", pActPC->GetName(), pActPC->GetCharID(), pPVPIndun->GetLDTID());
		SC_ERROR(szError);
		return;
	}

	// PVP인던의 OutPos의 정보로 설정
	pActPC->SetStageID(pPVPIndunInfo->stOutPos.iStageID);
	pActPC->SetMapGroupID(pPVPIndunInfo->stOutPos.iMapGroupID);

	LT_POSITION	posInfo 	= {0,};
	posInfo.fPosX			= pPVPIndunInfo->stOutPos.fPosX;
	posInfo.fPosY			= pPVPIndunInfo->stOutPos.fPosY;				
	posInfo.fVelocityX		= 0.f;				
	posInfo.fVelocityY		= 0.f;				
	posInfo.fAccelX			= 0.f;				
	posInfo.fAccelY			= 0.f;				
	posInfo.eFacing			= pActPC->GetFacing();
	posInfo.bgStandLayer	= BG_ID_LAYER_NULL;	
	posInfo.bKnockBack		= false;
	posInfo.fKnockTime		= 0.0f;
	posInfo.fKnockVelocityX = 0.0f;
	posInfo.fKnockVelocityY = 0.0f;

	pActPC->SetPosInfo(posInfo);

	PCSTATUS_POS stPos;
	pActPC->MakePos(&stPos);
#ifndef __ADD_CHATROOM
	SendPacket_PCSTATUS_SD_POS(pActPC->GetCharID(), &stPos); // Send To DB
#else
	SendPacket_PCSTATUS_SD_PREVIOUS_POS(pActPC, &stPos); // Send To DB
#endif

	// 성공송신
	SendPacket_PVP_SC_OUT(pActPC);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.29 dhpark
// Note		: PVP 결과 저장
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_PVP_SD_FINISH(CHARID CharID, PVP_STATUS* pPVP_Status)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		SC_ERROR("Proc_PVP_SD_FINISH() -- if(!pGameDB)\n");
		assert(pGameDB);
		return;
	}

	if(!pGameDB->Ex_PVP_Finish(CharID, pPVP_Status))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_PVP_SD_FINISH() -- if(!pGameDB->Ex_PVP_Finish())\n");
		SC_ERROR(szError);
	}
}



////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.20 dhpark
// Note		: PVP인던생성
////////////////////////////////////////////////////////////////////////////////
CPVPIndun* CPCMain::CreatePVPIndun(PVPIN* pPVPIn)
{
	if(!pPVPIn) return NULL;

	CPVPIndun* pPVPIndun = NULL;
	PVPINDUNINFO* pPVPIndunInfo = GetPVPIndunInfoList()->Find(pPVPIn->uiLDTID);
	if(!pPVPIndunInfo) return NULL;

	if(PVP_TYPE_FTIME == pPVPIn->byType)
	{
		CSoloPVPIndun* pSoloPVPIndun = new CSoloPVPIndun;
#ifdef __ADD_INDUN_DESTROY_TIME
		pSoloPVPIndun->Init(pPVPIn, (UINT16)pPVPIndunInfo->iStageID, pPVPIndunInfo->iDestroyTime);
#else
		pSoloPVPIndun->Init(pPVPIn, (UINT16)pPVPIndunInfo->iStageID);
#endif
		pSoloPVPIndun->SetPlayTime(pPVPIndunInfo->iValueForWin); // 시간제 PVP이므로 플레이시간설정. 다른 타입이 나오면 각타입에 맞게 설정해야함.
		pSoloPVPIndun->SetAlarmTime(pPVPIndunInfo->iAlarmTime);
		pPVPIndun = (CPVPIndun*)pSoloPVPIndun;
	}
	else
	{
		pPVPIndun = NULL;
	}

	return pPVPIndun;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.22 dhpark
// Note		: PVP서버입장시처리
//			: 같은방의 유저들의 로딩상태를 알려줍니다.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::EnterPVPServer(CPC* pPC)
{
	CPVPIndun* pPVPIndun = GetPVPIndunMgr()->Find(pPC->GetIndunID());
	if(!pPVPIndun)
	{
		char szError[512] = {0,};
		sprintf(szError, "EnterPVPServer() -- if(!pPVPIndun) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiPVPIndunID = %u \n", pPC->GetName(), pPC->GetCharID(), pPC->GetIndunID());
		SC_ERROR(szError);
		return;
	}

	// 자신의 상태를 로딩완료상태로 변경합니다.
	pPVPIndun->SetLoadStatus(pPC->GetCharID(), (UINT8)PVPLOADSTATUS_STATUS_LOAD);

	// 유저들의 로딩상태를 가져옵니다.
	INT32 iMemberCnt = 0;
	PVPLOADSTATUS arrPVPLoadStatus[PVP_MAX_ROOMUSER] = {0,};
	pPVPIndun->GetLoadStatusList(&iMemberCnt, arrPVPLoadStatus);

	// 로딩이 완료된 유저들에게 로딩상태정보를 송신
	CPC* pSendPC = NULL;
	INSTANCE_ID SendPCIID = 0;
	PVPSTATUS stPVPStatus = {0,};
	for(STL_PVPStatusList_i it = pPVPIndun->GetPVPStatusList()->begin(); it != pPVPIndun->GetPVPStatusList()->end(); ++it)
	{
		stPVPStatus = ((*it).second);
		if(PVPLOADSTATUS_STATUS_LOAD == stPVPStatus.byStatus)
		{
			SendPCIID = pPVPIndun->FindMember(stPVPStatus.iCharID);
			pSendPC = GetPCMgr()->Find(SendPCIID);
			CLTAutoPtr<CPC> apSendPC(pSendPC);
			if(!pSendPC) continue;
			
			// 로딩상태 송신
			SendPacket_PVP_SC_LOADSTATUS(pSendPC, iMemberCnt, arrPVPLoadStatus);
		}
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.26 dhpark
// Note		: PVP시작위치중 랜덤하게 한곳의 위치정보를 반환합니다.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::GetPVPRandomPos(CPC* pPC, PVPINDUN_POS* pPVPIndunPos)
{
	CPVPIndun* pPVPIndun = GetPVPIndunMgr()->Find(pPC->GetIndunID());
	if(!pPVPIndun)
	{
		char szError[512] = {0,};
		sprintf(szError, "GetPVPRandomPos() -- if(!pPVPIndun) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiPVPIndunID = %u \n", pPC->GetName(), pPC->GetCharID(), pPC->GetIndunID());
		SC_ERROR(szError);
		return;
	}

	PVPINDUNINFO* pPVPIndunInfo = GetPVPIndunInfoList()->Find(pPVPIndun->GetLDTID());
	if(!pPVPIndunInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "GetPVPRandomPos() -- if(!pPVPIndunInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiPVPIndunID = %u, uiPVPIndunLDTID = %u \n", pPC->GetName(), pPC->GetCharID(), pPC->GetIndunID(), pPVPIndun->GetLDTID());
		SC_ERROR(szError);
		return;
	}

	INT32 iIndex = pPVPIndun->GetRandomPosIndex();
	if(0 > iIndex || PVP_MAX_STARTPOS <= iIndex)
	{
		char szError[512] = {0,};
		sprintf(szError, "GetPVPRandomPos() -- if(0 > iIndex || PVP_MAX_STARTPOS <= iIndex) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiPVPIndunID = %u, uiPVPIndunLDTID = %u \n", pPC->GetName(), pPC->GetCharID(), pPC->GetIndunID(), pPVPIndun->GetLDTID());
		SC_ERROR(szError);
		return;
	}
	*pPVPIndunPos = pPVPIndunInfo->arrInPos[iIndex];
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.26 dhpark
// Note		: 적에게 피해을 입힌양(데미지)를 추가합니다.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::AddPVPDamage(CPC* pPC, INT32 iDamage)
{
	CPVPIndun* pPVPIndun = GetPVPIndunMgr()->Find(pPC->GetIndunID());
	if(!pPVPIndun)
	{
		char szError[512] = {0,};
		sprintf(szError, "AddPVPDamage() -- if(!pPVPIndun) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiPVPIndunID = %u \n", pPC->GetName(), pPC->GetCharID(), pPC->GetIndunID());
		SC_ERROR(szError);
		return;
	}

	pPVPIndun->AddDamage(pPC->GetCharID(), iDamage);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.26 dhpark
// Note		: 적을 죽인수를 추가합니다.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::AddPVPKillCnt(CPC* pPC)
{
	CPVPIndun* pPVPIndun = GetPVPIndunMgr()->Find(pPC->GetIndunID());
	if(!pPVPIndun)
	{
		char szError[512] = {0,};
		sprintf(szError, "AddPVPKillCnt() -- if(!pPVPIndun) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiPVPIndunID = %u \n", pPC->GetName(), pPC->GetCharID(), pPC->GetIndunID());
		SC_ERROR(szError);
		return;
	}

	pPVPIndun->AddKillCnt(pPC->GetCharID());
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.26 dhpark
// Note		: 적에게 죽은수를 추가합니다.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::AddPVPDeathCnt(CPC* pPC)
{
	CPVPIndun* pPVPIndun = GetPVPIndunMgr()->Find(pPC->GetIndunID());
	if(!pPVPIndun)
	{
		char szError[512] = {0,};
		sprintf(szError, "AddPVPDeathCnt() -- if(!pPVPIndun) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiPVPIndunID = %u \n", pPC->GetName(), pPC->GetCharID(), pPC->GetIndunID());
		SC_ERROR(szError);
		return;
	}

	pPVPIndun->AddDeathCnt(pPC->GetCharID());
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.28 dhpark
// Note		: 포인트/명예점수를 각 PC에게 추가
///////////////////////////////////////////////////////////////////////////////
void CPCMain::AddPVPResult(INT32 iMemberCnt, PVPRANK* pPVPRank)
{
	CPC* pPC = NULL;
	for(int i=0; i<iMemberCnt; i++)
	{
		if(0 >= pPVPRank[i].iPVPPoint) continue; // 이것으로 감소는 불가능하게 막음. 감소되어야하면 삭제요망
		pPC = GetPCMgr()->FindByCharID(pPVPRank[i].iCharID);
		CLTAutoPtr<CPC> apPC(pPC);
		if(!pPC) continue;
		
		pPC->AddPVPPointWithFactor(pPVPRank[i].iPVPPoint);
		pPC->AddPVPGloryWithFactor(pPVPRank[i].iPVPPoint);
	}
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.12.17 dhpark
// Note		: PVP종료시점에 죽어있는 유저를 부활시킵니다.(부활페널티방지)
///////////////////////////////////////////////////////////////////////////////
void CPCMain::Revival(STL_PVPIndunMemberList* pPVPIndunMemberList)
{
	CPC* pSendPC = NULL;
	INSTANCE_ID SendPCIID = 0;
	for(STL_PVPIndunMemberList_i it = pPVPIndunMemberList->begin(); it != pPVPIndunMemberList->end(); ++it)
	{
		SendPCIID = ((*it).second);
		pSendPC = GetPCMgr()->Find(SendPCIID);
		CLTAutoPtr<CPC> apSendPC(pSendPC);
		if(!pSendPC) continue;
		if(!pSendPC->IsDead()) continue;
		
		// PVP부활
		Revival(pSendPC);
	}
}
