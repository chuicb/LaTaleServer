// PCMain_cheat.cpp

#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"
#include "pcmain.h"
#include "../LataleCheatSystem/CheatCommandManager.h"
#include "../LataleGameLogic/DynamicObjectManager.h"
#include "../LataleGameLogic/CreateAvatarInfoManager.h"

#include "Connector2OSP.h"
#include "ConnectorGS2MS.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern CConnector2OSP g_Connector2OSP;
extern CConnectorGS2MS g_Connector2MS;

extern string g_sMS_IP;
extern SERVER_PORT g_usMS_Port;

extern SERVER_ID g_ServerID;
extern float g_fFPS_Tm;
extern float g_fFPS_Tdb;

extern UINT16	g_uiVersionMajor;
extern UINT16	g_uiVersionMinor;
extern int		g_iOSPCashShopMode;

#include "ServerStatisticsManager.h"
#include "../Common/ServerStatistics.h"
#include "../LataleGameLogic/IndunManager.h"
#include "../LataleGameLogic/PVPIndunManager.h"


//Cheat Command Format
//
//	<Cheat Command>	::= <Command>{<whitespace>|<comma>}<ParameterList>
//	<ParamterList>	::= <Param1>[{<whitespace>|<comma>}<ParameterList>]
//  <charName>		::= {<TargetCharName> | "@"}							// "@" == ME

// portal		<charName> <posX> <posY> [<stageID> <mapGroupID>]			// 해당 캐릭터를 해당 위치로 포탈시킴
// goto			<charName>													// 해당 캐릭터 위치로 자신이 이동
// haul			<charName>													// 해당 캐릭터를 소환(자신의 위치로 이동) 시킴(데려옴)

// hp			<charName> <HP> [<maxHP>]
// sp			<charName> <SP> [<maxSP>]
// ely			<charName> <value>
// Exp			<charName> <value>
// SkillPoint	<charName> <value>
// Level		<charName> <value>
// GiveItem		<charName> <itemID> [<amount>, <rare>]
// LearnSkill	<charName> <skillID> [<amount>]
// AddTitle		<charName> <TitleID>
// ChangeClass	<charName> <ClassType>
// MapEvent		<charName> <mapEventType> <mapEventID>				// 해당 MapEvent로 이동
// ExtendSlot	<charName> <ContainerType> <OptionalCount>			// 컨테이나 확장.
// Speedup		<charName> <xDelta> [<yDelta>]						// 캐릭터의 이동속도 증가/감소. new X 속도 = 기본 x 속도 + xDelta

// Notice		<displaytime> <displayOption> <message>				// 공지 메세지(서버 점검,...).  space,'\n' 허용.
// ServerStatus	[<charName>]										// return = "<ServerID> <FPS> <nCurUsers> <nMOB> <nDynamicObject>
// Where		[<TargetCharName> | "@"]							// return ="<targetName> [stageID,mapGroupID] posX=[%d] posY=[%d]"

// Version		[<charName>]										// 서버 버전 정보 얻기
// Offline		<loginID>											// MGMT상에서 Online으로 설정된 유저를 삭제하여 재로긴 가능하게 함

// Reconnect	<"OSPLog" | "OSPCash" | "MS">
// ForceChannelChange <destSvr IP> <port> [ALL | <charName>]		// 강제 채널 이동
// Kickout <charName> | ALL											// 강제 퇴출
// PVPPoint	<charName> <value>										// PVP POINT 올리기 for Test

// CashShop <0|1>													// 캐시샵 활성화 여부

// SubLogic <"@" | "*"> <command>

// Hide <charName> < 0 | 1 >										// 0 (disable,default), 1(enable,hiden)

// CreateMob		<MOBID> [<fRespawnTime> <count> <PosX> <PosY> <StageID> <MapGroupID> <IndunID>]	// 몹을 생성합니다. 몹아이디만 입력하면 치트키를 사용하는 유저의 위치에 1마리의 몹을 0초 리스폰타임으로 생성합니다.
// CreateMapEvent	<MapEventID> [<uiMaxUseCnt>] // 맵이벤트를 치터가 속한 인던(채널은 인던0)에 생성합니다.
// DeleteMapEvent	<MapEventID> // 맵이벤트를 치터가 속한 인던(채널은 인던0)에서 삭제합니다.
// AddItemExp		<charName> <Exp> // 착용중인 팻의 경험치를 증가시킵니다. 현재 펫레벨의 최대경험치까지만 증가합니다.

void CPCMain::RegisterCheatCommand()
{
	REGISTER_CHEAT_COMMAND(Portal);
	REGISTER_CHEAT_COMMAND(Goto);
	REGISTER_CHEAT_COMMAND(Haul);

	REGISTER_CHEAT_COMMAND(HP);
	REGISTER_CHEAT_COMMAND(SP);
	REGISTER_CHEAT_COMMAND(Ely);
	REGISTER_CHEAT_COMMAND(Exp);
	REGISTER_CHEAT_COMMAND(Level);
	REGISTER_CHEAT_COMMAND(GiveItem);
	REGISTER_CHEAT_COMMAND(LearnSkill);
	REGISTER_CHEAT_COMMAND(AddTitle);
	REGISTER_CHEAT_COMMAND(ClearSkill);
	REGISTER_CHEAT_COMMAND(SkillPoint);
	REGISTER_CHEAT_COMMAND(PVPPoint);
	REGISTER_CHEAT_COMMAND(MapEvent);
	REGISTER_CHEAT_COMMAND(Notice);
	REGISTER_CHEAT_COMMAND(ServerStatus);
	REGISTER_CHEAT_COMMAND(Where);

	REGISTER_CHEAT_COMMAND(Version);
	REGISTER_CHEAT_COMMAND(ExtendSlot);

	REGISTER_CHEAT_COMMAND(Speedup);
	REGISTER_CHEAT_COMMAND(Fatigue);
	REGISTER_CHEAT_COMMAND(ChangeClass);

	// for testing
	//REGISTER_CHEAT_COMMAND(Test_Attack);
	//REGISTER_CHEAT_COMMAND(Test_UseItem);
	REGISTER_CHEAT_COMMAND(Test_Gift);

	REGISTER_CHEAT_COMMAND(Offline);

	// Reconnect	<"OSPLog" | "OSPCash" | "MS">
	REGISTER_CHEAT_COMMAND(Reconnect);
	// 강제 채널 변경 
	REGISTER_CHEAT_COMMAND(ForceChannelChange);
	// 강제 퇴출
	REGISTER_CHEAT_COMMAND(Kickout);

	REGISTER_CHEAT_COMMAND(Hide);
	REGISTER_CHEAT_COMMAND(SubLogic);

	// 캐쉬샵 활성화 결정
	REGISTER_CHEAT_COMMAND(CashShop); 

	// 로직테스트용 치트키
	REGISTER_CHEAT_COMMAND(Wish);

	// 스텟 올리기
	REGISTER_CHEAT_COMMAND(Stat);

	// 몹생성
	REGISTER_CHEAT_COMMAND(CreateMob);

	// 맵이벤트생성(동적생성타입만 가능)
	REGISTER_CHEAT_COMMAND(CreateMapEvent);

	// 맵이벤트삭제(동적생성된것만 가능)
	REGISTER_CHEAT_COMMAND(DeleteMapEvent);

	REGISTER_CHEAT_COMMAND(AddItemExp);
}

// portal charName,posX,posY[,stageID,mapGroupID]
DECLARE_CHEAT_COMMAND_PROC(Portal)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	// Portal charName,x,y[,stageID,mapGroupID]
	string sCharName;
	UINT32 uiPosX=0,uiPosY=0;
	UINT32 uiStageID=0,uiMapGroupID=0;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sCharName = (*pos);

	CPC* pTarget = NULL;
	if(sCharName.compare("@") == 0)					// Target is ME!!!
	{
		pTarget = GetPCMgr()->Find(uiInstanceID);
	}
	else
	{
		pTarget = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	}
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;

	if(++pos == vParams.end()) return false;
	uiPosX = _ttoi((*pos).c_str());
	if(++pos == vParams.end()) return false;
	uiPosY = _ttoi((*pos).c_str());

	pTarget->SetAction(ACTION_STOP);

	uiStageID = pTarget->GetStageID();
	uiMapGroupID = pTarget->GetMapGroupID();

	if(++pos != vParams.end())
	{
		uiStageID = _ttoi((*pos).c_str());
		if(++pos == vParams.end()) return false;
		uiMapGroupID = _ttoi((*pos).c_str()); 

		if(NULL == GetSynchManager()->GetSynchMap(uiStageID,uiMapGroupID, pTarget->GetIndunID())) 
		{
			TCHAR* pszError = "STAGEID or MAPGROUPID : INVALID_ID";
			CPCMain::SendMsg(pTarget,SCOPE_SYSTEMMSG,pszError);
			return false;
		}
	}

	DEST_SPOT Dest = 
	{
		0,
		uiStageID,
		uiMapGroupID,
		0,
		uiPosX,
		uiPosY,
	};

	//CPCMain pcMain;
	OnPortalEvent(pTarget, &Dest);

	return true;
}


// goto			<charName>													// 해당 캐릭터 위치로 자신이 이동
DECLARE_CHEAT_COMMAND_PROC(Goto)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	// Goto <charName>
	string sCharName;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sCharName = (*pos);

	CPC* pTarget = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;

	//pTarget->SetAction(ACTION_STOP);

	if(!GetCashEffectMgr()->CheckFobid(pTarget->GetStageID(), pTarget->GetMapGroupID()))
		return false;

	DEST_SPOT Dest = 
	{
		0,
		pTarget->GetStageID(),
		pTarget->GetMapGroupID(),
		0,
		pTarget->GetPosX(),
		pTarget->GetPosY(),
	};

	CPC* pActor= GetPCMgr()->Find(uiInstanceID);
	CLTAutoPtr<CPC> apActor(pActor); 
	if(!pActor) return false;

	if (!pActor->CheckPermission(CHEAT_CS_COMMAND))
	{
		///커깃槨GM琅뵀
		if(pTarget->CheckPermission(CHEAT_CS_COMMAND))
		{
			return false;
		}
	}

	//CPCMain pcMain;
	OnPortalEvent(pActor, &Dest);

	return true;
}

// haul			<charName>													// 해당 캐릭터를 소환(자신의 위치로 이동) 시킴(데려옴)
DECLARE_CHEAT_COMMAND_PROC(Haul)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	// Haul <charName>
	string sCharName;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sCharName = (*pos);

	CPC* pTarget = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;

	pTarget->SetAction(ACTION_STOP);

	CPC* pActor= GetPCMgr()->Find(uiInstanceID);
	CLTAutoPtr<CPC> apActor(pActor);
	if(!pActor) return false;


	if(!GetCashEffectMgr()->CheckFobid(pActor->GetStageID(), pActor->GetMapGroupID()))
		return false;

	DEST_SPOT Dest = 
	{
		0,
		pActor->GetStageID(),
		pActor->GetMapGroupID(),
		0,
		pActor->GetPosX(),
		pActor->GetPosY(),
	};

	if (!pActor->CheckPermission(CHEAT_CS_COMMAND))
	{
		///커깃槨GM琅뵀
		if(pTarget->CheckPermission(CHEAT_CS_COMMAND))
		{
			return false;
		}
	}

	//CPCMain pcMain;
	OnPortalEvent(pTarget, &Dest);

	return true;
}


// hp charName,HP[,maxHP]
DECLARE_CHEAT_COMMAND_PROC(HP)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	// hp charName,value,maxValue
	string sCharName;
	int value=0,maxValue=0;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sCharName = (*pos);
	if(++pos == vParams.end()) return false;
	value = _ttoi((*pos).c_str());
	if(++pos != vParams.end()) 
	{
		maxValue = _ttoi((*pos).c_str());
	}

	CPC* pTarget = NULL;
	if(sCharName.compare("@") == 0)					// Target is ME!!!
	{
		pTarget = GetPCMgr()->Find(uiInstanceID);
	}
	else
	{
		pTarget = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	}
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;

	//CCharacter* pTarget = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	//CLTAutoPtr<CCharacter> apTarget(pTarget);
	//if(!pTarget) 
	//{
	//	UINT32 uiInstanceID = atoi(sCharName.c_str());
	//	pTarget = GetMobManager2()->Find(uiInstanceID);
	//	if(!pTarget)
	//		return false;
	//}

	//CPCMain pcMain;
	AddHP(pTarget,value);

	return true;
}

DECLARE_CHEAT_COMMAND_PROC(SP)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	string sCharName;
	int value=0,maxValue=0;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sCharName = (*pos);
	if(++pos == vParams.end()) return false;
	value = _ttoi((*pos).c_str());
	if(++pos != vParams.end()) 
	{
		maxValue = _ttoi((*pos).c_str());
	}

	CPC* pTarget = NULL;
	if(sCharName.compare("@") == 0)					// Target is ME!!!
	{
		pTarget = GetPCMgr()->Find(uiInstanceID);
	}
	else
	{
		pTarget = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	}
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;


	//CPCMain pcMain;
	AddSP(pTarget,value);

	return true;
}

DECLARE_CHEAT_COMMAND_PROC(Ely)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	string sCharName;
	int value=0;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sCharName = (*pos);
	if(++pos == vParams.end()) return false;
	value = _ttoi((*pos).c_str());

	CPC* pTarget = NULL;
	if(sCharName.compare("@") == 0)					// Target is ME!!!
	{
		pTarget = GetPCMgr()->Find(uiInstanceID);
	}
	else
	{
		pTarget = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	}
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;

	//CPCMain PCMain;
	AddMoney(pTarget, value);

	CPC* pActor= GetPCMgr()->Find(uiInstanceID);
	CLTAutoPtr<CPC> apActor(pActor);
	if(pActor) 
	{
		TCHAR szEtc[MAX_PATH]={0};
		_stprintf(szEtc,"Ely=[%d]",value);
		Log_CheatKey(pActor,COSPPacket4Log::LOGTYPE_CHEAT::ELY,pTarget,szEtc);
	}
	return true;
}

DECLARE_CHEAT_COMMAND_PROC(Exp)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	string sCharName;
	UINT64 value=0;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sCharName = (*pos);
	if(++pos == vParams.end()) return false;
	value = _ttoi64((*pos).c_str());

	CPC* pTarget = NULL;
	if(sCharName.compare("@") == 0)					// Target is ME!!!
	{
		pTarget = GetPCMgr()->Find(uiInstanceID);
	}
	else
	{
		pTarget = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	}
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;


	pTarget->SetExp((UINT64)value);

	CPC* pActor= GetPCMgr()->Find(uiInstanceID);
	CLTAutoPtr<CPC> apActor(pActor);
	if(pActor) 
	{
		TCHAR szEtc[MAX_PATH]={0};
		_stprintf(szEtc,"Exp=[%I64u]",value);
		Log_CheatKey(pActor,COSPPacket4Log::LOGTYPE_CHEAT::EXP,pTarget,szEtc);
	}

	return true;
}

DECLARE_CHEAT_COMMAND_PROC(SkillPoint)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	string sCharName;
	int value=0;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sCharName = (*pos);
	if(++pos == vParams.end()) return false;
	value = _ttoi((*pos).c_str());

	CPC* pTarget = NULL;
	if(sCharName.compare("@") == 0)					// Target is ME!!!
	{
		pTarget = GetPCMgr()->Find(uiInstanceID);
	}
	else
	{
		pTarget = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	}
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;


	int oldValue = pTarget->GetSkillPoint();

	pTarget->SetSkillPoint((UINT16)value);

	CPC* pActor= GetPCMgr()->Find(uiInstanceID);
	CLTAutoPtr<CPC> apActor(pActor);
	if(pActor) 
	{
		TCHAR szEtc[MAX_PATH]={0};
		_stprintf(szEtc,"[%d]->[%d]",oldValue,value);
		Log_CheatKey(pActor,COSPPacket4Log::LOGTYPE_CHEAT::SKILLPOINT,pTarget,szEtc);
	}

	return true;
}

DECLARE_CHEAT_COMMAND_PROC(Level)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	string sCharName;
	int value=0;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sCharName = (*pos);
	if(++pos == vParams.end()) return false;
	value = _ttoi((*pos).c_str());

	CPC* pTarget = NULL;
	if(sCharName.compare("@") == 0)					// Target is ME!!!
	{
		pTarget = GetPCMgr()->Find(uiInstanceID);
	}
	else
	{
		pTarget = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	}
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;


	// level up & down 
	UINT16 iLv = (UINT16)value;
	UINT16 iOldLv = pTarget->GetLevel();

	// Up/Down lv 
	if(iLv < iOldLv)
	{
		// 1레벨로 만들어 두고 다시 세팅.
		DBDataPC tCharInfo={0,};
		int iError = GetCreateAvatarInfoManager()->GetCharInfo(pTarget->GetClass(), pTarget->GetGender(), &tCharInfo);

		if(iError==0)
		{
			pTarget->SetExp(tCharInfo.iExp);
			pTarget->SetLevel(1);
			pTarget->SetBasicValue(ABILITY_ATK,tCharInfo.Stat[STAT_ATK]);
			pTarget->SetLUKBasic((int)tCharInfo.Stat[STAT_LUK]);
			pTarget->SetDEFBasic((int)tCharInfo.Stat[STAT_DEF]);
			pTarget->SetELEBasic((int)tCharInfo.Stat[STAT_ELE]);

		}
	}

	EXP iReqExp = GetLevelUpMgr()->GetBaseExp(iLv) - pTarget->GetCurrExp() ;

	//CPCMain PCMain;

	// 2006.02.21 dhpark 경험치 패널티가 필요해서 죽은상태검사를 로직에서 하기로 경정되어서 추가합니다.
	if(!pTarget->IsDead()) AddExp(pTarget, iReqExp);

	CPC* pActor= GetPCMgr()->Find(uiInstanceID);
	CLTAutoPtr<CPC> apActor(pActor);
	if(pActor) 
	{
		TCHAR szEtc[MAX_PATH]={0};
		_stprintf(szEtc,"[%d]->[%d]",iOldLv,iLv);
		Log_CheatKey(pActor,COSPPacket4Log::LOGTYPE_CHEAT::LEVEL,pTarget,szEtc);
	}

	return true;
}

DECLARE_CHEAT_COMMAND_PROC(GiveItem)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	vParams;
	string sCharName;

	ITEM tItem = {0,};
	tItem.iStackCount = 1;  // 기본값
	tItem.iRare = 1;		// 기본값


	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sCharName = (*pos);

	if(++pos == vParams.end()) return false;
	tItem.iItemID = _ttoi((*pos).c_str());

	if(++pos != vParams.end()) 
		tItem.iStackCount = (UINT8)_ttoi((*pos).c_str());
	

	if( (pos != vParams.end()) && (++pos != vParams.end()) ) 
	{
		tItem.iRare = (UINT8)_ttoi((*pos).c_str());
	}

	CPC* pCheater = GetPCMgr()->Find(uiInstanceID);
	CLTAutoPtr<CPC> apCheater(pCheater);
	if(!pCheater) return false;

	CPC* pTarget = NULL;
	if(sCharName.compare("@") == 0)					// Target is ME!!!
	{
		pTarget = GetPCMgr()->Find(uiInstanceID);
	}
	else
	{
		pTarget = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	}
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;


	if(pCheater->GetID() != pTarget->GetID()) return false;
	CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(tItem.iItemID);
	if(pItemInfo)
	{
		if(tItem.iStackCount > pItemInfo->GetStackMax())
			tItem.iStackCount = pItemInfo->GetStackMax();

		CPCMain::CreateItem(pTarget, pItemInfo->m_InventoryType, tItem);

		CPC* pActor= GetPCMgr()->Find(uiInstanceID);
		CLTAutoPtr<CPC> apActor(pActor);
		if(pActor) 
		{
			TCHAR szEtc[MAX_PATH]={0};
			_stprintf(szEtc,"ItemID=[%d],Count=[%d],rare=[%d]",tItem.iItemID,tItem.iStackCount,tItem.iRare);
			Log_CheatKey(pActor,COSPPacket4Log::LOGTYPE_CHEAT::GIVEITEM,pTarget,szEtc);
		}

		return true;
	}

	return false;
}

DECLARE_CHEAT_COMMAND_PROC(LearnSkill)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	vParams;
	string	sCharName;
	int		iSkillID;


	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sCharName = (*pos);

	if(++pos == vParams.end()) return false;
	iSkillID = _ttoi((*pos).c_str());

	CPC* pTarget = NULL;
	if(sCharName.compare("@") == 0)					// Target is ME!!!
	{
		pTarget = GetPCMgr()->Find(uiInstanceID);
	}
	else
	{
		pTarget = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	}
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;

	//CPCMain pcMain;
	bool bOK = AddSkill(pTarget, iSkillID);
	if(bOK)
	{
		CPC* pActor= GetPCMgr()->Find(uiInstanceID);
		CLTAutoPtr<CPC> apActor(pActor);
		if(pActor) 
		{
			TCHAR szEtc[MAX_PATH]={0};
			_stprintf(szEtc,"SkillID=[%d]",iSkillID);
			Log_CheatKey(pActor,COSPPacket4Log::LOGTYPE_CHEAT::LEARNSKILL,pTarget,szEtc);
		}
	}
	return true;
}

DECLARE_CHEAT_COMMAND_PROC(AddTitle)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	vParams;
	string	sCharName;
	int		iTitleID;


	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sCharName = (*pos);

	if(++pos == vParams.end()) return false;
	iTitleID = _ttoi((*pos).c_str());

	CPC* pTarget = NULL;
	if(sCharName.compare("@") == 0)					// Target is ME!!!
	{
		pTarget = GetPCMgr()->Find(uiInstanceID);
	}
	else
	{
		pTarget = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	}
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;


	//CPCMain pcMain;
	bool bOK = AddTitle(pTarget, iTitleID);
	if(bOK)
	{
		CPC* pActor= GetPCMgr()->Find(uiInstanceID);
		CLTAutoPtr<CPC> apActor(pActor);
		if(pActor) 
		{
			TCHAR szEtc[MAX_PATH]={0};
			_stprintf(szEtc,"TitleID=[%d]",iTitleID);
			Log_CheatKey(pActor,COSPPacket4Log::LOGTYPE_CHEAT::ADDTITLE,pTarget,szEtc);
		}
	}

	return true;
}

DECLARE_CHEAT_COMMAND_PROC(ChangeClass)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	vParams;
	string	sCharName;
	CLASS_TYPE	eNewClassType;


	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sCharName = (*pos);

	if(++pos == vParams.end()) return false;
	eNewClassType = (CLASS_TYPE)_ttoi((*pos).c_str());

	CPC* pTarget = NULL;
	if(sCharName.compare("@") == 0)					// Target is ME!!!
	{
		pTarget = GetPCMgr()->Find(uiInstanceID);
	}
	else
	{
		pTarget = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	}
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;


	bool bOK = ChangeClass(pTarget, eNewClassType);
	if(bOK)
	{
		TRASH_ITEM tTrashItem ;
		STATUS_INFO statInfo = {0,};
		pTarget->GetCharStatInfo(&statInfo);

		CPacketComposer packet(CHAR_SC_CHANGE_CLASS);
		packet << pTarget->GetGUID();
		packet << (GLOBAL_STRING_ID)0;
		packet << (UINT8) pTarget->GetClass();
		packet << pTarget->GetMoney();
		packet << (UINT16)pTarget->GetSkillPoint();
		packet << (UINT8)0;
		packet.PushBack(&statInfo, sizeof(STATUS_INFO));
		packet << (UINT8)0;
		packet.PushBack(&tTrashItem, sizeof(TRASH_ITEM));
		SENDPACKET2(pTarget, packet);
	}

	return true;
}

DECLARE_CHEAT_COMMAND_PROC(ClearSkill)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	vParams;
	string	sCharName;
	
	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sCharName = (*pos);

	CPC* pTarget = NULL;
	if(sCharName.compare("@") == 0)					// Target is ME!!!
	{
		pTarget = GetPCMgr()->Find(uiInstanceID);
	}
	else
	{
		pTarget = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	}

	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;

	InitSkillPoint(pTarget);
	return true;
}
// MapEvent charName,mapEventType,mapEventID
DECLARE_CHEAT_COMMAND_PROC(MapEvent)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	string sCharName;
	int mapEventType = 0;
	int mapEventID = 0;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sCharName = (*pos);
	if(++pos == vParams.end()) return false;
	mapEventType = _ttoi((*pos).c_str());
	if(++pos == vParams.end()) return false;
	mapEventID = _ttoi((*pos).c_str());

	CPC* pTarget = NULL;
	if(sCharName.compare("@") == 0)					// Target is ME!!!
	{
		pTarget = GetPCMgr()->Find(uiInstanceID);
	}
	else
	{
		pTarget = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	}
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;


	//CPCMain pcMain;
	GLOBAL_STRING_ID ErrorID = EventRaise(pTarget,(UINT8)mapEventType,mapEventID);
	if(0 != ErrorID)
	{
		return false;
	}
	
	return true;
}

// Test_Attack charName,targetName
DECLARE_CHEAT_COMMAND_PROC(Notice)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	UINT8 iDisplayTime = 0;
	UINT8 iDisplayOption = 0;
	UINT16 len = 0;
	string sNoticeMsg;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	iDisplayTime = (UINT8)_ttoi((*pos).c_str());					// <displayTime>
	if(++pos == vParams.end()) return false;
	iDisplayOption = (UINT8)_ttoi((*pos).c_str());					// <displayOption>
	if(++pos == vParams.end()) return false;

	sNoticeMsg = (*pos);									// <mesaage>. space 허용
	while(++pos != vParams.end())
	{
		sNoticeMsg += " ";
		sNoticeMsg += (*pos);				
	} 
	len = (UINT16)sNoticeMsg.length();

	RESULTCODE		resultCode = LT_NO_ERROR;
	CPacketComposer packet(MSG_SC_NOTICE);
	if(resultCode == LT_NO_ERROR && len > 0)
	{
		packet << resultCode << iDisplayTime << iDisplayOption << len;
		packet.PushBack(sNoticeMsg.c_str(),(USHORT)len);
		GetPCMgr()->BroadcastPacket(packet);
		return true;
	}

	return false;
}

// return = "<ServerID> <FPS> <nCurUsers> <nMOB> <nDynamicObject>
DECLARE_CHEAT_COMMAND_PROC(ServerStatus)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	string sCharName;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) 
	{
		// Cheat 명령자
		CPC* pActor = GetPCMgr()->Find(uiInstanceID);
		if(pActor)
		{
			sCharName = pActor->GetName();
		}
		else return false;
	}
	else
	{
		sCharName = (*pos);
	}

	TCHAR szMsg[MAX_CHATMSG_LEN+1] = {0,};

	_stprintf(szMsg,"SID=[%d] Tm=[%.0f] Tdb=[%.0f] nPC=[%d] nMOB=[%d] nObj=[%d] Indun=[%d] PVPIndun=[%d] ",
		g_ServerID,g_fFPS_Tm,g_fFPS_Tdb,GetPCMgr()->GetCount(),GetMobManager2()->GetCount(),GetDynamicObjectManager()->GetCount(),GetIndunMgr()->GetCount(),GetPVPIndunMgr()->GetCount());

	CPC* pPC = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	CLTAutoPtr<CCharacter> apTarget(pPC);
	if(pPC) 
	{
		CPCMain::SendMsg(pPC,SCOPE_SYSTEMMSG,szMsg);
		return true;
	}

	return false;
}

// Where	 <targetName>							
// return ="<targetName> [stageID,mapGroupID] posX=[%d] posY=[%d]"
DECLARE_CHEAT_COMMAND_PROC(Where)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	string sTargetName;

	bool bResp = false;
	int iWhereID = 0; 
	UINT32  uiSeq = 0;

	vector<string>::const_iterator pos = vParams.begin();

	if(pos == vParams.end()) 
	{
		sTargetName = "@";
	}
	else
	{
		sTargetName = (*pos);
		
		pos++;
		
		if (pos != vParams.end())
		{
			bResp = true;
			iWhereID = atoi((*pos).c_str());

			pos++;

			if (pos != vParams.end())
			{
				uiSeq = atoi((*pos).c_str());
			}
		}
	}

	CPC* pActor = GetPCMgr()->Find(uiInstanceID);
	CLTAutoPtr<CPC> apActor(pActor);
	if(!pActor) return false;

	TCHAR szMsg[MAX_CHATMSG_LEN+1] = {0,};
	CPC* pTarget = NULL;
	if(sTargetName.compare("@") == 0)					// Target is ME!!!
	{
		pTarget = GetPCMgr()->Find(uiInstanceID);
	}
	else
	{
		pTarget = GetPCMgr()->Find((TCHAR*)sTargetName.c_str());

#ifdef _DEBUG
		// MOB에 대한 검색 지원(디버그모드에서만)
		if(!pTarget)
		{
			UINT32 uiInstanceID_MOB = _ttoi(sTargetName.c_str());
			CMonster* pMOB = GetMobManager2()->Find(uiInstanceID_MOB);
			if(pMOB)
			{
				_stprintf(szMsg,"[%s] SID=[%d] [%d,%d] posX=[%.2f] posY=[%.2f]",
					pMOB->GetName(),g_ServerID,pMOB->GetStageID(),pMOB->GetMapGroupID(),pMOB->GetPosX(),pMOB->GetPosY());

				if(pActor)
					CPCMain::SendMsg(pActor,SCOPE_SYSTEMMSG,szMsg);
				return true;
			}
		}
#endif
	}

	//{
		CLTAutoPtr<CCharacter> apTarget(pTarget);
		if(pTarget)
		{
			_stprintf(szMsg,"[%s] SID=[%d] [%d,%d] posX=[%.2f] posY=[%.2f]",
				pTarget->GetName(),g_ServerID,pTarget->GetStageID(),pTarget->GetMapGroupID(),pTarget->GetPosX(),pTarget->GetPosY());
		}
		else
		{
			//_stprintf(szMsg,"[%s] : NOT FOUND!!!",sTargetName.c_str());

			// GM --> MS
			CPacketComposer packet(GM_COMMAND_CHEAT_WHERE);
			//UINT32	uiActorCharID = pActor->GetCharID();
			DECLARE_VAR(TCHAR,szActorCharName,MAX_LEN_NAME);
			DECLARE_VAR(TCHAR,szTargetCharName,MAX_LEN_NAME);
			memcpy(szActorCharName,pActor->GetName(),LEN_NAME);
			memcpy(szTargetCharName,sTargetName.c_str(),LEN_NAME);
			//packet << uiActorCharID;
			packet.PushBack(szActorCharName,LEN_NAME+1);
			packet.PushBack(szTargetCharName,LEN_NAME+1);
			packet.PushBack(&bResp,sizeof(bool));
			packet << iWhereID;
			packet << uiSeq;
			g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
		}
	//}

	if(pActor) 
	{
		if (bResp)
		{
			if (pTarget)
			{
				///커깃槨gm琅뵀
				if(pTarget->CheckPermission(CHEAT_CS_COMMAND))
				{
					pActor->CleanWhereItemInfo(iWhereID);
					CPacketComposer packet(ITEM_SC_WHERE);
					packet << (GLOBAL_STRING_ID)LT_ERROR_NOT_FOUND; // 성공
					packet << iWhereID;
					packet << uiSeq;
					packet << (UINT8)0;
					packet.PushBack(pActor->GetName(), LEN_NAME+1);
					packet.PushBack(pTarget->GetName(), LEN_NAME+1);
					SENDPACKET2(pActor, packet);
					return true;
				}

				if (pActor->CheckDestoryWhereItem(iWhereID))
				{
					CPacketComposer packet(ITEM_SC_WHERE);
					packet << (GLOBAL_STRING_ID)ErrNoError; // 성공
					packet << iWhereID;
					packet << uiSeq;
					packet << (UINT8)1;
					packet.PushBack(pActor->GetName(), LEN_NAME+1);
					packet.PushBack(pTarget->GetName(), LEN_NAME+1);
					packet << (UINT16)g_ServerID;
					packet << (UINT)pTarget->GetStageID();
					packet << (UINT)pTarget->GetMapGroupID();
					packet << (UINT)pTarget->GetPosX();
					packet << (UINT)pTarget->GetPosY();

					SENDPACKET2(pActor, packet);
					SENDPACKET2(pTarget, packet);
				}
				else
				{
					CPacketComposer packet(ITEM_SC_WHERE);
					packet << (GLOBAL_STRING_ID)ErrNotExistItem; // 성공
					packet << iWhereID;
					packet << uiSeq;
					packet << (UINT8)0;
					packet.PushBack(pActor->GetName(), LEN_NAME+1);
					packet.PushBack(pTarget->GetName(), LEN_NAME+1);
					SENDPACKET2(pActor, packet);
				}
			}
		}
		else
		{
			CPCMain::SendMsg(pActor,SCOPE_SYSTEMMSG,szMsg);
		}

		return true;
	}

	return false;
}

// Version <charName>
DECLARE_CHEAT_COMMAND_PROC(Version)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	string sCharName;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) 
	{
		// Cheat 명령자
		CPC* pActor = GetPCMgr()->Find(uiInstanceID);
		if(pActor)
		{
			sCharName = pActor->GetName();
		}
		else return false;
	}
	else
		sCharName = (*pos);

	TCHAR szMsg[MAX_CHATMSG_LEN+1] = {0,};

	_stprintf(szMsg,"Version=[%d.%d]",g_uiVersionMajor,g_uiVersionMinor);

	CPC* pPC = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	CLTAutoPtr<CCharacter> apTarget(pPC);
	if(pPC) 
	{
		CPCMain::SendMsg(pPC,SCOPE_SYSTEMMSG,szMsg);
		return true;
	}

	return false;
}

// Version <charName>
DECLARE_CHEAT_COMMAND_PROC(Fatigue)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	string sCharName;
	int iValue=0; 

	vector<string>::const_iterator pos = vParams.begin();

	if(pos == vParams.end()) return false;
	sCharName = (*pos);

	if(++pos == vParams.end()) return false;
	iValue = _ttoi((*pos).c_str());

	CPC* pTarget = NULL;
	if(sCharName.compare("@") == 0)					// Target is ME!!!
	{
		pTarget = GetPCMgr()->Find(uiInstanceID);
	}
	else
	{
		pTarget = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	}
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;

	{
		pTarget->SetFetigue(iValue);
		TCHAR szMsg[MAX_CHATMSG_LEN+1] = {0,};
		_stprintf(szMsg,"Fatigue=[%d]",pTarget->GetFetigue());

		CPCMain::SendMsg(pTarget,SCOPE_SYSTEMMSG,szMsg);
		return true;
	}

	return false;
}

DECLARE_CHEAT_COMMAND_PROC(ExtendSlot)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	string sCharName;
	int ContainerType  = 0;
	int value=0; 

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sCharName = (*pos);

	if(++pos == vParams.end()) return false;
	ContainerType = _ttoi((*pos).c_str());

	if(++pos == vParams.end()) return false;
	value = _ttoi((*pos).c_str());

	CPC* pTarget = NULL;
	if(sCharName.compare("@") == 0)					// Target is ME!!!
	{
		pTarget = GetPCMgr()->Find(uiInstanceID);
	}
	else
	{
		pTarget = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	}
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;

	//CPCMain PCMain;
	ExtendedContainer(pTarget, (CONTAINER_TYPE)ContainerType, value);

	CPC* pActor= GetPCMgr()->Find(uiInstanceID);
	CLTAutoPtr<CPC> apActor(pActor);
	if(pActor) 
	{
		TCHAR szEtc[MAX_PATH]={0};
		_stprintf(szEtc,"ContainerType=[%d] Value=[%d]",ContainerType,value);
		Log_CheatKey(pActor,COSPPacket4Log::LOGTYPE_CHEAT::EXTENDSLOT,pTarget,szEtc);
	}


	return true;
}


// Speedup		<charName> <xDelta> [<yDelta>]							// 캐릭터의 이동속도 증가/감소
DECLARE_CHEAT_COMMAND_PROC(Speedup)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	string sCharName;
	int xDelta=0, yDelta=0;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sCharName = (*pos);
	if(++pos == vParams.end()) return false;
	xDelta = _ttoi((*pos).c_str());					//new X velocity = 기존 속도값 + xDelta
	if(++pos != vParams.end()) 
	{
		yDelta = _ttoi((*pos).c_str());				//new Y velocity = 기존 속도값 + yDelta
	}

	CPC* pTarget = NULL;
	if(sCharName.compare("@") == 0)					// Target is ME!!!
	{
		pTarget = GetPCMgr()->Find(uiInstanceID);
	}
	else
	{
		pTarget = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	}
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;


	CPC* pActor= GetPCMgr()->Find(uiInstanceID);
	CLTAutoPtr<CPC> apActor(pActor);
	if(!pActor) 
	{
		return false;
	}
	else
	{
		TCHAR szEtc[MAX_PATH]={0};
		_stprintf(szEtc,"x=[%d],y=[%d]",xDelta,yDelta);
		Log_CheatKey(pActor,COSPPacket4Log::LOGTYPE_CHEAT::SPEEDUP,pTarget,szEtc);
	}

	return CPCMain::Speedup(pTarget,xDelta,yDelta);
}

// Offline		<loginID>											// MGMT상에서 Online으로 설정된 유저를 삭제하여 재로긴 가능하게 함
DECLARE_CHEAT_COMMAND_PROC(Offline)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	string sLoginID;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sLoginID = (*pos);

	if(sLoginID.length() > MAX_LEN_ID_DB)
		return false;

	DECLARE_VAR(TCHAR,szLoginID,MAX_LEN_ID);

	_tcsncpy(szLoginID,(char*)sLoginID.c_str(),MAX_LEN_ID);
	
	CPacketComposer packet(GM_FORCE_OFFLINE);
	packet.PushBack(&szLoginID,MAX_LEN_ID);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());

	return true;
}

// Reconnect	<"OSPLog" | "OSPCash" | "MS">
DECLARE_CHEAT_COMMAND_PROC(Reconnect)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	string sServer;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sServer = (*pos);

	if(_tcsicmp(sServer.c_str(),"OSPLog") == 0)
	{
	}
	else if(_tcsicmp(sServer.c_str(),"OSPCash") == 0)
	{
		g_Connector2OSP.Close();

		// 해당 Connector를 close 하면 자동으로 Reconnect한다.
	}
	else if(_tcsicmp(sServer.c_str(),"MS") == 0)
	{
		if(g_Connector2MS.IsConnected())
		{
			g_Connector2MS.Close();
			Sleep(10);
		}

		g_Connector2MS.Connect((TCHAR*)g_sMS_IP.c_str(),g_usMS_Port);
	}
	else
		return false;

	return true;
}


// ForceChannelChange <destSvrIfP> <port> [<ALL [<exceptCharName>]> | <charName>]
DECLARE_CHEAT_COMMAND_PROC(ForceChannelChange)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	string ip;
	USHORT usPort = 0;
	string sCharName;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	ip = (*pos);
	if(++pos == vParams.end()) return false;
	usPort = (USHORT)_ttoi((*pos).c_str());
	if(++pos == vParams.end()) return false;
	sCharName = (*pos);									// ALL or CharName


	//1. all disconnect : destSvrIP == "0", sCharName == "ALL"
	//2. 특정 캐릭터 disconnect : destSvrIP == "0", sCharName != NULL
	if(_tcsicmp(sCharName.c_str(),"ALL") != 0)
	{
		CPC* pPC = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
		CLTAutoPtr<CPC> apPC(pPC);
		if(pPC)
		{
			GLOBAL_STRING_ID	itemID = 0;

			CPacketComposer packet(GAME_SC_CHANGE_CHANNEL);
			packet << (GLOBAL_STRING_ID)itemID;
			DECLARE_VAR(TCHAR,szPublicIP,LEN_IP);
			USERID userID = pPC->GetUserID();
			PASSPORT passport2 = pPC->GetPassport();
			int nLen = min(LEN_IP-1,ip.length());
			_tcsncpy(szPublicIP,ip.c_str(),nLen);

			packet.PushBack(szPublicIP,LEN_IP);
			packet << usPort;
			packet << userID << passport2;

			SENDPACKET2(pPC,packet);
		}
	}
	else
	{
		string sExceptCharName = "";
		if(++pos != vParams.end()) 
		{
			sExceptCharName = (*pos);						// ALL <exceptCharName>
		}

		GetPCMgr()->ForceChannelChange((TCHAR*)ip.c_str(),usPort,(TCHAR*)sExceptCharName.c_str());
	}

	return true;
}

// Kickout <charName> | ALL											// 강제 퇴출
DECLARE_CHEAT_COMMAND_PROC(Kickout)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	string sCharName;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sCharName = (*pos);									// ALL or CharName

	if(_tcsicmp(sCharName.c_str(),"ALL") == 0)
	{
		GetSessionMgr2()->KickoutAllSessions();
	}
	else
	{
		CPC* pPC = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
		CLTAutoPtr<CPC> apPC(pPC);
		if(pPC)
		{
			CSessionContext* pSessionContext = pPC->GetSocketContext();
			if(pSessionContext)
			{
				GetSessionMgr2()->Kickout(pSessionContext);
			}
		}
	}

	return true;
}

// Test code
DECLARE_CHEAT_COMMAND_PROC(Test_Gift)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	vParams;
	string sCharName;
	int iFlag = 0;  // 0: List 가져오기 1: 찾기
	__int64 iGiftNO;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sCharName = (*pos);

	if(++pos == vParams.end()) return false;
	iFlag = _ttoi((*pos).c_str());

	if(++pos == vParams.end()) return false;
	iGiftNO = _ttoi64((*pos).c_str());	

	CPC* pTarget = NULL;
	if(sCharName.compare("@") == 0)					// Target is ME!!!
	{
		pTarget = GetPCMgr()->Find(uiInstanceID);
	}
	else
	{
		pTarget = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	}
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;


	if(iFlag==0 )
	{
		if(CPCMain::Proc_GIFT_CS_LIST(pTarget))
		{
			// ERROR PACKET 보내기
			CPacketComposer packet(GIFT_SC_LIST);
			packet << pTarget->GetGUID();
			packet << DEFAULT_ERROR_ID;
			SENDPACKET2(pTarget, packet);
		}
	}
	else
		CPCMain::Proc_GIFT_CS_GET(pTarget, iGiftNO);

	return false;
}

DECLARE_CHEAT_COMMAND_PROC(CashShop)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	vParams;
	string sCharName;
	int iFlag = 0;  // 0: Close 1: Open

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	iFlag = _ttoi((*pos).c_str());

	g_iOSPCashShopMode = iFlag;
	return false;
}

// 테스트
DECLARE_CHEAT_COMMAND_PROC(Wish)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	vParams;
	string	sCharName;
	
	int		iType; // 0:추가, 1:삭제
	int		iPackageID;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sCharName = (*pos);

	if(++pos == vParams.end()) return false;
	iType = _ttoi((*pos).c_str());

	if(++pos == vParams.end()) return false;
	iPackageID = _ttoi((*pos).c_str());

	CPC* pTarget = NULL;
	if(sCharName.compare("@") == 0)					// Target is ME!!!
	{
		pTarget = GetPCMgr()->Find(uiInstanceID);
	}
	else
	{
		pTarget = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	}
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;


	//CPCMain pcMain;
	
	if(0 == iType)
	{
		Proc_CASHSHOP_CS_WISH_ADD(pTarget, iPackageID);
	}
	else
	{
		Proc_CASHSHOP_CS_WISH_DEL(pTarget, iPackageID);
	}

	return true;
}

// Speedup		<charName> <xDelta> [<yDelta>]							// 캐릭터의 이동속도 증가/감소
DECLARE_CHEAT_COMMAND_PROC(Stat)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	string sCharName;
	int iStat = 0;
	int iAdd = 0;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sCharName = (*pos);

	if(++pos == vParams.end()) return false;
	iStat = _ttoi((*pos).c_str());					//
	if(++pos != vParams.end()) 
	{
		iAdd = _ttoi((*pos).c_str());				//
	}

	CPC* pTarget = NULL;
	if(sCharName.compare("@") == 0)					// Target is ME!!!
	{
		pTarget = GetPCMgr()->Find(uiInstanceID);
	}
	else
	{
		pTarget = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	}
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;


	CPC* pActor= GetPCMgr()->Find(uiInstanceID);
	CLTAutoPtr<CPC> apActor(pActor);
	if(!pActor) 
	{
		return false;
	}
	else
	{
		//TCHAR szEtc[MAX_PATH]={0};
		//_stprintf(szEtc,"x=[%d],y=[%d]",xDelta,yDelta);
		//Log_CheatKey(pActor,COSPPacket4Log::LOGTYPE_CHEAT::SPEEDUP,pTarget,szEtc);

		STATUS_CMD tStatusCommand[1] = {0,};

		tStatusCommand[0].CommandID = MakeApplyCmdID(STAT_CMD, iStat);
		tStatusCommand[0].Param.iValue[0] =	iAdd;

		return pActor->EffectStatus(tStatusCommand, 1);
	}
}

// Hide <charName> < 0 | 1 >										// 0 (disable,default), 1(enable,hiden)
DECLARE_CHEAT_COMMAND_PROC(Hide)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	string sTarget;	// "@ or *"
	int iOption = 0;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sTarget = (*pos);								

	if(++pos == vParams.end()) return false;
	iOption = _ttoi((*pos).c_str());								

	if(sTarget.compare("@") == 0)	// ME
	{
	}

#if 1
	// by zjp
	CPC* pTarget = NULL;
	if(sTarget.compare("@") == 0)					// Target is ME!!!
	{
		pTarget = GetPCMgr()->Find(uiInstanceID);
	}
	else
	{
		pTarget = GetPCMgr()->Find((TCHAR*)sTarget.c_str());
	}
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;

	// pTarget->SetHideOption(iOption);
	if (iOption == 0)
	{
		pTarget->UnsetCounter(MASK(INVISIBLE));
		pTarget->UnsetCounter(MASK(UNTARGETABLE));
	}
	else
	{
		pTarget->SetCounter(MASK(INVISIBLE));
		pTarget->SetCounter(MASK(UNTARGETABLE));
	}

#else
	CPC* pTarget = NULL;
	if(sTarget.compare("@") == 0)					// Target is ME!!!
	{
		pTarget = GetPCMgr()->Find(uiInstanceID);
	}
	else
	{
		pTarget = GetPCMgr()->Find((TCHAR*)sTarget.c_str());
	}
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;

	pTarget->SetHideOption(iOption);
#endif

	return true;
}

DECLARE_CHEAT_COMMAND_PROC(SubLogic)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	string sTarget;	// "@ or *"
	string sCommand;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sTarget = (*pos);								

	if(++pos == vParams.end()) return false;
	sCommand = (*pos);								

	DebugPrint("SubLogic : cmd=[%s] scope=[%s]\n",sCommand.c_str(),sTarget.c_str());


	if(sTarget.compare("*") == 0)		// ALL
	{

	}
	else if(sTarget.compare("@") == 0)	// ME
	{

	}
	return true;
}

// CreateMob		<MOBID> [<fRespawnTime> <count> <PosX> <PosY> <StageID> <MapGroupID> <IndunID>]	// 몹을 생성합니다. 몹아이디만 입력하면 치트키를 사용하는 유저의 위치에 1마리의 몹을 생성합니다.
DECLARE_CHEAT_COMMAND_PROC(CreateMob)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	UINT32 uiMobID = 0;
	float fRespawnTime = 0.0f;
	INT32 iCount = 0;
	float fPosX=0.0f,fPosY=0.0f;
	UINT32 uiStageID=0,uiMapGroupID=0;
	UINT32 uiIndunID = 0;

	CPC* pTarget = GetPCMgr()->Find(uiInstanceID);
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	uiMobID = _ttoi((*pos).c_str());
	fRespawnTime = 0.0f;
	iCount = 1;
	fPosX = pTarget->GetPosX();
	fPosY = pTarget->GetPosY();
	uiStageID = pTarget->GetStageID();
	uiMapGroupID = pTarget->GetMapGroupID();
	uiIndunID = pTarget->GetIndunID();

	if(++pos != vParams.end())
	{
		fRespawnTime = (float)atof((*pos).c_str());

		if(++pos != vParams.end())
		{
			iCount = _ttoi((*pos).c_str());

			if(++pos != vParams.end())
			{
				fPosX = (float)atof((*pos).c_str());

				if(++pos != vParams.end())
				{
					fPosY = (float)atof((*pos).c_str());

					if(++pos != vParams.end())
					{
						uiStageID = _ttoi((*pos).c_str());

						if(++pos != vParams.end())
						{
							uiMapGroupID = _ttoi((*pos).c_str()); 

							if(++pos != vParams.end())
							{
								uiIndunID = _ttoi((*pos).c_str()); 
							}
						}
					}
				}
			}
		}
	}

	if(NULL == GetSynchManager()->GetSynchMap(uiStageID, uiMapGroupID, uiIndunID))
	{
		TCHAR* pszError = "STAGEID or MAPGROUPID or INDUNID : INVALID_ID";
		CPCMain::SendMsg(pTarget,SCOPE_SYSTEMMSG,pszError);
		return false;
	}

	for(int i=0; i<iCount; i++)
	{
		GetMobManager2()->CreateMOB(uiMobID, fRespawnTime, uiStageID, uiMapGroupID, fPosX, fPosY, uiIndunID);
	}

	return true;
}

DECLARE_CHEAT_COMMAND_PROC(PVPPoint)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	string sCharName;
	int value=0;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sCharName = (*pos);
	if(++pos == vParams.end()) return false;
	value = _ttoi((*pos).c_str());

	CPC* pTarget = NULL;
	if(sCharName.compare("@") == 0)					// Target is ME!!!
	{
		pTarget = GetPCMgr()->Find(uiInstanceID);
	}
	else
	{
		pTarget = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	}
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;
	pTarget->SetPVPPoint(value);
	STATUS_CHANGE tStat = {STATUS_PVP_POINT,pTarget->GetPVPPoint()};
	SendUpdateStat (pTarget, 1, &tStat,true);


	return true;
}

// CreateMapEvent	<MapEventID> [<uiMaxUseCnt>] // 맵이벤트를 치터가 속한 인던(채널은 인던0)에 생성합니다.
DECLARE_CHEAT_COMMAND_PROC(CreateMapEvent)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	UINT32 uiMapEventID = 0;
	UINT32 uiIndunID = 0;
	UINT32 uiMaxUseCnt = 0;

	CPC* pTarget = GetPCMgr()->Find(uiInstanceID);
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	uiMapEventID = _ttoi((*pos).c_str());
	uiIndunID = pTarget->GetIndunID();

	if(++pos != vParams.end()) 
	{
		uiMaxUseCnt = _ttoi((*pos).c_str());
	}

	if(!GetEventManager()->CreateMapEvent(uiMapEventID, uiIndunID, uiMaxUseCnt))
	{
		TCHAR* pszError = "CreateMapEvent failed...";
		CPCMain::SendMsg(pTarget,SCOPE_SYSTEMMSG,pszError);
		return false;
	}

	return true;
}

// DeleteMapEvent	<MapEventID> // 맵이벤트를 치터가 속한 인던(채널은 인던0)에서 삭제합니다.
DECLARE_CHEAT_COMMAND_PROC(DeleteMapEvent)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	UINT32 uiMapEventID = 0;
	UINT32 uiIndunID = 0;

	CPC* pTarget = GetPCMgr()->Find(uiInstanceID);
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	uiMapEventID = _ttoi((*pos).c_str());
	uiIndunID = pTarget->GetIndunID();

	if(!GetEventManager()->DeleteMapEvent(uiMapEventID, uiIndunID))
	{
		TCHAR* pszError = "DeleteMapEvent failed...";
		CPCMain::SendMsg(pTarget,SCOPE_SYSTEMMSG,pszError);
		return false;
	}

	return true;
}

DECLARE_CHEAT_COMMAND_PROC(AddItemExp)
{
	UNREFERENCED_PARAMETER(uiInstanceID);
	UNREFERENCED_PARAMETER(iPermission);

	string sCharName;
	int iExp = 0;

	vector<string>::const_iterator pos = vParams.begin();
	if(pos == vParams.end()) return false;
	sCharName = (*pos);
	if(++pos == vParams.end()) return false;
	iExp = _ttoi((*pos).c_str());

	CPC* pTarget = NULL;
	if(sCharName.compare("@") == 0)					// Target is ME!!!
	{
		pTarget = GetPCMgr()->Find(uiInstanceID);
	}
	else
	{
		pTarget = GetPCMgr()->Find((TCHAR*)sCharName.c_str());
	}
	CLTAutoPtr<CPC> apTarget(pTarget);
	if(!pTarget) return false;

	// 2006.02.21 dhpark 경험치 패널티가 필요해서 죽은상태검사를 로직에서 하기로 경정되어서 추가합니다.
	if(!pTarget->IsDead()) AddItemExp(pTarget, iExp);

	return true;
}
