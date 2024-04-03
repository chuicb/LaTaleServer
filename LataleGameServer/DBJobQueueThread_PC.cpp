// DBJobQueueThread_PC.cpp

#include "StdAfx.h"

#include "pcmain.h"
#include "DBJobQueueThread.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// Quick slot
DEFINE_DBJOB_PROC(PCSTATUS_SD_QUICKSLOT)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID			CharID = 0;
	QUICK_SLOT		QuickSlot[MAX_QUICK_SLOT] = {0,};

	GETVALUE2(CharID);
	GETDATA2(QuickSlot, sizeof(QUICK_SLOT)*MAX_QUICK_SLOT);


	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}
	if(!pGameDB->ExSetPCQuickSlot2(CharID, QuickSlot))
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(PCSTATUS_SD_QUICKSLOT) -- if(!pGameDB->ExSetPCQuickSlot2())\n");
		SC_ERROR(szError);
		sprintf(szError, "CharID = %d\n", CharID);
		SC_ERROR(szError);
	}
}


// 인벤 확장
DEFINE_DBJOB_PROC(PCSTATUS_SD_STORAGE_EXTEND)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	USERID				UserID = 0;
	CONTAINER_SLOT_INFO tInfo;

	GETVALUE2(UserID);
	GETDATA2(&tInfo, sizeof(CONTAINER_SLOT_INFO));

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	if(pGameDB->ExExtendStorage(UserID, tInfo))
	{
		/** Logging*/
	}
}

DEFINE_DBJOB_PROC(PCSTATUS_SD_CONTAINER_EXTEND)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID			CharID = 0;
	CONTAINER_SLOT_INFO tInfo[DB_MAX_EXTEND_CONTANER_INFO];

	GETVALUE2(CharID);
	GETDATA2(tInfo, sizeof(CONTAINER_SLOT_INFO)*DB_MAX_EXTEND_CONTANER_INFO);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	if(pGameDB->ExExtendContainer(CharID, tInfo))
	{
		/** Logging*/
	}
}


// PC의 상태중 돈 저장(DB)
// PCSTATUS_SD_MONEY,
// CHARID			CharID;			// PC의 DB키
// UINT64			uiMoney;		// PC의 돈
DEFINE_DBJOB_PROC(PCSTATUS_SD_MONEY)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID			CharID = 0;
	UINT64			uiMoney = 0;

	GETVALUE2(CharID);
	GETVALUE2(uiMoney);

	CPCMain::Proc_PCSTATUS_SD_MONEY(CharID, uiMoney);
}

// PC의 상태중 경험치 저장(DB)
// PCSTATUS_SD_EXP,
// CHARID			CharID;			// PC의 DB키
// EXP				Exp;			// PC의 경험치
DEFINE_DBJOB_PROC(PCSTATUS_SD_EXP)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID			CharID = 0;
	EXP				Exp = 0;

	GETVALUE2(CharID);
	GETVALUE2(Exp);

	CPCMain::Proc_PCSTATUS_SD_EXP(CharID, Exp);
}

// PC의 상태중 위치 저장(DB)
// PCSTATUS_SD_POS,
// CHARID			CharID;			// PC의 DB키
// PCSTATUS_POS		stPos;			// PC위치
DEFINE_DBJOB_PROC(PCSTATUS_SD_POS)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID			CharID = 0;
	PCSTATUS_POS	stPos = {0,};

	GETVALUE2(CharID);
	GETDATA2(&stPos, sizeof(PCSTATUS_POS));

	CPCMain::Proc_PCSTATUS_SD_POS(CharID, &stPos);
}

// PC의 상태중 경험치, 레벨, 스킬포인트 저장(DB) -- 레벨업/다운시 사용됨
// PCSTATUS_SD_LEVELUPDOWN,
// CHARID			CharID;			// PC의 DB키
// EXP				Exp;			// PC의 경험치
// UINT16			uiLV;			// PC의 레벨
// short			sSkillPoint;	// PC의 스킬포인트
// TCHAR			szCharName[LEN_NAME+1];
DEFINE_DBJOB_PROC(PCSTATUS_SD_LEVELUPDOWN)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID	CharID = 0;
	EXP		Exp = 0;
	UINT16	uiLV = 0;
	short	sSkillPoint = 0;

	GETVALUE2(CharID);
	GETVALUE2(Exp);
	GETVALUE2(uiLV);
	GETVALUE2(sSkillPoint);

#ifdef __USE_STAT_POINT
	short Stat[STAT_TOTAL];
	GETDATA2(Stat,sizeof(short)*STAT_TOTAL);

	// add by hoshim at 2006/2/24
	//{
		DECLARE_VAR(TCHAR,szCharName,MAX_LEN_NAME);
		GETDATA2(szCharName,sizeof(TCHAR)*LEN_NAME);

	//}
#endif

	CPCMain::Proc_PCSTATUS_SD_LEVELUPDOWN(CharID, Exp, uiLV,sSkillPoint, 
#ifdef __USE_STAT_POINT
		Stat,
#endif
		szCharName);
}

// PC의 상태를 모두 저장합니다. 로그아웃시 사용합니다.
// PCSTATUS_SD_LOGOUT,
// CHARID			CharID;			// PC의 DB키
// DBDataPC			stDBDataPC;		// PC의 모든 상태값들(tbluPC)
DEFINE_DBJOB_PROC(PCSTATUS_SD_LOGOUT)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID			CharID = 0;
	DBDataPC		stDBDataPC = {0,};
	UINT32			uiSessionID = 0;
	__int64			iStorageMoney = 0;
	PVP_STATUS		stPVPStatus= {0,};

	GETVALUE2(CharID);
	GETDATA2(&stDBDataPC, sizeof(DBDataPC));
	GETVALUE2(uiSessionID);
	GETVALUE2(iStorageMoney);
	GETDATA2(&stPVPStatus, sizeof(PVP_STATUS));

	CPCMain::Proc_PCSTATUS_SD_LOGOUT(CharID, &stDBDataPC,iStorageMoney, stPVPStatus);

	// PCSTATUS_DS_LOGOUT
	CPacketComposer packet(PCSTATUS_DS_LOGOUT);
	packet << CharID;
	packet << uiSessionID;
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

// PC의 상태중 명성치 저장(DB)
// PCSTATUS_SD_FAME,
// CHARID			CharID;			// PC의 DB키
// short			sFame;			// PC의 명성치
DEFINE_DBJOB_PROC(PCSTATUS_SD_FAME)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID			CharID = 0;
	short			sFame = 0;

	GETVALUE2(CharID);
	GETVALUE2(sFame);

	CPCMain::Proc_PCSTATUS_SD_FAME(CharID, sFame);
}

// PC의 상태중 TitleID 저장(DB)
//PCSTATUS_SD_TITLEID,
// CHARID			CharID;			// PC의 DB키
// UINT32			uiTitleID;		// 장착할 타이틀아이디
DEFINE_DBJOB_PROC(PCSTATUS_SD_TITLEID)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID			CharID = 0;
	UINT32			uiTitleID = TITLE_ID_NOTUSE;		// 장착할 타이틀아이디

	GETVALUE2(CharID);
	GETVALUE2(uiTitleID);

	CPCMain::Proc_PCSTATUS_SD_TITLEID(CharID, uiTitleID);
}
// appended by hoshim at 2006/05/15
// 레벨업시마다 캐릭터의 레벨 정보( + 기타 정보)를 dbAccount::CharInfo에 반영
DEFINE_DBJOB_PROC(PCSTATUS_SD_CHARINFO_LEVELUP)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	WORLD_ID		worldID = 0;
	DECLARE_VAR(TCHAR,szCharName,MAX_LEN_NAME);
	UINT8			iClassType = 0;
	INT16			uiLevel = 0;
	__int64			uiMoney = 0;
	__int64			uiStorageMoney = 0;
	__int64			uiExp = 0;
	PVP_STATUS		stPVPStatus = {0,};
	

	GETVALUE2(worldID);
	GETDATA2(szCharName, LEN_NAME+1);
	
	szCharName[LEN_NAME] = '\0';

	GETVALUE2(iClassType);
	GETVALUE2(uiLevel);
	GETVALUE2(uiMoney);
	GETVALUE2(uiStorageMoney);
	GETVALUE2(uiExp);
	GETDATA2(&stPVPStatus, sizeof(PVP_STATUS));

	CPCMain::Proc_PCSTATUS_SD_CHARINFO_LEVELUP(worldID,szCharName, iClassType, uiLevel,uiMoney,uiStorageMoney,uiExp, stPVPStatus);
}


// CLASS CHANGE
DEFINE_DBJOB_PROC(CHAR_SD_CHANGE_CLASS)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	CODBC4UserDB* pUserDB = GetDBJobQueueThread()->GetUserDB();
	if(!pUserDB)
	{
		assert(pUserDB);
	}

	//pMsg->Init(PCSTATUS_SD_CHANGE_CLASS);
	//*pMsg << pPC->GetUserID();
	//*pMsg << pPC->GetCharID();
	//*pMsg << iClassChangeID;
	//*pMsg << pClassChangeInfo->m_iClassType;
	//*pMsg << pPC->GetSkillPoint();
	//*pMsg << iResultGMoney;
	//*pMsg << iItemCnt;
	//pMsg->PushBack(&tPCItem, sizeof(DBPCItem)*iItemCnt);
	//pMsg->PushBack(&tTrashItem,sizeof(TRASH_ITEM));
	//pMsg->PushBack(&DBTrashItem,sizeof(DBPCItem));

	USERID		iUserID		= 0;
	CHARID		iCharID		= 0;
	int			iClassChangeID	= 0;
	UINT8		iNewClassType = 0;
	short		iSkillPoint = 0; 
	__int64		iGMoney		= 0;// CurrentEly
	UINT8		iItemCnt	= 0;
	DBPCItem	tDBPCItem[MAX_CLASS_CHANGE_ITEM]	= {0,};
	TRASH_ITEM	tTrashItem	;
	DBPCItem	tDBTrashItem= {0,};
	
	ZeroMemory(&tTrashItem, sizeof(TRASH_ITEM));

	GETVALUE2(iUserID);
	GETVALUE2(iCharID);
	GETVALUE2(iClassChangeID);
	GETVALUE2(iNewClassType);
	GETVALUE2(iSkillPoint);
	GETVALUE2(iGMoney);
	GETVALUE2(iItemCnt);
	GETDATA2(tDBPCItem, sizeof(DBPCItem)*iItemCnt);
	GETDATA2(&tTrashItem, sizeof(TRASH_ITEM));
	GETDATA2(&tDBTrashItem, sizeof(DBPCItem));

	bool bResult = pGameDB->ExChangeClass(iUserID, iCharID,  iGMoney, iNewClassType, iSkillPoint, tDBPCItem, tDBTrashItem);
	if(bResult) // 실패
	{
		// 로그
	}

	CPacketComposer packet(CHAR_DS_CHANGE_CLASS);
	if(bResult)  // 성공인경우
	{
		packet << LT_NO_ERROR;
		packet << iCharID;
		packet << iClassChangeID;
		packet << iGMoney;
		packet << iItemCnt;
		packet.PushBack(tDBPCItem, sizeof(DBPCItem)*iItemCnt);
		packet.PushBack(&tTrashItem,sizeof(TRASH_ITEM));
		packet.PushBack(&tDBTrashItem,sizeof(DBPCItem));
	}
	else
	{
		packet << LT_ERROR_FAILED;
		packet << iCharID;
	}
	
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

// PVP결과 저장(DB)
//PVP_SD_FINISH,
// CHARID			CharID;								// PC의 DB키
// PVP_STATUS		stPVPStatus;						// PC의 PVP정보
DEFINE_DBJOB_PROC(PVP_SD_FINISH)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID			CharID = 0;
	PVP_STATUS		stPVPStatus = {0,};

	GETVALUE2(CharID);
	GETDATA2(&stPVPStatus, sizeof(PVP_STATUS));

	CPCMain::Proc_PVP_SD_FINISH(CharID, &stPVPStatus);
}

// PC의 상태중 대화방 참여 이전 위치 저장(DB)
// PCSTATUS_SD_POS,
// CHARID			CharID;			// PC의 DB키
// PCSTATUS_POS		stPos;			// PC위치
DEFINE_DBJOB_PROC(PCSTATUS_SD_PREVIOUS_POS)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID			CharID = 0;
	PCSTATUS_POS	stPos = {0,};

	GETVALUE2(CharID);
	GETDATA2(&stPos, sizeof(PCSTATUS_POS));

	CPCMain::Proc_PCSTATUS_SD_PREVIOUS_POS(CharID, &stPos);
}

DEFINE_DBJOB_PROC(CHATROOM_SD_SET_PCSTYLE)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID			CharID = 0;
	PCSTATUS_STYLE	stStyle = {0,};

	GETVALUE2(CharID);
	GETDATA2(&stStyle, sizeof(PCSTATUS_STYLE));

	CPCMain::Proc_CHATROOM_SD_SET_PCSTYLE(CharID, &stStyle);
}

DEFINE_DBJOB_PROC(CHATROOM_SD_GET_PCSTYLE)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID			CharID = 0;

	GETVALUE2(CharID);

	CPCMain::Proc_CHATROOM_SD_GET_PCSTYLE(CharID);
}
