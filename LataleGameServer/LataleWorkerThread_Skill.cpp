#include "stdafx.h"

#include "LataleGameLogicThread.h"

#include "pc.h"
#include "PCManager.h"
#include "WaitingListManager.h"

#include "../LataleGameLogic/ItemManager.h"
#include "../LataleGameLogic/ItemInfo.h"
#include "../LataleGameLogic/PVPIndunManager.h"

extern int g_iServerType;

#include "PCMain.h"


#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

DEFINE_PACKET_PROC2(SKILL_CS_USING,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	int iSkillID;
	UINT8 iFacing;
	
	GETVALUE(iSkillID);
	GETVALUE(iFacing);

	if(!pPC) return ;
	// «√∑π¿ÃæÓ∞° ƒ≥Ω¨º• ªÛ≈¬∏È æ◊º« ∫“∞°
	if(pPC->CheckDoing(DOING_CASHSHOP))
	{
		char szError[512] = {0,};
		sprintf(szError, " CharName = %s[%d] CashShop ªÛ≈¬¡ﬂ\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 2007.12.11 dhpark PVPº≠πˆ¿Œ ∞ÊøÏ PVP«√∑π¿ÃªÛ≈¬∞° æ∆¥œ∏È æ◊º«∫“∞°
	if(PEERTYPE_SERVER_PS == g_iServerType)
	{
		CPVPIndun* pPVPIndun = GetPVPIndunMgr()->Find(pPC->GetIndunID());
		if(!pPVPIndun) return;
		if(PVP_STATUS_PLAY != pPVPIndun->GetStatus()) return;
	}
	if (pPC->IsChangeAspect() || pPC->IsRidePet())
	{
		// ±‰…Ì≤ªƒ‹ πººƒ‹
		CPacketComposer packet(SKILL_SC_USING);
		packet << LT_ERROR_FAILED;
		SENDPACKET2(pPC, packet);
		return;
	}

	if(!CPCMain::UseSkill(pPC,iSkillID,iFacing))
	{
		CPacketComposer packet(SKILL_SC_USING);
		packet << LT_ERROR_FAILED;
		SENDPACKET2(pPC, packet);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(ITEMSKILL_CS_USING,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	CONTAINER_SLOT	stItemPos;
	int				iSkillID;
	UINT8			iFacing;
	
	GETDATA(&stItemPos, sizeof(CONTAINER_SLOT));
	GETVALUE(iSkillID);
	GETVALUE(iFacing);

	if(!pPC) return ;

	// «√∑π¿ÃæÓ∞° ƒ≥Ω¨º• ªÛ≈¬∏È æ◊º« ∫“∞°
	if(pPC->CheckDoing(DOING_CASHSHOP))
	{
		char szError[512] = {0,};
		sprintf(szError, " CharName = %s[%d] CashShop ªÛ≈¬¡ﬂ\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 2007.12.11 dhpark PVPº≠πˆ¿Œ ∞ÊøÏ PVP«√∑π¿ÃªÛ≈¬∞° æ∆¥œ∏È æ◊º«∫“∞°
	if(PEERTYPE_SERVER_PS == g_iServerType)
	{
		CPVPIndun* pPVPIndun = GetPVPIndunMgr()->Find(pPC->GetIndunID());
		if(!pPVPIndun) return;
		if(PVP_STATUS_PLAY != pPVPIndun->GetStatus()) return;
	}

	if(!CPCMain::UseItemSkill(pPC, &stItemPos, iSkillID, iFacing))
	{
		CPCMain::SendPacket_ITEMSKILL_SC_USING(pPC, DEFAULT_ERROR_ID);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(SKILL_CS_LVUP,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	int iSkillID;
	GETVALUE(iSkillID);

	if(!pPC) return ;
	// «√∑π¿ÃæÓ∞° ƒ≥Ω¨º• ªÛ≈¬∏È æ◊º« ∫“∞°
	if(pPC->CheckDoing(DOING_CASHSHOP))
	{
		char szError[512] = {0,};
		sprintf(szError, " CharName = %s[%d] CashShop ªÛ≈¬¡ﬂ\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

#ifdef __ADD_SKILLLEVELUP_USING_ELY
	if(!CPCMain::UpgradeSkill(pPC, iSkillID))
	{
		CPacketComposer packet(SKILL_SC_LVUP);
		packet << (UINT8)LT_ERROR_INVALID_ACTION;
		packet << pPC->GetGUID();
		packet << pPC->GetSkillPoint();
		SENDPACKET2(pPC,packet);
	}
#else
	CPCMain::UpgradeSkill(pPC, iSkillID);
#endif
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(SKILL_CS_OFFTOGGLE,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	int iSkillID;

	GETVALUE(iSkillID);

	CPCMain::Proc_SKILL_CS_OFFTOGGLE(pPC, iSkillID);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(SKILL_CS_LEARN,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC) return ;

	TRASH_ITEM	tTrashItem	;
	int			iSkillID	= 0;
	int			iUsingEly	= 0;

	GETVALUE(iSkillID);
	GETVALUE(iUsingEly);
	ZeroMemory(&tTrashItem, sizeof(TRASH_ITEM));
	GETDATA(&tTrashItem, sizeof(TRASH_ITEM));

	// «√∑π¿ÃæÓ∞° ƒ≥Ω¨º• ªÛ≈¬∏È æ◊º« ∫“∞°
	if(pPC->CheckDoing(DOING_CASHSHOP))
	{
		char szError[512] = {0,};
		sprintf(szError, " CharName = %s[%d] CashShop ªÛ≈¬¡ﬂ\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}
	GLOBAL_STRING_ID iErrorMsg = CPCMain::Proc_SKILL_CS_LEARN(pPC, iSkillID, tTrashItem, iUsingEly);
	if(iErrorMsg)
	{
		CPacketComposer packet(SKILL_SC_LEARN);
		packet << (GLOBAL_STRING_ID) iErrorMsg;
		packet << pPC->GetGUID();
		SENDPACKET2(pPC,packet);
	}
	
}
DEFINE_PACKET_END()

