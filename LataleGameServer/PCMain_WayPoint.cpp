#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"

#include "pcmain.h"

#include "../LataleGameLogic/WayPointInfoList.h"
#include "../LataleGameLogic/Localize.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// 웨이포인트 리스트
// WAYPOINT_SC_LIST,
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// int				arrWayPoint[];	// 웨이포인트데이터
void CPCMain::SendPacket_WAYPOINT_SC_LIST(CPC* pPC)
{
	int arrWayPoint[WAYPOINT_SIZE_DATA] = {0,};
	pPC->GetWayPoint(arrWayPoint);

	CPacketComposer packet(WAYPOINT_SC_LIST);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(arrWayPoint, sizeof(int)*WAYPOINT_SIZE_DATA);
	SENDPACKET2(pPC, packet);
}

// 새 웨이포인트 발견
// WAYPOINT_SC_FIND,
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;		// 에러아이디
// int				iWayPointID;	// 웨이포인트아이디
void CPCMain::SendPacket_WAYPOINT_SC_FIND(CPC* pPC, GLOBAL_STRING_ID ErrorID, int iWayPointID)
{
	CPacketComposer packet(WAYPOINT_SC_FIND);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	if(0 == ErrorID) // 성공일때
	{
		packet.PushBack(iWayPointID);
	}
	SENDPACKET2(pPC, packet);
}

// 새 웨이포인트 발견(To DB)
// WAYPOINT_SD_FIND,
// CHARID			CharID;			// PC의 DB키
// int				arrWayPoint[];	// 웨이포인트데이터
void CPCMain::SendPacket_WAYPOINT_SD_FIND(CPC* pPC, int* pWayPoint)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(WAYPOINT_SD_FIND);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(pWayPoint, sizeof(int)*WAYPOINT_SIZE_DATA);
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// 선택한 웨이포인트로 이동
// WAYPOINT_SC_MOVE,
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;		// 에러아이디
// int				iWayPointID;	// 웨이포인트아이디
void CPCMain::SendPacket_WAYPOINT_SC_MOVE(CPC* pPC, GLOBAL_STRING_ID ErrorID, int iWayPointID)
{
	CPacketComposer packet(WAYPOINT_SC_MOVE);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	if(0 == ErrorID) // 성공일때
	{
		packet.PushBack(iWayPointID);
	}
	SENDPACKET2(pPC, packet);
}

// 선택한 웨이포인트로 이동(To DB)
// WAYPOINT_SD_MOVE,
// USERID			UserID;				// User의 DB키
// CHARID			CharID;				// PC의 DB키
// int				iDBPCDelItemCnt;	// 삭제용 DB아이템 정보 개수
// DBPCItem			stDBPCDelItem;		// 삭제용 DB아이템 정보
// DBPCItem			stDBPCDelItem;		// 삭제용 DB아이템 정보
// DBPCItem			stDBPCDelItem;		// 삭제용 DB아이템 정보
// ...									// 삭제용 DB아이템 정보 개수만큼
void CPCMain::SendPacket_WAYPOINT_SD_MOVE(CPC* pPC, int iDBPCDelItemCnt, DBPCItem* pDBPCDelItem)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(WAYPOINT_SD_MOVE);
	pMsg->PushBack(pPC->GetUserID());
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(iDBPCDelItemCnt);
	for(int i=0; i<iDBPCDelItemCnt; i++)
	{
		pMsg->PushBack(&pDBPCDelItem[i], sizeof(DBPCItem));
	}
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.08.28 dhpark
// Note		: 새 웨이포인트 발견
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_WAYPOINT_CS_FIND(CPC* pPC, int iWayPointID)
{
	// 국가별 설정에 의한 기능 제한
	if(GetLocalizationManager()->GetFlag(LOCAL_DEFINE_WAYPOINT))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_CS_FIND() -- if(GetLocalizationManager()->GetFlag(LOCAL_DEFINE_WAYPOINT)) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] \n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 상태 검사
	if(!pPC->CheckDoing(DOING_CUTIN))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_CS_FIND() -- if(!pPC->CheckDoing(DOING_CUTIN))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);
		
		SendPacket_WAYPOINT_SC_FIND(pPC, DEFAULT_ERROR_ID, 0); // Send To Client
		return;
	}

	// 블록중인지 검사
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_CS_FIND() -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);
		
		SendPacket_WAYPOINT_SC_FIND(pPC, DEFAULT_ERROR_ID, 0); // Send To Client
		return;
	}

	// 죽었는지 검사
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_CS_FIND() -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		
		SendPacket_WAYPOINT_SC_FIND(pPC, DEFAULT_ERROR_ID, 0); // Send To Client
		return;
	}

	// 아이디의 범위검사
	if(0 >= iWayPointID || WAYPOINT_SIZE_BIT < iWayPointID)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_CS_FIND() -- if(0 >= iWayPointID || WAYPOINT_SIZE_BIT < iWayPointID) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iWayPointID = %d \n", pPC->GetName(), pPC->GetCharID(), iWayPointID);
		SC_ERROR(szError);
		
		SendPacket_WAYPOINT_SC_FIND(pPC, DEFAULT_ERROR_ID, 0); // Send To Client
		return;
	}

	// 웨이포인트정보 검사
	WAYPOINTINFO* pWayPointInfo = GetWayPointInfoList()->Find(iWayPointID);
	if(!pWayPointInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_CS_FIND() -- if(!pWayPointInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iWayPointID = %d \n", pPC->GetName(), pPC->GetCharID(), iWayPointID);
		SC_ERROR(szError);
		
		SendPacket_WAYPOINT_SC_FIND(pPC, DEFAULT_ERROR_ID, 0); // Send To Client
		return;
	}

	// 이벤트 검사
	CEvent* pEvent = GetEventManager()->GetMapEventInfoByEventID(iWayPointID, pPC->GetIndunID());
	if(!pEvent)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_CS_FIND() -- if(!pEvent) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iWayPointID = %d \n", pPC->GetName(), pPC->GetCharID(), iWayPointID);
		SC_ERROR(szError);
		
		SendPacket_WAYPOINT_SC_FIND(pPC, DEFAULT_ERROR_ID, 0); // Send To Client
		return;
	}

	// 웨이포인트와 PC의 거리검사
	if(!CheckPosition(pPC->GetStageID(), pPC->GetMapGroupID(), pPC->GetPosX(), pPC->GetPosY(), pEvent->GetStageID(), pEvent->GetMapGroupID(), pEvent->GetPosX(), pEvent->GetPosY(), DISTANCE_DEFAULT_X, DISTANCE_DEFAULT_Y))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_CS_FIND() -- if(!CheckPosition()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iWayPointID = %d \n", pPC->GetName(), pPC->GetCharID(), iWayPointID);
		SC_ERROR(szError);
		
		SendPacket_WAYPOINT_SC_FIND(pPC, DEFAULT_ERROR_ID, 0); // Send To Client
		return;
	}

	// 이미 찾은 웨이포인트인지 검사. 이미 발견한 웨이포인트면 실패
	if(pPC->CheckWayPoint(iWayPointID))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_CS_FIND() -- if(pPC->CheckWayPoint())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iWayPointID = %d \n", pPC->GetName(), pPC->GetCharID(), iWayPointID);
		SC_ERROR(szError);
		
		SendPacket_WAYPOINT_SC_FIND(pPC, DEFAULT_ERROR_ID, 0); // Send To Client
		return;
	}

	// 찾은 웨이포인트로 설정
	pPC->SetWayPoint(iWayPointID);

	// 이펙트실행.
	if(!Effect(pPC, pPC, pWayPointInfo->iTotalCnt_Find_EffectID, pWayPointInfo->arrFind_EffectID, 0,1))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_CS_FIND() -- if(!Effect())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iWayPointID = %d \n", pPC->GetName(), pPC->GetCharID(), iWayPointID);
		SC_ERROR(szError);
		// 이펙트가 실패해도 로그만 남깁니다.
	}

	int arrWayPoint[WAYPOINT_SIZE_DATA] = {0,};
	pPC->GetWayPoint(arrWayPoint);

	SendPacket_WAYPOINT_SD_FIND(pPC, arrWayPoint); // Send To DB
	SendPacket_WAYPOINT_SC_FIND(pPC, 0, iWayPointID); // Send To Client
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.08.28 dhpark
// Note		: 새 웨이포인트 발견(DB)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_WAYPOINT_SD_FIND(CHARID CharID, int* pWayPoint)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_SD_FIND() -- if(!pGameDB)\n");
		SC_ERROR(szError);
		assert(pGameDB);
		return;
	}

	UINT8 uiResult = pGameDB->Ex_WayPoint_Find(CharID, pWayPoint);
	if(!uiResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_SD_FIND() -- if(!uiResult)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d\n", CharID);
		SC_ERROR(szError);
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.08.28 dhpark
// Note		: 선택한 웨이포인트로 이동
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_WAYPOINT_CS_MOVE(CPC* pPC, int iWayPointID, UINT8 byRank)
{
	// 국가별 설정에 의한 기능 제한
	if(GetLocalizationManager()->GetFlag(LOCAL_DEFINE_WAYPOINT))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_CS_MOVE() -- if(GetLocalizationManager()->GetFlag(LOCAL_DEFINE_WAYPOINT)) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] \n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 상태 검사
	if(!pPC->CheckDoing(DOING_PLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_CS_MOVE() -- if(!pPC->CheckDoing(DOING_PLAY))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);
		
		SendPacket_WAYPOINT_SC_MOVE(pPC, DEFAULT_ERROR_ID, 0);
		return;
	}

	// 블록중인지 검사
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_CS_MOVE() -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);
		
		SendPacket_WAYPOINT_SC_MOVE(pPC, DEFAULT_ERROR_ID, 0);
		return;
	}

	// 죽었는지 검사
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_CS_MOVE() -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		
		SendPacket_WAYPOINT_SC_MOVE(pPC, DEFAULT_ERROR_ID, 0);
		return;
	}

	// 아이디의 범위검사
	if(0 >= iWayPointID || WAYPOINT_SIZE_BIT < iWayPointID)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_CS_MOVE() -- if(0 >= iWayPointID || WAYPOINT_SIZE_BIT < iWayPointID) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iWayPointID = %d \n", pPC->GetName(), pPC->GetCharID(), iWayPointID);
		SC_ERROR(szError);
		
		SendPacket_WAYPOINT_SC_MOVE(pPC, DEFAULT_ERROR_ID, 0); // Send To Client
		return;
	}

	// 웨이포인트정보 검사
	WAYPOINTINFO* pWayPointInfo = GetWayPointInfoList()->Find(iWayPointID);
	if(!pWayPointInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_CS_MOVE() -- if(!pWayPointInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iWayPointID = %d \n", pPC->GetName(), pPC->GetCharID(), iWayPointID);
		SC_ERROR(szError);
		
		SendPacket_WAYPOINT_SC_MOVE(pPC, DEFAULT_ERROR_ID, 0); // Send To Client
		return;
	}

	// 이벤트 검사
	// 2007.07.12 dhpark 웨이포인트는 채널에만 존재하므로 인던아이디는 0으로 해야함.
	CEvent* pEvent = GetEventManager()->GetMapEventInfoByEventID(iWayPointID, 0);
	if(!pEvent)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_CS_MOVE() -- if(!pEvent) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iWayPointID = %d \n", pPC->GetName(), pPC->GetCharID(), iWayPointID);
		SC_ERROR(szError);
		
		SendPacket_WAYPOINT_SC_MOVE(pPC, DEFAULT_ERROR_ID, 0); // Send To Client
		return;
	}

	// 이미 찾은 웨이포인트인지 검사. 아직 발견하지 못한 웨이포인트면 실패
	if(!pPC->CheckWayPoint(iWayPointID))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_CS_MOVE() -- if(!pPC->CheckWayPoint())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iWayPointID = %d \n", pPC->GetName(), pPC->GetCharID(), iWayPointID);
		SC_ERROR(szError);
		
		SendPacket_WAYPOINT_SC_MOVE(pPC, DEFAULT_ERROR_ID, 0); // Send To Client
		return;
	}

	// byRank 검사
	if((WAYPOINT_MAX_RANK <= byRank))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_CS_MOVE() -- if((WAYPOINT_MAX_RANK <= byRank)) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iWayPointID = %d, byRank = %d \n", pPC->GetName(), pPC->GetCharID(), iWayPointID, byRank);
		SC_ERROR(szError);
		
		SendPacket_WAYPOINT_SC_MOVE(pPC, DEFAULT_ERROR_ID, 0);
		return;
	}

	// Rank 검사
	// 2006.11.09 dhpark LDT에서 로딩할때 REQUIRE_CMD 형태로 로딩하여 직접 사용하게 수정합니다.
	if(pPC->CheckRequire(pWayPointInfo->arrRank[byRank].arrRequire, pWayPointInfo->arrRank[byRank].iTotalCnt_Require) < LT_COMMAND_NO_ERR)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_CS_MOVE() -- if(pPC->CheckRequire(pWayPointInfo->arrRank[byRank].arrRequire, pWayPointInfo->arrRank[byRank].iTotalCnt_Require) < LT_COMMAND_NO_ERR) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iWayPointID = %d, byRank = %d \n", pPC->GetName(), pPC->GetCharID(), iWayPointID, byRank);
		SC_ERROR(szError);
		
		SendPacket_WAYPOINT_SC_MOVE(pPC, DEFAULT_ERROR_ID, 0);
		return;
	}

	// 삭제아이템의 DB정보를 세팅합니다. 아이템검사, 슬롯검사
	int iDBPCDelItemCnt = 0;
	DBPCItem arrDBPCDelItem[WAYPOINT_MAX_CONSUMPTION_ITEM*WAYPOINT_MAX_DIVIDE_ITEM]; // 아이템이 나누어졌을때를 대비해서 최대값으로 설정합니다.
	ZeroMemory(arrDBPCDelItem, sizeof(DBPCItem)*WAYPOINT_MAX_CONSUMPTION_ITEM*WAYPOINT_MAX_DIVIDE_ITEM);
	if(!MakeConsumptionItemForWayPoint(pPC, pWayPointInfo, byRank, &iDBPCDelItemCnt, arrDBPCDelItem))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_CS_MOVE() -- if(!MakeConsumptionItemForWayPoint())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iWayPointID = %d, byRank = %d \n", pPC->GetName(), pPC->GetCharID(), iWayPointID, byRank);
		SC_ERROR(szError);
		
		SendPacket_WAYPOINT_SC_MOVE(pPC, DEFAULT_ERROR_ID, 0);
		return;
	}

	// 포탈. 아이템사용시 포탈과 룰을 맞추기위해서 이곳에 위치시킵니다. 포탈 --> 아이템삭제패킷 --> 완료패킷 순서
	if(!PortalSavePoint(pPC, pEvent->m_iTypeID))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_CS_MOVE() -- if(!PortalSavePoint())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iWayPointID = %d, byRank = %d, pEvent->m_iTypeID = %d \n", pPC->GetName(), pPC->GetCharID(), iWayPointID, byRank, pEvent->m_iTypeID);
		SC_ERROR(szError);
		
		SendPacket_WAYPOINT_SC_MOVE(pPC, DEFAULT_ERROR_ID, 0);
		return;
	}

	// DB에 삭제요청을 합니다.
	SendPacket_WAYPOINT_SD_MOVE(pPC, iDBPCDelItemCnt, arrDBPCDelItem);

	if(0 < iDBPCDelItemCnt)
	{
		// 삭제될 아이템을 TRASH_ITEM형으로 변환하여 저장(패킷송신을 위해서)
		TRASH_ITEM arrTrashItem[WAYPOINT_MAX_CONSUMPTION_ITEM*WAYPOINT_MAX_DIVIDE_ITEM];
		ZeroMemory(arrTrashItem, sizeof(TRASH_ITEM)*WAYPOINT_MAX_CONSUMPTION_ITEM*WAYPOINT_MAX_DIVIDE_ITEM);
		if(!MakeTrashItemForWayPoint(pPC, iDBPCDelItemCnt, arrDBPCDelItem, arrTrashItem))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_WAYPOINT_DS_MOVE() -- if(!MakeTrashItemForWayPoint()) *** Fatal Error ***\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iWayPointID = %d, byRank = %d \n", pPC->GetName(), pPC->GetCharID(), iWayPointID, byRank);
			SC_ERROR(szError);
		
			SendPacket_WAYPOINT_SC_MOVE(pPC, DEFAULT_ERROR_ID, 0);
			return;
		}
		// 삭제 아이템 처리. 삭제는 TRASH_ITEM형을 사용합니다.
		for(int i=0; i<iDBPCDelItemCnt; i++)
		{
			if(0 >= pPC->TrashItem(arrTrashItem[i].iContainerSlot.ContainerType, arrTrashItem[i].iContainerSlot.SlotIndex, arrTrashItem[i].iCount))
			{
				char szError[512] = {0,};
				sprintf(szError, "Proc_WAYPOINT_DS_MOVE() -- if(0 >= pPC->TrashItem()) *** Fatal Error ***\n");
				SC_ERROR(szError);
				sprintf(szError, "    CharName = %s[%d], iWayPointID = %d\n", pPC->GetName(), pPC->GetCharID(), iWayPointID);
				SC_ERROR(szError);
		
				SendPacket_WAYPOINT_SC_MOVE(pPC, DEFAULT_ERROR_ID, 0);
				return;
			}
			// 2007.04.30 dhpark 캐쉬아이템 파괴 가능하도록 설정
			CItemInfo* pDelItemInfo = GetItemInfoManager()->GetInfo(arrDBPCDelItem[i].ItemData.iItemID);
			if(pDelItemInfo->m_bCash) 
				Logging_CashItem(pPC, &arrDBPCDelItem[i].ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE, arrTrashItem[i].iCount, 0,0, NULL);	
			else if(pDelItemInfo->m_bLog) // 일반아이템인 경우는 로그를 기록 해야 하는 경우만 true 로 넘어옴
				Logging_Item(pPC, &arrDBPCDelItem[i].ItemData, COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM, arrTrashItem[i].iCount, NULL);
		}
		// 삭제 아이템 리스트를 송신. ITEM_SC_TRASH 사용
		SendPacket_TRASH(pPC, (UINT8)iDBPCDelItemCnt, arrTrashItem);
	}

	SendPacket_WAYPOINT_SC_MOVE(pPC, 0, iWayPointID);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.08.28 dhpark
// Note		: 선택한 웨이포인트로 이동(To DB)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_WAYPOINT_SD_MOVE(USERID UserID, CHARID CharID, int iDBPCDelItemCnt, DBPCItem* pDBPCDelItem)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_SD_MOVE() -- if(!pGameDB)\n");
		SC_ERROR(szError);
		assert(pGameDB);
		return;
	}

	UINT8 uiResult = pGameDB->Ex_WayPoint_Move(UserID, CharID, pDBPCDelItem);
	if(!uiResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_WAYPOINT_SD_MOVE() -- if(!uiResult)\n");
		SC_ERROR(szError);
		sprintf(szError, "    UserID = %d, CharID = %d, iDBPCDelItemCnt = %d \n", UserID, CharID, iDBPCDelItemCnt);
		SC_ERROR(szError);
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.09.04 dhpark
// Note		: A와 B의 위치를 검사합니다.
//			: 경계선에 있으면 false
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckPosition(UINT uiSrcStageID, UINT uiSrcMapGroupID, float fSrcPosX, float fSrcPosY, UINT uiDstStageID, UINT uiDstMapGroupID, float fDstPosX, float fDstPosY, float fDistanceX, float fDistanceY)
{
	if(uiSrcStageID != uiDstStageID || uiSrcMapGroupID != uiDstMapGroupID)
	{
		return false;
	}

	if((fDstPosX > fSrcPosX - fDistanceX && fDstPosX < fSrcPosX + fDistanceX) && 
		(fDstPosY > fSrcPosY - fDistanceY && fDstPosY < fSrcPosY + fDistanceY)) 
	{
		return true;
	}

	return false;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.09.04 dhpark
// Note		: 삭제아이템의 DB정보를 세팅합니다. 아이템검사, 슬롯검사
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::MakeConsumptionItemForWayPoint(CPC* pPC, WAYPOINTINFO* pWayPointInfo, BYTE byRank, int* pItemCnt, DBPCItem* pDBPCItem)
{
	int iItemCnt = 0;
	ITEM arrItem[WAYPOINT_MAX_CONSUMPTION_ITEM];
	ZeroMemory(arrItem, sizeof(ITEM)*WAYPOINT_MAX_CONSUMPTION_ITEM);

	for(int i=0; i<WAYPOINT_MAX_CONSUMPTION_ITEM; i++)
	{
		if(0 >= pWayPointInfo->arrRank[byRank].arrConsumption_Item[i].ItemID) continue;
		arrItem[iItemCnt].iItemID = pWayPointInfo->arrRank[byRank].arrConsumption_Item[i].ItemID;
		arrItem[iItemCnt].iStackCount = pWayPointInfo->arrRank[byRank].arrConsumption_Item[i].uiCount;
		iItemCnt++;
	}

	// DB데이터 생성. 아이템이 있는 경우만
	if(0 < iItemCnt)
	{
		int iTotalTrashItemCnt = 0;
		CItemInfo* pItemInfo = NULL;
		TRASH_ITEM arrTrashItem[WAYPOINT_MAX_CONSUMPTION_ITEM*WAYPOINT_MAX_DIVIDE_ITEM];
		ZeroMemory(arrTrashItem, sizeof(TRASH_ITEM)*WAYPOINT_MAX_CONSUMPTION_ITEM*WAYPOINT_MAX_DIVIDE_ITEM);
		for(int i=0; i<iItemCnt; i++)
		{
			int iTrashItemCnt = 0;
			pItemInfo = GetItemInfoManager()->GetInfo(arrItem[i].iItemID);
			if(!pItemInfo)
			{
				char szError[512] = {0,};
				sprintf(szError, "MakeConsumptionItemForWayPoint() -- if(!pItemInfo)\n");
				SC_ERROR(szError);
				sprintf(szError, "    CharName = %s[%d], iWayPointID = %d, iItemID = %d\n", pPC->GetName(), pPC->GetCharID(), pWayPointInfo->iWayPointID, arrItem[i].iItemID);
				SC_ERROR(szError);
				return false;
			}
			if(!pPC->MakeHaveItem2TrashItem((UINT8)pItemInfo->m_InventoryType, arrItem[i].iItemID, arrItem[i].iStackCount, &iTrashItemCnt, &arrTrashItem[iTotalTrashItemCnt], WAYPOINT_MAX_DIVIDE_ITEM)) return false;
			iTotalTrashItemCnt += iTrashItemCnt;
		}

		(*pItemCnt) = pPC->MakeContainerSlotItemForTrash(iTotalTrashItemCnt, arrTrashItem, pDBPCItem);
		if(0 >= (*pItemCnt)) return false;
	}

	return true;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.09.04 dhpark
// Note		: DBPCItem 배열의 내용으로 TRASH_ITEM 배열을 만듭니다.
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::MakeTrashItemForWayPoint(CPC* pPC, int iDBPCDelItemCnt, DBPCItem* pDBPCDelItem, TRASH_ITEM * pTrashItem)
{
	for(int i=0; i<iDBPCDelItemCnt; i++)
	{
		CItem* pItem = pPC->GetItem((CONTAINER_TYPE)pDBPCDelItem[i].ContainerInfo.ContainerType, (SLOT_INDEX)pDBPCDelItem[i].ContainerInfo.SlotIndex);
		if(!pItem) return false;

		pTrashItem[i].iContainerSlot.ContainerType = (CONTAINER_TYPE)pDBPCDelItem[i].ContainerInfo.ContainerType;
		pTrashItem[i].iContainerSlot.SlotIndex = (SLOT_INDEX)pDBPCDelItem[i].ContainerInfo.SlotIndex;
		pTrashItem[i].iCount = pItem->GetStackNow() - pDBPCDelItem[i].ItemData.iStackCount;
	}
	return true;
}
