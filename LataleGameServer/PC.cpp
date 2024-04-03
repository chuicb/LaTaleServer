#include "StdAfx.h"
#include <time.h>
#include "BaseAbility.h"

#include "PCManager.h"

#include "PC.h"
#include "PCMain.h"

#include "BattleSystem.h"

#include "ODBC4GameDB.h"
#include "../LataleGameLogic/ExpManager.h"
#include "../LataleGameLogic/SkillManager.h"
#include "../LataleGameLogic/MotionManager.h"
#include "../LataleGameLogic/TeamManager.h"

#include "../LataleGameLogic/BlockList.h"
#include "../LataleGameLogic/Localize.h"

#include "../LataleGameLogic/IndunManager.h"
#include "../LataleGameLogic/IndunInfoList.h"
#include "../LataleGameLogic/ItemMixManager.h"
#include "../LataleGameLogic/PVPIndunManager.h"
#include "../LataleGameLogic/PVPIndunInfoList.h"
#include "../LataleGameLogic/PVPGloryManager.h"
#include "../LataleGameLogic/WeddingLevel.h"

#include "TimerQueue.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern SERVER_ID g_ServerID;
extern int g_iServerType;

CPC::CPC(void) : CCharacter()
	,m_uiUserID(0)
	,m_uiMoney(0)
	,m_uiStorageMoney(0)
	,m_iExp(0)
	,m_bDeleting(FALSE)
	,m_iRevivalMap(0)
	,m_iTownMap(0)
	,m_uiWorldID(0)
	,m_uiTitleID(TITLE_ID_NOTUSE)
	,m_objWayPoint(WAYPOINT_SIZE_BIT)
	,m_objMissionFlag(MAX_EVENT_MISSION_BIT)
	,m_iProviderNo(0)
	,m_bWillBeDisconnect(false)
{
	SetClassID(CLASS_ID_AVATAR);
	SetGameOptions(SSO_DEFAULT);
	SetPermission(CPermissionInfo::USER_NORMAL);
	SetRevivalTime(0);
	SetGiftReqDBTime(0);
	SetGiftReqCount(0);
	SetUpdateDBTime(0);
	CreateContainers();	
	SetChattingTime(0);

	memset(&m_tExtendData, 0, sizeof(USER_EXTEND_DATA));
	m_GambleInfo.InitialInfo();
	m_GambleInfo.SetPC(this);
	m_PetManager.SetPC(this);
	m_PetManager.ClearPet();
#ifdef __ADD_WEDDING	
	m_MarriageInfo.Reset();
	m_MarriageInfo.SetParent(this);
#endif
}

CPC::~CPC(void)
{
	for(UINT8 iType=INVENTORY_EQUIP; iType < CONTAINER_MAX ;++iType)
	{
		SAFE_DELETE(m_Containers[iType] );
	}
	m_PetManager.ClearPet();
	SAFE_DELETE(m_pkCoordPhysics);

//#ifdef _USING_NPROTECT
//	if(m_pCSA)
//	{
//		delete m_pCSA;
//		m_pCSA = NULL;
//	}
//#endif
}

void CPC::Exit()
{
//#ifdef _USING_NPROTECT
//	if(m_pCSA)
//	{
//		delete m_pCSA;
//		m_pCSA = NULL;
//	}
//#endif
}

bool CPC::Init(void)
{
	if( !m_pkCoordPhysics )
		m_pkCoordPhysics = new SPPlayerCoordPhysics(this);

	if(!CCharacter::Init())
		return false;

	// 2005.11.01 dhpark »óÅÂÁ¦¾î
	// 2006.04.17 dhpark »óÅÂ°ü·Ã ¼öÁ¤
	m_iDoing = 0;
	UnsetBlock();

	// mijin ·Î±×¾Æ¿ôºí·° ¼ÂÆÃ
	UnsetLogout();
	UnsetLogoutBlock();

	// 2006.04.17 dhpark »óÅÂ°ü·Ã ¼öÁ¤ÇÏ¸é¼­ °Å·¡¿äÃ»ÀÚÁ¤º¸¸¦ ¿©±â¿¡ Ãß°¡ÇÕ´Ï´Ù.
	m_uiTradePCID = 0;
	GetTrade()->Init(0);

	// 2005.11.01 dhpark Ä³¸¯»ý¼º½Ã ½Ã½ºÅÛ»óÅÂ¸¦ ·Î±×ÀÎÁß»óÅÂ·Î ¼³Á¤ÇÕ´Ï´Ù.
	SetDoing(DOING_LOGIN);

	// 2005.10.12 dhpark Äù½ºÆ®¸®½ºÆ®¿Í ¹Ì¼Ç¸®½ºÆ®¸¦ ÃÊ±âÈ­ÇÕ´Ï´Ù. ¸Þ¸ð¸®Ç®À» ¾²±â¶§¹®¿¡ ¿©±â¼­ ÃÊ±âÈ­¸¦ ¹Ýµå½Ã ÇØ¾ßÇÕ´Ï´Ù.
	GetMissionList()->Clear();
	GetQuestList()->Clear();

	// 2005.10.12 dhpark Ã¢°í¸Ó´Ï¸¦ ÃÊ±âÈ­ÇÕ´Ï´Ù. DB¿¡¼­ ÀÐ¾î¿Í¼­ ¼¼ÆÃÇÏ±â´Â ÇÕ´Ï´Ù.
	m_uiStorageMoney = 0;

	// 2005.11.14 dhpark ÆÀ ¾ÆÀÌµð ¼³Á¤
	SetTeamID(0);

	// 2006.03.30 dhpark ÀåÂøÇÏ°í ÀÖ´Â Å¸ÀÌÆ² ¾ÆÀÌµð¸¦ »ç¿ë¾ÈÇÔÀ¸·Î ÃÊ±âÈ­ÇÕ´Ï´Ù.
	m_uiTitleID = TITLE_ID_NOTUSE;
	GetTitleList()->Clear();

	// 2006.04.11 dhpark Âò ÃÊ±âÈ­
	GetWishList()->Clear();

	// 2006.05.15 dhpark °³ÀÎ»óÁ¡ ÃÊ±âÈ­
	GetFreeMarket()->Init();

	// 2006.06.21 dhpark ¿þÀÌÆ÷ÀÎÆ® ÃÊ±âÈ­
	m_objWayPoint.SetAllBitsFalse();

	// 2007.04.14 dhpark ±æµåÁ¤º¸ ÃÊ±âÈ­
	memset(&m_stPCGuild, 0, sizeof(PCGUILD));

	// 2007.10.04 rowid ÃÊ±âÈ­ ÀÌº¥Æ® ¹Ì¼Ç 
	m_objMissionFlag.SetAllBitsFalse();

	// 2007.12.14 dhpark Account Ã¤³Î¸µÀ» À§ÇÑ ProviderNo
	m_iProviderNo = 0;

	m_iGPointFactor = 0;

	m_uiUserID = 0;
	m_uiMoney = 0;
	m_iExp = 0;
	m_bDeleting = FALSE;
	m_fRemainProccessTime	= 0;
	
	SetRevivalMap(0);
	SetTownMap(0);
	SetRevivalTime(0);
	SetGiftReqDBTime(0);
	SetGiftReqCount(0);
	SetUpdateDBTime(0);

	m_uiCurActivitySkillID = 0;
	m_bBucklerEquip = false;

	SetClassID(CLASS_ID_AVATAR);

	ResetContainer();
	GetQuickSlotInfo().Clear();
	ResetSkillHandler();
	m_CoolTimeHandler.Reset();

	// Â÷´Ü ¸ñ·Ï
	m_BlockList.SetLockObject(GetLockObject());
	m_BlockList.Clear();

	// Ä£±¸ ¸ñ·Ï
	m_FriendList.SetLockObject(GetLockObject());
	m_FriendList.Clear();

	SetGameOptions(SSO_DEFAULT);
	SetPermission(CPermissionInfo::USER_NORMAL);

	// ¸í¼ºÄ¡
	m_Fame.Init();		// ¸í¼ºÄ¡ 

	memset(&m_szLoginID,0,sizeof(m_szLoginID));
	memset(&m_szIP,0,sizeof(m_szIP));
	m_tmLoginTime = 0;
	m_uiTargetType = 1;

	SetChattingTime(0);

	ZeroMemory(&m_stItemMix, sizeof(ITEMMIX_INFO));

//#ifdef _USING_NPROTECT
//	if(m_pCSA)
//	{
//		delete m_pCSA;
//		m_pCSA = NULL;
//	}
//
//	m_pCSA = new CCSAuth2();
//	if(!m_pCSA)
//	{
//		SC_ERROR("new CCSAuth2() : failed.\n");
//		return false;
//	}
//	m_pCSA->Init();
//	//m_pCSA->GetAuthQuery();
//#endif

	// 2006.03.08 dhpark
	memset(&m_stUser, 0, sizeof(ONLINE_USER_INFO));

	// for shanda & buddybuddy
	//{
		m_iDID = 0;
		m_iRealGender = 99;
		memset(&m_szSSN,0,sizeof(m_szSSN));
		memset(&m_szRealName,0,sizeof(m_szRealName));

		m_bEnableCashshopFlag = false;
	//}

	// 2008.05.22 dhpark º¸¾ÈÅø °ËÁõ
	m_objSecurityChecker.Init();
	m_bWillBeDisconnect = false;

	memset(&m_tExtendData, 0, sizeof(USER_EXTEND_DATA));

	//	2008-9-16 ÎÂÊ¤Ãû£¬°Ù±¦ÏäÏµÍ³
	m_GambleInfo.InitialInfo();
	m_GambleInfo.SetPC(this);

	m_PetManager.SetPC(this);
	m_PetManager.ClearPet();

#ifdef __ADD_WEDDING	
	m_MarriageInfo.Reset();
	m_MarriageInfo.SetParent(this);
#endif

#ifdef _ADD_WEDDING
	GetWedding()->SetChat(false);
	GetWedding()->SetIng(false);
#endif

	return true;
}

void CPC::SetLoginID(TCHAR* pszLoginID)
{
	if(pszLoginID)
	{
		_tcsncpy(m_szLoginID,pszLoginID,MAX_LEN_ID-1);
	}
}

void CPC::SetPeerIPAddress(TCHAR* pszIP)
{
	if(pszIP)
	{
		int nLen = (int)min(LEN_IP,_tcslen(pszIP));
		_tcsncpy(m_szIP,pszIP,nLen);
	}
}

void CPC::InitLoginTime()
{
	time(&m_tmLoginTime);
}

bool CPC::IsValid()
{

	// À§Ä¡/·¹º§


	// ±âº» ¾ÆÀÌÅÛÀÖ´ÂÁö Ã¼Å©

	return true;
}

void CPC::OnDisconnect()
{
	//SetStatus(GE_STATUS_EXITING);

	//GetSynchManager()->Delete(GetStageID(),GetMapGroupID(),GetRegionID(),GetGUID(),GetIndunID());
	LeaveMap(GetStageID(),GetMapGroupID(),(UINT)GetPosX(),(UINT)GetPosY(),GetIndunID());

	GetTimerQueue()->KillTimerByGUID(GetGUID());

#ifdef _OSP_LOGGING
	CPCMain::Log_Connect(this,COSPPacket4Log::LOGTYPE_CONNECT::LOGOUT);
#endif

	m_BlockList.Clear();

	// 2008.05.22 dhpark º¸¾ÈÅø °ËÁõ
	m_objSecurityChecker.Release();
	GetGambleInfo().OnLeaveGS(this);

	GetGambleInfo().OnLeaveGS(this);

	Exit();

	//	Íæ¼ÒÀë¿ªÓÎÏ·Ê±£¬ÐèÒªÍË³ö°Ù±¦ÏäÏµÍ³£¬2008£­9£­16 ÎÂÊ¤Ãû
	CGambleManagerCH *pGambleManager = CGambleManagerCH::Instance();
	pGambleManager->LeaveGamble(this);
}

UINT64 CPC::MakeTimerID4DBJobQueue(int iIDType)
{
	return (UINT64)-iIDType;
}

// ÇØ´ç ÁÖ±â·Î SaveDB¸¦ ½ÃµµÇÏ°Ô µÊ
DWORD CPC::GetSavePeriod4DBJobQueue()
{
	return TIME_SAVEDB_PERIOD;	
}

// DB ·Îµù(WORLD_DS_ENTER) ¿Ï·áÈÄ È£ÃâµÊ.
void CPC::OnLogin()
{
	//// 10ºÐ¸¶´Ù PC(½ºÅÈ/Item/Skill) Á¤º¸¸¦ ÀúÀå
	////{
	//	UINT64 uiTimerID = MakeTimerID4DBJobQueue(CDBJobQueue::DBJOB_TYPE::SAVE_ALL);
	//	GetTimerQueue()->SetTimerEx(uiTimerID,GetID(),GetCharID(),TIME_SAVEDB_PERIOD,NULL,(TIMER_CALLBACK)CPCMain::OnTimer4LightJob,TIME_SAVEDB_PERIOD);
	////} 

	// °ÔÀÓ ½ÃÀÛÈÄ 10ÃÊ Á¤µµ ÀÌÈÄ¿¡ ÃÊ±âÈ­ µÉ ÀÛ¾÷À» À§ÇÑ one-time  timer
	DWORD   dwTime = 10000;
	UINT64 uiTimerID = 1;			// 10ÃÊ ÀÌÈÄ ÃÊ±âÈ­ µÉ ÀÛ¾÷¿ë
	GetTimerQueue()->SetTimer(uiTimerID,GetID(),GetCharID(),dwTime,NULL,(TIMER_CALLBACK)CPCMain::OnTimer4PCLogin);

	// º¸¾È¸ðµâ

}

void CPC::OnLogout()
{
	//UINT64 uiTimerID = MakeTimerID4DBJobQueue(CDBJobQueue::DBJOB_TYPE::SAVE_ALL);
	//GetTimerQueue()->KillTimer(uiTimerID);
}


bool CPC::GetCharInfo2(CHARACTER_INFO2* pCharInfo)
{
	if(pCharInfo == NULL) return false;

	GetCharBaseInfo(pCharInfo->BaseInfo);

	pCharInfo->uiUserID			= m_uiUserID;
	pCharInfo->uiTitleID		= GetTitleID();
	pCharInfo->uiMoney			= GetMoney(); 
	pCharInfo->uiClassType		= (UINT8)GetClass();
	pCharInfo->uiSex			= (UINT8)GetGender();
	pCharInfo->uiWeaponSet  	= ((CEquipContainer *)(m_Containers[FIGURE_EQUIP]))->GetEnableSet();
	pCharInfo->uiStorageMoney	= GetStorageMoney();	// 2005.07.21 dhpark Ã¢°í¸Ó´Ï Ãß°¡

	pCharInfo->Fame[VALUE_BASE]	= GetBasicFame();
	pCharInfo->Fame[VALUE_CURR]	= GetFame();

	GetMovingInfo(pCharInfo->MovingStatus);
	pCharInfo->iGameOptions		= GetGameOptions();		// 2007.02.23 dhpark ¿É¼Ç Ãß°¡

	return true;
}

// my information == PACKETID(NAV_SC_INSIGHT/NAV_SC_INSIGHT_EX/NAV_SC_OUTOFSIGHT) ==> sock
//
void CPC::SendSynchPacket(CSessionContext* pSessionContext,const PACKETID& packetID)
{
	if(!pSessionContext) return;

//#ifdef _USING_SENDQUEUE_2
//	SENDPACKET_WITH_SENDQUEUE_BEGIN(packetID)
//		if(!CPCMain::MakePacket2(this,packetID,packet))
//			return ;
//	SENDPACKET_WITH_SENDQUEUE_END(pSessionContext)
//#else
	CPacketComposer packet(packetID);
	if(!CPCMain::MakePacket2(this,packetID,packet))
		return;
	SENDPACKET_GS(packet.GetBuffer(),packet.GetLength());
//#endif
}

//void CPC::MakePacket(PACKETID packetID,CPacketComposer& packet)
//{
//	if(!CPCMain::MakePacket2(this,packetID,packet))
//		return;
//}

void CPC::Process(const float& fElapsedTime)		// second
{
	//m_fAccumulateProcessTime += fElapsedTime;

#ifdef __USE_LOGOUT_BLOCK
	if( CheckLogout() )
	{
		// MsgQueueEx¿¡ Logout ¸Þ¼¼Áö Ãß°¡
		CPacketComposer packet(WORLD_SS_LEAVE);
		packet << GetID();
		packet << GetSessionID();
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());

		return;
	}
#endif

	// 2008.05.23 dhpark º¸¾ÈÅø °ËÁõ
	CPCMain::CheckSecuritySend(this);

#if 1
	// add by zjp 2008-08-18
	if (m_fRemainProccessTime > 0.001f || m_fRemainProccessTime < 0.0f)
	{
		m_fRemainProccessTime	= 0;
	}
	m_fRemainProccessTime	+= fElapsedTime;
	if (m_fRemainProccessTime > 1.0f)
	{
		// Ê±¼ä
		CMovingObject::Process(m_fRemainProccessTime);
		m_fRemainProccessTime		= 0;
	}

	while (m_fRemainProccessTime > 0.001f)
	{
		m_fRemainProccessTime	-= 0.001f;
		CMovingObject::Process(0.001f);
	}

#else
	// remove by zjp 2008-08-18
	CMovingObject::Process(fElapsedTime);
#endif

	// Á×Àº »óÅÂÀÏ °æ¿ì, ºÎÈ° ½ÃÁ¡ Ã¼Å©
	if(IsDead())
	{
		CheckAndRevival();
	}

	CheckAndUpdateDB();
	//else
	//{
	//	CheckAttackAction();
	//}

	m_fCurFrameAccumulatedTickTime += fElapsedTime;
	if( m_fCurFrameAccumulatedTickTime > m_fCurAnimationAccumulateTime )
	{
		//m_fCurFrameAccumulatedTickTime -= m_fCurAnimationAccumulateTime;
		m_fCurFrameAccumulatedTickTime = 0.0f;
	}

	CPCMain::CastingDelayedStart(this);

	// ¸ð¼Ç ³¡³ª´Â Á¶°Ç Ã¼Å©ÈÄ ÇØ´ç ¸ð¼Ç°ü·ÃµÈ ÀÌÆÑÆ®µé Á¦°Å
	CMotionInfo *pMotion = GetCastingHandler()->GetMotionInfo();
	if( GetCastingHandler()->CheckMotion()) 
	{
		//DebugPrint("CheckMotion \n");
		if(!CheckRequireStat(pMotion->m_UseRequireStatInfo, pMotion->m_iTotRequireStatInfo, 0))
		{	
			SetAction(NULL);
			//DebugPrint("Checking Remove\n");
		}
		GetCastingHandler()->SetNextCheckTime();
	}

	InitHitCount();

}



void CPC::SaveDB()
{
	CPCMain::SaveLogoutInfo(this, GetSessionID());
}

bool CPC::IsValidExp()
{
	// ·¹º§¿¡ ¸Â´Â °æÇèÄ¡ ±¸°£ÀÎÁö Ã¼Å©
	if(GetLevelUpMgr()->GetBaseExp(GetLevel()) <= GetCurrExp()  &&  GetCurrExp() < GetLevelUpMgr()->GetNextExp(GetLevel()))
		return true;

	return false;
}

bool CPC::SetDBData(DBDataPC *pDBDataPC)
{
	if( pDBDataPC == NULL) return false;
	

	SetCharID		( pDBDataPC->uiCharID		);
	SetName			( pDBDataPC->szName,LEN_NAME);
	SetLevel		( pDBDataPC->uiLv			);
	SetClass		( (CLASS_TYPE)pDBDataPC->uiClass);
	SetGender		( (GENDER)pDBDataPC->Sex	);
	SetMoney		( pDBDataPC->uiMoney		);
	SetRevivalMap	( pDBDataPC->iRevivalMap	);
	SetTownMap		( pDBDataPC->iTownMap		);
	SetHP			( (unsigned short)pDBDataPC->iHP); // shrot ÀÇ ¾çÀÇ ¹üÀ§ ³»·Î hp °ªÀÌ ³ª¿ÍÇÏÁö¸¸ È¤½Ã³ª.. -_-;; 
	SetSP			( (unsigned short)pDBDataPC->iSP); // shrot ÀÇ ¾çÀÇ ¹üÀ§ ³»·Î sp °ªÀÌ ³ª¿ÍÇÏÁö¸¸ È¤½Ã³ª.. -_-;; 
	SetExp			( pDBDataPC->iExp			);
	SetSkillPoint	( pDBDataPC->iSkillFreePoint);
	SetExtendSkillPoint(pDBDataPC->iSkillExtendPoint);
	AddBasicFame	( pDBDataPC->iFame			);
	SetStageID		( pDBDataPC->uiStageID		);					
	SetMapGroupID	( pDBDataPC->uiMapGroupID	);	
	SetTitleID		( pDBDataPC->iTitleID		);	

	GetCoordPhysics()->SetPosX((float)pDBDataPC->iX);
	GetCoordPhysics()->SetPosY((float)pDBDataPC->iY);
	GetCoordPhysics()->SetStandLayer((BG_ID)pDBDataPC->uiLayer);

	SetGameOptions(pDBDataPC->iGameOptions);
	SetPermission(pDBDataPC->uiPermission);

	// ±âº» ½ºÅÈ ¼¼ÆÃ.
	PC_STAT tBaseStat ={0,};
	if(!GetLevelUpMgr()->GetData(GetLevel(), GetClass(), tBaseStat))
	{
		return false;
	}

	SetLUKBasic((int)pDBDataPC->Stat[STAT_LUK]);
	SetDEFBasic((int)pDBDataPC->Stat[STAT_DEF]);	
	SetELEBasic((int)pDBDataPC->Stat[STAT_ELE]);	
	SetBasicValue(ABILITY_ATK,	(int)pDBDataPC->Stat[STAT_ATK]);	
	SetBasicValue(ABILITY_REQ_LV, GetLevel());

	SetBaseStat(tBaseStat);

	// PVP¿¡ ÀÇÇÑ ¼¼ÆÃ
	if(PEERTYPE_SERVER_PS == g_iServerType) // PVPÀÎ´ø¼­¹öÀÎ °æ¿ì
	{
		PC_PVP_STAT tStat ={0,};
		if(!GetLevelUpMgr()->GetData(GetLevel(), GetClass(), tStat))
		{
			return false;
		}	
		
		SetPVPStat(tStat);
	}

	// ·¹º§¿¡ µû¸¥ °æÇèÄ¡ º¸Á¤
	if(!IsValidExp())
	{
		// º¸Á¤
		SetExp(GetLevelUpMgr()->GetNextExp(GetLevel())-1);
	}

	SetExtendData(&pDBDataPC->tExtendData);

#ifdef _ADD_WEDDING
	GetWedding()->SetID(pDBDataPC->iWeddingID);
#endif 
	return true;

}

bool CPC::SetFestival(FESTIVAL &tFestival)
{
	m_FestivalHandler.m_iAppliedLoginEvent = tFestival.iAppliedLoginEvent;
	m_FestivalHandler.m_tmLastLoginTime = tFestival.tmLastLoginTime;
	return true;
}

// 
int CPC::LoadComplete()
{
	if(PEERTYPE_SERVER_IDS == g_iServerType) // ÀÎ´ø¼­¹öÀÎ °æ¿ì
	{
		// Á×Àº»óÅÂ¿¡¼­ ÀÎ´ø¼­¹ö¿¡ ÀÔÀåÇÑ °æ¿ì
		if(IsDead()) return LT_ERROR_INVALID_DEAD;

		// ÀÎ´ø¾ÆÀÌµð °Ë»ç
		CIndun* pIndun = GetIndunMgr()->Find(GetIndunID());
		if(!pIndun) return LT_ERROR_INVALID_INDUNID;

		// ÀÎ´øLDT°Ë»ç
		INDUNINFO* pIndunInfo = GetIndunInfoList()->Find(pIndun->GetLDTID());
		if(!pIndunInfo) return LT_ERROR_INVALID_INDUNID;
		
		// ¿¹¾àÀÚÀÎÁö °Ë»ç
		if(0 == pIndun->FindReserveMember(GetCharID())) return LT_ERROR_INVALID_INDUNID;

		// ¿¹¾àÀÚ¿¡¼­ »èÁ¦
		if(!pIndun->DelReserveMember(GetCharID())) return LT_ERROR_INVALID_INDUNID;

		// ¸â¹ö·Î µî·Ï
		if(!pIndun->AddMember(GetCharID(), GetID())) return LT_ERROR_INVALID_INDUNID;

		// ÀÎ´ø½ÃÀÛÀ§Ä¡ Á¤º¸ ¼³Á¤
		SetStageID(pIndunInfo->stInPos.iStageID);
		SetMapGroupID(pIndunInfo->stInPos.iMapGroupID);
		GetCoordPhysics()->SetPosX(pIndunInfo->stInPos.fPosX);
		GetCoordPhysics()->SetPosY(pIndunInfo->stInPos.fPosY);
		GetCoordPhysics()->SetStandLayer((BG_ID)BG_ID_LAYER_NULL);
	}
	else if(PEERTYPE_SERVER_PS == g_iServerType) // PVPÀÎ´ø¼­¹öÀÎ °æ¿ì
	{
		// Á×Àº»óÅÂ¿¡¼­ ÀÎ´ø¼­¹ö¿¡ ÀÔÀåÇÑ °æ¿ì
		if(IsDead()) return LT_ERROR_INVALID_DEAD;

		// Now °ªµé ¼¼ÆÃ¹× º¸Á¤
		SetHP(GetMaxHP());
		SetSP(GetMaxSP());

		// PVPÀÎ´ø¾ÆÀÌµð °Ë»ç
		CPVPIndun* pPVPIndun = GetPVPIndunMgr()->Find(GetIndunID());
		if(!pPVPIndun) return LT_ERROR_INVALID_INDUNID;

		// PVPÀÎ´øLDT°Ë»ç
		PVPINDUNINFO* pPVPIndunInfo = GetPVPIndunInfoList()->Find(pPVPIndun->GetLDTID());
		if(!pPVPIndunInfo) return LT_ERROR_INVALID_INDUNID;
		
		// ¿¹¾àÀÚÀÎÁö °Ë»ç
		if(0 == pPVPIndun->FindReserveMember(GetCharID())) return LT_ERROR_INVALID_INDUNID;

		// ¿¹¾àÀÚ¿¡¼­ »èÁ¦
		if(!pPVPIndun->DelReserveMember(GetCharID())) return LT_ERROR_INVALID_INDUNID;

		// ¸â¹ö·Î µî·Ï
		if(!pPVPIndun->AddMember(GetCharID(), GetID())) return LT_ERROR_INVALID_INDUNID;

		// PVPÀÎ´ø »ý¼º½Ã °áÁ¤µÈ À§Ä¡Á¤º¸ ¾ò¾î¿À±â
		INT32 iPosIndex = pPVPIndun->GetPosIndex(GetCharID());
		if(0 > iPosIndex || PVP_MAX_STARTPOS <= iPosIndex) return LT_ERROR_INVALID_INDUNID;

		// PVPÀÎ´ø½ÃÀÛÀ§Ä¡ Á¤º¸ ¼³Á¤
		SetStageID(pPVPIndunInfo->arrInPos[iPosIndex].iStageID);
		SetMapGroupID(pPVPIndunInfo->arrInPos[iPosIndex].iMapGroupID);
		GetCoordPhysics()->SetPosX(pPVPIndunInfo->arrInPos[iPosIndex].fPosX);
		GetCoordPhysics()->SetPosY(pPVPIndunInfo->arrInPos[iPosIndex].fPosY);
		GetCoordPhysics()->SetStandLayer((BG_ID)BG_ID_LAYER_NULL);
	}
	else if(PEERTYPE_SERVER_GS == g_iServerType) // Ã¤³Î¼­¹öÀÎ °æ¿ì
	{
		// Á×Àº °æ¿ì¸¸ º¸Á¤
		bool bChangePos = false;
		if(IsDead()) // ÀÌº¥Æ® ¸ÊÀÌ°Å³ª Á×¾ú°Å³ª. 
		{
			CPCMain::UpdateStatWhenRevival(this);
			bChangePos = true;
		}

		CSynchMap* pSynchMap = GetSynchManager()->GetSynchMap(GetStageID(), GetMapGroupID(), GetIndunID());
		if(pSynchMap)
		{
			if(pSynchMap->IsMapGroupType(GROUP_TYPE_EVENT | GROUP_TYPE_PVP | GROUP_TYPE_INDUN)) bChangePos = true;
		}
		else // ½ÌÅ©¸ÊÀ» ¸øÃ£Àº °æ¿ìµµ Ãß°¡
		{
			bChangePos = true;
		}

		if(bChangePos)
		{
			CEvent* pSavePointInfo = GetEventManager()->GetMapEventInfoByMapEventTypeID(EVENT_SAVEPOINT, GetTownMap(), GetIndunID());
			if(!pSavePointInfo)
			{
				assert(false && "Invalid revival position");
				SC_ERROR("Invalid SavePointInfo \n");

				char szError[512] = {0,};
				sprintf(szError, "LoadComplete() -- if(!pSavePointInfo) \n");
				SC_ERROR(szError);
				sprintf(szError, "    CharName = %s[%d], iTownMap = %d, uiIndunID = %u \n", GetName(), GetCharID(), GetTownMap(), GetIndunID());
				SC_ERROR(szError);
				return ErrNotExistMapInfo;
			}

			SetStageID(pSavePointInfo->m_MapInfo.uiStageID);
			SetMapGroupID(pSavePointInfo->m_MapInfo.uiMapGroupID);
			GetCoordPhysics()->SetPosX((float)pSavePointInfo->m_PosX);
			GetCoordPhysics()->SetPosY((float)pSavePointInfo->m_PosY);
			GetCoordPhysics()->SetStandLayer((BG_ID)BG_ID_LAYER_NULL);
		}
	}
	else
	{
		return LT_ERROR_INVALID_SERVERTYPE;
	}

	// Speed Stat º¸Á¤
	GetCoordPhysics()->SetMaxDropVelocity(static_cast<float>(GetCurrentValue(ABILITY_DROP_SPEED_MAX)));
	GetCoordPhysics()->SetGravity(static_cast<float>(GetCurrentValue(ABILITY_DROP_SPEED_NOW)));
	GetCoordPhysics()->SetMaxVelocityX((float)GetCurrentValue(ABILITY_SPEED_X));
	GetCoordPhysics()->SetMaxUpDownVelocity((float)GetCurrentValue(ABILITY_ROPE_SPEED_Y));
	GetCoordPhysics()->SetMaxHangingVelocity((float)GetCurrentValue(ABILITY_ROPE_SPEED_X));
	GetCoordPhysics()->SetJumpSpeed((float)GetCurrentValue(ABILITY_SPEED_Y));

	// Now °ªµé ¼¼ÆÃ¹× º¸Á¤
	if(GetHP() > GetMaxHP()) SetHP(GetMaxHP());
	if(GetSP() > GetMaxSP()) SetSP(GetMaxSP());

	GetItemMixInfo()->iMaxExp = GetItemMixManager()->GetMaxExp(GetItemMixInfo()->iLv);
	GetItemMixInfo()->iMinExp = GetItemMixManager()->GetMinExp(GetItemMixInfo()->iLv);
	if(!GetItemMixManager()->IsValidExp(GetItemMixInfo()->iLv,GetItemMixInfo()->iCurExp ))
	{
		// º¸Á¤
		GetItemMixInfo()->iCurExp = GetItemMixManager()->GetMaxExp(GetItemMixInfo()->iLv)-1;
	}

	SetFirstAction();
	return ErrNoError;
}

void CPC::SetBaseStat(PC_STAT &tBaseStat)
{

	SetBasicValue(ABILITY_LUK_PROB,			tBaseStat.Stat.iStatProb[STAT_LUK]		);	
	SetBasicValue(ABILITY_ELE_PROB,			tBaseStat.Stat.iStatProb[STAT_ELE]		);	
	SetBasicValue(ABILITY_ATK_PROB,			tBaseStat.Stat.iStatProb[STAT_ATK]		);	
	SetBasicValue(ABILITY_DEF_PROB,			tBaseStat.Stat.iStatProb[STAT_DEF]		);	
	SetBasicValue(ABILITY_GUARD,			tBaseStat.Stat.iGuard			);

	// Damage Factor
	SetBasicValue(ABILITY_MIN_DMG_AP,		tBaseStat.Stat.iAtkMinDmg		);	
	SetBasicValue(ABILITY_MAX_DMG_AP,		tBaseStat.Stat.iAtkMaxDmg		);	
	SetBasicValue(ABILITY_MIN_DMG_MP,		tBaseStat.Stat.iEleMinDmg		);	
	SetBasicValue(ABILITY_MAX_DMG_MP,		tBaseStat.Stat.iEleMaxDmg		);	

	// Speed Factor
	SetBasicValue(ABILITY_SPEED_X,			tBaseStat.Speed.iSpeedX			);
	SetBasicValue(ABILITY_SPEED_Y,			tBaseStat.Speed.iSpeedY			);
	SetBasicValue(ABILITY_ROPE_SPEED_X,		tBaseStat.Speed.iRopeSpeedX		);
	SetBasicValue(ABILITY_ROPE_SPEED_Y,		tBaseStat.Speed.iRopeSpeedY		);
	SetBasicValue(ABILITY_DROP_SPEED_NOW,		tBaseStat.Speed.iDropSpeedNow		);
	SetBasicValue(ABILITY_DROP_SPEED_MAX,		tBaseStat.Speed.iDropSpeedMax		);
	SetBasicValue(ABILITY_CRI_DMG,			tBaseStat.iCriDmgRatio			);
	SetBasicValue(ABILITY_HEAVY_AP,			tBaseStat.iHeavyAtk				);
	SetBasicValue(ABILITY_NORMAL_AP,		tBaseStat.iNormalAtk			);
	SetBasicValue(ABILITY_JUMP_AP,			tBaseStat.iJumpAtk				);
	SetBasicValue(ABILITY_ABSOLUT_DMG_INC,	tBaseStat.iAbsoluteIncDmgRatio	);
	SetBasicValue(ABILITY_ABSOLUT_DMG_DEC,	tBaseStat.iAbsoluteDecDmgRatio	);
	SetBasicValue(ABILITY_PENETRATION,		tBaseStat.iPenetrationDmgRatio	);

	// Element
	SetElementBasic(ABILITY_WATER,			tBaseStat.Stat.iElement[WATER]);
	SetElementBasic(ABILITY_EARTH,			tBaseStat.Stat.iElement[EARTH]);
	SetElementBasic(ABILITY_FIRE,			tBaseStat.Stat.iElement[FIRE]);
	SetElementBasic(ABILITY_WIND,			tBaseStat.Stat.iElement[WIND]);

	// Looting
	SetBasicValue(ABILITY_LOOTING_EXP,		tBaseStat.iExpFactor);
	SetBasicValue(ABILITY_LOOTING_ITEM,		tBaseStat.iItemDropFactor);

	// ½Å±Ô ½ºÅÝ
	SetBasicValue(ABILITY_ELE_CRI_DMG, tBaseStat.iBASE_ELE_CRITICAL_DAMAGE);
	SetBasicValue(ABILITY_HEAL_CRI_AUGMENT, tBaseStat.iBASE_HEAL_CRITICAL_AUGMENT);
	SetBasicValue(ABILITY_HEAL_CRI_PROB, tBaseStat.iBASE_HEAL_CRITICAL_PROBABILITY);
	SetBasicValue(ABILITY_PHY_HIT_RATE, tBaseStat.iBASE_PHY_HIT_RATE);
	SetBasicValue(ABILITY_ELE_HIT_RATE, tBaseStat.iBASE_ELE_HIT_RATE);
	SetBasicValue(ABILITY_PHY_DODGE_RATE, tBaseStat.iBASE_PHY_DODGE_RATE);
	SetBasicValue(ABILITY_ELE_DODGE_RATE, tBaseStat.iBASE_ELE_DODGE_RATE);
	SetBasicValue(ABILITY_PHY_BACK_DAM, tBaseStat.iBASE_BACK_DAM);
	SetBasicValue(ABILITY_ELE_BACK_DAM, tBaseStat.iBASE_ELE_BACK_DAM);
	SetBasicValue(ABILITY_ATK_ADD_FACTOR, tBaseStat.iBASE_ATK_ADD_FACTOR);
	SetBasicValue(ABILITY_ATK_RATIO_FACTOR, tBaseStat.iBASE_ATK_RATIO_FACTOR);
	SetBasicValue(ABILITY_ELE_ADD_FACTOR, tBaseStat.iBASE_ELE_ADD_FACTOR);
	SetBasicValue(ABILITY_ELE_RATIO_FACTOR, tBaseStat.iBASE_ELE_RATIO_FACTOR);

	SetBasicValue(ABILITY_HEAL_HP_ADD, tBaseStat.iBASE_HEAL_HP_ADD);
	SetBasicValue(ABILITY_HEAL_SP_ADD, tBaseStat.iBASE_HEAL_SP_ADD);
	SetBasicValue(ABILITY_HEAL_HP_FACTOR, tBaseStat.iBASE_HEAL_HP_FACTOR);
	SetBasicValue(ABILITY_HEAL_SP_FACTOR, tBaseStat.iBASE_HEAL_SP_FACTOR);
	SetBasicValue(ABILITY_ABSOLUT_MP_DMG_INC, tBaseStat.iBASE_ELE_DAMAGE_ABSOLUTE);
	SetBasicValue(ABILITY_ABSOLUT_MP_DMG_DEC, tBaseStat.iBASE_ELE_REDUCE_DAMAGE_ABSOLUTE);
	SetBasicValue(ABILITY_WATER_MIN_DAM, tBaseStat.iBASE_WATER_MIN_DAM);
	SetBasicValue(ABILITY_WATER_MAX_DAM, tBaseStat.iBASE_WATER_MAX_DAM);
	SetBasicValue(ABILITY_WIND_MIN_DAM, tBaseStat.iBASE_WIND_MIN_DAM);
	SetBasicValue(ABILITY_WIND_MAX_DAM, tBaseStat.iBASE_WIND_MAX_DAM);
	SetBasicValue(ABILITY_FIRE_MIN_DAM, tBaseStat.iBASE_FIRE_MIN_DAM);
	SetBasicValue(ABILITY_FIRE_MAX_DAM, tBaseStat.iBASE_FIRE_MAX_DAM);
	SetBasicValue(ABILITY_EARTH_MIN_DAM, tBaseStat.iBASE_EARTH_MIN_DAM);
	SetBasicValue(ABILITY_EARTH_MAX_DAM, tBaseStat.iBASE_EARTH_MAX_DAM);
	SetBasicValue(ABILITY_WATER_RES, tBaseStat.iBASE_RES_WATER);
	SetBasicValue(ABILITY_WIND_RES, tBaseStat.iBASE_RES_WIND);
	SetBasicValue(ABILITY_FIRE_RES, tBaseStat.iBASE_RES_FIRE);
	SetBasicValue(ABILITY_EARTH_RES, tBaseStat.iBASE_RES_EARTH);

	SetBasicValue	(ABILITY_MOD_MHP, tBaseStat.Stat.iMaxHP);
	SetBasicValue	(ABILITY_MOD_MSP, tBaseStat.Stat.iMaxSP);
	SetBasicValue	(ABILITY_MHP_FACTOR, tBaseStat.iCLASS_MHP_FACTOR);
	SetBasicValue	(ABILITY_MSP_FACTOR, tBaseStat.iCLASS_MSP_FACTOR);
	SetBasicValue	(ABILITY_RHP_FACTOR, tBaseStat.iCLASS_RECV_HP_FACTOR);
	SetBasicValue	(ABILITY_RSP_FACTOR, tBaseStat.iCLASS_RECV_SP_FACTOR);

	SetAMORBasic(tBaseStat.iBASE_AMOR);
	SetMHPBasic	(GetBasicValue_ABILITY_MHP());
	SetMSPBasic	(GetBasicValue_ABILITY_MSP());

	SetBasicValue(ABILITY_EXP_FACTOR, tBaseStat.iEffectExpFactor);

	return ;
}


void CPC::SetPVPStat(PC_PVP_STAT &tStat)
{
	AddEffectValue(ABILITY_MHP,				tStat.aryStat[PVP_ADD_MHP]);		
	AddEffectValue(ABILITY_MSP,				tStat.aryStat[PVP_ADD_MSP]);
	AddEffectValue(ABILITY_ATK,				tStat.aryStat[PVP_ADD_ATK]);
	AddDEFEffect(tStat.aryStat[PVP_ADD_DEF]);
	AddELEEffect(tStat.aryStat[PVP_ADD_ELE]);
	AddLUKEffect(tStat.aryStat[PVP_ADD_LUK]);
	AddAMOREffect(tStat.aryStat[PVP_ADD_AMOR]);
	AddEffectValue(ABILITY_MIN_DMG_AP,		tStat.aryStat[PVP_ADD_ATK_MIN_DAM]);
	AddEffectValue(ABILITY_MAX_DMG_AP,		tStat.aryStat[PVP_ADD_ATK_MAX_DAM]);
	AddEffectValue(ABILITY_MIN_DMG_MP,		tStat.aryStat[PVP_ADD_ELE_MIN_DAM]);
	AddEffectValue(ABILITY_MAX_DMG_MP,		tStat.aryStat[PVP_ADD_ELE_MAX_DAM]);
	AddEffectValue(ABILITY_SPEED_X,			tStat.aryStat[PVP_ADD_Speed_X]);
	AddEffectValue(ABILITY_SPEED_Y,			tStat.aryStat[PVP_ADD_Speed_Y]);
	AddEffectValue(ABILITY_ROPE_SPEED_X,	tStat.aryStat[PVP_ADD_Rope_Speed_X]);
	AddEffectValue(ABILITY_ROPE_SPEED_Y,	tStat.aryStat[PVP_ADD_Rope_Speed_Y]);
	AddEffectValue(ABILITY_WATER,			tStat.aryStat[PVP_ADD_WATER]);
	AddEffectValue(ABILITY_WIND,			tStat.aryStat[PVP_ADD_WIND]);
	AddEffectValue(ABILITY_FIRE,			tStat.aryStat[PVP_ADD_FIRE]);
	AddEffectValue(ABILITY_EARTH,			tStat.aryStat[PVP_ADD_EARTH]);
	AddEffectValue(ABILITY_ABSOLUT_DMG_INC,	tStat.aryStat[PVP_ADD_DAMAGE_ABSOLUTE]);
	AddEffectValue(ABILITY_ABSOLUT_DMG_DEC,	tStat.aryStat[PVP_ADD_REDUCE_DAMAGE_ABSOLUTE]);
	AddEffectValue(ABILITY_PENETRATION,		tStat.aryStat[PVP_ADD_DEF_PENETRATION]);
	AddEffectValue(ABILITY_PENETRATION_MP,	tStat.aryStat[PVP_ADD_ELE_PENETRATION]);
	AddEffectValue(ABILITY_JUMP_AP,			tStat.aryStat[PVP_ADD_JUMP_ATK]);
	AddEffectValue(ABILITY_NORMAL_AP,		tStat.aryStat[PVP_ADD_NORMAL]);
	AddEffectValue(ABILITY_HEAVY_AP,		tStat.aryStat[PVP_ADD_HEAVY]);
	SetBasicValue(ABILITY_CRI_DMG,			tStat.aryStat[PVP_BASE_CRITICAL_DAMAGE]);
	SetBasicValue(ABILITY_ELE_CRI_DMG,		tStat.aryStat[PVP_BASE_ELE_CRITICAL_DAMAGE]);
	SetBasicValue(ABILITY_RHP_FACTOR,		tStat.aryStat[PVP_ADD_RECV_HP_FACTOR]);
	SetBasicValue(ABILITY_RSP_FACTOR,		tStat.aryStat[PVP_ADD_RECV_SP_FACTOR]);
	AddEffectValue(ABILITY_PHY_HIT_RATE,	tStat.aryStat[PVP_ADD_PHY_HIT_RATE]);
	AddEffectValue(ABILITY_ELE_HIT_RATE,	tStat.aryStat[PVP_ADD_ELE_HIT_RATE]);
	AddEffectValue(ABILITY_PHY_DODGE_RATE,	tStat.aryStat[PVP_ADD_PHY_DODGE_RATE]);
	AddEffectValue(ABILITY_ELE_DODGE_RATE,	tStat.aryStat[PVP_ADD_ELE_DODGE_RATE]);
	AddEffectValue(ABILITY_PHY_BACK_DAM,	tStat.aryStat[PVP_ADD_BACK_DAM]);
	AddEffectValue(ABILITY_ELE_BACK_DAM,	tStat.aryStat[PVP_ADD_ELE_BACK_DAM]);
	AddEffectValue(ABILITY_ATK_ADD_FACTOR,	tStat.aryStat[PVP_ADD_ATK_ADD_FACTOR]);
	AddEffectValue(ABILITY_ATK_RATIO_FACTOR,tStat.aryStat[PVP_ADD_ATK_RATIO_FACTOR]);
	AddEffectValue(ABILITY_ELE_ADD_FACTOR,	tStat.aryStat[PVP_ADD_ELE_ADD_FACTOR]);
	AddEffectValue(ABILITY_ELE_RATIO_FACTOR,tStat.aryStat[PVP_ADD_ELE_RATIO_FACTOR]);
	AddEffectValue(ABILITY_ABSOLUT_MP_DMG_INC,tStat.aryStat[PVP_ADD_ELE_DAMAGE_ABSOLUTE]);
	AddEffectValue(ABILITY_ABSOLUT_MP_DMG_DEC,tStat.aryStat[PVP_ADD_ELE_REDUCE_DAMAGE_ABSOLUTE]);
	AddEffectValue(ABILITY_WATER_MIN_DAM,	tStat.aryStat[PVP_ADD_WATER_MIN_DAM]);
	AddEffectValue(ABILITY_WATER_MAX_DAM,	tStat.aryStat[PVP_ADD_WATER_MAX_DAM]);
	AddEffectValue(ABILITY_WIND_MIN_DAM,	tStat.aryStat[PVP_ADD_WIND_MIN_DAM]);
	AddEffectValue(ABILITY_WIND_MAX_DAM,	tStat.aryStat[PVP_ADD_WIND_MAX_DAM]);
	AddEffectValue(ABILITY_FIRE_MIN_DAM,	tStat.aryStat[PVP_ADD_FIRE_MIN_DAM]);
	AddEffectValue(ABILITY_FIRE_MAX_DAM,	tStat.aryStat[PVP_ADD_FIRE_MAX_DAM]);
	AddEffectValue(ABILITY_EARTH_MIN_DAM,	tStat.aryStat[PVP_ADD_EARTH_MIN_DAM]);
	AddEffectValue(ABILITY_EARTH_MAX_DAM,	tStat.aryStat[PVP_ADD_EARTH_MAX_DAM]);
	AddEffectValue(ABILITY_WATER_RES,		tStat.aryStat[PVP_ADD_RES_WATER]);
	AddEffectValue(ABILITY_WIND_RES,		tStat.aryStat[PVP_ADD_RES_WIND]);
	AddEffectValue(ABILITY_FIRE_RES,		tStat.aryStat[PVP_ADD_RES_FIRE]);
	AddEffectValue(ABILITY_EARTH_RES,		tStat.aryStat[PVP_ADD_RES_EARTH]);
	AddEffectValue(ABILITY_LV_FACTOR,		(CHAR_LIMIT_LV-GetLevel()));
	SetMHPBasic	(GetBasicValue_ABILITY_MHP());
	SetMSPBasic	(GetBasicValue_ABILITY_MSP());

	return ;
}

// ÇÇ°Ý½Ã
int CPC::OnAttacked(int /*iDemage*/)
{

	return 0;
}

int CPC::OnKnockBack(int iValue, UINT64 uiAction, KNOCKBACK_INFO& Info)
{
	if( !IsDead() )
	{
		m_pkCoordPhysics->SetKnockBack(Info);
		if( uiAction )
		{
			UINT64 uiCurAction = m_pkCoordPhysics->GetCurAction();
			if( (uiCurAction & ACTION_BEATTACKED) ||
				(uiCurAction & ACTION_CRITICAL_BEATTACKED) ||
				(uiCurAction & ACTION_BEATTACKED_DOWN))
				SetAccmulateIncDemage(iValue);

			SetAction(uiAction);
		}
		else
		{
			if( Info.bKnockBack )
			{
				RESULTCODE resultCode = LT_NO_ERROR;
				CPacketComposer packet(ACTION_SC_KNOCKBACK);
				packet << resultCode;
				packet << GetGUID();

				LT_KNOCKBACK KnockBackInfo;
				KnockBackInfo.bKnockBack = Info.bKnockBack;
				KnockBackInfo.fKnockTime = Info.fKnockBackTime;
				KnockBackInfo.fKnockVelocityX = Info.fKnockBackVelocityX;
				KnockBackInfo.fKnockVelocityY = Info.fKnockBackVelocityY;

				KnockBackInfo.bDelay = true;
				KnockBackInfo.fDelayTime = Info.fDelayTime;

				packet.PushBack(&KnockBackInfo,sizeof(LT_KNOCKBACK));
				CPCMain::SendPacketToAroundRegions(this,packet);
			}
		}
	}

	return 0;
}

void CPC::SetState(GOB_STATE_TYPE state)
{
	//unsigned int uiAniIndex = 0;
	m_eCurSeqIndex = GOB_SEQ_NULL;
	
	switch( state )
	{
	case GOB_STATE_DROP:
		m_eCurSeqIndex = GOB_SEQ_FALL;
		break;
	
	case GOB_STATE_LAND:
		m_eCurSeqIndex = GOB_SEQ_LAND;
		break;

	case GOB_STATE_STAND:
		m_eCurSeqIndex = GOB_SEQ_STAND;
		break;

	case GOB_STATE_VERTICAL_STAND:
		if( m_pkCoordPhysics->GetMoveVerType() == 0 )
			m_eCurSeqIndex = GOB_SEQ_LADDER_STOP;
		else
			m_eCurSeqIndex = GOB_SEQ_VERROPE_STOP;
		break;

	case GOB_STATE_HANGING_STAND:
		m_eCurSeqIndex = GOB_SEQ_HANGING_STOP;
		break;

	case GOB_STATE_WALK:
		m_eCurSeqIndex = GOB_SEQ_WALK;
		break;

	case GOB_STATE_RUN:
		m_eCurSeqIndex = GOB_SEQ_RUN;
		break;

	case GOB_STATE_RUN_STOP:
		m_eCurSeqIndex = GOB_SEQ_RUN_STOP;
		break;

	case GOB_STATE_UP:
		if( m_pkCoordPhysics->GetMoveVerType() == 0 )
			m_eCurSeqIndex = GOB_SEQ_LADDER_MOVE_UP;
		else
			m_eCurSeqIndex = GOB_SEQ_VERROPE_MOVE_UP;
		break;

	case GOB_STATE_DOWN:
		if( m_pkCoordPhysics->GetMoveVerType() == 0 )
			m_eCurSeqIndex = GOB_SEQ_LADDER_MOVE_DOWN;
		else
			m_eCurSeqIndex = GOB_SEQ_VERROPE_MOVE_DOWN;
		break;

	case GOB_STATE_HANGING:
		m_eCurSeqIndex = GOB_SEQ_HANGING_MOVE;
		break;

	case GOB_STATE_JUMP:
		m_eCurSeqIndex = GOB_SEQ_JUMP;
		break;

	case GOB_STATE_ATTACK_SPEEDY:
		if( m_eRevAttackSeqIndex == GOB_SEQ_JUMP_ATTACK_NORMAL01 ||
			m_eRevAttackSeqIndex == GOB_SEQ_JUMP_ATTACK_HEAVY01 )
		{
			if( m_uiCurAction == ACTION_STOP )
				m_eRevAttackSeqIndex = GOB_SEQ_ATTACK_NORMAL01;
		}

		m_eCurSeqIndex = m_eRevAttackSeqIndex;
		break;

	case GOB_STATE_ATTACK_MIGHTY:
		if( m_eRevAttackSeqIndex == GOB_SEQ_JUMP_ATTACK_NORMAL01 ||
			m_eRevAttackSeqIndex == GOB_SEQ_JUMP_ATTACK_HEAVY01 )
		{
			if( m_uiCurAction == ACTION_STOP )
				m_eRevAttackSeqIndex = GOB_SEQ_ATTACK_HEAVY01;
		}

		m_eCurSeqIndex = m_eRevAttackSeqIndex;
		break;
	
	case GOB_STATE_ATTACKED:
		m_eCurSeqIndex = GOB_SEQ_DAMAGE_NORMAL01;
		break;
	
	case GOB_STATE_CRITICAL_ATTACKED:
		m_eCurSeqIndex = GOB_SEQ_DAMAGE_CRITICAL;
		break;

	case GOB_STATE_DEAD:
		m_eCurSeqIndex = GOB_SEQ_DEAD;
		break;

	case GOB_STATE_LOOTING:
		m_eCurSeqIndex = GOB_SEQ_LOOTING;
		break;

	case GOB_STATE_LOOTING_STAND:
		m_eCurSeqIndex = GOB_SEQ_LOOTING_STAND;
		break;

	case GOB_STATE_SIT_DOWN:
		m_eCurSeqIndex = GOB_SEQ_SIT_DOWN;
		break;

	case GOB_STATE_SIT_WAIT:
		m_eCurSeqIndex = GOB_SEQ_SIT_WAIT;
		break;

	case GOB_STATE_SIT_STAND:
		m_eCurSeqIndex = GOB_SEQ_SIT_STAND;
		break;

	case GOB_STATE_GUARD:
		m_eCurSeqIndex = GOB_SEQ_GUARD;
		break;

	case GOB_STATE_GUARD_DAMAGE:
		m_eCurSeqIndex = GOB_SEQ_GUARD_DAMAGE;
		break;

	case GOB_STATE_ATTACKED_DOWN:
		m_eCurSeqIndex = GOB_SEQ_DOWN;
		break;

	case GOB_STATE_ATTACKED_DOWN_STAND:
		m_eCurSeqIndex = GOB_SEQ_DOWN_STAND;
		break;

	case GOB_STATE_ENCHANTTING:
		m_eCurSeqIndex = GOB_SEQ_ENCHANTTING;
		break;

	case GOB_STATE_ENCHANT_RESULT:
		m_eCurSeqIndex = m_eRevAttackSeqIndex;
		break;

	case GOB_STATE_USERSHOP:
		m_eCurSeqIndex = m_eRevAttackSeqIndex;
		break;

	default:
		m_eCurSeqIndex = GOB_SEQ_STAND;
		break;
	}
}

bool CPC::SetAction(UINT64 uiAction, bool bSendPacket)
{
	if( !(m_uiCurAction & ACTION_SKILL) && !(uiAction & ACTION_SKILL) )
	{
		if( m_uiCurAction == uiAction &&
			!((uiAction & ACTION_BEATTACKED) ||
			  (uiAction & ACTION_CRITICAL_BEATTACKED) ||
			  (uiAction & ACTION_BEATTACKED_DOWN) ||
			  (uiAction & ACTION_ATTACK_SPEEDY) ||
			  (uiAction & ACTION_ATTACK_MIGHTY)) )
			return false;
	}

	return SetAction1(uiAction, bSendPacket);

	//int iOldAniIndex = GetCurAnimationIndex();

	//if( uiAction == ACTION_STOP )
 //		SetState(GOB_STATE_STAND);
	//else if( uiAction == ACTION_VERTICAL_STOP )
	//	SetState(GOB_STATE_VERTICAL_STAND);
	//else if( uiAction == ACTION_HANGING_STOP )
	//	SetState(GOB_STATE_HANGING_STAND);
	//else if( uiAction & ACTION_RUN_STOP )
	//	SetState(GOB_STATE_RUN_STOP);
	//else if( uiAction & ACTION_MOVE_LAND )
	//	SetState(GOB_STATE_LAND);
	//else if( uiAction & ACTION_DEAD )
	//	SetState(GOB_STATE_DEAD);
	//else
	//{
	//	if( uiAction & ACTION_MOVE_LEFT ||
	//		uiAction & ACTION_MOVE_RIGHT )
	//		SetState(GOB_STATE_WALK);

	//	if( uiAction & ACTION_RUN_LEFT ||
	//		uiAction & ACTION_RUN_RIGHT )
	//		SetState(GOB_STATE_RUN);
	//	
	//	if( uiAction & ACTION_MOVE_HANGING_LEFT ||
	//		uiAction & ACTION_MOVE_HANGING_RIGHT )
	//		SetState(GOB_STATE_HANGING);

	//	if( uiAction & ACTION_MOVE_UP )
	//		SetState(GOB_STATE_UP);
	//	else if( uiAction & ACTION_MOVE_DOWN )
	//		SetState(GOB_STATE_DOWN);

	//	if( uiAction & ACTION_MOVE_JUMP )
	//		SetState(GOB_STATE_JUMP);
	//	else if( uiAction & ACTION_MOVE_DROP )
	//		SetState(GOB_STATE_DROP);
	//	
	//	if( uiAction & ACTION_ATTACK_SPEEDY )
	//		SetState(GOB_STATE_ATTACK_SPEEDY);
	//	else if( uiAction & ACTION_ATTACK_MIGHTY )
	//		SetState(GOB_STATE_ATTACK_MIGHTY);

	//	if( uiAction & ACTION_BEATTACKED )
	//		SetState(GOB_STATE_ATTACKED);
	//	else if( uiAction & ACTION_CRITICAL_BEATTACKED )
	//		SetState(GOB_STATE_CRITICAL_ATTACKED);
	//	else if( uiAction & ACTION_BEATTACKED_DOWN )
	//		SetState(GOB_STATE_ATTACKED_DOWN);
	//	else if( uiAction & ACTION_BEATTACKED_DOWN_STAND )
	//		SetState(GOB_STATE_ATTACKED_DOWN_STAND);


	//	if( uiAction & ACTION_LOOTING )
	//		SetState(GOB_STATE_LOOTING);
	//	else if( uiAction & ACTION_LOOTING_STAND )
	//		SetState(GOB_STATE_LOOTING_STAND);

	//	if( uiAction & ACTION_SIT_DOWN )
	//		SetState(GOB_STATE_SIT_DOWN);
	//	if( uiAction & ACTION_SIT_WAIT )
	//		SetState(GOB_STATE_SIT_WAIT);
	//	else if( uiAction & ACTION_SIT_STAND )
	//		SetState(GOB_STATE_SIT_STAND);

	//	if( uiAction & ACTION_GUARD )
	//		SetState(GOB_STATE_GUARD);
	//	else if( uiAction & ACTION_GUARD_DAMAGE )
	//		SetState(GOB_STATE_GUARD_DAMAGE);

	//	if( uiAction & ACTION_ENCHANTTING )
	//		SetState(GOB_STATE_ENCHANTTING);
	//	else if( uiAction & ACTION_ENCHANT_RESULT )
	//		SetState(GOB_STATE_ENCHANT_RESULT);

	//	if( uiAction & ACTION_USERSHOP )
	//		SetState(GOB_STATE_USERSHOP);
	//}	
	//
	//unsigned int uiAniIndex = 0;
	//if( uiAction & ACTION_SKILL )
	//	uiAniIndex = GetAnimationIndex(m_uiCurActivitySkillID, true);
	//else
	//	uiAniIndex = GetAnimationIndex(m_eCurSeqIndex, false);
	//
	//m_fCurAnimationAccumulateTime = GetBattleSystem()->GetAccumulateTimeForPCAttackee(uiAniIndex);
	//m_pkCoordPhysics->SetActionTime(m_fCurAnimationAccumulateTime);
	//SetCurAnimationIndex(uiAniIndex);
	//SetCurFrameTickTime(0.0f);
	//
	//if(!CPCMain::MotionEffect(this, uiAniIndex, iOldAniIndex) ) return false;
	//if( uiAction != m_uiCurAction)
	//{
	//	CPCMain::RemoveEffectByActionChange(this, uiAction);

	//	// ¾×¼Ç º¯°æ¿¡ µû¸¥ ÀÌÆÑÆ®°ªÀÇ ¹«È¿È­.
	//	//PCMain.DisableEffectByActionChange(this, m_uiCurAction);
	//	CPCMain::DisableEffectByActionChange(this, uiAction);

	//	// ¾×¼Ç º¯°æ¿¡ µû¸¥ ¹«È¿È­µÈ ÀÌÆÑÆ®°ªÀÇ À¯È¿È­.
	//	CPCMain::EnableEffectByActionChange(this, uiAction);

	//}

	//m_uiCurAction = uiAction;
	//if( !(uiAction & ACTION_BEATTACKED) && !(uiAction & ACTION_CRITICAL_BEATTACKED) &&
	//	!(uiAction & ACTION_BEATTACKED_DOWN) )
	//	m_iAccmulateDemage = 0;

	//if( uiAction & ACTION_ATTACK_SPEEDY )
	//	SetAttackCommand(ACTION_ATTACK_SPEEDY);
	//else if( uiAction & ACTION_ATTACK_MIGHTY )
	//	SetAttackCommand(ACTION_ATTACK_MIGHTY);
	//else
	//	SetAttackCommand(ACTION_NULL);

	//MOVE_INFO* pMoveInfo = NULL;
	//if( m_uiCurAction & ACTION_SKILL )
	//{
	//	CSkillInfo* pkSkill = GetSkillMgr()->GetSkillInfo(m_uiCurActivitySkillID);
	//	if( pkSkill )
	//	{
	//		if( pkSkill->m_MoveInfo.iSpeedX || pkSkill->m_MoveInfo.iSpeedY )
	//			pMoveInfo = &pkSkill->m_MoveInfo;
	//	}
	//}
	//else
	//{
	//	CMotionInfo* pMotion = GetMotionMgr()->GetMotionInfo(uiAniIndex);
	//	if( pMotion )
	//	{
	//		if( pMotion->m_MoveInfo.iSpeedX || pMotion->m_MoveInfo.iSpeedY )
	//			pMoveInfo = &pMotion->m_MoveInfo;
	//	}
	//}

	//CMovingObject::SetAction(uiAction);

	//if( pMoveInfo )
	//{
	//	ACTIVE_VEL_INFO Info;

	//	// ¾Æ·¡¿¡¼­ ¸ðµç ¿ä¼Ò¿¡ ´ëÇÑ ÇÒ´çÀÌ ÀÖÀ¸¹Ç·Î ºÒÇÊ¿ä
	//	//ZeroMemory(&Info, sizeof(ACTIVE_VEL_INFO));

	//	Info.bEnable = true;
	//	Info.fVelocityY = (float)pMoveInfo->iSpeedY;
	//	Info.fTime = (float)pMoveInfo->iSpeedTime / 100.0f;

	//	if( m_pkCoordPhysics->GetDirection() == FACING_LEFT )
	//		Info.fVelocityX = -(float)pMoveInfo->iSpeedX;
	//	else
	//		Info.fVelocityX = (float)pMoveInfo->iSpeedX;

	//	Info.bDelay = true;
	//	Info.fDelayTime = (float)pMoveInfo->iSpeedDelayTime / 100.0f;
	//	Info.fAccmulateTime = 0.f;

	//	m_pkCoordPhysics->SetActicityVelocity(Info);
	//}

	//bool bSuccessSendPacket = true;
	//if( bSendPacket )
	//{
	//	if( m_uiCurAction & ACTION_SKILL )
	//		return true;
	//	else
	//		bSuccessSendPacket = SendActionPacket(m_uiCurAction);
	//}

	//return bSuccessSendPacket;
}




bool CPC::SetAction1(UINT64 uiAction, bool bSendPacket)
{
	//if( !(m_uiCurAction & ACTION_SKILL) && !(uiAction & ACTION_SKILL) )
	//{
	//	if( m_uiCurAction == uiAction &&
	//		!((uiAction & ACTION_BEATTACKED) ||
	//		  (uiAction & ACTION_CRITICAL_BEATTACKED) ||
	//		  (uiAction & ACTION_BEATTACKED_DOWN) ||
	//		  (uiAction & ACTION_ATTACK_SPEEDY) ||
	//		  (uiAction & ACTION_ATTACK_MIGHTY)) )
	//		return false;
	//}

	int iOldAniIndex = GetCurAnimationIndex();

	if( uiAction == ACTION_STOP )
 		SetState(GOB_STATE_STAND);
	else if( uiAction == ACTION_VERTICAL_STOP )
		SetState(GOB_STATE_VERTICAL_STAND);
	else if( uiAction == ACTION_HANGING_STOP )
		SetState(GOB_STATE_HANGING_STAND);
	else if( uiAction & ACTION_RUN_STOP )
		SetState(GOB_STATE_RUN_STOP);
	else if( uiAction & ACTION_MOVE_LAND )
		SetState(GOB_STATE_LAND);
	else if( uiAction & ACTION_DEAD )
		SetState(GOB_STATE_DEAD);
	else
	{
		if( uiAction & ACTION_MOVE_LEFT ||
			uiAction & ACTION_MOVE_RIGHT )
			SetState(GOB_STATE_WALK);

		if( uiAction & ACTION_RUN_LEFT ||
			uiAction & ACTION_RUN_RIGHT )
			SetState(GOB_STATE_RUN);
		
		if( uiAction & ACTION_MOVE_HANGING_LEFT ||
			uiAction & ACTION_MOVE_HANGING_RIGHT )
			SetState(GOB_STATE_HANGING);

		if( uiAction & ACTION_MOVE_UP )
			SetState(GOB_STATE_UP);
		else if( uiAction & ACTION_MOVE_DOWN )
			SetState(GOB_STATE_DOWN);

		if( uiAction & ACTION_MOVE_JUMP )
			SetState(GOB_STATE_JUMP);
		else if( uiAction & ACTION_MOVE_DROP )
			SetState(GOB_STATE_DROP);
		
		if( uiAction & ACTION_ATTACK_SPEEDY )
			SetState(GOB_STATE_ATTACK_SPEEDY);
		else if( uiAction & ACTION_ATTACK_MIGHTY )
			SetState(GOB_STATE_ATTACK_MIGHTY);

		if( uiAction & ACTION_BEATTACKED )
			SetState(GOB_STATE_ATTACKED);
		else if( uiAction & ACTION_CRITICAL_BEATTACKED )
			SetState(GOB_STATE_CRITICAL_ATTACKED);
		else if( uiAction & ACTION_BEATTACKED_DOWN )
			SetState(GOB_STATE_ATTACKED_DOWN);
		else if( uiAction & ACTION_BEATTACKED_DOWN_STAND )
			SetState(GOB_STATE_ATTACKED_DOWN_STAND);


		if( uiAction & ACTION_LOOTING )
			SetState(GOB_STATE_LOOTING);
		else if( uiAction & ACTION_LOOTING_STAND )
			SetState(GOB_STATE_LOOTING_STAND);

		if( uiAction & ACTION_SIT_DOWN )
			SetState(GOB_STATE_SIT_DOWN);
		if( uiAction & ACTION_SIT_WAIT )
			SetState(GOB_STATE_SIT_WAIT);
		else if( uiAction & ACTION_SIT_STAND )
			SetState(GOB_STATE_SIT_STAND);

		if( uiAction & ACTION_GUARD )
			SetState(GOB_STATE_GUARD);
		else if( uiAction & ACTION_GUARD_DAMAGE )
			SetState(GOB_STATE_GUARD_DAMAGE);

		if( uiAction & ACTION_ENCHANTTING )
			SetState(GOB_STATE_ENCHANTTING);
		else if( uiAction & ACTION_ENCHANT_RESULT )
			SetState(GOB_STATE_ENCHANT_RESULT);

		if( uiAction & ACTION_USERSHOP )
			SetState(GOB_STATE_USERSHOP);
	}	
	
	unsigned int uiAniIndex = 0;
	if( uiAction & ACTION_SKILL )
		uiAniIndex = GetAnimationIndex(m_uiCurActivitySkillID, true);
	else
		uiAniIndex = GetAnimationIndex(m_eCurSeqIndex, false);
	
	m_fCurAnimationAccumulateTime = GetBattleSystem()->GetAccumulateTimeForPCAttackee(uiAniIndex);
	m_pkCoordPhysics->SetActionTime(m_fCurAnimationAccumulateTime);
	SetCurAnimationIndex(uiAniIndex);
	SetCurFrameTickTime(0.0f);
	
	if(!CPCMain::MotionEffect(this, uiAniIndex, iOldAniIndex) ) return false;
	if( uiAction != m_uiCurAction)
	{
		CPCMain::RemoveEffectByActionChange(this, uiAction);

		// ¾×¼Ç º¯°æ¿¡ µû¸¥ ÀÌÆÑÆ®°ªÀÇ ¹«È¿È­.
		//PCMain.DisableEffectByActionChange(this, m_uiCurAction);
		CPCMain::DisableEffectByActionChange(this, uiAction);

		// ¾×¼Ç º¯°æ¿¡ µû¸¥ ¹«È¿È­µÈ ÀÌÆÑÆ®°ªÀÇ À¯È¿È­.
		CPCMain::EnableEffectByActionChange(this, uiAction);

	}

	m_uiCurAction = uiAction;
	if( !(uiAction & ACTION_BEATTACKED) && !(uiAction & ACTION_CRITICAL_BEATTACKED) &&
		!(uiAction & ACTION_BEATTACKED_DOWN) )
		m_iAccmulateDemage = 0;

	if( uiAction & ACTION_ATTACK_SPEEDY )
		SetAttackCommand(ACTION_ATTACK_SPEEDY);
	else if( uiAction & ACTION_ATTACK_MIGHTY )
		SetAttackCommand(ACTION_ATTACK_MIGHTY);
	else
		SetAttackCommand(ACTION_NULL);

	MOVE_INFO* pMoveInfo = NULL;
	if( m_uiCurAction & ACTION_SKILL )
	{
		CSkillInfo* pkSkill = GetSkillMgr()->GetSkillInfo(m_uiCurActivitySkillID);
		if( pkSkill )
		{
			if( pkSkill->m_MoveInfo.iSpeedX || pkSkill->m_MoveInfo.iSpeedY )
				pMoveInfo = &pkSkill->m_MoveInfo;
		}
	}
	else
	{
		CMotionInfo* pMotion = GetMotionMgr()->GetMotionInfo(uiAniIndex);
		if( pMotion )
		{
			if( pMotion->m_MoveInfo.iSpeedX || pMotion->m_MoveInfo.iSpeedY )
				pMoveInfo = &pMotion->m_MoveInfo;
		}
	}

	CMovingObject::SetAction(uiAction);

	if( pMoveInfo )
	{
		ACTIVE_VEL_INFO Info;

		// ¾Æ·¡¿¡¼­ ¸ðµç ¿ä¼Ò¿¡ ´ëÇÑ ÇÒ´çÀÌ ÀÖÀ¸¹Ç·Î ºÒÇÊ¿ä
		//ZeroMemory(&Info, sizeof(ACTIVE_VEL_INFO));

		Info.bEnable = true;
		Info.fVelocityY = (float)pMoveInfo->iSpeedY;
		Info.fTime = (float)pMoveInfo->iSpeedTime / 100.0f;

		if( m_pkCoordPhysics->GetDirection() == FACING_LEFT )
			Info.fVelocityX = -(float)pMoveInfo->iSpeedX;
		else
			Info.fVelocityX = (float)pMoveInfo->iSpeedX;

		Info.bDelay = true;
		Info.fDelayTime = (float)pMoveInfo->iSpeedDelayTime / 100.0f;
		Info.fAccmulateTime = 0.f;

		m_pkCoordPhysics->SetActicityVelocity(Info);
	}

	bool bSuccessSendPacket = true;
	if( bSendPacket )
	{
		if( m_uiCurAction & ACTION_SKILL )
			return true;
		else
			bSuccessSendPacket = SendActionPacket(m_uiCurAction);
	}

	return bSuccessSendPacket;
}




bool CPC::SetSkill(unsigned int uiSkillID)
{
	m_uiCurActivitySkillID = uiSkillID;
	return SetAction(ACTION_SKILL);
}

unsigned int CPC::GetAnimationIndex(unsigned int uiKeyIndex, bool bSkill)
{
	unsigned int uiAniIndex = 0;
	if( !bSkill )
	{
		int iMotionType = GetAttackMotionTypeID();
		if( iMotionType == 0 )
			iMotionType = 1;

		uiAniIndex = GetGOBSeqKey(iMotionType, uiKeyIndex, GetClass());
	}
	else
	{
		CSkillInfo* pkSkill = GetSkillMgr()->GetSkillInfo(uiKeyIndex);
		if( pkSkill )
		{

			uiAniIndex = pkSkill->m_iMotionID;

			if( m_bBucklerEquip )
				uiAniIndex = pkSkill->m_iMotionIDForBuckler;

		}
	}

	return uiAniIndex;
}

bool CPC::SendActionPacket(UINT64 uiAction)
{
	RESULTCODE resultCode = LT_NO_ERROR;
	LT_POSITION	posInfo = {0,};

	if(!GetPosInfo(&posInfo))
	{
		OutputDebugString("------------------PosInfo failed\n");
		return false;
	}

	//command_convert::Encode(uiAction,0,uiCommandBuf);

	CPacketComposer packet(ACTION_SC_COMMAND);
	packet << resultCode;
	packet << GetGUID();
	packet << uiAction;
	packet << (unsigned int)m_eCurSeqIndex;
	packet.PushBack(&posInfo,sizeof(LT_POSITION));

	return CPCMain::SendPacketToAroundRegions(this,packet);
}

void CPC::SendSkillPacket(unsigned int uiSkillID)
{
	RESULTCODE resultCode = LT_NO_ERROR;
	LT_POSITION	posInfo = {0,};

	if(!GetPosInfo(&posInfo))
		return;

	CPacketComposer packet(SKILL_SC_USING);
	packet << resultCode;
	packet << GetGUID();
	packet << uiSkillID;
	packet.PushBack(&posInfo,sizeof(LT_POSITION));

	CPCMain::SendPacketToAroundRegions(this,packet);
}

bool CPC::SaveDB(CODBC4GameDB *pGameDB)
{ 
#ifndef _WITH_MSGQUEUE_EX


#else
	// 2005.12.22 dhpark PC°¡ DB¿¡¼­ Á¤º¸¸¦ ¹Þ±âÀü¿¡ Á¾·áÇÏ¸é CharID°¡ 0ÀÎ»óÅÂÀÔ´Ï´Ù. ÀÌ¶§´Â ÀúÀåÇÒÇÊ¿ä¾øÀ½
	if(0 == GetCharID()) return false;

	QUICK_SLOT		QuickSlot[MAX_QUICK_SLOT] = {0,};
	memcpy(&QuickSlot,GetQuickSlotInfo().m_QuickSlot,sizeof(QUICK_SLOT)*MAX_QUICK_SLOT);
	if(!pGameDB->ExSetPCQuickSlot2(GetCharID(), QuickSlot))
	{
		/** Logging*/
	}
	// ·Î±×¾Æ¿ô Ã³¸®
	{
		DBDataPC dbData4PC = {0,};
		GetBasicInfo(dbData4PC);

		if(!pGameDB->Ex_PCStatus_Logout(GetCharID(), &dbData4PC))
		{
			// logging
		}
	}

	///////////////////////////////////////////////////////////////////////////
	////
	//// Game Options
	////{
	//	UINT16 uiGameOptions = GetGameOptions();
	//	if(!pGameDB->GameOption_Set(GetCharID(),uiGameOptions))
	//	{
	//		// logging
	//	}
	////}

#endif

	return true;

} 



bool CPC::AddExp(EXP iExp)
{

	if(iExp == 0) return false;
	
	EXP iRExp = m_iExp + iExp;
	if(0 > iRExp) iRExp = 0; // 2005.09.06 dhpark 0¹Ì¸¸ÀÌ¸é 0À¸·Î º¸Á¤ÇÕ´Ï´Ù.
	m_iExp = iRExp;
	
	// °æÇèÄ¡ È¹µæ Á¦ÇÑ
	if(m_iExp > GetLevelUpMgr()->GetLimitExp())
		m_iExp = GetLevelUpMgr()->GetLimitExp() ;


	return true;
}


bool CPC::AddMoney(__int64 iMoney)
{
//	const __int64 MAX_MONEY = 999999999999; // pc_status  ¹®¼­¿¡ ¼³Á¤. // ÄÁÅÙÃ÷¿¡ µû¶ó¼­ ¿ÜºÎ¿¡¼­ ¸·¾Æ¼­ ¿©±â±îÁö µé¾î¿ÀÁö ¾Ê¾Æ¾ß ÇÏ´Â °æ¿ìµµ ÀÖÀ½.

	if(iMoney == 0) return false;

	__int64 iRMoney = GetMoney() + iMoney;
    if( 0 > iRMoney) iRMoney = 0; // 2005.09.06 dhpark 0¹Ì¸¸ÀÌ¸é 0À¸·Î º¸Á¤ÇÕ´Ï´Ù.
	if( MAX_MONEY < iRMoney )	  // 2008.01.28 Hoony0109 MAX ÃÊ°ú½Ã MAX ·Î º¸Á¤ÇÕ´Ï´Ù.  //if( iRMoney > MAX_MONEY ) return false; 
	{
		char szError[512] = {0,};
		sprintf(szError, "CPC::AddMoney() -- Check PC Status\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], Money() = %d \n", GetName(), GetCharID(), GetMoney());
		SC_ERROR(szError);

		iRMoney = MAX_MONEY;
	}
	SetMoney(iRMoney); 
	return true;
}

bool CPC::AddStorageMoney(__int64 iMoney)
{
	if(iMoney == 0) return false;

	__int64 iRMoney = GetStorageMoney() + iMoney;
	if(0 > iRMoney) iRMoney = 0; // 2005.09.06 dhpark 0¹Ì¸¸ÀÌ¸é 0À¸·Î º¸Á¤ÇÕ´Ï´Ù.
	SetStorageMoney(iRMoney);

	return true;
}

bool CPC::LevelUp()
{

	// ·¹º§»ó½Â
	UINT16 iLevel = GetLevel();
	SetLevel(++iLevel); //º£ÀÌ½º ·¹º§ ¾÷ 
	
	// ½ºÅ³Æ÷ÀÎÆ® ¹èºÐ
	short iSkillPoint = GetLevelUpMgr()->GetSkillPoint(GetLevel(), GetClass());
	AddSkillPoint(iSkillPoint);

	// ½ºÅÈÆ÷ÀÎÆ® ¹èºÐ
	short iStatPoint = GetLevelUpMgr()->GetStatPoint(GetLevel(), GetClass());
	SetStatPoint(iStatPoint);
#ifdef _DEBUG
	DebugPrint("LV(%d): %d, %d", iLevel, GetSkillPoint(),iSkillPoint);
#endif
	
	return true;
}

void CPC::SetStatPoint(short iStatPoint)
{
	if(iStatPoint <= 0) return;

	int iLukProb = GetCurrentValue(ABILITY_LUK_PROB) ;
	int iAtkProb = GetCurrentValue(ABILITY_ATK_PROB) ;
	int iDefProb = GetCurrentValue(ABILITY_DEF_PROB) ;
	int iEleProb = GetCurrentValue(ABILITY_ELE_PROB) ; 

	// 0ÀÌÇÏ°¡ ³ª¿Ã¼ö ¾øÀ½. ±âÈ¹Àû ÀÇµµ.
	if(iLukProb < 0) iLukProb = 0; 
	if(iAtkProb < 0) iAtkProb = 0; 
	if(iDefProb < 0) iDefProb = 0;
	if(iEleProb < 0) iEleProb = 0;

	int iCurrTotalProb = iLukProb + iAtkProb + iDefProb + iEleProb;

	// iStatPoint È½¼ö¸¸Å­ ÁÖ»çÀ§ ±¼¸®±â
	int iAtkAccProb = iAtkProb;
	int iLukAccProb = iAtkAccProb + iLukProb;
	int iEleAccProb = iLukAccProb + iEleProb;
	

	for(int i=0; i< iStatPoint; ++i )
	{
		// È¸´ç ÁÖ»çÀ§ Ã³¸®
		int iResRand= GetRandom(iCurrTotalProb)+1;// 0~iCurrTotalProb		

		// ÇØ´ç¼ýÀÚ°¡ ¼ÓÇÏ´Â ¹üÀ§ Ã£±â
		if( iAtkAccProb >= iResRand )  //ATK
			SetBasicValue(ABILITY_ATK,GetBasicValue(ABILITY_ATK)+1);
		else if(iLukAccProb >= iResRand) // LUK
			SetLUKBasic(GetBasicValue(ABILITY_LUK)+1);
		else if(iEleAccProb >= iResRand) // ELE
			SetELEBasic(GetBasicValue(ABILITY_ELE)+1);
		else
			SetDEFBasic(GetBasicValue(ABILITY_DEF)+1);
	}


}
bool CPC::LevelDown()
{
	// ·¹º§ ÇÏ°­
	UINT16 iLevel = GetLevel();

	short iSkillPoint = GetLevelUpMgr()->GetSkillPoint(iLevel, GetClass());
	AddSkillPoint(-iSkillPoint);

	SetLevel(--iLevel); //º£ÀÌ½º ·¹º§ ¾÷ 
#ifdef _DEBUG
	DebugPrint("LV(%d): %d, %d", iLevel, GetSkillPoint(),iSkillPoint);
#endif

	return true;
}

bool CPC::RefreshLevelStat(PC_STAT &tBaseStat)
{

	//tBaseStat
	SetBaseStat(tBaseStat);

	// ÃÖÁ¾°á°ú ÃßÃâ
	SetHP(GetMaxHP());
	SetSP(GetMaxSP());

	return true;
}


/*
bool CPC::SetStatusChange(STATUS_CHANGE *tStatusPack, STATUS_TYPE tType, UINT8 iValue)
{

	tStatusPack->eType = tType;
	tStatusPack->uiValue = iValue;
	return true;
}
*/
void CPC::MakeStatusPackData(CPacketComposer& packet)
{
	const UINT8 iNumOfLevelUpChange = 15;
	STATUS_CHANGE tStatPack[15]=
	{
		{STATUS_LUK_BASE, GetBasicValue(ABILITY_LUK)},
		{STATUS_ATK_BASE, GetBasicValue(ABILITY_ATK)},
		{STATUS_DEF_BASE, GetBasicValue(ABILITY_DEF)},
		{STATUS_ELE_BASE, GetBasicValue(ABILITY_ELE)},
		{STATUS_MHP_BASE, GetBasicValue(ABILITY_MHP)},
		{STATUS_MSP_BASE, GetBasicValue(ABILITY_MSP)},
		{STATUS_LUK, GetCurrentValue(ABILITY_LUK)},
		{STATUS_ATK, GetCurrentValue(ABILITY_ATK)},
		{STATUS_DEF, GetCurrentValue(ABILITY_DEF)},
		{STATUS_ELE, GetCurrentValue(ABILITY_ELE)},
		{STATUS_MHP, GetCurrentValue(ABILITY_MHP)},
		{STATUS_MSP, GetCurrentValue(ABILITY_MSP)},
		{STATUS_HP, GetHP()},
		{STATUS_SP, GetSP()},
		{STATUS_AMOR, GetCurrentValue(ABILITY_AMOR)},
	};

	packet << iNumOfLevelUpChange;
	packet.PushBack(&tStatPack, sizeof(STATUS_CHANGE)*iNumOfLevelUpChange);
}

bool CPC::GetCharStatInfo(STATUS_INFO* pStatusInfo)
{
	pStatusInfo->ExpInfo.uiCurExp = GetCurrExp();
	pStatusInfo->ExpInfo.uiMinExp = GetBaseExp();
	pStatusInfo->ExpInfo.uiMaxExp = GetNextExp();

	pStatusInfo->StsInfo.Atk[ATK_NORMAL]	= (UINT16)GetCurrentValue(ABILITY_NORMAL_AP);
	pStatusInfo->StsInfo.Atk[ATK_HEAVY]		= (UINT16)GetCurrentValue(ABILITY_HEAVY_AP);

	pStatusInfo->StsInfo.Ele[WIND ]			= (UINT16)GetCurrentValue(ABILITY_WIND);
	pStatusInfo->StsInfo.Ele[WATER]			= (UINT16)GetCurrentValue(ABILITY_WATER);
	pStatusInfo->StsInfo.Ele[EARTH]			= (UINT16)GetCurrentValue(ABILITY_EARTH);
	pStatusInfo->StsInfo.Ele[FIRE ]			= (UINT16)GetCurrentValue(ABILITY_FIRE);

	pStatusInfo->StsInfo.Sts[STAT_LUK][VALUE_BASE] = (UINT16)GetBasicValue(ABILITY_LUK);
	pStatusInfo->StsInfo.Sts[STAT_ELE][VALUE_BASE] = (UINT16)GetBasicValue(ABILITY_ELE);
	pStatusInfo->StsInfo.Sts[STAT_DEF][VALUE_BASE] = (UINT16)GetBasicValue(ABILITY_DEF);
	pStatusInfo->StsInfo.Sts[STAT_ATK][VALUE_BASE] = (UINT16)GetBasicValue(ABILITY_ATK);

	pStatusInfo->StsInfo.Sts[STAT_LUK][VALUE_CURR] = (UINT16)GetCurrentValue(ABILITY_LUK );
	pStatusInfo->StsInfo.Sts[STAT_ELE][VALUE_CURR] = (UINT16)GetCurrentValue(ABILITY_ELE );
	pStatusInfo->StsInfo.Sts[STAT_DEF][VALUE_CURR] = (UINT16)GetCurrentValue(ABILITY_DEF );
	pStatusInfo->StsInfo.Sts[STAT_ATK][VALUE_CURR] = (UINT16)GetCurrentValue(ABILITY_ATK );

	pStatusInfo->iSkillFreePoint = (short) GetSkillPoint();

	pStatusInfo->iAmor			= (short)GetCurrentValue(ABILITY_AMOR);					// ¹æ¾î·Â
	pStatusInfo->iResEarth		= (short)GetCurrentValue(ABILITY_EARTH_RES);				// ÀúÇ×·Â
	pStatusInfo->iResWind		= (short)GetCurrentValue(ABILITY_WIND_RES);				// ÀúÇ×·Â;				// ÀúÇ×·Â
	pStatusInfo->iResWater		= (short)GetCurrentValue(ABILITY_WATER_RES);				// ÀúÇ×·Â;				// ÀúÇ×·Â
	pStatusInfo->iResFire		= (short)GetCurrentValue(ABILITY_FIRE_RES);				// ÀúÇ×·Â;				// ÀúÇ×·Â
	pStatusInfo->iReqLv			= (short)GetCurrentValue(ABILITY_REQ_LV);				// ÀúÇ×·Â;					// Á¦ÇÑ·¹º§
	pStatusInfo->iProbEnchat	= (short)GetCurrentValue(ABILITY_ENCHANT_PROB);				// ÀúÇ×·Â;		

	return true;
}


void CPC::GetEffectStatusInfo(EFFECT_STATUS_INFO& StatusInfo)
{
	
	StatusInfo.uiLevel = GetLevel();
	StatusInfo.uiMHP[VALUE_CURR]	= GetCurrentValue(ABILITY_MHP);					// Base MaxHp, Curr MaxHP
	StatusInfo.uiMHP[VALUE_BASE]	= GetBasicValue(ABILITY_MHP);					// ;					// Base MaxHp, Curr MaxHP
	StatusInfo.uiMSP[VALUE_CURR]	= GetCurrentValue(ABILITY_MSP);					// Base MaxSp, Curr MaxSP
	StatusInfo.uiMSP[VALUE_BASE]	= GetBasicValue(ABILITY_MSP);;					// Base MaxSp, Curr MaxSP
	StatusInfo.uiHP = GetHP();								// NowHP
	StatusInfo.uiSP = GetSP();;		
	StatusInfo.uiRHP = GetCurrentValue(ABILITY_RHP);								// NowHP
	StatusInfo.uiRSP = GetCurrentValue(ABILITY_RSP);								// NowHP
	StatusInfo.Fame[VALUE_CURR] = GetFame();
	StatusInfo.Fame[VALUE_BASE] = GetBasicFame();;
	
	GetCharStatInfo(&StatusInfo.Status);
	GetMovingInfo(StatusInfo.MovingStatus);
	
	return ;
}

void CPC::GetBasicInfo(DBDataPC &tPCData)
{
	tPCData.uiCharID		= GetCharID();
	tPCData.Sex				= GetGender();
	tPCData.uiClass			= GetClass();
	tPCData.iExp			= GetCurrExp();
	tPCData.uiLv			= GetLevel();
	tPCData.iHP			= (short)GetHP();
	tPCData.iSP			= (short)GetSP();

	tPCData.uiMoney			= GetMoney();

	tPCData.uiStageID		= (UINT16)GetStageID();
	tPCData.uiMapGroupID	= (UINT16)GetMapGroupID();
	tPCData.iRevivalMap		= GetRevivalMap();
	tPCData.iTownMap		= GetTownMap();
	tPCData.uiLayer			= (UINT16)GetCoordPhysics()->GetStandLayer();
	tPCData.iX				= (int)GetPosX();
	tPCData.iY				= (int)GetPosY();
	tPCData.uiDir			= (UINT8)GetFacing();

	tPCData.iSkillFreePoint = GetSkillPoint();
	tPCData.iFame			= GetBasicFame();

	tPCData.iGameOptions	= GetGameOptions();
	tPCData.uiPermission	= GetPermission();

	tPCData.Stat[STAT_LUK] = static_cast<short>(GetBasicValue(ABILITY_LUK));
	tPCData.Stat[STAT_ATK] = static_cast<short>(GetBasicValue(ABILITY_ATK));
	tPCData.Stat[STAT_DEF] = static_cast<short>(GetBasicValue(ABILITY_DEF));
	tPCData.Stat[STAT_ELE] = static_cast<short>(GetBasicValue(ABILITY_ELE));

	strcpy(tPCData.szName, GetName());

	tPCData.iTitleID		= (int)GetTitleID();

	memcpy(&tPCData.tExtendData, GetExtendData(), sizeof(USER_EXTEND_DATA ));
}

void CPC::OnDead(KNOCKBACK_INFO& Info)
{
	InitCounter(MASK(BATTLE));
	m_pkCoordPhysics->SetKnockBack(Info);
	SetAction(ACTION_BEATTACKED_DOWN);

	if(PEERTYPE_SERVER_PS == g_iServerType)
		SetRevivalTime(GetTickCount() + PVP_REVIVAL_DELAY*1000);			// 3ºÐÈÄ ÀÚµ¿ ºÎÈ° ÇÁ·Î¼¼½º ½ÃÀÛ
	else
		SetRevivalTime(GetTickCount() + 5*60*1000);			// 3ºÐÈÄ ÀÚµ¿ ºÎÈ° ÇÁ·Î¼¼½º ½ÃÀÛ

	// Á×À½ ¿©ºÎ ·Î±ë
	CPCMain::Log_Char_Etc(this,COSPPacket4Log::LOG_CHAR_ETC::DIE,NULL,0);
}

void CPC::CheckAndUpdateDB()
{
	if(m_dwUpdateDBTime == 0) return ;
	if(m_dwUpdateDBTime < GetTickCount())
	{
		CPCMain::UpdateDB(this);
		return ;
	}
	return ;
}

void CPC::CheckAndRevival()
{
	if(m_dwRevivalTime == 0 || CheckDoing(DOING_CASHSHOP)) 
		return;

	if(m_dwRevivalTime < GetTickCount()) 
	{
		if(PEERTYPE_SERVER_PS == g_iServerType)
			;//CPCMain::Revival(this);
		else
			CPCMain::Revival(this, GetTownMap());
	}
}

bool CPC::IsInvincible()
{
	if( m_pkCoordPhysics == NULL )
		return false;

	GOB_STATE_TYPE eType = m_pkCoordPhysics->GetCurState();
	
	if( eType == GOB_STATE_NULL || eType == GOB_STATE_ATTACKED_DOWN ||
		eType == GOB_STATE_ATTACKED_DOWN_STAND )
		return true;

	return false;
}

bool CPC::IsWeaponChange()
{
	if( m_pkCoordPhysics == NULL )
		return false;

	GOB_STATE_TYPE eType = m_pkCoordPhysics->GetCurState();
	if( eType == GOB_STATE_ATTACK_SPEEDY ||
		eType == GOB_STATE_ATTACK_MIGHTY ||
		eType == GOB_STATE_SKILL )
		return false;

	return true;
}


bool CPC::CheckCoolTime(int iCoolTimeID)
{
	if( iCoolTimeID && (!m_CoolTimeHandler.CheckCoolTime(iCoolTimeID)))
	{
		return false;
	}
	return true;
}

void CPC::ApplyCoolTime(int iNumOfCoolTime, COOL_TIME tCoolTime[], int iEffLv)
{
	bool bResult;

	for(int i=0; i<iNumOfCoolTime; ++i)
	{
		if(tCoolTime[i].iApplyID == 0) continue;

		int iApplyPeriod = (tCoolTime[i].iTime + tCoolTime[i].iTimeSlv * iEffLv)*100;

#ifdef __USE_UINT64_TIMER
		APPLY_COOL_TIME ApplyCoolTime = iApplyPeriod + GetTimerQueue()->TimerGetTickCount();
#else
		APPLY_COOL_TIME ApplyCoolTime = iApplyPeriod + GetCurrentTime();
#endif

		bResult = m_CoolTimeHandler.ApplyCoolTime(tCoolTime[i].iApplyID, ApplyCoolTime);

#ifdef _USE_COOLTIME_SAVE
		if(bResult)
		{
			int iApplyPeriod_1 = iApplyPeriod / 1000; //ÃÊ´ÜÀ§·Î µðºñ¿¡ ÀúÀåÇÑ´Ù

			if(iApplyPeriod_1 >= COOLTIME_SAVE_TIME) //30ºÐÀÌ»óÀÏ¶§¸¸ µðºñ ÀúÀå
				CPCMain::SendPacket_COOLTIME_SD_SET(this, tCoolTime[i].iApplyID, iApplyPeriod_1);
		}
#endif
	}
}

unsigned short CPC::SendCoolTimeInfos(CPacketComposer& packet)
{
	unsigned short iTotalResult = 0;
	unsigned short iPosCount = 0;

	CCoolTimeHandler::COOL_TIME_SAVELIST& tCoolTimeSaveList = m_CoolTimeHandler.GetCoolTimeSaveList();

	CCoolTimeHandler::COOL_TIME_SAVELIST::iterator pos = tCoolTimeSaveList.begin();
	CCoolTimeHandler::COOL_TIME_SAVELIST::iterator end = tCoolTimeSaveList.end();

	iTotalResult = tCoolTimeSaveList.size();

	packet << iTotalResult;

	COOLTIME_DATA tCoolTime = {0,};

	while(pos != end && iTotalResult > iPosCount )
	{
		//tCoolTime.iCoolTimeID= (*pos).first;
		tCoolTime = (*pos).second;

		packet.PushBack( &tCoolTime, sizeof(COOLTIME_DATA));
		iPosCount ++;
		++pos;
	}

	return iTotalResult;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.30 dhpark
// Note		: PCÀÇ À§Ä¡Á¤º¸µéÀ» PCSTATUS_POS ±¸Á¶Ã¼¿¡ ÀúÀåÇÕ´Ï´Ù.
////////////////////////////////////////////////////////////////////////////////
void CPC::MakePos(PCSTATUS_POS* pPos)
{
	if(!pPos) return; // Ä¡¸íÀûÀº ¹ö±×

	// ¾Æ·¡¿¡¼­ ¸ðµç ¿ä¼Ò¿¡ ´ëÇÑ ÇÒ´çÀÌ ÀÖÀ¸¹Ç·Î ºÒÇÊ¿ä
	//ZeroMemory(pPos, sizeof(PCSTATUS_POS));

	pPos->iRevivalMap	= GetRevivalMap();
	pPos->iTownMap		= GetTownMap();
	pPos->uiStageID		= (UINT16)GetStageID();
	pPos->uiMapGroupID	= (UINT16)GetMapGroupID();
	pPos->uiLayer		= (UINT16)GetCoordPhysics()->GetStandLayer();
	pPos->iPosX			= (int)GetPosX();
	pPos->iPosY			= (int)GetPosY();
	pPos->uiDir			= (UINT8)GetFacing();
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.06.21 dhpark
// Note		: ¿þÀÌÆ÷ÀÎÆ®¸¦ µ¥ÀÌÅÍÀÇ ¹è¿­¿¡ º¹»çÇÕ´Ï´Ù.
////////////////////////////////////////////////////////////////////////////////
void CPC::GetWayPoint(int arrWayPoint[])
{
	for(int i=0; i<WAYPOINT_SIZE_DATA; i++)
	{
		arrWayPoint[i] = (int)m_objWayPoint.GetData(i);
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.06.21 dhpark
// Note		: ÇØ´ç ¾ÆÀÌµð(1º£ÀÌ½º)ÀÇ Bit¸¦ true·Î ¼³Á¤ÇÕ´Ï´Ù.
////////////////////////////////////////////////////////////////////////////////
void CPC::SetWayPoint(int iWayPointID)
{
	int iIndex = iWayPointID - 1;
	if(0 > iIndex || WAYPOINT_SIZE_BIT <= iIndex) return;
	m_objWayPoint[iIndex] = true;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.06.21 dhpark
// Note		: µ¥ÀÌÅÍÀÇ ¹è¿­ÀÇ °ªÀ¸·Î ¿þÀÌÆ÷ÀÎÆ®¸¦ ¼³Á¤ÇÕ´Ï´Ù.
////////////////////////////////////////////////////////////////////////////////
void CPC::SetWayPoint(int arrWayPoint[])
{
	for(int i=0; i<WAYPOINT_SIZE_DATA; i++)
	{
		m_objWayPoint.SetData(i, arrWayPoint[i]);
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.06.21 dhpark
// Note		: ÇØ´ç ¾ÆÀÌµð(1º£ÀÌ½º)ÀÇ Bit¸¦ ¹ÝÈ¯ÇÕ´Ï´Ù.
////////////////////////////////////////////////////////////////////////////////
bool CPC::CheckWayPoint(int iWayPointID)
{
	int iIndex = iWayPointID - 1;
	if(0 > iIndex || WAYPOINT_SIZE_BIT <= iIndex) return false;
	return m_objWayPoint[iIndex];
}

// m_stUser ±¸Á¶Ã¼¿¡ ÇöÀç Á¤º¸¸¦ °»½Å
void CPC::UpdateUserInfo()
{
	// º¯°æµÇ´Â Ç×¸ñ¸¸ °»½Å
	m_stUser.uiStageID = (UINT16)GetStageID();
	m_stUser.uiMapGroupID = (UINT16)GetMapGroupID();
	m_stUser.wPCLv = GetLevel();
	m_stUser.byPCClass = GetClass();
#ifdef __ADD_GUILD
	m_stUser.iGNum = GetGuild()->iGNum; // (WORLD_GM_ENTER, USER_GM_REGISTER)¿¡¼­¸¸ MS¿¡ Àû¿ëµÊ. 
#endif
#ifdef __ADD_WORLDTEAM
	m_stUser.uiTeamID = GetTeamID(); // USER_GM_REGISTER¿¡¼­¸¸ MS¿¡ Àû¿ëµÊ. 
#endif
}

void CPC::GiveAura(SynchRegionSet& RegionSet)
{
	if(!GetTeamID()) return ;

	CPC* pPC = NULL;
	CEffectInfo* pEffectInfo = NULL;
	EFFECT NewMemberAuraEff[MAX_CHAR_AURA_EFFECT] = {0,};
	EFFECT OldMemberAuraEff[MAX_CHAR_AURA_EFFECT] = {0,};
	int iNewMemberAuraCount = CPCMain::GetAllAuraEffect((CPC*)this,NewMemberAuraEff);
	CTeam* pTeam = GetTeamMgr()->Find(GetTeamID());
	if(pTeam)
	{
		for(int i=0; i< pTeam->GetMemberCnt(); i++)
		{
			// Ã¤³ÎÀÌ ´Ù¸£¸é ÆÐ½º(ÆÀ¿ùµåÈ­)
			if(g_ServerID != pTeam->GetMember(i)->wServerID) continue;
			pPC = GetPCMgr()->Find(pTeam->GetMember(i)->uiInstanceID);
			CLTAutoPtr<CPC> apPC(pPC);
			if(pPC && (pPC != this))
			{
				if(CPCMain::IsInRegions(pPC, GetStageID(), GetMapGroupID(), RegionSet)) 
				{
					// ½Å±Ô¸É¹ö°¡ ¿À¶ó¿¡ÀÇÇÑ ÆÄ»ýÀÌÆÑÆ® ÁÖ±â
					CPCMain::GiveChildEffectByAllAura(this, iNewMemberAuraCount, NewMemberAuraEff,pPC);

					// ±âÁ¸ ÆÄÆ¼¿øµé·ÎºÎÅÍ ÆÄ»ýÀÌÆÑÆ® ¹Þ±â
					int iOldMemberAuraCount = CPCMain::GetAllAuraEffect(pPC, OldMemberAuraEff);
					CPCMain::GiveChildEffectByAllAura(pPC, iOldMemberAuraCount, OldMemberAuraEff,this);
				}
			}
		}
	}
}

void CPC::RemoveAura(SynchRegionSet& RegionSet)
{
	if(!GetTeamID()) return ;

	CTeam* pTeam = GetTeamMgr()->Find(GetTeamID());
	EFFECT RmEffectList[MAX_CHAR_AURA_EFFECT] = {0,};
	size_t sizeEffectList =  sizeof(EFFECT)*MAX_CHAR_AURA_EFFECT;
	int iCount = 0;
	CPC* pPC = NULL;

	if(pTeam)
	{
		// ÁÖº¯¿¡ ³»¿À¶óÀÇÆÄ»ýÀ» °¡Áø³ðµé¿¡°Ô Áö¿ì±â ¸í·É
		CPCMain::RemoveAllAuraChildEffectInParty(this, pTeam, RegionSet);

		// Àú¹üÀ§¿¡ ÀÖ´Â ´Ù¸¥ ÆÄÆ¼¿øµéÀÇ ÆÄ»ý¿À¶ó Áö¿ì±â
		for(int i=0; i<pTeam->GetMemberCnt(); i++)
		{
			// Ã¤³ÎÀÌ ´Ù¸£¸é ÆÐ½º(ÆÀ¿ùµåÈ­)
			if(g_ServerID != pTeam->GetMember(i)->wServerID) continue;
			pPC = GetPCMgr()->Find(pTeam->GetMember(i)->uiInstanceID);
			CLTAutoPtr<CPC> apPC(pPC);
			if(pPC && pPC != this && CPCMain::IsInRegions(pPC, GetStageID(), GetMapGroupID(), RegionSet))
			{
				ZeroMemory(RmEffectList,sizeEffectList);
				iCount = GetEffectHandler().RemoveAllAuraChildEffectByCaster(RmEffectList, pPC->GetGUID());
				if(iCount>0)
				{
					CPCMain::RemoveEffectList(this, iCount, RmEffectList);
				}
			}
		}

		// È¤½Ã Áö¿î°Ô ÀÖ´Ù¸é ÀÚ±âÀÚ½Å°É ¸®ÇÃ·¡½¬ ÆÄ»ýÀÌÆÑÆ® ¹Þ±â
		if(iCount)
		{
			EFFECT AuraEff[MAX_CHAR_AURA_EFFECT] = {0,};
			int iAuraCount = CPCMain::GetAllAuraEffect(this, AuraEff);
			CPCMain::GiveChildEffectByAllAura(this, iAuraCount, AuraEff,this);
		}
	}
}

bool CPC::AvailableChat()
{
	if(GetTickCount() > (CHAT_AVAILABLE_INTERVAL + m_tLastChattingTime)) return true;
	return false;
}


bool CPC::IsComboChecking(UINT64 uiCommandBuf)
{
	if( GetLocalizationManager()->GetFlag(LOCAL_DEFINE_SITE) != SITE_SANDA ) return false; // ¼¢´Ù¸¸ ½ºÇÙ °ü·Ã Ã¼Å·.
	if(	(	GetCoordPhysics()->GetCurAction() & ACTION_ATTACK_SPEEDY ||
			GetCoordPhysics()->GetCurAction() & ACTION_ATTACK_MIGHTY ||			
			GetCoordPhysics()->GetCurAction() & ACTION_SKILL ) &&
		(uiCommandBuf & ACTION_ATTACK_SPEEDY || uiCommandBuf & ACTION_ATTACK_MIGHTY  || uiCommandBuf & ACTION_SKILL )) return true;
	return false;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.05 dhpark
// Note		: ½Ã°£Á¤º¸¸¦ °è»êÇÏ¿© PCGUILDÁ¤º¸¿¡ ÀúÀåÇÏ´Â ÇÔ¼ö
///////////////////////////////////////////////////////////////////////////////
void CPC::SetGuild(DBPCGUILD* pDBPCGuild)
{
	memset(GetGuild(), 0, sizeof(PCGUILD));

	GetGuild()->iGNum = pDBPCGuild->iGNum;
	strcpy(GetGuild()->szGName, pDBPCGuild->szGName);
	GetGuild()->arrGMark[0] = pDBPCGuild->arrGMark[0];
	GetGuild()->arrGMark[1] = pDBPCGuild->arrGMark[1];
#ifdef __ADD_GUILD_MARK
	GetGuild()->arrGMark[2] = pDBPCGuild->arrGMark[2];
#endif
	GetGuild()->byGType = pDBPCGuild->byGType;
	GetGuild()->byGRank = pDBPCGuild->byGRank;
	GetGuild()->byGrade = pDBPCGuild->byGrade;
#ifdef __ADD_GUILD_RANKUP
	GetGuild()->iPoint = pDBPCGuild->iPoint;
#endif

	strcpy(GetGuild()->szGSlogan, pDBPCGuild->szGSlogan);
	GetGuild()->uiCropID = pDBPCGuild->uiCropID;
	GetGuild()->uiHastenSumTime = pDBPCGuild->uiHastenSumTime;
	
	// °è»êµÈ ½Ã°£À» ÀúÀåÇÏ±â À§ÇØ¼­ ½Ã°£À» °è»êÇÕ´Ï´Ù.
	if(0 < pDBPCGuild->uiCropID && 0 < pDBPCGuild->iOriginRemainTime && 0 < pDBPCGuild->iOriginNourishTime)
	{
		tm tmStartTime = {
			pDBPCGuild->stNourishStartTime.second,
			pDBPCGuild->stNourishStartTime.minute,
			pDBPCGuild->stNourishStartTime.hour,
			pDBPCGuild->stNourishStartTime.day,
			pDBPCGuild->stNourishStartTime.month-1,
			pDBPCGuild->stNourishStartTime.year-1900,0,0
		};

		tm tmDBLoadTime = {
			pDBPCGuild->stDBLoadTime.second,
			pDBPCGuild->stDBLoadTime.minute,
			pDBPCGuild->stDBLoadTime.hour,
			pDBPCGuild->stDBLoadTime.day,
			pDBPCGuild->stDBLoadTime.month-1 ,
			pDBPCGuild->stDBLoadTime.year-1900,0,0
		};

		time_t tStartTime = mktime(&tmStartTime);
		time_t tEndTime = tStartTime + pDBPCGuild->iOriginNourishTime;
		time_t tDBLoadTime = mktime(&tmDBLoadTime);

		if(tDBLoadTime < tEndTime )
		{
			GetGuild()->uiNourishTime = tEndTime - tDBLoadTime;
			GetGuild()->uiRemainTime = pDBPCGuild->iOriginRemainTime - GetGuild()->uiNourishTime;
		}
		else 
		{
			GetGuild()->uiNourishTime = 0;
			GetGuild()->uiRemainTime = pDBPCGuild->iOriginRemainTime - pDBPCGuild->iOriginNourishTime;
		}
	}
	else if(0 < pDBPCGuild->uiCropID && 0 < pDBPCGuild->iOriginRemainTime)
	{
		GetGuild()->uiNourishTime = 0;
		GetGuild()->uiRemainTime = pDBPCGuild->iOriginRemainTime;
	}
	else
	{
		GetGuild()->uiNourishTime = 0;
		GetGuild()->uiRemainTime = 0;
	}
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.08.24 dhpark
// Note		: ±æµåÆ÷ÀÎÆ® Áõ°¨
//			: DB¿¡ ±æµåÆ÷ÀÎÆ® ¹Ý¿µ / MS¿¡ ±æµåÆ÷ÀÎÆ® ¹Ý¿µÆÐÅ¶¼Û½Å
///////////////////////////////////////////////////////////////////////////////
bool CPC::AddGPoint(INT32 iGPoint)
{
#ifdef __ADD_GUILD_RANKUP
	if(iGPoint == 0) return false;
	if(0 == GetGuild()->iGNum) return false;
	
	float fGPointFactor = (GetGPointFactor() + 100) / 100;
	if(0.0f > fGPointFactor) fGPointFactor = 0.0f;

	INT32 iSumGPoint = GetGuild()->iPoint + (iGPoint * fGPointFactor);
	if(0 > iSumGPoint) iSumGPoint = 0;
	if(GUILD_MAX_POINT < iSumGPoint) iSumGPoint = GUILD_MAX_POINT;
	
	GetGuild()->iPoint = iSumGPoint;

	CPCMain::SendPacket_GUILD_SD_GPOINT(this, GetGuild()->iGNum, GetGuild()->iPoint);
	CPCMain::SendPacket_GUILD_GM_GPOINT(this, GetGuild()->iGNum, GetGuild()->iPoint);
#endif
	return true;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.08.24 dhpark
// Note		: ±æµåÆ÷ÀÎÆ® È¹µæ·®Áõ°¡À² Áõ°¨
//			: ¹öÇÁ/µð¹öÇÁ¿¡ ÀÇÇØ °ªÀÌ º¯µ¿ÇØ¾ßÇÏ¹Ç·Î Á¦ÇÑÇÏÁö ¾Ê½À´Ï´Ù.
///////////////////////////////////////////////////////////////////////////////
bool CPC::AddGPointFactor(INT32 iGPointFactor)
{
	SetGPointFactor(GetGPointFactor() + iGPointFactor);

	return true;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.09.06 rowid
// Note		: Á¶ÇÕ°æÇèÄ¡ Áõ°¨
//			: 
///////////////////////////////////////////////////////////////////////////////

bool CPC::AddItemMixExp(int iExp)
{
	if(iExp <= 0) return false;
	
	int iRExp = GetItemMixInfo()->iCurExp + iExp;
	
	// °æÇèÄ¡ È¹µæ Á¦ÇÑ
	if(iRExp > GetItemMixManager()->GetLimitExp())
		iRExp = GetItemMixManager()->GetLimitExp() ;

	GetItemMixInfo()->iCurExp = iRExp;

	// case level Up 
	while(GetItemMixInfo()->iMaxExp <= GetItemMixInfo()->iCurExp )//·¹º§¾÷ Ã¼Å© 
	{
		GetItemMixInfo()->iLv++;

		//if()
		{
			GetItemMixInfo()->iMinExp = GetItemMixManager()->GetMinExp(GetItemMixInfo()->iLv);
			GetItemMixInfo()->iMaxExp = GetItemMixManager()->GetMaxExp(GetItemMixInfo()->iLv);
		}
	}

	return true;

}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11. 26 rowidy
// Note		: PVP ¸í¿¹Áõ°¨
//			: 
///////////////////////////////////////////////////////////////////////////////

bool CPC::AddPVPGlory(__int64 iGlory) // -°ªÀÌ ¿Ã¼ö ¾øÀ½
{
	if(iGlory <= 0) return false;
	
	__int64 iCurrGlory = GetPVPStat().iGlory + iGlory;
	
	// °æÇèÄ¡ È¹µæ Á¦ÇÑ
	if(iCurrGlory > GetPvpGloryManager()->GetMaxGlory()) iCurrGlory = GetPvpGloryManager()->GetMaxGlory();

	GetPVPStat().iGlory = iCurrGlory;

	// case level Up 
	while(GetPvpGloryManager()->GetMaxGlory(GetPVPStat().iLv) <= GetPVPStat().iGlory )//·¹º§¾÷ Ã¼Å© 
	{
		GetPVPStat().iLv++;
	}

	return true;
}


///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11. 26 rowidy
// Note		: PVP Æ÷ÀÎÆ® Áõ°¨
//			: 
///////////////////////////////////////////////////////////////////////////////

bool CPC::AddPVPPoint(int iPoint) // -°ªÀÌ ¿Ã¼öÀÖÀ½. 0°ª¸¸ ¿Ã¼ö¾øÀ½.
{
	if(iPoint == 0) return false;
	
	int iCurPoint = GetPVPStat().iPoint + iPoint;
	
	// ÃÖ´ë°ª°Ë»ç
	if(0 > iCurPoint) iCurPoint = 0;
	if(PVP_MAX_POINT < iCurPoint) iCurPoint = PVP_MAX_POINT;

	GetPVPStat().iPoint = iCurPoint;
	
	return true;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007. 10. rowid
// Note		: ÇØ´ç ¾ÆÀÌµð(1º£ÀÌ½º)ÀÇ Bit¸¦ ¹ÝÈ¯ÇÕ´Ï´Ù.
////////////////////////////////////////////////////////////////////////////////
bool CPC::CheckMissionFlag(int iMissionFlag)
{
	int iIndex = iMissionFlag - 1;
	if(0 > iIndex || MAX_EVENT_MISSION_BIT <= iIndex) return false;
	return m_objMissionFlag[iIndex];
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007. 10. rowid
// Note		: ¹Ì¼ÇÇÃ·¡±× µ¥ÀÌÅÍÀÇ ¹è¿­¿¡ º¹»çÇÕ´Ï´Ù.
////////////////////////////////////////////////////////////////////////////////
void CPC::GetMissionFlag(int arrMissionFlag[])
{
	for(int i=0; i<MAX_EVENT_MISSION_DATA; i++)
	{
		arrMissionFlag[i] = (int)m_objMissionFlag.GetData(i);
	}
}


////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.06.21 dhpark
// Note		: ÇØ´ç ¾ÆÀÌµð(1º£ÀÌ½º)ÀÇ Bit¸¦ true·Î ¼³Á¤ÇÕ´Ï´Ù.
////////////////////////////////////////////////////////////////////////////////
void CPC::SetMissionFlag(int iMissionFlag)
{
	int iIndex = iMissionFlag - 1;
	if(0 > iIndex || MAX_EVENT_MISSION_BIT <= iIndex) return;
	m_objMissionFlag[iIndex] = true;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.06.21 dhpark
// Note		: µ¥ÀÌÅÍÀÇ ¹è¿­ÀÇ °ªÀ¸·Î ¹Ì¼ÇÀÌº¥Æ®¸¦ ¼³Á¤ÇÕ´Ï´Ù.
////////////////////////////////////////////////////////////////////////////////
void CPC::SetMissionFlag(int arrMissionFlag[])
{
	for(int i=0; i<MAX_EVENT_MISSION_DATA; i++)
	{
		m_objMissionFlag.SetData(i, arrMissionFlag[i]);
	}
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.28 dhpark
// Note		: ÆÑÅÍ¿¡ ¿µÇâÀ» ¹Þ´Â PVPÆ÷ÀÎÆ® Áõ°¨
///////////////////////////////////////////////////////////////////////////////
bool CPC::AddPVPPointWithFactor(INT32 iPVPPoint)
{
	if(iPVPPoint == 0) return false;

	INT32 iAddPVPPoint = (INT32)(iPVPPoint + (iPVPPoint * GetCurrentValue(ABILITY_PPOINT_FACTOR) / 100));
	return AddPVPPoint(iAddPVPPoint);
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.29 dhpark
// Note		: ÆÑÅÍ¿¡ ¿µÇâÀ» ¹Þ´Â PVP¸í¿¹ Áõ°¨
///////////////////////////////////////////////////////////////////////////////
bool CPC::AddPVPGloryWithFactor(INT64 iPVPGlory)
{
	if(iPVPGlory == 0) return false;

	INT64 iAddPVPGlory = (INT64)(iPVPGlory + (iPVPGlory * GetCurrentValue(ABILITY_PGLORY_FACTOR) / 100));
	return AddPVPGlory(iAddPVPGlory);
}


///////////////////////////////////////////////////////////////////////////////
// Create	: mijin
// Note		: ·Î±×¾Æ¿ôºí·° ¼¼ÆÃ 
///////////////////////////////////////////////////////////////////////////////
void CPC::SetLogoutBlock(unsigned int uiDuringTime)
{
	// ÇöÀç ¼¼ÆÃµÈ ·Î±×¾Æ¿ô½Ã°£º¸´Ù ¾Õ½Ã°£¿¡ ¼¼ÆÃÀ» ÇÏ°íÀÚ ÇÏ¸é ¿¹Àü½Ã°£À» ±×´ë·Î ¼¼ÆÃÇÏ°Ô ¸¸µç´Ù
	if(m_bLogoutBlock)
	{
		if(m_dwLogoutBlockTime > GetTimerQueue()->TimerGetTickCount() + uiDuringTime)
			return;
	}

	m_dwLogoutBlockTime = GetTimerQueue()->TimerGetTickCount() + uiDuringTime;
	m_bLogoutBlock = true;
}

/////////////////////////////////////////////////////////////////////////////////////////
// Create	: mijin
// Note		: ·Î±×¾Æ¿ôºí·° ÇØÁ¦. ÇØÁ¦ÇßÀ»¶§ ·Î±×¾Æ¿ôÀÌº¥Æ®°¡ µé¾î¿Â»óÅÂ¶ó¸é ·Î±×¾Æ¿ôÇÑ´Ù
/////////////////////////////////////////////////////////////////////////////////////////
void CPC::UnsetLogoutBlock()
{
	m_bLogoutBlock = false;
	m_dwLogoutBlockTime = 0;

#ifdef __USE_LOGOUT_BLOCK
	//·Î±×¾Æ¿ô ÀÌº¥Æ®°¡ ¹ß»ýÇßÀ»°æ¿ì
	if(GetLogout())
	{
		// MsgQueueEx¿¡ Logout ¸Þ¼¼Áö Ãß°¡
		CPacketComposer packet(WORLD_SS_LEAVE);
		packet << GetID();
		packet << GetSessionID();
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
	}

	UnsetLogout();
#endif
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Create	: mijin
// Note		: ·Î±×¾Æ¿ôºí·° Ã¼Å©. ºí·°¼ÂÆÃÈÄ ÇØÁ¦½Ã°£ÀÌ ´Ù Áö³ª°¬À»°æ¿ì ·Î±×¾Æ¿ôÀÌº¥Æ® ¹ß»ýÇßÀ»Áö ·Î±×¾Æ¿ôÀ» ½ÃÄÑÁØ´Ù
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool CPC::CheckLogout()
{
	// ·Î±×¾Æ¿ô ¼ÂÆÃÀÌ µÇ¾ú´ÂÁö
	if(GetLogoutBlock())
	{
		DWORD dwCurTime = GetTimerQueue()->TimerGetTickCount();

		// ºí·°ÈÄ ÇØÁ¦½Ã°£ÀÌ ´Ù Áö³ª°¬À»°æ¿ì ·Î±×¾Æ¿ôÀ» ½ÃÄÑÁØ´Ù
		if(dwCurTime >= m_dwLogoutBlockTime)
		{
			// ·Î±×¾Æ¿ô ÀÌº¥Æ®°¡ ¹ß»ýÇß´ÂÁö
			if(GetLogout())
			{
				//UnsetLogoutBlock();
				m_bLogoutBlock = false;
				m_dwLogoutBlockTime = 0;

				UnsetLogout();
				return true;
			}
			else
			{
				UnsetLogoutBlock();
			}
		}
	}

	return false;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.08.10 dhpark
// Note		: º¸¾ÈÅø °ËÁõ ·Î±×
///////////////////////////////////////////////////////////////////////////////
void CPC::Log_Security(long lError)
{
	char szServerName[25] = {0,};
	sprintf(szServerName, "%d", g_ServerID);
	GetSecurity()->Log(lError, GetLoginID(), GetUserID(), GetName(), GetCharID(), szServerName, GetLevel());
}

int CPC::SetNewWhereItem(char * pszTargetName, int iTimes, CONTAINER_SLOT &ContainerSlot)
{
	for (int i=1; i<=10; i++)
	{
		if (m_tExtendData.tWhereItem[i].iID == 0)
		{
			m_tExtendData.nWhereItemCount++;

			m_tExtendData.tWhereItem[i].iID = i;
			strcpy(m_tExtendData.tWhereItem[i].szTargetName, pszTargetName);
			m_tExtendData.tWhereItem[i].iTimes = iTimes-1;
			m_tExtendData.tWhereItem[i].ContainerSlot = ContainerSlot;
			m_tExtendData.tWhereItem[i].bDestory = true;
			return i;
		}
	}
	return -1;
}

bool CPC::CheckWhereItem(int iID, char * pszTargetName)
{
	if (iID < 1 || iID > 10 || pszTargetName == NULL)
	{
		return false;
	}
	if (m_tExtendData.tWhereItem[iID].iID == 0)
	{
		return false;
	}

	m_tExtendData.tWhereItem[iID].iTimes--;

	if (m_tExtendData.tWhereItem[iID].iTimes <0 || 
		strcmp(pszTargetName, m_tExtendData.tWhereItem[iID].szTargetName) != 0)
	{
		memset(&m_tExtendData.tWhereItem[iID], 0, sizeof(WHERE_ITEMINFO));

		m_tExtendData.nWhereItemCount--;

		if (0 >= m_tExtendData.nWhereItemCount)
		{
			m_tExtendData.nWhereItemCount = 0;
		}
		return false;
	}

	return true;
}

bool CPC::CheckDestoryWhereItem(int iID)
{
	if (iID < 1 || iID > 10)
	{
		return false;
	}
	if (m_tExtendData.tWhereItem[iID].iID == 0)
	{
		return false;
	}

	if (true == m_tExtendData.tWhereItem[iID].bDestory)
	{
		CONTAINER_ITEM tSrcItem = {CONTAINER_TYPE_INVALID,0,0,};
		TRASH_ITEM tTrashItem = { m_tExtendData.tWhereItem[iID].ContainerSlot, 1};

		if(!MakeContainerItem(m_tExtendData.tWhereItem[iID].ContainerSlot.ContainerType, m_tExtendData.tWhereItem[iID].ContainerSlot.SlotIndex,&tSrcItem)) 
			return false;
		if(tSrcItem.Item.iStackCount<=0 || tSrcItem.Item.iItemNo == 0) 
			return false;
		CItemInfo *pInfo = GetItemInfoManager()->GetInfo(tSrcItem.Item.iItemID);
		
		if (pInfo)
		{		
			int iLogType = COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM;
			if(pInfo->m_bCash) iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE;
			if(!CPCMain::TrashItem(this, pInfo, &tTrashItem, iLogType, pInfo->m_bLog)) 
				return false;
			ApplyCoolTime(MAX_ITEM_COOLTIME_INFO, pInfo->m_CoolTimeInfo, pInfo->m_iLevel);

			CPacketComposer packet(ITEM_SC_USING);
			packet << GetGUID();
			packet << (GLOBAL_STRING_ID) 0; // ¼º°ø
			packet.PushBack(&tTrashItem, sizeof(TRASH_ITEM));
			SENDPACKET2(this, packet);

			m_tExtendData.tWhereItem[iID].bDestory = false;

			if (m_tExtendData.tWhereItem[iID].iTimes <=0)
			{
				memset(&m_tExtendData.tWhereItem[iID], 0, sizeof(WHERE_ITEMINFO));

				m_tExtendData.nWhereItemCount--;

				if (0 >= m_tExtendData.nWhereItemCount)
				{
					m_tExtendData.nWhereItemCount = 0;
				}
			}

			return true;
		}

		///²éÕÒÊ§°Ü£¬É¾³ýÏûÏ¢
		CleanWhereItemInfo(iID);

		return false;
	}

	if (m_tExtendData.tWhereItem[iID].iTimes ==0)
	{
		memset(&m_tExtendData.tWhereItem[iID], 0, sizeof(WHERE_ITEMINFO));

		m_tExtendData.nWhereItemCount--;

		if (0 >= m_tExtendData.nWhereItemCount)
		{
			m_tExtendData.nWhereItemCount = 0;
		}
	}

	return true;
}

bool CPC::CleanWhereItemInfo(int iID, bool bCheck)
{
	if (iID < 1 || iID > 10)
	{
		return false;
	}

	if (bCheck)
	{
		//²»ÊÇµÚÒ»´Î²éÕÒÊ§°Ü£¬²»Çå¿Õ!
		if (m_tExtendData.tWhereItem[iID].bDestory == false)
		{
			return true;
		}
	}

	memset(&m_tExtendData.tWhereItem[iID], 0, sizeof(WHERE_ITEMINFO));

	m_tExtendData.nWhereItemCount--;
	
	return true;
}

//	2008-9-16 °Ù±¦Ïä ÎÂÊ¤Ãû
CGamblePersonalInfo& CPC::GetGambleInfo()
{
	return m_GambleInfo;
}
//	2008-11-4 ³èÎï¹¦ÄÜ£¬ÎÂÊ¤Ãû
CPetManager& CPC::GetPetManager()
{
	return m_PetManager;
}

#ifdef __ADD_WEDDING	
CMarriageInfo& CPC::GetMarriageInfo()
{
	return m_MarriageInfo;
}
#endif


///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.9.9 rowid
// Note		: ¹°Ç°Àç±¸¸Å
///////////////////////////////////////////////////////////////////////////////
bool CPC::AddLovePointMax(int iLP)
{
	if(iLP <= 0) return false;

	__int64 iCurLPM = GetWedding()->GetLPM() + iLP;

	//LPM È¹µæ Á¦ÇÑ
	//ldt »ý¼ºµÇ¸é ±×¶§ ¼³Á¤

	GetWedding()->SetLPM(iCurLPM);

	return true;
}


bool CPC::AddLovePoint(int iLP)
{
	if(iLP == 0) return false;

	__int64 iCurLP = GetWedding()->GetLP() + iLP;

	//LP È¹µæ Á¦ÇÑ
	if(0 > iCurLP) iCurLP = 0;
	if(GetWedding()->GetLPM() < iCurLP) iCurLP = GetWedding()->GetLPM();

	GetWedding()->SetLP(iCurLP);

	return true;
}

bool CPC::LoveLevelUp()
{
	// ·¹º§»ó½Â
	UINT16 iLevel = GetWedding()->GetLv();

	if(iLevel == WEDDING_MAX_LEVEL)
		return false;

	GetWedding()->SetLv(iLevel+1); 	

#ifdef _DEBUG
	DebugPrint("Love LV(%d)/n", iLevel);
#endif
	
	return true;
}

void CPC::SendWeddingSkillPacket(unsigned int uiSkillID)
{
	RESULTCODE resultCode = LT_NO_ERROR;
	LT_POSITION	posInfo = {0,};

	if(!GetPosInfo(&posInfo))
		return;

	CPacketComposer packet(WEDDING_SC_SKILL_USING);
	packet << resultCode;
	packet << GetGUID();
	packet << uiSkillID;
	packet.PushBack(&posInfo,sizeof(LT_POSITION));

	CPCMain::SendPacketToAroundRegions(this,packet);
}


void CPC::OnWeddingEffect()
{
	//±âÁ¸ È¿°ú ¹þ±â±â
	OffWeddingEffect();

	WEDDING_BUFF* WeddingBuff = GetWeddingLevel()->GetBuff(GetWedding()->GetLv(), GetWedding()->GetStatus());

	if(WeddingBuff != NULL && CheckRequire(WeddingBuff->m_stReqCmd, WeddingBuff->m_iReqCount) >=  LT_COMMAND_NO_ERR )
	{
		//È¿°ú ³Ö±â
		EffectStatus(WeddingBuff->m_stStatus, WeddingBuff->m_iStatusCount);

		//È¿°ú ÀúÀåÇØ³õ±â(È¿°ú¹þ±æ¶§ »ç¿ë)
		memcpy(GetWedding()->m_iOldStat,WeddingBuff->m_stStatus,sizeof(STATUS_CMD)*WeddingBuff->m_iStatusCount);
		GetWedding()->m_iOldStatCnt = WeddingBuff->m_iStatusCount;

		//CPCMain::Effect(this, this,pInfo->m_iTotalEffect, pInfo->m_EffectList, pInfo->GetLevel(),1);
		//CPCMain::EnableEffectByItemChange	(this, iContainerSlot, pInfo->m_Kind);
	}
	return ;
}

void CPC::OffWeddingEffect()
{
	int iTot = GetWedding()->m_iOldStatCnt; 
	if(iTot <= 0) return;

	STATUS_CMD tStatCmd[WEDDING_MAX_STATUS] = {0,};
	memcpy(tStatCmd, GetWedding()->m_iOldStat, sizeof(STATUS_CMD)*iTot);
	for(int i= 0; i<iTot; ++i)
	{
		tStatCmd[i].Param.iValue[0] = -GetWedding()->m_iOldStat[i].Param.iValue[0];	
		tStatCmd[i].Param.iValue[1] = -GetWedding()->m_iOldStat[i].Param.iValue[1];	
	}

	EffectStatus(tStatCmd, iTot);

	GetWedding()->m_iOldStatCnt = 0;

	//CPCMain::Effect(this, this,pInfo->m_iTotalEffect, pInfo->m_EffectList, pInfo->GetLevel(),1);
	//CPCMain::EnableEffectByItemChange	(this, iContainerSlot, pInfo->m_Kind);
	return ;
}

