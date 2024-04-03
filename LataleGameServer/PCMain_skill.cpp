#include "StdAfx.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"
#include "LataleGameServerDefines.h"

#include "../LataleGameLogic/Skill.h"
#include "../LataleGameLogic/Motion.h"
#include "../LataleGameLogic/PCSkill.h"
#include "../LataleGameLogic/SkillManager.h"
#include "../LataleGameLogic/MotionManager.h"
#include "../LataleGameLogic/CreateAvatarInfoManager.h"
#include "../LataleGameLogic/Localize.h"
#include "../LataleGameLogic/ItemMixManager.h"

#include "Object_List.h"
#include "BattleSystem.h"


#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

struct IsLessDistance
{
	static int s_iPosX;
	static int s_iPosY;

	static bool compare(CCharacter* pObj1, CCharacter* pObj2)
	{
		int iDiffX1, iDiffY1, iDiffX2, iDiffY2;

		iDiffX1 = s_iPosX - pObj1->GetPosX();
		iDiffY1 = s_iPosY - pObj1->GetPosY();

		iDiffX2 = s_iPosX - pObj2->GetPosX();
		iDiffY2 = s_iPosY - pObj2->GetPosY();

		if( (iDiffX1 * iDiffX1 + iDiffY1 * iDiffY1) < (iDiffX2 * iDiffX2 + iDiffY2 * iDiffY2) )
			return true;

		return false;
	}
};

int IsLessDistance::s_iPosX = 0;
int IsLessDistance::s_iPosY = 0;


void CheckTargetCount2(CCharacter* pPC, int iTargetMaxCount,COBJECT_LIST<CCharacter*>& vBeAttackedObj, COBJECT_LIST<CCharacter*>& vApplyBeAttackedObj)
{
	vApplyBeAttackedObj.clear();

	if(vBeAttackedObj.empty())
		return;

	if(vBeAttackedObj.size() <= iTargetMaxCount)
	{
		vApplyBeAttackedObj.copy(vBeAttackedObj.GetBufferPtr(), vBeAttackedObj.size());
	}
	else
	{
		IsLessDistance::s_iPosX = pPC->GetPosX();
		IsLessDistance::s_iPosY = pPC->GetPosY();

		sort(vBeAttackedObj.GetBufferPtr(), vBeAttackedObj.GetBufferPtr() + vBeAttackedObj.size(), IsLessDistance::compare);
		vApplyBeAttackedObj.copy(vBeAttackedObj.GetBufferPtr(), iTargetMaxCount);
	}
}

CSkill* CPCMain::AddSkill(CPC *pPC, CSkillInfo *pSkillInfo)
{
	if(!pSkillInfo) return NULL;

	CSkill *pSkill =pPC->GetSkill(pSkillInfo->m_iSkillID);
	if(pSkill)
	{
		if(pSkill->IsLearn()) return pSkill; // ÀÌ¹Ì ¹è¿ü´Âµ¥ ¶Ç¹è¿ì·ÁÇÏ´Â °æ¿ìµµ ¼º°øÀ¸·Î ÆÇ´Ü. ¸¸¾à ½ÇÆÐ·Î Ã³¸®ÇØ¾ß ÇÑ´Ù¸é ¾Õ´Ü¿¡¼­ Require µ¥ÀÌÅ¸¸¦ ³Ö¾î¾ß ÇÑ´Ù.
		pSkill->Learn(pSkillInfo->m_iSkillID,pSkillInfo->m_iBaseSlv,pPC->GetNextSkillNo());
	}
	else
	{
		pSkill = new CSkill;
		if(!pSkill) return NULL;
		pSkill->Learn(pSkillInfo->m_iSkillID,pSkillInfo->m_iBaseSlv,pPC->GetNextSkillNo());

		if(!pPC->AddSkillList(pSkill))
		{
			SAFE_DELETE(pSkill);
			return NULL;
		}

		// ½ºÅ³ ¾÷±×·¹ÀÌµå °ü·Ã ·Î±×
		TCHAR szETC[MAX_PATH];
		_stprintf(szETC,"ADD :ID=[%d] BaseLv=[%d] CurLv=[%d] Ely=[%I64u]",
			pSkill->GetID(),pSkill->GetBaseLv(),pSkill->GetCurrLv(),pPC->GetMoney());
		Log_Char_Etc(pPC,COSPPacket4Log::LOG_CHAR_ETC::SKILLUP,szETC,0);
	}

	// Passive ½ºÅ³ Effect ¹ßµ¿
	if(pSkillInfo->CheckActiveType(ACTIVE_PASSIVE))
	{
		UsePassiveSkill(pPC, pSkill);
	}

	return pSkill;
}

bool CPCMain::AddSkill(CPC *pPC, int iSkillID )
{
	if(!pPC) return false;

	CSkillInfo *pSkillInfo = GetSkillMgr()->GetSkillInfo(iSkillID);
	if(!pSkillInfo) return false;

	CSkill* pSkill = AddSkill(pPC, pSkillInfo);
	if(!pSkill)
	{
		return false;
	}
	//CSkill *pSkill =pPC->GetSkill(iSkillID);
	//if(pSkill)
	//{
	//	if(pSkill->IsLearn()) return true; // ÀÌ¹Ì ¹è¿ü´Âµ¥ ¶Ç¹è¿ì·ÁÇÏ´Â °æ¿ìµµ ¼º°øÀ¸·Î ÆÇ´Ü. ¸¸¾à ½ÇÆÐ·Î Ã³¸®ÇØ¾ß ÇÑ´Ù¸é ¾Õ´Ü¿¡¼­ Require µ¥ÀÌÅ¸¸¦ ³Ö¾î¾ß ÇÑ´Ù.
	//	pSkill->Learn(iSkillID,pSkillInfo->m_iBaseSlv,pPC->GetNextSkillNo());
	//}
	//else
	//{
	//	pSkill = new CSkill;
	//	if(!pSkill) return false;
	//	pSkill->Learn(iSkillID,pSkillInfo->m_iBaseSlv,pPC->GetNextSkillNo());

	//	if(!pPC->AddSkillList(pSkill))
	//	{
	//		SAFE_DELETE(pSkill);
	//		return false;
	//	}

	//	// ½ºÅ³ ¾÷±×·¹ÀÌµå °ü·Ã ·Î±×
	//	TCHAR szETC[MAX_PATH];
	//	_stprintf(szETC,"ADD :ID=[%d] BaseLv=[%d] CurLv=[%d] Ely=[%I64u]",
	//		pSkill->GetID(),pSkill->GetBaseLv(),pSkill->GetCurrLv(),pPC->GetMoney());
	//	Log_Char_Etc(pPC,COSPPacket4Log::LOG_CHAR_ETC::SKILLUP,szETC,0);
	//}

	//// Passive ½ºÅ³ Effect ¹ßµ¿
	//if(pSkillInfo->CheckActiveType(ACTIVE_PASSIVE))
	//{
	//	UsePassiveSkill(pPC, pSkill);
	//}

	// Packet º¸³»±â
	CHAR_SKILL tSkill = {0,};
	pSkill->MakeData(tSkill);

	// DB °»½ÅMsg º¸³»±â
	if(	SendPacket_SKILL_SD_ADD(pPC, pSkillInfo, &tSkill))
	{
		SendPacket_SKILL_SC_INFOS(pPC, tSkill);
	}
	else
	{
		pSkill->SetLearn(false);
		TCHAR szError[500] = {0,};
		sprintf(szError, "Skill Add Fail Char [%s,%d] %d %d %d %d\n", pPC->GetName(), pPC->GetCharID(), pSkill->GetBaseLv(), pSkill->GetCurrLv(), pSkill->GetEffLv(), pSkill->GetNo() );
		SC_ERROR(szError);
		return false;
	}

	return true;
}

//////////////////////////////////////////////////////////////////////////
// ·¾¾÷ÀÌ ¾Æ´Ñ ¿ÜºÎ¿µÇâ¿¡ ÀÇÇÏ¿© ½ºÅ³ Æ÷ÀÎÆ® È®ÀåÇÏ±â
//
void CPCMain::ExtendSkillPoint(CPC* pPC, int iAdditionalPoint)
{
	if(!pPC) return ;
	int iRemainPoint = pPC->GetSkillPoint() + iAdditionalPoint;
	pPC->SetExtendSkillPoint(pPC->GetExtendSkillPoint() + iAdditionalPoint);
	pPC->SetSkillPoint(iRemainPoint);

	// DB¿¡ °»½Å ½ÃÅ°±â
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return ;

	pMsg->Init(SKILL_SD_EXTEND_POINT);
	*pMsg << pPC->GetCharID();
	*pMsg << pPC->GetSkillPoint();
	*pMsg << pPC->GetExtendSkillPoint();

	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		/** Logging */
		return ;
	}
}

//////////////////////////////////////////////////////////////////////////
// ½ºÅ³·¹º§ ¿Ã¸®±â
//
bool CPCMain::UpgradeSkill(CPC *pPC, int iSkillID)
{
	if(!pPC) return false;
	
	// ¿ä±¸½ºÅÝ Ã¼Å©
	CSkillInfo* pSkillInfo = GetSkillMgr()->GetSkillInfo(iSkillID);
	if(!pSkillInfo) return false;

	CSkill* pSkill = pPC->GetSkill(iSkillID);
	if(!pSkill) return false;
	if(!pSkill->IsLearn()) return false;

	if(pPC->CheckRequireStat(pSkillInfo->m_UpRequireStatInfo, MAX_SKILL_UP_REQUIRE ,pSkill->GetBaseLv()))
	{
		int nPreviousLv = pSkill->GetCurrLv();
#ifdef __ADD_SKILLLEVELUP_USING_ELY
		// ¿¤¸®¼Ò¸ðÃ³¸®
		INT64 iRemainEly = 0;
		if(pSkillInfo->m_iUpConsumption_Ely >= 0 && pSkillInfo->m_iUpConsumption_SlvEly >= 0)
		{
			if(0 < pSkillInfo->m_iUpConsumption_Ely || 0 < pSkillInfo->m_iUpConsumption_SlvEly)
				iRemainEly = pPC->GetMoney() - (pSkillInfo->m_iUpConsumption_Ely + (pSkillInfo->m_iUpConsumption_SlvEly * nPreviousLv));
			if(UNSAFE_ELY(iRemainEly))			// 2008/01/25 by Hoony0109 - ¿¤¸® °ËÁõ.
			{
				char szError[512] = {0,};
				sprintf(szError, "CPCMain::UpgradeSkill() -- if(UNSAFE_ELY(iRemainEly)) \n");
				SC_ERROR(szError);
				sprintf(szError, "    CharName = %s[%d], byGType = %d, iRemainEly = %d \n", pPC->GetName(), pPC->GetCharID(), iRemainEly);
				SC_ERROR(szError);
				return false;
			}
		}
#endif

		if(pPC->UpgradeSkill(iSkillID))
		{
#ifdef __ADD_SKILLLEVELUP_USING_ELY
			if(pSkillInfo->m_iUpConsumption_Ely >= 0 && pSkillInfo->m_iUpConsumption_SlvEly >= 0)
			{
				if(0 < pSkillInfo->m_iUpConsumption_Ely || 0 < pSkillInfo->m_iUpConsumption_SlvEly)
				{
					pPC->SetMoney(iRemainEly);

					// Ely µ¿±âÈ­
					STATUS_CHANGE_EX tStatPack = {STATUS_EX_ELY,pPC->GetMoney()};
					CPCMain::SendUpdateStatEx(pPC,1,&tStatPack);
				}
			}
#endif
			// ½ºÅ³ ¾÷±×·¹ÀÌµå °ü·Ã ·Î±×
			TCHAR szETC[MAX_PATH];
			_stprintf(szETC,"UPGRADE : ID=[%d] BaseLv=[%d] CurLv=[%d] Ely=[%I64u]",
				pSkill->GetID(),pSkill->GetBaseLv(),pSkill->GetCurrLv(),pPC->GetMoney());
			Log_Char_Etc(pPC,COSPPacket4Log::LOG_CHAR_ETC::SKILLUP,szETC,0);

			// ÆÐ½Ãºê ½ºÅ³ÀÎ °æ¿ì
			if(pSkillInfo->CheckActiveType(ACTIVE_PASSIVE))
			{
				// ±âÁ¸ ÀÌÆÑÆ® Á¦°Å.
				RemoveEffectByEffectID(pPC, pSkillInfo->m_iTotalSelfEffect, pSkillInfo->m_SelfEffectList);
#ifdef __ADD_SKILLLEVELUP_USING_ELY
				ResetPassiveSkillStatus(pPC, nPreviousLv, pSkillInfo->m_iTotalStatusCnt, pSkillInfo->m_StatusList);
#endif
				// ½Å±Ô ÆÐ½Ãºê ½ºÅ³ ¹ßµ¿.
				UsePassiveSkill(pPC, pSkill);
			}

			//// DB Sending
			CHAR_SKILL tCurrSkill = {0,};
			pSkill->MakeData(tCurrSkill);
			if(SendPacket_SKILL_SD_ADD(pPC, pSkillInfo, &tCurrSkill))
			{
				if(tCurrSkill.iSkillLv == pSkillInfo->m_iGetSkillLv )
				{
					AddSkill(pPC, pSkillInfo->m_iGetSkillID);
				}

				CPacketComposer packet(SKILL_SC_LVUP);
				packet << (UINT8)LT_NO_ERROR;
				packet << pPC->GetGUID();
				packet << pPC->GetSkillPoint();
				packet.PushBack(&tCurrSkill, sizeof(tCurrSkill));

				SENDPACKET2(pPC,packet);
			}
			else
			{
				/** Logging */
				return false;
			}
		}

	}
	return true;
}

//// DB Sending
bool CPCMain::SendPacket_SKILL_SD_ADD(CPC *pPC, CSkillInfo *pSkill, CHAR_SKILL *pCharSkill)
{
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return false;

	pMsg->Init(SKILL_SD_ADD);
	*pMsg << pPC->GetCharID();
	pMsg->PushBack(pCharSkill,sizeof(CHAR_SKILL));
	*pMsg << pSkill->m_iBaseSlv;
	*pMsg << pSkill->m_iSaveCheck;
	*pMsg << pPC->GetSkillPoint();
#ifdef __ADD_SKILLLEVELUP_USING_ELY
	*pMsg << pPC->GetMoney();
#endif

	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		/** Logging */
		return false;
	}

	return true;
}
void CPCMain::SendPacket_SKILL_SC_INFOS(CPC *pPC, CHAR_SKILL& CharSkill)
{
	CPacketComposer packet(SKILL_SC_INFOS);
	packet.Init(SKILL_SC_INFOS);
	packet << pPC->GetGUID();
	packet << (unsigned short)1;
	packet.PushBack(&CharSkill, sizeof(CharSkill));
	SENDPACKET2(pPC,packet);

	return ;
}

// ÃÊ±â Á¤º¸ º¸³»ÁÖ±â

bool CPCMain::SendSkillInfo(CPC *pPC)
{
	if(!pPC) return false;

	CHAR_SKILL tPCSkill = {0,};
	CSkill* pSkill = NULL;
	CSkillHandler::CHAR_SKILL_LIST& tCharSkillList = pPC->GetSkillList();

	if(tCharSkillList.size() == 0) return false;

	CPacketComposer packet(SKILL_SC_INFOS);
	packet.Init(SKILL_SC_INFOS);
	packet << pPC->GetGUID();
	packet << (unsigned short)tCharSkillList.size();

	size_t sizeCharSkill = sizeof(CHAR_SKILL);
	CSkillHandler::CHAR_SKILL_LIST::iterator pos = tCharSkillList.begin();
	while(pos != tCharSkillList.end())
	{
		// MakeData()³»¿¡¼­ ¸ðµç ¿ä¼Ò¿¡ ´ëÇÑ ÇÒ´çÀÌ ÀÌ·ç¾îÁö¹Ç·Î ºÒÇÊ¿ä
		//ZeroMemory(&tPCSkill, sizeof(CHAR_SKILL));
		pSkill = (*pos).second;
		if(pSkill && pSkill->IsLearn())
		{
			pSkill->MakeData(tPCSkill);
			packet.PushBack(&tPCSkill, sizeCharSkill);
		}
		++pos;
	}

	SENDPACKET2(pPC,packet);
	return true;
}

/*

\\Belos\FileServerShare\01_°ÔÀÓ ±âÈ¹¹®¼­\02_½Ã½ºÅÛ±âÈ¹¹®¼­\Skill\½ºÅ³ Èå¸§µµ
designed by À¯¸í»ó

À§¹®¼­¿¡ ±Ù°ÅÇÑ ³»¿ëÀ» ±¸Çö.

*/
bool CPCMain::CheckAction(CCharacter *pChar, ACTION_CHECK &CompAction)
{
	bool bCheck = true;
	if( CompAction.Other )
	{
		if(	!(CompAction.Other & pChar->GetCurAction()) )
		{
			bCheck = false;
		}
	}

	if( (!bCheck) && CompAction.Stand)
	{
		if ( pChar->GetCurAction()!= ACTION_STOP) bCheck = false;
		else
			bCheck = true;
	}

	return bCheck;
}

bool CPCMain::CheckItemKind(CCharacter *pChar, ITEM_POS_KIND &CompItemKind)
{
	if(CompItemKind.EquipType && CompItemKind.EquipKind)
	{
		return pChar->CheckItemKind((ITEM_KIND)CompItemKind.EquipKind, static_cast<UINT8>(CompItemKind.EquipType));
	}

	return true;

}

bool CPCMain::CheckUseSkill(CPC *pPC, CSkillInfo *pSkill, int iCurrSkillLv) /* ½ÃÀüÀÚ°¡ ½ºÅ³¹ßµ¿ °¡´ÉÇÑÁö Ã¼Å©*/
{
	// Á×À½ Ã¼Å©
	if (pPC->IsDead()) return false;

	// Level Check
	if ( iCurrSkillLv < 1 ) return false;

	// Cool Time Check
	if(!pPC->CheckCoolTime(pSkill->m_iCoolTimeID))
	{
		return false;
	}

	// Item Check
	if(!CheckItemKind(pPC, pSkill->m_RequireItemKind))
	{
		return false;
	}

	// Stat Check
	if(!pPC->CheckRequireStat(pSkill->m_UseRequireStatInfo, pSkill->m_iTotRequireStatInfo, iCurrSkillLv))
	{
		return false;
	}

	// Action Command Check
	if( GetLocalizationManager()->GetFlag(LOCAL_DEFINE_SITE) == SITE_SANDA )
	{
		if(!CheckAction(pPC, pSkill->m_RequireAction))
		{
			if( !pPC->GetNextComboInfo()->iComboApplyID) return false;
			if( pSkill->m_ComboInfo.iComboID != pPC->GetNextComboInfo()->iComboApplyID) return false;

			// ½Ã°£ Ã¼Å©
			DWORD iCurrTime = GetTickCount();
			if( pPC->GetNextComboInfo()->iAllowStart > iCurrTime || iCurrTime > pPC->GetNextComboInfo()->iAllowEnd ) 
			{
				return false;
			}
		}
	}

	// Buff Ã¼Å©
	if(!CheckBuff(pPC, pSkill->m_bBuffCheck, iCurrSkillLv, pSkill->m_iTotalSelfEffect, pSkill->m_SelfEffectList))
	{
		return false;
	}
	
	return true;
}

bool CPCMain::CheckUseMotion(CPC *pPC, CMotionInfo *pMotion) /* ½ÃÀüÀÚ°¡ ½ºÅ³¹ßµ¿ °¡´ÉÇÑÁö Ã¼Å©*/
{
	UNREFERENCED_PARAMETER(pPC);
	UNREFERENCED_PARAMETER(pMotion);

	return true;
}

bool CPCMain::UsePassiveSkill(CPC *pPC, CSkill* pSkill)
{
	if(!pPC || !pSkill) return false;
	CSkillInfo* pSkillInfo = GetSkillMgr()->GetSkillInfo(pSkill->GetID());
	if(!pSkillInfo) return false;
	if(ACTIVE_PASSIVE != pSkillInfo->m_iActiveType ) return false;

	if(!pSkill->IsLearn()) return false;
	// modify by zjp 2008-12-30
	if(pSkill->GetCurrLv() < 1) return false;	// <== if(pSkill->GetBaseLv() < 1) return false;

#ifdef __ADD_SKILLLEVELUP_USING_ELY
	STATUS_CMD tStatCmd[MAX_STATUS_PASSIVE_SKILL] = {0,};
	memcpy(tStatCmd,pSkillInfo->m_StatusList,sizeof(STATUS_CMD)*pSkillInfo->m_iTotalStatusCnt);

	for(int i = 0; i < pSkillInfo->m_iTotalStatusCnt; i++)
	{
		tStatCmd[i].Param.iValue[0] = tStatCmd[i].Param.iValue[0] + (tStatCmd[i].Param.iValue[1] * pSkill->GetCurrLv());
	}

	pPC->EffectStatus(tStatCmd, pSkillInfo->m_iTotalStatusCnt);
#endif
	// ±âÁ¸¿¡ Ä³½ºÆÃ ÁßÀÌ¸é Ä³½ºÆÃÀ» Ãë¼ÒÇÑ´Ù
	pPC->GetCastingHandler()->ClearCasting();

	// ÆÐ½Ãºê ½ºÅ³Àº ¼Ò¸ð ¾øÀ½
	// ½Å±Ô Casting ¼¼ÆÃ
	SetCasting(pPC, pSkill->GetCurrLv(), pSkillInfo, CPCMain::SkillEffectStart);

	SendPacketForEffect(pPC);

	return true;
}

bool CPCMain::ResetPassiveSkillStatus(CPC *pPC, int iSkillLv, int iNumOfStatus, STATUS_CMD _tStatCmd[])
{
	if(!pPC || 0 >= iSkillLv) return false;

	STATUS_CMD tStatCmd[MAX_STATUS_PASSIVE_SKILL] = {0,};
	memcpy(tStatCmd,_tStatCmd,sizeof(STATUS_CMD)*iNumOfStatus);
	for(int i = 0; i < iNumOfStatus; i++)
	{
		tStatCmd[i].Param.iValue[0] = -(tStatCmd[i].Param.iValue[0] + (tStatCmd[i].Param.iValue[1] * iSkillLv));
	}

	// È¿°ú ¹þ±â±â
	return pPC->EffectStatus(tStatCmd, iNumOfStatus);
}

bool CPCMain::UseSkill(CPC *pPC, int iSkillID, UINT8 iFacing)
{
	if(!pPC || iSkillID == 0) return false;

	CSkillInfo *pSkillInfo = GetSkillMgr()->GetSkillInfo(iSkillID);
	if(!pSkillInfo) return false;

	CSkill* pSkill = pPC->GetSkill(iSkillID);
	if(!pSkill ) return false;

	if(!pSkill->IsLearn()) return false;
	if(!CheckUseSkill(pPC, pSkillInfo, pSkill->GetBaseLv())) return false;

	// ½ºÅ³ ¸ð¼Ç µî·Ï
	pPC->SetFacing((FACING)iFacing);
	if(!pPC->SetSkill(iSkillID)) return false;

	// ÄÞº¸¼¼ÆÃ
	COMBO_INFO ComboInfo = {0,};
	ComboInfo = pSkillInfo->m_ComboInfo;
	ComboInfo.iAllowStart	= GetTickCount() + pSkillInfo->m_ComboInfo.iComboTimeDelay*100;
	ComboInfo.iAllowEnd		= GetTickCount() + pSkillInfo->m_ComboInfo.iComboTime*100;;
	pPC->SetCombo(&ComboInfo);

	// ½ºÅ³ÀÌ ¾×¼Ç¿¡¼­ ¼º°øÇßÀ¸´Ï ½ºÅ³ ÆÐÅ¶À» º¸³À´Ï´Ù.
	pPC->SendSkillPacket(iSkillID);

	// ±âÁ¸¿¡ Ä³½ºÆÃ ÁßÀÌ¸é Ä³½ºÆÃÀ» Ãë¼ÒÇÑ´Ù.
	pPC->GetCastingHandler()->ClearCasting();

	// ¼Ò¸ð
	if(pSkillInfo->m_iConsumptionStatInfoCount> 0)
	{	
		pPC->ConsumeStat(pSkillInfo->m_iConsumptionStatInfoCount, pSkillInfo->m_ConsumptionStatInfo, pSkill->GetCurrLv());
		SendPacketForEffect((CPC*)pPC);
	}
	// ½Å±Ô Casting ¼¼ÆÃ
	SetCasting(pPC, pSkill->GetCurrLv(), pSkillInfo, CPCMain::SkillEffectStart);

	// ÄðÅ¸ÀÓ Àû¿ë.
	pPC->ApplyCoolTime(MAX_SKILL_COOLTIME_INFO, pSkillInfo->m_CoolTimeInfo, pSkill->GetCurrLv());

	return true;
}

// ¾ÆÀÌÅÛ½ºÅ³ »ç¿ë °á°ú.
//ITEMSKILL_SC_USING,
// GU_ID			iInstanceID;
// GLOBAL_STRING_ID	ErrorID;		// ¿¡·¯¾ÆÀÌµð(0ÀÌ¸é ¿¡·¯¾øÀ½)
// ITEM_SP			stItemSP;		// ¾ÆÀÌÅÛÁ¤º¸ / °»½Å¿ë SPÁ¤º¸
// int				iSkillID;
// LT_POSITION		stPCPos;
void CPCMain::SendPacket_ITEMSKILL_SC_USING(CPC* pPC, GLOBAL_STRING_ID ErrorID, ITEM_SP* pItemSP, int iSkillID, LT_POSITION* pPCPos)
{
	CPacketComposer objPacket(ITEMSKILL_SC_USING);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(ErrorID);
	if(0 == ErrorID) // ¼º°øÀÏ¶§
	{
		objPacket.PushBack(pItemSP, sizeof(ITEM_SP));
		objPacket.PushBack(iSkillID);
		objPacket.PushBack(pPCPos, sizeof(LT_POSITION));
		SendPacketToAroundRegions(pPC, objPacket);
	}
	else
	{
		SENDPACKET2(pPC, objPacket);
	}
}

bool CPCMain::UseItemSkill(CPC *pPC, CONTAINER_SLOT* pItemPos, int iSkillID, UINT8 iFacing)
{
	if(!pPC || iSkillID == 0) return false;

	CSkillInfo *pSkillInfo = GetSkillMgr()->GetSkillInfo(iSkillID);
	if(!pSkillInfo) return false;

	// ¾ÆÀÌÅÛ °Ë»ç
	CItem* pItem = pPC->GetItem(pItemPos->ContainerType, pItemPos->SlotIndex);
	if(!pItem) return false;

	// ¾ÆÀÌÅÛÁ¤º¸ °Ë»ç
	CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(pItem->GetItemID());
	if(!pItemInfo) return false;

	// 2008.02.13 dhpark ¾ÆÀÌÅÛ½ºÅ³ÀÇ È®Àå¿¡ µû¸¥ ÀåÂø¾ÆÀÌÅÛÀÇ Çã¿ëÃß°¡(FIGURE_EQUIP, FIGURE_FASHION)
	// ÀåÂøÀ§Ä¡ °Ë»ç
	if(FIGURE_PET != pItem->GetPosContainer() && FIGURE_EQUIP != pItem->GetPosContainer() && FIGURE_FASHION != pItem->GetPosContainer() && FIGURE_EFFECT != pItem->GetPosContainer()) return false;

	// À¯È¿±â°£ °Ë»ç
	if(0 < pItemInfo->m_iTimeType && 0 >= pItem->GetLifeTime()) return false;

	if (FIGURE_PET != pItem->GetPosContainer())
	{
		// µÀ¾ß¼¼ÄÜ

		// ¾ÆÀÌÅÛ½ºÅ³ °Ë»ç / ÀÎµ¦½º
		int iItemSkillIndex = pItemInfo->FindItemSkill(iSkillID);
		if(0 > iItemSkillIndex) return false;

		// ¾ÆÀÌÅÛLDT¿¡¼­ °¡Á®¿Í¾ßÇÔ
		INT16 sUseSP = (INT16)pItemInfo->m_arrItemSkill[iItemSkillIndex].iConsumeSP;
		INT16 sSkillLv = (INT16)pItemInfo->m_arrItemSkill[iItemSkillIndex].iSkillLv;

		// ¼Ò¸ðµÉ ¾ÆÀÌÅÛ SP °Ë»ç
		if(pItem->GetItemSP() < sUseSP) return false;

		if(!CheckUseSkill(pPC, pSkillInfo, sSkillLv)) return false;

		// ½ºÅ³ ¸ð¼Ç µî·Ï
		pPC->SetFacing((FACING)iFacing);
		if(!pPC->SetSkill(iSkillID)) return false;

		// ½ºÅ³ÀÌ ¾×¼Ç¿¡¼­ ¼º°øÇßÀ¸´Ï ½ºÅ³ ÆÐÅ¶À» º¸³À´Ï´Ù.
		LT_POSITION	stPCPos = {0,}; // PCÆ÷Áö¼ÇÁ¤º¸
		if(!pPC->GetPosInfo(&stPCPos)) return false;
		pItem->SetItemSP(pItem->GetItemSP() - sUseSP); // SP°»½Å
		ITEM_SP stItemSP; // SPÁ¤º¸ / ¾ÆÀÌÅÛÁ¤º¸
		stItemSP.stSlotInfo.ContainerType = pItem->GetPosContainer();
		stItemSP.stSlotInfo.SlotIndex  = pItem->GetPosSlot();
		stItemSP.sItemSP = pItem->GetItemSP();
		SendPacket_ITEMSKILL_SC_USING(pPC, 0, &stItemSP, iSkillID, &stPCPos);

		// ±âÁ¸¿¡ Ä³½ºÆÃ ÁßÀÌ¸é Ä³½ºÆÃÀ» Ãë¼ÒÇÑ´Ù.
		pPC->GetCastingHandler()->ClearCasting();

		// ¼Ò¸ð
		if(pSkillInfo->m_iConsumptionStatInfoCount > 0)
		{
			pPC->ConsumeStat(pSkillInfo->m_iConsumptionStatInfoCount, pSkillInfo->m_ConsumptionStatInfo, sSkillLv);
			SendPacketForEffect((CPC*)pPC);
		}

		// DB¿¡ ¾ÆÀÌÅÛ SP ¼Ò¸ð
		SendPacket_ITEM_SD_ITEMSP(pItem->GetItemNo(), pItem->GetItemSP());

		// ½Å±Ô Casting ¼¼ÆÃ
		SetCasting(pPC, sSkillLv, pSkillInfo, CPCMain::SkillEffectStart);

		// ÄðÅ¸ÀÓ Àû¿ë.
		pPC->ApplyCoolTime(MAX_SKILL_COOLTIME_INFO, pSkillInfo->m_CoolTimeInfo, sSkillLv);

		return true;
	}

	// ¾ÆÀÌÅÛ½ºÅ³ °Ë»ç / ÀÎµ¦½º
	ITEMID itemIDForFindPet = pItem->GetItemNo();
	CPet *pPet = pPC->GetPetManager().GetPet(itemIDForFindPet);
	if (pPet == NULL)
	{
		return false;
	}
	t_Pet_Attr petAttr = pPet->GetPetAttr();
	if (petAttr.m_ePetStatus != enum_pet_playing)
	{
		return false;
	}
	
	INT16 sUseSP = 0;
	INT16 sSkillLv = 0;
	INT16 sUseSSP = 0;
	if (pItemInfo->m_uIsOldPet == 0)
	{
		// ¾ÆÀÌÅÛLDT¿¡¼­ °¡Á®¿Í¾ßÇÔ
		int iItemSkillIndex = pItemInfo->FindItemSkill(iSkillID);
		if (0 > iItemSkillIndex) return false;
		sUseSP = (INT16)pItemInfo->m_arrItemSkill[iItemSkillIndex].iConsumeSP;
		sSkillLv = (INT16)pItemInfo->m_arrItemSkill[iItemSkillIndex].iSkillLv;
	}
	else
	{
		t_Pet_Skill petSkill;
		petSkill.nSkillID = pSkillInfo->m_iSkillID;
		petSkill.nSkillLevel = pSkillInfo->m_iBaseSlv;
		if (!pPet->IsLearnedSkill(petSkill))
		{
			return false;
		}
		if (pSkillInfo->m_ConsumptionStatInfo[0].iStat == 110000010)   // ÏûºÄSSP
		{
			sUseSSP = pSkillInfo->m_ConsumptionStatInfo[0].iValue;
			sSkillLv = pSkillInfo->m_iBaseSlv;
		}
		else if (pSkillInfo->m_ConsumptionStatInfo[0].iStat == 110000007)	// ÏûºÄsp
		{
			sUseSP = pSkillInfo->m_ConsumptionStatInfo[0].iValue;
			sSkillLv = pSkillInfo->m_iBaseSlv;
		}	
		else
		{
			sUseSP = 0;
			sSkillLv = pSkillInfo->m_iBaseSlv;
		}
	}

	// ¼Ò¸ðµÉ ¾ÆÀÌÅÛ SP °Ë»ç

	if (pItemInfo->m_uIsOldPet == 0)
	{
		if(pItem->GetItemSP() < sUseSP) return false;
	}
	else
	{
		if (sUseSP > 0)
		{
			if (petAttr.m_nSp < sUseSP)
			{
				return false;
			}
		}
		if (sUseSSP > 0)
		{
			if (petAttr.m_nSSp < sUseSSP) 
			{
				return false;
			}
		}
	}


	if(!CheckUseSkill(pPC, pSkillInfo, sSkillLv)) return false;

	// ½ºÅ³ ¸ð¼Ç µî·Ï
	pPC->SetFacing((FACING)iFacing);
	if(!pPC->SetSkill(iSkillID)) return false;

	// ½ºÅ³ÀÌ ¾×¼Ç¿¡¼­ ¼º°øÇßÀ¸´Ï ½ºÅ³ ÆÐÅ¶À» º¸³À´Ï´Ù.
	LT_POSITION	stPCPos = {0,}; // PCÆ÷Áö¼ÇÁ¤º¸
	if(!pPC->GetPosInfo(&stPCPos)) return false;
	if (pItemInfo->m_uIsOldPet == 0)
	{
		pItem->SetItemSP(pItem->GetItemSP() - sUseSP); // SP°»½Å
	}
	else
	{
		if (sUseSP > 0)
		{
			petAttr.m_nSp = petAttr.m_nSp - sUseSP;
		}
		if (sUseSSP > 0)
		{
			petAttr.m_nSSp = petAttr.m_nSSp - sUseSSP;
		}
	}

	if (pItemInfo->m_uIsOldPet == 0)
	{
		ITEM_SP stItemSP; // SPÁ¤º¸ / ¾ÆÀÌÅÛÁ¤º¸
		stItemSP.stSlotInfo.ContainerType = pItem->GetPosContainer();
		stItemSP.stSlotInfo.SlotIndex  = pItem->GetPosSlot();
		stItemSP.sItemSP = pItem->GetItemSP();
		SendPacket_ITEMSKILL_SC_USING(pPC, 0, &stItemSP, iSkillID, &stPCPos);
	}
	else
	{
		ITEM_SP stItemSP; // SPÁ¤º¸ / ¾ÆÀÌÅÛÁ¤º¸
		stItemSP.stSlotInfo.ContainerType = FIGURE_PET;
		stItemSP.stSlotInfo.SlotIndex  = petAttr.m_nSlotIndex;
		stItemSP.sItemSP = petAttr.m_nSp;
		SendPacket_ITEMSKILL_SC_USING(pPC, 0, &stItemSP, iSkillID, &stPCPos);
	}

	// ±âÁ¸¿¡ Ä³½ºÆÃ ÁßÀÌ¸é Ä³½ºÆÃÀ» Ãë¼ÒÇÑ´Ù.
	pPC->GetCastingHandler()->ClearCasting();

	// ¼Ò¸ð
	if(pSkillInfo->m_iConsumptionStatInfoCount > 0)
	{
		pPC->ConsumeStat(pSkillInfo->m_iConsumptionStatInfoCount, pSkillInfo->m_ConsumptionStatInfo, sSkillLv);
		SendPacketForEffect((CPC*)pPC);
	}

	// DB¿¡ ¾ÆÀÌÅÛ SP ¼Ò¸ð

	if (pItemInfo->m_uIsOldPet == 1)	//	ÏûºÄ¼ÇÂ¼µ½Êý¾Ý¿âÖÐ
	{
		if (sUseSP > 0)
		{
			CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
			if(!pMsg)
			{
				return false;
			}
			pMsg->Init(ITEM_SD_PET_SET_SP);
			pMsg->PushBack(petAttr.m_ItemNo);
			pMsg->PushBack(petAttr.m_nSp);
			if(!GetDBJobQueueEx()->AddDBJob(pMsg))
			{
				GetDBJobQueueEx()->Free(pMsg);		
			}
		}
	}
	else
	{
		SendPacket_ITEM_SD_ITEMSP(pItem->GetItemNo(), pItem->GetItemSP());
	}
	if (sUseSSP > 0)
	{
		CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(!pMsg) 
		{
			return false;
		}
		int nUseSSP = sUseSSP;
		BYTE bytype = 2;
		pMsg->Init(ITEM_SD_PET_DEDUCT_SSP);
		*pMsg << petAttr.m_ItemNo;
		*pMsg << nUseSSP;
		*pMsg << pPC->GetCharID();
		*pMsg << bytype;
		if(!GetDBJobQueueEx()->AddDBJob(pMsg))
		{
			GetDBJobQueueEx()->Free(pMsg);
			return false;
		}		
	}

	// ½Å±Ô Casting ¼¼ÆÃ
	SetCasting(pPC, sSkillLv, pSkillInfo, CPCMain::SkillEffectStart);

	// ÄðÅ¸ÀÓ Àû¿ë.
	pPC->ApplyCoolTime(MAX_SKILL_COOLTIME_INFO, pSkillInfo->m_CoolTimeInfo, sSkillLv);


	//	·¢ËÍÐÂ³èÎïµÄÊôÐÔ±ä»¯µÄÊý¾Ý°ü
	if (pItemInfo->m_uIsOldPet == 1)
	{
		pPet->SetPetAttr(petAttr);
		
		CPacketComposer packetPetAttrToClient(PET_SC_PET_ATTR_CHANGE);
		packetPetAttrToClient << pPC->GetGUID();
		packetPetAttrToClient << (UINT8)petAttr.m_nSlotIndex;
		packetPetAttrToClient << petAttr.m_ItemNo;
		t_PetAttr_Info petAttrInfoToclient;
		memset(&petAttrInfoToclient, 0, sizeof(petAttrInfoToclient));
		petAttrInfoToclient.exp = petAttr.m_nExp;
		petAttrInfoToclient.hp  = petAttr.m_nHp;
		petAttrInfoToclient.lv	= petAttr.m_nLevel;
		petAttrInfoToclient.sp	= petAttr.m_nSp;
		petAttrInfoToclient.ssp	= petAttr.m_nSSp;
		memcpy(petAttrInfoToclient.szPetName, petAttr.m_szName, LEN_NAME);
		petAttrInfoToclient.uPetStatus = petAttr.m_ePetStatus;
		petAttrInfoToclient.uStayServerID = petAttr.m_nShopInServerID;
		packetPetAttrToClient.PushBack(&petAttrInfoToclient, sizeof(petAttrInfoToclient));
		SENDPACKET2(pPC, packetPetAttrToClient);
	}
	return true;
}

// ´ë±â½Ã°£ ÀÌÈÄ¿¡ ÀÌÆÑÆ®°¡ ¹ßµ¿µÉ¼ö ÀÖµµ·Ï ÀÌÆÑÆ® ¿¹¾à.

//////////////////////////////////////////////////////////////////////////
//
// Àåºñº° ¸ð¼Ç ÀÌÆÑÆ® ¹ßµ¿ ·çÆ¾(¸÷/pc)
//	- ÀÌÀü ÇàÀ§(¸ð¼Ç/½ºÅ³)µî¿¡ ÀÇÇØ Ä³½ºÆÃÀÌ ÁøÇàÁßÀÌ¶ó¸é ÀÌÀü Ä³½ºÆÃÀ» ÀÚ¸¥´Ù.
//  
//

bool CPCMain::MotionEffect(CCharacter* pCharacter, int iMotionID, int iOldMotionID)
{
	if(!pCharacter || iMotionID == 0) return true;

	if(iMotionID == iOldMotionID) return true;

	CMotionInfo* pCurMotion = NULL;
	COMBO_INFO ComboInfo = {0,};

	if( pCharacter->IsPC() )
	{
		CPC* pPC = (CPC*) pCharacter;
		pCurMotion = GetMotionMgr()->GetMotionInfo(iMotionID);
		if(pCurMotion)
		{
			ComboInfo = pCurMotion->m_ComboInfo;
			ComboInfo.iAllowStart	= GetTickCount() + pCurMotion->m_ComboInfo.iComboTimeDelay*100;
			ComboInfo.iAllowEnd		= GetTickCount() + pCurMotion->m_ComboInfo.iComboTime*100;;
		}
		pPC->SetCombo(&ComboInfo);

	}
	else
	{
		pCurMotion = GetMotionMgr()->GetMOBMotionInfo(iMotionID);
	}

	// ±âÁ¸¿¡ Ä³½ºÆÃ ÁßÀÌ¸é Ä³½ºÆÃÀ» Ãë¼ÒÇÑ´Ù.
	pCharacter->GetCastingHandler()->ClearCasting();
	if(pCurMotion && pCharacter->CheckRequireStat(pCurMotion->m_UseRequireStatInfo, pCurMotion->m_iTotRequireStatInfo, 0))
	{
		// ¼Ò¸ð
		if(pCurMotion->m_iConsumptionStatInfoCount > 0)
		{
			pCharacter->ConsumeStat(pCurMotion->m_iConsumptionStatInfoCount, pCurMotion->m_ConsumptionStatInfo);
			SendPacketForEffect(pCharacter);
		}
		// Casting ¼¼ÆÃ
		SetCasting(pCharacter, 0, pCurMotion, CPCMain::EffectStart);
	}

	return true;
}


// Timer Callback ÇÔ¼ö
// Effect¸¦ À¯Áö/¹ßµ¿ÇÏ±â À§ÇÑ ¿ä±¸Á¶°ÇÀ» Ã¼Å©ÇÏ°í
// Åä±ÛÇüÀÌ³ª À¯ÁöÇüÀÏ°æ¿ì¿¡´Â ´ÙÀ½ ÀÛ¾÷¿¡ ´ëÇØ¼­ ¿¹¾à ÇÑ´Ù.
// Effect ¸¦ È£ÃâÇÏ±â ÀÌÀü °úÁ¤
//
// ±âº» ¾×¼Ç¿¡ ÀÇÇÑ È¿°ú : ´Þ¸®±â,¾à/°­°ø°Ý,¾É±â,Á¡ÇÁ,...
bool CPCMain::EffectStart(LPVOID lpData,UINT64 uiTimerID, LPVOID lpExtraData)
{
	CMotionInfo::MOTION_EFFECT* pMotionEffect = (CMotionInfo::MOTION_EFFECT* )lpData;
	PTIMER_ENTRY pTimer = (PTIMER_ENTRY)lpExtraData;

	if(!pTimer || !pMotionEffect)	return false;
	CMotionInfo* pMotion = (CMotionInfo*) pTimer->lpData;
	CCharacter* pChar = NULL;
	int iAnimationIndex = 0;

	CLASS_ID ClassID ;
	INSTANCE_ID iInstanceID ;
	GetLocalID(pTimer->guidOwnerID, ClassID, iInstanceID);
	if(ClassID == CLASS_ID_AVATAR) // PC
	{
		pChar = GetPCMgr()->Find(iInstanceID); // ¹ß»ýÀÚ
	}
	else // Mob
	{
		pChar = GetMobManager2()->Find(iInstanceID);
	}

	if(!pChar) return false;

	CLTAutoPtr<CCharacter> apPC2(pChar);

	if(pChar->IsPC())
		iAnimationIndex = pMotion->m_iMotionID;
	else
		iAnimationIndex = pChar->GetCurAnimationIndex();

	// ÀÚ±âÀÚ½Å ÀÌÆÑÆ® ¹ßµ¿ ºÎºÐ.
	if(pMotionEffect->iSelfEffectID)
		Effect(pChar, pChar, 1, &pMotionEffect->iSelfEffectID, 0,1);

	// Å¸°ÙÀÚ Ã¼Å©ÈÄ ÀÌÆÑÆ® ¹ßµ¿ ºÎºÐ
	RECT rtAttackBoundary;
	int iAttackType = 0;
	if(!GetBattleSystem()->GetAttackBoundary((ANIMATION_INDEX)iAnimationIndex,rtAttackBoundary,pChar->GetFacing(),pChar->GetClassID(), iAttackType))
		return false;

	pChar->SetCurAttackType(iAttackType);
	if(pMotionEffect->iTargetEffectID)
	{
		//FindTargetAndDoSomething2(pChar, CPCMain::Effect, 1, &pMotionEffect->iTargetEffectID, 0, &pMotion->m_TargetInfo, rtAttackBoundary);

		bool bModBoundary = true;
		if( pMotion->m_TargetInfo.iType & 0x03 )						//Search PCs (3rd bit)
		{
			//PC/MOB --> PC
			FindTargetAndDoSomething_TargetPC(pChar, CPCMain::Effect, 1, &pMotionEffect->iTargetEffectID, 0, &pMotion->m_TargetInfo, rtAttackBoundary);
			bModBoundary = false;
			
		}

		if( pMotion->m_TargetInfo.iType & 0xFFFFFFFC )				//Search MOBs
		{
			//PC --> MOB
			FindTargetAndDoSomething_TargetMOB(pChar, CPCMain::Effect, 1, &pMotionEffect->iTargetEffectID, 0, &pMotion->m_TargetInfo, rtAttackBoundary, bModBoundary);
		}
	}

	return true;
}

//////////////////////////////////////////////////////////////////////////
//
//		Skill
//

// 2006.11.23 dhpark PC¿¡ Á¤º¸¸¦ ÀúÀåÇÏ°í ÄÝ¹éÇÔ¼ö¿¡¼­ »ç¿ëÇÏ°Ô ÇÕ´Ï´Ù.
//
// Caster°¡ ¹ßµ¿ÇÏ´Â ¼ø¼ö ½ºÅ³¿¡ ÀÇÇÑ È¿°ú
//
bool CPCMain::SkillEffectStart(LPVOID lpData,UINT64 uiTimerID, LPVOID lpExtraData)
{
	CMotionInfo::MOTION_EFFECT* pMotionEffect = (CMotionInfo::MOTION_EFFECT*)lpData;
	PTIMER_ENTRY pTimer = (PTIMER_ENTRY)lpExtraData;
	if(!pTimer || !pMotionEffect) return false;

	CPC *pChar = GetPCMgr()->FindByCharID(pTimer->charID); // ¹ß»ýÀÚ
	CLTAutoPtr<CPC> apPC2(pChar);
	if(!pChar) return false;

	CSkillInfo *pSkillInfo = (CSkillInfo *)pChar->GetCastingHandler()->GetMotionInfo();
	if(!pSkillInfo)	return false;

	INT16 sSkillLv = (INT16)pChar->GetCastingHandler()->GetEffectLv();

	// ÀÚ±âÀÚ½Å ÀÌÆÑÆ® ¹ßµ¿ ºÎºÐ.
	if(pMotionEffect->iSelfEffectID)
		Effect(pChar, pChar, 1, &pMotionEffect->iSelfEffectID, sSkillLv, 1);

	// Å¸°ÙÀÚ Ã¼Å©ÈÄ ÀÌÆÑÆ® ¹ßµ¿ ºÎºÐ
	RECT rtAttackBoundary;
	int iAttackType = 0;
	if(!GetBattleSystem()->GetAttackBoundary((ANIMATION_INDEX)pSkillInfo->m_iMotionID,rtAttackBoundary,pChar->GetFacing(),pChar->GetClassID(), iAttackType))
		return false;

	pChar->SetCurAttackType(iAttackType);
	if(pMotionEffect->iTargetEffectID)
	{
		//FindTargetAndDoSomething2(pChar, CPCMain::Effect, 1, &pMotionEffect->iTargetEffectID, sSkillLv, &pSkillInfo->m_TargetInfo, rtAttackBoundary);
		bool bModBoundary = true;
		if( pSkillInfo->m_TargetInfo.iType & 0x03 )							//Search PCs (3rd bit)
		{
			FindTargetAndDoSomething_TargetPC(pChar, CPCMain::Effect, 1, &pMotionEffect->iTargetEffectID, sSkillLv, &pSkillInfo->m_TargetInfo, rtAttackBoundary);
			bModBoundary = false;
		}
		else if( pSkillInfo->m_TargetInfo.iType & 0xFFFFFFFC )				//Search MOBs
		{
			FindTargetAndDoSomething_TargetMOB(pChar, CPCMain::Effect, 1, &pMotionEffect->iTargetEffectID, sSkillLv, &pSkillInfo->m_TargetInfo, rtAttackBoundary, bModBoundary);
		}
	}

	return true;
}

//
////
//// ÁÖÀ§ 4¹æÇâ region³»ÀÇ Ä³¸¯ÅÍ °Ë»öÈÄ fn ½ÇÇà. ÇÏ³ªÀÇ ¹öÇÁ°¡ Àû¿ëµÉ ½ÃÁ¡¿¡ È£ÃâµÊ. ¹öÇÁ Àû¿ëÀº FN_EFFECT_CALLBACK¿¡¼­....
//void CPCMain::FindTargetAndDoSomething2(CCharacter* pPC,FN_EFFECT_CALLBACK fn, int iNumOfList, int pEffectList[] , int iEffectLv, TARGET_INFO *pTargetInfo, RECT& rtAttackBoundary)	
//{
//	//1. pPC ÁÖÀ§ÀÇ »çÁ¤°Å¸®³»ÀÇ Ä³¸¯ÅÍ °Ë»ö
//	//2. °¢ Ä³¸¯ÅÍº°·Î Ãæµ¹°Ë»ç
//	//3. Ãæµ¹½Ã °ø°Ý ¼º°ø ÆÐÅ¶ Àü¼Û
//
//	if(!pPC) return;
//
//	std::vector< CCharacter* > vBeAttackedObj;
//	std::vector< CLTAutoPtr<CCharacter> > vAutoPtr;
//
//	vBeAttackedObj.reserve(1000);
//	vAutoPtr.reserve(1000);
//
//	CSynchMap* pSynchMap = GetSynchManager()->GetSynchMap(pPC->GetStageID(),pPC->GetMapGroupID());
//	if(pSynchMap)
//	{
//		bool bSearchPC = false;
//		bool bSearchMOB = false;
//		bool bCasterIsPC = pPC->IsPC();
//
//		unsigned int uiCasterTeamID = 0;
//
//		if( pTargetInfo->iType & 0x03 )					//Search PCs (3rd bit)
//			bSearchPC = true;
//		
//		if( bCasterIsPC && (pTargetInfo->iType & 0x02) )
//			uiCasterTeamID = ((CPC*)pPC)->GetTeamID();
//
//		if( pTargetInfo->iType & 0xFFFFFFFC )			//Search MOBs
//			bSearchMOB = true;
//
//		OBJECT_LIST vObjects = {0,};
//		UINT16	pos;
//
//		// 2006-11-3 ±¤¿ª °ø°Ý ½ºÅ³ÀÌ Ãß°¡µÊ(¿©·¯ region¸¦ °ÉÃÄ °ø°ÝÀ» ÇÏ´Â ½ºÅ³)
//		rtAttackBoundary.top += pPC->GetPosY();
//		rtAttackBoundary.bottom += pPC->GetPosY();
//		rtAttackBoundary.left += pPC->GetPosX();
//		rtAttackBoundary.right += pPC->GetPosX();
//
//		// °ø°Ý¹Ú½º º¸Á¤ 
//		ReviseAttackBoundary(pPC->GetFacing(), rtAttackBoundary);
//
//		UINT resultSet[MAX_CALCULATE_REGION] = {INVALID_REGIONID,};
//
//		//int iLoopCount = pSynchMap->CalcRegions(rtAttackBoundary,(UINT*)&resultSet);
//		int iLoopCount = pSynchMap->CalcRegions2(rtAttackBoundary,(UINT*)&resultSet);
//
//		CHARID targetID = 0;
//		CCharacter* pTarget = NULL;
//
//		int iBeAttackedType = 0;
//
//		for(register int i=0;i<iLoopCount;++i)
//		{
//			if(resultSet[i] == INVALID_REGIONID) continue;
//			
//			if( bSearchPC )
//				pSynchMap->GetBelongedObjects(resultSet[i],CLASS_ID_AVATAR,vObjects);
//			if( bSearchMOB )
//				pSynchMap->GetBelongedObjects(resultSet[i],CLASS_ID_MOB_FIRST,vObjects);
//			
//			for(pos = vObjects.begin();pos < vObjects.end();++pos)
//			{
//				targetID = vObjects.uiObjectList[pos];
//				if(targetID == pPC->GetID()) continue;
//
//				CLTAutoPtr<CCharacter> apPC2;
//				if( bSearchMOB )
//					pTarget = (CCharacter*)GetMobManager2()->Find(targetID);
//				else 
//					pTarget = NULL;
//				apPC2 = pTarget;
//
//				if( pTarget )
//				{
//					if( !(pTarget->GetTargetType() & pTargetInfo->iType) )
//						pTarget = NULL;
//				}
//				else if( bSearchPC )
//				{
//					pTarget = (CCharacter*)GetPCMgr()->Find(targetID);
//					apPC2 = pTarget;
//					if( pTarget )
//					{
//						if( pTargetInfo->iType & 0x02 )
//						{
//							unsigned int uiTargetTeamID = ((CPC*)pTarget)->GetTeamID();
//							if( (uiCasterTeamID == 0) || (uiCasterTeamID != uiTargetTeamID) )
//								pTarget = NULL;
//						}
//					}
//					else
//					{
//						TCHAR szError[1000] = {0,};
//						sprintf(szError, "%d %d %u %u %u [%d %d %d %d] [%d/%d] [%u %d %s]\n", 
//							pEffectList[0], targetID, resultSet[i], pPC->GetStageID(),pPC->GetMapGroupID(),
//							bCasterIsPC,bSearchPC,bSearchMOB,uiCasterTeamID,pos,vObjects.end(),
//							pPC->GetID(),pPC->GetClassID(),pPC->GetName());
//						SC_ERROR(szError);
//
//						//// PC Manager»ó¿¡ ¾ø´Â Instance´Â SynchMap¿¡¼­ »èÁ¦ Ã³¸®ÇÔ. (Å×½ºÆ® ÇÊ¿ä)
//						//if(pSynchMap)
//						//{
//						//	GU_ID guid;
//						//	guid = GetGlobalID(CLASS_ID_AVATAR,targetID);
//						//	pSynchMap->Delete(resultSet[i],guid);
//						//}
//					}
//				}
//
//				if( pTarget && !pTarget->IsSetCounter(UNABLE_TARGET))
//				{
//					if( IsInAttackRange(pPC, pTarget, iBeAttackedType) )
//					{
//						pTarget->SetCurBeAttackedIndex(iBeAttackedType);
//						
//						vBeAttackedObj.push_back(pTarget);
//						vAutoPtr.push_back(apPC2);
//					}
//				}
//			}
//			vObjects.clear();
//		}
//	}
//	
//	std::vector< CCharacter* > vApplyBeAttackedObj;
//	CheckTargetCount(pPC, pTargetInfo->iMaxCount, vBeAttackedObj, vApplyBeAttackedObj);
//	std::vector< CCharacter* >::iterator iter = vApplyBeAttackedObj.begin();
//	while( iter != vApplyBeAttackedObj.end() )
//	{
//		fn(pPC, (*iter), iNumOfList, pEffectList, iEffectLv, vApplyBeAttackedObj.size(), false);
//		++iter;
//	}
//	vBeAttackedObj.clear();
//	vAutoPtr.clear();
//}

// PC/MOB --Effect--> PC :  ÇÏ³ªÀÇ ¹öÇÁ°¡ Àû¿ëµÉ ½ÃÁ¡¿¡ È£ÃâµÊ. ¹öÇÁ Àû¿ëÀº FN_EFFECT_CALLBACK¿¡¼­....
void CPCMain::FindTargetAndDoSomething_TargetPC(CCharacter* pCaster,FN_EFFECT_CALLBACK fn, int iNumOfList, int pEffectList[] , int iEffectLv, TARGET_INFO *pTargetInfo, RECT& rtAttackBoundary)	
{
	// PC --> PC
	// MOB --> PC

	if(!pCaster) return;
	if(!(pTargetInfo->iType & 0x03))		//Search PCs (3rd bit)
		return;

	COBJECT_LIST< CCharacter* > vBeAttackedPC;
	//COBJECT_LIST2< CLTAutoPtr<CCharacter>,500 > vAutoPtr;

	CSynchMap* pSynchMap = GetSynchManager()->GetSynchMap(pCaster->GetStageID(),pCaster->GetMapGroupID(),pCaster->GetIndunID());
	if(pSynchMap)
	{
		bool bCasterIsPC = pCaster->IsPC();

		unsigned int uiCasterTeamID = 0;

		if( bCasterIsPC && (pTargetInfo->iType & 0x02) )
			uiCasterTeamID = ((CPC*)pCaster)->GetTeamID();

		UINT16		pos = 0;
		OBJECT_LIST vObjects = {INVALID_REGIONID,};
	
		rtAttackBoundary.top	+= pCaster->GetPosY();
		rtAttackBoundary.bottom += pCaster->GetPosY();
		rtAttackBoundary.left	+= pCaster->GetPosX();
		rtAttackBoundary.right	+= pCaster->GetPosX();

		// °ø°Ý¹Ú½º º¸Á¤ 
		ReviseAttackBoundary(pCaster->GetFacing(), rtAttackBoundary);

		UINT resultSet[MAX_CALCULATE_REGION] = {INVALID_REGIONID,};

		int iLoopCount = pSynchMap->CalcRegions2(rtAttackBoundary,(UINT*)&resultSet);

		CHARID targetID = 0;
		CPC* pTargetPC = NULL;

		int iBeAttackedType = 0;

		for(register int i=0;i<iLoopCount;++i)
		{
			if(resultSet[i] == INVALID_REGIONID) continue;

			pSynchMap->GetBelongedObjects(resultSet[i],CLASS_ID_AVATAR,vObjects);

			for(pos = vObjects.begin();pos < vObjects.end();++pos)
			{
				targetID = vObjects.uiObjectList[pos];
				if(targetID == pCaster->GetID()) continue;

				CLTAutoPtr<CCharacter> apPC2;
				pTargetPC = GetPCMgr()->Find(targetID);
				if(pTargetPC)
				{
					if(pTargetInfo->iType & 0x02)
					{
						// ¹öÇÁ°¡ ÆÀ¿ø¿¡°Ô¸¸ Àû¿ëµÇ³ªº¸´Ù....??!!
						if((uiCasterTeamID == 0) || (uiCasterTeamID != pTargetPC->GetTeamID()))
							continue;
					}
				}
				else
				{
					TCHAR szError[1000] = {0,};
					sprintf(szError, "%d %d %u %u %u [%u %d %s]\n", 
						pEffectList[0], targetID, resultSet[i], pCaster->GetStageID(),pCaster->GetMapGroupID(),
						pCaster->GetID(),pCaster->GetClassID(),pCaster->GetName());
					SC_ERROR(szError);

					// PC Manager»ó¿¡ ¾ø´Â Instance´Â SynchMap¿¡¼­ »èÁ¦ Ã³¸®ÇÔ. (Å×½ºÆ® ÇÊ¿ä)
					if(pSynchMap)
					{
						GU_ID guid;
						guid = GetGlobalID(CLASS_ID_AVATAR,targetID);
						pSynchMap->Delete(resultSet[i],guid);
					}
					continue;
				}

				apPC2 = pTargetPC;

#if 1
				// remove by zjp 2008-10-15
				if(!pTargetPC->IsSetCounter(MASK(UNTARGETABLE)))
#else
				// add by zjp 20008-10-15
				if (!pTargetPC->IsSetCounter(MASK(UNTARGETABLE)) && !pTargetPC->IsChangeAspect())
#endif
				{
					if(IsInAttackRange(pCaster, pTargetPC, iBeAttackedType))
					{
						pTargetPC->SetCurBeAttackedIndex(iBeAttackedType);

						vBeAttackedPC.push_back(pTargetPC);
						//vAutoPtr.push_back(apPC2);
					}
				}
			}
			vObjects.clear();
		}
	}

	COBJECT_LIST< CCharacter* > vApplyBeAttackedPC;

	CheckTargetCount2(pCaster, pTargetInfo->iMaxCount, vBeAttackedPC, vApplyBeAttackedPC);
	vBeAttackedPC.clear();

	UINT16 iter = vApplyBeAttackedPC.begin();
	while( iter != vApplyBeAttackedPC.end() )
	{
		fn(pCaster, vApplyBeAttackedPC.GetAt(iter), iNumOfList, pEffectList, iEffectLv, vApplyBeAttackedPC.size(), false);
		++iter;
	}
	vApplyBeAttackedPC.clear();
	//vAutoPtr.clear();
}

// PC/MOB --Effect--> MOB :  ÇÏ³ªÀÇ ¹öÇÁ°¡ Àû¿ëµÉ ½ÃÁ¡¿¡ È£ÃâµÊ. ¹öÇÁ Àû¿ëÀº FN_EFFECT_CALLBACK¿¡¼­....
void CPCMain::FindTargetAndDoSomething_TargetMOB(CCharacter* pCaster,FN_EFFECT_CALLBACK fn, int iNumOfList, int pEffectList[] , int iEffectLv, TARGET_INFO *pTargetInfo, RECT& rtAttackBoundary, bool bModBoundary /* = true*/)	
{
	if(!pCaster) return;

	COBJECT_LIST<CCharacter*> vBeAttackedMOB;
	
	CSynchMap* pSynchMap = GetSynchManager()->GetSynchMap(pCaster->GetStageID(),pCaster->GetMapGroupID(), pCaster->GetIndunID());
	if(pSynchMap)
	{
		UINT16		pos = 0;
		OBJECT_LIST vObjects = {0,};

		if(bModBoundary)
		{
			rtAttackBoundary.top	+= pCaster->GetPosY();
			rtAttackBoundary.bottom += pCaster->GetPosY();
			rtAttackBoundary.left	+= pCaster->GetPosX();
			rtAttackBoundary.right	+= pCaster->GetPosX();

			// °ø°Ý¹Ú½º º¸Á¤ 
			ReviseAttackBoundary(pCaster->GetFacing(), rtAttackBoundary);
		}

		UINT resultSet[MAX_CALCULATE_REGION] = {INVALID_REGIONID,};

		int iLoopCount = pSynchMap->CalcRegions2(rtAttackBoundary,(UINT*)&resultSet);

		CHARID targetMOBID = 0;
		CCharacter* pTargetMOB = NULL;

		int iBeAttackedType = 0;

		for(register int i=0;i<iLoopCount;++i)
		{
			if(resultSet[i] == INVALID_REGIONID) continue;

			pSynchMap->GetBelongedObjects(resultSet[i],CLASS_ID_MOB_FIRST,vObjects);

			for(pos = vObjects.begin();pos < vObjects.end();++pos)
			{
				targetMOBID = vObjects.uiObjectList[pos];

				pTargetMOB = (CCharacter*)GetMobManager2()->Find(targetMOBID);
				// remove by zjp 2008-10-15£¬pTargetMOB->IsChangeAspect()²»ÐèÒªÌí¼Ó£¬ÒòÎªÊ¹¹ÖÎï£¬ËùÒÔ²»ÐèÒª´¦Àí±äÉí
				if(pTargetMOB && (pTargetMOB->GetTargetType() & pTargetInfo->iType) && !pTargetMOB->IsSetCounter(MASK(UNTARGETABLE)) && pCaster->GetCharID() != targetMOBID)
				{
					if(IsInAttackRange(pCaster, pTargetMOB, iBeAttackedType))
					{
						pTargetMOB->SetCurBeAttackedIndex(iBeAttackedType);
						vBeAttackedMOB.push_back(pTargetMOB);
					}
				}
			}
			vObjects.clear();
		}
	}

	// ¹öÇÁ Àû¿ë ´ë»ó¿¡ ´ëÇÑ °Å¸®¿¡ µû¸¥ Á¤·Ä°ú Àû¿ë¼ö Á¦ÇÑ
	//{
		COBJECT_LIST<CCharacter*> vApplyBeAttackedObj;

		CheckTargetCount2(pCaster, pTargetInfo->iMaxCount, vBeAttackedMOB, vApplyBeAttackedObj);
		vBeAttackedMOB.clear();

		UINT16 iter = vApplyBeAttackedObj.begin();
		while( iter != vApplyBeAttackedObj.end() )
		{
			fn(pCaster, vApplyBeAttackedObj.GetAt(iter), iNumOfList, pEffectList, iEffectLv, vApplyBeAttackedObj.size(), false);
			++iter;
		}
		vApplyBeAttackedObj.clear();
	//}
}

void CPCMain::UpdateDBQuickSlot(CPC *pPC)
{
	//// DB Sending
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;

	pMsg->Init(PCSTATUS_SD_QUICKSLOT);
	*pMsg << pPC->GetCharID();
	pMsg->PushBack(pPC->GetQuickSlotInfo().m_QuickSlot, sizeof(QUICK_SLOT)*MAX_QUICK_SLOT);

	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		SC_ERROR("UpdateDBQuickSlot"); 
	}
	return ;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2006.11.20 dhpark
// Note		: Åä±Û½ºÅ³À» ¿ÀÇÁ½ÃÅ³¶§ ÇØ´ç½ºÅ³ÀÇ ÀÌÆåÆ®¸¦ Á¦°ÅÇÕ´Ï´Ù.
///////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_SKILL_CS_OFFTOGGLE(CPC *pPC, int iSkillID)
{
	CSkillInfo* pSkillInfo = GetSkillMgr()->GetSkillInfo(iSkillID);
	if(!pSkillInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_SKILL_CS_OFFTOGGLE() -- if(!pSkillInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iSkillID = %d\n", pPC->GetName(), pPC->GetCharID(), iSkillID);
		SC_ERROR(szError);
		return;
	}

	// Åä±ÛÇü ½ºÅ³ÀÎÁö °Ë»ç
	if(!pSkillInfo->CheckActiveType(ACTIVE_TOGGLE))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_SKILL_CS_OFFTOGGLE() -- if(!pSkillInfo->CheckActiveType(ACTIVE_TOGGLE)) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iSkillID = %d\n", pPC->GetName(), pPC->GetCharID(), iSkillID);
		SC_ERROR(szError);
		return;
	}

	// ÀÌÆåÆ® ÇØÁ¦
	RemoveEffectByEffectID((CCharacter*)pPC, pSkillInfo->m_iTotalSelfEffect, pSkillInfo->m_SelfEffectList);
}


///////////////////////////////////////////////////////////////////////////////
// Create	: 2007. 9. 20 rowid
// Note		: ½ºÅ³¹è¿ì±â
///////////////////////////////////////////////////////////////////////////////

GLOBAL_STRING_ID CPCMain::Proc_SKILL_CS_LEARN(CPC *pPC, int iSkillID, TRASH_ITEM& tTrashItem, int iUsingEly)
{
	CSkillInfo* pSkillInfo = GetSkillMgr()->GetSkillInfo(iSkillID);
	if(!pSkillInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_SKILL_CS_LEARN() -- if(!pSkillInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iSkillID = %d\n", pPC->GetName(), pPC->GetCharID(), iSkillID);
		SC_ERROR(szError);
		return DEFAULT_ERROR_ID;
	}

	// Åä±ÛÇü ½ºÅ³ÀÎÁö °Ë»ç
	if(!pSkillInfo->m_iLearnType)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_SKILL_CS_LEARN() -- if(!pSkillInfo->pSkillInfo->m_iLearnType) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iSkillID = %d\n", pPC->GetName(), pPC->GetCharID(), iSkillID);
		SC_ERROR(szError);
		return DEFAULT_ERROR_ID;
	}

	//
	if(pSkillInfo->m_iReqEly != iUsingEly) return DEFAULT_ERROR_ID;
	
	// 2007.04.12 dhpark ¿ìÇ¥ ¾ÆÀÌÅÛ¾ÆÀÌµð Ã¼Å© -- Å¬¶óÀÌ¾ðÆ®¿¡¼­ ¾ÆÀÌÅÛ¾ÆÀÌµð¸¦ ¾È¹ÞÀ¸¹Ç·Î ¼­¹ö¿¡¼­ Æ÷Áö¼ÇÁ¤º¸¸¦ ¾ÆÀÌÅÛÀ» Ã£¾Æ³»¼­ ºñ±³ÇÕ´Ï´Ù.
	CONTAINER_ITEM tSrcItem = {CONTAINER_TYPE_INVALID,0,0,};
	DBPCItem DBTrashItem = {0,};

	if(pSkillInfo->m_stReqItem.iItemID)
	{
		// Item °ËÁõ
		if(!pPC->MakeContainerItem(tTrashItem.iContainerSlot.ContainerType, tTrashItem.iContainerSlot.SlotIndex,&tSrcItem)) return DEFAULT_ERROR_ID;		// ¿ìÇ¥¾ÆÀÌÅÛÀÌ Àß¸øµÇ¾ú½À´Ï´Ù.
		if(tSrcItem.Item.iStackCount<=0 || tSrcItem.Item.iItemNo == 0 ) return DEFAULT_ERROR_ID;	// ¿ìÇ¥¾ÆÀÌÅÛÀÌ Àß¸øµÇ¾ú½À´Ï´Ù.
		if(tSrcItem.Item.iItemID != pSkillInfo->m_stReqItem.iItemID)  return DEFAULT_ERROR_ID;		// ¿ìÇ¥¾ÆÀÌÅÛÀÌ Àß¸øµÇ¾ú½À´Ï´Ù.
		if(pPC->MakeContainerSlotItemForTrash(1, &tTrashItem, &DBTrashItem) < 1) return DEFAULT_ERROR_ID;
	}

	// Á¦¾à»çÇ×Ã¼Å©
	if( pPC->CheckRequire(pSkillInfo->m_stReqCmd, pSkillInfo->m_iReqCount) < LT_COMMAND_NO_ERR ) return false;

	__int64 iResultGMoney = pPC->GetMoney();
	if(pSkillInfo->m_iReqEly)
	{
		if(pPC->GetMoney() < iUsingEly) return DEFAULT_ERROR_ID;
		iResultGMoney = pPC->GetMoney() - pSkillInfo->m_iReqEly;
		if( iResultGMoney > MAX_MONEY || iResultGMoney < 0)
		{
			return DEFAULT_ERROR_ID;
		}
	}
	
	CSkill* pSkill = AddSkill(pPC, pSkillInfo);
	if(!pSkill)
	{
		return DEFAULT_ERROR_ID;
	}

	pPC->SetMoney(iResultGMoney);

	// Packet º¸³»±â
	CHAR_SKILL tSkill = {0,};
	pSkill->MakeData(tSkill);

	// DB °»½ÅMsg º¸³»±â
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return DEFAULT_ERROR_ID;

	pMsg->Init(SKILL_SD_LEARN);
	*pMsg << pPC->GetCharID();
	pMsg->PushBack(&tSkill,sizeof(CHAR_SKILL));
	*pMsg << pSkillInfo->m_iBaseSlv;
	*pMsg << pSkillInfo->m_iSaveCheck;
	*pMsg << pPC->GetSkillPoint();
	*pMsg << iResultGMoney;
	pMsg->PushBack(&tTrashItem,sizeof(TRASH_ITEM));
	pMsg->PushBack(&DBTrashItem,sizeof(DBPCItem));

	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		pSkill->SetLearn(false);
		TCHAR szError[500] = {0,};
		sprintf(szError, "Skill Add Fail Char [%s,%d] %d %d %d %d\n", pPC->GetName(), pPC->GetCharID(), pSkill->GetBaseLv(), pSkill->GetCurrLv(), pSkill->GetEffLv(), pSkill->GetNo() );
		SC_ERROR(szError);

		GetDBJobQueueEx()->Free(pMsg);
		return DEFAULT_ERROR_ID;
	}

	//	// GU_ID			iInstanceID;
		// CHAR_SKILL       stSkillInfo;
		// __int64			iCurEly;
		// TRASH_ITEM		stUseItem;

	CPacketComposer packet(SKILL_SC_LEARN);
	packet << (GLOBAL_STRING_ID) 0;
	packet << pPC->GetGUID();
	packet.PushBack(&tSkill, sizeof(CHAR_SKILL));
	packet << iResultGMoney;
	packet.PushBack(&tTrashItem, sizeof(TRASH_ITEM));
	SENDPACKET2(pPC,packet);
	return 0;
}

// ¿ëµµ
//  \\Belos\FileServerShare\01_°ÔÀÓ ±âÈ¹¹®¼­\02_½Ã½ºÅÛ±âÈ¹¹®¼­\Skill\½ºÅ³ ·¹º§ ÀÌº¥Æ® ¹®¼­ ÂüÁ¶.
//      designed by À¯¸í»ó.
//	4.½ºÅ³ ÃÊ±âÈ­ ÀÌº¥Æ®
//		A.	Æ¯Á¤ ÀÌº¥Æ®¿¡ µû¸¥ ½ºÅ³ ÃÊ±âÈ­ ÀÌº¥Æ® ½ÃÀÛ
//			i.	¾ÆÀÌÅÛ »ç¿ë µîµî(¹ÌÁ¤)
//		B.	ÀúÀåÇÏ°í ÀÖ´Â ½ºÅ³ÀÇ SaveCheck °ªÀ» ÂüÁ¶
//			i.	0ÀÏ °æ¿ì ÇØ´ç ½ºÅ³ »èÁ¦
//			ii.	1ÀÏ °æ¿ì ½ºÅ³ ÀúÀå
//		C.	ÀúÀåµÈ ½ºÅ³µéÀº ÇØ´ç ½ºÅ³ÀÇ BaseSlv °ªÀ¸·Î º¯°æ
//		D.	½ºÅ³ Æ÷ÀÎÆ® ¼öÄ¡
//			i.	½ºÅ³ Æ÷ÀÎÆ® ¼öÄ¡ = Ä³¸¯ÅÍ Lv - 1 
bool CPCMain::InitSkillPoint(CPC* pPC)
{
	if(!pPC) return false;

	short iBaseSkillPoint = GetCreateAvatarInfoManager()->GetSkillPoint(pPC->GetClass(), pPC->GetGender());
	short iSkillPoint = GetLevelUpMgr()->GetAccSkillPoint(static_cast<UINT16>(pPC->GetLevel()), static_cast<UINT8>(pPC->GetClass())) +  iBaseSkillPoint ;

	CSkillHandler::CHAR_SKILL_LIST& CharSkillList = pPC->GetSkillList();
	CSkillHandler::CHAR_SKILL_LIST::iterator itrSkill;

	CSkill* pSkill = NULL;

	itrSkill = CharSkillList.begin();
	while(itrSkill != CharSkillList.end())
	{
		pSkill = (*itrSkill).second;

		if(pSkill->IsLearn())
		{
			CSkillInfo *pSkillInfo = GetSkillMgr()->GetSkillInfo(pSkill->GetID());

			if(pSkillInfo && ( pSkillInfo->m_iSaveCheck == SKILL_SAVE_GENERAL || pSkillInfo->m_iSaveCheck == 0 ))
			{
				// Effect Áö¿ì±â
				// ÆÐ½Ãºê ½ºÅ³ÀÎ °æ¿ì, Åä±Û ½ºÅ³ÀÎ °æ¿ì
				if(pSkillInfo->CheckActiveType(ACTIVE_PASSIVE) || pSkillInfo->CheckActiveType(ACTIVE_TOGGLE))
				{
					RemoveEffectByEffectID(pPC, pSkillInfo->m_iTotalSelfEffect ,pSkillInfo->m_SelfEffectList);
#ifdef __ADD_SKILLLEVELUP_USING_ELY
					ResetPassiveSkillStatus(pPC, pSkill->GetCurrLv(), pSkillInfo->m_iTotalStatusCnt, pSkillInfo->m_StatusList);
#endif
				}

				if( pSkillInfo->m_iSaveCheck == SKILL_SAVE_GENERAL ) // ÀúÀåÇÏ°í ÃÊ±âÈ­½Ã À¯ÁöÇØ¾ßÇÔ
				{
					pSkill->SetBaseLv(pSkillInfo->m_iBaseSlv);
					UsePassiveSkill(pPC, pSkill);
				}
				else if(pSkillInfo->m_iSaveCheck == 0)
				{
					pSkill->SetBaseLv(0);	// 
					pSkill->SetLearn(false);
					continue;
				}
			}
		}
		++itrSkill;
	}

	pPC->SetSkillPoint( iSkillPoint + pPC->GetExtendSkillPoint());

	return true;

}

bool CPCMain::InitSkillAndSending(CPC *pPC)
{
	if(!InitSkillPoint(pPC)) return false;
	// DB Msg
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return false;

	pMsg->Init(SKILL_SD_INIT);
	*pMsg << pPC->GetCharID();
	*pMsg << pPC->GetSkillPoint();
	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		/** Logging */
		return false;
	}

	// Packet º¸³»±â
	CPacketComposer packet(SKILL_SC_INIT);
	packet.Init(SKILL_SC_INIT);
	packet << pPC->GetGUID();
	packet << pPC->GetSkillPoint();
	SENDPACKET2(pPC,packet);
	return true;
}


bool CPCMain::InitItemMixSkill(CPC *pPC, bool bInitExp /* = true */)
{
	if(!pPC) return false;

	CSkillHandler::CHAR_SKILL_LIST& CharSkillList = pPC->GetSkillList();
	CSkillHandler::CHAR_SKILL_LIST::iterator itrSkill;

	CSkill* pSkill = NULL;

	itrSkill = CharSkillList.begin();
	while(itrSkill != CharSkillList.end())
	{
		pSkill = (*itrSkill).second;

		if(pSkill->IsLearn())
		{
			CSkillInfo *pSkillInfo = GetSkillMgr()->GetSkillInfo(pSkill->GetID());

			if(pSkillInfo && pSkillInfo->m_iSaveCheck == SKILL_SAVE_ITEMMIX )
			{
				// Effect Áö¿ì±â
				// ÆÐ½Ãºê ½ºÅ³ÀÎ °æ¿ì, Åä±Û ½ºÅ³ÀÎ °æ¿ì
				if(pSkillInfo->CheckActiveType(ACTIVE_PASSIVE) || pSkillInfo->CheckActiveType(ACTIVE_TOGGLE))
				{
					RemoveEffectByEffectID(pPC, pSkillInfo->m_iTotalSelfEffect ,pSkillInfo->m_SelfEffectList);
				}

				pSkill->SetBaseLv(0);	// 
				pSkill->SetLearn(false);
				continue;
			}
		}
		++itrSkill;
	}

	if(bInitExp)
	{
		pPC->GetItemMixInfo()->iCurExp = 0;
		pPC->GetItemMixInfo()->iLv = 1;
		pPC->GetItemMixInfo()->iMinExp = GetItemMixManager()->GetMinExp(pPC->GetItemMixInfo()->iLv);
		pPC->GetItemMixInfo()->iMaxExp = GetItemMixManager()->GetMaxExp(pPC->GetItemMixInfo()->iLv);
	}

	// DB Msg
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return false;

	pMsg->Init(SKILL_SD_INIT_ITEMMIX);
	*pMsg << pPC->GetCharID();
	pMsg->PushBack(pPC->GetItemMixInfo(), sizeof(ITEMMIX_INFO)); 
	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		/** Logging */
		return false;
	}

	// Packet º¸³»±â
	CPacketComposer packet(SKILL_SC_INIT_ITEMMIX);
	packet.Init(SKILL_SC_INIT_ITEMMIX);
	packet << pPC->GetGUID();
	packet.PushBack(pPC->GetItemMixInfo(), sizeof(ITEMMIX_INFO)); 
	SENDPACKET2(pPC,packet);
	return true;
}

bool CPCMain::InitSelectiveSkillAndSending(CPC *pPC, UINT32 iInitSave)
{
	// 0,1 ¹ø À§Ä¡ÀÇ °ªÀº ¹«Á¶°Ç Á¦¿Ü ÇØ¾ß ÇÑ´Ù. (0,1,2)
	UINT32 uiMaskFlag = iInitSave - (iInitSave & (1 << 0)) - (iInitSave & (1 << 1));
	if(uiMaskFlag <= 2)
		return false;

	if(!InitSelectiveSkillPoint(pPC, uiMaskFlag)) return false;

	// DB Msg
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return false;

	pMsg->Init(SKILL_SD_INIT_SELECTIVE);
	*pMsg << pPC->GetCharID();
	*pMsg << uiMaskFlag;
	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		/** Logging */
		return false;
	}

	// Packet º¸³»±â
	CPacketComposer packet(SKILL_SC_INIT_SELECTIVE);
	packet.Init(SKILL_SC_INIT_SELECTIVE);
	packet << pPC->GetGUID();
	packet << uiMaskFlag;
	SENDPACKET2(pPC,packet);
	return true;
}

bool CPCMain::InitSelectiveSkillPoint(CPC* pPC, UINT32 iMaskingFlag)
{
	if(!pPC) return false;

	short iBaseSkillPoint = GetCreateAvatarInfoManager()->GetSkillPoint(pPC->GetClass(), pPC->GetGender());
	short iSkillPoint = GetLevelUpMgr()->GetAccSkillPoint(static_cast<UINT16>(pPC->GetLevel()), static_cast<UINT8>(pPC->GetClass())) +  iBaseSkillPoint ;

	CSkillHandler::CHAR_SKILL_LIST& CharSkillList = pPC->GetSkillList();
	CSkillHandler::CHAR_SKILL_LIST::iterator itrSkill;

	CSkill* pSkill = NULL;

	itrSkill = CharSkillList.begin();
	while(itrSkill != CharSkillList.end())
	{
		pSkill = (*itrSkill).second;

		if(pSkill->IsLearn())
		{
			CSkillInfo *pSkillInfo = GetSkillMgr()->GetSkillInfo(pSkill->GetID());

			//if(pSkillInfo && ( pSkillInfo->m_iSaveCheck == SKILL_SAVE_GENERAL || pSkillInfo->m_iSaveCheck == 0 ))
			if(pSkillInfo)
			{
				if(pSkillInfo->m_iSaveCheck != 0 && pSkillInfo->m_iSaveCheck == (pSkillInfo->m_iSaveCheck & iMaskingFlag))
				{
					// Effect Áö¿ì±â
					// ÆÐ½Ãºê ½ºÅ³ÀÎ °æ¿ì, Åä±Û ½ºÅ³ÀÎ °æ¿ì
					if(pSkillInfo->CheckActiveType(ACTIVE_PASSIVE) || pSkillInfo->CheckActiveType(ACTIVE_TOGGLE))
					{
						RemoveEffectByEffectID(pPC, pSkillInfo->m_iTotalSelfEffect ,pSkillInfo->m_SelfEffectList);
	#ifdef __ADD_SKILLLEVELUP_USING_ELY
						ResetPassiveSkillStatus(pPC, pSkill->GetCurrLv(), pSkillInfo->m_iTotalStatusCnt, pSkillInfo->m_StatusList);
	#endif
					}

					pSkill->SetBaseLv(0);	// 
					pSkill->SetLearn(false);
					continue;

					//if( pSkillInfo->m_iSaveCheck == SKILL_SAVE_GENERAL ) // ÀúÀåÇÏ°í ÃÊ±âÈ­½Ã À¯ÁöÇØ¾ßÇÔ
					//{
					//	pSkill->SetBaseLv(pSkillInfo->m_iBaseSlv);
					//	UsePassiveSkill(pPC, pSkill);
					//}
					//else if(pSkillInfo->m_iSaveCheck == 0)
					//{
					//	pSkill->SetBaseLv(0);	// 
					//	pSkill->SetLearn(false);
					//	continue;
					//}
				}
			}
		}
		++itrSkill;
	}

	pPC->SetSkillPoint( iSkillPoint + pPC->GetExtendSkillPoint());

	return true;

}


bool CPCMain::UseWeddingSkill(CPC *pPC, int iSkillID, UINT8 iFacing)
{
	if(!pPC || iSkillID == 0) return false;

	CSkillInfo *pSkillInfo = GetSkillMgr()->GetSkillInfo(iSkillID);
	if(!pSkillInfo) return false;

	//CSkill* pSkill = pPC->GetSkill(iSkillID);
	//if(!pSkill ) return false;

	//if(!pSkill->IsLearn()) return false;
	if(!CheckUseSkill(pPC, pSkillInfo, 1)) return false;

	// ½ºÅ³ ¸ð¼Ç µî·Ï
	pPC->SetFacing((FACING)iFacing);
	if(!pPC->SetSkill(iSkillID)) return false;

	// ÄÞº¸¼¼ÆÃ
	//COMBO_INFO ComboInfo = {0,};
	//ComboInfo = pSkillInfo->m_ComboInfo;
	//ComboInfo.iAllowStart	= GetTickCount() + pSkillInfo->m_ComboInfo.iComboTimeDelay*100;
	//ComboInfo.iAllowEnd		= GetTickCount() + pSkillInfo->m_ComboInfo.iComboTime*100;
	//pPC->SetCombo(&ComboInfo);

	// ½ºÅ³ÀÌ ¾×¼Ç¿¡¼­ ¼º°øÇßÀ¸´Ï ½ºÅ³ ÆÐÅ¶À» º¸³À´Ï´Ù.
	pPC->SendWeddingSkillPacket(iSkillID);

	// ±âÁ¸¿¡ Ä³½ºÆÃ ÁßÀÌ¸é Ä³½ºÆÃÀ» Ãë¼ÒÇÑ´Ù.
	pPC->GetCastingHandler()->ClearCasting();

	// ¼Ò¸ð
	if(pSkillInfo->m_iConsumptionStatInfoCount> 0)
	{	
		pPC->ConsumeStat(pSkillInfo->m_iConsumptionStatInfoCount, pSkillInfo->m_ConsumptionStatInfo, 1);
		SendPacketForEffect((CPC*)pPC);
	}
	// ½Å±Ô Casting ¼¼ÆÃ
	SetCasting(pPC, 1, pSkillInfo, CPCMain::SkillEffectStart);

	// ÄðÅ¸ÀÓ Àû¿ë.
	pPC->ApplyCoolTime(MAX_SKILL_COOLTIME_INFO, pSkillInfo->m_CoolTimeInfo, 1);

	return true;
}

