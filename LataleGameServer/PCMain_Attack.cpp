#include "StdAfx.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"

#include "BattleSystem.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

//--------------------------------------------------------------------------------------------------
//	물리 공격 이뮨 체크	
//	
//	1) 물리 공격 이뮨 값	: 피격자 PHY_IMMUNE (0~255)
//	2) 물리 공격 이뮨 조건	: 0 < 물리 공격 이뮨 값
// 	3) 이뮨 값이 성공일 경우, 대미지 관련 체크를 하지 않음

bool CPCMain::IsImmuneInPhysicalAttack(CCharacter *pDefenser)
{
	return ((pDefenser->GetCurrentValue(ABILITY_PHY_IMMUNE)>0)?true:false);
}


//--------------------------------------------------------------------------------------------------
// 공격 미스 관련 : 제한 관련 설정이 되어 있을 경우, 조건 패스(무조건 공격 성공으로 처리 앞단에서 처리해서 여기로 들어올수 없음)"
//
// 1) 공격 성공 값 :	80 - ((공격자 레벨 + 피격자 레벨) * 3 - (공격자 CURR_PHY_HIT_RATE + 피격자 CURR_PHY_DODGE_RATE) (5~95)
// 2) 공격 성공 확률 조건 :	0 ~ 99 랜덤 값 < 공격 성공 값				
// 3) 해당 값이 미스 판정이 나올 경우, 대미지 관련 처리를 하지 않음.
// 

bool CPCMain::IsMissInPhysicalAttack(CCharacter* pAttacker, CCharacter* pDefenser)
{
	int iAttackerLv = pAttacker->GetLevel() + pAttacker->GetCurrentValue(ABILITY_LV_FACTOR);
	int iDefenserLv = pDefenser->GetLevel() + pDefenser->GetCurrentValue(ABILITY_LV_FACTOR);

	return true;
}


//--------------------------------------------------------------------------------------------------
// 크리티컬 관련
// 크리티컬 확률 기본 값 :	(2 * 공격자 CURR_LUK / ( 2 * 공격자 CURR_LUK + 23 * 피격자 CURR_LUK ) * 100) 	1	15	2
// 크리티컬 확률 공식 값 :	크리티컬 확률 기본 값 * (1 + RATIO_CRITICAL_PROBABILITY * 0.01) + ADD_CRITICAL_PROBABILITY	1	제한 없음	
// 크리티컬 성공 확률 조건 : 0 ~ 99 랜덤 값 < 크리티컬 확률 공식 값			

bool CPCMain::IsCritical(CCharacter* pAttacker, CCharacter* pDefenser)
{

	return false;
}


// 크리티컬 대미지[%]	: 공격자 CURR_CRITICAL_DAMAGE			
//
//기본적인 것은 기존의 확률과 동일하게 설정했음.
//크리티컬이 성공일 경우, 크리티컬 대미지 값을 CURR_CRITICAL_DAMAGE 값으로 설정.
//크리티컬 실패이거나 조건 설정 값이 체크되어 있을 경우, 크리티컬 대미지 값을 0으로 설정.
// 4) 공격자 크리데미지배율: 무조건 250 리턴
int CPCMain::GetDmgPlusPerByCritical(CCharacter *pAttacker, CCharacter *pDefenser)
{
	int iDmgPlusPer = 0;
	if(IsCritical(pAttacker, pDefenser))
	{
		iDmgPlusPer = pAttacker->GetCurrentValue(ABILITY_CRI_DMG);
		//iCriticalDmgRatio = 250;
	}

	if(iDmgPlusPer < 0) iDmgPlusPer = 0;
	return iDmgPlusPer;
}

//--------------------------------------------------------------------------------------------------
// 백 어택 관련
//
// 백 어택 조건	"피격자 페이스가 왼쪽일 때: 공격자 Pos X 값 - 피격자 Pos X 값 >= 0
// 피격자 페이스가 오른쪽일 때: 공격자 Pos X 값 - 피격자 Pos X 값 < 0"			3
// 백 어택 대미지	공격자 CURR_BACK_DAMAGE			

bool CPCMain::IsBackAttack(CCharacter* pAttacker, CCharacter* pDefenser)
{
	if((pAttacker->GetPosX() - pDefenser->GetPosX() >= 0) && pDefenser->GetFacing() == FACING_LEFT) return true; // 공격자가 오른쪽
	if((pAttacker->GetPosX() - pDefenser->GetPosX() < 0) && pDefenser->GetFacing() == FACING_RIGHT) return true; // 공격자가 왼쪽
	return false;
}

int CPCMain::GetDmgPlusPerByBackAttack(CCharacter *pAttacker, CCharacter* /*pDefenser*/)
{
	return pAttacker->GetCurrentValue(ABILITY_PHY_BACK_DAM);
}
//--------------------------------------------------------------------------------------------------
//물리 대미지 관련	: 공식이 변경되었으며, 최소, 최대 무기공격력 스탯 변경 및 보정하는 스탯이 추가되었음.

//추가 대미지[+]	공격자 CURR_ATK * (1 + 공격자 CURR_ATK_ADD_FACTOR * 0.01 ) + 보너스 대미지(+)	제한 없음			
int CPCMain::GetAPPlusVal(CCharacter* pAttacker, CCharacter* /*pDefenser*/, CEffectInfo* pInfo, short iAttackerEffectLv)
{
	int iAPAdd		= pInfo->m_iEffectParam[2] + pInfo->m_iEffectParam[3] * iAttackerEffectLv ;
	return pAttacker->GetCurrentValue(ABILITY_ATK) * (pAttacker->GetCurrentValue(ABILITY_ATK_ADD_FACTOR) * 0.01 ) + iAPAdd ;
}

//추가 대미지[%]	공격자 CURR_ATK / (공격자 CURR_ATK + 공격자 CURR_ATK_RATIO_FACTOR * (10 + 피격자 레벨) / (10 + 공격자 레벨)) + 보너스 대미지(%)
float CPCMain::GetAPPlusRate(CCharacter* pAttacker, CCharacter* pDefenser, CEffectInfo* pInfo, short iAttackerEffectLv)
{
	int iAttackerLv = pAttacker->GetLevel() + pAttacker->GetCurrentValue(ABILITY_LV_FACTOR);
	int iDefenserLv = pDefenser->GetLevel() + pDefenser->GetCurrentValue(ABILITY_LV_FACTOR);
	int iAPPer	= pInfo->m_iEffectParam[0] + pInfo->m_iEffectParam[1] * iAttackerEffectLv ;

	return (1.0 +(pAttacker->GetCurrentValue(ABILITY_ATK) /(pAttacker->GetCurrentValue(ABILITY_ATK)+pAttacker->GetCurrentValue(ABILITY_ATK_RATIO_FACTOR) * (float)(iDefenserLv + 10)/(iAttackerLv + 10))*1.0))  *(1 + iAPPer*0.01) ;
}

//공격 대미지 값	"_StatusEffectType 값이 10001 일 경우(일반 공격):
//공격자 CURR_NORMAL * 추가 대미지(%) + 추가 대미지(+) ~ 
//공격자 CURR_HEAVY * 추가 대미지(%) + 추가 대미지(+) 중 랜덤 값
//_StatusEffectType 값이 10002 일 경우(점프 공격):
//공격자 CURR_JUMP_ATK * 추가 대미지(%) + 추가 대미지(+)"	제한 없음			
int CPCMain::GetAP(CCharacter* pAttacker, CCharacter* pDefenser, CEffectInfo* pInfo, short iAttackerEffectLv)
{
	
	int iAPPlusVal = GetAPPlusVal(pAttacker, pDefenser, pInfo, iAttackerEffectLv);
	float iAPPlusRate = GetAPPlusRate(pAttacker, pDefenser, pInfo, iAttackerEffectLv);

	int iDmg = 0;

	if(pInfo->m_EffectSubType == 10001 )
	{
		int iDmgRangeMin = pAttacker->GetCurrentValue(ABILITY_NORMAL_AP) * iAPPlusRate + iAPPlusVal;
		int iDmgRangeMax = pAttacker->GetCurrentValue(ABILITY_HEAVY_AP) * iAPPlusRate + iAPPlusVal;

		if(iDmgRangeMin > iDmgRangeMax) iDmgRangeMin = iDmgRangeMax;
		iDmg = GetRandom(iDmgRangeMax - iDmgRangeMin) + iDmgRangeMin;
	}
	else // 점프 공격
	{
		iDmg = pAttacker->GetCurrentValue(ABILITY_JUMP_AP) * iAPPlusRate + iAPPlusVal;
	}
	return iDmg ;
}


// 대미지 감소율:	피격자 CURR_AMOR / (피격자 CURR_AMOR + 30 + 공격자 레벨 * 30) * (1 - 공격자 CURR_DEF_PENETRATION) * 0.01	제한 없음			
//
float CPCMain::GetDmgReduce(CCharacter* pAttacker, CCharacter* pDefenser, CEffectInfo* pInfo, short iAttackerEffectLv)
{
	int iAttackerLv = pAttacker->GetLevel() + pAttacker->GetCurrentValue(ABILITY_LV_FACTOR);

	int iPenetrationPlusPer = pInfo->m_iEffectParam[4] + pInfo->m_iEffectParam[5] * iAttackerEffectLv ;
	int iPenetrationPlusVal = pInfo->m_iEffectParam[6] + pInfo->m_iEffectParam[7] * iAttackerEffectLv ;
	
	int iPenetration = pAttacker->GetCurrentValue(ABILITY_PENETRATION) * ( 1.0 + iPenetrationPlusPer * 0.01) + iPenetrationPlusVal ;
	if(iPenetration < 0) iPenetration = 0;
	if(iPenetration > 100 ) iPenetration = 100;
	float fDmgReduceRate = (float)pDefenser->GetCurrentValue(ABILITY_AMOR)/(float)(pDefenser->GetCurrentValue(ABILITY_AMOR) + 200.0 + iAttackerLv* 30.0) * (1-iPenetration*0.01);
	return 1.0 - fDmgReduceRate;
}

//
//--------------------------------------------------------------------------------------------------
//가드 감소율 : "변경된 사항은 없음 조건 설정 값이 체크되어 있을 경우, 가드 감소율 값을 0으로 설정"
//피격자 CURR_GUARD(0~90)
// CPCMain::GetGuard() 이용


//
//--------------------------------------------------------------------------------------------------
//속성 추가 대미지 관련 : 물리 공격 시 추가되는 속성 값을 넣기 위해 추가
//각 속성 추가 대미지:	각 속성 대미지(FIRE_DAM, WATER_DAM, EARTH_DAM, WIND_DAM)	(0~	제한 없음	)
//속성 저항력 :CURR_RES_각 속성 / (CURR_RES_각 속성 + 20 + 공격자 레벨 * 20)			
//"속성 추가 대미지 값:
//각 속성 대미지 * 각 속성 저항력 * (CURR_ELE_MIN_DAM + CURR_각속성_MIN_DAM) * 0.01 ~
//각 속성 대미지 * 각 속성 저항력 * (CURR_ELE_MAX_DAM + CURR_각속성_MAX_DAM) * 0.01 ~ 중 랜덤 값"
int CPCMain::GetFireDmgInPhysicalAttack(CCharacter* pAttacker, CCharacter* pDefenser)
{
	int iAttackerLv = pAttacker->GetLevel() + pAttacker->GetCurrentValue(ABILITY_LV_FACTOR);
	float fDamReduceByFireRes = 1.0 - pDefenser->GetCurrentValue(ABILITY_FIRE_RES)/((pDefenser->GetCurrentValue(ABILITY_FIRE_RES) + 200 + iAttackerLv + 20 )*1.0);
	int iFireMinDmg  = pAttacker->GetCurrentValue(ABILITY_FIRE_DAM) * fDamReduceByFireRes * (pAttacker->GetCurrentValue(ABILITY_FIRE_MIN_DAM) + pAttacker->GetCurrentValue(ABILITY_MIN_DMG_MP))*0.01 ;
	int iFireMaxDmg  = pAttacker->GetCurrentValue(ABILITY_FIRE_DAM) * fDamReduceByFireRes * (pAttacker->GetCurrentValue(ABILITY_FIRE_MAX_DAM) + pAttacker->GetCurrentValue(ABILITY_MAX_DMG_MP))*0.01;
	if(iFireMinDmg > iFireMaxDmg) iFireMinDmg = iFireMaxDmg;
	int iFireDmg = GetRandom(iFireMaxDmg - iFireMinDmg)+iFireMinDmg;
	return iFireDmg; 
}

int CPCMain::GetWindDmgInPhysicalAttack(CCharacter* pAttacker, CCharacter* pDefenser)
{
	int iAttackerLv = pAttacker->GetLevel() + pAttacker->GetCurrentValue(ABILITY_LV_FACTOR);
	float fDamReduceByWindRes = 1.0 - pDefenser->GetCurrentValue(ABILITY_WIND_RES)/((pDefenser->GetCurrentValue(ABILITY_WIND_RES) + 200 + iAttackerLv + 20)*1.0);
	int iWindMinDmg  = pAttacker->GetCurrentValue(ABILITY_WIND_DAM) * fDamReduceByWindRes * (pAttacker->GetCurrentValue(ABILITY_WIND_MIN_DAM) + pAttacker->GetCurrentValue(ABILITY_MIN_DMG_MP))*0.01;
	int iWindMaxDmg  = pAttacker->GetCurrentValue(ABILITY_WIND_DAM) * fDamReduceByWindRes * (pAttacker->GetCurrentValue(ABILITY_WIND_MAX_DAM) + pAttacker->GetCurrentValue(ABILITY_MAX_DMG_MP))*0.01;
	if(iWindMinDmg > iWindMaxDmg) iWindMinDmg = iWindMaxDmg;
	int iWindDmg = GetRandom(iWindMaxDmg - iWindMinDmg)+iWindMinDmg;
	return iWindDmg ; 
}

int CPCMain::GetEarthDmgInPhysicalAttack(CCharacter* pAttacker, CCharacter* pDefenser)
{
	int iAttackerLv = pAttacker->GetLevel() + pAttacker->GetCurrentValue(ABILITY_LV_FACTOR);
	float fDamReduceByEarthRes = 1.0 - pDefenser->GetCurrentValue(ABILITY_EARTH_RES)/((pDefenser->GetCurrentValue(ABILITY_EARTH_RES) + 200 + iAttackerLv + 20)*1.0);
	int iEarthMinDmg  = pAttacker->GetCurrentValue(ABILITY_EARTH_DAM) * fDamReduceByEarthRes * (pAttacker->GetCurrentValue(ABILITY_EARTH_MIN_DAM) + pAttacker->GetCurrentValue(ABILITY_MIN_DMG_MP)) * 0.01;
	int iEarthMaxDmg  = pAttacker->GetCurrentValue(ABILITY_EARTH_DAM) * fDamReduceByEarthRes * (pAttacker->GetCurrentValue(ABILITY_EARTH_MAX_DAM) + pAttacker->GetCurrentValue(ABILITY_MAX_DMG_MP)) * 0.01;
	if(iEarthMinDmg > iEarthMaxDmg) iEarthMinDmg = iEarthMaxDmg;
	int iEarthDmg = GetRandom(iEarthMaxDmg - iEarthMinDmg)+iEarthMinDmg;
	return iEarthDmg ;
}

int CPCMain::GetWaterDmgInPhysicalAttack(CCharacter* pAttacker, CCharacter* pDefenser)
{
	int iAttackerLv = pAttacker->GetLevel() + pAttacker->GetCurrentValue(ABILITY_LV_FACTOR);
	float fDamReduceByWarterRes = 1.0 - pDefenser->GetCurrentValue(ABILITY_WATER_RES)/((pDefenser->GetCurrentValue(ABILITY_WATER_RES) + 200 + iAttackerLv + 20)*1.0);
	int iWaterMinDmg  = pAttacker->GetCurrentValue(ABILITY_WATER_DAM) * fDamReduceByWarterRes * (pAttacker->GetCurrentValue(ABILITY_FIRE_MIN_DAM) + pAttacker->GetCurrentValue(ABILITY_MIN_DMG_MP)) * 0.01;
	int iWaterMaxDmg  = pAttacker->GetCurrentValue(ABILITY_WATER_DAM) * fDamReduceByWarterRes * (pAttacker->GetCurrentValue(ABILITY_FIRE_MAX_DAM) + pAttacker->GetCurrentValue(ABILITY_MAX_DMG_MP)) * 0.01;
	if(iWaterMinDmg > iWaterMaxDmg) iWaterMinDmg = iWaterMaxDmg;
	int iWaterDmg = GetRandom(iWaterMaxDmg - iWaterMinDmg)+iWaterMinDmg;
	return iWaterDmg;
}
int CPCMain::GetElementDmgInPhysicalAttack(CCharacter* pAttacker, CCharacter* pDefenser, int& iMode)
{
	int iFireDmg,iWindDmg, iEarthDmg, iWaterDmg = 0;
	bool bEleImmune = true;

	iFireDmg = iWindDmg = iEarthDmg = iWaterDmg = 0;

	if(!pDefenser->GetCurrentValue(ABILITY_FIRE_IMMUNE)) 
	{
		bEleImmune = false;
		iFireDmg = GetFireDmgInPhysicalAttack(pAttacker, pDefenser);
	}
	if(!pDefenser->GetCurrentValue(ABILITY_WIND_IMMUNE)) 
	{
		iWindDmg = GetWindDmgInPhysicalAttack(pAttacker, pDefenser);
		bEleImmune = false;
	}
	if(!pDefenser->GetCurrentValue(ABILITY_EARTH_IMMUNE)) 
	{
		bEleImmune = false;
		iEarthDmg = GetEarthDmgInPhysicalAttack(pAttacker, pDefenser);
	}
	if(!pDefenser->GetCurrentValue(ABILITY_WATER_IMMUNE)) 
	{
		bEleImmune = false;
		iWaterDmg = GetWaterDmgInPhysicalAttack(pAttacker, pDefenser);
	}
	if(iMode == 3 && !bEleImmune) iMode = 0;
	return iFireDmg + iWindDmg + iEarthDmg + iWaterDmg;
}

//
//--------------------------------------------------------------------------------------------------
// 물리 대미지 공식
//
//"물리 대미지 값:
//(공격 대미지 값 * 대미지 감소율  + CURR_DAMAGE_ABSOLUTE - CURR_REDUCE_DAMAGE_ABSOLUTE) * (1 + 크리티컬 대미지 + 백 어택 대미지) * 0.01 * CURR_ATK_MIN_DAM * 0.01 ~
//(공격 대미지 값 * 대미지 감소율 + CURR_DAMAGE_ABSOLUTE - CURR_REDUCE_DAMAGE_ABSOLUTE) * (1 + 크리티컬 대미지 + 백 어택 대미지) * 0.01 * CURR_ATK_MAX_DAM * 0.01 중 랜덤 값"
int CPCMain::GetDmgInPhysicalAttack(CCharacter* pAttacker, CCharacter* pDefenser, CEffectInfo* pInfo, short iEffectLv, int& iMode )
{

	iMode = 0; // 이뮨 아님.

	int iAP = GetAP(pAttacker, pDefenser, pInfo,iEffectLv);
	float iDmgReduceRate = GetDmgReduce(pAttacker, pDefenser, pInfo, iEffectLv);
	int iAbsIncDmg = pAttacker->GetCurrentValue(ABILITY_ABSOLUT_DMG_INC);
	int iAbsDecDmg = pDefenser->GetCurrentValue(ABILITY_ABSOLUT_DMG_DEC);

	//if(iAbsDecDmg > 100) iAbsDecDmg = 100;
	//if(iAbsDecDmg < 0) iAbsDecDmg = 0;

	//if(iAbsIncDmg > 100) iAbsIncDmg = 100;
	//if(iAbsIncDmg < 0) iAbsIncDmg = 0;


	int iCriDmgPlusRate = 0;

	if(pInfo->m_iEffectParam[8] != 2) 
		iCriDmgPlusRate = GetDmgPlusPerByCritical(pAttacker,pDefenser);
	if(iCriDmgPlusRate > 0) iMode = 1; 

	int iBackDmgPlusRate = 0;
	if(pInfo->m_iEffectParam[8] != 3 && IsBackAttack(pAttacker, pDefenser)) 
		iBackDmgPlusRate = GetDmgPlusPerByBackAttack(pAttacker,pDefenser);
		
	float fDmgPlusRate = (1.0 + (iCriDmgPlusRate + iBackDmgPlusRate)*0.01);

	int iDmgRangeMin =  (iAP * iDmgReduceRate + iAbsIncDmg - iAbsDecDmg) * fDmgPlusRate * pAttacker->GetCurrentValue(ABILITY_MIN_DMG_AP)*0.01;
	int iDmgRangeMax =  (iAP * iDmgReduceRate + iAbsIncDmg - iAbsDecDmg) * fDmgPlusRate * pAttacker->GetCurrentValue(ABILITY_MAX_DMG_AP)*0.01;
	
	if(iDmgRangeMin < MIN_DAMAGE) iDmgRangeMin = MIN_DAMAGE;
	if(iDmgRangeMax < MAX_DAMAGE) iDmgRangeMax = MAX_DAMAGE;

	if(iDmgRangeMin > iDmgRangeMax) iDmgRangeMin = iDmgRangeMax;
	int iDmgValue = GetRandom(iDmgRangeMax - iDmgRangeMin)+iDmgRangeMin;
	return iDmgValue;
}

//
//
//--------------------------------------------------------------------------------------------------
// 최종 물리뎀공식
//(물리 대미지 값 + 속성 추가 대미지 값) * (1 - CURR_GUARD) * 0.01 * 타겟 수 대미지 감소율
// 
int CPCMain::GetPhysicalAttackDamage(CCharacter* pAttacker, CCharacter* pDefenser, CEffectInfo* pInfo, short iEffectLv, int iTargetCount, int& iMode)
{
	int iDamage			= 0;	// 총 데미지 
	int iPhysicalDmg	= 0;	// 물리데미지
	int iElementDmg		= 0;	// 추가속성데미지

	// 1) Miss Check
	if(pInfo->m_iEffectParam[8] != 1 && IsMissInPhysicalAttack(pAttacker, pDefenser))
	{
		iMode = 2;
		return iDamage ;
	}

	// 2) Physical Damage Immune
	 iMode = 3;
	if( !IsImmuneInPhysicalAttack(pDefenser))
		iPhysicalDmg = GetDmgInPhysicalAttack(pAttacker, pDefenser, pInfo, iEffectLv, iMode);

	// 3) Magical Damage Immune 
	iElementDmg = GetElementDmgInPhysicalAttack(pAttacker, pDefenser,iMode);

	iDamage = (iPhysicalDmg + iElementDmg) * (1.0- GetGuard(pDefenser)*0.01);

	return iDamage;
}


//
//--------------------------------------------------------------------------------------------------

