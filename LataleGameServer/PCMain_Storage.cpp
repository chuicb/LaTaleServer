#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"

#include "pcmain.h"
#include "LataleGameServerDefines.h"

#include "./NPCManager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// 창고에 게임머니 보관하기
// STORAGE_SC_INMONEY,
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// UINT64			uiMoney;		// 변경후 아바타가 가지고 있는 금액
// UINT64			uiStorageMoney;	// 변경후 창고에 저장된 금액
void CPCMain::SendPacket_STORAGE_SC_INMONEY(CPC* pPC, UINT64 uiMoney, UINT64 uiStorageMoney)
{
	CPacketComposer objPacket(STORAGE_SC_INMONEY);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(uiMoney);
	objPacket.PushBack(uiStorageMoney);
	SENDPACKET2(pPC, objPacket);
}

// 창고에서 게임머니 가져오기
// STORAGE_SC_OUTMONEY,
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// UINT64			uiMoney;		// 변경후 아바타가 가지고 있는 금액
// UINT64			uiStorageMoney;	// 변경후 창고에 저장된 금액
void CPCMain::SendPacket_STORAGE_SC_OUTMONEY(CPC* pPC, UINT64 uiMoney, UINT64 uiStorageMoney)
{
	CPacketComposer objPacket(STORAGE_SC_OUTMONEY);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(uiMoney);
	objPacket.PushBack(uiStorageMoney);
	SENDPACKET2(pPC, objPacket);
}

// 창고의 변경된 돈 저장(DB)
// STORAGE_SD_MONEY,
// USERID			UserID;			// User의 DB키
// CHARID			CharID;			// PC의 DB키
// UINT64			uiMoney;		// 변경후 아바타가 가지고 있는 금액
// UINT64			uiStorageMoney;	// 변경후 창고에 저장된 금액
void CPCMain::SendPacket_STORAGE_SD_MONEY(CPC* pPC, UINT64 uiMoney, UINT64 uiStorageMoney)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(STORAGE_SD_MONEY);
	pMsg->PushBack(pPC->GetUserID());
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(uiMoney);
	pMsg->PushBack(uiStorageMoney);
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.07.18 dhpark
// Note		: 창고에 돈을 저장
// Update	: 2005.08.03 dhpark
// Note		: 로그를 파일로 남기는 기능 추가
// Update	: 2005.09.28 dhpark
// Note		: 실시간 DB저장 기능 추가(트랜잭션 포함). Item파일에서 Storage파일로 분리
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_STORAGE_CS_INMONEY(CPC *pPC, __int64 iMoney)
{
	// 상태 검사
	if(!pPC->CheckDoing(DOING_CUTIN))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_STORAGE_CS_INMONEY() -- if(!pPC->CheckDoing(DOING_CUTIN))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 블록중인지 검사
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_STORAGE_CS_INMONEY() -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 죽었는지 검사
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_STORAGE_CS_INMONEY() -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	if(iMoney < 1 || iMoney > MAX_MONEY || pPC->GetMoney() < iMoney || pPC->GetStorageMoney() + iMoney > MAX_MONEY)
	{
		// 해킹가능성높음(클라이언트를 메모리수정툴로 조작했을 경우 등등).
		char szError[512] = {0,};
		sprintf(szError, "Proc_STORAGE_CS_INMONEY() -- if(iMoney < 1 || iMoney > MAX_MONEY || pPC->GetMoney() < iMoney || pPC->GetStorageMoney() + iMoney > MAX_MONEY)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], PCMoney = %I64u, StorageMoney = %I64u, InMoney = %I64d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetMoney(), pPC->GetStorageMoney(), iMoney);
		SC_ERROR(szError);
		return;
	}

	if(!pPC->AddMoney(-iMoney) || !pPC->AddStorageMoney(iMoney))
	{
		// 치명적인 에러일 가능성이 높음(락문제 등등).
		char szError[512] = {0,};
		sprintf(szError, "Proc_STORAGE_CS_INMONEY() -- if(!pPC->AddMoney(-iMoney) || !pPC->AddStorageMoney(iMoney))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], PCMoney = %I64u, StorageMoney = %I64u, InMoney = %I64d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetMoney(), pPC->GetStorageMoney(), iMoney);
		SC_ERROR(szError);
		return;
	}

	// Logging for Deposit 
	Log_Ely(pPC,COSPPacket4Log::LOGTYPE_ITEM::PUT_STORAGE,iMoney,NULL);


	SendPacket_STORAGE_SD_MONEY(pPC, pPC->GetMoney(), pPC->GetStorageMoney());		// Send To DB
	SendPacket_STORAGE_SC_INMONEY(pPC, pPC->GetMoney(), pPC->GetStorageMoney());	// Send To Client
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.07.18 dhpark
// Note		: 창고에서 돈을 가져옴
// Update	: 2005.08.03 dhpark
// Note		: 로그를 파일로 남기는 기능 추가
// Update	: 2005.09.28 dhpark
// Note		: 실시간 DB저장 기능 추가(트랜잭션 포함). Item파일에서 Storage파일로 분리
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_STORAGE_CS_OUTMONEY(CPC *pPC, __int64 iMoney)
{
	// 상태 검사
	if(!pPC->CheckDoing(DOING_CUTIN))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_STORAGE_CS_OUTMONEY() -- if(!pPC->CheckDoing(DOING_CUTIN))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 블록중인지 검사
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_STORAGE_CS_OUTMONEY() -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 죽었는지 검사
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_STORAGE_CS_OUTMONEY() -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	if(iMoney < 1 || iMoney > MAX_MONEY || pPC->GetStorageMoney() < iMoney || pPC->GetMoney() + iMoney > MAX_MONEY)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_STORAGE_CS_OUTMONEY() -- if(iMoney < 1 || iMoney > MAX_MONEY || pPC->GetStorageMoney() < iMoney || pPC->GetMoney() + iMoney > MAX_MONEY)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], PCMoney = %I64u, StorageMoney = %I64u, OutMoney = %I64d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetMoney(), pPC->GetStorageMoney(), iMoney);
		SC_ERROR(szError);
		return;
	}

	if(!pPC->AddStorageMoney(-iMoney) || !pPC->AddMoney(iMoney))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_STORAGE_CS_OUTMONEY() -- if(!pPC->AddStorageMoney(-iMoney) || !pPC->AddMoney(iMoney))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], PCMoney = %I64u, StorageMoney = %I64u, OutMoney = %I64d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetMoney(), pPC->GetStorageMoney(), iMoney);
		SC_ERROR(szError);
		return;
	}

	// Logging for withdraw
	Log_Ely(pPC,COSPPacket4Log::LOGTYPE_ITEM::GET_STORAGE,iMoney,NULL);

	SendPacket_STORAGE_SD_MONEY(pPC, pPC->GetMoney(), pPC->GetStorageMoney());		// Send To DB
	SendPacket_STORAGE_SC_OUTMONEY(pPC, pPC->GetMoney(), pPC->GetStorageMoney());	// Send To Client
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.28 dhpark
// Note		: 창고의 변경된 돈 저장(DB)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_STORAGE_SD_MONEY(USERID UserID, CHARID CharID, UINT64 uiMoney, UINT64 uiStorageMoney)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_STORAGE_SD_MONEY() -- if(!pGameDB)\n");
		SC_ERROR(szError);
		assert(pGameDB);
		return;
	}

	if(!pGameDB->Ex_Storage_Money(UserID, CharID, uiMoney, uiStorageMoney))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_STORAGE_SD_MONEY() -- if(!pGameDB->Ex_Storage_Money()\n");
		SC_ERROR(szError);
		sprintf(szError, "    UserID = %d, CharID = %d, uiMoney = %I64u, uiStorageMoney = %I64u\n", UserID, CharID, uiMoney, uiStorageMoney);
		SC_ERROR(szError);
	}
}
