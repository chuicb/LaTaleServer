#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"

#include "pcmain.h"

#include "../LataleGameLogic/TitleInfoList.h"


#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// 타이틀 리스트
// TITLE_SC_LIST
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// int				iCnt;			// 타이틀 개수
// UINT32			uiTitleID;		// 타이틀 아이디
// ...								// 타이틀 개수만큼
void CPCMain::SendPacket_TITLE_SC_LIST(CPC* pPC)
{
	STL_TitleList* pSTL = pPC->GetTitleList()->GetSTL();
	if(!pSTL) return;

	int iCount = 0;
	UINT32 uiTitleID = 0;
	UINT32 arrTitle[TITLE_MAX_PERPACKET];
	for(STL_TitleList_i it = pSTL->begin(); it != pSTL->end(); ++it)
	{
		uiTitleID = (*it);
		arrTitle[iCount++] = uiTitleID;
		if(TITLE_MAX_PERPACKET <= iCount)
		{
			// 패킷당 최대수가 되었을때 송신
			CPacketComposer objPacket(TITLE_SC_LIST);
			objPacket.PushBack(pPC->GetGUID());
			objPacket.PushBack(iCount);
			for(int i=0; i<iCount; i++)
			{
				objPacket.PushBack(arrTitle[i]);
			}
			SENDPACKET2(pPC, objPacket);
			iCount = 0;
		}
	}

	// 남은 데이터를 송신
	if(0 < iCount)
	{
		CPacketComposer objPacket(TITLE_SC_LIST);
		objPacket.PushBack(pPC->GetGUID());
		objPacket.PushBack(iCount);
		for(int i=0; i<iCount; i++)
		{
			objPacket.PushBack(arrTitle[i]);
		}
		SENDPACKET2(pPC, objPacket);
	}	
}

// 타이틀 추가
// TITLE_SC_INSERT,
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// UINT32			uiTitleID;		// 장착할 타이틀아이디
void CPCMain::SendPacket_TITLE_SC_INSERT(CPC* pPC, UINT32 uiTitleID)
{
	CPacketComposer objPacket(TITLE_SC_INSERT);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(uiTitleID);
	SENDPACKET2(pPC, objPacket);
}

// 타이틀 추가(DB)
// TITLE_SD_INSERT,
// CHARID			CharID;			// PC의 DB키
// UINT32			uiTitleID;		// 타이틀아이디
void CPCMain::SendPacket_TITLE_SD_INSERT(CPC* pPC, UINT32 uiTitleID)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(TITLE_SD_INSERT);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(uiTitleID);
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// 타이틀 변경. 브로드캐스팅해야함
// TITLE_SC_CHANGE,
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// UINT32			uiTitleID;		// 장착할 타이틀아이디
void CPCMain::SendPacket_TITLE_SC_CHANGE(CPC* pPC, UINT32 uiTitleID)
{
	CPacketComposer objPacket(TITLE_SC_CHANGE);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(uiTitleID);
	SendPacketToAroundRegions(pPC, objPacket);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.04.03 dhpark
// Note		: 타이틀 추가
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TITLE_SD_INSERT(CHARID CharID, UINT32 uiTitleID)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TITLE_SD_INSERT() -- if(!pGameDB)\n");
		SC_ERROR(szError);
		assert(pGameDB);
		return;
	}

	if(!pGameDB->Ex_Title_Insert(CharID, uiTitleID))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TITLE_SD_INSERT() -- if(!pGameDB->Ex_Title_Insert())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d, uiTitleID = %d\n", CharID, uiTitleID);
		SC_ERROR(szError);
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.03.31 dhpark
// Note		: 타이틀 변경
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TITLE_CS_CHANGE(CPC* pPC, UINT32 uiTitleID)
{
	// 장착할 타이틀정보 검사. *** 주의 : 사용안함도 데이터에는 추가되어있지만 검사에서 제외합니다.
	TITLEINFO* pTitleInfo = GetTitleInfoList()->Find(uiTitleID);
	if(TITLE_ID_NOTUSE != uiTitleID && !pTitleInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TITLE_CS_CHANGE() -- if(TITLE_ID_NOTUSE != uiTitleID && !pTitleInfo)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiTitleID = %d\n", pPC->GetName(), pPC->GetCharID(), uiTitleID);
		SC_ERROR(szError);
		return;
	}

	// 장착중인 타이틀과 같은지 검사
	UINT32 uiEquipTitleID = pPC->GetTitleID();
	if(uiEquipTitleID == uiTitleID)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TITLE_CS_CHANGE() -- if(uiEquipTitleID == uiTitleID)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiTitleID = %d\n", pPC->GetName(), pPC->GetCharID(), uiTitleID);
		SC_ERROR(szError);
		return;
	}

	// 장착중인 타이틀정보 검사. *** 주의 : 사용안함도 데이터에는 추가되어있지만 검사에서 제외합니다.
	TITLEINFO* pEquipTitleInfo = GetTitleInfoList()->Find(uiEquipTitleID);
	if(TITLE_ID_NOTUSE != uiEquipTitleID && !pEquipTitleInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TITLE_CS_CHANGE() -- if(TITLE_ID_NOTUSE != uiEquipTitleID && !pEquipTitleInfo)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiEquipTitleID = %d\n", pPC->GetName(), pPC->GetCharID(), uiEquipTitleID);
		SC_ERROR(szError);
		return;
	}

	// 장착할 타이틀이 사용안함이 아닌경우 내가 소유한 타이틀인지 검사
	if(TITLE_ID_NOTUSE != uiTitleID && !pPC->GetTitleList()->Find(uiTitleID))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TITLE_CS_CHANGE() -- if(!pTitle && TITLE_ID_NOTUSE != uiTitleID)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiTitleID = %d\n", pPC->GetName(), pPC->GetCharID(), uiTitleID);
		SC_ERROR(szError);
		return;
	}

	// 효과를 탈착
	if(TITLE_ID_NOTUSE != uiEquipTitleID && pEquipTitleInfo)
	{
		UnsetEffectByTitle(pPC, pEquipTitleInfo);
	}

	// 새 타이틀로 변경
	pPC->SetTitleID(uiTitleID);
	
	// 효과를 장착
	if(TITLE_ID_NOTUSE != uiTitleID && pTitleInfo)
	{
		SetEffectByTitle(pPC, pTitleInfo);
	}

	SendPacket_PCSTATUS_SD_TITLEID(pPC, uiTitleID); // Send To DB
	SendPacket_TITLE_SC_CHANGE(pPC, uiTitleID); // Send To Client

	// 효과변화에 따른 상태패킷 송신
	SendPacketForEffect(pPC);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.04.03 dhpark
// Note		: 타이틀 추가
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::AddTitle(CPC *pPC, UINT32 uiTitleID)
{
	if(!pPC) return false;

	if(TITLE_ID_NOTUSE == uiTitleID) return false;
	
	TITLEINFO* pTitleInfo = GetTitleInfoList()->Find(uiTitleID);
	if(!pTitleInfo) return false;

	if(!pPC->GetTitleList()->Add(uiTitleID)) return false;

	SendPacket_TITLE_SD_INSERT(pPC, uiTitleID); // DB에 추가
	SendPacket_TITLE_SC_INSERT(pPC, uiTitleID);	// 클라이언트에 송신

	return true;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.04.03 dhpark
// Note		: 가지고 있는 타이틀인지 검사
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckHaveTitle(CPC *pPC, UINT32 uiTitleID)
{
	if(!pPC) return false;
	
	return pPC->GetTitleList()->Find(uiTitleID);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.04.04 dhpark
// Note		: 이펙트의 효과를 적용합니다.
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::SetEffectByTitle(CPC *pPC, TITLEINFO* pTitleInfo)
{
	if(!pPC) return false;
	if(!pTitleInfo) return false;

	// 소스데이터를 변경시키지 못하도록 임시변수를 만듭니다.
	STATUS_CMD arrStatus[TITLE_MAX_STATUS] = {0,};

	// 값설정
	memcpy(arrStatus, pTitleInfo->arrStatus, sizeof(STATUS_CMD)*pTitleInfo->iTotalCnt_Status);

	// 상태효과 적용
	pPC->EffectStatus(arrStatus, pTitleInfo->iTotalCnt_Status);

	// 이펙트 적용
	Effect(pPC, pPC, pTitleInfo->iTotalCnt_EffectID, pTitleInfo->arrEffectID, 0, 1);
	
	return true;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.04.04 dhpark
// Note		: 이펙트의 효과를 제거합니다.
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::UnsetEffectByTitle(CPC *pPC, TITLEINFO* pTitleInfo)
{
	if(!pPC) return false;
	if(!pTitleInfo) return false;

	// 소스데이터를 변경시키지 못하도록 임시변수를 만듭니다.
	STATUS_CMD arrStatus[TITLE_MAX_STATUS] = {0,};
	
	// 값설정
	memcpy(arrStatus, pTitleInfo->arrStatus, sizeof(STATUS_CMD)*pTitleInfo->iTotalCnt_Status);
	for(int i=0; i<pTitleInfo->iTotalCnt_Status; i++)
	{
		arrStatus[i].Param.iValue[0] = -arrStatus[i].Param.iValue[0];
		arrStatus[i].Param.iValue[1] = -arrStatus[i].Param.iValue[1];
	}

	// 상태효과 적용(-값으로)
	pPC->EffectStatus(arrStatus, pTitleInfo->iTotalCnt_Status);

	// 이펙트 해제
	RemoveEffectByEffectID(pPC, pTitleInfo->iTotalCnt_EffectID, pTitleInfo->arrEffectID);

	return true;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.04.05 dhpark
// Note		: 로그인시 이펙트의 효과를 적용합니다.
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::SetEffectByTitleForLogin(CPC *pPC)
{
	if(!pPC) return false;

	UINT32 uiTitleID = pPC->GetTitleID();
	if(TITLE_ID_NOTUSE == uiTitleID) return false;
	if(!pPC->GetTitleList()->Find(uiTitleID)) return false;

	TITLEINFO* pTitleInfo = GetTitleInfoList()->Find(uiTitleID);
	if(!pTitleInfo) return false;

	return SetEffectByTitle(pPC, pTitleInfo);
}
