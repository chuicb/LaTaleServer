#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"
#include "pcmain.h"

#include "../LataleGameLogic/WeddingLevel.h"
#include "../LataleGameLogic/WeddingMotion.h"

#include "ConnectorGS2MS.h"
extern CConnectorGS2MS g_Connector2MS;
extern SERVER_ID g_ServerID;
extern int g_iServerType;

#include "WeddingManager.h"
////////////////////////////////////////////////////////////////////////////////
// Create	: mijin
// Note		: ÀÌº°½Ã°£ ÆÐ³ÎÆ¼¿¡ ¼ÓÇÏ´ÂÁö Ã¼Å©
////////////////////////////////////////////////////////////////////////////////
int CPCMain::CheckWeddingPartingTime(CPC* pPC)
{
	if(pPC->GetWedding()->GetStatus() != WEDDING_STATUS_NONE)
		return 0;

	if(GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PARTING_PENALTY_TIME) == 0)
		return 0;

	//ÀÌº°ÆÐ³ÎÆ¼
	tm tmPartingTime = {
		pPC->GetWedding()->GetPartingTime().second,
		pPC->GetWedding()->GetPartingTime().minute,
		pPC->GetWedding()->GetPartingTime().hour,
		pPC->GetWedding()->GetPartingTime().day,
		pPC->GetWedding()->GetPartingTime().month-1,
		pPC->GetWedding()->GetPartingTime().year-1900,0,0
	};

	if(tmPartingTime.tm_year < 0) //ÀÌº°µ¥ÀÌÅÍ°¡ NULLÀÏ°æ¿ì
		return 0;

	time_t tmsCurTime = 0;
	time(&tmsCurTime);

	time_t tPartingTime = mktime(&tmPartingTime);

	double elapsed_time = difftime( tmsCurTime, tPartingTime );

	if(elapsed_time <= 0) return 0;

	int iMinute = max(0,(int)(elapsed_time/60.f));

	if(iMinute < GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PARTING_PENALTY_TIME))
		return (int)elapsed_time; //ÃÊ´ÜÀ§

	return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: mijin
// Note		: »èÁ¦¾ÆÀÌÅÛÀÇ DBÁ¤º¸¸¦ ¼¼ÆÃÇÕ´Ï´Ù. ¾ÆÀÌÅÛ°Ë»ç, ½½·Ô°Ë»ç
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::MakeConsumptionItemForWedding(CPC* pPC, UINT32 iItemID, DBPCItem* pDBPCItem, TRASH_ITEM * pTrashItem)
{
	ITEM stItem[1];
	ZeroMemory(stItem, sizeof(ITEM));

	stItem[0].iItemID = iItemID;
	stItem[0].iStackCount = 1;

	CItemInfo* pItemInfo = NULL;
	//TRASH_ITEM stTrashItem[1];
	//ZeroMemory(stTrashItem, sizeof(TRASH_ITEM));

	int iTrashItemCnt = 0;
	pItemInfo = GetItemInfoManager()->GetInfo(stItem[0].iItemID);
	if(!pItemInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "MakeConsumptionItemForWedding() -- if(!pItemInfo)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iItemID = %d\n", pPC->GetName(), pPC->GetCharID(), stItem[0].iItemID);
		SC_ERROR(szError);
		return false;
	}
	if(!pPC->MakeHaveItem2TrashItem((UINT8)pItemInfo->m_InventoryType, stItem[0].iItemID, stItem[0].iStackCount, &iTrashItemCnt, &pTrashItem[0], 1)) 
		return false;

	if(pPC->MakeContainerSlotItemForTrash(iTrashItemCnt, pTrashItem, pDBPCItem) <= 0)
		return false;	

	return true;
}



void CPCMain::SendPacket_WEDDING_SC_INFO(CPC* pPC)
{
	CPacketComposer objPacket(WEDDING_SC_INFO);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(pPC->GetWedding()->GetInfo(), sizeof(WEDDING_INFO));
	SENDPACKET2(pPC, objPacket);
}

void CPCMain::SendPacket_WEDDING_SC_REQUEST(CPC* pPC, char* pszCharName, UINT8 iWeddingType, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer objPacket(WEDDING_SC_REQUEST);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(iWeddingType);
	objPacket.PushBack(ErrorID);
	objPacket.PushBack(pszCharName, LEN_NAME+1);
	SENDPACKET2(pPC, objPacket);
}

void CPCMain::SendPacket_WEDDING_SC_REQUEST_RECV(CPC* pPC, UINT8 iWeddingType, char* pszCharName)
{
	CPacketComposer objPacket(WEDDING_SC_REQUEST_RECV);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(iWeddingType);
	objPacket.PushBack(pszCharName, LEN_NAME+1);
	SENDPACKET2(pPC, objPacket);
}

// char				szActCharName[LEN_NAME+1];		// ¿äÃ»ÀÚÄ³¸¯ÅÍ¸í
// char				szRcvCharName[LEN_NAME+1];		// ´ë»óÀÚÄ³¸¯ÅÍ¸í
// INT32			iActCharID;						// ¿äÃ»ÀÚÄ³¸¯ÅÍDBÅ°
// UINT16			wActServerID;					// ¿äÃ»ÀÚ¼­¹ö¾ÆÀÌµð
// INSTANCE_ID		ActPCIID;						// ¿äÃ»ÀÚ ÀÎ½ºÅÏ½º¾ÆÀÌµð
// UINT8			ActGender;						// ¿äÃ»ÀÚ ¼ºº°
void CPCMain::SendPacket_WEDDING_GM_REQUEST(CPC* pPC, char* pszCharName)
{
	CPacketComposer objPacket(WEDDING_GM_REQUEST);
	objPacket.PushBack(pPC->GetName(), LEN_NAME+1);
	objPacket.PushBack(pszCharName, LEN_NAME+1);
	objPacket.PushBack(pPC->GetCharID());
	objPacket.PushBack((UINT16)g_ServerID);
	objPacket.PushBack(pPC->GetID());
	objPacket.PushBack(pPC->GetGender());
	
	//SENDPACKET2(pPC, objPacket);
	g_Connector2MS.SendBufferEx(objPacket.GetBuffer(),objPacket.GetLength());
}

// UINT16			wActServerID;					// ¿äÃ»ÀÚ¼­¹ö¾ÆÀÌµð
// INSTANCE_ID		ActPCIID;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
// char				szRcvCharName[LEN_NAME+1];		// ´ë»óÀÚÄ³¸¯ÅÍ¸í
// GLOBAL_STRING_ID	ErrorID;						// ¿¡·¯¾ÆÀÌµð
void CPCMain::SendPacket_WEDDING_GM_REQUEST_RECV(UINT16 wActServerID, INSTANCE_ID ActPCIID, char* pszRcvCharName, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer objPacket(WEDDING_GM_REQUEST_RECV);
	objPacket.PushBack(wActServerID);
	objPacket.PushBack(ActPCIID);
	objPacket.PushBack(pszRcvCharName, LEN_NAME+1);
	objPacket.PushBack(ErrorID);
	g_Connector2MS.SendBufferEx(objPacket.GetBuffer(),objPacket.GetLength());
}

// char				szActCharName[LEN_NAME+1];		// ¿äÃ»ÀÚÄ³¸¯ÅÍ¸í
// char				szRcvCharName[LEN_NAME+1];		// ´ë»óÀÚÄ³¸¯ÅÍ¸í
// INT32			iRcvCharID;						// ´ë»óÀÚÄ³¸¯ÅÍDBÅ°
// UINT16			wRcvServerID;					// ´ë»óÀÚ¼­¹ö¾ÆÀÌµð
// INSTANCE_ID		RcvPCIID;						// ´ë»óÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
void CPCMain::SendPacket_WEDDING_GM_RESPONSE(CPC* pPC, char* pszCharName, UINT8 iAccept)
{
	CPacketComposer objPacket(WEDDING_GM_RESPONSE);
	objPacket.PushBack(pszCharName, LEN_NAME+1);
	objPacket.PushBack(pPC->GetName(), LEN_NAME+1);
	objPacket.PushBack(pPC->GetCharID());
	objPacket.PushBack((UINT16)g_ServerID);
	objPacket.PushBack(pPC->GetID());
	objPacket.PushBack(iAccept);
	
	//SENDPACKET2(pPC, objPacket);
	g_Connector2MS.SendBufferEx(objPacket.GetBuffer(),objPacket.GetLength());
}

// GU_ID				ObjectGUID;						// °ÔÀÓ¿ÀºêÁ§Æ®¾ÆÀÌµð
// UINT8				iWeddingType;					// 1:±³Á¦, 2:ÇÁ·ÎÆ÷Áî, 3:°áÈ¥
// GLOBAL_STRING_ID		ErrorID;						// ¿¡·¯¾ÆÀÌµð(0ÀÌ¸é ¿¡·¯¾øÀ½)
// char					szCharName[LEN_NAME+1];
// UINT8				byAccept;						// 1:¼ö¶ô, 0:°ÅÀý
// WEDDING_INFO			WeddingInfo;					// ¿þµùÁ¤º¸
// TRASH_ITEM			TrashItem;						// »ç¿ëÇÒ ¾ÆÀÌÅÛ

void CPCMain::SendPacket_WEDDING_SC_RESPONSE(CPC* pPC, char* pszCharName, UINT8	iWeddingType, GLOBAL_STRING_ID ErrorID, UINT8 iAccept, int iTrashItemCnt, TRASH_ITEM* pTrashItem)
{
	CPacketComposer objPacket(WEDDING_SC_RESPONSE);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(iWeddingType);
	objPacket.PushBack(ErrorID);
	objPacket.PushBack(pszCharName, LEN_NAME+1);
	objPacket.PushBack(iAccept);

	if(0 == ErrorID && iAccept) // ¼º°ø/¼ö¶ô
	{
		objPacket.PushBack(pPC->GetWedding()->GetInfo(), sizeof(WEDDING_INFO));

		if(1 == iTrashItemCnt)
			objPacket.PushBack(pTrashItem, sizeof(TRASH_ITEM));
	}
	SENDPACKET2(pPC, objPacket);
}


void CPCMain::SendPacket_WEDDING_SD_RESPONSE(UINT8 iWeddingType, UINT64 iWeddingID, CPC* pActPC, CHARID RcvCharID, char* RcvCharName, INT64 iActEly, int iActDBPCDelItemCnt, DBPCItem* pActDBPCDelItem, TRASH_ITEM* pTrashItem)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(WEDDING_SD_RESPONSE);
	pMsg->PushBack(iWeddingType);
	pMsg->PushBack(iWeddingID);
	pMsg->PushBack(pActPC->GetCharID());
	pMsg->PushBack(RcvCharID);
	pMsg->PushBack(pActPC->GetName(), LEN_NAME+1);
	pMsg->PushBack(RcvCharName, LEN_NAME+1);
	pMsg->PushBack(iActEly);
	pMsg->PushBack(iActDBPCDelItemCnt);
	if(1 == iActDBPCDelItemCnt)
	{
		pMsg->PushBack(&pActDBPCDelItem[0], sizeof(DBPCItem));
		pMsg->PushBack(&pTrashItem[0], sizeof(TRASH_ITEM));
	}
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

void CPCMain::SendPacket_WEDDING_DS_RESPONSE(UINT8 iWeddingType, UINT64 iWeddingID, CHARID ActCharID, CHARID RcvCharID, char* ActCharName, char* RcvCharName, int iTrashItemCnt, TRASH_ITEM* pTrashItem)
{
	CPacketComposer objPacket(WEDDING_DS_RESPONSE);
	objPacket.PushBack(iWeddingType);
	objPacket.PushBack(iWeddingID);
	objPacket.PushBack(ActCharID);
	objPacket.PushBack(RcvCharID);
	objPacket.PushBack(ActCharName, LEN_NAME+1);
	objPacket.PushBack(RcvCharName, LEN_NAME+1);

	objPacket.PushBack(iTrashItemCnt);

	if(iTrashItemCnt == 1)
		objPacket.PushBack(&pTrashItem[0], sizeof(TRASH_ITEM));

	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)objPacket.GetBuffer(),objPacket.GetLength());
}

// char				szRcvCharName[LEN_NAME+1];		// ´ë»óÀÚÄ³¸¯ÅÍ¸í
// char				szActCharName[LEN_NAME+1];		// ¿äÃ»ÀÚÄ³¸¯ÅÍ¸í
// INT32			iActCharID;						// ¿äÃ»ÀÚÀÚÄ³¸¯ÅÍDBÅ°
// UINT16			wActServerID;					// ¿äÃ»ÀÚ¼­¹ö¾ÆÀÌµð
// INSTANCE_ID		ActPCIID;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
// UINT64			iWeddingID;						// WeddingID
void CPCMain::SendPacket_WEDDING_GM_RESPONSE_RECV(CPC* pPC, char* pszCharName, GLOBAL_STRING_ID	ErrorID, UINT64 iWeddingID)
{
	CPacketComposer objPacket(WEDDING_GM_RESPONSE_RECV);
	objPacket.PushBack(pszCharName, LEN_NAME+1);
	objPacket.PushBack(pPC->GetName(), LEN_NAME+1);
	objPacket.PushBack(pPC->GetCharID());
	objPacket.PushBack((UINT16)g_ServerID);
	objPacket.PushBack(pPC->GetID());
	objPacket.PushBack(ErrorID);
	objPacket.PushBack(iWeddingID);
	
	//SENDPACKET2(pPC, objPacket);
	g_Connector2MS.SendBufferEx(objPacket.GetBuffer(),objPacket.GetLength());
}


void CPCMain::SendPacket_WEDDING_SC_PARTING(CPC* pPC, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer objPacket(WEDDING_SC_PARTING);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(ErrorID);
	SENDPACKET2(pPC, objPacket);
}

void CPCMain::SendPacket_WEDDING_SC_MOTION_STARTEND(CPC* pPC, UINT8	iStartEnd)
{
	CPacketComposer objPacket(WEDDING_SC_MOTION_STARTEND);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(iStartEnd);
	SENDPACKET2(pPC, objPacket);
}

void CPCMain::SendPacket_WEDDING_SC_UPDATEMEMBER(CPC* pPC, GU_ID PartnerID, UINT16 iServerID, int usStageID, int usMapGroupID)
{
	CPacketComposer objPacket(WEDDING_SC_UPDATEMEMBER);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(PartnerID);
	objPacket.PushBack(iServerID);
	objPacket.PushBack(usStageID);
	objPacket.PushBack(usMapGroupID);
	SENDPACKET2(pPC, objPacket);
}

void CPCMain::SendPacket_WEDDING_GM_UPDATEMEMBER(CPC* pPC, CHARID charID)
{
	CPacketComposer objPacket(WEDDING_GM_UPDATEMEMBER);
	objPacket.PushBack(pPC->GetID());
	objPacket.PushBack(charID);
	
	g_Connector2MS.SendBufferEx(objPacket.GetBuffer(),objPacket.GetLength());
}


void CPCMain::SendPacket_WEDDING_SD_LEVELUP(CPC* pPC)
{
	//10ºÐ¸¶´Ù °áÈ¥ Á¤º¸ µðºñ¿¡ ¾÷µ¥ÀÌÆ® ÇÔ, °áÈ¥(±³Á¦)»óÅÂÀÏ¶§¸¸ ÇØ´ç
	if(pPC->GetWedding()->GetStatus() == WEDDING_STATUS_NONE) return;

	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(WEDDING_SD_LEVELUP);
	pMsg->PushBack(pPC->GetWedding()->GetID());
	pMsg->PushBack(pPC->GetWedding()->GetLv());

	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

void CPCMain::SendPacket_WEDDING_SD_UPDATE_LP(CPC* pPC)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(WEDDING_SD_UPDATE_LP);
	pMsg->PushBack(pPC->GetWedding()->GetID());
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(pPC->GetWedding()->GetLP());
	//pMsg->PushBack(pPC->GetWedding()->GetLPM());

	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

void CPCMain::SendPacket_WEDDING_SD_UPDATE_LPM(CPC* pPC, bool bLPMUpdateTime)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(WEDDING_SD_UPDATE_LPM);
	pMsg->PushBack(pPC->GetWedding()->GetID());
	pMsg->PushBack(pPC->GetWedding()->GetLPM());
	pMsg->PushBack((UINT8)bLPMUpdateTime);

	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

void CPCMain::SendPacket_WEDDING_SD_PARTING(UINT64 iWeddingID, CPC* pActPC, CHARID PartCharID, INT64 iActEly, UINT8 oldStatus)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(WEDDING_SD_PARTING);
	pMsg->PushBack(iWeddingID);
	pMsg->PushBack(pActPC->GetCharID());
	pMsg->PushBack(PartCharID);
	pMsg->PushBack(iActEly);
	pMsg->PushBack(oldStatus);
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

void CPCMain::SendPacket_WEDDING_GM_PARTING(UINT64 iWeddingID, CPC* pActPC, CHARID PartCharID, TIMESTAMP_STRUCT partingTime)
{
	CPacketComposer objPacket(WEDDING_GM_PARTING);
	objPacket.PushBack(pActPC->GetCharID());
	objPacket.PushBack(PartCharID);
	objPacket.PushBack(&partingTime, sizeof(TIMESTAMP_STRUCT));
	
	g_Connector2MS.SendBufferEx(objPacket.GetBuffer(),objPacket.GetLength());
}


void CPCMain::SendPacket_WEDDING_SC_SUMMON_RESPONSE(CPC* pPC, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer objPacket(WEDDING_SC_SUMMON_RESPONSE);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(ErrorID);
	
	SENDPACKET2(pPC, objPacket);
}

void CPCMain::SendPacket_WEDDING_SC_SUMMON_RESPONSE_RECV(CPC* pPC, GLOBAL_STRING_ID ErrorID, UINT8 byAccept)
{
	CPacketComposer objPacket(WEDDING_SC_SUMMON_RESPONSE_RECV);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(ErrorID);
	objPacket.PushBack(byAccept);
	
	SENDPACKET2(pPC, objPacket);
}

void CPCMain::SendPacket_WEDDING_SC_SUMMON_REQUEST(CPC* pPC)
{
	CPacketComposer objPacket(WEDDING_SC_SUMMON_REQUEST);
	objPacket.PushBack(pPC->GetGUID());
	
	SENDPACKET2(pPC, objPacket);
}

void CPCMain::SendPacket_WEDDING_SC_SUMMON_REQUEST_ERR(CPC* pPC, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer objPacket(WEDDING_SC_SUMMON_REQUEST_ERR);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(ErrorID);
	
	SENDPACKET2(pPC, objPacket);
}

void CPCMain::SendPacket_WEDDING_GM_PARTLOGIN(UINT64 iWeddingID, CPC* pActPC, CHARID PartCharID)
{
	CPacketComposer objPacket(WEDDING_GM_PARTLOGIN);
	objPacket.PushBack(pActPC->GetCharID());
	objPacket.PushBack(PartCharID);
	
	g_Connector2MS.SendBufferEx(objPacket.GetBuffer(),objPacket.GetLength());
}

void CPCMain::SendPacket_WEDDING_GM_UPDATE_LPM(UINT64 iWeddingID, CPC* pActPC, CHARID PartCharID, UINT8 iLv, int iLPM)
{
	CPacketComposer objPacket(WEDDING_GM_UPDATE_LPM);
	objPacket.PushBack(pActPC->GetCharID());
	objPacket.PushBack(PartCharID);
	objPacket.PushBack(iLv);
	objPacket.PushBack(iLPM);
	
	g_Connector2MS.SendBufferEx(objPacket.GetBuffer(),objPacket.GetLength());
}


void CPCMain::SendPacket_WEDDING_SC_WEDDING_CANCEL(CPC* pPC)
{
	CPacketComposer objPacket(WEDDING_SC_WEDDING_CANCEL);
	objPacket.PushBack(pPC->GetGUID());
	SENDPACKET2(pPC, objPacket);
}

void CPCMain::SendPacket_WEDDING_DS_PARTING(UINT64 iWeddingID, TIMESTAMP_STRUCT partingTime, CHARID ActCharID, CHARID PartCharID)
{
	CPacketComposer objPacket(WEDDING_DS_PARTING);
	objPacket.PushBack(iWeddingID);
	objPacket.PushBack(&partingTime, sizeof(TIMESTAMP_STRUCT));
	objPacket.PushBack(ActCharID);
	objPacket.PushBack(PartCharID);

	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)objPacket.GetBuffer(),objPacket.GetLength());
}

void CPCMain::SendPacket_WEDDING_SD_CHAT(UINT64 iWeddingID)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(WEDDING_SD_CHAT);
	pMsg->PushBack(iWeddingID);
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

////////////////////////////////////////////////////////////////////////////////
// Note		: ½ÅÃ»(±³Á¦,ÇÁ·¯Æ÷Áî, °áÈ¥)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_WEDDING_CS_REQUEST(CPC* pActPC, UINT8 iWeddingType, TCHAR* pszRcvCharName, int iEly, CONTAINER_SLOT* pItemSlot)
{

	// 2007.12.11 dhpark ÀÚ½ÅÀÌ PVP¼­¹ö¿¡ ÀÖ´ÂÁö °Ë»ç
	if(PEERTYPE_SERVER_PS == g_iServerType)
	{
		// GLOBAL_STRING_ID 51000021 : °ÝÅõÀå¿¡ ÀÖ´Â Ä³¸¯ÅÍµéÀº »ç¿ëÇÒ ¼ö ¾ø½À´Ï´Ù.
		SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, 51000021);
		return;
	}

	int ConsumEly;
	int	ConsumItemID;

	if(iWeddingType == WEDDING_TYPE_LOVE)
	{
		ConsumEly = GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ELY);
		ConsumItemID = GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ITEM);

		if(pActPC->GetWedding()->GetStatus() != WEDDING_STATUS_NONE)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_CS_REQUEST() -- if(pActPC->GetWedding()->GetStatus() != WEDDING_STATUS_NONE)\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
			SC_ERROR(szError);
			

			SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, DEFAULT_ERROR_ID);
			return;
		}

		//ÀÌº°ÆÐ³ÎÆ¼
		int elapsedTime = CheckWeddingPartingTime(pActPC); //ÃÊ´ÜÀ§·Î ¸®ÅÏ
		if(elapsedTime > 0)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_CS_REQUEST() -- if(minute < 0)\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
			SC_ERROR(szError);

			//Áö±ÝÀº ±× ÀÏÀ» ÇÒ ¼ö ¾ø½À´Ï´Ù.
			SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, 4000002); 

			//ÀÌº°Áö³­½Ã°£À» ¼ÂÆÃÈÄ
			pActPC->GetWedding()->SetPartingNum(elapsedTime);

			// Å¬¶óÀÌ¾ðÆ®¿Í µ¿±âÈ­
			SendPacket_WEDDING_SC_INFO(pActPC);
			return;
		}


		// »óÅÂ °Ë»ç(Act)
		if(!pActPC->CheckDoing(DOING_PLAY | DOING_TRADE | DOING_RCVTRADE | DOING_RCVINVITE_CHATROOM))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_CS_REQUEST() -- if(!pActPC->CheckDoing(DOING_PLAY | DOING_TRADE | DOING_RCVTRADE))\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
			SC_ERROR(szError);
			

			SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, DEFAULT_ERROR_ID);
			return;
		}

		// 2006.03.09 dhpark ¿äÃ»ÀÚ¿Í ´ë»óÀÚ°¡ µ¿ÀÏÀÎÀÎÁö °Ë»ç
		// 2008.10.17 dhpark Ä³¸¯¸íÀ» ´ë¼Ò¹®ÀÚ±¸ºÐ¾øÀÌ °Ë»çÇÏµµ·Ï ¼öÁ¤ÇÕ´Ï´Ù.(¶óÅ×ÀÏÀÇ Ä³¸¯¸íÀº ´ë¼Ò¹®ÀÚ ±¸ºÐÀ» ÇÏÁö ¾Ê½À´Ï´Ù.)
		if(0 == stricmp(pActPC->GetName(), pszRcvCharName))
		{
			// GLOBAL_STRING_ID 5208106 : °°Àº ¼ºº°ÀÇ Ä³¸¯ÅÍ¿¡°Ô´Â ±³Á¦¸¦ ½ÅÃ»ÇÒ ¼ö ¾ø½À´Ï´Ù.
			SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, 5208106);
			return;
		}
	}
	else if(iWeddingType == WEDDING_TYPE_PROPOSE)
	{
		ConsumEly = GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PROPOSE_ELY);
		ConsumItemID = GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PROPOSE_ITEM);

		if(pActPC->GetWedding()->GetStatus() != WEDDING_STATUS_LOVE && pActPC->GetWedding()->GetStatus() != WEDDING_STATUS_PROPOSE )
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_CS_REQUEST() -- if(pActPC->GetWedding()->GetStatus() != WEDDING_STATUS_LOVE && pActPC->GetWedding()->GetStatus() != WEDDING_STATUS_PROPOSE )\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
			SC_ERROR(szError);
			

			SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, DEFAULT_ERROR_ID);
			return;
		}

		// »óÅÂ °Ë»ç(Act)
		if(!pActPC->CheckDoing(DOING_PLAY | DOING_TRADE | DOING_RCVTRADE | DOING_RCVINVITE_CHATROOM))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_CS_REQUEST() -- if(!pActPC->CheckDoing(DOING_PLAY | DOING_TRADE | DOING_RCVTRADE))\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
			SC_ERROR(szError);
			

			SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, DEFAULT_ERROR_ID);
			return;
		}

		if(pActPC->GetWedding()->GetLPM() < GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PROPOSE_LPM))
		{
			SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, 4000002);
			return;
		}

		if(0 != _tcscmp(pActPC->GetWedding()->GetInfo()->szPartName, pszRcvCharName))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_CS_REQUEST() -- if(0 != _tcscmp(pActPC->GetWedding()->GetInfo()->szPartName, pszRcvCharName))\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
			SC_ERROR(szError);
			

			SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, DEFAULT_ERROR_ID);

			return;
		}

	}
	else if(iWeddingType == WEDDING_TYPE_WEDDING)
	{ 
		//°áÈ¥½ÅÃ»½Ã ¼Òºñ¿¤¸®,¼Òºñ¾ÆÀÌÅÛÀÌ ¾øÀ½
		ConsumEly = 0;
		ConsumItemID = 0;

		if(pActPC->GetWedding()->GetStatus() != WEDDING_STATUS_PROPOSE )
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_CS_REQUEST() -- if(pActPC->GetWedding()->GetStatus() != WEDDING_STATUS_PROPOSE )\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
			SC_ERROR(szError);
			

			SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, DEFAULT_ERROR_ID);
			return;
		}

		// »óÅÂ °Ë»ç(Act)
		if(!pActPC->CheckDoing(DOING_CUTIN))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_CS_REQUEST() -- if(!pActPC->CheckDoing(DOING_PLAY | DOING_TRADE | DOING_RCVTRADE))\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
			SC_ERROR(szError);

			SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, DEFAULT_ERROR_ID);
			return;
		}

		if(0 != _tcscmp(pActPC->GetWedding()->GetInfo()->szPartName, pszRcvCharName))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_CS_REQUEST() -- if(0 != _tcscmp(pActPC->GetWedding()->GetInfo()->szPartName, pszRcvCharName))\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
			SC_ERROR(szError);

			SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, DEFAULT_ERROR_ID);
			return;
		}

		//ÇöÀç Ã¤³Î¿¡¼­ °áÈ¥½ÄÀÌ ÁøÇàµÇ´Â°æ¿ì
		if(GetWeddingManager()->GetWedding())
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_CS_REQUEST() -- if(GetWeddingManager()->GetWedding())\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
			SC_ERROR(szError);

			SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, 4000002);
			return;
		}


		if(!pActPC->GetEffectHandler().CheckHaveEffect(GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_WEDDING_EFFECTID)))
		{
			//°áÈ¥ º¹Àå(¸ðÀÚ, ÇÑ¹ú ¿Ê, ²É´Ù¹ß, ½Å¹ß)À» °®ÃßÁö ¾Ê¾Ò½À´Ï´Ù.
			SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, 5208121);
			return;
		}
	}

	
	// ely
	if(iEly != ConsumEly)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_CS_REQUEST() -- iEly != ConsumEly\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);

		SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, DEFAULT_ERROR_ID);
		return;
	}

	if(iEly > 0 && pActPC->GetMoney() < iEly)
	{
		// GLOBAL_STRING_ID 27000005 : Ely°¡ ºÎÁ·ÇÕ´Ï´Ù. 
		SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, 27000005);
		return;
	}

	if(pActPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_CS_REQUEST() -- if(pActPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);

		//Áö±ÝÀº ±× ÀÏÀ» ÇÒ ¼ö ¾ø½À´Ï´Ù.
		SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, 4000002); 
		return;
	}

	// item
	// ¾ÆÀÌÅÛÀÌ Á¸ÀçÇÏ´ÂÁö °Ë»ç
	if(pItemSlot)
	{
		CItem* pItem = pActPC->GetItem(pItemSlot->ContainerType, pItemSlot->SlotIndex);
		if(ConsumItemID > 0 && !pItem) 
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_CS_REQUEST() -- if(ConsumItemID > 0 && !pItem)\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
			SC_ERROR(szError);

			SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, DEFAULT_ERROR_ID);
			return;

		}
	}


	//°°Àº Ã¤³Î¿¡ ÀÖ´ÂÁö °Ë»ç
	CPC* pRcvPC = GetPCMgr()->Find(pszRcvCharName);
	CLTAutoPtr<CPC> apRcvPC(pRcvPC);
	if(!pRcvPC) 
	{
		if(iWeddingType == WEDDING_TYPE_LOVE) // MS¿¡¼­ Àü´Þ
		{
			SendPacket_WEDDING_GM_REQUEST(pActPC, pszRcvCharName); // MS¿¡ ¼Û½Å
		}
		else
		{
			// ÇØ´ç Ä³¸¯ÅÍ¸íÀ» Ã£À» ¼ö ¾ø½À´Ï´Ù.
			SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, 5006000); 
			return;
		}
	}
	else
	{
		if(iWeddingType == WEDDING_TYPE_LOVE)
		{
			// »óÅÂ °Ë»ç(Rcv)
			if(!pRcvPC->CheckDoing(DOING_PLAY))
			{
				//[%s]´ÔÀº ±³Á¦ ½ÅÃ»À» ¹ÞÀ» ¼ö ¾ø´Â »óÅÂ ÀÔ´Ï´Ù.\n Àá½Ã ÈÄ¿¡ ´Ù½Ã ½ÅÃ»ÇÏ¼¼¿ä.
				SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, 5208105); 
				return;
			}

			if(pRcvPC->GetGender() == pActPC->GetGender())
			{
				//°°Àº ¼ºº°ÀÇ Ä³¸¯ÅÍ¿¡°Ô´Â ±³Á¦¸¦ ½ÅÃ»ÇÒ ¼ö ¾ø½À´Ï´Ù.
				SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, WEDDING_TYPE_LOVE, 5208106); 
				return;
			}

			// Á×¾ú´ÂÁö °Ë»ç
			if(pRcvPC->IsDead())
			{
				//[%s]´ÔÀº ±³Á¦ ½ÅÃ»À» ¹ÞÀ» ¼ö ¾ø´Â »óÅÂ ÀÔ´Ï´Ù.\n Àá½Ã ÈÄ¿¡ ´Ù½Ã ½ÅÃ»ÇÏ¼¼¿ä.
				SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, 5208105); 
				return;
			}

			//¿É¼Ç
			if(!pRcvPC->ActionRestrict_IsAllowed(SSO_REQ_LOVE))
			{
				//[%s]´ÔÀº ±³Á¦ ½ÅÃ» °ÅºÎ »óÅÂ ÀÔ´Ï´Ù.
				SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, 5208104); 
				return;
			}

			//ÀÌº°ÆÐ³ÎÆ¼
			if(CheckWeddingPartingTime(pRcvPC) > 0)
			{
				// GLOBAL_STRING_ID 5208108 : ´ë»óÀº ÀÌº° ÇÑÁö [%d] ±â°£ÀÌ Áö³ªÁö ¾Ê¾Æ ±³Á¦¸¦ ÇÒ ¼ö ¾ø´Â »óÅÂ ÀÔ´Ï´Ù.
				SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, 5208108); 
				return;
			}

			if(pRcvPC->GetWedding()->GetStatus() != WEDDING_STATUS_NONE)
			{
				// GLOBAL_STRING_ID 5208103 : [%s]´ÔÀº ÀÌ¹Ì Â¦²áÀÌ ÀÖ´Â »ó´ë ÀÔ´Ï´Ù.
				SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, 5208103); 
				return;
			}

			SendPacket_WEDDING_SC_REQUEST_RECV(pRcvPC, iWeddingType, pActPC->GetName());

		}
		else if(iWeddingType == WEDDING_TYPE_PROPOSE)
		{
			// »óÅÂ °Ë»ç(Rcv)
			if(!pRcvPC->CheckDoing(DOING_PLAY))
			{
				//[%s]´ÔÀº ÇÁ·¯Æ÷Áî¸¦ ¹ÞÀ» ¼ö ¾ø´Â »óÅÂ ÀÔ´Ï´Ù. Àá½Ã ÈÄ¿¡ ´Ù½Ã ½Ãµµ ÇÏ¼¼¿ä
				SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, 5208117); 
				return;
			}

			// Á×¾ú´ÂÁö °Ë»ç
			if(pRcvPC->IsDead())
			{
				//[%s]´ÔÀº ÇÁ·¯Æ÷Áî¸¦ ¹ÞÀ» ¼ö ¾ø´Â »óÅÂ ÀÔ´Ï´Ù. Àá½Ã ÈÄ¿¡ ´Ù½Ã ½Ãµµ ÇÏ¼¼¿ä
				SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, 5208117); 
				return;
			}

			if(pRcvPC->GetWedding()->GetStatus() != WEDDING_STATUS_LOVE && pRcvPC->GetWedding()->GetStatus() != WEDDING_STATUS_PROPOSE )
			{
				char szError[512] = {0,};
				sprintf(szError, "Proc_WEDDING_CS_REQUEST() -- if(pActPC->GetWedding()->GetStatus() != WEDDING_STATUS_LOVE && pActPC->GetWedding()->GetStatus() != WEDDING_STATUS_PROPOSE )\n");
				SC_ERROR(szError);
				sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
				SC_ERROR(szError);

				SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, DEFAULT_ERROR_ID);
				return;

			}

			if( pActPC->GetStageID() != pRcvPC->GetStageID() || pActPC->GetMapGroupID() != pRcvPC->GetMapGroupID())
			{
				//ÇÁ·¯Æ÷Áî¸¦ ¹ÞÀ» ´ë»óÀÌ ÇÁ·¯Æ÷Áî °¡´É °Å¸®¿¡ ¾ø½À´Ï´Ù.
				SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, 5208111); 
				return;
			}

			if( abs(pActPC->GetPosX() - pRcvPC->GetPosX()) > GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PROPOSE_DISTANCE ) ||
				abs(pActPC->GetPosY() - pRcvPC->GetPosY()) > GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PROPOSE_DISTANCE ))
			{
				//ÇÁ·¯Æ÷Áî¸¦ ¹ÞÀ» ´ë»óÀÌ ÇÁ·¯Æ÷Áî °¡´É °Å¸®¿¡ ¾ø½À´Ï´Ù.
				SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, 5208111); 
				return;
			}

			SendPacket_WEDDING_SC_REQUEST_RECV(pRcvPC, iWeddingType, pActPC->GetName());

			UseWeddingSkill(pRcvPC, GetWeddingMotion()->GetProSkillID(WEDDING_PRO_REQ, pActPC->GetGender(), pRcvPC->GetGender()), GetWeddingMotion()->GetProFace(WEDDING_PRO_REQ, pActPC->GetGender(), pRcvPC->GetGender()));
			UseWeddingSkill(pActPC, GetWeddingMotion()->GetProSkillID(WEDDING_PRO_REQ, pActPC->GetGender(), pActPC->GetGender()), GetWeddingMotion()->GetProFace(WEDDING_PRO_REQ, pActPC->GetGender(), pActPC->GetGender()));


		}
		else if(iWeddingType == WEDDING_TYPE_WEDDING)
		{
			// »óÅÂ °Ë»ç(Rcv)
			if(!pRcvPC->CheckDoing(DOING_PLAY))
			{
				//[%s]´ÔÀº ÇÁ·¯Æ÷Áî¸¦ ¹ÞÀ» ¼ö ¾ø´Â »óÅÂ ÀÔ´Ï´Ù. Àá½Ã ÈÄ¿¡ ´Ù½Ã ½Ãµµ ÇÏ¼¼¿ä
				SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, 5208117); 
				return;
			}

			// Á×¾ú´ÂÁö °Ë»ç
			if(pRcvPC->IsDead())
			{
				//[%s]´ÔÀº ÇÁ·¯Æ÷Áî¸¦ ¹ÞÀ» ¼ö ¾ø´Â »óÅÂ ÀÔ´Ï´Ù. Àá½Ã ÈÄ¿¡ ´Ù½Ã ½Ãµµ ÇÏ¼¼¿ä
				SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, 5208117); 
				return;
			}

			if(pRcvPC->GetWedding()->GetStatus() != WEDDING_STATUS_PROPOSE )
			{
				char szError[512] = {0,};
				sprintf(szError, "Proc_WEDDING_CS_REQUEST() -- if(pRcvPC->GetWedding()->GetStatus() != WEDDING_STATUS_PROPOSE )\n");
				SC_ERROR(szError);
				sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
				SC_ERROR(szError);

				SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, DEFAULT_ERROR_ID);
				return;

			}

			if(!pRcvPC->GetEffectHandler().CheckHaveEffect(GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_WEDDING_EFFECTID)))
			{
				//°áÈ¥ º¹Àå(¸ðÀÚ, ÇÑ¹ú ¿Ê, ²É´Ù¹ß, ½Å¹ß)À» °®ÃßÁö ¾Ê¾Ò½À´Ï´Ù.
				SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, 5208121);
				return;
			}

			if( pActPC->GetStageID() != pRcvPC->GetStageID() || pActPC->GetMapGroupID() != pRcvPC->GetMapGroupID())
			{
				//°áÈ¥ÁøÇà °¡´É °Å¸®¸¦ ¹þ¾î³µ½À´Ï´Ù.
				SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, 5208145); 
				return;
			}

			if( abs(pActPC->GetPosX() - pRcvPC->GetPosX()) > GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_WEDDING_DISTANCE ) ||
				abs(pActPC->GetPosY() - pRcvPC->GetPosY()) > GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_WEDDING_DISTANCE ))
			{
				//°áÈ¥ÁøÇà °¡´É °Å¸®¸¦ ¹þ¾î³µ½À´Ï´Ù.
				SendPacket_WEDDING_SC_REQUEST(pActPC, pszRcvCharName, iWeddingType, 5208145); 
				return;
			}

			//pActPC->GetWedding()->SetChat(false);
			//pRcvPC->GetWedding()->SetChat(false);

			SendPacket_WEDDING_SC_REQUEST_RECV(pRcvPC, iWeddingType, pActPC->GetName());

		}
	}

}


////////////////////////////////////////////////////////////////////////////////
// Note		: ½ÅÃ»ÀÀ´ä(±³Á¦,ÇÁ·¯Æ÷Áî, °áÈ¥)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_WEDDING_CS_RESPONSE(CPC* pRcvPC, UINT8 iWeddingType, TCHAR* pszActCharName, UINT8 iAccept)
{
	// »óÅÂ °Ë»ç(Rcv)
	if(!pRcvPC->CheckDoing(DOING_PLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(!pActPC->CheckDoing(DOING_PLAY))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// Á×¾ú´ÂÁö °Ë»ç
	if(pRcvPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(pRcvPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	if(iWeddingType == WEDDING_TYPE_LOVE)
	{
		if(pRcvPC->GetWedding()->GetStatus() != WEDDING_STATUS_NONE)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(pRcvPC->GetWedding()->GetStatus() != WEDDING_STATUS_NONE)\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetDoing());
			SC_ERROR(szError);
			return;
		}
	}
	else if(iWeddingType == WEDDING_TYPE_PROPOSE)
	{
		if(pRcvPC->GetWedding()->GetStatus() != WEDDING_STATUS_LOVE && pRcvPC->GetWedding()->GetStatus() != WEDDING_STATUS_PROPOSE )
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(pRcvPC->GetWedding()->GetStatus() != WEDDING_STATUS_LOVE && pRcvPC->GetWedding()->GetStatus() != WEDDING_STATUS_PROPOSE )\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetDoing());
			SC_ERROR(szError);
			return;
		}
	}
	else if(iWeddingType == WEDDING_TYPE_WEDDING)
	{
		if(pRcvPC->GetWedding()->GetStatus() != WEDDING_STATUS_PROPOSE )
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(pRcvPC->GetWedding()->GetStatus() != WEDDING_STATUS_PROPOSE )\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetDoing());
			SC_ERROR(szError);
			return;
		}

		if(0 != _tcscmp(pRcvPC->GetWedding()->GetInfo()->szPartName, pszActCharName))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(0 != _tcscmp(pRcvPC->GetWedding()->GetInfo()->szPartName, pszActCharName))\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetDoing());
			SC_ERROR(szError);
			return;
		}
	}

	//°°Àº Ã¤³Î¿¡ ÀÖ´ÂÁö °Ë»ç
	CPC* pActPC = GetPCMgr()->Find(pszActCharName);
	CLTAutoPtr<CPC> apActPC(pActPC);
	if(!pActPC) 
	{
		if(iWeddingType == WEDDING_TYPE_LOVE) // MS¿¡¼­ Àü´Þ
		{
			if(!iAccept) // °ÅÀý
			{
				//´ë»óÀÚ¿¡°Ô´Â ¾Èº¸³»´Â°É·Î °áÁ¤(¸Þ¼¼Áö°¡ º¸ÀÌÁö ¾Ê´Â´Ù)
				//SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pszActCharName, iWeddingType, 0, iAccept);
			}			
			else //¼ö¶ô
			{
				// ÀÏ´Ü WEDDING_CS_RESPONSE ÀÌ µé¾î¿ÔÀ»¶§ ¹Ù·Î ±³Á¦»óÅÂ(WEDDING_STATUS_LOVE)·Î¼ÂÆÃ
				// ÈÄ¿¡ error°¡ µé¾î¿À¸é ´Ù½Ã ¼ÂÆÃ
				pRcvPC->GetWedding()->SetStatus(WEDDING_STATUS_LOVE);
			}

			SendPacket_WEDDING_GM_RESPONSE(pRcvPC, pszActCharName, iAccept); // MS¿¡ ¼Û½Å
		}
		else
		{
			// ÇØ´ç Ä³¸¯ÅÍ¸íÀ» Ã£À» ¼ö ¾ø½À´Ï´Ù.
			SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pszActCharName, iWeddingType, 5006000); 
			return;
		}
	}
	else
	{
		if(iWeddingType == WEDDING_TYPE_LOVE)
		{
			if(!iAccept) // °ÅÀý
			{
				//SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pActPC->GetName(), iWeddingType, 0, iAccept);
				SendPacket_WEDDING_SC_RESPONSE(pActPC, pRcvPC->GetName(), iWeddingType, 0, iAccept);
			}
			else if(iAccept) // ¼ö¶ô
			{
				if(pActPC->GetWedding()->GetStatus() != WEDDING_STATUS_NONE)
				{
					char szError[512] = {0,};
					sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(pActPC->GetWedding()->GetStatus() != WEDDING_STATUS_NONE)\n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d], WeddingStatus = %d, WeddingType = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetWedding()->GetStatus(), iWeddingType);
					SC_ERROR(szError);

					return;
				}

				// »óÅÂ °Ë»ç(Rcv)
				if(!pActPC->CheckDoing(DOING_PLAY))
				{
					char szError[512] = {0,};
					sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(!pActPC->CheckDoing(DOING_PLAY))\n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d] WeddingType = %d iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), iWeddingType, pActPC->GetDoing());
					SC_ERROR(szError);

					// [%s]´ÔÀº ±³Á¦ ½ÅÃ»À» ¹ÞÀ» ¼ö ¾ø´Â »óÅÂ ÀÔ´Ï´Ù.\n Àá½Ã ÈÄ¿¡ ´Ù½Ã ½ÅÃ»ÇÏ¼¼¿ä.
					SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pActPC->GetName(), iWeddingType, 5208105); 
					return;
				}

				// Á×¾ú´ÂÁö °Ë»ç
				if(pActPC->IsDead())
				{
					char szError[512] = {0,};
					sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(pActPC->IsDead()\n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d] WeddingType = %d\n", pActPC->GetName(), pActPC->GetCharID(), iWeddingType);
					SC_ERROR(szError);

					// [%s]´ÔÀº ±³Á¦ ½ÅÃ»À» ¹ÞÀ» ¼ö ¾ø´Â »óÅÂ ÀÔ´Ï´Ù.\n Àá½Ã ÈÄ¿¡ ´Ù½Ã ½ÅÃ»ÇÏ¼¼¿ä.
					SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pActPC->GetName(), iWeddingType, 5208105); 
					return;
				}

				if(pRcvPC->GetGender() == pActPC->GetGender())
				{
					char szError[512] = {0,};
					sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(pRcvPC->GetGender() == pActPC->GetGender())\n");
					SC_ERROR(szError);
					sprintf(szError, "    ActCharName = %s[%d][%d] RcvCharName = %s[%d][%d] WeddingType = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGender(), pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetGender(), iWeddingType);
					SC_ERROR(szError);

					//°°Àº ¼ºº°ÀÇ Ä³¸¯ÅÍ¿¡°Ô´Â ±³Á¦¸¦ ½ÅÃ»ÇÒ ¼ö ¾ø½À´Ï´Ù.
					SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pszActCharName, iWeddingType, 5208106); 
					return;
				}

				// ely
				if(GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ELY) > 0 && pActPC->GetMoney() < GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ELY))
				{
					char szError[512] = {0,};
					sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ELY) > 0 && pActPC->GetMoney() < GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ELY))\n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d] WeddingType = %d\n", pActPC->GetName(), pActPC->GetCharID(), iWeddingType);
					SC_ERROR(szError);

					// »ó´ë¹æÀº ÇöÀç ±× ÀÏÀ» ÇÒ ¼ö ¾ø½À´Ï´Ù.(±âÈ¹ÀÚÇùÀÇ)
					SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pszActCharName, iWeddingType, 4000003);
					return;
				}

				if(pActPC->IsBlock())
				{
					char szError[512] = {0,};
					sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(pActPC->IsBlock())\n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d] WeddingType = %d\n", pActPC->GetName(), pActPC->GetCharID(), iWeddingType);
					SC_ERROR(szError);

					// [%s]´ÔÀº ±³Á¦ ½ÅÃ»À» ¹ÞÀ» ¼ö ¾ø´Â »óÅÂ ÀÔ´Ï´Ù.\n Àá½Ã ÈÄ¿¡ ´Ù½Ã ½ÅÃ»ÇÏ¼¼¿ä.
					SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pszActCharName, iWeddingType, 5208105); 
					return;
				}

				// item
				if(GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ITEM) > 0 && !CheckHaveItemInInventory(pActPC, GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ITEM), 1))
				{
					char szError[512] = {0,};
					sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(pRcvPC->GetGender() == pActPC->GetGender())\n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d] WeddingType = %d\n", pActPC->GetName(), pActPC->GetCharID(), iWeddingType);
					SC_ERROR(szError);

					// »ó´ë¹æÀº ÇöÀç ±× ÀÏÀ» ÇÒ ¼ö ¾ø½À´Ï´Ù.(±âÈ¹ÀÚÇùÀÇ)
					SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pszActCharName, iWeddingType, 4000003);
					return;
				}

				// ºí·Ï»óÅÂ¸¦ ¼³Á¤ÇÕ´Ï´Ù.
				pActPC->SetBlock();

				int iActDBPCDelItemCnt = 0;
				DBPCItem arrActDBPCDelItem[1]; // ¾ÆÀÌÅÛÀÌ ³ª´©¾îÁ³À»¶§¸¦ ´ëºñÇØ¼­ ÃÖ´ë°ªÀ¸·Î ¼³Á¤ÇÕ´Ï´Ù.
				ZeroMemory(arrActDBPCDelItem, sizeof(DBPCItem));

				TRASH_ITEM arrTrashItem[1];
				ZeroMemory(arrTrashItem, sizeof(TRASH_ITEM));


				//¾ÆÀÌÅÛ¼Òºñ
				if(GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ITEM) > 0)
				{
					iActDBPCDelItemCnt = 1;

					// »èÁ¦¾ÆÀÌÅÛÀÇ DBÁ¤º¸¸¦ ¼¼ÆÃÇÕ´Ï´Ù. ¾ÆÀÌÅÛ°Ë»ç, ½½·Ô°Ë»ç
					if(!MakeConsumptionItemForWedding(pActPC, GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ITEM), arrActDBPCDelItem, arrTrashItem))
					{
						char szError[512] = {0,};
						sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(!MakeConsumptionItemForWedding())\n");
						SC_ERROR(szError);
						sprintf(szError, "    CharName = %s[%d], ConsumptionItemID = %d\n", pActPC->GetName(), pActPC->GetCharID(), GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ITEM));
						SC_ERROR(szError);
						
						// »ó´ë¹æÀº ÇöÀç ±× ÀÏÀ» ÇÒ ¼ö ¾ø½À´Ï´Ù.(±âÈ¹ÀÚÇùÀÇ)
						SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pszActCharName, iWeddingType, 4000003);

						return;
					}

					if(0 >= pActPC->TrashItem(arrTrashItem[0].iContainerSlot.ContainerType, arrTrashItem[0].iContainerSlot.SlotIndex, arrTrashItem[0].iCount))
					{
						char szError[512] = {0,};
						sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(0 >= pActPC->TrashItem()) *** Fatal Error ***\n");
						SC_ERROR(szError);
						sprintf(szError, "    CharName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
						SC_ERROR(szError);
				
						// »ó´ë¹æÀº ÇöÀç ±× ÀÏÀ» ÇÒ ¼ö ¾ø½À´Ï´Ù.(±âÈ¹ÀÚÇùÀÇ)
						SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pszActCharName, iWeddingType, 4000003);
					}

				}

				__int64 iActGMoney = 0;

				//¿¤¸®¼Òºñ
				if(GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ELY) > 0)
				{
					iActGMoney = pActPC->GetMoney() - GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ELY);
					
					pActPC->SetMoney(iActGMoney);

					// money È¹µæ µ¿±âÈ­
					STATUS_CHANGE_EX tStatPack = {STATUS_EX_ELY,pActPC->GetMoney()};
					SendUpdateStatEx(pActPC,1,&tStatPack);
				}

				pRcvPC->GetWedding()->InitInfo(WEDDING_TYPE_LOVE, pszActCharName, pActPC->GetCharID());
				pActPC->GetWedding()->InitInfo(WEDDING_TYPE_LOVE, pRcvPC->GetName(), pRcvPC->GetCharID());

				// µðºñ¼ÂÆÃ
				SendPacket_WEDDING_SD_RESPONSE(iWeddingType, 0, pActPC, pRcvPC->GetCharID(), pRcvPC->GetName(), iActGMoney, iActDBPCDelItemCnt, arrActDBPCDelItem, arrTrashItem);

				
			}
		}
		else if(iWeddingType == WEDDING_TYPE_PROPOSE)
		{
			if(!iAccept) // °ÅÀý
			{
				//SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pActPC->GetName(), iWeddingType, 0, iAccept);
				SendPacket_WEDDING_SC_RESPONSE(pActPC, pRcvPC->GetName(), iWeddingType, 0, iAccept);

				UseWeddingSkill(pRcvPC, GetWeddingMotion()->GetProSkillID(WEDDING_PRO_FAIL, pActPC->GetGender(), pRcvPC->GetGender()), GetWeddingMotion()->GetProFace(WEDDING_PRO_FAIL, pActPC->GetGender(), pRcvPC->GetGender()));
				UseWeddingSkill(pActPC, GetWeddingMotion()->GetProSkillID(WEDDING_PRO_FAIL, pActPC->GetGender(), pActPC->GetGender()), GetWeddingMotion()->GetProFace(WEDDING_PRO_FAIL, pActPC->GetGender(), pActPC->GetGender()));

			}
			else if(iAccept) // ¼ö¶ô
			{
				// »óÅÂ °Ë»ç(Rcv)
				if(!pActPC->CheckDoing(DOING_PLAY))
				{
					char szError[512] = {0,};
					sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(!pActPC->CheckDoing(DOING_PLAY))\n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d] WeddingType = %d iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), iWeddingType, pActPC->GetDoing());
					SC_ERROR(szError);

					//[%s]´ÔÀº ÇÁ·¯Æ÷Áî¸¦ ¹ÞÀ» ¼ö ¾ø´Â »óÅÂ ÀÔ´Ï´Ù. Àá½Ã ÈÄ¿¡ ´Ù½Ã ½Ãµµ ÇÏ¼¼¿ä
					SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pActPC->GetName(), iWeddingType, 5208117); 
					return;
				}

				// Á×¾ú´ÂÁö °Ë»ç
				if(pActPC->IsDead())
				{
					char szError[512] = {0,};
					sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(pActPC->IsDead()\n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d] WeddingType = %d\n", pActPC->GetName(), pActPC->GetCharID(), iWeddingType);
					SC_ERROR(szError);

					//[%s]´ÔÀº ÇÁ·¯Æ÷Áî¸¦ ¹ÞÀ» ¼ö ¾ø´Â »óÅÂ ÀÔ´Ï´Ù. Àá½Ã ÈÄ¿¡ ´Ù½Ã ½Ãµµ ÇÏ¼¼¿ä
					SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pActPC->GetName(), iWeddingType, 5208117); 
					return;
				}

				if(pActPC->GetWedding()->GetStatus() != WEDDING_STATUS_LOVE && pActPC->GetWedding()->GetStatus() != WEDDING_STATUS_PROPOSE )
				{
					char szError[512] = {0,};
					sprintf(szError, "Proc_WEDDING_CS_REQUEST() -- if(pActPC->GetWedding()->GetStatus() != WEDDING_STATUS_LOVE && pActPC->GetWedding()->GetStatus() != WEDDING_STATUS_PROPOSE )\n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d], WeddingStatus = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetWedding()->GetStatus());
					SC_ERROR(szError);
					return;
				}

				if( pActPC->GetStageID() != pRcvPC->GetStageID() || pActPC->GetMapGroupID() != pRcvPC->GetMapGroupID())
				{
					//ÇÁ·¯Æ÷Áî¸¦ ¹ÞÀ» ´ë»óÀÌ ÇÁ·¯Æ÷Áî °¡´É °Å¸®¿¡ ¾ø½À´Ï´Ù.
					SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pActPC->GetName(), iWeddingType, 5208111); 
					return;
				}

				if( abs(pActPC->GetPosX() - pRcvPC->GetPosX()) > GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PROPOSE_DISTANCE ) ||
					abs(pActPC->GetPosY() - pRcvPC->GetPosY()) > GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PROPOSE_DISTANCE ))
				{
					//ÇÁ·¯Æ÷Áî¸¦ ¹ÞÀ» ´ë»óÀÌ ÇÁ·¯Æ÷Áî °¡´É °Å¸®¿¡ ¾ø½À´Ï´Ù.
					SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pActPC->GetName(), iWeddingType, 5208111); 
					return;
				}

				if(pActPC->GetWedding()->GetLPM() < GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PROPOSE_LPM))
				{
					char szError[512] = {0,};
					sprintf(szError, "Proc_WEDDING_CS_REQUEST() -- if(pActPC->GetWedding()->GetLPM() < GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PROPOSE_LPM))\n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
					SC_ERROR(szError);
					return;
				}

				// ely
				if(GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PROPOSE_ELY) > 0 && pActPC->GetMoney() < GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PROPOSE_ELY))
				{
					char szError[512] = {0,};
					sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ELY) > 0 && pActPC->GetMoney() < GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ELY))\n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
					SC_ERROR(szError);


					// »ó´ë¹æÀº ÇöÀç ±× ÀÏÀ» ÇÒ ¼ö ¾ø½À´Ï´Ù.(±âÈ¹ÀÚÇùÀÇ)
					SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pszActCharName, iWeddingType, 4000003);
					return;
				}

				if(pActPC->IsBlock())
				{
					char szError[512] = {0,};
					sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(pActPC->IsBlock())\n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
					SC_ERROR(szError);

					// »ó´ë¹æÀº ÇöÀç ±× ÀÏÀ» ÇÒ ¼ö ¾ø½À´Ï´Ù.
					SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pszActCharName, iWeddingType, 4000003); 
					return;
				}

				// item
				if(GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PROPOSE_ITEM) > 0 && !CheckHaveItemInInventory(pActPC, GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PROPOSE_ITEM), 1))
				{
					char szError[512] = {0,};
					sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(pRcvPC->GetGender() == pActPC->GetGender())\n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
					SC_ERROR(szError);

					// »ó´ë¹æÀº ÇöÀç ±× ÀÏÀ» ÇÒ ¼ö ¾ø½À´Ï´Ù.(±âÈ¹ÀÚÇùÀÇ)
					SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pszActCharName, iWeddingType, 4000003);
					return;
				}

				// ºí·Ï»óÅÂ¸¦ ¼³Á¤ÇÕ´Ï´Ù.
				pActPC->SetBlock();

				int iActDBPCDelItemCnt = 0;
				DBPCItem arrActDBPCDelItem[1]; // ¾ÆÀÌÅÛÀÌ ³ª´©¾îÁ³À»¶§¸¦ ´ëºñÇØ¼­ ÃÖ´ë°ªÀ¸·Î ¼³Á¤ÇÕ´Ï´Ù.
				ZeroMemory(arrActDBPCDelItem, sizeof(DBPCItem));

				TRASH_ITEM arrTrashItem[1];
				ZeroMemory(arrTrashItem, sizeof(TRASH_ITEM));


				//¾ÆÀÌÅÛ¼Òºñ
				if(GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PROPOSE_ITEM) > 0)
				{
					iActDBPCDelItemCnt = 1;

					// »èÁ¦¾ÆÀÌÅÛÀÇ DBÁ¤º¸¸¦ ¼¼ÆÃÇÕ´Ï´Ù. ¾ÆÀÌÅÛ°Ë»ç, ½½·Ô°Ë»ç
					if(!MakeConsumptionItemForWedding(pActPC, GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PROPOSE_ITEM), arrActDBPCDelItem, arrTrashItem))
					{
						char szError[512] = {0,};
						sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(!MakeConsumptionItemForWedding())\n");
						SC_ERROR(szError);
						sprintf(szError, "    CharName = %s[%d], ConsumptionItemID = %d\n", pActPC->GetName(), pActPC->GetCharID(), GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ITEM));
						SC_ERROR(szError);
						
						// »ó´ë¹æÀº ÇöÀç ±× ÀÏÀ» ÇÒ ¼ö ¾ø½À´Ï´Ù.(±âÈ¹ÀÚÇùÀÇ)
						SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pszActCharName, iWeddingType, 4000003);

						return;
					}

					if(0 >= pActPC->TrashItem(arrTrashItem[0].iContainerSlot.ContainerType, arrTrashItem[0].iContainerSlot.SlotIndex, arrTrashItem[0].iCount))
					{
						char szError[512] = {0,};
						sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(0 >= pActPC->TrashItem()) *** Fatal Error ***\n");
						SC_ERROR(szError);
						sprintf(szError, "    CharName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
						SC_ERROR(szError);
				
						// »ó´ë¹æÀº ÇöÀç ±× ÀÏÀ» ÇÒ ¼ö ¾ø½À´Ï´Ù.(±âÈ¹ÀÚÇùÀÇ)
						SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pszActCharName, iWeddingType, 4000003);
					}

				}

				//ºí·ÏÇØÁ¦
				pActPC->UnsetBlock();

				__int64 iActGMoney = 0;

				//¿¤¸®¼Òºñ
				if(GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PROPOSE_ELY) > 0)
				{
					iActGMoney = pActPC->GetMoney() - GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PROPOSE_ELY);
					
					pActPC->SetMoney(iActGMoney);

					// money È¹µæ µ¿±âÈ­
					STATUS_CHANGE_EX tStatPack = {STATUS_EX_ELY,pActPC->GetMoney()};
					SendUpdateStatEx(pActPC,1,&tStatPack);
				}

				pActPC->GetWedding()->SetStatus(WEDDING_STATUS_PROPOSE);
				pRcvPC->GetWedding()->SetStatus(WEDDING_STATUS_PROPOSE);

				//WEDDING_STATUS_PROPOSE·Î status µ¿±âÈ­
				STATUS_CHANGE tStatPack = {STATUS_LOVE_STATE, pActPC->GetWedding()->GetStatus()};
				SendUpdateStat(pActPC,1,&tStatPack);

				STATUS_CHANGE tStatPack1 = {STATUS_LOVE_STATE, pRcvPC->GetWedding()->GetStatus()};
				SendUpdateStat(pRcvPC,1,&tStatPack1);

				SendPacket_WEDDING_SD_RESPONSE(iWeddingType, pActPC->GetWedding()->GetID(), pActPC, pRcvPC->GetCharID(), pRcvPC->GetName(), iActGMoney, iActDBPCDelItemCnt, arrActDBPCDelItem, arrTrashItem);

				SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pszActCharName, iWeddingType, LT_NO_ERROR, 1, iActDBPCDelItemCnt, arrTrashItem);
				SendPacket_WEDDING_SC_RESPONSE(pActPC, pRcvPC->GetName(), iWeddingType, LT_NO_ERROR, 1, iActDBPCDelItemCnt, arrTrashItem);

				UseWeddingSkill(pRcvPC, GetWeddingMotion()->GetProSkillID(WEDDING_PRO_ACCEPT, pActPC->GetGender(), pRcvPC->GetGender()), GetWeddingMotion()->GetProFace(WEDDING_PRO_ACCEPT, pActPC->GetGender(), pRcvPC->GetGender()));
				UseWeddingSkill(pActPC, GetWeddingMotion()->GetProSkillID(WEDDING_PRO_ACCEPT, pActPC->GetGender(), pActPC->GetGender()), GetWeddingMotion()->GetProFace(WEDDING_PRO_ACCEPT, pActPC->GetGender(), pActPC->GetGender()));
			}
		}
		else if(iWeddingType == WEDDING_TYPE_WEDDING)
		{
			if(!iAccept) // °ÅÀý
			{
				//SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pActPC->GetName(), iWeddingType, 0, iAccept);
				SendPacket_WEDDING_SC_RESPONSE(pActPC, pRcvPC->GetName(), iWeddingType, 0, iAccept);
			}
			else if(iAccept) // ¼ö¶ô
			{
				// »óÅÂ °Ë»ç(Rcv)
				if(!pActPC->CheckDoing(DOING_PLAY))
				{
					char szError[512] = {0,};
					sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(!pActPC->CheckDoing(DOING_PLAY))\n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d] WeddingType = %d iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), iWeddingType, pActPC->GetDoing());
					SC_ERROR(szError);

					//»ó´ë°¡ ´Ù¸¥ Çàµ¿ ÁßÀÏ ¶§´Â °áÈ¥À» ÇÒ ¼ö ¾ø½À´Ï´Ù.
					SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pActPC->GetName(), iWeddingType, 5208122); 
					return;
				}

				// Á×¾ú´ÂÁö °Ë»ç
				if(pActPC->IsDead())
				{
					char szError[512] = {0,};
					sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(pActPC->IsDead()\n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d] WeddingType = %d\n", pActPC->GetName(), pActPC->GetCharID(), iWeddingType);
					SC_ERROR(szError);

					//[%s]´ÔÀº ÇÁ·¯Æ÷Áî¸¦ ¹ÞÀ» ¼ö ¾ø´Â »óÅÂ ÀÔ´Ï´Ù. Àá½Ã ÈÄ¿¡ ´Ù½Ã ½Ãµµ ÇÏ¼¼¿ä
					SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pActPC->GetName(), iWeddingType, 5208117); 
					return;
				}

				if(pActPC->GetWedding()->GetStatus() != WEDDING_STATUS_PROPOSE )
				{
					char szError[512] = {0,};
					sprintf(szError, "Proc_WEDDING_CS_RESPONSE() -- if(pRcvPC->GetWedding()->GetStatus() != WEDDING_STATUS_PROPOSE )\n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
					SC_ERROR(szError);
					return;
				}


				if( pActPC->GetStageID() != pRcvPC->GetStageID() || pActPC->GetMapGroupID() != pRcvPC->GetMapGroupID())
				{
					//°áÈ¥ÁøÇà °¡´É °Å¸®¸¦ ¹þ¾î³µ½À´Ï´Ù.
					SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pActPC->GetName(), iWeddingType, 5208145); 
					return;
				}

				if( abs(pActPC->GetPosX() - pRcvPC->GetPosX()) > GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_WEDDING_DISTANCE ) ||
					abs(pActPC->GetPosY() - pRcvPC->GetPosY()) > GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_WEDDING_DISTANCE ))
				{
					//°áÈ¥ÁøÇà °¡´É °Å¸®¸¦ ¹þ¾î³µ½À´Ï´Ù.
					SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pActPC->GetName(), iWeddingType, 5208145); 
					return;
				}

				if(!pActPC->GetEffectHandler().CheckHaveEffect(GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_WEDDING_EFFECTID)))
				{
					//°áÈ¥ º¹Àå(¸ðÀÚ, ÇÑ¹ú ¿Ê, ²É´Ù¹ß, ½Å¹ß)À» °®ÃßÁö ¾Ê¾Ò½À´Ï´Ù.
					SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pActPC->GetName(), iWeddingType, 5208121);
					return;
				}
				if(GetWeddingManager()->GetWedding())
				{
					// ÒÑ¾­ÓÐÈËÔÚ½øÐÐ»éÀñ£¬ÇëÉÔºó½øÐÐ
					SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pActPC->GetName(), iWeddingType, 4000002);
					return;
				}


				
				//°áÈ¥½Ä ÁøÇàµÇ¸é ¼ÂÆÃ
				//pActPC->GetWedding()->SetStatus(WEDDING_STATUS_WEDDING);
				//pRcvPC->GetWedding()->SetStatus(WEDDING_STATUS_WEDDING);

				////WEDDING_STATUS_WEDDING·Î status µ¿±âÈ­
				//STATUS_CHANGE tStatPack = {STATUS_LOVE_STATE, pActPC->GetWedding()->GetStatus()};
				//SendUpdateStat(pActPC,1,&tStatPack);

				//STATUS_CHANGE tStatPack1 = {STATUS_LOVE_STATE, pRcvPC->GetWedding()->GetStatus()};
				//SendUpdateStat(pRcvPC,1,&tStatPack1);

				//SendPacket_WEDDING_SD_RESPONSE(iWeddingType, pActPC->GetWedding()->GetID(), pActPC, pRcvPC->GetCharID(), pRcvPC->GetName());
				
				GetWeddingManager()->SetWedding(true);

				GetWeddingManager()->SetWeddingPC(pRcvPC, pActPC);

				pRcvPC->SetDoing(DOING_WEDDING);
				pActPC->SetDoing(DOING_WEDDING);

				SendPacket_WEDDING_SC_RESPONSE(pRcvPC, pszActCharName, iWeddingType, LT_NO_ERROR, 1, 0);
				SendPacket_WEDDING_SC_RESPONSE(pActPC, pRcvPC->GetName(), iWeddingType, LT_NO_ERROR, 1, 0);

				//°áÈ¥½Ä start
				if(pRcvPC->GetWedding()->GetChat())
				{
					SendPacket_WEDDING_SC_MOTION_STARTEND(pRcvPC, 1);
					SendPacket_WEDDING_SC_MOTION_STARTEND(pActPC, 1);

					//´ÙÀ½´Ü°è·Î ÁøÇà
					GetWeddingManager()->SetWeddingNextStep(GetTickCount());
				}
				else
				{
					SendPacket_WEDDING_SC_MOTION_STARTEND(pRcvPC, 0);
					SendPacket_WEDDING_SC_MOTION_STARTEND(pActPC, 0);
				}
			}
		}
	}
}


void CPCMain::Proc_WEDDING_SD_RESPONSE(UINT8 iWeddingType, UINT64 iWeddingID, CHARID ActCharID, CHARID RcvCharID, char* ActCharName, char* RcvCharName, UINT64 iActEly, int iActDBPCDelItemCnt, DBPCItem* pActDBPCDelItem, TRASH_ITEM* pTrashItem)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_SD_RESPONSE() -- if(!pGameDB)\n");
		SC_ERROR(szError);
		assert(pGameDB);
		return;
	}

	//UINT64 iWeddingID = 0;

	bool bResult;

	if(iWeddingType == WEDDING_TYPE_LOVE)
	{
		bResult = pGameDB->Ex_Wedding_Create(iWeddingID, ActCharID, RcvCharID, ActCharName, RcvCharName, iActEly, (GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_ELY) > 0 ? 1 : 0) /*¿¤¸®¾÷µ¥ÀÌÆ®ÇÃ·¡±×*/, pActDBPCDelItem);
	}
	else if(iWeddingType == WEDDING_TYPE_PROPOSE)
	{
		bResult = pGameDB->Ex_Wedding_StatUpdate(iWeddingID, ActCharID, WEDDING_STATUS_PROPOSE, iActEly, (GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PROPOSE_ELY) > 0 ? 1 : 0) /*¿¤¸®¾÷µ¥ÀÌÆ®ÇÃ·¡±×*/, pActDBPCDelItem);
	}
	else
	{
		bResult = pGameDB->Ex_Wedding_StatUpdate(iWeddingID, ActCharID, WEDDING_STATUS_WEDDING, iActEly, 0, pActDBPCDelItem);
	}

	if(!bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_SD_RESPONSE() -- if(!uiResult)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActCharID = %d, RcvCharID = %d, iActDBPCDelItemCnt = %d WeddingType = %d\n", ActCharID, RcvCharID, pActDBPCDelItem, iWeddingType);
		SC_ERROR(szError);

		return;
	}


	if(iWeddingType == WEDDING_TYPE_LOVE) //±³Á¦Å¸ÀÔÀÏ¶§¸¸
		SendPacket_WEDDING_DS_RESPONSE(iWeddingType, iWeddingID, ActCharID, RcvCharID, ActCharName, RcvCharName, iActDBPCDelItemCnt, pTrashItem);
}

void CPCMain::Proc_WEDDING_DS_RESPONSE(UINT8 iWeddingType, UINT64 iWeddingID, CHARID ActCharID, CHARID RcvCharID, char* ActCharName, char* RcvCharName, int iTrashItemCnt, TRASH_ITEM* pTrashItem)
{
	//±³Á¦¶§¸¸ µé¾î¿Â´Ù
	CPC* pActPC = GetPCMgr()->FindByCharID(ActCharID);
	CLTAutoPtr<CPC> apActPC(pActPC);
	if(!pActPC) // ¿äÃ»ÀÚ »óÅÂ°Ë»ç : ·Î±×¾Æ¿ô
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_DS_RESPONSE() -- if(!pActPC)\n");
		SC_ERROR(szError);
		//return;
	}
	else
	{
		pActPC->UnsetBlock();
		pActPC->GetWedding()->SetID(iWeddingID);

		SendPacket_WEDDING_SC_RESPONSE(pActPC, RcvCharName, iWeddingType, LT_NO_ERROR, 1, iTrashItemCnt, pTrashItem);
	}

	CPC* pRcvPC = GetPCMgr()->FindByCharID(RcvCharID);
	CLTAutoPtr<CPC> apRcvPC(pRcvPC);
	if(!pRcvPC) // ´ë»óÀÚ ´Ù¸¥Ã¤³Î
	{
		//MServer
		SendPacket_WEDDING_GM_RESPONSE_RECV(pActPC, RcvCharName, 0, iWeddingID); // MS¿¡ ¼Û½Å
	}
	else
	{
		pRcvPC->GetWedding()->SetID(iWeddingID);
		AddLovePointMax(pRcvPC, GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_LOVE_LPM));
		SendPacket_WEDDING_SC_RESPONSE(pRcvPC, ActCharName, iWeddingType, LT_NO_ERROR, 1, 0, pTrashItem);
	}
}


void CPCMain::Proc_WEDDING_CS_PARTING(CPC* pPC, int iEly)
{
	if(pPC->GetWedding()->GetStatus() == WEDDING_STATUS_NONE)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_CS_PARTING() -- if(pPC->GetWedding()->GetStatus() == WEDDING_STATUS_NONE)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d\n", pPC->GetCharID());
		SC_ERROR(szError);

		//±× ÀÏÀ» ÇÒ ¼ö ¾ø½À´Ï´Ù.
		SendPacket_WEDDING_SC_PARTING(pPC, 4000002);
		return;
	}

	if(GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PARTING_ELY) > 0 && pPC->GetMoney() < GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PARTING_ELY))
	{
		//ÀÌº°¿¡ ÇÊ¿äÇÑ Ely °¡ ºÎÁ·ÇÕ´Ï´Ù.
		SendPacket_WEDDING_SC_PARTING(pPC, 5208131);
		return;
	}


	if(pPC->CheckHaveWeddingItem(FIGURE_EQUIP, 0) || pPC->CheckHaveWeddingItem(FIGURE_FASHION, 0))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_CS_PARTING() -- if(pPC->CheckHaveWeddingItem(FIGURE_EQUIP, 0) || pPC->CheckHaveWeddingItem(FIGURE_FASHION, 0))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d\n", pPC->GetCharID());
		SC_ERROR(szError);

		//±× ÀÏÀ» ÇÒ ¼ö ¾ø½À´Ï´Ù.
		SendPacket_WEDDING_SC_PARTING(pPC, 4000002);
		return;
	}

	CPC* pPartPC = GetPCMgr()->FindByCharID(pPC->GetWedding()->GetPartCharID());
	CLTAutoPtr<CPC> apPartPC(pPartPC);

	if(!pPartPC)
	{
		//ÀÏ´Ü »èÁ¦ÈÄ »ó´ë¹æ¿¡°Ô Åëº¸
		//·Î±×¾Æ¿ô½Ã¿¡µµ »ó°ü¾øÀ½
		__int64 iActGMoney = 0;

		//¿¤¸®¼Òºñ
		if(GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PARTING_ELY) > 0)
		{
			iActGMoney = pPC->GetMoney() - GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PARTING_ELY);
			
			pPC->SetMoney(iActGMoney);

			// money È¹µæ µ¿±âÈ­
			STATUS_CHANGE_EX tStatPack = {STATUS_EX_ELY,pPC->GetMoney()};
			SendUpdateStatEx(pPC,1,&tStatPack);
		}

		UINT8 oldStatus = pPC->GetWedding()->GetStatus();

		SendPacket_WEDDING_SD_PARTING(pPC->GetWedding()->GetID(), pPC, pPC->GetWedding()->GetPartCharID(), iActGMoney, oldStatus);

		//SendPacket_WEDDING_SC_PARTING(pPC, 0);

		//°°ÀºÃ¤³Î¿¡ ¾ø°Å³ª ·Î±×¾Æ¿ô
		//SendPacket_WEDDING_GM_PARTING(pPC->GetWedding()->GetID(), pPC, pPC->GetWedding()->GetPartCharID());

		//pPC->GetWedding()->InitInfo(WEDDING_TYPE_NONE);

		//SendPacket_WEDDING_SC_INFO(pPC);
	}
	else
	{
		if(pPartPC->GetWedding()->GetStatus() == WEDDING_STATUS_NONE)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_CS_PARTING() -- if(pPartPC->GetWedding()->GetStatus() == WEDDING_STATUS_NONE)\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharID = %d\n", pPC->GetCharID());
			SC_ERROR(szError);
			return;
		}

		__int64 iActGMoney = 0;

		//¿¤¸®¼Òºñ
		if(GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PARTING_ELY) > 0)
		{
			iActGMoney = pPC->GetMoney() - GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PARTING_ELY);
			
			pPC->SetMoney(iActGMoney);

			// money È¹µæ µ¿±âÈ­
			STATUS_CHANGE_EX tStatPack = {STATUS_EX_ELY,pPC->GetMoney()};
			SendUpdateStatEx(pPC,1,&tStatPack);
		}

		//»ó´ë¹æÀÌ ¿þµù¾ÆÀÌÅÛÀ» °¡Áö°í ÀÖ´Ù¸é
		//¿þµù¾ÆÀÌÅÛÀÇ È¿°ú¸¦ ¹þ°ÜÁØ´Ù
		pPartPC->OffWeddingItemStatus(FIGURE_EQUIP);
		pPartPC->OffWeddingItemStatus(FIGURE_FASHION);

		UINT8 oldStatus = pPC->GetWedding()->GetStatus();

		SendPacket_WEDDING_SD_PARTING(pPC->GetWedding()->GetID(), pPC, pPartPC->GetCharID(), iActGMoney, oldStatus);

		//SendPacket_WEDDING_SC_PARTING(pPC, 0);
		//SendPacket_WEDDING_SC_PARTING(pPartPC, 0);

		//pPC->GetWedding()->InitInfo(WEDDING_TYPE_NONE);
		//pPartPC->GetWedding()->InitInfo(WEDDING_TYPE_NONE);

		//SendPacket_WEDDING_SC_INFO(pPC);
		//SendPacket_WEDDING_SC_INFO(pPartPC);

	}
}

void CPCMain::Proc_WEDDING_CS_CHAT(CPC* pPC)
{
	if(pPC->GetWedding()->GetChat())
		return;

	CPC* pPartPC = GetPCMgr()->FindByCharID(pPC->GetWedding()->GetPartCharID());
	CLTAutoPtr<CPC> apPartPC(pPartPC);

	//°áÈ¥ÁøÇàÀÌ µÇ°í ÀÖÁö ¾ÊÀº°æ¿ì
	if(!GetWeddingManager()->GetWedding())
	{
		Proc_WEDDING_SC_WEDDING_CANCEL(pPC);
		SendPacket_WEDDING_SC_WEDDING_CANCEL(pPC);

		if(pPartPC)
		{
			Proc_WEDDING_SC_WEDDING_CANCEL(pPartPC);
			SendPacket_WEDDING_SC_WEDDING_CANCEL(pPartPC);
		}

		return;
	}

	if(pPartPC)
	{
		pPC->GetWedding()->SetChat(true);

		if(pPartPC->GetWedding()->GetChat())
		{
			//´ÙÀ½´Ü°è·Î ÁøÇà
			GetWeddingManager()->SetWeddingNextStep(GetTickCount());
		}
		else
		{
			//µðºñ¿¡ ¿ÜÄ¡±â»óÅÂ·ÎÀúÀå
			SendPacket_WEDDING_SD_CHAT(pPC->GetWedding()->GetID());
		}
	}
}

void CPCMain::Proc_WEDDING_CS_UPDATEMEMBER(CPC* pPC)
{
	CPC* pPartPC = GetPCMgr()->FindByCharID(pPC->GetWedding()->GetPartCharID());
	CLTAutoPtr<CPC> apPartPC(pPartPC);

	if(pPartPC)
	{//°°ÀºÃ¤³Î
		SendPacket_WEDDING_SC_UPDATEMEMBER(pPC, pPartPC->GetGUID(), g_ServerID, pPartPC->GetStageID(), pPartPC->GetMapGroupID());
	}
	else
	{//´Ù¸¥Ã¤³Î
		SendPacket_WEDDING_GM_UPDATEMEMBER(pPC, pPC->GetWedding()->GetPartCharID());
	}
}

void CPCMain::Proc_WEDDING_CS_SUMMON_RESPONSE(CPC* pRcvPC, UINT8 byAccept)
{
	if(byAccept)//¼ö¶ô
	{
		// Ã¤³ÎÀÎÁö °Ë»ç
		if(PEERTYPE_SERVER_GS != g_iServerType)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_CS_SUMMON_RESPONSE() -- if(PEERTYPE_SERVER_GS != g_iServerType)\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], g_iServerType = %d \n", pRcvPC->GetName(), pRcvPC->GetCharID(), g_iServerType);
			SC_ERROR(szError);

			// GLOBAL_STRING_ID DEFAULT_ERROR_ID : ÇØÅ·¿¡ ÀÇÇÑ ¿À·ù
			SendPacket_WEDDING_SC_SUMMON_RESPONSE(pRcvPC, DEFAULT_ERROR_ID); // ´ë»óÀÚ¿¡°Ô ¼Û½Å
			return;
		}

		CPC* pActPC = GetPCMgr()->FindByCharID(pRcvPC->GetWedding()->GetPartCharID());
		CLTAutoPtr<CPC> apActPC(pActPC);

		if(!pActPC)
		{
			// GLOBAL_STRING_ID 4000001 : »ó´ë¹æÀ» Ã£À» ¼ö ¾ø½À´Ï´Ù.
			SendPacket_WEDDING_SC_SUMMON_RESPONSE(pRcvPC, 4000001);
		}

		// »óÅÂ °Ë»ç(Rcv)
		if(!pRcvPC->CheckDoing(DOING_PLAY))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_CS_SUMMON_RESPONSE() -- if(!pRcvPC->CheckDoing(DOING_PLAY)) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetDoing());
			SC_ERROR(szError);

			// GLOBAL_STRING_ID DEFAULT_ERROR_ID : ÇØÅ·¿¡ ÀÇÇÑ ¿À·ù
			SendPacket_WEDDING_SC_SUMMON_RESPONSE(pRcvPC, DEFAULT_ERROR_ID); // ´ë»óÀÚ¿¡°Ô ¼Û½Å
			return;
		}

		if(pRcvPC->IsDead())
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_CS_SUMMON_RESPONSE() -- if(pRcvPC->IsDead()) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d]\n", pRcvPC->GetName(), pRcvPC->GetCharID());
			SC_ERROR(szError);

			// GLOBAL_STRING_ID DEFAULT_ERROR_ID : ÇØÅ·¿¡ ÀÇÇÑ ¿À·ù
			SendPacket_WEDDING_SC_SUMMON_RESPONSE(pRcvPC, DEFAULT_ERROR_ID); // ´ë»óÀÚ¿¡°Ô ¼Û½Å
			return;
		}

		//¼ÒÈ¯ÀÌÆåÆ®°¡ °É·ÁÀÖÁö ¾ÊÀ»°æ¿ì
		if(pRcvPC->GetWedding()->GetEffectID() == 0)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_CS_SUMMON_RESPONSE() -- if(pRcvPC->GetWedding()->GetEffectID() == 0) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d]\n", pRcvPC->GetName(), pRcvPC->GetCharID());
			SC_ERROR(szError);

			// GLOBAL_STRING_ID DEFAULT_ERROR_ID : ÇØÅ·¿¡ ÀÇÇÑ ¿À·ù
			SendPacket_WEDDING_SC_SUMMON_RESPONSE(pRcvPC, DEFAULT_ERROR_ID); // ´ë»óÀÚ¿¡°Ô ¼Û½Å
			return;
		}

		// ¸Ê±×·ìÅ¸ÀÔ°Ë»ç(Act)
		if(!CheckMapGroupType(pActPC->GetStageID(), pActPC->GetMapGroupID(), GROUP_TYPE_SUMMON, pActPC->GetIndunID()))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_CS_SUMMON_RESPONSE() -- if(!CheckMapGroupType(GROUP_TYPE_SUMMON)) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
			SC_ERROR(szError);

			// GLOBAL_STRING_ID 10020004 : ÀÌµ¿ÇÒ¼ö¾ø´Â ¸ÊÀÔ´Ï´Ù.
			SendPacket_WEDDING_SC_SUMMON_RESPONSE(pRcvPC, 10020004); // ¿äÃ»ÀÚ¿¡°Ô ¼Û½Å
			return;
		}

		//LP°¡ ºÎÁ·ÇßÀ»°æ¿ì 
		CEffectInfo * pInfo = GetEffectManager()->GetInfo(pRcvPC->GetWedding()->GetEffectID());
		if(pActPC->GetWedding()->GetLP() < pInfo->m_iEffectParam[0])
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_CS_SUMMON_RESPONSE() -- if(pActPC->GetWedding()->GetLP() < pInfo->m_iEffectParam[0])\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iLP = %d:%d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetWedding()->GetLP(), pInfo->m_iEffectParam[0]);
			SC_ERROR(szError);

			SendPacket_WEDDING_SC_SUMMON_RESPONSE(pRcvPC, DEFAULT_ERROR_ID); // ´ë»óÀÚ¿¡°Ô ¼Û½Å
			return;
		}

		// ¼ÒÈ¯Ã³¸®
		DEST_SPOT stDest = 
		{
			0,
			pActPC->GetStageID(),
			pActPC->GetMapGroupID(),
			0,
			pActPC->GetPosX(),
			pActPC->GetPosY(),
		};

		pRcvPC->SetAction(ACTION_STOP);

		AddLovePoint(pActPC, -pInfo->m_iEffectParam[0]);
		pRcvPC->GetWedding()->SetEffectID(0); // ¼ÒÈ¯ÀÌÆÑÆ®¾ÆÀÌµð¸¦ ÃÊ±âÈ­
		
		if(!OnPortalEvent(pRcvPC, &stDest))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WEDDING_CS_SUMMON_RESPONSE() -- if(!OnPortalEvent()) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], StageID = %u, MapGroupID = %u, PosX = %f, PosY = %f \n", pRcvPC->GetName(), pRcvPC->GetCharID(), stDest.stageID, stDest.mapGroupID, stDest.posX, stDest.posY);
			SC_ERROR(szError);

			// GLOBAL_STRING_ID DEFAULT_ERROR_ID : ÇØÅ·¿¡ ÀÇÇÑ ¿À·ù
			SendPacket_WEDDING_SC_SUMMON_RESPONSE(pRcvPC, DEFAULT_ERROR_ID); // ´ë»óÀÚ¿¡°Ô ¼Û½Å
			return;
		}	


		SendPacket_WEDDING_SC_SUMMON_RESPONSE_RECV(pActPC, 0, byAccept); // ¿äÃ»ÀÚ¿¡°Ô ¼Û½Å
	}
	else//°ÅÀý
	{
		pRcvPC->GetWedding()->SetEffectID(0); // ¼ÒÈ¯ÀÌÆÑÆ®¾ÆÀÌµð¸¦ ÃÊ±âÈ­

		CPC* pActPC = GetPCMgr()->FindByCharID(pRcvPC->GetWedding()->GetPartCharID());
		CLTAutoPtr<CPC> apActPC(pActPC);

		if(pActPC)
			SendPacket_WEDDING_SC_SUMMON_RESPONSE_RECV(apActPC, 0, byAccept);
	}
}


void CPCMain::Proc_WEDDING_SD_LEVELUP(UINT64 iWeddingID, UINT8 iLv)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		SC_ERROR("Proc_WEDDING_SD_LEVELUP() -- if(!pGameDB)\n");
		assert(pGameDB);
		return;
	}

	if(!pGameDB->Ex_Wedding_LevelUpDown(iWeddingID, iLv))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_SD_LEVELUP() -- if(!pGameDB->Ex_Wedding_LevelUpDown())\n");
		SC_ERROR(szError);
	}
}

void CPCMain::Proc_WEDDING_SD_UPDATE_LP(UINT64 iWeddingID, CHARID CharID, int iLP)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		SC_ERROR("Proc_WEDDING_SD_LP() -- if(!pGameDB)\n");
		assert(pGameDB);
		return;
	}

	if(!pGameDB->Ex_Wedding_UpdateLP(iWeddingID, CharID, iLP))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_SD_LP() -- if(!pGameDB->Ex_Wedding_LP())\n");
		SC_ERROR(szError);
	}
}

void CPCMain::Proc_WEDDING_SD_PARTING(UINT64 iWeddingID, CHARID ActCharID, CHARID PartCharID, UINT64 iEly, UINT8 oldStatus)
{
	TIMESTAMP_STRUCT partingTime = {0,};

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		SC_ERROR("Proc_WEDDING_SD_PARTING() -- if(!pGameDB)\n");
		assert(pGameDB);
		return;
	}

	if(!pGameDB->Ex_Wedding_Parting(iWeddingID, partingTime, ActCharID, PartCharID, iEly, (GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PARTING_ELY) > 0 ? 1 : 0), oldStatus))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_SD_PARTING() -- if(!pGameDB->Ex_Wedding_Parting())\n");
		SC_ERROR(szError);
	}

	SendPacket_WEDDING_DS_PARTING(iWeddingID, partingTime, ActCharID, PartCharID);
}

void CPCMain::Proc_WEDDING_SD_UPDATE_LPM(UINT64 iWeddingID, int iLPM, UINT8 iLPMUpdateTime)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		SC_ERROR("Proc_WEDDING_SD_UPDATE_LPM() -- if(!pGameDB)\n");
		assert(pGameDB);
		return;
	}

	if(!pGameDB->Ex_Wedding_UpdateLPM(iWeddingID, iLPM, iLPMUpdateTime))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_SD_UPDATE_LPM() -- if(!pGameDB->Ex_Wedding_UpdateLPM())\n");
		SC_ERROR(szError);
	}
}

void CPCMain::Proc_WEDDING_SC_WEDDING_CANCEL(CPC* pPC)
{
	pPC->SetDoing(DOING_PLAY);
}

void CPCMain::Proc_WEDDING_DS_PARTING(UINT64 iWeddingID, TIMESTAMP_STRUCT partingTime, CHARID ActCharID, CHARID PartCharID)
{
	CPC* pActPC = GetPCMgr()->FindByCharID(ActCharID);
	CLTAutoPtr<CPC> apActPC(pActPC);

	CPC* pPartPC = GetPCMgr()->FindByCharID(PartCharID);
	CLTAutoPtr<CPC> apPartPC(pPartPC);

	if(pPartPC)
	{
		pPartPC->GetWedding()->SetPartingTime(partingTime);

		SendPacket_WEDDING_SC_PARTING(pPartPC, 0);
		pPartPC->GetWedding()->InitInfo(WEDDING_TYPE_NONE);
		SendPacket_WEDDING_SC_INFO(pPartPC);
	}
	else
	{
		//°°ÀºÃ¤³Î¿¡ ¾ø°Å³ª ·Î±×¾Æ¿ô
		SendPacket_WEDDING_GM_PARTING(pActPC->GetWedding()->GetID(), pActPC, PartCharID, partingTime);
	}


	if(pActPC)
	{
		pActPC->GetWedding()->SetPartingTime(partingTime);

		SendPacket_WEDDING_SC_PARTING(pActPC, 0);
		pActPC->GetWedding()->InitInfo(WEDDING_TYPE_NONE);
		SendPacket_WEDDING_SC_INFO(pActPC);
	}

}

void CPCMain::Proc_WEDDING_SD_CHAT(UINT64 iWeddingID)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		SC_ERROR("Proc_WEDDING_SD_CHAT() -- if(!pGameDB)\n");
		assert(pGameDB);
		return;
	}

	if(!pGameDB->Ex_Wedding_UpdateChat(iWeddingID))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WEDDING_SD_CHAT() -- if(!pGameDB->Ex_Wedding_UpdateChat())\n");
		SC_ERROR(szError);
	}
}