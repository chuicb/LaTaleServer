#include "StdAfx.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"

#include "BattleSystem.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

//--------------------------------------------------------------------------------------------------
//	마법 공격 이뮨 체크	
//	
//	1) 마법 공격 이뮨 값	: 피격자 PHY_IMMUNE (0~255)
//	2) 마법 공격 이뮨 조건	: 0 < 마법 공격 이뮨 값
// 	3) 이뮨 값이 성공일 경우, 대미지 관련 체크를 하지 않음

bool CPCMain::IsImmuneInMagicalAttack(CCharacter *pDefenser, CEffectInfo* pInfo)
{
	int iImmuneValue = 0;
	switch(pInfo->m_EffectSubType)
	{
	case 20001: iImmuneValue = pDefenser->GetCurrentValue(ABILITY_FIRE_IMMUNE); break;// 불속성 공격
	case 20002: iImmuneValue = pDefenser->GetCurrentValue(ABILITY_WATER_IMMUNE); break;//
	case 20003: iImmuneValue = pDefenser->GetCurrentValue(ABILITY_WIND_IMMUNE); break;
	case 20004: iImmuneValue = pDefenser->GetCurrentValue(ABILITY_EARTH_IMMUNE); break;
	}
	return ((pDefenser->GetCurrentValue(ABILITY_ELE_IMMUNE) + iImmuneValue >0)?true:false);
}

bool CPCMain::IsChangeAspect(CCharacter* pPC)
{
	return ((pPC->GetCurrentValue(ABILITY_CHANGE_ASPECT) > 0) ? true:false);
}

bool CPCMain::IsRidePet(CCharacter* pPC)
{
	return ((pPC->GetCurrentValue(ABILITY_RIDE_PET) > 0) ? true:false);
}

//--------------------------------------------------------------------------------------------------
// 공격 미스 관련 : 제한 관련 설정이 되어 있을 경우, 조건 패스(무조건 공격 성공으로 처리 앞단에서 처리해서 여기로 들어올수 없음)"
//
// 1) 공격 성공 값 :	80 - ((공격자 레벨 + 피격자 레벨) * 3 - (공격자 CURR_PHY_HIT_RATE + 피격자 CURR_PHY_DODGE_RATE) (5~95)
// 2) 공격 성공 확률 조건 :	0 ~ 99 랜덤 값 < 공격 성공 값				
// 3) 해당 값이 미스 판정이 나올 경우, 대미지 관련 처리를 하지 않음.
// 

bool CPCMain::IsMissInMagicalAttack(CCharacter* pAttacker, CCharacter* pDefenser)
{
	int iAttackerLv = pAttacker->GetLevel() + pAttacker->GetCurrentValue(ABILITY_LV_FACTOR);
	int iDefenserLv = pDefenser->GetLevel() + pDefenser->GetCurrentValue(ABILITY_LV_FACTOR);

	int iSuccessRangeValue = 80 + ( (iAttackerLv - iDefenserLv)*3 + pAttacker->GetCurrentValue(ABILITY_ELE_HIT_RATE) - pDefenser->GetCurrentValue(ABILITY_ELE_DODGE_RATE)) ;
	if( iSuccessRangeValue < 5) iSuccessRangeValue = 5;
	if( iSuccessRangeValue > 95) iSuccessRangeValue = 95;
	int iSuccessValue = GetRandom(100);
	if (iSuccessValue < iSuccessRangeValue) return false;
	return true;
}



//--------------------------------------------------------------------------------------------------
//마법 대미지 관련	: 공식이 변경되었으며, 최소, 최대 무기공격력 스탯 변경 및 보정하는 스탯이 추가되었음.

//추가 대미지[+]	공격자 CURR_ATK * (1 + 공격자 CURR_ATK_ADD_FACTOR * 0.01 ) + 보너스 대미지(+)	제한 없음			
int CPCMain::GetMPPlusVal(CCharacter* pAttacker, CCharacter* /*pDefenser*/, CEffectInfo* pInfo, short iAttackerEffectLv)
{
	int iMPAdd		= pInfo->m_iEffectParam[2] + pInfo->m_iEffectParam[3] * iAttackerEffectLv ;
	return pAttacker->GetCurrentValue(ABILITY_ELE) * (pAttacker->GetCurrentValue(ABILITY_ELE_ADD_FACTOR) * 0.01 ) + iMPAdd ;
}

//추가 대미지[%]	공격자 CURR_ATK / (공격자 CURR_ATK + 공격자 CURR_ATK_RATIO_FACTOR * (10 + 피격자 레벨) / (10 + 공격자 레벨)) + 보너스 대미지(%)
float CPCMain::GetMPPlusRate(CCharacter* pAttacker, CCharacter* pDefenser, CEffectInfo* pInfo, short iAttackerEffectLv)
{
	int iAttackerLv = pAttacker->GetLevel() + pAttacker->GetCurrentValue(ABILITY_LV_FACTOR);
	int iDefenserLv = pDefenser->GetLevel() + pDefenser->GetCurrentValue(ABILITY_LV_FACTOR);

	int iMPPer	= pInfo->m_iEffectParam[0] + pInfo->m_iEffectParam[1] * iAttackerEffectLv ;
	return  (1.0 + (pAttacker->GetCurrentValue(ABILITY_ELE) /(pAttacker->GetCurrentValue(ABILITY_ELE)+pAttacker->GetCurrentValue(ABILITY_ELE_RATIO_FACTOR) * (float)(10 + iDefenserLv)/(iAttackerLv + 10))*1.0)) * (1.0 + iMPPer*0.01) ;
}

//공격 대미지 값	"_StatusEffectType 값이 20001~20005 일 경우:
//공격자 CURR_각 속성 * 추가 대미지(%) + 추가 대미지(+)
int CPCMain::GetMP(CCharacter* pAttacker, CCharacter* pDefenser, CEffectInfo* pInfo, short iAttackerEffectLv)
{

	int iMPPlusVal = GetMPPlusVal(pAttacker, pDefenser, pInfo, iAttackerEffectLv);
	float iMPPlusRate = GetMPPlusRate(pAttacker, pDefenser, pInfo, iAttackerEffectLv);

	int iElementValue = 0;
	int iDmg = 0;

	switch(pInfo->m_EffectSubType)
	{
	case 20001: iElementValue = pAttacker->GetCurrentValue(ABILITY_FIRE); break;// 불속성 공격
	case 20002: iElementValue = pAttacker->GetCurrentValue(ABILITY_WATER); break;//
	case 20003: iElementValue = pAttacker->GetCurrentValue(ABILITY_WIND); break;
	case 20004: iElementValue = pAttacker->GetCurrentValue(ABILITY_EARTH); break;
	default: iElementValue = (pAttacker->GetCurrentValue(ABILITY_WATER)	+ pAttacker->GetCurrentValue(ABILITY_WIND)+ pAttacker->GetCurrentValue(ABILITY_EARTH)+ pAttacker->GetCurrentValue(ABILITY_FIRE) ) /4;
	}

	iDmg = iElementValue * iMPPlusRate + iMPPlusVal;
	return iDmg ;
}


// 대미지 감소율:	1 - CURR_RES_각 속성 / (CURR_RES_각 속성 + 200 + 공격자 레벨 * 20) * ( 1 - 마법 관통율 * 0.01 )

//
float CPCMain::GetMagicDmgReduce(CCharacter* pAttacker, CCharacter* pDefenser, CEffectInfo* pInfo, short iAttackerEffectLv)
{
	int iAttackerLv = pAttacker->GetLevel() + pAttacker->GetCurrentValue(ABILITY_LV_FACTOR);

	int iPenetrationPlusPer = pInfo->m_iEffectParam[4] + pInfo->m_iEffectParam[5] * iAttackerEffectLv ;
	int iPenetrationPlusVal = pInfo->m_iEffectParam[6] + pInfo->m_iEffectParam[7] * iAttackerEffectLv ;

	int iPenetration = pAttacker->GetCurrentValue(ABILITY_PENETRATION_MP) * ( 1.0 + iPenetrationPlusPer * 0.01) + iPenetrationPlusVal ;

	int iResistValue  = 0; // 각속성별 저항값
	
	switch(pInfo->m_EffectSubType)
	{
	case 20001: iResistValue = pDefenser->GetCurrentValue(ABILITY_FIRE_RES); break;// 불속성 공격
	case 20002: iResistValue = pDefenser->GetCurrentValue(ABILITY_WATER_RES); break;//
	case 20003: iResistValue = pDefenser->GetCurrentValue(ABILITY_WIND_RES); break;
	case 20004: iResistValue = pDefenser->GetCurrentValue(ABILITY_EARTH_RES); break;
	default: iResistValue = (pDefenser->GetCurrentValue(ABILITY_WATER_RES)	+ pDefenser->GetCurrentValue(ABILITY_WIND_RES)+ pDefenser->GetCurrentValue(ABILITY_EARTH_RES)+ pDefenser->GetCurrentValue(ABILITY_FIRE_RES) ) /4;
	}
 
	float fDmgReduceRate =  (float)iResistValue / (float)(iResistValue + 200 + iAttackerLv * 20) * (1-iPenetration*0.01);
	return 1.0 - fDmgReduceRate;
}


//
//--------------------------------------------------------------------------------------------------
// 마법 대미지 공식
//
//"마법 대미지 값:
//(공격 대미지 값 * 대미지 감소율  + CURR_DAMAGE_ABSOLUTE - CURR_REDUCE_DAMAGE_ABSOLUTE) * (1 + 크리티컬 대미지 + 백 어택 대미지) * 0.01 * CURR_ATK_MIN_DAM * 0.01 ~
//(공격 대미지 값 * 대미지 감소율 + CURR_DAMAGE_ABSOLUTE - CURR_REDUCE_DAMAGE_ABSOLUTE) * (1 + 크리티컬 대미지 + 백 어택 대미지) * 0.01 * CURR_ATK_MAX_DAM * 0.01 중 랜덤 값"
int CPCMain::GetDmgInMagicalAttack(CCharacter* pAttacker, CCharacter* pDefenser, CEffectInfo* pInfo, short iEffectLv, int& iMode )
{

	iMode = 0; // 이뮨 아님.

	int iMP = GetMP(pAttacker, pDefenser, pInfo,iEffectLv);
	float iDmgReduceRate = GetMagicDmgReduce(pAttacker, pDefenser, pInfo, iEffectLv);
	int iAbsIncDmg = pAttacker->GetCurrentValue(ABILITY_ABSOLUT_MP_DMG_INC);
	int iAbsDecDmg = pDefenser->GetCurrentValue(ABILITY_ABSOLUT_MP_DMG_DEC);


	int iCriDmgPlusRate = 0;


	// 크리
	if(pInfo->m_iEffectParam[8] != 2 )
	{
		int iSuccessBaseRangeValue = 2 * pAttacker->GetCurrentValue(ABILITY_LUK) * 100 / ( 2 * pAttacker->GetCurrentValue(ABILITY_LUK) + 23 * pDefenser->GetCurrentValue(ABILITY_LUK)); 
		if(iSuccessBaseRangeValue < 1 ) iSuccessBaseRangeValue = 1;
		if(iSuccessBaseRangeValue > 15) iSuccessBaseRangeValue = 15;
		int iSuccessRangeValue = iSuccessBaseRangeValue * (1.0 + pAttacker->GetPercentValue(ABILITY_ELE_CRI_RANGE)*0.01) + pAttacker->GetEffectValue(ABILITY_ELE_CRI_RANGE);
		int iSuccessValue = GetRandom(100);
		if (iSuccessValue < iSuccessRangeValue) iCriDmgPlusRate =  pAttacker->GetCurrentValue(ABILITY_ELE_CRI_DMG);
	}

	if(iCriDmgPlusRate > 0) iMode = 1; 

	// 백어택
	int iBackDmgPlusRate = 0;
	if(pInfo->m_iEffectParam[8] != 3 && IsBackAttack(pAttacker,pDefenser)) 
		iBackDmgPlusRate = pAttacker->GetCurrentValue(ABILITY_ELE_BACK_DAM);

	float fDmgPlusRate = (1.0 + (iCriDmgPlusRate + iBackDmgPlusRate)*0.01);

	// Min Max
	int iElementMinDam = 0;
	int iElementMaxDam = 0;

	switch(pInfo->m_EffectSubType)
	{
		case 20001: 
			iElementMinDam = pAttacker->GetCurrentValue(ABILITY_FIRE_MIN_DAM);	
			iElementMaxDam = pAttacker->GetCurrentValue(ABILITY_FIRE_MAX_DAM);	
			break;// 불속성 공격
		case 20002: 
			iElementMinDam = pAttacker->GetCurrentValue(ABILITY_WATER_MIN_DAM); 
			iElementMaxDam = pAttacker->GetCurrentValue(ABILITY_WATER_MAX_DAM); 
			break;//
		case 20003: 
			iElementMinDam = pAttacker->GetCurrentValue(ABILITY_WIND_MIN_DAM);	
			iElementMaxDam = pAttacker->GetCurrentValue(ABILITY_WIND_MAX_DAM);	
			break;
		case 20004: 
			iElementMinDam = pAttacker->GetCurrentValue(ABILITY_EARTH_MIN_DAM); 
			iElementMaxDam = pAttacker->GetCurrentValue(ABILITY_EARTH_MAX_DAM); 
			break;
	}


	int iDmgRangeMin =  (iMP * iDmgReduceRate + iAbsIncDmg - iAbsDecDmg) * fDmgPlusRate * (pAttacker->GetCurrentValue(ABILITY_MIN_DMG_MP) + iElementMinDam)*0.01;
	int iDmgRangeMax =  (iMP * iDmgReduceRate + iAbsIncDmg - iAbsDecDmg) * fDmgPlusRate * (pAttacker->GetCurrentValue(ABILITY_MAX_DMG_MP) + iElementMaxDam)*0.01;

	if(iDmgRangeMin < 1) iDmgRangeMin = 1;
	if(iDmgRangeMax < 3) iDmgRangeMax = 3;

	if(iDmgRangeMin > iDmgRangeMax) iDmgRangeMin = iDmgRangeMax;
	int iDmgValue = GetRandom(iDmgRangeMax - iDmgRangeMin)+iDmgRangeMin;
	return iDmgValue;
}

//
//
//--------------------------------------------------------------------------------------------------
// 최종 마법뎀공식
//(마법 대미지 값 + 속성 추가 대미지 값) * (1 - CURR_GUARD) * 0.01 * 타겟 수 대미지 감소율
// 
int CPCMain::GetMagicalAttackDamage(CCharacter* pAttacker, CCharacter* pDefenser, CEffectInfo* pInfo, short iEffectLv, int iTargetCount, int& iMode)
{
	int iDamage			= 0;	// 총 데미지 
	int iMagicalDmg	= 0;	// 마법데미지

	// 1) Miss Check
	if(pInfo->m_iEffectParam[8] != 1 && IsMissInMagicalAttack(pAttacker, pDefenser))
	{
		iMode = 2;
		return iDamage ;
	}

	// 2) Physical Damage Immune
	iMode = 3;
	if( !IsImmuneInMagicalAttack(pDefenser,pInfo))
		iMagicalDmg = GetDmgInMagicalAttack(pAttacker, pDefenser, pInfo, iEffectLv, iMode);

	float fDmgTargetRate = pInfo->m_fEffectValueFactor / iTargetCount ;
	if(fDmgTargetRate < 0.0) fDmgTargetRate = 0.0;
	if(fDmgTargetRate > 1.0) fDmgTargetRate = 1.0;

	iDamage = iMagicalDmg * (1.0- GetGuard(pDefenser)*0.01)*fDmgTargetRate;
	return iDamage;
}


//
//--------------------------------------------------------------------------------------------------

