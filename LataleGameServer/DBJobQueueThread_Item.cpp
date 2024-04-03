// DBJobQueueThread_Item.cpp

#include "StdAfx.h"

#include "pcmain.h"

#include "DBJobQueueThread.h"
#include "../LataleGameLogic/ItemMixManager.h"

#include "./pet.h"
#include "./petmanager.h"
#include ".\petshop.h"
#include ".\petshopmanager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

DEFINE_DBJOB_PROC(ITEM_SD_SET_CONTAINER_ITEM)
{

	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}


	USERID		iUserID;
	CHARID		iCharID;
	DBPCItem	 tDBPCItem;

	GETVALUE2(iCharID);
	GETVALUE2(iUserID);
	GETDATA2(&tDBPCItem, sizeof(DBPCItem));

	if(pGameDB->ExSetPCItem2(iUserID, iCharID, tDBPCItem))
	{

		CPacketComposer packet(ITEM_DS_SET_CONTAINER_ITEM);
		packet << iCharID;
		packet.PushBack(&tDBPCItem, sizeof(tDBPCItem));

		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
	}
}

DEFINE_DBJOB_PROC(ITEM_SD_LOOTING)
{

	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	USERID			iUserID;
	CHARID			iCharID;
	GU_ID			iBagID;
	LOOTING_ITEM	tLootItem;
	DBPCItem		tDBPCItem;

	GETVALUE2(iCharID);
	GETVALUE2(iUserID);
	GETVALUE2(iBagID);
	GETDATA2(&tLootItem, sizeof(LOOTING_ITEM));
	GETDATA2(&tDBPCItem, sizeof(DBPCItem));

	UINT8 uiResult = pGameDB->ExSetPCItem2(iUserID, iCharID, tDBPCItem);
	if(!uiResult) // ½ÇÆÐ
	{
		// Log ÇÊ¿äÇÏµíÇÕ´Ï´Ù. ^^;;
	}

	CPacketComposer packet(ITEM_DS_LOOTING);
	packet << uiResult;
	packet << iCharID;
	packet << iBagID;

	// ¼ÂÆÃµÈ ¾ÆÀÌÅÛ Á¤º¸ 
	packet.PushBack(&tLootItem, sizeof(LOOTING_ITEM));
	packet.PushBack(&tDBPCItem, sizeof(tDBPCItem));

	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}
//	ÎÂÊ¤Ãû 2008£­10£­14 ¸øÍæ¼ÒÔÚ²Ö¿âÖÐ¼ÓÎïÆ·
DEFINE_DBJOB_PROC(ITEM_SD_ADD_ITEM)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	USERID			iUserID;
	CHARID			iCharID;
	DBPCItem		tDBPCItem;

	GETVALUE2(iCharID);
	GETVALUE2(iUserID);
	GETDATA2(&tDBPCItem, sizeof(DBPCItem));

	UINT8 uiResult = pGameDB->ExSetPCItem2(iUserID, iCharID, tDBPCItem);
	if(!uiResult) // ½ÇÆÐ
	{
		// Log ÇÊ¿äÇÏµíÇÕ´Ï´Ù. ^^;;
	}

	CPacketComposer packet(ITEM_DS_ADD_ITEM);
	packet << uiResult;
	packet << iUserID;
	packet << iCharID;
	// ¼ÂÆÃµÈ ¾ÆÀÌÅÛ Á¤º¸ 
	packet.PushBack(&tDBPCItem, sizeof(tDBPCItem));

	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

// ¶ÁÈ¡³èÎïµÄÏêÏ¸ÐÅÏ¢
DEFINE_DBJOB_PROC(ITEM_SD_GET_PET_DETAIL)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	ITEMNO			iItemNo = 0;
	USERID			iUserID = 0;
	CHARID			iCharID = 0;
	UINT8			uSlotIndex = 0;
	ITEMID			itemID = 0;
	t_PetAttr_Info	info;
	t_Pet_Skill		Skill;

	memset(&Skill, 0, sizeof(Skill));
	memset(&info, 0, sizeof(info));

	GETVALUE2(iItemNo);
	GETVALUE2(iUserID);
	GETVALUE2(iCharID);
	GETVALUE2(uSlotIndex);
	GETVALUE2(itemID);

	UINT8	uiResult	= 0;
	if (!pGameDB->ExGetPetDetail(iItemNo, info))
	{
		uiResult = 1;
	}
	//	¶ÁÈ¡³èÎïµÄ¼¼ÄÜ
	if (!pGameDB->ExPetLoadSkill(iItemNo, Skill))
	{
		uiResult = 1;
	}

	//	Ñ­»·¶ÁÈ¡³èÎï¼¼ÄÜ
	t_Pet_Skill petSkill[4];	//	Ã¿¸ö³èÎï×î¶àÑ§Ï°4¸ö¼¼ÄÜ
	int nSkillCount = 0;
	if (uiResult == 0)
	{
		for (int n = 0; n < 4; ++n)
		{
			if (!pGameDB->GetData())
			{
				break;
			}
			petSkill[n].nSkillID = Skill.nSkillID;
			petSkill[n].nSkillLevel = Skill.nSkillLevel;
			memset(&Skill, 0, sizeof(Skill));
			nSkillCount++;
		}
	}

	CPacketComposer packet(ITEM_DS_GET_PET_DETAIL);
	packet << uiResult;
	packet << iItemNo;
	packet << iUserID;
	packet << iCharID;
	packet << uSlotIndex;
	packet << itemID;
	// ³èÎïµÄ»ù±¾ÐÅÏ¢
	packet.PushBack(&info, sizeof(info));
	packet << nSkillCount;
	packet.PushBack(petSkill, sizeof(petSkill[0]) * nSkillCount);

	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

DEFINE_DBJOB_PROC(ITEM_SD_REMOVE_PET_DETAIL)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	ITEMNO			iItemNo;


	GETVALUE2(iItemNo);


	if (!pGameDB->ExRemovePetDetail(iItemNo))
	{
	}
}

DEFINE_DBJOB_PROC(ITEM_SD_SET_PET_DETAIL)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	ITEMNO			iItemNo;
	t_PetAttr_Info	info;

	memset(&info, 0, sizeof(info));

	GETVALUE2(iItemNo);
	GETDATA2(&info, sizeof(info));

	if (!pGameDB->ExSetPetDetail(iItemNo, info))
	{
	}
}

DEFINE_DBJOB_PROC(ITEM_SD_BUY_FROM_NPC)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	CHARID		iCharID;
	USERID		iUserID;
	int			iNpcID;
	int			iShopID;
	UINT8		iSlot;
	__int64		iGMoney; // CurrentEly
	DBPCItem	tDBPCItem = {0,};

	GETVALUE2(iCharID);
	GETVALUE2(iUserID);
	GETVALUE2(iNpcID);
	GETVALUE2(iShopID);
	GETVALUE2(iSlot);
	GETVALUE2(iGMoney);
	GETDATA2(&tDBPCItem, sizeof(DBPCItem));

	UINT8 uiResult = pGameDB->ExBuyItem(iUserID, iCharID, iGMoney, tDBPCItem);
	if(!uiResult) // ½ÇÆÐ
	{
		// Log ÇÊ¿äÇÏµíÇÕ´Ï´Ù. ^^;;
	}

	CPacketComposer packet(ITEM_DS_BUY_FROM_NPC);
	packet << uiResult;
	packet << iCharID;
	packet << iNpcID;
	packet << iShopID;
	packet << iSlot;
	packet << iGMoney;
	packet.PushBack(&tDBPCItem, sizeof(DBPCItem));

	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

DEFINE_DBJOB_PROC(ITEM_SD_SELL_TO_NPC)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	CHARID		iCharID;
	__int64		iGMoney;
	TRASH_ITEM	tTrashItem ;
	DBPCItem	tDBPCItem = {0,};
	

	GETVALUE2(iCharID);
	GETVALUE2(iGMoney);
	GETDATA2(&tDBPCItem, sizeof(DBPCItem));
	GETDATA2(&tTrashItem, sizeof(TRASH_ITEM));

	int		iResult = 0; // 0: no error

	if(!pGameDB->ExSellItem( iCharID, iGMoney, tDBPCItem))
	{

		//2006. 2. 25 ¼ÕÁ¤ÀÌ
		//CPacketComposer packet(ITEM_DS_SELL_TO_NPC);
		//packet << iResult;
		//packet << iCharID;
		//packet << iGMoney;
		//packet.PushBack(&tDBPCItem, sizeof(DBPCItem));
		//packet.PushBack(&tTrashItem, sizeof(TRASH_ITEM));

		//// Push Msg
		//GetPacketMsgQueue()->PushBack(packet);

	}

}


DEFINE_DBJOB_PROC(ITEM_SD_DIVIDE)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	CHARID		iCharID;
	USERID		iUserID;
	DBPCItem	NewDBItem;
	DBPCItem	SrcDBItem;
	TRASH_ITEM	TrashItem;

	GETVALUE2(iCharID);
	GETVALUE2(iUserID);
	GETDATA2(&NewDBItem, sizeof(DBPCItem));
	GETDATA2(&SrcDBItem, sizeof(DBPCItem));
	GETDATA2(&TrashItem, sizeof(TRASH_ITEM));
	
	UINT8 uiResult = pGameDB->ExDivideItem(iUserID, iCharID,NewDBItem, SrcDBItem);
	if(!uiResult) // ½ÇÆÐ
	{
		// Log ÇÊ¿äÇÏµíÇÕ´Ï´Ù. ^^;;
	}

	CPacketComposer packet(ITEM_DS_DIVIDE);
	packet << uiResult;
	packet << iCharID;
	packet.PushBack(&NewDBItem, sizeof(DBPCItem));
	packet.PushBack(&SrcDBItem, sizeof(DBPCItem));	
	packet.PushBack(&TrashItem, sizeof(TRASH_ITEM));

	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}


DEFINE_DBJOB_PROC(ITEM_SD_TRASH)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}


	DBPCItem	DBItem;
	GETDATA2(&DBItem, sizeof(DBPCItem));

	if(pGameDB->ExUpdateItemCount(DBItem))
	{
		// µðºñ¼­¹ö°¡ ³»·Á°¡Áö ¾Ê´Â ÀÌ»óÀº Àý´ë ½ÇÆÐ°¡ ¶³¾îÁ®¼­´Â ¾ÈµÊ.
		// µðºñ¼­¹ö°¡ ´Ù¿îµÇ¾î ¾ÆÀÌÅÛÀÌ º¹Á¦µÇ´Â »çÇ×¿¡ ´ëÇØ¼­´Â ºÒ°¡ÇÇÇÑ »óÈ².
		
	}

}


DEFINE_DBJOB_PROC(ITEM_SD_POSITION_CHANGE)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	
	CHARID iCharID;
	USERID iUserID;
	int		iExist1;
	int		iExist2;
	DBPCItem pcDBItem1 = {0,};
	DBPCItem pcDBItem2 = {0,};

	GETVALUE2(iCharID);
	GETVALUE2(iUserID);
	GETVALUE2(iExist1);
	GETDATA2(&pcDBItem1, sizeof(DBPCItem));
	GETVALUE2(iExist2);
	GETDATA2(&pcDBItem2, sizeof(DBPCItem));

	bool bResult  = false;
	if(iExist1 > 0)
	{
		bResult = pGameDB->ExUpdateItemPosition(iUserID, iCharID, iExist1, pcDBItem1, iExist2, pcDBItem2);
	}
	else
	{
		bResult = pGameDB->ExUpdateItemPosition(iUserID, iCharID, iExist2, pcDBItem2, iExist1, pcDBItem1);
	}
	
	if(!bResult)
	{
		/** Logging */

		// µðºñ¼­¹ö°¡ ³»·Á°¡Áö ¾Ê´Â ÀÌ»óÀº Àý´ë ½ÇÆÐ°¡ ¶³¾îÁ®¼­´Â ¾ÈµÊ.
		// µðºñ¼­¹ö°¡ ´Ù¿îµÇ¾î ¾ÆÀÌÅÛÀÌ º¹Á¦µÇ´Â »çÇ×¿¡ ´ëÇØ¼­´Â ºÒ°¡ÇÇÇÑ »óÈ².

	}

}

// Å¬¶óÀÌ¾ðÆ®ÀÇ CS_CHANGE_SLOT ÆÐÅ¶¿¡ ÀÇÇÑ°ÍÁß
// Ä«¿îÆ® º¯°æÀÌ ÀÖÀ» °æ¿ì ÇØ´ç ÇÑ´Ù.

DEFINE_DBJOB_PROC(ITEM_SD_CHANGE_SLOT_COUNT)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}


	int iResult = 0;
	CHARID		iCharID;
	USERID		iUserID;
	DBPCItem	NewDBItem;
	DBPCItem	SrcDBItem;
	CHANGE_SLOT	tChangeSlot;

	GETVALUE2(iCharID);
	GETVALUE2(iUserID);
	GETDATA2(&NewDBItem, sizeof(DBPCItem));
	GETDATA2(&SrcDBItem, sizeof(DBPCItem));
	GETDATA2(&tChangeSlot, sizeof(CHANGE_SLOT));

	if(!pGameDB->ExDivideItem(iUserID, iCharID, NewDBItem, SrcDBItem))
	{

	}
}

DEFINE_DBJOB_PROC(ITEM_SD_ENCHANT)
{
#ifdef __OPTIONAL_UPGRADE
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	CHARID	iCharID			= 0;
	UINT8	iMainDel		= 0;
	UINT8	iNumOfOpt		= 0;
	DBPCItem tNewMain		= {0,};
	DBPCItem tNewMaterial	= {0,	};
	DBPCItem tNewOpt[MAX_ITEM_UPGRADE_OPT_METERIALS]	= {0,	};

	GETVALUE2(iCharID);
	GETVALUE2(iMainDel);
	GETDATA2(&tNewMain, sizeof(DBPCItem));
	GETDATA2(&tNewMaterial, sizeof(DBPCItem));
	GETVALUE2(iNumOfOpt);
	if(iNumOfOpt > MAX_ITEM_UPGRADE_OPT_METERIALS ) iNumOfOpt = MAX_ITEM_UPGRADE_OPT_METERIALS;
	GETDATA2(&tNewOpt, sizeof(DBPCItem)*iNumOfOpt);

	if(!pGameDB->ExItemEnchant2(iCharID, iMainDel, tNewMain, tNewMaterial, tNewOpt))
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(ITEM_SD_ENCHANT) -- if(!pGameDB->ExItemEnchant())\n");
		SC_ERROR(szError);
	}
#else
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	CHARID	iCharID		= 0;
	UINT8	iMainDel	= 0;
	DBPCItem tNewMain	= {0,};
	DBPCItem tNewMaterial = {0,	};

	GETVALUE2(iCharID);
	GETVALUE2(iMainDel);
	GETDATA2(&tNewMain, sizeof(DBPCItem));
	GETDATA2(&tNewMaterial, sizeof(DBPCItem));

	if(!pGameDB->ExItemEnchant(iCharID, iMainDel, tNewMain, tNewMaterial))
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(ITEM_SD_ENCHANT) -- if(!pGameDB->ExItemEnchant())\n");
		SC_ERROR(szError);
	}
#endif
}

DEFINE_DBJOB_PROC(ITEM_SD_UPGRADE)
{
#ifdef __OPTIONAL_UPGRADE
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	CHARID	iCharID			= 0;
	UINT8	iMainDel		= 0;
	UINT8	iNumOfMaterial	= 0;
	UINT8	iNumOfOpt		= 0;
	DBPCItem tNewMain		= {0,};
	DBPCItem tNewMaterial[MAX_ITEM_UPGRADE_MATERIALS]	= {0,	};
	DBPCItem tNewOpt[MAX_ITEM_UPGRADE_OPT_METERIALS]	= {0,	};

	GETVALUE2(iCharID);
	GETVALUE2(iMainDel);
	GETDATA2(&tNewMain, sizeof(DBPCItem));
	GETVALUE2(iNumOfMaterial);
	if(iNumOfMaterial > MAX_ITEM_UPGRADE_MATERIALS ) iNumOfMaterial = MAX_ITEM_UPGRADE_MATERIALS;
	GETDATA2(&tNewMaterial, sizeof(DBPCItem)*iNumOfMaterial);
	GETVALUE2(iNumOfOpt);
	if(iNumOfOpt > MAX_ITEM_UPGRADE_OPT_METERIALS ) iNumOfOpt = MAX_ITEM_UPGRADE_OPT_METERIALS;
	GETDATA2(&tNewOpt, sizeof(DBPCItem)*iNumOfOpt);

	if(!pGameDB->ExItemUpgrade3(iCharID, iMainDel, tNewMain, tNewMaterial, tNewOpt))
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(ITEM_SD_UPGRADE) -- if(!pGameDB->ExItemUpgrade3())\n");
		SC_ERROR(szError);
	}
#else
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	CHARID	iCharID			= 0;
	UINT8	iMainDel		= 0;
	UINT8	iNumOfMaterial	= 0;
	DBPCItem tNewMain		= {0,};
	DBPCItem tNewMaterial[MAX_ITEM_UPGRADE_MATERIALS] = {0,	};

	GETVALUE2(iCharID);
	GETVALUE2(iMainDel);
	GETDATA2(&tNewMain, sizeof(DBPCItem));
	GETVALUE2(iNumOfMaterial);
	if(iNumOfMaterial > MAX_ITEM_UPGRADE_MATERIALS ) iNumOfMaterial = MAX_ITEM_UPGRADE_MATERIALS;
	GETDATA2(&tNewMaterial, sizeof(DBPCItem)*iNumOfMaterial);

	if(!pGameDB->ExItemUpgrade2(iCharID, iMainDel, tNewMain, tNewMaterial))
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(ITEM_SD_UPGRADE) -- if(!pGameDB->ExItemUpgrade2())\n");
		SC_ERROR(szError);
	}
#endif
}

DEFINE_DBJOB_PROC(ITEM_SD_MIX)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}
	USERID			iUserID			= 0;
	CHARID			iCharID			= 0;
	UINT8			iSuccessed		= 0;
	int				iMixID			= 0;
	UINT8			iNumOfMaterial	= 0;
	DBPCItem		tNewResult		= {0,};
	DBPCItem		tNewMaterial[MAX_ITEM_MIX_MATERIALS] = {0,	};
	TRASH_ITEM		tMaterialTrash[MAX_ITEM_MIX_MATERIALS] = {CONTAINER_TYPE_INVALID,0,0,};
	ITEMMIX_INFO	stItemMixInfo = {0,};

	GETVALUE2(iUserID);
	GETVALUE2(iCharID);
	GETVALUE2(iSuccessed);
	GETVALUE2(iMixID);
	GETVALUE2(iNumOfMaterial);
	if(iNumOfMaterial > MAX_ITEM_MIX_MATERIALS ) iNumOfMaterial = MAX_ITEM_MIX_MATERIALS;
	GETDATA2(tNewMaterial, sizeof(DBPCItem)*iNumOfMaterial);
	GETDATA2(tMaterialTrash, sizeof(TRASH_ITEM)*iNumOfMaterial);
	GETDATA2(&tNewResult, sizeof(DBPCItem));
	GETDATA2(&stItemMixInfo, sizeof(ITEMMIX_INFO));

	if(!pGameDB->ExItemMix(iUserID, iCharID, tNewResult, tNewMaterial, stItemMixInfo))
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(ITEM_SD_MIX) -- if(!pGameDB->ExItemMix())\n");
		SC_ERROR(szError);
	}
	else
	{

		CPacketComposer packet(ITEM_DS_MIX);
		packet << iCharID;
		packet << iSuccessed;
		packet << iMixID;
		packet.PushBack(&tNewResult, sizeof(DBPCItem));
		packet << iNumOfMaterial;
		packet.PushBack(tNewMaterial, sizeof(DBPCItem)*iNumOfMaterial);
		packet.PushBack(tMaterialTrash, sizeof(TRASH_ITEM)*iNumOfMaterial);
		packet.PushBack(&stItemMixInfo, sizeof(ITEMMIX_INFO));
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
	}
}	

DEFINE_DBJOB_PROC(ITEM_SD_ADDTIME)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	CHARID		iCharID				= 0;
	DBPCItem	tNewMain			= {0,};
	UINT8		byChangeStartTime	= 0;
	DBPCItem	tNewMaterial		= {0,};

	GETVALUE2(iCharID);
	GETDATA2(&tNewMain, sizeof(DBPCItem));
	GETVALUE2(byChangeStartTime);
	GETDATA2(&tNewMaterial, sizeof(DBPCItem));

	if(pGameDB->ExItemAddTime(iCharID, tNewMain, byChangeStartTime, tNewMaterial))
	{
		/** ½Ã°£¿¬Àå ¹Ì°á : */
	}
}

// ¾ÆÀÌÅÛ ¸ÔÀÌÁÖ±â¸¦ ÅëÇÑ SP º¯°æ / ¸ÔÀÌ¾ÆÀÌÅÛ »èÁ¦
//ITEM_SD_ADDSP,
// INT64			iMainItemNo;			// Main¾ÆÀÌÅÛDBÅ°
// INT16			sMainItemSP;			// Main¾ÆÀÌÅÛSP
// INT64			iMaterialItemNo;		// Material¾ÆÀÌÅÛDBÅ°
// UINT8			byMaterialItemCount;	// Material¾ÆÀÌÅÛCount
DEFINE_DBJOB_PROC(ITEM_SD_ADDSP)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(ITEM_SD_ADDSP) -- if(!pGameDB)\n");
		SC_ERROR(szError);
		assert(pGameDB);
		return;
	}

	INT64			iMainItemNo;			// Main¾ÆÀÌÅÛDBÅ°
	INT16			sMainItemSP;			// Main¾ÆÀÌÅÛSP
	INT64			iMaterialItemNo;		// Material¾ÆÀÌÅÛDBÅ°
	UINT8			byMaterialItemCount;	// Material¾ÆÀÌÅÛCount

	GETVALUE2(iMainItemNo);
	GETVALUE2(sMainItemSP);
	GETVALUE2(iMaterialItemNo);
	GETVALUE2(byMaterialItemCount);

	if(!pGameDB->ExItemAddSP(iMainItemNo, sMainItemSP, iMaterialItemNo, byMaterialItemCount))
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(ITEM_SD_ADDSP) -- if(!pGameDB->ExItemAddSP())\n");
		SC_ERROR(szError);
		sprintf(szError, "    iMainItemNo = %I64d, sMainItemSP = %d, iMaterialItemNo = %I64d, byMaterialItemCount = %d \n", iMainItemNo, sMainItemSP, iMaterialItemNo, byMaterialItemCount);
		SC_ERROR(szError);
	}
}

DEFINE_DBJOB_PROC(ITEM_SD_UPDATE_LIFETIME)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	CHARID	iCharID			= 0;
	int		iNumOfItem		= 0;
	DBPCItem tDBPCItem[DB_MAX_ITEM_UPDATE_LIFETIME] = {0,};

	GETVALUE2(iCharID);
	GETVALUE2(iNumOfItem);

	if(iNumOfItem > DB_MAX_ITEM_UPDATE_LIFETIME)
	{
		/** ½Ã°£Á¦ ¾ÆÀÌÅÛ ¹Ì°á: ·Î±× */
		iNumOfItem = DB_MAX_ITEM_UPDATE_LIFETIME;
	}

	for(int i= 0; i < iNumOfItem; ++i)
	{
		GETVALUE2(tDBPCItem[i].ItemData.iItemNo);
		GETVALUE2(tDBPCItem[i].ItemData.iLifeTime);

	}

	if(pGameDB->ExItemUpdateLifeTime(iCharID,DB_MAX_ITEM_UPDATE_LIFETIME,tDBPCItem))
	{
		/** ½Ã°£Á¦ ¾ÆÀÌÅÛ¹Ì°á : */

	}

}

DEFINE_DBJOB_PROC(ITEM_SD_BASIC_FIGURE_CHANGE)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	CHARID	iCharID			= 0;
	DBPCItem tNewBasicFigureItem = {0,};
	DBPCItem tTrashItem1 = {0,};
	DBPCItem tTrashItem2 = {0,};

	GETVALUE2(iCharID);
	GETDATA2(&tNewBasicFigureItem, sizeof(DBPCItem));
	GETDATA2(&tTrashItem1, sizeof(DBPCItem));
	GETDATA2(&tTrashItem2, sizeof(DBPCItem));


	if(pGameDB->ExBasicFigureItemChange(iCharID, tNewBasicFigureItem, tTrashItem1, tTrashItem2))
	{
		/** ºäÆ¼¼¥ ¹Ì°á ¾ÆÀÌÅÛ¹Ì°á : */

	}
}

DEFINE_DBJOB_PROC(ITEM_SD_ITEMEXP)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	INT64	iItemNo		= 0;
	INT64	iItemExp	= 0;

	GETVALUE2(iItemNo);
	GETVALUE2(iItemExp);

	if(pGameDB->ExItemExp(iItemNo, iItemExp))
	{
		/** ¾ÆÀÌÅÛ °æÇèÄ¡ ¼öÁ¤ ¹Ì°á : */
	}
}

DEFINE_DBJOB_PROC(ITEM_SD_ITEMSP)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	INT64	iItemNo		= 0;
	INT16	sItemSP		= 0;

	GETVALUE2(iItemNo);
	GETVALUE2(sItemSP);

	if(pGameDB->ExItemSP(iItemNo, sItemSP))
	{
		/** ¾ÆÀÌÅÛ SP ¼öÁ¤ ¹Ì°á : */
	}
}
// ·ÎÁ÷Áß µ·°ú ¾ÆÀÌÅÛ¸¸ ¼Ò¸ðÇÏ´Â ·ÎÁ÷½Ã¿¡ ÀÌ¿ë
DEFINE_DBJOB_PROC(ITEM_SD_USE)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	CODBC4UserDB* pUserDB = GetDBJobQueueThread()->GetUserDB();
	if(!pUserDB)
	{
		assert(pUserDB);
	}

	CHARID		iCharID		= 0;
	__int64		iGMoney		= 0; // CurrentEly
	DBPCItem	tDBTrashItem= {0,};
	
	GETVALUE2(iCharID);
	GETVALUE2(iGMoney);
	GETDATA2(&tDBTrashItem, sizeof(DBPCItem));

	bool bResult = pGameDB->ExItemUse(iCharID, iGMoney, tDBTrashItem);
	if(bResult) // ½ÇÆÐ
	{
		// ·Î±×
	}
}


DEFINE_DBJOB_PROC(NPC_SD_REWARD)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	CODBC4UserDB* pUserDB = GetDBJobQueueThread()->GetUserDB();
	if(!pUserDB)
	{
		assert(pUserDB);
	}

	USERID		iUserID		= 0;
	CHARID		iCharID		= 0;
	__int64		iGMoney		= 0; // CurrentEly
	int			iNumOfRewardItem = 0;
	DBPCItem	tDBPCItem[MAX_NPC_REWARD_ITEM]	= {0,};
	int			iNumOfTrashItem = 0;
	TRASH_ITEM	tTrashItem[MAX_NPC_REWARD_REQITEM_TOT]	;
	DBPCItem	tDBTrashItem[MAX_NPC_REWARD_REQITEM_TOT]= {0,};
	int			iPVPPoint	= 0; // 20071128 mijin pvpÆ÷ÀÎÆ® Ãß°¡
	ZeroMemory(&tTrashItem, sizeof(TRASH_ITEM));

	GETVALUE2(iUserID);
	GETVALUE2(iCharID);
	GETVALUE2(iGMoney);
	GETVALUE2(iNumOfRewardItem);
	GETDATA2(&tDBPCItem, sizeof(DBPCItem)*iNumOfRewardItem);
	GETVALUE2(iNumOfTrashItem);
	GETDATA2(&tTrashItem, sizeof(TRASH_ITEM)*iNumOfTrashItem);
	GETDATA2(&tDBTrashItem, sizeof(DBPCItem)*iNumOfTrashItem);
#ifdef __ADD_PVP
	GETVALUE2(iPVPPoint); // 20071128 mijin pvpÆ÷ÀÎÆ® Ãß°¡
#endif

	bool bResult = pGameDB->ExItemNPCReward(iUserID, iCharID, iGMoney, tDBPCItem, tDBTrashItem, iPVPPoint);
	CPacketComposer packet(NPC_DS_REWARD);
	if(bResult)  // ¼º°øÀÎ°æ¿ì
	{
		packet << LT_NO_ERROR;
		packet << iCharID;
		packet << iGMoney;
		packet << iNumOfRewardItem;
		packet.PushBack(tDBPCItem, sizeof(DBPCItem)*iNumOfRewardItem);
		packet << iNumOfTrashItem;
		packet.PushBack(tTrashItem, sizeof(TRASH_ITEM)*iNumOfTrashItem);
		packet.PushBack(tDBTrashItem, sizeof(DBPCItem)*iNumOfTrashItem);
#ifdef __ADD_PVP
		packet << iPVPPoint; // 20071128 mijin pvpÆ÷ÀÎÆ® Ãß°¡
#endif
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
	}
	else
	{
		SC_ERROR("NPC_SD_REWARD Error\n");

		//packet << LT_ERROR_FAILED;
		//packet << iCharID;
	}
	
}


DEFINE_DBJOB_PROC(GAMBLE_SD_REQ)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	CODBC4UserDB* pUserDB = GetDBJobQueueThread()->GetUserDB();
	if(!pUserDB)
	{
		assert(pUserDB);
	}


	//pMsg->Init(GAMBLE_SD_REQ);
	//*pMsg << pPC->GetUserID();
	//*pMsg << pPC->GetCharID();
	//*pMsg << iCurrEly;
	//*pMsg << iNumOfMaterial;
	//pMsg->PushBack(tNewMaterial, sizeof(DBPCItem)*iNumOfMaterial);
	//*pMsg << iNumOfItem;
	//pMsg->PushBack(aryResultDBItem, sizeof(DBPCItem)*iNumOfItem);

	////--------------------------------------------------------------- Ãß°¡Á¤º¸
	//pMsg->PushBack(TrashItem, sizeof(TRASH_ITEM)*iNumOfMaterial);
	//*pMsg << pGambleInfo->m_iGambleID;
	//*pMsg << iNumOfBetting;
	//pMsg->PushBack(aryRewardID, sizeof(int)*iNumOfBettingCount);
	//pMsg->PushBack(aryRewardAutoSell, sizeof(UINT8)*iNumOfBettingCount);


	USERID		iUserID		= 0;
	CHARID		iCharID		= 0;
	__int64		iGMoney		= 0; // CurrentEly
	UINT8		iNumOfMaterial	= 0;
	UINT8		iNumOfItem		= 0;
	DBPCItem	tDBTrashItem[MAX_GAMBLE_MATERIALS]= {0,};
#if 0
	DBPCItem	tDBPCItem[MAX_GAMBLE_BETTING]	= {0,};
#else
	DBPCItem	tDBPCItem[MAX_GAMBLE_RESULT]	= {0,};
#endif
	TRASH_ITEM	tTrashItem[MAX_GAMBLE_MATERIALS]	;
	int			iGambleID	= 0;
	UINT8		iNumOfBetting	= 0;
	int			aryRewardID[MAX_GAMBLE_BETTING] = {0,};
	UINT8		aryRewardAutoSell[MAX_GAMBLE_BETTING] = {0,};
	
	ZeroMemory(&tTrashItem, sizeof(TRASH_ITEM));

	GETVALUE2(iUserID);
	GETVALUE2(iCharID);
	GETVALUE2(iGMoney);
	GETVALUE2(iNumOfMaterial);
	GETDATA2(tDBTrashItem, sizeof(DBPCItem)*iNumOfMaterial);
	GETVALUE2(iNumOfItem);
	GETDATA2(tDBPCItem, sizeof(DBPCItem)*iNumOfItem);
	// ---------------------------------------------------------------
	GETDATA2(tTrashItem, sizeof(TRASH_ITEM)*iNumOfMaterial);
	GETVALUE2(iGambleID);
	GETVALUE2(iNumOfBetting);
	GETDATA2(aryRewardID, sizeof(int)*iNumOfBetting);
	GETDATA2(aryRewardAutoSell, sizeof(UINT8)*iNumOfBetting);

	bool bResult = pGameDB->ExGambleReq(iUserID, iCharID, iGMoney, tDBPCItem, tDBTrashItem);
	if(bResult) // ½ÇÆÐ
	{
		// ·Î±×
	}

	CPacketComposer packet(GAMBLE_DS_REQ);
	if(bResult)  // ¼º°øÀÎ°æ¿ì
	{
		packet << LT_NO_ERROR;
		packet << iCharID;
		packet << iGMoney;
		packet << iNumOfMaterial;
		packet.PushBack(&tDBTrashItem,sizeof(DBPCItem)*iNumOfMaterial);
		packet << iNumOfItem;
		packet.PushBack(&tDBPCItem, sizeof(DBPCItem)*iNumOfItem);
		////--------------------------------------------------------------- Ãß°¡Á¤º¸
		packet.PushBack(tTrashItem, sizeof(TRASH_ITEM)*iNumOfMaterial);
		packet << iGambleID;
		packet << iNumOfBetting;
		packet.PushBack(aryRewardID, sizeof(int)*iNumOfBetting);
		packet.PushBack(aryRewardAutoSell, sizeof(UINT8)*iNumOfBetting);


	}
	else
	{
		packet << LT_ERROR_FAILED;
		packet << iCharID;
	}
	
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

DEFINE_DBJOB_PROC(ITEM_SD_PET_OPEN_SHOP)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	USERID userID		= 0;
	CHARID charID		= 0;
	ITEMNO itemNo		= 0;
	UINT16 sServerID	= 0;
	UINT8 uShopStyle	= 0;
	char szShopName[LEN_NAME + 1];
	memset(szShopName, 0, sizeof(szShopName));
	UINT8 uItemCount	= 0;
	FM_VIEWITEM items[MAX_SLOT];
	memset(items, 0, sizeof(items));
	TRASH_ITEM  trashItem[MAX_SLOT];	//	ÐèÒªÏú»ÙµÄÍæ¼ÒÉíÉÏµÄÎïÆ·
	memset(trashItem, 0, sizeof(trashItem));


	GETVALUE2(userID);
	GETVALUE2(charID);
	GETVALUE2(itemNo);
	GETVALUE2(sServerID);
	GETVALUE2(uShopStyle);
	GETDATA2(szShopName, LEN_NAME);
	GETVALUE2(uItemCount);
	GETDATA2(items, sizeof(items[0]) * MAX_SLOT);
	GETDATA2(trashItem, sizeof(trashItem));

	UINT8 uSuccess = 0;
	//	½øÐÐÊý¾Ý¿â²Ù×÷Ê±Ê¹ÓÃµÄÎïÆ·ID£¬ÔÚFM_VIEWITEM items[MAX_SLOT]ÖÐ¶¨Òå£¬¼ûÉÏÃæµÄ´úÂë¶Î
	bool bResult = pGameDB->ExPetOpenShop(itemNo, sServerID, items);
	if(!bResult) // ½ÇÆÐ
	{
		// ·Î±×
		uSuccess	= 1;
	}	
	
	//	½øÐÐÊý¾Ý¿â²Ù×÷£¬¸øÖ÷Ïß³Ì·¢ËÍITEM_DS_PET_OPEN_SHOPÐ­Òé°ü

	CPacketComposer packet(ITEM_DS_PET_OPEN_SHOP);
	packet << uSuccess;
	packet << userID;
	packet << charID;
	packet << itemNo;
	packet << sServerID;
	packet << uShopStyle;
	packet.PushBack(szShopName, LEN_NAME);
	packet << uItemCount;
	packet.PushBack(items, sizeof(items));
	packet.PushBack(trashItem, sizeof(trashItem));
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());	
}

DEFINE_DBJOB_PROC(ITEM_SD_PET_SHOP_BUY_ITEM)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	ITEMNO itemNo		= 0;		//	ÄÄ¸ö³èÎïµÄÎïÆ·
	UINT8  uSlotIndex	= 0;		//	³èÎïÉÌµêµÄÄÄ¸öÎ»ÖÃ
	USERID userID		= 0;
	CHARID charID		= 0;		//	¹ºÂòÍæ¼ÒµÄID
	__int64  moneyForDel	= 0;		//	Íæ¼ÒÐèÒª¿Û³ýµÄ½ðÇ®
	__int64  money		= 0;		//	Íæ¼Òµ±Ç°µÄ½ðÇ®£¬update tblupc set money = money
	CONTAINER_SLOT slot;			//	¹ºÂòµÄÎïÆ·Ó¦¸Ã·ÅÔÚÍæ¼ÒµÄÄÄ¸öÎ»ÖÃÉÏ
	memset(&slot, 0, sizeof(slot));

	GETVALUE2(itemNo);
	GETVALUE2(uSlotIndex);
	GETVALUE2(userID);
	GETVALUE2(charID);
	GETVALUE2(moneyForDel);
	GETVALUE2(money);
	GETDATA2(&slot, sizeof(slot));

	//	µ½DB¸ø¹ºÂòÈË¿ÛÇ®£¬Ìí¼ÓÉÌÆ·,·¢ËÍITEM_DS_PET_SHOP_BUY_ITEM°ü¸øÖ÷Ïß³Ì
	DBPCItem dbPcItem;
	memset(&dbPcItem, 0, sizeof(dbPcItem));
	UINT8 uSuccess = 0;
	//	½øÐÐÊý¾Ý¿â²Ù×÷Ê±Ê¹ÓÃµÄÎïÆ·ID£¬ÔÚFM_VIEWITEM items[MAX_SLOT]ÖÐ¶¨Òå£¬¼ûÉÏÃæµÄ´úÂë¶Î
	bool bResult = pGameDB->ExPetShopBuyItem(itemNo, uSlotIndex, userID, charID, money, slot, dbPcItem);
	if(!bResult) // ½ÇÆÐ
	{
		// ·Î±×
		uSuccess	= 1;
	}	

	CPacketComposer packet(ITEM_DS_PET_SHOP_BUY_ITEM);
	packet << uSuccess;
	packet << itemNo;
	packet << uSlotIndex;
	packet << charID;
	packet << moneyForDel;
	packet.PushBack(&dbPcItem, sizeof(dbPcItem));
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}
DEFINE_DBJOB_PROC(ITEM_SD_CLOSE_PET_SHOP)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}
	ITEMNO itemNo = 0;			//	³èÎïµÄ±àºÅ
	UINT8 uPetShopStatus = 0;	//	ÉÌµêµÄ×´Ì¬
	CHARID charID = 0;			//	³èÎïµÄÖ÷ÈËµÄID
	
	GETVALUE2(itemNo);
	GETVALUE2(uPetShopStatus);
	GETVALUE2(charID);
	//	µ÷ÓÃÊý¾Ý¿â²Ù×÷
	UINT8 uSuccess = 0;
	bool bResult = pGameDB->ExPetCloseShop(itemNo);
	if(!bResult) // ½ÇÆÐ
	{
		// ·Î±×
		bResult	= 1;
	}	

	//	¸üÐÂ³É¹¦£¬·¢ËÍITEM_DS_CLOSE_PET_SHOP¸øÖ÷Ïß³Ì
	CPacketComposer packet(ITEM_DS_CLOSE_PET_SHOP);
	packet << uSuccess;
	packet << itemNo;
	packet << charID;
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

DEFINE_DBJOB_PROC(ITEM_SD_PET_SHOP_TO_HOUSING)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}
	CHARID charID = 0;
	ITEMNO itemNo = 0;

	GETVALUE2(charID);
	GETVALUE2(itemNo);

	//	µ÷ÓÃ´æ´¢¹ý³Ì£¬·¢ËÍITEM_DS_PET_SHOP_TO_HOUSING¸øÖ÷Ïß³Ì
	t_Pet_Shop_Info	info;
	t_Pet_Shop_Info InfoToHouse[MAX_SLOT];
	DBPCItem	tPCItem;

	memset(InfoToHouse, 0, sizeof(InfoToHouse));
	memset(&info, 0, sizeof(info));
	memset(&tPCItem, 0, sizeof(tPCItem));

	UINT8 uSuccess = 0;
	bool bResult = pGameDB->ExPetItemGet(itemNo, info);
	if(bResult)
	{
		for (int n = 0; n < MAX_SLOT; ++n)
		{
			if (!pGameDB->GetData())
				break;
			if (info.viewItem.stFM_Item.bySlot > MAX_SLOT || info.viewItem.stFM_Item.bySlot < 1)
				continue;
			InfoToHouse[info.viewItem.stFM_Item.bySlot - 1]	= info;
			memset(&info, 0, sizeof(info));
		}
		bResult	= pGameDB->ExPetGetItemDetail(itemNo, InfoToHouse, tPCItem);
		if (bResult)
		{
			for (int n = 0; n < MAX_SLOT; ++n)
			{
				if (!pGameDB->GetData())
					break;
				for (int m = 0; m < MAX_SLOT; ++m)
				{
					if (InfoToHouse[m].viewItem.stItem.iItemNo == tPCItem.ItemData.iItemNo)
					{
						InfoToHouse[m].viewItem.stItem.iItemID		= tPCItem.ItemData.iItemID;
						InfoToHouse[m].viewItem.stItem.iStackCount	= tPCItem.ItemData.iStackCount;		
						InfoToHouse[m].viewItem.stItem.iLifeTime	= tPCItem.ItemData.iLifeTime;			
						InfoToHouse[m].viewItem.stItem.iRare		= tPCItem.ItemData.iRare;				
						memcpy(InfoToHouse[m].viewItem.stItem.Opt, tPCItem.ItemData.Opt, sizeof(tPCItem.ItemData.Opt));
						InfoToHouse[m].viewItem.stItem.iItemNo		= tPCItem.ItemData.iItemNo;
						InfoToHouse[m].viewItem.stItem.iBackPrice	= tPCItem.ItemData.iBackPrice;			
						InfoToHouse[m].viewItem.stItem.iOptPoint	= tPCItem.ItemData.iOptPoint;
						InfoToHouse[m].viewItem.stItem.iItemExp		= tPCItem.ItemData.iItemExp;			
						InfoToHouse[m].viewItem.stItem.iItemSP		= tPCItem.ItemData.iItemSP;	
					}
				}
				memset(&tPCItem, 0, sizeof(tPCItem));
			}
		}
	}
	else
	{
	}


	CPacketComposer packet(ITEM_DS_PET_SHOP_TO_HOUSING);
	packet << itemNo;
	packet << charID;
	packet.PushBack(InfoToHouse, sizeof(InfoToHouse));
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

DEFINE_DBJOB_PROC(ITEM_SD_PET_SHOP_TO_HOUSING_ACT)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}
	USERID userID = 0;
	CHARID charID = 0;
	ITEMNO	itemNo = 0;
	__int64 nGettedMoney = 0;
	__int64 nMoneyNow = 0;

	t_Pet_Shop_Info_To_House InfoToHouse[MAX_SLOT];
	memset(InfoToHouse, 0, sizeof(InfoToHouse));

	GETVALUE2(userID);
	GETVALUE2(charID);
	GETVALUE2(itemNo);
	GETVALUE2(nGettedMoney);
	GETVALUE2(nMoneyNow);
	GETDATA2(InfoToHouse, sizeof(InfoToHouse));

	//	½øÐÐÊý¾Ý¿â²Ù×÷£¬ ·¢ËÍITEM_DS_PET_SHOP_TO_HOUSING_ACT¸øÖ÷Ïß³Ì
	UINT8	 uItemCount = 0;
	DBPCItem tPCItem		= {0,};
	DBPCItem items[MAX_SLOT];
	memset(items, 0, sizeof(items));
	UINT8 uSuccess = 0;
	bool bResult = pGameDB->ExPetSettleShop(itemNo, userID, charID, nMoneyNow, InfoToHouse, tPCItem);
	if(bResult)
	{
		for (int n = 0; n < MAX_SLOT; ++n)
		{
			if (!pGameDB->GetData())
				break;
			items[uItemCount]		= tPCItem;
			++uItemCount;
			ZeroMemory(&tPCItem, sizeof(DBPCItem));
		}
	}
	else
	{
		uSuccess	= 1;
	}

	CPacketComposer packet(ITEM_DS_PET_SHOP_TO_HOUSING_ACT);
	packet << uSuccess;
	packet << charID;
	packet << itemNo;
	packet << nGettedMoney;
	packet << uItemCount;
	packet.PushBack(items, sizeof(items[0]) * uItemCount);
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

DEFINE_DBJOB_PROC(ITEM_SD_PET_LEARN_SKILL)
{
	CHARID charID		= 0;
	ITEMNO	itemNo		= 0;
	int		nSkillID	= 0;
	int		nLevel		= 0;

	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}
	
	GETVALUE2(charID);
	GETVALUE2(itemNo);
	GETVALUE2(nSkillID);
	GETVALUE2(nLevel);

	//	µ÷ÓÃ´æ´¢¹ý³Ì
	UINT8 uRes = 0;
	bool bRes = pGameDB->ExPetLearnSkill(itemNo, nSkillID, nLevel);
	if (!bRes)
	{
		uRes = 1;
	}
	CPacketComposer packet(ITEM_DS_PET_LEARN_SKILL);
	packet << uRes;
	packet << charID;
	packet << itemNo;
	packet << nSkillID;
	packet << nLevel;	
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

DEFINE_DBJOB_PROC(ITEM_SD_PET_DISCARD_SKILL)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}


	CHARID  charID		= 0;
	ITEMNO	itemNo		= 0;
	int		nSkillID	= 0;
	int		nLevel		= 0;

	GETVALUE2(charID);
	GETVALUE2(itemNo);
	GETVALUE2(nSkillID);
	GETVALUE2(nLevel);

	UINT8 uSuccess = 0;
	bool bRes = pGameDB->ExPetDiscardSkill(itemNo, nSkillID, nLevel);
	if (!bRes)
	{
		uSuccess = 1;
	}

	CPacketComposer packet(ITEM_DS_PET_DISCARD_SKILL);
	packet << uSuccess;
	packet << charID;
	packet << itemNo;
	packet << nSkillID;
	packet << nLevel;
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());	
}

DEFINE_DBJOB_PROC(ITEM_SD_PET_DEDUCT_SSP)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	ITEMNO	itemNo = 0;
	int		nPoint = 0;
	CHARID  charID = 0;
	BYTE	byType = 0;

	GETVALUE2(itemNo);
	GETVALUE2(nPoint);
	GETVALUE2(charID);
	GETVALUE2(byType);

	int	  nSspNow  = 0;
	UINT8 uSuccess = 0;
	bool bRes = pGameDB->ExPetUseSSP(itemNo, nPoint, nSspNow);
	if (!bRes)
	{
		uSuccess = 1;
	}

	CPacketComposer packet(ITEM_DS_PET_DEDUCT_SSP);
	packet << uSuccess;
	packet << itemNo;
	packet << nSspNow;	//	µ±Ç°µÄsspµãÊý
	packet << charID;	//	ÓÃÀ´¸øÍæ¼Ò·¢ËÍÊý¾Ý°ü
	packet << byType;
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());	
}

DEFINE_DBJOB_PROC(ITEM_SD_PET_ADD_ADDSSP)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}
	ITEMNO itemNo = 0;
	int	   nPoint = 0;
	CHARID charID = 0;

	GETVALUE2(itemNo);
	GETVALUE2(nPoint);
	GETVALUE2(charID);

	UINT8 uSuccess = 0;
	bool bRes = pGameDB->ExPetAddAddSSP(itemNo, nPoint);
	if (!bRes)
	{
		uSuccess = 1;
	}

	CPacketComposer packet(ITEM_DS_PET_ADD_ADDSSP);
	packet << uSuccess;
	packet << itemNo;
	packet << nPoint;
	packet << charID;
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());		
}

DEFINE_DBJOB_PROC(ITEM_SD_PET_ADD_ADDSSP_TO_SSP)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}
	ITEMNO itemNO = 0;
	CHARID charID = 0;

	GETVALUE2(itemNO);
	GETVALUE2(charID);

	UINT8 uSuccess = 0;
	int    nPoint = 0;
	bool bRes = pGameDB->ExPetCombineSSP(itemNO, nPoint);
	if (!bRes)
	{
		uSuccess = 1;
	}
	CPacketComposer packet(ITEM_DS_PET_ADD_ADDSSP_TO_SSP);
	packet << uSuccess;
	packet << itemNO;
	packet << nPoint;
	packet << charID;
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());		
}

DEFINE_DBJOB_PROC(ITEM_SD_PET_CHANGE_NAME)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	ITEMNO itemNo = 0;
	char szPetName[LEN_NAME + 1];
	memset(szPetName, 0, sizeof(szPetName));

	GETVALUE2(itemNo);
	GETDATA2(szPetName, LEN_NAME);

	
	bool bRes = pGameDB->ExPetChangeName(itemNo, szPetName);
	if (!bRes)
	{
		
	}
}
DEFINE_DBJOB_PROC(ITEM_SD_PET_SET_LEVEL_EXP)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	ITEMNO itemNo = 0;
	int nLevel = 0;
	int nExp = 0;

	GETVALUE2(itemNo);
	GETVALUE2(nLevel);
	GETVALUE2(nExp);

	bool bRes = pGameDB->ExPetSetLevelExp(itemNo, nLevel, nExp);
	if (!bRes)
	{
		
	}
}

DEFINE_DBJOB_PROC(ITEM_SD_PET_SET_SP)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	ITEMNO itemNo = 0;
	int nSp = 0;

	GETVALUE2(itemNo);
	GETVALUE2(nSp);

	bool bRes = pGameDB->ExPetSetSp(itemNo, nSp);
	if (!bRes)
	{
		
	}
}

DEFINE_DBJOB_PROC(ITEM_SD_DEL_PET_ALL_ITEM)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	ITEMNO itemNo = 0;

	GETVALUE2(itemNo);

	bool bRes = pGameDB->ExPetDelAll(itemNo);
	if (!bRes)
	{
		
	}
}