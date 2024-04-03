#include "StdAfx.h"
#include "BaseAbility.h"
#include "../LataleGameLogic/GlobalSys.h"
#include ".\Character.h"




inline 
void CCharacter::GetCharBaseInfo(CREATURE_INFO &tBaseInfo)
{

	tBaseInfo.uiGlobalID		= GetGUID();
	tBaseInfo.uiLevel			= GetLevel();
	tBaseInfo.uiMHP[VALUE_BASE] = GetBasicValue(ABILITY_MHP);
	tBaseInfo.uiMSP[VALUE_BASE] = GetBasicValue(ABILITY_MSP);
	tBaseInfo.uiMHP[VALUE_CURR] = GetCurrentValue(ABILITY_MHP);
	tBaseInfo.uiMSP[VALUE_CURR] = GetCurrentValue(ABILITY_MSP);

	tBaseInfo.uiHP = GetHP();
	tBaseInfo.uiSP = GetSP();

	tBaseInfo.uiRHP = GetCurrentValue(ABILITY_RHP);
	tBaseInfo.uiRSP = GetCurrentValue(ABILITY_RSP);

	strncpy(tBaseInfo.szName,GetName(),LEN_NAME);
}



inline
bool CCharacter::CheckDead()
{
	return IsDead();
}


// 스킬/모션등의 CONSUME_STAT 배열에 의하여 스탯을 적용해야 할 경우 이용.
inline
int CCharacter::ConsumeStat(int iNumOfConsumeStat,CONSUME_STAT ConsumeStatInfo[], int iLv)
{

	STATUS_CMD tStatusCommand[MAX_LT_COMMAND_CNT] = {0,};

	int iNumOfMax = 0;
	for(int i=0; i< iNumOfConsumeStat; ++i)
	{
		tStatusCommand[iNumOfMax].CommandID = ConsumeStatInfo[i].iStat;
		tStatusCommand[iNumOfMax].Param.iValue[0] =	-( ConsumeStatInfo[i].iValue + ConsumeStatInfo[i].iValueSlv * iLv);
		++iNumOfMax;		
	}

	EffectStatus(tStatusCommand, iNumOfMax);
	return iNumOfMax;
}

// 제약 사항 체크.
// USE_REQ : Require 정보 배열
// iLv : Require정보에서 요구값에 대한 보정치 
// iNumOfMax : 최대 8개를 넘어서는 안된다.
inline
bool CCharacter::CheckRequireStat(USE_REQ UseRequireStatInfo[], int iNumOfUseReq, int iLv )
{

	REQUIRE_CMD reqCmd[MAX_LT_COMMAND_CNT] = {0,};

	int iTotalReq = 0;
	for(int i=0; i<iNumOfUseReq; ++i)
	{
		if(UseRequireStatInfo[i].Type > 0 )
		{
			reqCmd[iTotalReq].CommandID = MakeCheckCmdID(UseRequireStatInfo[i].Type, UseRequireStatInfo[i].SubType);
			reqCmd[iTotalReq].Param.iValue[0] = UseRequireStatInfo[i].iValue  +  UseRequireStatInfo[i].iValueSlv * iLv;
			reqCmd[iTotalReq].Param.iValue[1] = UseRequireStatInfo[i].iValue2 +  UseRequireStatInfo[i].iValueSlv2 * iLv;

#ifdef _DEBUG
			DebugPrint("reqCmd[%d], [%d, %d, %d ] In CheckRequireStat\n", iTotalReq, reqCmd[iTotalReq].CommandID, reqCmd[iTotalReq].Param.iValue[0], reqCmd[iTotalReq].Param.iValue[1]);
#endif
			++iTotalReq;
		}
	}

	if(CheckRequire(reqCmd, iTotalReq) < LT_COMMAND_NO_ERR)
	{
		/** Logging */
		return false;
	}

	return true;
}

// Check Command 실행부.
inline
int CCharacter::CheckRequire(REQUIRE_CMD RequireCmd[], int iNumOfCheckCmd)
{

	if(!RequireCmd) return false;
	if(iNumOfCheckCmd > MAX_LT_COMMAND_CNT) 
	{
		/** Logging 요구됨. */
		return false;
	}

	int iResult = LT_COMMAND_NO_ERR;

	for(int i=0; i< iNumOfCheckCmd; ++i)
	{

		iResult = GetCommandManager()->ExecuteCommandProc(this, RequireCmd[i].CommandID,RequireCmd[i].Param);
		if(iResult < LT_COMMAND_NO_ERR)
		{
			break;
		}

	}
	return iResult;
}


// Status Command 실행 루틴.

//////////////////////////////////////////////////////////////////////////
//
// 능력치 변경 인터페이스.
// 1. 하나만 처리시( 가장 하부 : Private)
//		::EffectStatus(STATUS_CMD &tStatus, bool bOn)
//
// 2. 복수개의 배열 형태일 경우 ( 외부에 공개 ).
//		::EffectStatus(STATUS_LIST *pStatusList, bool bOn)
//

// STATUS_CMD 를 한개만 실행할 경우.
inline
bool CCharacter::EffectStatus(const STATUS_CMD &tStatus)
{
	if(GetCommandManager()->ExecuteCommandProc(this,tStatus.CommandID, tStatus.Param) == LT_COMMAND_NO_ERR)
		return true;
	return false;
}

inline
bool CCharacter::EffectStatus(const STATUS_CMD tStatus[], int iNumOfMaxStatusCmd)
{
	for(int i = 0; i<iNumOfMaxStatusCmd; ++i)
	{
		if(!EffectStatus(tStatus[i]))
			return false;
	}
	return true;
}

inline
void  CCharacter::InitHitCount()
{
	UINT iCurrTime = GetTickCount();
	if((m_LastHitTime + 1500 < iCurrTime) && IsSetCounter(MASK(ATTACK_HIT) )) // 1.5초동안 세팅이 없을경우초기화
	{
		InitCounter(MASK(ATTACK_HIT));
	}
}

inline
int  CCharacter::SetHitCount()
{
	if(GetCounter(ATTACK_HIT) < GET_GLOBAL_VALUE(LOGIC_VALUE_MAX_HITCOUNT) )
	{
		SetCounter(MASK(ATTACK_HIT));
		//InitCounter(ATTACK_HIT);
	}

	m_LastHitTime = GetTickCount();

	return GetCounter(ATTACK_HIT);
}

//////////////////////////////////////////////////////////////////////////
// Effect Handler
inline
CEffectHandler&	CCharacter::GetEffectHandler()
{
	return m_EffectHandler;
}

inline
CEnemyHandler*	CCharacter::GetEnemyHandler()
{
	return &m_objEnemyHandler;
}


//////////////////////////////////////////////////////////////////////////

inline
CCastingHandler*	CCharacter::GetCastingHandler()
{
	return &m_CastingHandler;
}


