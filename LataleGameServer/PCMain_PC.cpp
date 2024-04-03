#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"
#include "pcmain.h"
#include "NPCManager.h"
#include "../LataleGameLogic/ClassInfoManager.h"
#include ".\marriageinfo.h"
#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern WORLD_ID g_WorldID;
extern int g_iOSPMode;
#include "ConnectorGS2MS.h"
extern CConnectorGS2MS g_Connector2MS;
// PCÀÇ »óÅÂÁß µ· ÀúÀå(DB)
// PCSTATUS_SD_MONEY,
// CHARID			CharID;			// PCÀÇ DBÅ°
// UINT64			uiMoney;		// PCÀÇ µ·
void CPCMain::SendPacket_PCSTATUS_SD_MONEY(CPC* pPC, UINT64 uiMoney)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(PCSTATUS_SD_MONEY);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(uiMoney);
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// PCÀÇ »óÅÂÁß °æÇèÄ¡ ÀúÀå(DB)
// PCSTATUS_SD_EXP,
// CHARID			CharID;			// PCÀÇ DBÅ°
// EXP				Exp;			// PCÀÇ °æÇèÄ¡
void CPCMain::SendPacket_PCSTATUS_SD_EXP(CPC* pPC, EXP Exp)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(PCSTATUS_SD_EXP);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(Exp);
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// PCÀÇ »óÅÂÁß À§Ä¡ ÀúÀå(DB)
// PCSTATUS_SD_POS,
// CHARID			CharID;			// PCÀÇ DBÅ°
// PCSTATUS_POS		stPos;			// PCÀ§Ä¡
void CPCMain::SendPacket_PCSTATUS_SD_POS(UINT32 CharID, PCSTATUS_POS* pPos)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(PCSTATUS_SD_POS);
	pMsg->PushBack(CharID);
	pMsg->PushBack(pPos, sizeof(PCSTATUS_POS));
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// PCÀÇ »óÅÂÁß °æÇèÄ¡, ·¹º§, ½ºÅ³Æ÷ÀÎÆ® ÀúÀå(DB) -- ·¹º§¾÷/´Ù¿î½Ã »ç¿ëµÊ
// PCSTATUS_SD_LEVELUPDOWN,
// CHARID			CharID;			// PCÀÇ DBÅ°
// EXP				Exp;			// PCÀÇ °æÇèÄ¡
// UINT16			uiLV;			// PCÀÇ ·¹º§
// short			sSkillPoint;	// PCÀÇ ½ºÅ³Æ÷ÀÎÆ®
// TCHAR			szCharName[LEN_NAME+1];
void CPCMain::SendPacket_PCSTATUS_SD_LEVELUPDOWN(CPC* pPC, EXP Exp, UINT16 uiLV, short sSkillPoint)
{
	short Stat[STAT_TOTAL];

	Stat[STAT_LUK] = pPC->GetBasicValue(ABILITY_LUK);
	Stat[STAT_ATK] = pPC->GetBasicValue(ABILITY_ATK);
	Stat[STAT_DEF] = pPC->GetBasicValue(ABILITY_DEF);
	Stat[STAT_ELE] = pPC->GetBasicValue(ABILITY_ELE);

	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(PCSTATUS_SD_LEVELUPDOWN);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(Exp);
	pMsg->PushBack(uiLV);
	pMsg->PushBack(sSkillPoint);
	pMsg->PushBack(Stat, sizeof(short)*STAT_TOTAL);

	// add by hoshim at 2006/2/24
	//{
		DECLARE_VAR(TCHAR,szCharName,MAX_LEN_NAME);
		_tcsncpy(szCharName,pPC->GetName(),LEN_NAME);
		pMsg->PushBack(szCharName,LEN_NAME+1);				// include NULL
	//}

	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// PCÀÇ »óÅÂ¸¦ ¸ðµÎ ÀúÀåÇÕ´Ï´Ù. ·Î±×¾Æ¿ô½Ã »ç¿ëÇÕ´Ï´Ù.
// PCSTATUS_SD_LOGOUT,
// CHARID			CharID;			// PCÀÇ DBÅ°
// DBDataPC			stDBDataPC;		// PCÀÇ ¸ðµç »óÅÂ°ªµé(tbluPC)
void CPCMain::SendPacket_PCSTATUS_SD_LOGOUT(CPC* pPC, DBDataPC* pDBDataPC, UINT32 uiSessionID,__int64 iStorageMoney, PVP_STATUS& stPVPStatus)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg)
	{
		ErrorLog("******SendPacket_PCSTATUS_SD_LOGOUT:: if(!pMsg) -- uiSessionID = %u, InstanceID = %u, Name = %s\n", uiSessionID, pPC->GetID(), pPC->GetName());
		return;
	}
	
	pMsg->Init(PCSTATUS_SD_LOGOUT);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(pDBDataPC, sizeof(DBDataPC));
	pMsg->PushBack(uiSessionID);
	pMsg->PushBack(iStorageMoney);
	pMsg->PushBack(&stPVPStatus, sizeof(PVP_STATUS));

	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		ErrorLog("******SendPacket_PCSTATUS_SD_LOGOUT:: if(!GetDBJobQueueEx()->AddDBJob(pMsg)) -- uiSessionID = %u, InstanceID = %u, Name = %s\n", uiSessionID, pPC->GetID(), pPC->GetName());
		GetDBJobQueueEx()->Free(pMsg);
	}
}

// PCÀÇ »óÅÂÁß ¸í¼ºÄ¡ ÀúÀå(DB)
// PCSTATUS_SD_FAME,
// CHARID			CharID;			// PCÀÇ DBÅ°
// short			sFame;			// PCÀÇ ¸í¼ºÄ¡
void CPCMain::SendPacket_PCSTATUS_SD_FAME(CPC* pPC, short sFame)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(PCSTATUS_SD_FAME);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(sFame);
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// PCÀÇ »óÅÂÁß Å¸ÀÌÆ²¾ÆÀÌµð ÀúÀå(DB)
// PCSTATUS_SD_POS,
// CHARID			CharID;			// PCÀÇ DBÅ°
// UINT32			uiTitleID;		// ÀåÂøÇÒ Å¸ÀÌÆ²¾ÆÀÌµð
void CPCMain::SendPacket_PCSTATUS_SD_TITLEID(CPC* pPC, UINT32 uiTitleID)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(PCSTATUS_SD_TITLEID);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(uiTitleID);
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// LevelUP Á¤º¸ °»½Å(DB)
void CPCMain::SendPacket_PCSTATUS_SD_CHARINFO_LEVELUP(WORLD_ID worldID,TCHAR* pszCharName, UINT8 iClassType, UINT16 uiLevel,UINT64 uiMoney,UINT64 uiStorageMoney,UINT64 uiExp, PVP_STATUS& stPVPStatus)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;

	pMsg->Init(PCSTATUS_SD_CHARINFO_LEVELUP);
	pMsg->PushBack(worldID);
	pMsg->PushBack(pszCharName,LEN_NAME+1);
	pMsg->PushBack(iClassType);
	pMsg->PushBack(uiLevel);
	pMsg->PushBack(uiMoney);
	pMsg->PushBack(uiStorageMoney);
	pMsg->PushBack(uiExp);
	pMsg->PushBack(&stPVPStatus, sizeof(PVP_STATUS));

	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) 
		GetDBJobQueueEx()->Free(pMsg);
}


////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.30 dhpark
// Note		: PCÀÇ »óÅÂÁß µ· ÀúÀå(DB)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_PCSTATUS_SD_MONEY(CHARID CharID, UINT64 uiMoney)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		SC_ERROR("Proc_PCSTATUS_SD_MONEY() -- if(!pGameDB)\n");
		assert(pGameDB);
		return;
	}

	if(!pGameDB->Ex_PCStatus_Money(CharID, uiMoney))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_PCSTATUS_SD_MONEY() -- if(!pGameDB->Ex_PCStatus_Money())\n");
		SC_ERROR(szError);
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.30 dhpark
// Note		: PCÀÇ »óÅÂÁß °æÇèÄ¡ ÀúÀå(DB)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_PCSTATUS_SD_EXP(CHARID CharID, EXP Exp)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		SC_ERROR("Proc_PCSTATUS_SD_EXP() -- if(!pGameDB)\n");
		assert(pGameDB);
		return;
	}

	if(!pGameDB->Ex_PCStatus_Exp(CharID, Exp))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_PCSTATUS_SD_EXP() -- if(!pGameDB->Ex_PCStatus_Exp())\n");
		SC_ERROR(szError);
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.30 dhpark
// Note		: PCÀÇ »óÅÂÁß À§Ä¡ ÀúÀå(DB)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_PCSTATUS_SD_POS(CHARID CharID, PCSTATUS_POS* pPos)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		SC_ERROR("Proc_PCSTATUS_SD_POS() -- if(!pGameDB)\n");
		assert(pGameDB);
		return;
	}

	if(!pGameDB->Ex_PCStatus_Pos(CharID, pPos))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_PCSTATUS_SD_POS() -- if(!pGameDB->Ex_PCStatus_Pos())\n");
		SC_ERROR(szError);
	}
}
////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.10.06 dhpark
// Note		: PCÀÇ »óÅÂÁß °æÇèÄ¡, ·¹º§, ½ºÅ³Æ÷ÀÎÆ® ÀúÀå(DB) -- ·¹º§¾÷/´Ù¿î½Ã »ç¿ëµÊ
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_PCSTATUS_SD_LEVELUPDOWN(CHARID CharID, EXP Exp, UINT16 uiLV, short sSkillPoint, short Stat[],TCHAR* pszCharName)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		SC_ERROR("Proc_PCSTATUS_SD_LEVELUPDOWN() -- if(!pGameDB)\n");
		assert(pGameDB);
		return;
	}

	if(!pGameDB->Ex_PCStatus_LevelUpDown(CharID, Exp, uiLV, sSkillPoint, Stat))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_PCSTATUS_SD_LEVELUPDOWN() -- if(!pGameDB->Ex_PCStatus_LevelUpDown())\n");
		SC_ERROR(szError);
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.10.06 dhpark
// Note		: PCÀÇ »óÅÂ¸¦ ¸ðµÎ ÀúÀåÇÕ´Ï´Ù. ·Î±×¾Æ¿ô½Ã »ç¿ëÇÕ´Ï´Ù.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_PCSTATUS_SD_LOGOUT(CHARID CharID, DBDataPC* pDBDataPC,__int64 iStorageMoney, PVP_STATUS&	stPVPStatus)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		SC_ERROR("Proc_PCSTATUS_SD_LOGOUT() -- if(!pGameDB)\n");
		assert(pGameDB);
		return;
	}

	if(!pGameDB->Ex_PCStatus_Logout(CharID, pDBDataPC))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_PCSTATUS_SD_LOGOUT() -- if(!pGameDB->Ex_PCStatus_Logout())\n");
		SC_ERROR(szError);
	}

	CPCMain::Proc_PCSTATUS_SD_CHARINFO_LEVELUP(g_WorldID,pDBDataPC->szName,pDBDataPC->uiClass,pDBDataPC->uiLv,pDBDataPC->uiMoney,iStorageMoney,pDBDataPC->iExp, stPVPStatus);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.10.07 dhpark
// Note		: PCÀÇ »óÅÂÁß ¸í¼ºÄ¡ ÀúÀå(DB)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_PCSTATUS_SD_FAME(CHARID CharID, short sFame)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		SC_ERROR( "Proc_PCSTATUS_SD_FAME() -- if(!pGameDB)\n");
		assert(pGameDB);
		return;
	}

	if(!pGameDB->Ex_PCStatus_Fame(CharID, sFame))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_PCSTATUS_SD_FAME() -- if(!pGameDB->Ex_PCStatus_Fame())\n");
		SC_ERROR(szError);
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.04.03 dhpark
// Note		: PCÀÇ »óÅÂÁß Å¸ÀÌÆ²¾ÆÀÌµð ÀúÀå(DB)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_PCSTATUS_SD_TITLEID(CHARID CharID, UINT32 uiTitleID)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		SC_ERROR( "Proc_PCSTATUS_SD_TITLEID() -- if(!pGameDB)\n");
		assert(pGameDB);
		return;
	}

	if(!pGameDB->Ex_PCStatus_TitleID(CharID, uiTitleID))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_PCSTATUS_SD_TITLEID() -- if(!pGameDB->Ex_PCStatus_TitleID())\n");
		SC_ERROR(szError);
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.05.15 hoshim
// Note		: PCÀÇ ·¹º§¾÷ Á¤º¸¸¦ dbAccount::CharInfo¿¡ ÀúÀå
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_PCSTATUS_SD_CHARINFO_LEVELUP(WORLD_ID worldID,TCHAR* pszCharName, UINT8 ClassType, short uiLevel,__int64 uiMoney,__int64 uiStorageMoney, __int64 uiExp, PVP_STATUS& stPVPStatus)
{
	//if(g_iOSPMode == SITE_ACTOZ || g_iOSPMode == SITE_BUDDYBUDDY)
	{
		// dbAccount::CharInfo::Lv ¼öÁ¤
		CODBC4UserDB* pAccountDB = GetDBJobQueueThread()->GetUserDB();
		if(!pAccountDB)
		{
			SC_ERROR("Proc_PCSTATUS_SD_LEVELUPDOWN() -- if(!pAccountDB)\n");
			assert(pAccountDB);
			return;
		}
		RESULTCODE resultCode = LT_NO_ERROR;
		if(!pAccountDB->CharInfo_UpdateChar(worldID,pszCharName, ClassType, uiLevel,uiMoney,uiStorageMoney,uiExp, stPVPStatus, resultCode))
		{
			DECLARE_VAR(TCHAR,szError,MAX_PATH);
			sprintf(szError, "CharInfo_UpdateChar() failed. charName=[%s] lv=[%d]\n",pszCharName,uiLevel);
			SC_ERROR(szError);
		}
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.10 rowid
// Note		: »õ ÀÌº¥Æ®¹Ì¼Ç ¹ß°ß
////////////////////////////////////////////////////////////////////////////////
LogicError CPCMain::Proc_CHAR_CS_CHANGE_CLASS(CPC* pPC, int iClassChangeID, TRASH_ITEM& tTrashItem)
{
	// »óÅÂ °Ë»ç
	if(!pPC->CheckDoing(DOING_CUTIN)) return ErrInvalidDoing;
	if(pPC->IsBlock())	return ErrInvalidBlocking;
	if(pPC->IsDead()) return ErrCheckDead;


	// ÀÌº¥Æ®¹Ì¼ÇÁ¤º¸ °Ë»ç
	CClassChangeInfo* pClassChangeInfo = GetClassChangeManager()->GetInfo(iClassChangeID);
	if(!pClassChangeInfo) return ErrDataInfo;

	//  Á¦¾à »çÇ× Ã¼Å©
	if(pPC->CheckRequire(pClassChangeInfo->m_ReqCmd, pClassChangeInfo->m_iReqCount) < LT_COMMAND_NO_ERR) return ErrCheckRequire;

	DBPCItem tPCItem[MAX_CLASS_CHANGE_ITEM] = {0,};
	// º¸»ó¾ÆÀÌÅÛÀÇ DBÁ¤º¸¸¦ ¼¼ÆÃÇÕ´Ï´Ù. ¾ÆÀÌÅÛ°Ë»ç, ½½·Ô°Ë»ç
	ITEM arrItem[MAX_CLASS_CHANGE_ITEM];
	ZeroMemory(arrItem, sizeof(ITEM)*MAX_CLASS_CHANGE_ITEM);

	for(int i=0; i<pClassChangeInfo->m_iItemCount; i++)
	{
		CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(pClassChangeInfo->m_arrItem[i].iItemID);
		if(!pItemInfo)  return ErrInvalidItemInfo;
		arrItem[i] = pClassChangeInfo->m_arrItem[i];
		arrItem[i].iOptPoint = pItemInfo->GetOptPoint();
		MakeItemOption(arrItem[i].iItemID, arrItem[i].iRare, &arrItem[i], pItemInfo);
	}

	if(pPC->ReserveContainerSlotItem(pClassChangeInfo->m_iItemCount, arrItem, tPCItem) != pClassChangeInfo->m_iItemCount)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHAR_CS_CHANGE_CLASS() -- if(pPC->ReserveContainerSlotItem() <= 0) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iClassChangeID = %d \n", pPC->GetName(), pPC->GetCharID(), iClassChangeID);
		SC_ERROR(szError);

		return ErrInvalidItem;
	}

	// µ· Á¤º¸ ¸¸µé±â
	__int64 iResultGMoney = pPC->GetMoney();
#ifdef __USE_SAFE_ELY
	if(SAFE_ELY( pClassChangeInfo->m_iConsumeEly ))
	{
		iResultGMoney = iResultGMoney - pClassChangeInfo->m_iConsumeEly;
		if( UNSAFE_ELY(iResultGMoney) )	return ErrChangeMoney;
	}
#else
	if(pClassChangeInfo->m_iConsumeEly )
	{
		iResultGMoney = iResultGMoney - pClassChangeInfo->m_iConsumeEly;
		if( iResultGMoney < 0 )	return ErrChangeMoney;
	}
#endif
	
	// ¼Ò¸ð ¾ÆÀÌÅÛ °ËÁõ ¹× µ¥ÀÌÅ¸ ¸¸µé±â
	DBPCItem DBTrashItem = {0,};
	if(pClassChangeInfo->m_iConsumeItemID)
	{
		// Item °ËÁõ
		CONTAINER_ITEM tSrcItem = {CONTAINER_TYPE_INVALID,0,0,};
		if(!pPC->MakeContainerItem(tTrashItem.iContainerSlot.ContainerType, tTrashItem.iContainerSlot.SlotIndex,&tSrcItem)) 
			return ErrInvalidItem; // ¾ÆÀÌÅÛÀÌ ¾ø´Â °æ¿ì
		if(tSrcItem.Item.iStackCount<=0 || 
			tSrcItem.Item.iItemNo == 0 || 
			tSrcItem.Item.iItemID != pClassChangeInfo->m_iConsumeItemID) 
			return ErrInvalidItem; // ¾ÆÀÌÅÛÀÌ Á¸ÀçÇÏÁö¸¸ À¯È¿ÇÏÁö ¾ÊÀº°æ¿ì

		if(pPC->MakeContainerSlotItemForTrash(1, &tTrashItem, &DBTrashItem) <= 0) 
			return ErrMakeTrashDBData; 
	}

		// Ã£Àº ¹Ì¼ÇÇÃ·¡±×·Î ¼³Á¤
	if(!ChangeClass(pPC, pClassChangeInfo->m_iClassType))
	{
		return ErrFatalError;
	}

	/// DB Sending
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return ErrMemoryAllocation;

	pMsg->Init(CHAR_SD_CHANGE_CLASS);
	*pMsg << pPC->GetUserID();
	*pMsg << pPC->GetCharID();
	*pMsg << iClassChangeID;
	*pMsg << (UINT8)pClassChangeInfo->m_iClassType;
	*pMsg << pPC->GetSkillPoint();
	*pMsg << iResultGMoney;
	*pMsg << pClassChangeInfo->m_iItemCount;
	pMsg->PushBack(tPCItem, sizeof(DBPCItem)*pClassChangeInfo->m_iItemCount);
	pMsg->PushBack(&tTrashItem,sizeof(TRASH_ITEM));
	pMsg->PushBack(&DBTrashItem,sizeof(DBPCItem));

	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		return ErrPostDBJob;
	}

	// ºí·Ï»óÅÂ¸¦ ¼³Á¤ÇÕ´Ï´Ù.
	pPC->SetBlock();

	// µ·Á¤º¸
	pPC->SetMoney(iResultGMoney);

	return ErrNoError;

}


////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11. 12 rowid
// Note		: ÀüÁ÷ °á°ú
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::Proc_CHAR_DS_CHANGE_CLASS(CPC* pPC, UINT8 iNumOfItem, DBPCItem tDBPCItem[], DBPCItem& DBTrashItem, TRASH_ITEM& tTrashItem)
{
	// ¾ÆÀÌÅÛ ÁÖ±â
	for(int i = 0; i < iNumOfItem; ++i)
	{
		int iCreateCount = tDBPCItem[i].ItemData.iStackCount;

		CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(tDBPCItem[i].ItemData.iItemID);
		if(pItemInfo)
		{
			CItem *pItem = pPC->GetItem((CONTAINER_TYPE)tDBPCItem[i].ContainerInfo.ContainerType, (UINT8)tDBPCItem[i].ContainerInfo.SlotIndex);
			if(pItem)
			{
				// °»½Å.
				if(pItem->GetItemNo() == tDBPCItem[i].ItemData.iItemNo)
				{	
					iCreateCount = iCreateCount - pItem->GetStackNow();
				}
			}

			if(pPC->SetItemInfo(&tDBPCItem[i]))
			{
				// ÀüÁ÷¿¡ ÀÇÇÑ ¾ÆÀÌÅÛÀº ÀÏ¹Ý¾ÆÀÌÅÛ¸¸ ÁÙ¼ö ÀÖÀ½(±âÈ¹ÆÀ°úÇùÀÇ) 2007. 12. 17 
				Logging_Item(pPC, &tDBPCItem[i].ItemData, COSPPacket4Log::LOGTYPE_ITEM::GET_BY_CHANGE_CLASS ,iCreateCount);
			}
		}
	}
	

	// ¼Ò¸ð¸¶ÀÌÅÛ »èÁ¦ ÇàÀ§
	if(DBTrashItem.ItemData.iItemID)
	{
		CItemInfo *pUseItemInfo = GetItemInfoManager()->GetInfo(DBTrashItem.ItemData.iItemID);
		if(!pUseItemInfo) return false;
	
		if(pPC->TrashItem(tTrashItem.iContainerSlot.ContainerType,tTrashItem.iContainerSlot.SlotIndex,tTrashItem.iCount))
		{
			// Ä³½¬¾ÆÀÌÅÛ ÆÄ±« °¡´ÉÇÏµµ·Ï ¼³Á¤ 2007/01/16
			if(pUseItemInfo->m_bCash) 
			{
				Logging_CashItem(pPC, &DBTrashItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE, tTrashItem.iCount, 0,0, NULL,NULL);	
			}
			else if(pUseItemInfo->m_bLog) // ÀÏ¹Ý¾ÆÀÌÅÛÀÎ °æ¿ì´Â ·Î±×¸¦ ±â·Ï ÇØ¾ß ÇÏ´Â °æ¿ì¸¸ true ·Î ³Ñ¾î¿È
			{
				Logging_Item(pPC, &DBTrashItem.ItemData, COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM, tTrashItem.iCount, NULL,NULL);
			}
		}
	}

		// Mgmt ¿¡ ¾Ë¸²
	pPC->UpdateUserInfo();
	CPacketComposer packet(USER_GM_UPDATE_LEVELUP);
	packet << pPC->GetUserID();
	packet.PushBack(pPC->GetUser(), sizeof(ONLINE_USER_INFO));
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
#ifdef __ADD_CHATROOM		// 2008.04.15 Hoony		(´ëÈ­¹æ ¼­¹ö¿¡ Ä³¸¯ÅÍÀÇ ·¹º§ Á¤º¸ °»½Å)
	SendPacket_CHATROOM_GR_PCINFO_MODIFY(pPC);
#endif

	// À¯ÀúÀÇ ÀüÁ÷·Î±×
	Log_Char_Etc(pPC,COSPPacket4Log::LOG_CHAR_ETC::CHANGE_CLASS,NULL,0);
	
	// Ä³¸¯ÅÍ Á¤º¸
	SendPacket_PCSTATUS_SD_CHARINFO_LEVELUP(g_WorldID,pPC->GetName(), pPC->GetClass(), pPC->GetLevel(),pPC->GetMoney(),pPC->GetStorageMoney(),pPC->GetCurrExp(), pPC->GetPVPStat());
	return true;
}

// PCÀÇ »óÅÂÁß ´ëÈ­¹æ Âü¿© ÀÌÀü À§Ä¡ ÀúÀå(DB)
// PCSTATUS_SD_POS,
// CHARID			CharID;			// PCÀÇ DBÅ°
// PCSTATUS_POS		stPos;			// PCÀ§Ä¡
void CPCMain::SendPacket_PCSTATUS_SD_PREVIOUS_POS(CPC* pPC, PCSTATUS_POS* pPos)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(PCSTATUS_SD_PREVIOUS_POS);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(pPos, sizeof(PCSTATUS_POS));
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

void CPCMain::Proc_PCSTATUS_SD_PREVIOUS_POS(CHARID CharID, PCSTATUS_POS* pPos)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		SC_ERROR("Proc_PCSTATUS_SD_PREVIOUS_POS() -- if(!pGameDB)\n");
		assert(pGameDB);
		return;
	}

	if(!pGameDB->Ex_PCStatus_SetPreviousPos(CharID, pPos))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_PCSTATUS_SD_POS() -- if(!pGameDB->Ex_PCStatus_Pos())\n");
		SC_ERROR(szError);
	}
}

void CPCMain::SendPacket_CHATROOM_SD_SET_PCSTYLE(CPC* pPC, PCSTATUS_STYLE *_pStyle)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(CHATROOM_SD_SET_PCSTYLE);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(_pStyle, sizeof(PCSTATUS_STYLE));
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

void CPCMain::SendPacket_CHATROOM_SD_GET_PCSTYLE(CPC* pPC)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(CHATROOM_SD_GET_PCSTYLE);
	pMsg->PushBack(pPC->GetCharID());
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

void CPCMain::Proc_CHATROOM_SD_SET_PCSTYLE(CHARID CharID, PCSTATUS_STYLE* _pStyle)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		SC_ERROR("Proc_CHATROOM_SD_SET_PCSTYLE() -- if(!pGameDB)\n");
		assert(pGameDB);
		return;
	}

	if(!pGameDB->Ex_SetPCStyle(CharID, _pStyle))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_SD_SET_PCSTYLE() -- if(!pGameDB->Ex_SetPCStyle())\n");
		SC_ERROR(szError);
	}
}

void CPCMain::Proc_CHATROOM_SD_GET_PCSTYLE(CHARID CharID)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		SC_ERROR("Proc_CHATROOM_SD_GET_PCSTYLE() -- if(!pGameDB)\n");
		assert(pGameDB);
		return;
	}

	PCSTATUS_STYLE stStyle = {0,};

	if(!pGameDB->Ex_GetPCStyle(CharID, stStyle))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_SD_GET_PCSTYLE() -- if(!pGameDB->Ex_GetPCStyle())\n");
		SC_ERROR(szError);
	}

	CPC* pPC = GetPCMgr()->FindByCharID(CharID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_SD_GET_PCSTYLE() -- if(!pPC)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d\n", CharID);
		SC_ERROR(szError);
		return;
	}

#ifdef __ADD_CHATROOM
	pPC->SetStyle(&stStyle);
#endif

	CPCMain::SendPacket_CHATROOM_SC_GET_MYSTYLE(pPC, &stStyle);
	// 2008.03.18 by Hoony0109 ´ëÈ­¹æ ¼­¹ö¿¡ Online User List ¿¡ Ãß°¡ÇÏµµ·Ï Á¤º¸ Àü¼Û.
	if(pPC->ActionRestrict_IsAllowed(SSO_REQ_CHATROOM_UNUSED) && !pPC->CheckPermission(CHEAT_CS_COMMAND))
		CPCMain::SendPacket_CHATROOM_GR_PCINOUT(pPC, g_WorldID, g_ServerID, 1);
}

#ifdef __ADD_WEDDING
bool CPCMain::CanMarry(CPC* pPC)
{
	return true;
}
bool CPCMain::CheckDivorceMarriage(CPC* pPC)
{
	return true;
}
void CPCMain::Marriage_DB_Save(CPC* pPC, CPC* pPCBegging)
{
	if (pPC == NULL || pPCBegging == NULL)
	{
		return ;
	}
	
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg)
	{
		return;
	}
	DBMARRIAGE dbMarriage;
	memset(&dbMarriage, 0, sizeof(dbMarriage));

	dbMarriage.uiCharID1 = pPCBegging->GetCharID();
	dbMarriage.byClass1 = pPCBegging->GetClassID();
	dbMarriage.wLevel1 = pPCBegging->GetLevel();
	memcpy(dbMarriage.szName1, pPCBegging->GetName(), LEN_NAME);

	dbMarriage.uiCharID2 = pPC->GetCharID();
	dbMarriage.byClass2 = pPC->GetClassID();
	dbMarriage.wLevel2 = pPC->GetLevel();
	memcpy(dbMarriage.szName2, pPC->GetName(), LEN_NAME);

	
	pMsg->Init(WEDDING_SD_COUPLE);
	pMsg->PushBack(&dbMarriage, sizeof(dbMarriage));

	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) 
	{
		GetDBJobQueueEx()->Free(pMsg);
	}

}

void CPCMain::ProcessAndBroadCastMarriage(DBMARRIAGE& stDBMarriage)
{
	CPC *pPCMarriage1 = GetPCMgr()->FindByCharID(stDBMarriage.uiCharID1);
	CPC *pPCMarriage2 = GetPCMgr()->FindByCharID(stDBMarriage.uiCharID2);
	if (pPCMarriage1 != NULL)	//	Íæ¼ÒÔÚµ±Ç°µÄ·þÎñÆ÷ÉÏ£¬ÄÇÃ´ÉèÖÃÍæ¼ÒµÄ½á»éÐÅÏ¢
	{
		t_Marriage_Info MarriageInfo;
		memset(&MarriageInfo, 0, sizeof(MarriageInfo));
		MarriageInfo.charID		= stDBMarriage.uiCharID2;
		MarriageInfo.classID	= stDBMarriage.byClass2;
		//	MarriageInfo.iConsanguinityPoint = stDBMarriage.
		MarriageInfo.nLevel		= stDBMarriage.wLevel2;
		memcpy(MarriageInfo.szName, stDBMarriage.szName2, LEN_NAME);
		tm tmTime = {
			stDBMarriage.tMarriageTime.second,
			stDBMarriage.tMarriageTime.minute,
			stDBMarriage.tMarriageTime.hour,
			stDBMarriage.tMarriageTime.day,
			stDBMarriage.tMarriageTime.month-1,
			stDBMarriage.tMarriageTime.year-1900,
			0,
			0
		};
		MarriageInfo.timeMarriage	= mktime(&tmTime);
		MarriageInfo.uMarriageID	= stDBMarriage.uiMarriageID;
		MarriageInfo.uMarriageNo	= stDBMarriage.uiCertificateCode;
		//	ÉèÖÃÍæ¼Ò½á»éÐÅÏ¢
		pPCMarriage1->GetMarriageInfo().SetMarriageInfo(MarriageInfo);
		//	ÉèÖÃÍæ¼Ò½á»é×´Ì¬
		pPCMarriage1->GetMarriageInfo().SetMarried(true);

		//	Ïò¿Í»§¶Ë·¢ËÍÏêÏ¸µÄ½á»éÐÅÏ¢
		CPacketComposer packet(MARRY_SC_MARRIAGE_INFO);
		t_Marriage_Info_For_Com MarriageInfoToClient;
		memset(&MarriageInfoToClient, 0, sizeof(MarriageInfoToClient));
		MarriageInfoToClient.charID2		= MarriageInfo.charID;
		MarriageInfoToClient.classID2		= MarriageInfo.classID;
		MarriageInfoToClient.nLevel2		= MarriageInfo.nLevel;
		memcpy(MarriageInfoToClient.szName2, MarriageInfo.szName, LEN_NAME);
		MarriageInfoToClient.uMarriageNo	= MarriageInfo.uMarriageNo;
		MarriageInfoToClient.timeMarriage	= MarriageInfo.timeMarriage;
		packet.PushBack(&MarriageInfoToClient, sizeof(MarriageInfoToClient));
		SENDPACKET2(pPCMarriage1, packet);	
	}
	if (pPCMarriage2 != NULL)	//	Íæ¼ÒÔÚµ±Ç°µÄ·þÎñÆ÷ÉÏ£¬ÄÇÃ´ÉèÖÃÍæ¼ÒµÄ½á»éÐÅÏ¢
	{
		t_Marriage_Info MarriageInfo;
		memset(&MarriageInfo, 0, sizeof(MarriageInfo));
		MarriageInfo.charID		= stDBMarriage.uiCharID1;
		MarriageInfo.classID	= stDBMarriage.byClass1;
		//	MarriageInfo.iConsanguinityPoint = stDBMarriage.
		MarriageInfo.nLevel		= stDBMarriage.wLevel1;
		memcpy(MarriageInfo.szName, stDBMarriage.szName1, LEN_NAME);
		tm tmTime = {
			stDBMarriage.tMarriageTime.second,
			stDBMarriage.tMarriageTime.minute,
			stDBMarriage.tMarriageTime.hour,
			stDBMarriage.tMarriageTime.day,
			stDBMarriage.tMarriageTime.month-1,
			stDBMarriage.tMarriageTime.year-1900,
			0,
			0
		};
		MarriageInfo.timeMarriage	= mktime(&tmTime);
		MarriageInfo.uMarriageID	= stDBMarriage.uiMarriageID;
		MarriageInfo.uMarriageNo	= stDBMarriage.uiCertificateCode;
		//	ÉèÖÃÍæ¼Ò½á»éÐÅÏ¢
		pPCMarriage2->GetMarriageInfo().SetMarriageInfo(MarriageInfo);
		//	ÉèÖÃÍæ¼Ò½á»é×´Ì¬
		pPCMarriage2->GetMarriageInfo().SetMarried(true);

		//	Ïò¿Í»§¶Ë·¢ËÍÏêÏ¸µÄ½á»éÐÅÏ¢
		CPacketComposer packet(MARRY_SC_MARRIAGE_INFO);
		t_Marriage_Info_For_Com MarriageInfoToClient;
		memset(&MarriageInfoToClient, 0, sizeof(MarriageInfoToClient));
		MarriageInfoToClient.charID2		= MarriageInfo.charID;
		MarriageInfoToClient.classID2		= MarriageInfo.classID;
		MarriageInfoToClient.nLevel2		= MarriageInfo.nLevel;
		memcpy(MarriageInfoToClient.szName2, MarriageInfo.szName, LEN_NAME);
		MarriageInfoToClient.uMarriageNo	= MarriageInfo.uMarriageNo;
		MarriageInfoToClient.timeMarriage	= MarriageInfo.timeMarriage;
		packet.PushBack(&MarriageInfoToClient, sizeof(MarriageInfoToClient));
		SENDPACKET2(pPCMarriage2, packet);		
	}
	//	·¢ËÍ¹ã²¥ÏûÏ¢
	CPacketComposer packet(MARRY_SC_BEG);
	GLOBAL_STRING_ID errorID = 0;
	packet << errorID;
	packet << stDBMarriage.uiCharID1;
	packet.PushBack(stDBMarriage.szName1, LEN_NAME);
	packet << stDBMarriage.uiCharID2;
	packet.PushBack(stDBMarriage.szName2, LEN_NAME);
	GetPCMgr()->BroadcastPacket(packet);
}

void CPCMain::ProcessAndBroadCastDivorce(DBDIVORCE& dbDivorce)
{
	CPC *pPC1 = GetPCMgr()->FindByCharID(dbDivorce.uiCharID1);
	CPC *pPC2 = GetPCMgr()->FindByCharID(dbDivorce.uiCharID2);
	if (pPC1 != NULL)
	{
		pPC1->GetMarriageInfo().Clear();
	}
	if (pPC2 != NULL)
	{
		pPC2->GetMarriageInfo().Clear();
		if (dbDivorce.uiType == 1)	//	Ç¿ÖÆÀë»é£¬ÄÇÃ´ÐèÒª²¹³¥¸øÍæ¼Ò
		{
			CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
			if(!pMsg)
			{
				return;
			}			
			pMsg->Init(WEDDING_SD_GET_DIVORCEINFO);
			*pMsg << pPC2->GetCharID();

			if(!GetDBJobQueueEx()->AddDBJob(pMsg)) 
			{
				GetDBJobQueueEx()->Free(pMsg);
			}			
		}
	}
	//	¹ã²¥Íæ¼ÒÀë»éÏûÏ¢	
	CPacketComposer packet(MARRY_SC_DIVORCE);
	GLOBAL_STRING_ID errorID = 0;
	packet << errorID;
	packet << dbDivorce.uiCharID1;
	packet.PushBack(dbDivorce.szName1, LEN_NAME);
	packet << dbDivorce.uiCharID2;
	packet.PushBack(dbDivorce.szName2, LEN_NAME);
	GetPCMgr()->BroadcastPacket(packet);	
}

void CPCMain::DivorceCompensate(CPC* pPC, DBDIVORCEINFO& DBDivorceInfo)
{
	if (pPC == NULL)
	{
		return ;
	}
	//	²¹³¥Íæ¼Ò

	//	·¢ËÍÊý¾Ý¿â²Ù×÷£¬É¾³ý¶ÔÓ¦µÄ¼ÇÂ¼
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg)
	{
		return;
	}	
	pMsg->Init(WEDDING_SD_DEL_DIVORCE);
	*pMsg << DBDivorceInfo.uiDivorceID;
	*pMsg << pPC->GetCharID();
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) 
	{
		GetDBJobQueueEx()->Free(pMsg);
	}
}
#endif