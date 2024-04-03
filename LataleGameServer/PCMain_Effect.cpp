#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"
#include "PCMain.h"
#include "LataleGameServerDefines.h"

#include "../LataleGameLogic/Skill.h"
#include "../LataleGameLogic/Motion.h"
#include "../LataleGameLogic/PCSkill.h"
#include "../LataleGameLogic/SkillManager.h"
#include "../LataleGameLogic/MotionManager.h"
#include "../LataleGameLogic/TeamManager.h"

#include "BattleSystem.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern int g_iServerType;
extern	__int64	g_RunCounts;		// add by zjp 2008-08-25


//////////////////////////////////////////////////////////////////////////
// Effect에 의하여 능력치가 변경될때
// 클라이언트와의 동기화를 위하여 이용 되는 함수.

unsigned short CPCMain::MakeEffectPacket( CCharacter *pChar, CPacketComposer &packet)
{

	EFFECT_DATA EffectData = {0,};
	time_t CurrTime = time(NULL)*10;
	unsigned short iTotalResult = 0;
	unsigned short iPosCount = 0;
	CEffectHandler &rEffectHandler = pChar->GetEffectHandler();
	CHAR_EFFECT_LIST::iterator pos = rEffectHandler.m_EffectList.begin();
	CHAR_EFFECT_LIST::iterator end = rEffectHandler.m_EffectList.end();
	iTotalResult = rEffectHandler.m_EffectList.size();

	packet << iTotalResult;
	while(pos != end && iTotalResult > iPosCount )
	{
		EFFECT *pEffect= (*pos).second;
		// 데이타 만들기

		EffectData.iInstanceID = pEffect->iInstanceID;
		EffectData.iEffectID = pEffect->iEffectID;
		EffectData.iEffectLv	= pEffect->iEffectLv;
		EffectData.iRemainTime = pEffect->iLifeTime - (CurrTime - pEffect->iStartTime);
		EffectData.iCasterID	= pEffect->iCasterGUID;

		packet.PushBack( &EffectData, sizeof(EFFECT_DATA));
		iPosCount ++;
		++pos;
	}


	return iTotalResult;
}

void CPCMain::ClearAllEffect( CMonster* pMon)
{
	EFFECT RmEffectList[200] = {0,};
	int iTotalResult = 0;
	int i = 0;
	CEffectHandler &rEffectHandler = pMon->GetEffectHandler();
	CHAR_EFFECT_LIST::iterator pos = rEffectHandler.m_EffectList.begin();
	CHAR_EFFECT_LIST::iterator end = rEffectHandler.m_EffectList.end();
	iTotalResult = rEffectHandler.m_EffectList.size();
	while(pos != end)
	{
		EFFECT *pEffect= (*pos).second;
		RmEffectList[i] = *pEffect;
		SAFE_DELETE(pEffect);

		rEffectHandler.m_EffectList.erase(pos++);
		++i;
	}

	if(iTotalResult > 0)
	{
		RemoveEffectList((CCharacter*)pMon,iTotalResult, RmEffectList);
	}
}

void CPCMain::SendPacketForEffect(CCharacter *pChar)
{
	// add by zjp 2008-08-25
	//DebugPrint("(%I64u SendPacketForEffect\r\n", g_RunCounts);

	if(!pChar) return;

	// Make
	if(pChar->IsPC()) // PC 에게 Effect 가 걸린경우
	{
		// 나 자신에게 동기화 
		EFFECT_STATUS_INFO tEffectStat = {0,};
		((CPC*)pChar)->GetEffectStatusInfo(tEffectStat);

		CPacketComposer packet(CHAR_SC_EFFECT_STATUS_INFO);
		packet << pChar->GetGUID();
		packet.PushBack(&tEffectStat, sizeof(EFFECT_STATUS_INFO));
		SENDPACKET2(pChar, packet); // 로딩중에도 받을수 있도록 
		SendPacketToAroundRegions(pChar,packet,pChar->GetID());
//#ifdef _DEBUG
//		DebugPrint("SendPacketForEffect\n");
//#endif
	}
	else // 몹에게 Effect 가 걸린경우
	{
		MONSTER_INFO monsterInfo ={0,};
		if(((CMonster*)pChar)->GetMonsterInfo(&monsterInfo))
		{
			CPacketComposer packet(CHAR_SC_CHARINFO);
			packet << (RESULTCODE)0;
			packet << pChar->GetGUID();
			packet.PushBack(&monsterInfo,sizeof(MONSTER_INFO));
			SendPacketToAroundRegions(pChar,packet);;
		}

	}
	return ;
}

bool CPCMain::CheckEffectEnable(CCharacter *pChar, CEffectInfo *pEffect,int iEffectLv)
{
	UNREFERENCED_PARAMETER(iEffectLv);
	bool bEnable = true;

	// 장비의종류 체크
	if(pEffect->m_EnableItemKind.EquipType && pEffect->m_EnableItemKind.EquipKind)
	{
		bEnable = pChar->CheckItemKind((ITEM_KIND)pEffect->m_EnableItemKind.EquipKind, pEffect->m_EnableItemKind.EquipType);
	}

	// 액션 체크
	if(bEnable)
	{
		bEnable = pEffect->CheckRequireAction(pChar->GetCurAction());
	}
	
	return bEnable;
}


// 효과값의 반영
bool CPCMain::OnEffectForAttackType(CCharacter* pAttacker, CCharacter* pTarget, CEffectInfo *pInfo,  int iEffectLv, int iTargetCount)
{
	if(!pAttacker || !pTarget) return false;
	int iBeAttackedType = pTarget->GetCurBeAttackedIndex();
	bool bCritical = false;

	int iDemage = OnAttack(pAttacker,pTarget, pInfo, iEffectLv, iTargetCount, bCritical);
	OnAttacked(pAttacker,pTarget,pInfo, iDemage, iBeAttackedType, bCritical);

	// 발동효과
	int iTriggerCondition = 1;
	if(bCritical) iTriggerCondition = 2;
	else if(iDemage == 0) iTriggerCondition = 3;

	OnTriggerEffect(pAttacker, pTarget, pInfo, 1, iTriggerCondition);
	OnTriggerEffect(pTarget, pAttacker, pInfo, 2, iTriggerCondition);
	return true;
}

bool	CPCMain::OnEffectForStatusType	(/*CCharacter* pChar,*/CCharacter* pTarget, CEffectInfo *pInfo, int iEffectLv)
{

	LT_COMMAND tStatusCommand={0,};
	tStatusCommand.CommandID = pInfo->m_EffectSubType;
	tStatusCommand.Param.iValue[0] = pInfo->m_iEffectParam[0] + pInfo->m_iEffectParam[1] * iEffectLv ;
	return pTarget->EffectStatus(&tStatusCommand,1);
}

bool	CPCMain::OnEffectForEventType	(CCharacter* pChar,CCharacter* pTarget, CEffectInfo *pInfo, int iEffectLv)
{
	if(!pTarget) return false; 
	if(pInfo->m_EffectSubType == 1008/*COMMAND_KNOCKBACK*/)
	{
		if(!pChar) return false;
		int iBeAttackedType = pTarget->GetCurBeAttackedIndex();
		int iKnockBackValue = pInfo->m_iEffectParam[0];
		if( !pTarget->IsDead() )
		{
			// KnockBackInfo에 대한 초기화는 CaluDemageMotion()내에서 이루어짐.
			KNOCKBACK_INFO KnockBackInfo;

			UINT64 uiDemageAction = CaluDemageMotion(iKnockBackValue, pChar, pInfo->m_iAttackType,pTarget, iBeAttackedType, KnockBackInfo);
			if(iKnockBackValue > pTarget->GetHP()) 
				iKnockBackValue = pTarget->GetHP();
			pTarget->OnKnockBack(iKnockBackValue, uiDemageAction, KnockBackInfo);
		}
	}
	else
	{
		if(pInfo->m_EffectSubType == 1012)
		{
			//적용 값 최소 값= STATUS_LEVEL.LDT의 EXP_Factor * (Parameter1 + Parameter2 * Effect Lv) * 0.01 		
			//적용 최대 값 = STATUS_LEVEL.LDT의 EXP_Factor * (Parameter3 + Parameter4 * Effect Lv) * 0.01 	

			if(pTarget->IsPC() && !pTarget->IsDead())
			{
				// 유팀장님의 요구로 계산식 변경. 데이타에서 100 으로 나눠 입력하도록 하고 계산된 결과가 잘못된 값이면 에러로그 출력.
				int iMinExp = pTarget->GetCurrentValue(ABILITY_EXP_FACTOR) * (pInfo->m_iEffectParam[0] + pInfo->m_iEffectParam[1] * iEffectLv)/* * 0.01*/;
				int iMaxExp = pTarget->GetCurrentValue(ABILITY_EXP_FACTOR) * (pInfo->m_iEffectParam[2] + pInfo->m_iEffectParam[3] * iEffectLv)/* * 0.01*/;

				if(iMinExp < 0 )
				{
					char szError[512] = {0,};
					sprintf(szError, "CPCMain::OnEffectForEventType -- if(iMinExp < 0 ) iMinExp = %d\n", iMinExp);
					SC_ERROR(szError);
					iMinExp = 0;
				}
				if(iMaxExp < 0 )
				{
					char szError[512] = {0,};
					sprintf(szError, "CPCMain::OnEffectForEventType -- if(iMinExp < 0) iMaxExp = %d\n", iMaxExp);
					SC_ERROR(szError);
					iMaxExp = 0;
				}

				int iRandomRange = iMaxExp - iMinExp;
				if( iRandomRange < 0 ) iRandomRange = 0;
				int iExp = GetRandom(iRandomRange+1) + iMinExp;
				AddExp((CPC *)pTarget, iExp);
			}
		}
		else
		{
			LT_COMMAND tStatusCommand={MakeApplyCmdID(STAT_CMD, pInfo->m_EffectSubType) ,pInfo->m_iEffectParam[0]};
			return pTarget->EffectStatus(&tStatusCommand,1);
		}
	}

	return true;
}

//bool	CPCMain::OnEffectForTriggerType	(CCharacter* pChar,CCharacter* pTarget, CEffectInfo *pInfo, int iEffectLv, int iTargetCount)
//{
//	UNREFERENCED_PARAMETER(pChar);
//	UNREFERENCED_PARAMETER(pTarget);
//	UNREFERENCED_PARAMETER(pInfo);
//	UNREFERENCED_PARAMETER(iEffectLv);
//	UNREFERENCED_PARAMETER(iTargetCount);
//
//	return true;
//}

// 스킬 관련한 이팩트 
bool	CPCMain::OnEffectForSkillType	(/*CCharacter* pChar,*/CCharacter* pTarget, CEffectInfo *pInfo)
{
	if(!pTarget->IsPC()) return true;
	CPC* pPC = (CPC*)pTarget;

	// 스킬 레벨 버프로 올리기
	int	iSkillID = pInfo->m_EffectSubType;
	short iSkillEffectLv = pInfo->m_iEffectParam[0];

	CSkillInfo* pSkillInfo = GetSkillMgr()->GetSkillInfo(iSkillID);
	if(!pSkillInfo) return false;

	CSkill* pSkill = pPC->GetSkill(iSkillID);
	if(pSkill)
	{
#ifdef __ADD_SKILLLEVELUP_USING_ELY
		// Passive 스킬 Effect 제거
		if(pSkillInfo->CheckActiveType(ACTIVE_PASSIVE))
		{
			RemoveEffectByEffectID(pPC, pSkillInfo->m_iTotalSelfEffect ,pSkillInfo->m_SelfEffectList);
			ResetPassiveSkillStatus(pPC, pSkill->GetCurrLv(), pSkillInfo->m_iTotalStatusCnt, pSkillInfo->m_StatusList);
		}
#endif
		pSkill->SetEffLv(pSkill->GetEffLv() + iSkillEffectLv);
	}
	else
	{
		pSkill = new CSkill;
		if(!pSkill) return false;

		pSkill->SetID( pSkillInfo->m_iSkillID );
		pSkill->SetEffLv(iSkillEffectLv);
	}

	if(pPC->AddSkillList(pSkill))
	{
		// Passive 스킬 Effect 발동
		if(pSkillInfo->CheckActiveType(ACTIVE_PASSIVE))
		{
#ifndef __ADD_SKILLLEVELUP_USING_ELY
			RemoveEffectByEffectID(pPC, pSkillInfo->m_iTotalSelfEffect ,pSkillInfo->m_SelfEffectList);
#endif
			UsePassiveSkill(pPC, pSkill);
		}

		if(pSkill->IsLearn())
		{
			CHAR_SKILL tSkill = {0,};
			pSkill->MakeData(tSkill);
			SendPacket_SKILL_SC_INFOS(pPC, tSkill);
		}
	}

	return true;
}


bool	CPCMain::OnEffectForHealType	(CCharacter* pChar,CCharacter* pTarget, CEffectInfo *pInfo, int iEffectLv)
{
	if(!pChar) return false;
	if(pTarget->IsDead()) return false;
	int iMode = 0;

	int iMinHeal = pInfo->m_iEffectParam[0] + pInfo->m_iEffectParam[1] * iEffectLv ;
	int iMaxHeal = pInfo->m_iEffectParam[2] + pInfo->m_iEffectParam[3] * iEffectLv ;

	int iCriHealSucessRange = pChar->GetCurrentValue(ABILITY_HEAL_CRI_PROB);	
	if(iCriHealSucessRange < 5) iCriHealSucessRange = 5;
	if(iCriHealSucessRange > 95) iCriHealSucessRange = 95;

	int iCriHealSucessValue = GetRandom(100);
	float fAddDamRateByCritical = 1.0;
	
	if(iCriHealSucessValue < iCriHealSucessRange)
	{
		fAddDamRateByCritical = 1.0 + pChar->GetCurrentValue(ABILITY_HEAL_CRI_AUGMENT)*0.01;
		iMode = 1;// Cri
	}

	int iHealAddValue = 0;
	float fHealAddRate = 1.0 + (pChar->GetCurrentValue(ABILITY_ELE)*1.0/(pChar->GetCurrentValue(ABILITY_ELE) + 200) + (pChar->GetCurrentValue(ABILITY_HEAL_HP_RATIO) * 0.01)); // 시전자 CURR_ELE / (공격자 CURR_ELE + 200) + (시전자 CURR_HEAL_HP_RATIO * 0.01)
	int iHealModPer = 0;

	switch(pInfo->m_EffectSubType)
	{
		case 30001: // HP
			iHealAddValue = pChar->GetCurrentValue(ABILITY_HEAL_HP_ADD);
			iHealModPer = pTarget->GetCurrentValue(ABILITY_HEAL_HP_FACTOR);;
			break;

		case 30002: // SP
			iHealAddValue = pChar->GetCurrentValue(ABILITY_HEAL_SP_ADD);
			iHealModPer = pTarget->GetCurrentValue(ABILITY_HEAL_SP_FACTOR);;
			break;
	}


	iMinHeal = (iMinHeal * fHealAddRate + iHealAddValue) * fAddDamRateByCritical;
	iMaxHeal = (iMaxHeal * fHealAddRate + iHealAddValue) * fAddDamRateByCritical;
	if(iMaxHeal< iMinHeal) iMinHeal = iMaxHeal;
	int iHeal = GetRandom((iMaxHeal - iMinHeal) + 1) + iMinHeal;
	iHeal = iHeal * iHealModPer*0.01;

	CPacketComposer packet(BATTLE_SC_HEALING);
	packet << (RESULTCODE)LT_NO_ERROR;
	packet << pTarget->GetGUID();
	packet << iHeal;
	packet << iMode;
	packet << pInfo->m_EffectSubType;

	SendPacketToAroundRegions(pChar,packet);

	// 방어자가 몹인 경우
	if(pInfo->m_EffectSubType == 30001)
		AddHP(pTarget,iHeal);
	else 
		AddSP(pTarget,iHeal);

	return true;
}
bool	CPCMain::OnEffectForDamageType	(CCharacter* pChar,CCharacter* pTarget, CEffectInfo *pInfo, int iEffectLv)
{
	if(!pChar) return false;

	int iMinDamage = pInfo->m_iEffectParam[0] + pInfo->m_iEffectParam[1] * iEffectLv ;
	int iMaxDamage = pInfo->m_iEffectParam[2] + pInfo->m_iEffectParam[3] * iEffectLv ;

	int iDmgAddValue = 0;
	float fDmgAddRate = 1.0;
	float fDmgModRate = 1.0;
	int iMode = 3;

	switch(pInfo->m_EffectSubType)
	{
		case 40001:
			iMode = 0;
			break;
		case 40002:
			if(!IsImmuneInPhysicalAttack(pTarget))
			{
				iMode = 0;
				iDmgAddValue = GetAPPlusVal(pChar,pTarget,pInfo,iEffectLv);//pChar->GetCurrentValue(ABILITY_ATK) * (pChar->GetCurrentValue(ABILITY_ATK_ADD_FACTOR)*0.01); // 공격자 CURR_ATK * (공격자 CURR_ATK_ADD_FACTOR * 0.01 )
				fDmgAddRate = GetAPPlusRate(pChar,pTarget,pInfo,iEffectLv);// 공격자 CURR_ATK / (공격자 CURR_ATK + 공격자 CURR_ATK_RATIO_FACTOR * (10 + 피격자 레벨) / (10 + 공격자 레벨)) + 보너스 대미지(%) * 0.01 + 1
				fDmgModRate = 1.0 - ((float)pTarget->GetCurrentValue(ABILITY_AMOR)/(float)(pTarget->GetCurrentValue(ABILITY_AMOR)+200+pChar->GetLevel()*30));// 1 - 피격자 CURR_AMOR / (피격자 CURR_AMOR + 200 + 공격자 레벨 * 30)
			}
			break;
		case 40003:		// 화
			if((pTarget->GetCurrentValue(ABILITY_ELE_IMMUNE) + pTarget->GetCurrentValue(ABILITY_FIRE_IMMUNE)) < 1)
			{
				iMode = 0;
				iDmgAddValue = pChar->GetCurrentValue(ABILITY_ELE) * (pChar->GetCurrentValue(ABILITY_ELE_ADD_FACTOR)*0.01);; //공격자 CURR_ELE * (공격자 CURR_ELE_ADD_FACTOR * 0.01 )
				fDmgAddRate = 1.0 + ( (float)pChar->GetCurrentValue(ABILITY_ELE) / (float)( pChar->GetCurrentValue(ABILITY_ELE)+ pChar->GetCurrentValue(ABILITY_ELE_RATIO_FACTOR) * (10 + pTarget->GetLevel()) / (10 + pChar->GetLevel()))) ;// 공격자 CURR_ELE / (공격자 CURR_ELE + 공격자 CURR_ELE_RATIO_FACTOR * (10 + 피격자 레벨) / (10 + 공격자 레벨)) + 보너스 대미지(%) * 0.01 + 1
				fDmgModRate = 1.0 - ( (float)pChar->GetCurrentValue(ABILITY_FIRE_RES)/ (float)(pChar->GetCurrentValue(ABILITY_FIRE_RES) + 200 + pChar->GetLevel() *20));// 1 - CURR_RES_각 속성 / (CURR_RES_각 속성 + 200 + 공격자 레벨 * 20)
			}
			break;
		case 40004:		// 수
			if((pTarget->GetCurrentValue(ABILITY_ELE_IMMUNE) + pTarget->GetCurrentValue(ABILITY_WATER_IMMUNE)) < 1)
			{
				iMode = 0;
				iDmgAddValue = pChar->GetCurrentValue(ABILITY_ELE) * (pChar->GetCurrentValue(ABILITY_ELE_ADD_FACTOR)*0.01);; //공격자 CURR_ELE * (공격자 CURR_ELE_ADD_FACTOR * 0.01 )
				fDmgAddRate = 1.0 + ( (float)pChar->GetCurrentValue(ABILITY_ELE) /  (float)( pChar->GetCurrentValue(ABILITY_ELE)+ pChar->GetCurrentValue(ABILITY_ELE_RATIO_FACTOR) * (10 + pTarget->GetLevel()) / (10 + pChar->GetLevel())));// 공격자 CURR_ELE / (공격자 CURR_ELE + 공격자 CURR_ELE_RATIO_FACTOR * (10 + 피격자 레벨) / (10 + 공격자 레벨)) + 보너스 대미지(%) * 0.01 + 1
				fDmgModRate = 1.0 - ( (float)pChar->GetCurrentValue(ABILITY_WATER_RES)/ (float)(pChar->GetCurrentValue(ABILITY_WATER_RES) + 200 + pChar->GetLevel() *20));// 1 - CURR_RES_각 속성 / (CURR_RES_각 속성 + 200 + 공격자 레벨 * 20)
			}
			break;
		case 40005:		// 풍
			if((pTarget->GetCurrentValue(ABILITY_ELE_IMMUNE) + pTarget->GetCurrentValue(ABILITY_WIND_IMMUNE)) < 1)
			{
				iMode = 0;

				iDmgAddValue = pChar->GetCurrentValue(ABILITY_ELE) * (pChar->GetCurrentValue(ABILITY_ELE_ADD_FACTOR)*0.01);; //공격자 CURR_ELE * (공격자 CURR_ELE_ADD_FACTOR * 0.01 )
				fDmgAddRate = 1.0 + ( (float)pChar->GetCurrentValue(ABILITY_ELE) /  (float)( pChar->GetCurrentValue(ABILITY_ELE)+ pChar->GetCurrentValue(ABILITY_ELE_RATIO_FACTOR) * (10 + pTarget->GetLevel()) / (10 + pChar->GetLevel())));// 공격자 CURR_ELE / (공격자 CURR_ELE + 공격자 CURR_ELE_RATIO_FACTOR * (10 + 피격자 레벨) / (10 + 공격자 레벨)) + 보너스 대미지(%) * 0.01 + 1
				fDmgModRate = 1.0 - ( (float)pChar->GetCurrentValue(ABILITY_WIND_RES)/ (float)(pChar->GetCurrentValue(ABILITY_WIND_RES) + 200 + pChar->GetLevel() *20));// 1 - CURR_RES_각 속성 / (CURR_RES_각 속성 + 200 + 공격자 레벨 * 20)
			}
			break;
		case 40006:		// 지
			if((pTarget->GetCurrentValue(ABILITY_ELE_IMMUNE) + pTarget->GetCurrentValue(ABILITY_EARTH_IMMUNE)) < 1)
			{
				iMode = 0;

				iDmgAddValue = pChar->GetCurrentValue(ABILITY_ELE) * (pChar->GetCurrentValue(ABILITY_ELE_ADD_FACTOR)*0.01);; //공격자 CURR_ELE * (공격자 CURR_ELE_ADD_FACTOR * 0.01 )
				fDmgAddRate = 1.0 + ( (float)pChar->GetCurrentValue(ABILITY_ELE) /  (float)( pChar->GetCurrentValue(ABILITY_ELE)+ pChar->GetCurrentValue(ABILITY_ELE_RATIO_FACTOR) * (10 + pTarget->GetLevel()) / (10 + pChar->GetLevel()))); // 공격자 CURR_ELE / (공격자 CURR_ELE + 공격자 CURR_ELE_RATIO_FACTOR * (10 + 피격자 레벨) / (10 + 공격자 레벨)) + 보너스 대미지(%) * 0.01 + 1
				fDmgModRate = 1.0 - ( (float)pChar->GetCurrentValue(ABILITY_EARTH_RES)/ (float)(pChar->GetCurrentValue(ABILITY_EARTH_RES) + 200 + pChar->GetLevel() *20));// 1 - CURR_RES_각 속성 / (CURR_RES_각 속성 + 200 + 공격자 레벨 * 20)
			}
			break;
		case 40007:
			if(pTarget->GetCurrentValue(ABILITY_POISON_IMMUNE) <1 )
			{
				iMode = 0;

				iDmgAddValue = pChar->GetCurrentValue(ABILITY_POISON_DAM_ADD); // 공격자 CURR_POISON_DAM_ADD
				fDmgAddRate = 1.0 + pChar->GetCurrentValue(ABILITY_POISON_DAM_RATIO) * 0.01;// 1 + 공격자 CURR_POISON_DAM_RATIO * 0.01
				fDmgModRate = 1.0 + pChar->GetCurrentValue(ABILITY_POISON_DAM_FACTOR) * 0.01;// 시전자 CURR_POISON_DAM_FACTOR
			}
			break;
		case 40008:
			if(pTarget->GetCurrentValue(ABILITY_BLOOD_IMMUNE) <1 )
			{
				iMode = 0;

				iDmgAddValue = pChar->GetCurrentValue(ABILITY_BLOOD_DAM_ADD); //공격자 CURR_BLOOD_DAM_ADD
				fDmgAddRate = 1.0 + pChar->GetCurrentValue(ABILITY_BLOOD_DAM_RATIO) * 0.01;// 1 + 공격자 CURR_BLOOD_DAM_RATIO * 0.01
				fDmgModRate = 1.0 + pChar->GetCurrentValue(ABILITY_BLOOD_DAM_FACTOR) * 0.01;// 시전자 CURR_BLOOD_DAM_FACTOR
			}
			break;
		case 40009:
			if(pTarget->GetCurrentValue(ABILITY_CURSE_IMMUNE) <1 )
			{
				iMode = 0;

				iDmgAddValue = pChar->GetCurrentValue(ABILITY_CURSE_DAM_ADD); // 공격자 CURR_CURSE_DAM_ADD
				fDmgAddRate = 1.0 + pChar->GetCurrentValue(ABILITY_CURSE_DAM_RATIO) * 0.01;;// 1 + 공격자 CURR_CURSE_RATIO_ADD * 0.01"
				fDmgModRate = 1.0 + pChar->GetCurrentValue(ABILITY_CURSE_DAM_FACTOR) * 0.01;;// 시전자 CURR_CURSE_DAM_FACTOR"
			}
			break;

	}

	iMinDamage = iMinDamage * fDmgAddRate + iDmgAddValue;
	iMaxDamage = iMaxDamage * fDmgAddRate + iDmgAddValue;
	if(iMaxDamage< iMinDamage) iMinDamage = iMaxDamage;
	int iDamage = GetRandom((iMaxDamage - iMinDamage) + 1) + iMinDamage;
	iDamage = iDamage * fDmgModRate;

	UINT8 iHitCount = pChar->GetCounter(ATTACK_HIT);
	CPacketComposer packet(BATTLE_SC_ATTACKED);
	packet << (RESULTCODE)LT_NO_ERROR;
	packet << pTarget->GetGUID();
	packet << iDamage;
	packet << iMode;
	packet << pInfo->m_EffectSubType;
	packet << pChar->GetGUID();
	packet << iHitCount;
	SendPacketToAroundRegions(pChar,packet);

	// 방어자가 몹인 경우
	if(!pTarget->IsPC())
	{
		int iTempDamage = iDamage;
		if(iDamage > pTarget->GetHP()) iTempDamage = pTarget->GetHP();
#if 1
		// modify by zjp 2008-12-08
		if(pChar && pChar->IsPC())
		{
			if(pTarget->GetEnemyHandler()->AddEnemy(pChar->GetGUID(), iTempDamage, ((CPC*)pChar)->GetTeamID())) // 최초이면 true
			{
				if (!pChar->IsDead())	pChar->SetCounter(MASK(BATTLE));
			}
		}
		else
		{
			if(pTarget->GetEnemyHandler()->AddEnemy(pChar->GetGUID(), iTempDamage, 0)) // 최초이면 true
			{
				if (!pChar->IsDead())	pChar->SetCounter(MASK(BATTLE));
			}
		}
#else
		// 2008.07.28 dhpark 공격자가 몹인지 구별하여 팀아이디를 처리합니다.
		if(pChar && pChar->IsPC())
		{
			if(pTarget->GetEnemyHandler()->AddEnemy(pChar->GetGUID(), iTempDamage, ((CPC*)pChar)->GetTeamID())) // 최초이면 true
				pChar->SetCounter(MASK(BATTLE));
		}
		else
		{
			if(pTarget->GetEnemyHandler()->AddEnemy(pChar->GetGUID(), iTempDamage, 0)) // 최초이면 true
				pChar->SetCounter(MASK(BATTLE));
		}
#endif

		GetMobManager2()->MoveMob2ActiveLst(pTarget->GetGUID());
		((CMonster*)pTarget)->SetAIState(AI_STATE_ATTACKED);
	}

	AddHP(pTarget, -iDamage);

	// 2007.12.04 dhpark 도트류데미지에도 추가
	if(PEERTYPE_SERVER_PS == g_iServerType)
	{
		if(pChar && pChar->IsPC())
		{
			AddPVPDamage((CPC*)pChar, iDamage);
		}
	}

	if(pTarget->CheckDead()) // 죽은경우
	{
		// KnockBackInfo에 대한 초기화는 CaluDemageMotion()내에서 이루어짐.
		KNOCKBACK_INFO KnockBackInfo;
		if( pTarget->IsPC() )
		{
			CaluDemageMotion(pTarget->GetMaxHP(), pChar, pInfo->m_iAttackType, pTarget,1, KnockBackInfo);
			// 2007.12.04 dhpark 도트류데미지에도 추가
			if(PEERTYPE_SERVER_PS == g_iServerType)
			{
				if(pChar && pChar->IsPC())
				{
					AddPVPKillCnt((CPC*)pChar);
					AddPVPDeathCnt((CPC*)pTarget);
				}
			}
		}
		else
			ZeroMemory(&KnockBackInfo, sizeof(KNOCKBACK_INFO));

		pTarget->OnDead(KnockBackInfo);
	}

	return true;
}

// pChar->pTarget 에게 오라발동이팩트 주기

bool	CPCMain::OnEffectForAuraType	(CPC* pChar,CPC* pTarget, CEffectInfo *pInfo, EFFECT* pEffect)
{
	//if(pChar != pTarget) return false;
	if(!pTarget) return false;
	if(!pInfo) return false;
	if(!pEffect) return false;

	// 팀정보 얻기
	CTeam* pTeam = GetTeamMgr()->Find(pTarget->GetTeamID());
	if(!pTeam)	return true;

	// 해당팀에 pTarget 속해 있는지 검증
	// 요청자 멤버정보
	TEAM_MEMBER_FORSERVER* pMember = pTeam->FindMember(pTarget->GetCharID());
	if(!pMember) return true;

	CPC* pPC = NULL;
	SynchRegionSet RegionSet;
	GetAroundRegions(pTarget, RegionSet);

	for(int i=0; i<pTeam->GetMemberCnt(); i++)
	{
		// 채널이 다르면 패스(팀월드화)
		if(g_ServerID != pTeam->GetMember(i)->wServerID) continue;
		pPC = GetPCMgr()->Find(pTeam->GetMember(i)->uiInstanceID);
		CLTAutoPtr<CPC> apPC(pPC);
		if( pPC )
		{
			if(IsInRegions(pPC, pTarget->GetStageID(), pTarget->GetMapGroupID(), RegionSet)) 
				GiveChildEffectByAllAura(pTarget, 1, pEffect, pPC);
		}
	}
	
	return true;
}

bool CPCMain::OnEffect(CCharacter *pChar, CCharacter *pTarget, CEffectInfo *pEffect,int iEffectLv,  UINT32 iEffectInstanceID, int iTargetCount )
{
	if(!pTarget) return false;

	EFFECT* pCharEffect = NULL;
	int iEnabled  = 1;
	pCharEffect = pTarget->GetEffectHandler().GetEffect(iEffectInstanceID);
	if(pCharEffect)
	{
//#if 1
//
//		if(pEffect->m_EffectID == 15002101)
//			DebugPrint("%u %20d %10d %3d %d %d", 	
//				GetTickCount(),
//				pCharEffect->iInstanceID, 
//				pCharEffect->iEffectID, 
//				pCharEffect->iEffectLv,
//				pCharEffect->iEnabled,
//				pChar->GetHP());
//#endif

		iEnabled = pCharEffect->iEnabled; // 이팩트 무효화 상태인지 체크
	}

	if(!pEffect || iEnabled < 1 ) return true;

#ifdef __EVENT_LOG
	if(pChar && pChar->IsPC()) Logging_Event((CPC*)pChar, &pEffect->m_EventCheck);
#endif
	if( pEffect->m_EffectType == EFFECT_TYPE_AP || pEffect->m_EffectType == EFFECT_TYPE_MP)
	{
		return OnEffectForAttackType(pChar, pTarget, pEffect, iEffectLv, iTargetCount);
	}
	else if ( pEffect->m_EffectType == EFFECT_TYPE_STATUS)
	{
		return OnEffectForStatusType(pTarget, pEffect, iEffectLv);
	}
	else if ( pEffect->m_EffectType == EFFECT_TYPE_EVENT)
	{
		return OnEffectForEventType(pChar, pTarget, pEffect, iEffectLv);
	}
	else if ( pEffect->m_EffectType == EFFECT_TYPE_SKILL)
	{
		return OnEffectForSkillType(pTarget, pEffect);
	}
	else if( pEffect->m_EffectType == EFFECT_TYPE_HEAL)
	{
		return OnEffectForHealType(pChar, pTarget, pEffect, iEffectLv);
	}
	else if( pEffect->m_EffectType == EFFECT_TYPE_DAMAGE)
	{
		return OnEffectForDamageType(pChar, pTarget, pEffect, iEffectLv);
	}
	else if( pEffect->m_EffectType == EFFECT_TYPE_AURA)
	{
		if(pTarget->IsPC())
			return OnEffectForAuraType((CPC*)pChar, (CPC*)pTarget, pEffect, pCharEffect);
		else
			return false;
	}
	else if( pEffect->m_EffectType == EFFECT_TYPE_MOB)
	{
		if(pEffect->m_EffectSubType == 100001)
			return OnEffectForMobType(pChar, pTarget, pEffect, iEffectLv); // 몹생성
		else if(pEffect->m_EffectSubType == 100002)
			return RecallToCaster(pChar, pTarget);
		else if(pEffect->m_EffectSubType == 100003)
			return OnEffectForWeddingType(pTarget, pEffect, iEffectLv); //연인소환
	}
	return true;
}

// 토글형이나 시간제 이팩트에
// 반복 이팩트
bool CPCMain::RepeatEffect(LPVOID lpData,UINT64 /*uiTimerID*/, LPVOID lpExtraData)
{
	UINT32 iEffInstanceID = (UINT32)lpData; // Effect Instance ID

	PTIMER_ENTRY pTimer = (PTIMER_ENTRY)lpExtraData;

//#ifdef _DEBUG
//	DebugPrint("::RepeatEffect %d\n", iEffInstanceID);
//#endif

	if(!pTimer || !iEffInstanceID) return false;

	CCharacter *pChar	= NULL;// 타겟자
	CCharacter *pCaster	= NULL;

	// Target
	CLASS_ID ClassID ;
	INSTANCE_ID iInstanceID ;

	GetLocalID(pTimer->guidOwnerID,ClassID, iInstanceID);
	if(ClassID == CLASS_ID_AVATAR)
		pChar = GetPCMgr()->Find(iInstanceID);
	else
		pChar = GetMobManager2()->Find(iInstanceID);
    
	CLTAutoPtr<CCharacter> apChar(pChar);
	if(!pChar) return false;

	// Effect
	EFFECT *pEff = pChar->GetEffectHandler().GetEffect(iEffInstanceID);
	if(!pEff) return false;

	CEffectInfo *pEffectInfo = GetEffectManager()->GetEffectInfo(pEff->iEffectID);
	if(!pEffectInfo) return false;

	// Caster 
	// 캐스터가 PC인경우 이팩트를 걸어둔 상태에서 로그오프 해서 없을수도 있음
	GetLocalID(pEff->iCasterGUID,ClassID, iInstanceID);
	if(ClassID == CLASS_ID_AVATAR)
		pCaster = GetPCMgr()->Find(iInstanceID);
	else
		pCaster = GetMobManager2()->Find(iInstanceID);

	CLTAutoPtr<CCharacter> apCaster(pCaster);

	if(!pChar->IsDead())
		OnEffect(pCaster, pChar,pEffectInfo,pEff->iEffectLv,iEffInstanceID,1);

	return true;
}

bool CPCMain::CheckEffect(CCharacter *pChar, CEffectInfo *pEffectInfo, int iEffectLv)
{
	// Success Prob Checking
	int iProb = GetRandom(10000);
	int iEffProb = pEffectInfo->m_iSuccProb + pEffectInfo->m_iSuccProbElv * iEffectLv;
	if(iProb > iEffProb) return false;

	// Require Checking
	if( !pChar->CheckRequireStat(pEffectInfo->m_UseRequireStatInfo, pEffectInfo->m_iTotRequireStatInfo, iEffectLv)) return false;
	
	// Buff Checking
	if( !CheckBuff(pChar, true, iEffectLv, 1, &pEffectInfo->m_EffectID)) return false;

	// Require Action Checking
	// 콤보체크 하기 전까진 액션 체크 안하기로함.
	//if( !CheckAction(pChar, pEffectInfo->m_RequireAction)) return false;
	// if( !pChar->CheckAction(pEffectInfo->m_RequireActionCommand) ) return false;

	// Require Item Checking
	if( pEffectInfo->m_RequireItemKind.EquipKind && pEffectInfo->m_RequireItemKind.EquipType )
	{
		if(!pChar->CheckItemKind((ITEM_KIND)pEffectInfo->m_RequireItemKind.EquipKind, pEffectInfo->m_RequireItemKind.EquipType))
			return false;
	}

	return true;
}


//////////////////////////////////////////////////////////////////////////
//
//	1. Effect 등록 판단.
//		1.1. 확률에 의한 이팩트 적용여부 판단
//		1.2. 요구 능력치로 적용여부 판단.
//		1.3. 중복버프 체크로 적용여부 판단.
//		1.4. 액션 체크로 적용여부 판단.( 콤보적용 전까지 넣지 않기로 함.)
//		1.5. 아이템 체크로 적용여부 판단.
//	2. Buff 적용
//	3. Effect에 효과값 적용 판단.
//  4. Effect 등록.
//	5. 효과 적용.
//	6. 패킷 적용.
//
//
bool CPCMain::SetCharEffect(CPC* pPC, EFFECT_DATA &tEffectData, bool bEnabled)
{
	CEffectInfo *pEffectInfo = GetEffectManager()->GetEffectInfo(tEffectData.iEffectID);
	if(!pEffectInfo) return false;

	if(pEffectInfo->m_bKeep && (pEffectInfo->m_iApplyTime > 0 || pEffectInfo->m_iApplyTimeElv > 0 )  && tEffectData.iRemainTime < 0) 
	{
		EFFECT Effect = {0,};
		Effect.iEffectID = tEffectData.iEffectID;
		Effect.iEffectLv = tEffectData.iEffectLv;
		SendPacket_EFFECT_SD_DEL(pPC, 1, &Effect);
		return false;
	}

	// 1. Effect 등록 판단.
	if(!CheckEffect(pPC, pEffectInfo, tEffectData.iEffectLv)) return false;
	return ApplyEffect(NULL, pPC, pEffectInfo, tEffectData,0, false);
}

int CPCMain::AddCharEffect(CCharacter *pChar, CEffectInfo *pEffectInfo, EFFECT_DATA &tEffectData, bool bEnabled, 	bool bAuraChild )
{
	int iEffectIntanceID = 0;

	if(pEffectInfo)
	{
		iEffectIntanceID = pChar->GetEffectHandler().AddEffect(tEffectData,bEnabled, bAuraChild);
	}
	return iEffectIntanceID;
}

bool CPCMain::ApplyEffect(CCharacter *pCaster, CCharacter *pChar, CEffectInfo* pEffectInfo, EFFECT_DATA& EffectData, int iTargetCount, bool bAuraChild)
{
	if(!pChar) return false;
	if(!pEffectInfo) return false;
	bool bApply = true;

	GU_ID iCasterGUID = 0;
	if(pCaster) iCasterGUID = pCaster->GetGUID();

	// 2. Effect에 효과값 적용 판단.
	bool bEnabled = CheckEffectEnable(pChar, pEffectInfo, EffectData.iEffectLv);;

	// 3. Effect 등록.
	if( pEffectInfo->m_Type == EFFECT_KIND_KEEP )
	{
		// 2. Buff 적용
		ApplyBuff(pChar, EffectData.iEffectLv, 1, &EffectData);

		EffectData.iInstanceID = AddCharEffect(pChar,pEffectInfo, EffectData, bEnabled, bAuraChild);

		if(!EffectData.iInstanceID) bApply = false;
	}

	// 4. 효과 적용// Delay 시간 이후 실행 하는 경우
	//bool bResult =true;
	if(bApply)
	{
		if( pEffectInfo->m_iEffectDelayTime /*pEffect->m_iEffectDelayTimeElv*/ > 0) 
		{
			UINT64	iTimerKey = GENERATE_TIMER_KEY(pChar->GetID(), TIMER_KEY_EFFECT,pEffectInfo->m_EffectID);
			UINT	iDelayTime = pEffectInfo->m_iEffectDelayTime*100;
			//UINT	iStartDelayTime = pEffectInfo->m_iEffectStartDelayTime*100;
			GetTimerQueue()->SetTimer(iTimerKey,pChar->GetGUID(),pChar->GetCharID(),iDelayTime, (LPVOID)EffectData.iInstanceID, CPCMain::RepeatEffect, iDelayTime); // 효과 반복
		}
		else //즉시 실행형인 경우
		{
			bApply = OnEffect(pCaster, pChar, pEffectInfo, EffectData.iEffectLv, EffectData.iInstanceID, iTargetCount);
		}


		// 5. 시간형 지속형인 경우 지우기를 예약 한다.
		if( pEffectInfo->m_Type == EFFECT_KIND_KEEP && EffectData.iRemainTime > 0) // 시간제일 경우 지우기타이머걸기
		{
			__int64 iTimerKey = GENERATE_TIMER_KEY(pChar->GetID(),TIMER_KEY_EFFECT_REMOVE, pEffectInfo->m_EffectID);
			GetTimerQueue()->SetTimer(iTimerKey, pChar->GetGUID(),pChar->GetCharID(),EffectData.iRemainTime*100, (LPVOID)EffectData.iInstanceID, CPCMain::RemoveEffect); // 효과 반복
		}
	}

	return bApply;
}


bool CPCMain::Effect(CCharacter *pCaster, CCharacter *pChar, int iNumOfList, int pEffectList[], int iEffectLv, int iTargetCount, bool bAuraChild /* = false */)
{
	CEffectInfo *pEffectInfo;

	unsigned short iNumOfEffect = 0;
	GU_ID iCasterGUID = 0;
	EFFECT_DATA EffectData[MAX_EFFECT] = {0,};
	EFFECT_DATA	tmpEffectData = {0,};

	if(pCaster) iCasterGUID = pCaster->GetGUID();

	for(int i = 0; i <iNumOfList; ++i)
	{
		pEffectInfo = GetEffectManager()->GetEffectInfo(pEffectList[i]);

		// 1. Effect 등록 판단.
		if(!pEffectInfo) return false;

		// 아래 코드에서 모든 요소에 대한 할당이 이루어지므로 불필요
		//ZeroMemory(&tmpEffectData, sizeof(EFFECT_DATA));

		tmpEffectData.iInstanceID	= 0;
		tmpEffectData.iEffectID		= pEffectInfo->m_EffectID;
		tmpEffectData.iEffectLv		= (UINT8)iEffectLv;
		tmpEffectData.iRemainTime	= (pEffectInfo->m_iApplyTime + pEffectInfo->m_iApplyTimeElv * iEffectLv);
		tmpEffectData.iCasterID		= iCasterGUID;

		// 1. Effect 등록 판단.
		if(CheckEffect(pChar, pEffectInfo, tmpEffectData.iEffectLv))
		{
			if(!ApplyEffect(pCaster,pChar, pEffectInfo, tmpEffectData, iTargetCount, bAuraChild)) return false;

			EffectData[iNumOfEffect] = tmpEffectData;
			SendEffectInfo(iCasterGUID, (CPC*)pChar, 1, &EffectData[iNumOfEffect]);// DB 저장
			if(pChar->IsPC() && pEffectInfo->m_bKeep && !bAuraChild)
			{
				SendPacket_EFFECT_SD_SET((CPC*)pChar,1, &EffectData[iNumOfEffect]);
			}
			++iNumOfEffect;
		}
	}

	if(iNumOfEffect > 0)
	{
		SendPacketForEffect(pChar);
	}
	
	return true;
}

void CPCMain::OnTriggerEffect(CCharacter *pChar, CCharacter *pTarget, CEffectInfo *pSrcEffectInfo, int iTriggerCondition1, int iTriggerCondition2)
{
	if(!pSrcEffectInfo) return;
	CEffectInfo *pEffectInfo = NULL;

	CHAR_EFFECT_LIST::iterator pos = pChar->GetEffectHandler().m_EffectList.begin();
	while(pos != pChar->GetEffectHandler().m_EffectList.end())
	{
		EFFECT *pEffect= (*pos).second;
		if(pEffect && pEffect->iEnabled)
		{
			pEffectInfo = GetEffectManager()->GetEffectInfo(pEffect->iEffectID);
			if(pEffectInfo)
			{
				// 발동조건 체크
				if( pSrcEffectInfo->m_EffectType == pEffectInfo->m_iEffectParam[3] &&
					iTriggerCondition1 == pEffectInfo->m_iEffectParam[4] &&
					iTriggerCondition2 == pEffectInfo->m_iEffectParam[5])
				{

					// 발동 조건 성공
					EFFECT_ID iTriggerEffectID = pEffectInfo->m_iEffectParam[0];
					UINT8	  iTriggerEffectLv = (UINT8)(pEffectInfo->m_iEffectParam[1] + (pEffectInfo->m_iEffectParam[2] * pEffect->iEffectLv));
					if(pEffectInfo->m_EffectSubType == 2001 ) // 자기 자신
					{
						if(iTriggerEffectID != pEffectInfo->m_EffectID )  // 내부에서 버프중복 체크에 의해서 지우는 모듈이 있으므로 자기자신을 다시 붙일순 없다
							Effect(pChar, pChar, 1, &iTriggerEffectID,iTriggerEffectLv,1 );
					}
					else // 상대에게
					{
						// 물리/마법공격이팩트 절대 불가 // 반사에 의해서 무한 루프를 돌수 잇음
						CEffectInfo* pTriggerEffectInfo = GetEffectManager()->GetEffectInfo(iTriggerEffectID);
						if(pTriggerEffectInfo && pTriggerEffectInfo->m_EffectType != EFFECT_TYPE_AP && pTriggerEffectInfo->m_EffectType != EFFECT_TYPE_MP)
							Effect(pChar, pTarget, 1,&iTriggerEffectID,iTriggerEffectLv,1 );
					}
				}
			}
		}

		++pos;
	}
}

void CPCMain::OnEffectByAura(CPC* pChar, CPC* pTarget, CEffectInfo* pEffectInfo, UINT8 iEffectLv)
{
	if(pEffectInfo && pEffectInfo->m_EffectType == EFFECT_TYPE_AURA)
	{
		// 발동 조건 성공
		EFFECT_ID iAuraEffectID = pEffectInfo->m_iEffectParam[0];
		UINT8	  iAuraEffectLv = (UINT8)(pEffectInfo->m_iEffectParam[1] + (pEffectInfo->m_iEffectParam[2] * iEffectLv));

		CEffectInfo* pAuraEffectInfo = GetEffectManager()->GetEffectInfo(iAuraEffectID);
		if(pAuraEffectInfo)
			Effect(pChar, pTarget, 1,&iAuraEffectID,iAuraEffectLv,1, true);
	}
}

void CPCMain::GetAroundRegions(CCharacter* pChar, SynchRegionSet& RegionSet)
{
	CSynchMap* pSynchMapGroup = GetSynchManager()->GetSynchMap(pChar->GetStageID(),pChar->GetMapGroupID(),pChar->GetIndunID());
	if(!pSynchMapGroup) return;
	pSynchMapGroup->CalcAroundRegions(pChar->GetRegionID(),RegionSet,true);
}

bool CPCMain::IsInRegions(CCharacter* pChar, UINT uiStageID, UINT uiMapGroupID,  SynchRegionSet& RegionSet)
{
	if(!pChar) return false;
	if(pChar->GetStageID() != uiStageID) return false;
	if(pChar->GetMapGroupID() != uiMapGroupID) return false;

	for(register int i=0;i<9;++i) 
	{
		if(RegionSet.elements[i]>0 && pChar->GetRegionID() == RegionSet.elements[i] )
			return true;
	}
	return false;
}


// pChar에게 걸려있는 오라를 pTarget에게 모두 주기
// 1. pTarget이 가입시 pChar에게서 오라를 받을때 사용.
// 2. pTarget이 Insight시 pChar에게서 오라를 받을때 사용.
void CPCMain::GiveChildEffectByAllAura(CPC* pChar, int iAuraCount, EFFECT EffectList[], CPC* pTarget)
{
	CEffectInfo* pEffectInfo = NULL;

	for(int j=0; j< iAuraCount; ++j)
	{
		pEffectInfo = GetEffectManager()->GetEffectInfo(EffectList[j].iEffectID);

		if(pEffectInfo && pEffectInfo->m_EffectType == EFFECT_TYPE_AURA  )
		{
			if(pChar != pTarget || (pChar == pTarget && pEffectInfo->m_EffectSubType == 2001))
				OnEffectByAura(pChar, pTarget, pEffectInfo, EffectList[j].iEffectLv);
		}
	}
}

// pChar에게 걸려있는 오라를 모든 파티원들에게 모두 주기
// 1. pChar이 파티가입시 기존파티원들에게 내가 가진 오라를 줄때 사용.
// 2. 
int CPCMain::GetAllAuraEffect(CPC* pChar, EFFECT Effect[])
{
	CEffectInfo* pEffectInfo = NULL;
	int iTotalResult = 0;
	EFFECT* pEffect = NULL;

	CHAR_EFFECT_LIST::iterator pos = pChar->GetEffectHandler().m_EffectList.begin();
	while((pos != pChar->GetEffectHandler().m_EffectList.end()) && (iTotalResult < MAX_CHAR_AURA_EFFECT))
	{
		pEffect = (*pos).second;

		if(pEffect)
		{
			pEffectInfo = GetEffectManager()->GetEffectInfo(pEffect->iEffectID);
			if(pEffectInfo && pEffectInfo->m_EffectType == EFFECT_TYPE_AURA )
			{
				Effect[iTotalResult] = *pEffect;
				++iTotalResult;
			}
		}
		++pos;
	}

	return iTotalResult;
}

void CPCMain::RefreshEffectToPartyByAllAura(CPC* pChar, CTeam* pTeam, GU_ID iExceptGUID)
{
	// 팀정보 얻기
	if(!pTeam) return;

	CEffectInfo* pEffectInfo = NULL;
	CPC* pPC = NULL;
	SynchRegionSet RegionSet;
	GetAroundRegions(pChar, RegionSet);
	EFFECT Effect[MAX_CHAR_AURA_EFFECT] = {0,};

	for(int i=0; i<pTeam->GetMemberCnt(); i++)
	{
		// 채널이 다르면 패스(팀월드화)
		if(g_ServerID != pTeam->GetMember(i)->wServerID) continue;
		pPC = GetPCMgr()->Find(pTeam->GetMember(i)->uiInstanceID);
		CLTAutoPtr<CPC> apPC(pPC);
		if(pPC && pPC->GetGUID() != iExceptGUID)
		{
			if(IsInRegions(pPC, pChar->GetStageID(), pChar->GetMapGroupID(), RegionSet))
			{
				ZeroMemory(Effect, sizeof(EFFECT)*MAX_CHAR_AURA_EFFECT);
				int iCount = GetAllAuraEffect(pPC, Effect);
				if(iCount)
					GiveChildEffectByAllAura(pPC, iCount, Effect, pChar);
			}
		}
	}
}


// pChar에게 걸려있는 오라효과 벗기기
void CPCMain::RemoveAuraChildEffect(CPC* pChar)
{
	if(!pChar)  return ;
	// 내가 주변 파티원에게서 받은 오라 효과를 지우기
	EFFECT RmEffectList[MAX_CHAR_AURA_CHILD_EFFECT] = {0,};
	int iCount = pChar->GetEffectHandler().RemoveAuraChildEffect(RmEffectList);
	{
		if(iCount>0)
		{
			RemoveEffectList(pChar,iCount, RmEffectList);
		}
	}
}

// pChar에의해 걸린 A오라효과를 모든 파티원들에게 모두제거 하기.
void CPCMain::RemoveAuraChildEffectInParty(CPC* pChar, int iEffectID)
{
	// 팀정보 얻기
	CTeam* pTeam = GetTeamMgr()->Find(pChar->GetTeamID());
	if(!pTeam) return;

	// 해당팀에 pChar 속해 있는지 검증
	// 요청자 멤버정보
	TEAM_MEMBER_FORSERVER* pMember = pTeam->FindMember(pChar->GetCharID());
	if(!pMember) return;

	// 나에의해 걸린 오라효과들을 거리에 상관없이 파티원에게서 뺀다
	CPC* pPC = NULL;
	CEffectInfo* pEffectInfo = GetEffectManager()->GetInfo(iEffectID);
	SynchRegionSet RegionSet;
	EFFECT RmEffectList[MAX_CHAR_AURA_EFFECT];
	GetAroundRegions(pChar, RegionSet);

	if( pEffectInfo && pEffectInfo->m_EffectType == EFFECT_TYPE_AURA)
	{
		for(int i=0; i<pTeam->GetMemberCnt(); i++)
		{
			// 채널이 다르면 패스(팀월드화)
			if(g_ServerID != pTeam->GetMember(i)->wServerID) continue;
			pPC = GetPCMgr()->Find(pTeam->GetMember(i)->uiInstanceID);
			CLTAutoPtr<CPC> apPC(pPC);
			if(pPC && IsInRegions(pPC, pChar->GetStageID(), pChar->GetMapGroupID(), RegionSet))
			{
				ZeroMemory(RmEffectList, sizeof(EFFECT)*MAX_CHAR_AURA_EFFECT);
				int iCount = pPC->GetEffectHandler().RemoveAuraChildEffectByCaster(RmEffectList, pChar->GetGUID(), pEffectInfo->m_iEffectParam[0]);
				if(iCount>0)
				{
					RemoveEffectList(pPC,iCount, RmEffectList);
					RefreshEffectToPartyByAllAura(pPC, pTeam, pChar->GetGUID() );
				}
			}
		}
	}
}

// pChar에의해 걸린 오라효과를 모든 파티원들에게 모두제거 하기.
// 1. pChar이 파티파탈시.
void CPCMain::RemoveAllAuraChildEffectInParty(CPC* pChar, CTeam* pTeam, SynchRegionSet& RegionSet)
{
	// 팀정보 얻기
	if(!pTeam) return;

	// 나에의해 걸린 오라효과들을 거리에 상관없이 파티원에게서 뺀다
    CPC* pPC = NULL;

	EFFECT RmEffectList[MAX_CHAR_AURA_EFFECT] = {0,};

	for(int i=0; i<pTeam->GetMemberCnt(); i++)
	{
		// 채널이 다르면 패스(팀월드화)
		if(g_ServerID != pTeam->GetMember(i)->wServerID) continue;
		pPC = GetPCMgr()->Find(pTeam->GetMember(i)->uiInstanceID);
		CLTAutoPtr<CPC> apPC(pPC);
		if(pPC && pChar != pPC && IsInRegions(pPC, pChar->GetStageID(), pChar->GetMapGroupID(), RegionSet))

		{
			ZeroMemory(RmEffectList, sizeof(EFFECT)*MAX_CHAR_AURA_EFFECT);
			int iCount = pPC->GetEffectHandler().RemoveAllAuraChildEffectByCaster(RmEffectList, pChar->GetGUID());
			if(iCount>0)
			{
				RemoveEffectList(pPC,iCount, RmEffectList);
				RefreshEffectToPartyByAllAura((CPC*)pPC, pTeam, pChar->GetGUID()); // 보강
			}
		}
	}
}

bool CPCMain::RemoveEffectByEffectID(CCharacter *pChar,int iNumOfEffectID ,int iEffectID[])
{
	// Effect 취소
	EFFECT RmEffectList[MAX_CHAR_EFFECT] = {0,};
	for(int i= 0; i< iNumOfEffectID; ++i)
	{
		// add by zjp 2008-08-25
		//if (iEffectID[i] == 43005001)
		//{
		//	DebugPrint("(%I64u remove buff\r\n", g_RunCounts);
		//}

		ZeroMemory(RmEffectList,sizeof(EFFECT)*50);
		int iCount = pChar->GetEffectHandler().RemoveEffectByEffectID(iEffectID[i], RmEffectList);
		if(iCount>0)
		{
			RemoveEffectList(pChar,iCount, RmEffectList);
		}
	}
	return true;
}

void CPCMain::RemoveEffectByToggleItemSkill(CCharacter *pChar, CItemInfo* pItemInfo)
{
	if(!pChar || !pItemInfo) return;

	for(int i=0; i<pItemInfo->m_iTotalCnt_ItemSkill; i++)
	{
		CSkillInfo *pSkillInfo = GetSkillMgr()->GetSkillInfo(pItemInfo->m_arrItemSkill[i].iSkillID);
		if(!pSkillInfo) continue;
		
		if(0 < pSkillInfo->m_iToggleCheck) // 토글스킬이면
		{
			RemoveEffectByEffectID(pChar, pSkillInfo->m_iTotalSelfEffect, pSkillInfo->m_SelfEffectList);
		}
	}
}

//// 액션 변경에 의하여 이팩트가 리스트에서 빠져야 하는 경우
bool CPCMain::RemoveEffectByActionChange(CCharacter *pChar, UINT64 iAction)
{
	EFFECT RmEffect[MAX_CHAR_EFFECT] = {0,};
	int iCount = pChar->GetEffectHandler().RemoveByActionCommand(iAction, RmEffect);

	if(RemoveEffectList(pChar, iCount, RmEffect))
	{
		
	}
	return true;
}

//// 아이템 장착 변경에 의하여 이팩트가 리스트에서 빠져야 하는 경우

bool CPCMain::RemoveEffectByItemChange(CCharacter *pChar, UINT8 iChangedSlot, ITEM_KIND CurrKind)
{
	EFFECT RmEffect[MAX_CHAR_EFFECT] = {0,};
	int iCount = pChar->GetEffectHandler().RemoveByItemChange(iChangedSlot, CurrKind, RmEffect);

	if(RemoveEffectList(pChar, iCount, RmEffect))
	{

	}
	return true;
}

bool CPCMain::RemoveEffect(LPVOID lpData,UINT64 /*uiTimerID*/, LPVOID lpExtraData)
{

	UINT32 iEffInstanceID = (UINT32)lpData; // Effect Instance ID

	PTIMER_ENTRY pTimer = (PTIMER_ENTRY)lpExtraData;

#ifdef _DEBUG
	DebugPrint("::ReEffect %d\n", iEffInstanceID);
#endif

	if(!pTimer || !iEffInstanceID) return false;

	// Target
	CLASS_ID ClassID ;
	INSTANCE_ID iInstanceID;
	CCharacter *pChar = NULL;

	GetLocalID(pTimer->guidOwnerID, ClassID, iInstanceID);

	if( CLASS_ID_AVATAR == ClassID )
		pChar = GetPCMgr()->Find(iInstanceID);
	else
		pChar = GetMobManager2()->Find(iInstanceID)	;

	CLTAutoPtr<CCharacter> apPC2(pChar);
	if(!pChar) return false;

	// Effect
	EFFECT *pEff = pChar->GetEffectHandler().GetEffect(iEffInstanceID);
	if(!pEff) return false;

	CEffectInfo *pEffectInfo = GetEffectManager()->GetEffectInfo(pEff->iEffectID);
	if(!pEffectInfo) return false;

	RemoveEffectList(pChar,1, pEff);
	pChar->GetEffectHandler().RemoveEffect(iEffInstanceID);


	return true;
}

bool CPCMain::RemoveEffectList(CCharacter *pChar, int iNumOfEff, EFFECT RmEffect[])
{

	int iNumOfEffect = 0;
	unsigned int iEffectInstanceID[MAX_CHAR_EFFECT];
	CEffectInfo *pEffectInfo ;
	for(int i=0; i< iNumOfEff; ++ i)
	{
		pEffectInfo = GetEffectManager()->GetInfo(RmEffect[i].iEffectID);
		if(pEffectInfo)
		{
			// 가지고 있는 이팩트 리스트에서 제거 

			if(pEffectInfo->m_Type == EFFECT_KIND_KEEP )
			{

				// 이팩트 실행 이벤트 예약 지우기
				UINT64 iTimerKey = GENERATE_TIMER_KEY(pChar->GetID(), TIMER_KEY_EFFECT, pEffectInfo->m_EffectID);
				if(GetTimerQueue()->KillTimer(iTimerKey))
				{
				
				}

				// 이팩트 소멸 이벤트 예약 지우기
				iTimerKey = GENERATE_TIMER_KEY(pChar->GetID(),TIMER_KEY_EFFECT_REMOVE, pEffectInfo->m_EffectID);
				GetTimerQueue()->KillTimer(iTimerKey); 


				// Effect 값 복구.
				if(pEffectInfo->m_bRestoration && RmEffect[i].iEnabled > 0)
				{
					if(pEffectInfo->m_EffectType == EFFECT_TYPE_STATUS)
					{
						STATUS_CMD tStatusCommand = 
						{	
							pEffectInfo->m_EffectSubType, 
								-(pEffectInfo->m_iEffectParam[0] + pEffectInfo->m_iEffectParam[1] * RmEffect[i].iEffectLv )
						};
						pChar->EffectStatus(&tStatusCommand, 1);

					}
					else if(pEffectInfo->m_EffectType == EFFECT_TYPE_SKILL && pChar->IsPC())
					{
						int iSkillID = pEffectInfo->m_EffectSubType;
						int iSkillEffLv = pEffectInfo->m_iEffectParam[0];
						CPC* pPC = (CPC*)pChar;
						CSkill* pSkill = pPC->GetSkill(iSkillID);
						if(pSkill)
						{
							CSkillInfo* pSkillInfo = GetSkillMgr()->GetSkillInfo(iSkillID);
							if(pSkillInfo)
							{
								if(pSkill->IsLearn() && pSkillInfo->CheckActiveType(ACTIVE_PASSIVE))
								{
									// 기존 이팩트 제거.
									RemoveEffectByEffectID(pPC, pSkillInfo->m_iTotalSelfEffect, pSkillInfo->m_SelfEffectList);
#ifdef __ADD_SKILLLEVELUP_USING_ELY
									ResetPassiveSkillStatus(pPC, pSkill->GetCurrLv(), pSkillInfo->m_iTotalStatusCnt, pSkillInfo->m_StatusList);
#endif
									pSkill->SetEffLv(pSkill->GetEffLv() - iSkillEffLv);
									UsePassiveSkill(pPC, pSkill);
								}
								else
								{
									pSkill->SetEffLv(pSkill->GetEffLv() - iSkillEffLv);
								}

								if(pSkill->IsLearn())
								{
									CHAR_SKILL tSkill = {0,};
									pSkill->MakeData(tSkill);
									SendPacket_SKILL_SC_INFOS(pPC, tSkill);
								}
							}
						}
					}
					else if(pEffectInfo->m_EffectType == EFFECT_TYPE_AURA)
					{
						CPC* pPC = (CPC*)pChar;
						if(pPC->IsPC() && pPC->GetTeamID() > 0 )
						{
							CTeam* pTeam = GetTeamMgr()->Find(pPC->GetTeamID());
							if(pTeam)
							{
								// 내오라이팩트에 의해서 생긴 Effect 지우기
								RemoveAuraChildEffectInParty((CPC*)pPC, pEffectInfo->m_EffectID);
							}

						}
					}
				}


				// 지울 패킷 데이타 
				iEffectInstanceID[iNumOfEffect] = RmEffect[i].iInstanceID ;

				// 지울 데이타 디비 갱신 패킷.
				if(pEffectInfo->m_bKeep && pChar->IsPC())
					SendPacket_EFFECT_SD_DEL((CPC*)pChar, 1, &RmEffect[iNumOfEffect]);

				++iNumOfEffect;
			}
		}
	}

	// effect 정보
	if(iNumOfEffect > 0)
	{
		SendEffectRemove(pChar, iNumOfEffect, iEffectInstanceID);
		SendPacketForEffect(pChar);
	}

	return true;
}

// 이팩트값을 무효처리 해야 하는 경우.
// 아이템 장착 변경에 의하여 적용되어있는 이팩트 값이 적용되지 않아야는 경우.
// 적용이팩트 리스트에는 있으면서 값만 적용되지 않는경우이다.
bool CPCMain::DisableEffectByActionChange(CCharacter *pChar, UINT64 iAction)
{
	EFFECT RmEffect[MAX_CHAR_EFFECT] = {0,};
	int iCount = pChar->GetEffectHandler().DisableEffectByActionCommand(iAction, RmEffect);

	if(DisableEffectList(pChar, iCount, RmEffect))
	{

	}
	return true;
}

// 이팩트값을 무효처리 해야 하는 경우
// 액션 변경에 의하여  적용되어있는 이팩트 값이 적용되지 않아야는 경우
// 적용이팩트 리스트에는 있으면 값만 적용되지 않는경우이다.

bool CPCMain::DisableEffectByItemChange(CCharacter *pChar, UINT8 iChangedSlot, ITEM_KIND CurrKind)
{
	EFFECT RmEffect[MAX_CHAR_EFFECT] = {0,};
	if(iChangedSlot == 	EQUIP_SLOT_WEAPON2) iChangedSlot = EQUIP_SLOT_WEAPON1;
	if(iChangedSlot == 	EQUIP_SLOT_BUCKLER2) iChangedSlot = EQUIP_SLOT_BUCKLER1;

	int iCount = pChar->GetEffectHandler().DisableEffectByItemChange(iChangedSlot, CurrKind, RmEffect);

	if(DisableEffectList(pChar, iCount, RmEffect))
	{


	}
	return true;
}

bool CPCMain::DisableEffectList(CCharacter *pChar, int iCount, EFFECT RmEffect[])
{
	// 실제 값적용된 것들 무효화 시킨다. 
	int iNumOfEffect = 0;
	CEffectInfo *pEffectInfo = NULL;
	for(int i=0; i< iCount; ++ i)
	{
		pEffectInfo = GetEffectManager()->GetInfo(RmEffect[i].iEffectID);
		if(pEffectInfo)
		{
				// Effect 값 복구.
			if(pEffectInfo->m_bRestoration && RmEffect[i].iEnabled<1)
			{

				STATUS_CMD tStatusCommand = 
				{	
					pEffectInfo->m_EffectSubType, 
					-(pEffectInfo->m_iEffectParam[0] + pEffectInfo->m_iEffectParam[1] * RmEffect[i].iEffectLv )
				};
				pChar->EffectStatus(&tStatusCommand, 1);
			}

			// 지울 패킷 데이타 
			++iNumOfEffect;
		}

	}

	if(iNumOfEffect > 0)
	{
		SendPacketForEffect(pChar);
	}

	return true;
}

// 이팩트값을 무효처리 해야 하는 경우.
// 아이템 장착 변경에 의하여 적용되어있는 이팩트 값이 적용되지 않아야는 경우.
// 적용이팩트 리스트에는 있으면서 값만 적용되지 않는경우이다.
bool CPCMain::EnableEffectByActionChange(CCharacter *pChar, UINT64 iAction)
{
	EFFECT RmEffect[MAX_CHAR_EFFECT]={0,};

	CEffectInfo *pEffectInfo ;
	int iTotalResult = 0;
	CEffectHandler &rEffectHandler = pChar->GetEffectHandler();
	CHAR_EFFECT_LIST::iterator pos = rEffectHandler.m_EffectList.begin();
	CHAR_EFFECT_LIST::iterator end = rEffectHandler.m_EffectList.end();
	while(pos != end)
	{
		EFFECT *pEffect= (*pos).second;
		if(pEffect && pEffect->iEnabled < 1) // Enable
		{
			pEffectInfo = GetEffectManager()->GetEffectInfo(pEffect->iEffectID);
			if(pEffectInfo)
			{
				// 활성화 시킬 조건
				if( pEffectInfo->CheckEnableAction(iAction) && 
					pChar->CheckItemKind(pEffectInfo->m_EnableItemKind.EquipKind, pEffectInfo->m_EnableItemKind.EquipType))
				{
					pEffect->iEnabled ++;
					RmEffect[iTotalResult]		 = *pEffect;
					iTotalResult ++;
				}
			}
		}
		++pos;
	}

	int iCount = iTotalResult;
	if(EnableEffectList(pChar, iCount, RmEffect))
	{

	}
	return true;
}

// 이팩트값을 무효처리 해야 하는 경우
// 액션 변경에 의하여  적용되어있는 이팩트 값이 적용되지 않아야는 경우
// 적용이팩트 리스트에는 있으면 값만 적용되지 않는경우이다.
bool CPCMain::EnableEffectByItemChange(CCharacter *pChar, UINT8 iChangedSlot, ITEM_KIND CurrKind)
{
	EFFECT RmEffect[MAX_CHAR_EFFECT] = {0,};

	if(iChangedSlot == 	EQUIP_SLOT_WEAPON2) iChangedSlot = EQUIP_SLOT_WEAPON1;
	if(iChangedSlot == 	EQUIP_SLOT_BUCKLER2) iChangedSlot = EQUIP_SLOT_BUCKLER1;

	CEffectInfo *pEffectInfo ;
	int iTotalResult = 0;
	CEffectHandler &rEffectHandler = pChar->GetEffectHandler();
	CHAR_EFFECT_LIST::iterator pos = rEffectHandler.m_EffectList.begin();
	CHAR_EFFECT_LIST::iterator end = rEffectHandler.m_EffectList.end();
	while(pos != end)
	{
		EFFECT *pEffect= (*pos).second;
		if(pEffect)
		{
			pEffectInfo = GetEffectManager()->GetEffectInfo(pEffect->iEffectID);
			if(pEffectInfo && pEffect->iEnabled < 1)
			{
				// 유효화 시킬 조건
				if( (pEffectInfo->m_EnableItemKind.EquipType && (pEffectInfo->m_EnableItemKind.EquipType == iChangedSlot)) &&
					(pEffectInfo->m_EnableItemKind.EquipKind && (pEffectInfo->m_EnableItemKind.EquipKind == CurrKind)) &&
					(pChar->CheckAction(pEffectInfo->m_EnableAction.Other)))
				{
					pEffect->iEnabled ++;
					RmEffect[iTotalResult]	 = *pEffect;
					iTotalResult++;
				}
			}
		}
		++pos;
	}

	int iCount = iTotalResult;
	if(EnableEffectList(pChar, iCount, RmEffect))
	{

	}
	return true;
}



bool CPCMain::EnableEffectList(CCharacter *pChar, int iCount, EFFECT EffectList[])
{

	// 실제 값적용된 것들 유효화 시킨다. 
	int iNumOfEffect = 0;
	CEffectInfo *pEffectInfo ;
	for(int i=0; i< iCount; ++ i)
	{
		pEffectInfo = GetEffectManager()->GetInfo(EffectList[i].iEffectID);
		if(pEffectInfo)
		{
			// Effect 값 복구.
			if( EffectList[i].iEnabled>0 && pEffectInfo->m_iEffectDelayTime == 0)
			//if( EffectList[i].iEnabled>0 && pEffectInfo->m_iEffectStartDelayTime == 0)
			{
				int iValue = pEffectInfo->m_iEffectParam[0] + pEffectInfo->m_iEffectParam[1] * EffectList[i].iEffectLv;
				STATUS_CMD tStatusCommand = { pEffectInfo->m_EffectSubType, iValue };
				pChar->EffectStatus(&tStatusCommand, 1);
			}
			// 지울 패킷 데이타 
			++iNumOfEffect;
		}

	}

	// effect 정보
	if(iNumOfEffect > 0)
	{
		SendPacketForEffect(pChar);
	}

	return true;
}

void CPCMain::SetCasting(CCharacter *pChar, int iEffectLv, CMotionInfo *pMotionInfo, TIMER_CALLBACK fn)
{
	// 2006.11.23 dhpark PC에 정보를 저장하고 콜백함수에서 사용하게 합니다.
	pChar->GetCastingHandler()->SetCastingFunc(fn, pMotionInfo, iEffectLv);

	for(int i=0; i<pMotionInfo->m_iTotalEffectInfo; ++i )
	{
		if(pMotionInfo->m_EffectInfo[i].iSelfEffectID > 0 || pMotionInfo->m_EffectInfo[i].iTargetEffectID > 0)
		{
			// 즉시실행인경우 바로 실행
			if(pMotionInfo->m_EffectInfo[i].iDelay == 0)
			{
				// 바로 실행
				TIMER_ENTRY Timer;
				Timer.guidOwnerID = pChar->GetGUID();
				Timer.charID = pChar->GetCharID();
				Timer.lpData = pMotionInfo;
				fn(&pMotionInfo->m_EffectInfo[i],0, &Timer);
			}
			else
			{
				pChar->GetCastingHandler()->SetCastingDelay(pMotionInfo->m_iEffectStartDelay, pMotionInfo->m_EffectInfo[i]);
			}

		}
	}
}


int CPCMain::CastingDelayedStart(CCharacter *pChar)
{
	CCastingHandler *pCastingHandler = pChar->GetCastingHandler();
	int i=0;
	DWORD iCurrTime = GetTickCount();
	DWORD iCheckTime = pCastingHandler->GetDelayedStartTime(i);

	int nCount = MAX_SKILL_EFFECT_REPEAT;
	TIMER_CALLBACK fn = pCastingHandler->GetFunc();
	CMotionInfo* pMotionInfo = pCastingHandler->GetMotionInfo();
	
	int iTotalCount = pCastingHandler->GetTotalCount();
	while(i < iTotalCount)
	{
		if(!pMotionInfo)
		{
			TCHAR szError[1000] = {0,};
			sprintf(szError, "if(!pMotionInfo) %d %s %d %d\n", pChar->GetID(), pChar->GetName(), i,  iTotalCount);
			SC_ERROR(szError);
			return 0;
		}

		if(!fn)
		{
			TCHAR szError[1000] = {0,};
			sprintf(szError, "if(!fn) %d %s %d %d %d \n", pChar->GetID(), pChar->GetName(), i,  iTotalCount, pMotionInfo->m_iMotionID );
			SC_ERROR(szError);
			return 0;
		}

		if(--nCount <0) break;

		iCheckTime = pCastingHandler->GetDelayedStartTime(i);

		// 캐스팅 타임이 완료된놈 체크
#ifdef _DEBUG
		//if(pChar->IsPC())
		//	DebugPrint("Casting Checking .. %s %d %d",pChar->GetName(),iCurrTime, iCheckTime );
#endif

		if(iCurrTime > iCheckTime)
		{
#ifdef _DEBUG
			//if(pChar->IsPC())
			//	DebugPrint("  [ %d %d ]",iCurrTime, iCheckTime );
#endif


			//fn = pCastingHandler->GetFunc();
			//CMotionInfo* pMotionInfo = pCastingHandler->GetMotionInfo();
			CMotionInfo::MOTION_EFFECT* pMotionEffect = pCastingHandler->GetMotionEffect(i);
		
//#if 1
//			if(pMotionInfo->m_iMotionID == 23613)
//			{
//				DebugPrint("time [%d/%d] name [%s] loop [%d],total[%d],pos[%d], delay[%d]\n ", iCurrTime, iCheckTime, pChar->GetName(),pMotionInfo->m_bLoop, iTotalCount,i, pMotionEffect->iDelay);
//			}
//#endif
			// 바로 실행
			TIMER_ENTRY Timer;
			Timer.guidOwnerID = pChar->GetGUID();
			Timer.charID = pChar->GetCharID();
			Timer.lpData = pMotionInfo;
			fn(pMotionEffect,0, &Timer);

			// 앞으로 땡겨준다.
			if(pMotionInfo->m_bLoop)
			{
				pCastingHandler->SetStartTime(i,pCastingHandler->GetDelayedStartTime(iTotalCount-1) + (pMotionEffect->iDelay * 100));
			}
			else
			{
				pCastingHandler->RemoveCastingDelay(i);
				iTotalCount = pCastingHandler->GetTotalCount();
				continue;
			}

		}
#ifdef _DEBUG
		//if(pChar->IsPC())
		//	DebugPrint("\n");
#endif
		++i;
	}

	return 0;
}

void CPCMain::SendPacket_EFFECT_SD_SET(CPC* pPC, int iNumOfEffect, EFFECT_DATA EffectData[]) // UPDATE & ADD
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(EFFECT_SD_SET);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(iNumOfEffect);
	pMsg->PushBack(EffectData, sizeof(EFFECT_DATA)*iNumOfEffect);
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
	return;
}
void CPCMain::SendPacket_EFFECT_SD_DEL(CPC* pPC, int iNumOfEffect, EFFECT EffectData[]) // UPDATE & ADD
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(EFFECT_SD_DEL);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(iNumOfEffect);
	pMsg->PushBack(EffectData->iEffectID);
	pMsg->PushBack(EffectData->iEffectLv);
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
	return;
}

void CPCMain::SendEffectInfo(GU_ID iCaster, CCharacter *pChar,  unsigned short  iNumofEffect, EFFECT_DATA EffectData[] )
{
	// add by zjp 2008-08-25
	//DebugPrint("(%I64u SendEffectList\r\n", g_RunCounts);

	CPacketComposer packet(EFFECT_SC_INFOS);
	packet << pChar->GetGUID();
	packet << iNumofEffect;
	packet.PushBack( EffectData, sizeof(EFFECT_DATA)*iNumofEffect);
	if(pChar->IsPC())
		SENDPACKET2(pChar, packet);
	SendPacketToAroundRegions(pChar,packet,pChar->GetID());
}

void CPCMain::SendEffectRemove(CCharacter *pChar, unsigned short iNumofEffect, unsigned int iEffectInstanceID[] )
{
	// add by zjp 2008-08-25
	//DebugPrint("(%I64u SendEffectRemove\r\n", g_RunCounts);

	CPacketComposer packet(EFFECT_SC_DEL);
	packet << pChar->GetGUID();
	packet << (unsigned short) iNumofEffect;
	packet.PushBack(iEffectInstanceID, sizeof(iEffectInstanceID)*iNumofEffect);
	SENDPACKET2(pChar, packet);
	SendPacketToAroundRegions(pChar,packet,pChar->GetID());;
}

void CPCMain::SendEffectList(CPC *pPC)
{
	// add by zjp 2008-08-25
	//DebugPrint("(%I64u SendEffectList\r\n", g_RunCounts);

	if(pPC)
	{
		CPacketComposer packet(EFFECT_SC_INFOS);
		packet << pPC->GetGUID();
		if(MakeEffectPacket(pPC, packet) > 0)
		{
			SENDPACKET2(pPC, packet);

			SendPacketForEffect(pPC); // stat
		}
		
	}
}


// 몹소환
//	- 몹의 방향은 시전자와 동일한 방향으로, 위치는 타겟위치로
//  - 시전자가 뽑을수 있는 최대 갯수는 10개로 제한
//  - 10개가 넘을시 시전 불가

bool	CPCMain::OnEffectForMobType	(CCharacter* pChar,CCharacter* pTarget, CEffectInfo *pInfo, int iEffectLv)
{
	if(!pChar) return false; // 시전자가 없을시 사용불가

	int	iMobID = pInfo->m_iEffectParam[0];
	int iMinMob = pInfo->m_iEffectParam[1];
	int iMaxMob = pInfo->m_iEffectParam[2];

	if(iMinMob < 1 ) iMinMob = 1;
	if(iMaxMob > MAX_MOB_ARRANGED_PER_CHAR ) iMaxMob = MAX_MOB_ARRANGED_PER_CHAR;
	if(iMinMob > iMaxMob ) iMinMob = iMaxMob;

	int iMobCount = GetRandom(iMaxMob - iMinMob + 1) + iMinMob;

	// 시전자의 현재 몹소환 최대갯수를 넘었는지 체크
	int iRemainCount = MAX_MOB_ARRANGED_PER_CHAR - pChar->GetMobCount();

	iMobCount = min(iMobCount, iRemainCount);

	// 생성 시작
	for(int i = 0; i < iMobCount; i++ )
	{
		CMonster* pMOB = GetMobManager2()->CreateMOB(iMobID, -1, pTarget->GetStageID(), pTarget->GetMapGroupID(), pTarget->GetPosX(), pTarget->GetPosY(), pTarget->GetIndunID(), pChar->GetFacing());

		if(!pMOB) return true;

		// 본인이 뽑은 몹 정보 기록
		if(!pChar->AddMob(pMOB->GetID())) return true;

		// 몹소유자 세팅
		pMOB->SetOwner(pChar);

		// 
		if(pChar->IsPC())
		{
			STATUS_CHANGE tStatPack1 = {STATUS_MOB_COUNT, pChar->GetMobCount()};
			SendUpdateStat(pChar,1,&tStatPack1);
		}
	}

	return true;
}

// Target(PC/Mob)을 Char위치로 순간 소환(이동)

bool CPCMain::RecallToCaster	(CCharacter* pChar,CCharacter* pTarget)
{
	if(!pChar || !pTarget) return false; // 시전자가 없을시 사용불가
	
	//
	pTarget->Synch(pChar->GetPosX(), pChar->GetPosY());

	return true;
}

// 연인소환
bool CPCMain::OnEffectForWeddingType (CCharacter* pTarget, CEffectInfo *pInfo, int iEffectLv)
{
	if(!pTarget->IsPC()) return false;

	// 상태 검사(Rcv)
	if(!((CPC*)pTarget)->CheckDoing(DOING_PLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "OnEffectForWeddingType() -- if(!((CPC*)pTarget)->CheckDoing(DOING_PLAY)) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", ((CPC*)pTarget)->GetName(), ((CPC*)pTarget)->GetCharID(), ((CPC*)pTarget)->GetDoing());
		SC_ERROR(szError);

		SendPacket_WEDDING_SC_SUMMON_REQUEST_ERR((CPC*)pTarget, 5208153);
		return false;
	}

	if(((CPC*)pTarget)->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "OnEffectForWeddingType() -- if(((CPC*)pTarget)->IsDead()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", ((CPC*)pTarget)->GetName(), ((CPC*)pTarget)->GetCharID());
		SC_ERROR(szError);

		SendPacket_WEDDING_SC_SUMMON_REQUEST_ERR((CPC*)pTarget, 5208153);
		return false;
	}


	// 맵그룹타입검사(Act)
	if(!CheckMapGroupType(((CPC*)pTarget)->GetStageID(), ((CPC*)pTarget)->GetMapGroupID(), GROUP_TYPE_SUMMON, ((CPC*)pTarget)->GetIndunID()))
	{
		char szError[512] = {0,};
		sprintf(szError, "OnEffectForWeddingType() -- if(!CheckMapGroupType(GROUP_TYPE_SUMMON)) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", ((CPC*)pTarget)->GetName(), ((CPC*)pTarget)->GetCharID(), ((CPC*)pTarget)->GetDoing());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID 10020003 : 소환을 시도할수없는 맵입니다.
		SendPacket_WEDDING_SC_SUMMON_REQUEST_ERR((CPC*)pTarget, 10020003);
		return false; 
	}



	CPC* pPartPC = GetPCMgr()->FindByCharID(((CPC*)pTarget)->GetWedding()->GetPartCharID());
	CLTAutoPtr<CPC> apPartPC(pPartPC);

	if(pPartPC)
	{
		// 상태 검사(Rcv)
		if(!pPartPC->CheckDoing(DOING_PLAY))
		{
			char szError[512] = {0,};
			sprintf(szError, "OnEffectForWeddingType() -- if(!pPartPC->CheckDoing(DOING_PLAY)) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPartPC->GetName(), pPartPC->GetCharID(), pPartPC->GetDoing());
			SC_ERROR(szError);

			SendPacket_WEDDING_SC_SUMMON_REQUEST_ERR((CPC*)pTarget, 5208153);
			return false;
		}


		if(pPartPC->IsDead())
		{
			char szError[512] = {0,};
			sprintf(szError, "OnEffectForWeddingType -- if(pPartPC->IsDead()) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d]\n", pPartPC->GetName(), pPartPC->GetCharID());
			SC_ERROR(szError);

			SendPacket_WEDDING_SC_SUMMON_REQUEST_ERR((CPC*)pTarget, 5208153);
			return false;
		}

		pPartPC->GetWedding()->SetEffectID(pInfo->m_EffectID);
		SendPacket_WEDDING_SC_SUMMON_REQUEST(pPartPC);
	}
	else
	{
		SendPacket_WEDDING_SC_SUMMON_REQUEST_ERR((CPC*)pTarget, 10020005);
		return false;
	}

	return true;
}

