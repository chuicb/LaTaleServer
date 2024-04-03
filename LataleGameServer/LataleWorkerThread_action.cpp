// LataleWorkerThread_Action.cpp

#include "stdafx.h"

#include "LataleGameLogicThread.h"
#include "LT_Error.h"

#include "../LataleMapLoader/SPCommandConvert.h"

#include "pc.h"
#include "PCManager.h"

#include "LTAutoPtr.h"

#include "PCMain.h"
#include "../LataleGameLogic/Motion.h"
#include "../LataleGameLogic/Skill.h"
#include "../LataleGameLogic/MotionManager.h"
#include "../LataleGameLogic/PVPIndunManager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern int g_iServerType;

DEFINE_PACKET_PROC2(ACTION_CS_COMMAND,pPC)			// MOVE/STOP/JUMP/ATTACK
{
	CLTAutoPtr<CPC> apPC(pPC);

	RESULTCODE resultCode	= LT_NO_ERROR;
	//CHARID charID	= pPC->GetCharID();

	// »õ·Î¿î Command ÀúÀå. ½Ç°è»êÀº Process()¿¡¼­.
	//
	
	UINT64 uiCommandBuf;
	UINT uiSequenceIndex;

	GETVALUE(uiCommandBuf);
	GETVALUE(uiSequenceIndex);

	bool bSuccess = true;

	if(!pPC) return ;

	// ÇÃ·¹ÀÌ¾î°¡ Ä³½¬¼¥ »óÅÂ¸é ¾×¼Ç ºÒ°¡
	if(pPC->CheckDoing(DOING_CASHSHOP))
	{
		char szError[512] = {0,};
		sprintf(szError, " CharName = %s[%d] CashShop »óÅÂÁß\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 2007.12.11 dhpark PVP¼­¹öÀÎ °æ¿ì PVPÇÃ·¹ÀÌ»óÅÂ°¡ ¾Æ´Ï¸é ¾×¼ÇºÒ°¡
	if(PEERTYPE_SERVER_PS == g_iServerType)
	{
		CPVPIndun* pPVPIndun = GetPVPIndunMgr()->Find(pPC->GetIndunID());
		if(!pPVPIndun) return;
		if(PVP_STATUS_PLAY != pPVPIndun->GetStatus()) return;
	}

	if (pPC->IsChangeAspect() && uiCommandBuf != 0)
	{
		const UINT64		filter		=	ACTION_ATTACK_SPEEDY | ACTION_ATTACK_MIGHTY | ACTION_BEATTACKED 
											| ACTION_CRITICAL_BEATTACKED | ACTION_GUARD | ACTION_LOOTING
											| ACTION_LOOTING_WAIT | ACTION_LOOTING_STAND | ACTION_SIT_DOWN
											| ACTION_SIT_WAIT | ACTION_BEATTACKED_DOWN
											| ACTION_BEATTACKED_DOWN_STAND | ACTION_SKILL | ACTION_GUARD_DAMAGE;
		// Íæ¼Ò´¦ÓÚ±äÉí×´Ì¬£¬¹ýÂËµôÏûÏ¢
		if (uiCommandBuf & (ACTION_RUN_LEFT | ACTION_RUN_RIGHT))
		{
			// Èç¹ûÊ¹ÅÜ¶¯
			if (uiCommandBuf & (ACTION_ATTACK_SPEEDY | ACTION_ATTACK_MIGHTY))
			{
				uiCommandBuf	= uiCommandBuf;
			}
		}
		uiCommandBuf		&= ~filter;
		if (uiCommandBuf == 0)
		{
			CPacketComposer packet(ACTION_SC_COMMAND);
			resultCode = LT_ERROR_FAILED;
			packet << resultCode;
			packet << pPC->GetGUID();
			SENDPACKET2(pPC, packet);
			return;
		}
	}
	if (pPC->IsRidePet() && uiCommandBuf != 0)
	{
		const UINT64		filter		=	ACTION_VERTICAL_STOP | ACTION_HANGING_STOP | ACTION_MOVE_LEFT
											| ACTION_MOVE_RIGHT | ACTION_MOVE_JUMP | ACTION_MOVE_DROP
											| ACTION_MOVE_LAND | ACTION_MOVE_UP | ACTION_MOVE_DOWN
											| ACTION_MOVE_HANGING_LEFT | ACTION_MOVE_HANGING_RIGHT
											| ACTION_RUN_LEFT | ACTION_RUN_RIGHT | ACTION_RUN_STOP
											| ACTION_DEAD | ACTION_BEATTACKED | ACTION_BEATTACKED_DOWN
											| ACTION_BEATTACKED_DOWN_STAND | ACTION_SIT_DOWN | ACTION_SIT_WAIT
											| ACTION_SIT_STAND;
		uiCommandBuf		&= filter;
		if (uiCommandBuf == 0)
		{
			CPacketComposer packet(ACTION_SC_COMMAND);
			resultCode = LT_ERROR_FAILED;
			packet << resultCode;
			packet << pPC->GetGUID();
			SENDPACKET2(pPC, packet);
			return;
		}
	}

	//Á×Àº »óÅÂÀÌ¸é, ÀÌµ¿ ºÒ°¡
	if( pPC->IsDead() || !pPC->GetCoordPhysics()->IsActionChange(uiCommandBuf) )
		bSuccess = false;
	else
	{

		// ÄÞº¸»óÈ²¾Æ´Ï¸é ÇØ´ç°ø°Ý¾×¼ÇÀº Çã¿ëµÇÁö ¾ÊÀ½.
		//--------------------------------------------
		// °ø°Ý¾×¼ÇÁß¿¡ °ø°Ý¾×¼ÇÀÌ µé¾î¿ÔÀ»¶§ ÀÌÀü°ø°ÝÀÇ ÄÞº¸°ø°ÝÀÎÁö Ã¼Å©ÇØ¼­ Çã¿ë ±×·¸Áö ¾ÊÀº °æ¿ì´Â ºÒ°¡
		if( pPC->IsComboChecking(uiCommandBuf))
		{
			if(pPC->GetNextComboInfo()->iComboApplyID)
			{
				unsigned int uiAniIndex = pPC->GetAnimationIndex(uiSequenceIndex, false);;
				CMotionInfo* pMotionInfo = GetMotionMgr()->GetMotionInfo(uiAniIndex);
				if (NULL == pMotionInfo)
				{
					bSuccess = false;
				}
				else
				{
					if( pMotionInfo->m_ComboInfo.iComboID == pPC->GetNextComboInfo()->iComboApplyID)
					{
						// ½Ã°£ Ã¼Å©
						DWORD iCurrTime = GetTickCount();
						if( pPC->GetNextComboInfo()->iAllowStart > iCurrTime || 
							iCurrTime > pPC->GetNextComboInfo()->iAllowEnd )
						{
#if _DEBUG
							DebugPrint("timeover %u %u %u %u \n", uiAniIndex, pPC->GetNextComboInfo()->iAllowStart,iCurrTime, pPC->GetNextComboInfo()->iAllowEnd);
#endif
							bSuccess = false;
						}
					}
					else
					{ 
#if _DEBUG
						DebugPrint("pMotionInfo->m_ComboInfo.iComboID == pPC->GetNextComboInfo()->iComboApplyID \n");
#endif
						bSuccess = false;
					}

				}
			}
			else
			{
#if _DEBUG
				//	bool		bComboCheck;
				//int			iComboID;
				//int			iComboTimeDelay;
				//int			iComboTime;
				//int			iComboApplyID;
				//DWORD		iAllowStart;
				//DWORD		iAllowEnd;
				DebugPrint("COMBO_INFO [%d %d %d %d %u %u]\n", pPC->GetNextComboInfo()->iComboID, pPC->GetNextComboInfo()->iComboTimeDelay, pPC->GetNextComboInfo()->iComboTime, pPC->GetNextComboInfo()->iComboApplyID, pPC->GetNextComboInfo()->iAllowStart, pPC->GetNextComboInfo()->iAllowEnd);
#endif
				bSuccess = false;
			}
		}

		if(bSuccess)
		{
			pPC->SetRevAttackIndex(uiSequenceIndex);
			bSuccess = pPC->SetAction(uiCommandBuf);
		}
	}
	
	if( !bSuccess )
	{
		CPacketComposer packet(ACTION_SC_COMMAND);
		resultCode = LT_ERROR_FAILED;
		packet << resultCode;
		packet << pPC->GetGUID();
		SENDPACKET2(pPC, packet);
	}
}
DEFINE_PACKET_END()
