#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"

#include "pcmain.h"

#include "../LataleGameLogic/QuestInfoList.h"
#include "../LataleGameLogic/QuestRewardInfoList.h"
#include "NPCManager.h"
#include "../LataleGameLogic/TeamManager.h"


#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// 미션 리스트
// MISSION_SC_LIST,
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// int				iCnt;			// 미션 개수
// MISSION			stMission;		// 미션 내용
// MISSION			stMission;		// 미션 내용
// MISSION			stMission;		// 미션 내용
// ...								// 미션 개수만큼
void CPCMain::SendPacket_MISSION_SC_LIST(CPC* pPC)
{
	STL_MissionList* pSTL_Monster = pPC->GetMissionList()->GetSTL(MISSION_TYPE_MONSTER);
	STL_MissionList* pSTL_Event = pPC->GetMissionList()->GetSTL(MISSION_TYPE_EVENT);
	STL_MissionList* pSTL_Item = pPC->GetMissionList()->GetSTL(MISSION_TYPE_ITEM);
	STL_MissionList* pSTL_Action = pPC->GetMissionList()->GetSTL(MISSION_TYPE_ACTION);
	if(!pSTL_Monster || !pSTL_Event || !pSTL_Item || !pSTL_Action) return;

	int iCount = 0;
	MISSION* pMission = NULL;
	MISSION arrMission[MISSION_MAX_PERPACKET];
	// MISSION_TYPE_MONSTER
	for(STL_MissionList_i it = pSTL_Monster->begin(); it != pSTL_Monster->end(); ++it)
	{
		pMission = (*it).second;
		if(pMission) arrMission[iCount++] = *pMission;
		if(MISSION_MAX_PERPACKET <= iCount)
		{
			// 패킷당 최대수가 되었을때 송신
			CPacketComposer packet(MISSION_SC_LIST);
			packet.PushBack(pPC->GetGUID());
			packet.PushBack(iCount);
			for(int i=0; i<iCount; i++)
			{
				packet.PushBack(&arrMission[i], sizeof(MISSION));
			}
			SENDPACKET2(pPC, packet);
			iCount = 0;
		}
	}
	// MISSION_TYPE_EVENT
	for(STL_MissionList_i it = pSTL_Event->begin(); it != pSTL_Event->end(); ++it)
	{
		pMission = (*it).second;
		if(pMission) arrMission[iCount++] = *pMission;
		if(MISSION_MAX_PERPACKET <= iCount)
		{
			// 패킷당 최대수가 되었을때 송신
			CPacketComposer packet(MISSION_SC_LIST);
			packet.PushBack(pPC->GetGUID());
			packet.PushBack(iCount);
			for(int i=0; i<iCount; i++)
			{
				packet.PushBack(&arrMission[i], sizeof(MISSION));
			}
			SENDPACKET2(pPC, packet);
			iCount = 0;
		}
	}
	// MISSION_TYPE_ITEM
	for(STL_MissionList_i it = pSTL_Item->begin(); it != pSTL_Item->end(); ++it)
	{
		pMission = (*it).second;
		if(pMission) arrMission[iCount++] = *pMission;
		if(MISSION_MAX_PERPACKET <= iCount)
		{
			// 패킷당 최대수가 되었을때 송신
			CPacketComposer packet(MISSION_SC_LIST);
			packet.PushBack(pPC->GetGUID());
			packet.PushBack(iCount);
			for(int i=0; i<iCount; i++)
			{
				packet.PushBack(&arrMission[i], sizeof(MISSION));
			}
			SENDPACKET2(pPC, packet);
			iCount = 0;
		}
	}
	// MISSION_TYPE_ACTION
	for(STL_MissionList_i it = pSTL_Action->begin(); it != pSTL_Action->end(); ++it)
	{
		pMission = (*it).second;
		if(pMission) arrMission[iCount++] = *pMission;
		if(MISSION_MAX_PERPACKET <= iCount)
		{
			// 패킷당 최대수가 되었을때 송신
			CPacketComposer packet(MISSION_SC_LIST);
			packet.PushBack(pPC->GetGUID());
			packet.PushBack(iCount);
			for(int i=0; i<iCount; i++)
			{
				packet.PushBack(&arrMission[i], sizeof(MISSION));
			}
			SENDPACKET2(pPC, packet);
			iCount = 0;
		}
	}

	// 남은 데이터를 송신
	if(0 < iCount)
	{
		CPacketComposer packet(MISSION_SC_LIST);
		packet.PushBack(pPC->GetGUID());
		packet.PushBack(iCount);
		for(int i=0; i<iCount; i++)
		{
			packet.PushBack(&arrMission[i], sizeof(MISSION));
		}
		SENDPACKET2(pPC, packet);
	}	
}

// 미션 변경
// MISSION_SC_UPDATE,
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// MISSION			stMission;		// 미션 정보
void CPCMain::SendPacket_MISSION_SC_UPDATE(CPC* pPC, MISSION* pMission)
{
	CPacketComposer packet(MISSION_SC_UPDATE);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(pMission, sizeof(MISSION));
	SENDPACKET2(pPC, packet);
}

// 액션형 미션 성공
// MISSION_SC_ACTION,
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// UINT32			uiActionID;		// 액션아이디
void CPCMain::SendPacket_MISSION_SC_ACTION(CPC* pPC, UINT32 uiActionID)
{
	CPacketComposer packet(MISSION_SC_ACTION);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(uiActionID);
	SENDPACKET2(pPC, packet);
}

// 미션 추가(DB)
// MISSION_SD_INSERT,
// CHARID			CharID;			// PC의 DB키
// MISSION			stMission;		// 미션정보
void CPCMain::SendPacket_MISSION_SD_INSERT(CPC* pPC, MISSION* pMission)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(MISSION_SD_INSERT);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(pMission, sizeof(MISSION));
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// 미션 값변경(DB)
// MISSION_SD_UPDATE,
// CHARID			CharID;			// PC의 DB키
// MISSION			stMission;		// 미션정보
void CPCMain::SendPacket_MISSION_SD_UPDATE(CPC* pPC, MISSION* pMission)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(MISSION_SD_UPDATE);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(pMission, sizeof(MISSION));
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// 미션 삭제(DB)
// MISSION_SD_DELETE,
// CHARID			CharID;			// PC의 DB키
// MISSION			stMission;		// 미션정보
void CPCMain::SendPacket_MISSION_SD_DELETE(CPC* pPC, MISSION* pMission)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(MISSION_SD_DELETE);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(pMission, sizeof(MISSION));
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// 퀘스트 리스트
// QUEST_SC_LIST
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// int				iCnt;			// 퀘스트 개수
// QUEST			stQuest;		// 퀘스트 내용
// QUEST			stQuest;		// 퀘스트 내용
// QUEST			stQuest;		// 퀘스트 내용
// ...								// 퀘스트 개수만큼
void CPCMain::SendPacket_QUEST_SC_LIST(CPC* pPC)
{
	STL_QuestList* pSTL = pPC->GetQuestList()->GetSTL();
	if(!pSTL) return;

	int iCount = 0;
	QUEST* pQuest = NULL;
	QUEST arrQuest[QUEST_MAX_PERPACKET];
	for(STL_QuestList_i it = pSTL->begin(); it != pSTL->end(); ++it)
	{
		pQuest = (*it).second;
		if(pQuest) arrQuest[iCount++] = *pQuest;
		if(QUEST_MAX_PERPACKET <= iCount)
		{
			// 패킷당 최대수가 되었을때 송신
			CPacketComposer packet(QUEST_SC_LIST);
			packet.PushBack(pPC->GetGUID());
			packet.PushBack(iCount);
			for(int i=0; i<iCount; i++)
			{
				packet.PushBack(&arrQuest[i], sizeof(QUEST));
			}
			SENDPACKET2(pPC, packet);
			iCount = 0;
		}
	}

	// 남은 데이터를 송신
	if(0 < iCount)
	{
		CPacketComposer packet(QUEST_SC_LIST);
		packet.PushBack(pPC->GetGUID());
		packet.PushBack(iCount);
		for(int i=0; i<iCount; i++)
		{
			packet.PushBack(&arrQuest[i], sizeof(QUEST));
		}
		SENDPACKET2(pPC, packet);
	}	
}

// 퀘스트 수락(To DB)
// QUEST_SD_ACCEPT,
// INSTANCE_ID		InstanceID;		// PC의 키
// USERID			UserID;			// User의 DB키
// CHARID			CharID;			// PC의 DB키
// QUEST			stQuest;		// 퀘스트 정보
// int				iItemCnt;		// DB저장용아이템 개수
// DBPCItem			stDBPCItem;		// DB저장용아이템 정보
// DBPCItem			stDBPCItem;		// DB저장용아이템 정보
// DBPCItem			stDBPCItem;		// DB저장용아이템 정보
// ...								// DB저장용아이템 개수만큼
void CPCMain::SendPacket_QUEST_SD_ACCEPT(CPC* pPC, QUEST* pQuest, int iItemCnt, DBPCItem* pDBPCItem)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(QUEST_SD_ACCEPT);
	pMsg->PushBack(pPC->GetID());
	pMsg->PushBack(pPC->GetUserID());
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(pQuest, sizeof(QUEST));
	pMsg->PushBack(iItemCnt);
	for(int i=0; i<iItemCnt; i++)
	{
		pMsg->PushBack(&pDBPCItem[i], sizeof(DBPCItem));
	}
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// 퀘스트 수락결과(From DB)
// QUEST_DS_ACCEPT,
// INSTANCE_ID		InstanceID;		// PC의 키
// UINT8			uiResult;		// 성공/실패
// QUEST			stQuest;		// 퀘스트 정보
// int				iItemCnt;		// DB저장용아이템 개수
// DBPCItem			stDBPCItem;		// DB저장용아이템 정보
// DBPCItem			stDBPCItem;		// DB저장용아이템 정보
// DBPCItem			stDBPCItem;		// DB저장용아이템 정보
// ...								// DB저장용아이템 개수만큼
void CPCMain::SendPacket_QUEST_DS_ACCEPT(INSTANCE_ID InstanceID, UINT8 uiResult, QUEST* pQuest, int iItemCnt, DBPCItem* pDBPCItem)
{
	CPacketComposer packet(QUEST_DS_ACCEPT);
	packet.PushBack(InstanceID);
	packet.PushBack(uiResult);
	packet.PushBack(pQuest, sizeof(QUEST));
	packet.PushBack(iItemCnt);
	for(int i=0; i<iItemCnt; i++)
	{
		packet.PushBack(&pDBPCItem[i], sizeof(DBPCItem));
	}
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

// 퀘스트 수락
// QUEST_SC_ACCEPT,
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;		// 에러아이디
// QUEST			stQuest;		// 퀘스트 정보
void CPCMain::SendPacket_QUEST_SC_ACCEPT(CPC* pPC, GLOBAL_STRING_ID ErrorID, QUEST* pQuest)
{
	CPacketComposer packet(QUEST_SC_ACCEPT);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	if(0 == ErrorID) // 성공일때
	{
		packet.PushBack(pQuest, sizeof(QUEST));
	}
	SENDPACKET2(pPC, packet);
}

// 퀘스트 수락(To DB)
// QUEST_SD_ACCEPT2,
// INSTANCE_ID		InstanceID;		// PC의 키
// USERID			UserID;			// User의 DB키
// CHARID			CharID;			// PC의 DB키
// QUEST			stQuest;		// 퀘스트 정보
// int				iItemCnt;		// DB저장용아이템 개수
// DBPCItem			stDBPCItem;		// DB저장용아이템 정보
// DBPCItem			stDBPCItem;		// DB저장용아이템 정보
// DBPCItem			stDBPCItem;		// DB저장용아이템 정보
// ...								// DB저장용아이템 개수만큼
// UINT8			byAcceptType;	// 퀘스트 수락 타입(1:NPC, 2:공유, 4:아이템, 8:이벤트)
void CPCMain::SendPacket_QUEST_SD_ACCEPT2(CPC* pPC, QUEST* pQuest, int iItemCnt, DBPCItem* pDBPCItem, UINT8 byAcceptType)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(QUEST_SD_ACCEPT);
	pMsg->PushBack(pPC->GetID());
	pMsg->PushBack(pPC->GetUserID());
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(pQuest, sizeof(QUEST));
	pMsg->PushBack(iItemCnt);
	for(int i=0; i<iItemCnt; i++)
	{
		pMsg->PushBack(&pDBPCItem[i], sizeof(DBPCItem));
	}
	pMsg->PushBack(byAcceptType);
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// 퀘스트 수락결과(From DB)
// QUEST_DS_ACCEPT2,
// INSTANCE_ID		InstanceID;		// PC의 키
// UINT8			uiResult;		// 성공/실패
// QUEST			stQuest;		// 퀘스트 정보
// int				iItemCnt;		// DB저장용아이템 개수
// DBPCItem			stDBPCItem;		// DB저장용아이템 정보
// DBPCItem			stDBPCItem;		// DB저장용아이템 정보
// DBPCItem			stDBPCItem;		// DB저장용아이템 정보
// ...								// DB저장용아이템 개수만큼
// UINT8			byAcceptType;	// 퀘스트 수락 타입(1:NPC, 2:공유, 4:아이템, 8:이벤트)
void CPCMain::SendPacket_QUEST_DS_ACCEPT2(INSTANCE_ID InstanceID, UINT8 uiResult, QUEST* pQuest, int iItemCnt, DBPCItem* pDBPCItem, UINT8 byAcceptType)
{
	CPacketComposer packet(QUEST_DS_ACCEPT);
	packet.PushBack(InstanceID);
	packet.PushBack(uiResult);
	packet.PushBack(pQuest, sizeof(QUEST));
	packet.PushBack(iItemCnt);
	for(int i=0; i<iItemCnt; i++)
	{
		packet.PushBack(&pDBPCItem[i], sizeof(DBPCItem));
	}
	packet.PushBack(byAcceptType);
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

// 퀘스트 수락
// QUEST_SC_ACCEPT2,
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;		// 에러아이디
// QUEST			stQuest;		// 퀘스트 정보
// UINT8			byAcceptType;	// 퀘스트 수락 타입(1:NPC, 2:공유, 4:아이템, 8:이벤트)
void CPCMain::SendPacket_QUEST_SC_ACCEPT2(CPC* pPC, GLOBAL_STRING_ID ErrorID, QUEST* pQuest, UINT8 byAcceptType)
{
	CPacketComposer packet(QUEST_SC_ACCEPT);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	if(0 == ErrorID) // 성공일때
	{
		packet.PushBack(pQuest, sizeof(QUEST));
		packet.PushBack(byAcceptType);
	}
	SENDPACKET2(pPC, packet);
}

// 퀘스트 포기(To DB)
// QUEST_SD_CANCEL,
// CHARID			CharID;			// PC의 DB키
// QUEST			stQuest;		// 퀘스트 정보
void CPCMain::SendPacket_QUEST_SD_CANCEL(CPC* pPC, QUEST* pQuest)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(QUEST_SD_CANCEL);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(pQuest, sizeof(QUEST));
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// 퀘스트 포기
// QUEST_SC_CANCEL,
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// UINT32			uiQuestID;		// 퀘스트아이디
void CPCMain::SendPacket_QUEST_SC_CANCEL(CPC* pPC, UINT32 uiQuestID)
{
	CPacketComposer packet(QUEST_SC_CANCEL);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(uiQuestID);
	SENDPACKET2(pPC, packet);
}

// 퀘스트 완료(To DB)
// QUEST_SD_FINISH,
// INSTANCE_ID		InstanceID;			// PC의 키
// USERID			UserID;				// User의 DB키
// CHARID			CharID;				// PC의 DB키
// QUEST			stQuest;			// 퀘스트 정보
// int				iDBPCDelItemCnt;	// 삭제용 DB아이템 정보 개수
// DBPCItem			stDBPCDelItem;		// 삭제용 DB아이템 정보
// DBPCItem			stDBPCDelItem;		// 삭제용 DB아이템 정보
// DBPCItem			stDBPCDelItem;		// 삭제용 DB아이템 정보
// ...									// 삭제용 DB아이템 정보 개수만큼
// int				iRewardID;			// 보상아이디(DB저장후 PC메모리상의 보상을 위한 정보)
// INT64			iExp;				// 보상이 포함된 경험치
// INT64			iEly;				// 보상이 포함된 돈
// int				iFame;				// 보상이 포함된 명성치
// int				iItemCnt;			// 보상용 DB아이템 정보 개수
// DBPCItem			stDBPCItem;			// 보상용 DB아이템 정보
// DBPCItem			stDBPCItem;			// 보상용 DB아이템 정보
// DBPCItem			stDBPCItem;			// 보상용 DB아이템 정보
// ...									// 보상용 DB아이템 정보 개수만큼
void CPCMain::SendPacket_QUEST_SD_FINISH(CPC* pPC, QUEST* pQuest, int iDBPCDelItemCnt, DBPCItem* pDBPCDelItem, int iRewardID, INT64 iExp, INT64 iEly, int iFame, int iItemCnt, DBPCItem* pDBPCItem)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(QUEST_SD_FINISH);
	pMsg->PushBack(pPC->GetID());
	pMsg->PushBack(pPC->GetUserID());
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(pQuest, sizeof(QUEST));
	pMsg->PushBack(iDBPCDelItemCnt);
	for(int i=0; i<iDBPCDelItemCnt; i++)
	{
		pMsg->PushBack(&pDBPCDelItem[i], sizeof(DBPCItem));
	}
	pMsg->PushBack(iRewardID);
	pMsg->PushBack(iExp);
	pMsg->PushBack(iEly);
	pMsg->PushBack(iFame);
	pMsg->PushBack(iItemCnt);
	for(int i=0; i<iItemCnt; i++)
	{
		pMsg->PushBack(&pDBPCItem[i], sizeof(DBPCItem));
	}
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// 퀘스트 완료결과(From DB)
// QUEST_DS_FINISH,
// INSTANCE_ID		InstanceID;			// PC의 키
// UINT8			uiResult;			// 성공/실패
// QUEST			stQuest;			// 퀘스트 정보
// int				iDBPCDelItemCnt;	// 삭제용 DB아이템 정보 개수
// DBPCItem			stDBPCDelItem;		// 삭제용 DB아이템 정보
// DBPCItem			stDBPCDelItem;		// 삭제용 DB아이템 정보
// DBPCItem			stDBPCDelItem;		// 삭제용 DB아이템 정보
// ...									// 삭제용 DB아이템 정보 개수만큼
// int				iRewardID;			// 보상아이디(DB저장후 PC메모리상의 보상을 위한 정보)
// int				iItemCnt;			// 보상용 DB아이템 정보 개수
// DBPCItem			stDBPCItem;			// 보상용 DB아이템 정보
// DBPCItem			stDBPCItem;			// 보상용 DB아이템 정보
// DBPCItem			stDBPCItem;			// 보상용 DB아이템 정보
// ...									// 보상용 DB아이템 정보 개수만큼
void CPCMain::SendPacket_QUEST_DS_FINISH(INSTANCE_ID InstanceID, UINT8 uiResult, QUEST* pQuest, int iDBPCDelItemCnt, DBPCItem* pDBPCDelItem, int iRewardID, int iItemCnt, DBPCItem* pDBPCItem)
{
	CPacketComposer packet(QUEST_DS_FINISH);
	packet.PushBack(InstanceID);
	packet.PushBack(uiResult);
	packet.PushBack(pQuest, sizeof(QUEST));
	packet.PushBack(iDBPCDelItemCnt);
	for(int i=0; i<iDBPCDelItemCnt; i++)
	{
		packet.PushBack(&pDBPCDelItem[i], sizeof(DBPCItem));
	}
	packet.PushBack(iRewardID);
	packet.PushBack(iItemCnt);
	for(int i=0; i<iItemCnt; i++)
	{
		packet.PushBack(&pDBPCItem[i], sizeof(DBPCItem));
	}
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

// 퀘스트 완료
// QUEST_SC_FINISH,
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;		// 에러아이디
// QUEST			stQuest;		// 퀘스트 정보
void CPCMain::SendPacket_QUEST_SC_FINISH(CPC* pPC, GLOBAL_STRING_ID ErrorID, QUEST* pQuest)
{
	CPacketComposer packet(QUEST_SC_FINISH);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	if(0 == ErrorID) // 성공일때
	{
		packet.PushBack(pQuest, sizeof(QUEST));
	}
	SENDPACKET2(pPC, packet);
}

// 퀘스트 공유(공유한 캐릭터용)
//QUEST_SC_SHARE,
// GU_ID			ObjectGUID;					// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;					// 에러아이디
// char				szRcvCharName[LEN_NAME+1];	// 공유받는 캐릭터명
void CPCMain::SendPacket_QUEST_SC_SHARE(CPC* pPC, GLOBAL_STRING_ID ErrorID, char* pszRcvCharName)
{
	CPacketComposer packet(QUEST_SC_SHARE);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	packet.PushBack(pszRcvCharName, LEN_NAME+1);
	SENDPACKET2(pPC, packet);
}

// 퀘스트 공유(공유받는 캐릭터용)
//QUEST_SC_SHARE_RECV,
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// UINT32			uiQuestID;		// 퀘스트아이디
// INT32			iActCharID;		// 공유한 캐릭터DB키(QUEST_CS_ACCEPT를 보낼때 사용해야합니다.)
void CPCMain::SendPacket_QUEST_SC_SHARE_RECV(CPC* pPC, UINT32 uiQuestID, INT32 iActCharID)
{
	CPacketComposer packet(QUEST_SC_SHARE_RECV);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(uiQuestID);
	packet.PushBack(iActCharID);
	SENDPACKET2(pPC, packet);
}



////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.23 dhpark
// Note		: 액션형 미션 성공. 액션형 미션은 서버과부하를 우려하여 클라이언트에 의존합니다.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_MISSION_CS_ACTION(CPC* pPC, UINT32 uiActionID)
{
	MISSION* pMission = pPC->GetMissionList()->Find(MISSION_TYPE_ACTION, uiActionID);
	if(pMission)
	{
		if(pMission->iFinishValue > pMission->iCurValue)
		{
			pMission->iCurValue++;
			SendPacket_MISSION_SD_UPDATE(pPC, pMission);	// Send To DB
			SendPacket_MISSION_SC_UPDATE(pPC, pMission);	// Send To Client
		}
	}

	SendPacket_MISSION_SC_ACTION(pPC, uiActionID);	// Send To Client
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.23 dhpark
// Note		: 미션 추가
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_MISSION_SD_INSERT(CHARID CharID, MISSION* pMission)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_MISSION_SD_INSERT() -- if(!pGameDB)\n");
		SC_ERROR(szError);
		assert(pGameDB);
		return;
	}

	if(!pGameDB->Ex_Mission_Insert(CharID, pMission))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_MISSION_SD_INSERT() -- if(!pGameDB->Ex_Mission_Insert())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d, uiMissionType = %d, uiValueID = %d, iFinishValue = %d, iCurValue = %d\n", CharID, pMission->uiMissionType, pMission->uiValueID, pMission->iFinishValue, pMission->iCurValue);
		SC_ERROR(szError);
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.23 dhpark
// Note		: 미션 값변경
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_MISSION_SD_UPDATE(CHARID CharID, MISSION* pMission)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_MISSION_SD_UPDATE() -- if(!pGameDB)\n");
		SC_ERROR(szError);
		assert(pGameDB);
		return;
	}

	if(!pGameDB->Ex_Mission_Update(CharID, pMission))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_MISSION_SD_UPDATE() -- if(!pGameDB->Ex_Mission_Update())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d, uiMissionType = %d, uiValueID = %d, iFinishValue = %d, iCurValue = %d\n", CharID, pMission->uiMissionType, pMission->uiValueID, pMission->iFinishValue, pMission->iCurValue);
		SC_ERROR(szError);
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.23 dhpark
// Note		: 미션 삭제
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_MISSION_SD_DELETE(CHARID CharID, MISSION* pMission)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_MISSION_SD_DELETE() -- if(!pGameDB)\n");
		SC_ERROR(szError);
		assert(pGameDB);
		return;
	}

	if(!pGameDB->Ex_Mission_Delete(CharID, pMission))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_MISSION_SD_DELETE() -- if(!pGameDB->Ex_Mission_Delete())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d, uiMissionType = %d, uiValueID = %d, iFinishValue = %d, iCurValue = %d\n", CharID, pMission->uiMissionType, pMission->uiValueID, pMission->iFinishValue, pMission->iCurValue);
		SC_ERROR(szError);
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.23 dhpark
// Note		: 퀘스트 수락
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_QUEST_CS_ACCEPT(CPC* pPC, int iNpcID, UINT32 uiQuestID,CPacketMsg* pPacketMsg)
{
	// 상태 검사
	if(!pPC->CheckDoing(DOING_CUTIN))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_ACCEPT() -- if(!pPC->CheckDoing(DOING_CUTIN))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_ACCEPT(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 블록중인지 검사
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_ACCEPT() -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_ACCEPT(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 죽었는지 검사
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_ACCEPT() -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_ACCEPT(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 퀘스트정보 검사
	QUESTINFO* pQuestInfo = GetQuestInfoList()->Find(uiQuestID);
	if(!pQuestInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_ACCEPT() -- if(!pQuestInfo)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_ACCEPT(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// NPC정보 검사
	CNPC *pNpc = GetNPCMgr()->GetNPCInfo(iNpcID);
	if(!pNpc)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_ACCEPT() -- if(!pNpc)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, iNpcID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID, iNpcID);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_ACCEPT(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// NPC와 연결된 퀘스트인지 검사
	if(!pNpc->CheckQuest(uiQuestID))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_ACCEPT() -- if(!pNpc->CheckQuest())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, iNpcID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID, iNpcID);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_ACCEPT(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// NPC와의 거리검사. ** 주의 : 현재는 NPC거래와 동일한 거리를 사용합니다. 나중에 바꿔야지... 언제쯤일지는... 잘...
	if(!pNpc->CheckPosition((UINT16)pPC->GetMapGroupID(), (UINT16)pPC->GetStageID(), pPC->GetPosX(), pPC->GetPosY(), DISTANCE2_WHEN_NPC_TRADE))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_ACCEPT() -- if(!pNpc->CheckPosition())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, iNpcID = %d, PC StageID = %d, PC MapGroupID = %d, PC X = %f, PC Y = %f\n", pPC->GetName(), pPC->GetCharID(), uiQuestID, iNpcID, pPC->GetStageID(), pPC->GetMapGroupID(), pPC->GetPosX(), pPC->GetPosY());
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_ACCEPT(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 진행중인 퀘스트의 최대값 검사
	if(QUEST_MAX_ACTIVE <= pPC->GetQuestList()->GetActiveCount())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_ACCEPT() -- if(QUEST_MAX_ACTIVE <= pPC->GetQuestList()->GetActiveCount())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, iMaxActiveCount = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID, pPC->GetQuestList()->GetActiveCount());
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_ACCEPT(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}
	
	// 이미 진행중인 퀘스트인지 검사
	QUEST* pQuest = pPC->GetQuestList()->Find(uiQuestID);
	if(pQuest)
	{
		if(QUEST_STATUS_ACTIVE == pQuest->uiStatus)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_QUEST_CS_ACCEPT() -- if(QUEST_STATUS_ACTIVE == pQuest->uiStatus)\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID);
			SC_ERROR(szError);
		
			SendPacket_QUEST_SC_ACCEPT(pPC, DEFAULT_ERROR_ID, NULL);
			return;
		}
	}

	// Quest Require 검사
	// 2006.11.09 dhpark LDT에서 로딩할때 REQUIRE_CMD 형태로 로딩하여 직접 사용하게 수정합니다.
	if(pPC->CheckRequire(pQuestInfo->arrRequire, pQuestInfo->iTotalCnt_Require) < LT_COMMAND_NO_ERR)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_ACCEPT() -- if(pPC->CheckRequire(pQuestInfo->arrRequire, pQuestInfo->iTotalCnt_Require) < LT_COMMAND_NO_ERR) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, iTotalCnt_Require = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID, pQuestInfo->iTotalCnt_Require);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_ACCEPT(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 미션 검사 : 동일한 미션이 있으면 퀘스트수행불가(데이타오류)
	MISSION* pMission = NULL;
	for(int i=0; i<QUEST_MAX_MISSION; i++)
	{
		pMission = pPC->GetMissionList()->Find(pQuestInfo->arrMission[i].uiType, pQuestInfo->arrMission[i].uiID);
		if(pMission)
		{
			char szError[512] = {0,};
			if(pPacketMsg)
				sprintf(szError, "Proc_QUEST_CS_ACCEPT() -- if(pMission) : MsgTime=[%d] MsgID=[%d]\n",pPacketMsg->GetCreateTime(),pPacketMsg->GetMsgID());
			else
				sprintf(szError, "Proc_QUEST_CS_ACCEPT() -- if(pMission)\n");

			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, uiMissionType = %d, uiValueID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID, pQuestInfo->arrMission[i].uiType, pQuestInfo->arrMission[i].uiID);
			SC_ERROR(szError);
		
			SendPacket_QUEST_SC_ACCEPT(pPC, DEFAULT_ERROR_ID, NULL);
			return;
		}
	}

	// 퀘스트아이템의 DB정보를 세팅합니다. 아이템검사, 슬롯검사
	int iDBPCItemCnt = 0;
	DBPCItem arrDBPCItem[QUEST_MAX_ACQUISITION_ITEM];
	ZeroMemory(arrDBPCItem, sizeof(DBPCItem)*QUEST_MAX_ACQUISITION_ITEM);
	if(!MakeAcquisitionItemForQuest(pPC, pQuestInfo, &iDBPCItemCnt, arrDBPCItem))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_ACCEPT() -- if(!MakeAcquisitionItemForQuest())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_ACCEPT(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 블록상태를 설정합니다.
	pPC->SetBlock();

	// DB에 저장할 퀘스트정보를 설정합니다. DB에서 결과가 왔을때 기존정보를 변경합니다.
	QUEST stQuest;
	stQuest.uiQuestID = uiQuestID;
	stQuest.iFinishCnt = (!pQuest) ? 0 : pQuest->iFinishCnt;
	stQuest.uiStatus = QUEST_STATUS_ACTIVE;

	// 퀘스트와 아이템을 DB에 생성합니다. 결과를 기다려야합니다.
	SendPacket_QUEST_SD_ACCEPT(pPC, &stQuest, iDBPCItemCnt, arrDBPCItem);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.09.19 dhpark
// Note		: 퀘스트 수락2. 수락타입증가에 따른 변경
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::Proc_QUEST_CS_ACCEPT2(CPC* pPC, UINT8 byAcceptType, INT32 iValue, UINT32 uiQuestID,CPacketMsg* pPacketMsg)
{
	// 블록중인지 검사
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_ACCEPT2() -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_ACCEPT2(pPC, DEFAULT_ERROR_ID, NULL);
		return false;
	}

	// 죽었는지 검사
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_ACCEPT2() -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_ACCEPT2(pPC, DEFAULT_ERROR_ID, NULL);
		return false;
	}

	// 퀘스트정보 검사
	QUESTINFO* pQuestInfo = GetQuestInfoList()->Find(uiQuestID);
	if(!pQuestInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_ACCEPT2() -- if(!pQuestInfo)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_ACCEPT2(pPC, DEFAULT_ERROR_ID, NULL);
		return false;
	}

	// 수락타입 검사
	if(!CheckQuestAcceptType(pQuestInfo, byAcceptType))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_ACCEPT2() -- if(!CheckQuestAcceptType()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_ACCEPT2(pPC, DEFAULT_ERROR_ID, NULL);
		return false;
	}

	// 수락타입별 검사
	if(QUEST_ACCEPTTYPE_NPC == byAcceptType)
	{
		// 상태 검사
		if(!pPC->CheckDoing(DOING_CUTIN))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_QUEST_CS_ACCEPT2() -- if(!pPC->CheckDoing(DOING_CUTIN))\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
			SC_ERROR(szError);
			
			SendPacket_QUEST_SC_ACCEPT2(pPC, DEFAULT_ERROR_ID, NULL);
			return false;
		}

		// NPC정보 검사
		CNPC *pNpc = GetNPCMgr()->GetNPCInfo(iValue);
		if(!pNpc)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_QUEST_CS_ACCEPT2() -- if(!pNpc)\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, iValue = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID, iValue);
			SC_ERROR(szError);
			
			SendPacket_QUEST_SC_ACCEPT2(pPC, DEFAULT_ERROR_ID, NULL);
			return false;
		}

		// NPC와 연결된 퀘스트인지 검사
		if(!pNpc->CheckQuest(uiQuestID))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_QUEST_CS_ACCEPT2() -- if(!pNpc->CheckQuest())\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, iValue = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID, iValue);
			SC_ERROR(szError);
			
			SendPacket_QUEST_SC_ACCEPT2(pPC, DEFAULT_ERROR_ID, NULL);
			return false;
		}

		// NPC와의 거리검사. ** 주의 : 현재는 NPC거래와 동일한 거리를 사용합니다. 나중에 바꿔야지... 언제쯤일지는... 잘...
		if(!pNpc->CheckPosition((UINT16)pPC->GetMapGroupID(), (UINT16)pPC->GetStageID(), pPC->GetPosX(), pPC->GetPosY(), DISTANCE2_WHEN_NPC_TRADE))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_QUEST_CS_ACCEPT2() -- if(!pNpc->CheckPosition())\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, iValue = %d, PC StageID = %d, PC MapGroupID = %d, PC X = %f, PC Y = %f\n", pPC->GetName(), pPC->GetCharID(), uiQuestID, iValue, pPC->GetStageID(), pPC->GetMapGroupID(), pPC->GetPosX(), pPC->GetPosY());
			SC_ERROR(szError);
			
			SendPacket_QUEST_SC_ACCEPT2(pPC, DEFAULT_ERROR_ID, NULL);
			return false;
		}
	}
	else if(QUEST_ACCEPTTYPE_SHARE == byAcceptType)
	{
		// 상태 검사
		if(!pPC->CheckDoing(DOING_PLAY))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_QUEST_CS_ACCEPT2() -- if(!pPC->CheckDoing(DOING_PLAY))\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
			SC_ERROR(szError);
			
			SendPacket_QUEST_SC_ACCEPT2(pPC, DEFAULT_ERROR_ID, NULL);
			return false;
		}

		// 공유한 PC의 정보검사
		CPC* pSharePC = GetPCMgr()->FindByCharID(iValue);
		if(!pSharePC)
		{
			SendPacket_QUEST_SC_ACCEPT2(pPC, 6002003, NULL);
			return false;
		}

		// 퀘스트가 있는지 검사
		QUEST* pQuest = pSharePC->GetQuestList()->Find(uiQuestID);
		if(!pQuest)
		{
			SendPacket_QUEST_SC_ACCEPT2(pPC, 6002003, NULL);
			return false;
		}

		// 퀘스트가 진행중인지 검사
		if(QUEST_STATUS_ACTIVE != pQuest->uiStatus)
		{
			SendPacket_QUEST_SC_ACCEPT2(pPC, 6002003, NULL);
			return false;
		}
	}
	else if(QUEST_ACCEPTTYPE_ITEM == byAcceptType)
	{
		// 상태 검사
		if(!pPC->CheckDoing(DOING_PLAY))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_QUEST_CS_ACCEPT2() -- if(!pPC->CheckDoing(DOING_PLAY))\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
			SC_ERROR(szError);
			
			SendPacket_QUEST_SC_ACCEPT2(pPC, DEFAULT_ERROR_ID, NULL);
			return false;
		}
	}
	else if(QUEST_ACCEPTTYPE_EVENT == byAcceptType)
	{

	}
	else
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_ACCEPT2() -- !byAcceptType \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, byAcceptType = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID, byAcceptType);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_ACCEPT2(pPC, DEFAULT_ERROR_ID, NULL);
		return false;
	}

	// 진행중인 퀘스트의 최대값 검사
	if(QUEST_MAX_ACTIVE <= pPC->GetQuestList()->GetActiveCount())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_ACCEPT2() -- if(QUEST_MAX_ACTIVE <= pPC->GetQuestList()->GetActiveCount())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, iMaxActiveCount = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID, pPC->GetQuestList()->GetActiveCount());
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_ACCEPT2(pPC, DEFAULT_ERROR_ID, NULL);
		return false;
	}
	
	// 이미 진행중인 퀘스트인지 검사
	QUEST* pQuest = pPC->GetQuestList()->Find(uiQuestID);
	if(pQuest)
	{
		if(QUEST_STATUS_ACTIVE == pQuest->uiStatus)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_QUEST_CS_ACCEPT2() -- if(QUEST_STATUS_ACTIVE == pQuest->uiStatus)\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID);
			SC_ERROR(szError);
		
			SendPacket_QUEST_SC_ACCEPT2(pPC, DEFAULT_ERROR_ID, NULL);
			return false;
		}
	}

	// Quest Require 검사
	// 2006.11.09 dhpark LDT에서 로딩할때 REQUIRE_CMD 형태로 로딩하여 직접 사용하게 수정합니다.
	if(pPC->CheckRequire(pQuestInfo->arrRequire, pQuestInfo->iTotalCnt_Require) < LT_COMMAND_NO_ERR)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_ACCEPT2() -- if(pPC->CheckRequire(pQuestInfo->arrRequire, pQuestInfo->iTotalCnt_Require) < LT_COMMAND_NO_ERR) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, iTotalCnt_Require = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID, pQuestInfo->iTotalCnt_Require);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_ACCEPT2(pPC, DEFAULT_ERROR_ID, NULL);
		return false;
	}

	// 미션 검사 : 동일한 미션이 있으면 퀘스트수행불가(데이타오류)
	MISSION* pMission = NULL;
	for(int i=0; i<QUEST_MAX_MISSION; i++)
	{
		pMission = pPC->GetMissionList()->Find(pQuestInfo->arrMission[i].uiType, pQuestInfo->arrMission[i].uiID);
		if(pMission)
		{
			char szError[512] = {0,};
			if(pPacketMsg)
				sprintf(szError, "Proc_QUEST_CS_ACCEPT2() -- if(pMission) : MsgTime=[%d] MsgID=[%d]\n",pPacketMsg->GetCreateTime(),pPacketMsg->GetMsgID());
			else
				sprintf(szError, "Proc_QUEST_CS_ACCEPT2() -- if(pMission)\n");

			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, uiMissionType = %d, uiValueID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID, pQuestInfo->arrMission[i].uiType, pQuestInfo->arrMission[i].uiID);
			SC_ERROR(szError);
		
			SendPacket_QUEST_SC_ACCEPT2(pPC, DEFAULT_ERROR_ID, NULL);
			return false;
		}
	}

	// 퀘스트아이템의 DB정보를 세팅합니다. 아이템검사, 슬롯검사
	int iDBPCItemCnt = 0;
	DBPCItem arrDBPCItem[QUEST_MAX_ACQUISITION_ITEM];
	ZeroMemory(arrDBPCItem, sizeof(DBPCItem)*QUEST_MAX_ACQUISITION_ITEM);
	if(!MakeAcquisitionItemForQuest(pPC, pQuestInfo, &iDBPCItemCnt, arrDBPCItem))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_ACCEPT2() -- if(!MakeAcquisitionItemForQuest())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_ACCEPT2(pPC, DEFAULT_ERROR_ID, NULL);
		return false;
	}

	// 블록상태를 설정합니다.
	pPC->SetBlock();

	// DB에 저장할 퀘스트정보를 설정합니다. DB에서 결과가 왔을때 기존정보를 변경합니다.
	QUEST stQuest;
	stQuest.uiQuestID = uiQuestID;
	stQuest.iFinishCnt = (!pQuest) ? 0 : pQuest->iFinishCnt;
	stQuest.uiStatus = QUEST_STATUS_ACTIVE;

	// 퀘스트와 아이템을 DB에 생성합니다. 결과를 기다려야합니다.
	SendPacket_QUEST_SD_ACCEPT2(pPC, &stQuest, iDBPCItemCnt, arrDBPCItem, byAcceptType);
	return true;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.23 dhpark
// Note		: 퀘스트 수락(DB)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_QUEST_SD_ACCEPT(INSTANCE_ID InstanceID, USERID UserID, CHARID CharID, QUEST* pQuest, int iItemCnt, DBPCItem* pDBPCItem)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_SD_ACCEPT() -- if(!pGameDB)\n");
		SC_ERROR(szError);
		assert(pGameDB);
		return;
	}

	UINT8 uiResult = pGameDB->Ex_Quest_Accept(UserID, CharID, pQuest, pDBPCItem);
	if(!uiResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_SD_ACCEPT() -- if(!uiResult)\n");
		SC_ERROR(szError);
		sprintf(szError, "    InstanceID = %d, UserID = %d, CharID = %d, iItemCnt = %d\n", InstanceID, UserID, CharID, iItemCnt);
		SC_ERROR(szError);
	}

	SendPacket_QUEST_DS_ACCEPT(InstanceID, uiResult, pQuest, iItemCnt, pDBPCItem);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.22 dhpark
// Note		: 퀘스트 수락 결과(From DB)
//			: *** 주의 *** DB에서 결과가 왔을때 성공이면 내부에서 실패가 있어서는 안됩니다.(치명적에러)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_QUEST_DS_ACCEPT(CPC* pPC, UINT8 uiResult, QUEST* pQuest, int iItemCnt, DBPCItem* pDBPCItem)
{
	// 블록상태를 해제합니다.
	pPC->UnsetBlock();

	if(!uiResult) // 실패
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_DS_ACCEPT() -- if(!uiResult) *** Fatal Error ***\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_ACCEPT(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 퀘스트정보
	QUESTINFO* pQuestInfo = GetQuestInfoList()->Find(pQuest->uiQuestID);
	if(!pQuestInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_DS_ACCEPT() -- if(!pQuestInfo) *** Fatal Error ***\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_ACCEPT(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 진행중인 퀘스트인지 검사
	QUEST* pPCQuest = pPC->GetQuestList()->Find(pQuest->uiQuestID);
	if(pPCQuest)
	{
		if(QUEST_STATUS_ACTIVE == pPCQuest->uiStatus)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_QUEST_DS_ACCEPT() -- if(QUEST_STATUS_ACTIVE == pPCQuest->uiStatus) *** Fatal Error ***\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID);
			SC_ERROR(szError);
		
			SendPacket_QUEST_SC_ACCEPT(pPC, DEFAULT_ERROR_ID, NULL);
			return;
		}
	}
	
	// 이펙트실행.
	if(!Effect(pPC, pPC, pQuestInfo->iTotalCnt_Acquisition_EffectID, pQuestInfo->arrAcquisition_EffectID, 0,1))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_DS_ACCEPT() -- if(!Effect()) *** Fatal Error ***\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID);
		SC_ERROR(szError);
		
		// *** 주위 : 실패해도 나머지를 진행시켜야만 아이템이 겹치거나 아이템복사가 일어나는것을 방지합니다.
		//SendPacket_QUEST_SC_ACCEPT(pPC, DEFAULT_ERROR_ID, NULL);
		//return;
	}

	// 퀘스트의 시작여부를 로그로 남김
	CPCMain::Log_Char_Etc(pPC,COSPPacket4Log::LOG_CHAR_ETC::Q_START,NULL,pQuest->uiQuestID);

	// 미션 추가
	MISSION* pMission = NULL;
	for(int i=0; i<QUEST_MAX_MISSION; i++)
	{
		if(MISSION_TYPE_NULL == pQuestInfo->arrMission[i].uiType || 0 >= pQuestInfo->arrMission[i].uiID) continue;
		pMission = new MISSION;
		pMission->uiMissionType = pQuestInfo->arrMission[i].uiType;
		pMission->uiValueID = pQuestInfo->arrMission[i].uiID;
		pMission->iFinishValue = pQuestInfo->arrMission[i].iCount;
		pMission->iCurValue = 0;

		if(!pPC->GetMissionList()->Add(pMission->uiMissionType, pMission->uiValueID, pMission))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_QUEST_DS_ACCEPT() -- if(!pPC->GetMissionList()->Add()) *** Fatal Error ***\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID);
			SC_ERROR(szError);
			sprintf(szError, "    uiMissionType = %d, uiValueID = %d, iFinishValue = %d, iCurValue = %d\n", pMission->uiMissionType, pMission->uiValueID, pMission->iFinishValue, pMission->iCurValue);
			SC_ERROR(szError);
			delete pMission;
		
			// *** 주위 : 실패해도 나머지를 진행시켜야만 아이템이 겹치거나 아이템복사가 일어나는것을 방지합니다.
			//SendPacket_QUEST_SC_ACCEPT(pPC, DEFAULT_ERROR_ID, NULL);
			//return;
		}
		else
		{
			SendPacket_MISSION_SD_INSERT(pPC, pMission);
		}
	}

	// 퀘스트 생성. 신규퀘스트인 경우 메모리에 생성하고 DB에서 결과를 받아서 실패면 제거해야합니다. 기존퀘스트면 업데이트 ^^
	if(!pPCQuest)
	{
		pPCQuest = new QUEST;
		*pPCQuest = *pQuest;
		if(!pPC->GetQuestList()->Add(pPCQuest->uiQuestID, pPCQuest))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_QUEST_DS_ACCEPT() -- if(!pPC->GetQuestList()->Add()) *** Fatal Error ***\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID);
			SC_ERROR(szError);
			sprintf(szError, "    uiQuestID = %d, iFinishCnt = %d, uiStatus = %d\n", pPCQuest->uiQuestID, pPCQuest->iFinishCnt, pPCQuest->uiStatus);
			SC_ERROR(szError);
			delete pPCQuest;
		
			// *** 주위 : 실패해도 나머지를 진행시켜야만 아이템이 겹치거나 아이템복사가 일어나는것을 방지합니다.
			//SendPacket_QUEST_SC_ACCEPT(pPC, DEFAULT_ERROR_ID, NULL);
			//return;
		}
	}
	else
	{
		*pPCQuest = *pQuest;
	}

	// 퀘스트 아이템 처리
	if(0 < iItemCnt)
	{
		CONTAINER_ITEM_LIST stlItemList;
		CONTAINER_ITEM arrContainerItem[QUEST_MAX_ACQUISITION_ITEM];
		ZeroMemory(arrContainerItem, sizeof(CONTAINER_ITEM)*QUEST_MAX_ACQUISITION_ITEM);
		for(int i=0; i<iItemCnt; i++)
		{
			CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pDBPCItem[i].ItemData.iItemID);
			if(pItemInfo)
			{
				int iCreateCount = pDBPCItem[i].ItemData.iStackCount;

				CItem *pItem = pPC->GetItem((CONTAINER_TYPE)pDBPCItem[i].ContainerInfo.ContainerType, (UINT8)pDBPCItem[i].ContainerInfo.SlotIndex);
				if(pItem)
				{
					// 갱신.
					if(pItem->GetItemNo() == pDBPCItem[i].ItemData.iItemNo)
					{	
						iCreateCount = iCreateCount - pItem->GetStackNow();
					}
				}
				//CPCMain::LoggingCreateItem(pPC, pDBPCItem[i].ItemData, ITEM_CREATE_TYPE_QUEST ,iCreateCount);
				Logging_Item(pPC, &pDBPCItem[i].ItemData, COSPPacket4Log::LOGTYPE_ITEM::GET_BY_QUEST ,iCreateCount);

			}

			
			if(!pPC->SetItemInfo(&pDBPCItem[i]))
			{
				char szError[512] = {0,};
				sprintf(szError, "Proc_QUEST_DS_ACCEPT() -- if(!pPC->SetItemInfo()) *** Fatal Error ***\n");
				SC_ERROR(szError);
				sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID);
				SC_ERROR(szError);
				sprintf(szError, "    iItemNo = %I64d, ContainerType = %d, SlotIndex = %d, iItemID = %d, iStackCount = %d, iRare = %d\n", pDBPCItem[i].ItemData.iItemNo, pDBPCItem[i].ContainerInfo.ContainerType, pDBPCItem[i].ContainerInfo.SlotIndex, pDBPCItem[i].ItemData.iItemID, pDBPCItem[i].ItemData.iStackCount, pDBPCItem[i].ItemData.iRare);
				SC_ERROR(szError);
		
				// *** 주위 : 실패해도 나머지를 진행시켜야만 아이템이 겹치거나 아이템복사가 일어나는것을 방지합니다.
				//SendPacket_QUEST_SC_ACCEPT(pPC, DEFAULT_ERROR_ID, NULL);
				//return;
			}
			if(!pPC->MakeContainerItem((CONTAINER_TYPE)pDBPCItem[i].ContainerInfo.ContainerType, (SLOT_INDEX)pDBPCItem[i].ContainerInfo.SlotIndex, &arrContainerItem[i]))
			{
				char szError[512] = {0,};
				sprintf(szError, "Proc_QUEST_DS_ACCEPT() -- if(!pPC->MakeContainerItem()) *** Fatal Error ***\n");
				SC_ERROR(szError);
				sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID);
				SC_ERROR(szError);
				sprintf(szError, "    iItemNo = %I64d, ContainerType = %d, SlotIndex = %d, iItemID = %d, iStackCount = %d, iRare = %d\n", pDBPCItem[i].ItemData.iItemNo, pDBPCItem[i].ContainerInfo.ContainerType, pDBPCItem[i].ContainerInfo.SlotIndex, pDBPCItem[i].ItemData.iItemID, pDBPCItem[i].ItemData.iStackCount, pDBPCItem[i].ItemData.iRare);
				SC_ERROR(szError);
		
				// *** 주위 : 실패해도 나머지를 진행시켜야만 아이템이 겹치거나 아이템복사가 일어나는것을 방지합니다.
				//SendPacket_QUEST_SC_ACCEPT(pPC, DEFAULT_ERROR_ID, NULL);
				//return;
			}
			stlItemList.push_back(arrContainerItem[i]);
		}
		// 보상 아이템 리스트를 송신. ITEM_SC_CONTAINER_INFOS 사용
		SendPacket_CONTAINER_INFOS(pPC, &stlItemList);
	}

	SendPacket_QUEST_SC_ACCEPT(pPC, 0, pQuest);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.23 dhpark
// Note		: 퀘스트 수락(DB)
// Update	: 2007.10.01 dhpark
// Note		: 퀘스틑타입추가. 클라이언트용 데이터
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_QUEST_SD_ACCEPT2(INSTANCE_ID InstanceID, USERID UserID, CHARID CharID, QUEST* pQuest, int iItemCnt, DBPCItem* pDBPCItem, UINT8 byAcceptType)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_SD_ACCEPT2() -- if(!pGameDB)\n");
		SC_ERROR(szError);
		assert(pGameDB);
		return;
	}

	UINT8 uiResult = pGameDB->Ex_Quest_Accept(UserID, CharID, pQuest, pDBPCItem);
	if(!uiResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_SD_ACCEPT2() -- if(!uiResult)\n");
		SC_ERROR(szError);
		sprintf(szError, "    InstanceID = %d, UserID = %d, CharID = %d, iItemCnt = %d\n", InstanceID, UserID, CharID, iItemCnt);
		SC_ERROR(szError);
	}

	SendPacket_QUEST_DS_ACCEPT2(InstanceID, uiResult, pQuest, iItemCnt, pDBPCItem, byAcceptType);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.22 dhpark
// Note		: 퀘스트 수락 결과(From DB)
//			: *** 주의 *** DB에서 결과가 왔을때 성공이면 내부에서 실패가 있어서는 안됩니다.(치명적에러)
// Update	: 2007.10.01 dhpark
// Note		: 퀘스틑타입추가. 클라이언트용 데이터
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_QUEST_DS_ACCEPT2(CPC* pPC, UINT8 uiResult, QUEST* pQuest, int iItemCnt, DBPCItem* pDBPCItem, UINT8 byAcceptType)
{
	// 블록상태를 해제합니다.
	pPC->UnsetBlock();

	if(!uiResult) // 실패
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_DS_ACCEPT2() -- if(!uiResult) *** Fatal Error ***\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_ACCEPT2(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 퀘스트정보
	QUESTINFO* pQuestInfo = GetQuestInfoList()->Find(pQuest->uiQuestID);
	if(!pQuestInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_DS_ACCEPT2() -- if(!pQuestInfo) *** Fatal Error ***\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_ACCEPT2(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 진행중인 퀘스트인지 검사
	QUEST* pPCQuest = pPC->GetQuestList()->Find(pQuest->uiQuestID);
	if(pPCQuest)
	{
		if(QUEST_STATUS_ACTIVE == pPCQuest->uiStatus)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_QUEST_DS_ACCEPT2() -- if(QUEST_STATUS_ACTIVE == pPCQuest->uiStatus) *** Fatal Error ***\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID);
			SC_ERROR(szError);
		
			SendPacket_QUEST_SC_ACCEPT2(pPC, DEFAULT_ERROR_ID, NULL);
			return;
		}
	}
	
	// 이펙트실행.
	if(!Effect(pPC, pPC, pQuestInfo->iTotalCnt_Acquisition_EffectID, pQuestInfo->arrAcquisition_EffectID, 0,1))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_DS_ACCEPT2() -- if(!Effect()) *** Fatal Error ***\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID);
		SC_ERROR(szError);
		
		// *** 주위 : 실패해도 나머지를 진행시켜야만 아이템이 겹치거나 아이템복사가 일어나는것을 방지합니다.
		//SendPacket_QUEST_SC_ACCEPT2(pPC, DEFAULT_ERROR_ID, NULL);
		//return;
	}

	// 퀘스트의 시작여부를 로그로 남김
	CPCMain::Log_Char_Etc(pPC,COSPPacket4Log::LOG_CHAR_ETC::Q_START,NULL,pQuest->uiQuestID);

	// 미션 추가
	MISSION* pMission = NULL;
	for(int i=0; i<QUEST_MAX_MISSION; i++)
	{
		if(MISSION_TYPE_NULL == pQuestInfo->arrMission[i].uiType || 0 >= pQuestInfo->arrMission[i].uiID) continue;
		pMission = new MISSION;
		pMission->uiMissionType = pQuestInfo->arrMission[i].uiType;
		pMission->uiValueID = pQuestInfo->arrMission[i].uiID;
		pMission->iFinishValue = pQuestInfo->arrMission[i].iCount;
		pMission->iCurValue = 0;

		if(!pPC->GetMissionList()->Add(pMission->uiMissionType, pMission->uiValueID, pMission))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_QUEST_DS_ACCEPT2() -- if(!pPC->GetMissionList()->Add()) *** Fatal Error ***\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID);
			SC_ERROR(szError);
			sprintf(szError, "    uiMissionType = %d, uiValueID = %d, iFinishValue = %d, iCurValue = %d\n", pMission->uiMissionType, pMission->uiValueID, pMission->iFinishValue, pMission->iCurValue);
			SC_ERROR(szError);
			delete pMission;
		
			// *** 주위 : 실패해도 나머지를 진행시켜야만 아이템이 겹치거나 아이템복사가 일어나는것을 방지합니다.
			//SendPacket_QUEST_SC_ACCEPT2(pPC, DEFAULT_ERROR_ID, NULL);
			//return;
		}
		else
		{
			SendPacket_MISSION_SD_INSERT(pPC, pMission);
		}
	}

	// 퀘스트 생성. 신규퀘스트인 경우 메모리에 생성하고 DB에서 결과를 받아서 실패면 제거해야합니다. 기존퀘스트면 업데이트 ^^
	if(!pPCQuest)
	{
		pPCQuest = new QUEST;
		*pPCQuest = *pQuest;
		if(!pPC->GetQuestList()->Add(pPCQuest->uiQuestID, pPCQuest))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_QUEST_DS_ACCEPT2() -- if(!pPC->GetQuestList()->Add()) *** Fatal Error ***\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID);
			SC_ERROR(szError);
			sprintf(szError, "    uiQuestID = %d, iFinishCnt = %d, uiStatus = %d\n", pPCQuest->uiQuestID, pPCQuest->iFinishCnt, pPCQuest->uiStatus);
			SC_ERROR(szError);
			delete pPCQuest;
		
			// *** 주위 : 실패해도 나머지를 진행시켜야만 아이템이 겹치거나 아이템복사가 일어나는것을 방지합니다.
			//SendPacket_QUEST_SC_ACCEPT2(pPC, DEFAULT_ERROR_ID, NULL);
			//return;
		}
	}
	else
	{
		*pPCQuest = *pQuest;
	}

	// 퀘스트 아이템 처리
	if(0 < iItemCnt)
	{
		CONTAINER_ITEM_LIST stlItemList;
		CONTAINER_ITEM arrContainerItem[QUEST_MAX_ACQUISITION_ITEM];
		ZeroMemory(arrContainerItem, sizeof(CONTAINER_ITEM)*QUEST_MAX_ACQUISITION_ITEM);
		for(int i=0; i<iItemCnt; i++)
		{
			CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pDBPCItem[i].ItemData.iItemID);
			if(pItemInfo)
			{
				int iCreateCount = pDBPCItem[i].ItemData.iStackCount;

				CItem *pItem = pPC->GetItem((CONTAINER_TYPE)pDBPCItem[i].ContainerInfo.ContainerType, (UINT8)pDBPCItem[i].ContainerInfo.SlotIndex);
				if(pItem)
				{
					// 갱신.
					if(pItem->GetItemNo() == pDBPCItem[i].ItemData.iItemNo)
					{	
						iCreateCount = iCreateCount - pItem->GetStackNow();
					}
				}
				//CPCMain::LoggingCreateItem(pPC, pDBPCItem[i].ItemData, ITEM_CREATE_TYPE_QUEST ,iCreateCount);
				Logging_Item(pPC, &pDBPCItem[i].ItemData, COSPPacket4Log::LOGTYPE_ITEM::GET_BY_QUEST ,iCreateCount);
			}

			
			if(!pPC->SetItemInfo(&pDBPCItem[i]))
			{
				char szError[512] = {0,};
				sprintf(szError, "Proc_QUEST_DS_ACCEPT2() -- if(!pPC->SetItemInfo()) *** Fatal Error ***\n");
				SC_ERROR(szError);
				sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID);
				SC_ERROR(szError);
				sprintf(szError, "    iItemNo = %I64d, ContainerType = %d, SlotIndex = %d, iItemID = %d, iStackCount = %d, iRare = %d\n", pDBPCItem[i].ItemData.iItemNo, pDBPCItem[i].ContainerInfo.ContainerType, pDBPCItem[i].ContainerInfo.SlotIndex, pDBPCItem[i].ItemData.iItemID, pDBPCItem[i].ItemData.iStackCount, pDBPCItem[i].ItemData.iRare);
				SC_ERROR(szError);
		
				// *** 주위 : 실패해도 나머지를 진행시켜야만 아이템이 겹치거나 아이템복사가 일어나는것을 방지합니다.
				//SendPacket_QUEST_SC_ACCEPT2(pPC, DEFAULT_ERROR_ID, NULL);
				//return;
			}
			if(!pPC->MakeContainerItem((CONTAINER_TYPE)pDBPCItem[i].ContainerInfo.ContainerType, (SLOT_INDEX)pDBPCItem[i].ContainerInfo.SlotIndex, &arrContainerItem[i]))
			{
				char szError[512] = {0,};
				sprintf(szError, "Proc_QUEST_DS_ACCEPT2() -- if(!pPC->MakeContainerItem()) *** Fatal Error ***\n");
				SC_ERROR(szError);
				sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID);
				SC_ERROR(szError);
				sprintf(szError, "    iItemNo = %I64d, ContainerType = %d, SlotIndex = %d, iItemID = %d, iStackCount = %d, iRare = %d\n", pDBPCItem[i].ItemData.iItemNo, pDBPCItem[i].ContainerInfo.ContainerType, pDBPCItem[i].ContainerInfo.SlotIndex, pDBPCItem[i].ItemData.iItemID, pDBPCItem[i].ItemData.iStackCount, pDBPCItem[i].ItemData.iRare);
				SC_ERROR(szError);
		
				// *** 주위 : 실패해도 나머지를 진행시켜야만 아이템이 겹치거나 아이템복사가 일어나는것을 방지합니다.
				//SendPacket_QUEST_SC_ACCEPT2(pPC, DEFAULT_ERROR_ID, NULL);
				//return;
			}
			stlItemList.push_back(arrContainerItem[i]);
		}
		// 보상 아이템 리스트를 송신. ITEM_SC_CONTAINER_INFOS 사용
		SendPacket_CONTAINER_INFOS(pPC, &stlItemList);
	}

	SendPacket_QUEST_SC_ACCEPT2(pPC, 0, pQuest, byAcceptType);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.02 dhpark
// Note		: 퀘스트 포기
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_QUEST_CS_CANCEL(CPC* pPC, UINT32 uiQuestID)
{
	// 상태 검사
	if(!pPC->CheckDoing(DOING_PLAY | DOING_RCVTRADE | DOING_RCVINVITE_CHATROOM))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_CANCEL() -- if(!pPC->CheckDoing(DOING_PLAY | DOING_RCVTRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 블록중인지 검사
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_CANCEL() -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 죽었는지 검사
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_CANCEL() -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 퀘스트정보 검사
	QUESTINFO* pQuestInfo = GetQuestInfoList()->Find(uiQuestID);
	if(!pQuestInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_CANCEL() -- if(!pQuestInfo)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID);
		SC_ERROR(szError);
		return;
	}
	
	// 퀘스트정보 검사
	QUEST* pQuest = pPC->GetQuestList()->Find(uiQuestID);
	if(!pQuest)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_CANCEL() -- if(!pQuest)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID);
		SC_ERROR(szError);
		return;
	}

	// 퀘스트상태 검사
	if(QUEST_STATUS_ACTIVE != pQuest->uiStatus)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_CANCEL() -- if(QUEST_STATUS_ACTIVE != pQuest->uiStatus)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID);
		SC_ERROR(szError);
		return;
	}

	// 퀘스트의 포기여부를 로그로 남김
	CPCMain::Log_Char_Etc(pPC,COSPPacket4Log::LOG_CHAR_ETC::Q_GIVEUP,NULL,pQuest->uiQuestID);


	// 수락할때 받은 이펙트 삭제
	//for(int i=0; i<pQuestInfo->iTotalCnt_Acquisition_EffectID; i++)
	//{
	//	RemoveEffectByEffectID(pPC, pQuestInfo->arrAcquisition_EffectID[i]);
	//}
	RemoveEffectByEffectID(pPC, pQuestInfo->iTotalCnt_Acquisition_EffectID ,pQuestInfo->arrAcquisition_EffectID);

	// 미션 삭제
	MISSION stMission = {0,};
	for(int i=0; i<QUEST_MAX_MISSION; i++)
	{
		stMission.uiMissionType = pQuestInfo->arrMission[i].uiType;
		stMission.uiValueID = pQuestInfo->arrMission[i].uiID;
		stMission.iFinishValue = pQuestInfo->arrMission[i].iCount;
		stMission.iCurValue = 0;

		if(MISSION_TYPE_NULL == stMission.uiMissionType || 0 >= stMission.uiValueID) continue;
		pPC->GetMissionList()->Delete(stMission.uiMissionType, stMission.uiValueID);

		SendPacket_MISSION_SD_DELETE(pPC, &stMission);
	}

	// 패킷용 퀘스트 정보 복사
	QUEST stQuest = *pQuest;
	stQuest.uiStatus = QUEST_STATUS_FINISH;

	// 실제 퀘스트 삭제 OR 수정
	if(0 < pQuest->iFinishCnt) // 수정
	{
		pQuest->uiStatus = QUEST_STATUS_FINISH;
	}
	else // 삭제
	{
		pPC->GetQuestList()->Delete(uiQuestID);
		pQuest = NULL;
	}

	SendPacket_QUEST_SD_CANCEL(pPC, &stQuest); // Send To DB
	SendPacket_QUEST_SC_CANCEL(pPC, uiQuestID); // Send To Client
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.23 dhpark
// Note		: 퀘스트 수락(DB)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_QUEST_SD_CANCEL(CHARID CharID, QUEST* pQuest)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_SD_CANCEL() -- if(!pGameDB)\n");
		SC_ERROR(szError);
		assert(pGameDB);
		return;
	}

	UINT8 uiResult = pGameDB->Ex_Quest_Cancel(CharID, pQuest);
	if(!uiResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_SD_CANCEL() -- if(!uiResult)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d\n", CharID);
		SC_ERROR(szError);
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.02 dhpark
// Note		: 퀘스트 완료
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_QUEST_CS_FINISH(CPC* pPC, int iNpcID, UINT32 uiQuestID, UINT8 byRank, UINT8 byReward)
{
	// 상태 검사
	if(!pPC->CheckDoing(DOING_CUTIN))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_FINISH() -- if(!pPC->CheckDoing(DOING_CUTIN))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_FINISH(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 블록중인지 검사
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_FINISH() -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_FINISH(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 죽었는지 검사
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_FINISH() -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_FINISH(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 퀘스트정보 검사
	QUESTINFO* pQuestInfo = GetQuestInfoList()->Find(uiQuestID);
	if(!pQuestInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_FINISH() -- if(!pQuestInfo)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_FINISH(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// NPC 유효성검사
	CNPC *pNpc = GetNPCMgr()->GetNPCInfo(iNpcID);
	if(!pNpc)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_FINISH() -- if(!pNpc)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, iNpcID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID, iNpcID);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_FINISH(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 퀘스트완료NPC인지 검사
	if(pQuestInfo->iComplete_NPCID != iNpcID)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_FINISH() -- if(pQuestInfo->iComplete_NPCID != iNpcID)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, iNpcID = %d, iComplete_NPCID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID, iNpcID, pQuestInfo->iComplete_NPCID);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_FINISH(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// NPC와의 거리검사. ** 주의 : 현재는 NPC거래와 동일한 거리를 사용합니다. 나중에 바꿔야지... 언제쯤일지는... 잘...
	if(!pNpc->CheckPosition((UINT16)pPC->GetMapGroupID(), (UINT16)pPC->GetStageID(), pPC->GetPosX(), pPC->GetPosY(), DISTANCE2_WHEN_NPC_TRADE))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_FINISH() -- if(!pNpc->CheckPosition())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, iNpcID = %d, PC StageID = %d, PC MapGroupID = %d, PC X = %f, PC Y = %f\n", pPC->GetName(), pPC->GetCharID(), uiQuestID, iNpcID, pPC->GetStageID(), pPC->GetMapGroupID(), pPC->GetPosX(), pPC->GetPosY());
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_FINISH(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 퀘스트정보 검사
	QUEST* pQuest = pPC->GetQuestList()->Find(uiQuestID);
	if(!pQuest)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_FINISH() -- if(!pQuest)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_FINISH(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 진행중인 퀘스트인지 검사
	if(QUEST_STATUS_ACTIVE != pQuest->uiStatus)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_FINISH() -- if(QUEST_STATUS_ACTIVE != pQuest->uiStatus)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_FINISH(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 미션완료여부 검사
	for(int i=0; i<QUEST_MAX_MISSION; i++)
	{
		if(MISSION_TYPE_NULL == pQuestInfo->arrMission[i].uiType || 0 >= pQuestInfo->arrMission[i].uiID) continue;
		if(MISSION_TYPE_ITEM == pQuestInfo->arrMission[i].uiType)
		{
			// 아이템인 경우는 완료시에만 검사
			if(!CheckHaveItemForMission(pPC, pQuestInfo->arrMission[i].uiID, (UINT8)pQuestInfo->arrMission[i].iCount))
			{
				char szError[512] = {0,};
				sprintf(szError, "Proc_QUEST_CS_FINISH() -- if(!CheckHaveItemForMission())\n");
				SC_ERROR(szError);
				sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, uiMissionType = %d, uiValueID = %d, iFinishCnt = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID, pQuestInfo->arrMission[i].uiType, pQuestInfo->arrMission[i].uiID, pQuestInfo->arrMission[i].iCount);
				SC_ERROR(szError);
		
				SendPacket_QUEST_SC_FINISH(pPC, DEFAULT_ERROR_ID, NULL);
				return;
			}
		}
		else
		{
			if(!pPC->GetMissionList()->CheckComplete(pQuestInfo->arrMission[i].uiType, pQuestInfo->arrMission[i].uiID))
			{
				char szError[512] = {0,};
				sprintf(szError, "Proc_QUEST_CS_FINISH() -- if(!pPC->GetMissionList()->CheckComplete())\n");
				SC_ERROR(szError);
				sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, uiMissionType = %d, uiValueID = %d, iFinishCnt = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID, pQuestInfo->arrMission[i].uiType, pQuestInfo->arrMission[i].uiID, pQuestInfo->arrMission[i].iCount);
				SC_ERROR(szError);
		
				SendPacket_QUEST_SC_FINISH(pPC, DEFAULT_ERROR_ID, NULL);
				return;
			}
		}
	}

	// 삭제아이템의 DB정보를 세팅합니다. 아이템검사, 슬롯검사
	int iDBPCDelItemCnt = 0;
	DBPCItem arrDBPCDelItem[QUEST_MAX_CONSUMPTION_ITEM*QUEST_MAX_DIVIDE_ITEM]; // 아이템이 나누어졌을때를 대비해서 최대값으로 설정합니다.
	ZeroMemory(arrDBPCDelItem, sizeof(DBPCItem)*QUEST_MAX_CONSUMPTION_ITEM*QUEST_MAX_DIVIDE_ITEM);
	if(!MakeConsumptionItemForQuest(pPC, pQuestInfo, &iDBPCDelItemCnt, arrDBPCDelItem))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_FINISH() -- if(!MakeConsumptionItemForQuest())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_FINISH(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// byRank 검사
	if((QUEST_MAX_RANK <= byRank) || (QUEST_MAX_REWARD <= byReward))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_FINISH() -- if((QUEST_MAX_RANK <= byRank) || (QUEST_MAX_REWARD <= byReward)) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, byRank = %d, byReward = %d \n", pPC->GetName(), pPC->GetCharID(), uiQuestID, byRank, byReward);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_FINISH(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 2006.06.14 dhpark 보상시스템변경에 따른 추가
	INT64 iExp = 0;
	INT64 iEly = 0;
	int iFame = 0;
	int iRewardID = 0;

	int iDBPCItemCnt = 0;
	DBPCItem arrDBPCItem[QUESTREWARD_MAX_ITEM];
	ZeroMemory(arrDBPCItem, sizeof(DBPCItem)*QUESTREWARD_MAX_ITEM);
	if(!MakeReward(pPC, pQuestInfo, byRank, byReward, &iRewardID, &iExp, &iEly, &iFame, &iDBPCItemCnt, arrDBPCItem))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_FINISH() -- if(!MakeReward())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_FINISH(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 블록상태를 설정합니다.
	pPC->SetBlock();

	// DB저장용 퀘스트 정보 생성
	QUEST stQuest = *pQuest;
	stQuest.iFinishCnt++;
	stQuest.uiStatus = QUEST_STATUS_FINISH;

	// 퀘스트와 아이템을 DB에 생성합니다. 결과를 기다려야합니다.
	SendPacket_QUEST_SD_FINISH(pPC, &stQuest, iDBPCDelItemCnt, arrDBPCDelItem, iRewardID, iExp, iEly, iFame, iDBPCItemCnt, arrDBPCItem);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.23 dhpark
// Note		: 퀘스트 완료(DB)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_QUEST_SD_FINISH(INSTANCE_ID InstanceID, USERID UserID, CHARID CharID, QUEST* pQuest, int iDBPCDelItemCnt, DBPCItem* pDBPCDelItem, int iRewardID, INT64 iExp, INT64 iEly, int iFame, int iItemCnt, DBPCItem* pDBPCItem)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_SD_FINISH() -- if(!pGameDB)\n");
		SC_ERROR(szError);
		assert(pGameDB);
		return;
	}

	UINT8 uiResult = pGameDB->Ex_Quest_Finish(UserID, CharID, pQuest, pDBPCDelItem, iExp, iEly, (UINT16)iFame, pDBPCItem);
	if(!uiResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_SD_FINISH() -- if(!uiResult)\n");
		SC_ERROR(szError);
		sprintf(szError, "    InstanceID = %d, UserID = %d, CharID = %d, iDBPCDelItemCnt = %d, iItemCnt = %d\n", InstanceID, UserID, CharID, iDBPCDelItemCnt, iItemCnt);
		SC_ERROR(szError);
	}

	SendPacket_QUEST_DS_FINISH(InstanceID, uiResult, pQuest, iDBPCDelItemCnt, pDBPCDelItem, iRewardID, iItemCnt, pDBPCItem);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.23 dhpark
// Note		: 퀘스트 완료 결과(From DB)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_QUEST_DS_FINISH(CPC* pPC, UINT8 uiResult, QUEST* pQuest, int iDBPCDelItemCnt, DBPCItem* pDBPCDelItem, int iRewardID, int iItemCnt, DBPCItem* pDBPCItem)
{
	// 블록상태를 해제합니다.
	pPC->UnsetBlock();

	if(!uiResult) // 실패
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_DS_FINISH() -- if(!uiResult) *** Fatal Error ***\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_FINISH(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 퀘스트정보 검사
	QUESTINFO* pQuestInfo = GetQuestInfoList()->Find(pQuest->uiQuestID);
	if(!pQuestInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_DS_FINISH() -- if(!pQuestInfo) *** Fatal Error ***\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_FINISH(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 퀘스트정보 검사
	QUEST* pPCQuest = pPC->GetQuestList()->Find(pQuest->uiQuestID);
	if(!pPCQuest)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_DS_FINISH() -- if(!pPCQuest) *** Fatal Error ***\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_FINISH(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}
	
	// 진행중인 퀘스트인지 검사
	if(QUEST_STATUS_ACTIVE != pPCQuest->uiStatus)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_DS_FINISH() -- if(QUEST_STATUS_ACTIVE != pPCQuest->uiStatus) *** Fatal Error ***\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_FINISH(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 보상아이디로 다시 보상을 얻어온 후 메모리상의 데이터를 변경합니다.
	QUESTREWARDINFO* pQuestRewardInfo = GetQuestRewardInfoList()->Find(iRewardID);
	if(!pQuestRewardInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_DS_FINISH() -- if(!pQuestRewardInfo) *** Fatal Error ***\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, iRewardID = %d \n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID, iRewardID);
		SC_ERROR(szError);
		
		SendPacket_QUEST_SC_FINISH(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 보상 경험치, 돈, 명성치
	AddExp(pPC, pQuestRewardInfo->iExp);
	AddMoney(pPC, pQuestRewardInfo->iEly);
	AddFame(pPC, pQuestRewardInfo->iFame);
	
	// 2007.09.03 dhpark 길드포인트보상 - 길드원인경우만 보상. 기존퀘스트완료와 별도로 처리합니다.
	pPC->AddGPoint(pQuestRewardInfo->iGPoint);

	// 퀘스트의 성공여부를 로그로 남김
	CPCMain::Log_Char_Etc(pPC,COSPPacket4Log::LOG_CHAR_ETC::Q_SUCCESS,NULL,pPCQuest->uiQuestID);

	// 이펙트실행.
	if(!Effect(pPC, pPC, pQuestRewardInfo->iTotalCnt_EffectID, pQuestRewardInfo->arrEffectID, 0, 1))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_DS_FINISH() -- if(!Effect()) *** Fatal Error ***\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, iRewardID = %d \n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID, iRewardID);
		SC_ERROR(szError);
		
		// *** 주위 : 실패해도 나머지를 진행시켜야만 아이템이 겹치거나 아이템복사가 일어나는것을 방지합니다.
		//SendPacket_QUEST_SC_FINISH(pPC, DEFAULT_ERROR_ID, NULL);
		//return;
	}

	// 미션 삭제
	MISSION stMission = {0,};
	for(int i=0; i<QUEST_MAX_MISSION; i++)
	{
		stMission.uiMissionType = pQuestInfo->arrMission[i].uiType;
		stMission.uiValueID = pQuestInfo->arrMission[i].uiID;
		stMission.iFinishValue = pQuestInfo->arrMission[i].iCount;
		stMission.iCurValue = 0;

		if(MISSION_TYPE_NULL == stMission.uiMissionType || 0 >= stMission.uiValueID) continue;
		pPC->GetMissionList()->Delete(stMission.uiMissionType, stMission.uiValueID);

		SendPacket_MISSION_SD_DELETE(pPC, &stMission);
	}

	// 퀘스트 적용
	*pPCQuest = *pQuest;

	if(0 < iDBPCDelItemCnt)
	{
		// 삭제될 아이템을 TRASH_ITEM형으로 변환하여 저장(패킷송신을 위해서)
		TRASH_ITEM arrTrashItem[QUEST_MAX_CONSUMPTION_ITEM*QUEST_MAX_DIVIDE_ITEM];
		ZeroMemory(arrTrashItem, sizeof(TRASH_ITEM)*QUEST_MAX_CONSUMPTION_ITEM*QUEST_MAX_DIVIDE_ITEM);
		if(!MakeTrashItemForQuest(pPC, iDBPCDelItemCnt, pDBPCDelItem, arrTrashItem))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_QUEST_DS_FINISH() -- if(!MakeTrashItemForQuest()) *** Fatal Error ***\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID);
			SC_ERROR(szError);
		
			// *** 주위 : 실패해도 나머지를 진행시켜야만 아이템이 겹치거나 아이템복사가 일어나는것을 방지합니다.
			//SendPacket_QUEST_SC_FINISH(pPC, DEFAULT_ERROR_ID, NULL);
			//return;
		}
		// 삭제 아이템 처리. 삭제는 TRASH_ITEM형을 사용합니다.
		for(int i=0; i<iDBPCDelItemCnt; i++)
		{
			if(0 >= pPC->TrashItem(arrTrashItem[i].iContainerSlot.ContainerType, arrTrashItem[i].iContainerSlot.SlotIndex, arrTrashItem[i].iCount))
			{
				char szError[512] = {0,};
				sprintf(szError, "Proc_QUEST_DS_FINISH() -- if(0 >= pPC->TrashItem()) *** Fatal Error ***\n");
				SC_ERROR(szError);
				sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID);
				SC_ERROR(szError);
		
				// *** 주위 : 실패해도 나머지를 진행시켜야만 아이템이 겹치거나 아이템복사가 일어나는것을 방지합니다.
				//SendPacket_QUEST_SC_FINISH(pPC, DEFAULT_ERROR_ID, NULL);
				//return;
			}
			//20080704 mijin
			//퀘스트에 캐쉬아이템 소모 할수있도록 변경되면서 로그남김
			//일반아이템은 로그 남길필요없다함(운영팀) -> 남겨달라고 다시 요청 (20080716)
			else
			{
				CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pDBPCDelItem[i].ItemData.iItemID);
				if(pItemInfo)
				{
					if(pItemInfo->m_bCash)
					{
						Logging_CashItem(pPC, &pDBPCDelItem[i].ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE_QUEST, arrTrashItem[i].iCount, 0, 0, NULL);
					}
					else
					{
						Logging_Item(pPC, &pDBPCDelItem[i].ItemData, COSPPacket4Log::LOGTYPE_ITEM::USE_QUEST ,arrTrashItem[i].iCount);
					}
				}

			}
		}
		// 삭제 아이템 리스트를 송신. ITEM_SC_TRASH 사용
		SendPacket_TRASH(pPC, (UINT8)iDBPCDelItemCnt, arrTrashItem);
	}

	// 보상 아이템 처리
	if(0 < iItemCnt)
	{
		CONTAINER_ITEM_LIST stlItemList;
		CONTAINER_ITEM arrContainerItem[QUESTREWARD_MAX_ITEM];
		ZeroMemory(arrContainerItem, sizeof(CONTAINER_ITEM)*QUESTREWARD_MAX_ITEM);
		for(int i=0; i<iItemCnt; i++)
		{
			CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pDBPCItem[i].ItemData.iItemID);
			if(pItemInfo)
			{
				int iCreateCount = pDBPCItem[i].ItemData.iStackCount;

				CItem *pItem = pPC->GetItem((CONTAINER_TYPE)pDBPCItem[i].ContainerInfo.ContainerType, (UINT8)pDBPCItem[i].ContainerInfo.SlotIndex);
				if(pItem)
				{
					// 갱신.
					if(pItem->GetItemNo() == pDBPCItem[i].ItemData.iItemNo)
					{	
						iCreateCount = iCreateCount - pItem->GetStackNow();
					}
				}
				
				// 2007.01.29 dhpark 퀘스트보상시에 캐쉬아이템이 포함되기로 정책이 변경되어서 로그를 추가합니다.
				if(pItemInfo->m_bCash)
				{
					Logging_CashItem(pPC, &pDBPCItem[i].ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_GET_BY_QUEST, iCreateCount, 0, 0, NULL);
				}
				else
				{
					//CPCMain::LoggingCreateItem(pPC, pDBPCItem[i].ItemData, ITEM_CREATE_TYPE_QUEST ,iCreateCount);
					Logging_Item(pPC, &pDBPCItem[i].ItemData, COSPPacket4Log::LOGTYPE_ITEM::GET_BY_QUEST ,iCreateCount);
				}
			}

			if(!pPC->SetItemInfo(&pDBPCItem[i]))
			{
				char szError[512] = {0,};
				sprintf(szError, "Proc_QUEST_DS_FINISH() -- if(!pPC->SetItemInfo()) *** Fatal Error ***\n");
				SC_ERROR(szError);
				sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID);
				SC_ERROR(szError);
				sprintf(szError, "    iItemNo = %I64d, ContainerType = %d, SlotIndex = %d, iItemID = %d, iStackCount = %d, iRare = %d\n", pDBPCItem[i].ItemData.iItemNo, pDBPCItem[i].ContainerInfo.ContainerType, pDBPCItem[i].ContainerInfo.SlotIndex, pDBPCItem[i].ItemData.iItemID, pDBPCItem[i].ItemData.iStackCount, pDBPCItem[i].ItemData.iRare);
				SC_ERROR(szError);
		
				// *** 주위 : 실패해도 나머지를 진행시켜야만 아이템이 겹치거나 아이템복사가 일어나는것을 방지합니다.
				//SendPacket_QUEST_SC_FINISH(pPC, DEFAULT_ERROR_ID, NULL);
				//return;
			}
			if(!pPC->MakeContainerItem((CONTAINER_TYPE)pDBPCItem[i].ContainerInfo.ContainerType, (SLOT_INDEX)pDBPCItem[i].ContainerInfo.SlotIndex, &arrContainerItem[i]))
			{
				char szError[512] = {0,};
				sprintf(szError, "Proc_QUEST_DS_FINISH() -- if(!pPC->MakeContainerItem()) *** Fatal Error ***\n");
				SC_ERROR(szError);
				sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuest->uiQuestID);
				SC_ERROR(szError);
				sprintf(szError, "    iItemNo = %I64d, ContainerType = %d, SlotIndex = %d, iItemID = %d, iStackCount = %d, iRare = %d\n", pDBPCItem[i].ItemData.iItemNo, pDBPCItem[i].ContainerInfo.ContainerType, pDBPCItem[i].ContainerInfo.SlotIndex, pDBPCItem[i].ItemData.iItemID, pDBPCItem[i].ItemData.iStackCount, pDBPCItem[i].ItemData.iRare);
				SC_ERROR(szError);
		
				// *** 주위 : 실패해도 나머지를 진행시켜야만 아이템이 겹치거나 아이템복사가 일어나는것을 방지합니다.
				//SendPacket_QUEST_SC_FINISH(pPC, DEFAULT_ERROR_ID, NULL);
				//return;
			}
			stlItemList.push_back(arrContainerItem[i]);
		}
		// 보상 아이템 리스트를 송신. ITEM_SC_CONTAINER_INFOS 사용
		SendPacket_CONTAINER_INFOS(pPC, &stlItemList);
	}

	SendPacket_QUEST_SC_FINISH(pPC, 0, pQuest);
}


////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.09.18 dhpark
// Note		: 퀘스트 공유
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_QUEST_CS_SHARE(CPC* pPC, UINT32 uiQuestID)
{
	// 상태 검사
	if(!pPC->CheckDoing(DOING_PLAY | DOING_RCVTRADE | DOING_RCVINVITE_CHATROOM))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_SHARE() -- if(!pPC->CheckDoing(DOING_PLAY | DOING_RCVTRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 블록중인지 검사
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_SHARE() -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 죽었는지 검사
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_SHARE() -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 퀘스트정보 검사
	QUESTINFO* pQuestInfo = GetQuestInfoList()->Find(uiQuestID);
	if(!pQuestInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_SHARE() -- if(!pQuestInfo)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID);
		SC_ERROR(szError);
		return;
	}

	// 공유 가능여부 검사
	if(!CheckQuestAcceptType(pQuestInfo, (UINT8)QUEST_ACCEPTTYPE_SHARE))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_SHARE() -- if(!CheckQuestAcceptType())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID);
		SC_ERROR(szError);
		return;
	}
	
	// 퀘스트정보 검사
	QUEST* pQuest = pPC->GetQuestList()->Find(uiQuestID);
	if(!pQuest)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_SHARE() -- if(!pQuest)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID);
		SC_ERROR(szError);
		return;
	}

	// 퀘스트상태 검사
	if(QUEST_STATUS_ACTIVE != pQuest->uiStatus)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_SHARE() -- if(QUEST_STATUS_ACTIVE != pQuest->uiStatus)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID);
		SC_ERROR(szError);
		return;
	}

	char szRcvCharName[LEN_NAME+1];
	memset(szRcvCharName, 0, LEN_NAME+1);

	// 팀 검사
	CTeam* pTeam = GetTeamMgr()->Find(pPC->GetTeamID());
	if(!pTeam)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_SHARE() -- if(!pTeam) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID);
		SC_ERROR(szError);
		return;
	}

	VALID_MEMBER stValid_Member = {0,};
	GetValidMembers(pPC, pTeam, &stValid_Member);

	if(1 == stValid_Member.iCnt) // 자기자신만 유효하면 공유할 팀원이 없다는 메세지 송신
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_QUEST_CS_SHARE() -- if(!pTeam) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID);
		SC_ERROR(szError);

		// 공유가능한 캐릭터가 주위에 없습니다.
		SendPacket_QUEST_SC_SHARE(pPC, 6002002, szRcvCharName);
		return;
	}

	for(int i=0; i<stValid_Member.iCnt; i++)
	{
		if(pPC->GetCharID() == stValid_Member.arrCharID[i]) continue; // 자기자신 제외

		CPC* pTeamPC = GetPCMgr()->FindByCharID(stValid_Member.arrCharID[i]);
		CLTAutoPtr<CPC> apTeamPC(pTeamPC);
		if(!pTeamPC) continue;

		strcpy(szRcvCharName, pTeamPC->GetName());
		szRcvCharName[LEN_NAME] = '\0';

		// 상태 검사
		if(!pTeamPC->CheckDoing(DOING_PLAY))
		{
			SendPacket_QUEST_SC_SHARE(pPC, 6002014, szRcvCharName);
			continue;
		}

		// 블록중인지 검사
		if(pTeamPC->IsBlock())
		{
			SendPacket_QUEST_SC_SHARE(pPC, 6002014, szRcvCharName);
			continue;
		}

		// 죽었는지 검사
		if(pTeamPC->IsDead())
		{
			SendPacket_QUEST_SC_SHARE(pPC, 6002014, szRcvCharName);
			continue;
		}

		// 진행중인 퀘스트의 최대값 검사
		if(QUEST_MAX_ACTIVE <= pTeamPC->GetQuestList()->GetActiveCount())
		{
			SendPacket_QUEST_SC_SHARE(pPC, 6002011, szRcvCharName);
			continue;
		}
		
		// 이미 진행중인 퀘스트인지 검사
		QUEST* pQuest = pTeamPC->GetQuestList()->Find(uiQuestID);
		if(pQuest)
		{
			if(QUEST_STATUS_ACTIVE == pQuest->uiStatus)
			{
				SendPacket_QUEST_SC_SHARE(pPC, 6002012, szRcvCharName);
				continue;
			}
		}

		// Quest Require 검사
		if(pTeamPC->CheckRequire(pQuestInfo->arrRequire, pQuestInfo->iTotalCnt_Require) < LT_COMMAND_NO_ERR)
		{
			SendPacket_QUEST_SC_SHARE(pPC, 6002013, szRcvCharName);
			continue;
		}

		// 공유 보내기
		SendPacket_QUEST_SC_SHARE_RECV(pTeamPC, uiQuestID, pPC->GetCharID());
	}
}


////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.30 dhpark
// Note		: 아이템미션의 완료여부 검사
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckHaveItemForMission(CPC* pPC, ITEMID ItemID, UINT8 uiStackCount)
{
	return CheckHaveItemInInventory(pPC, ItemID, uiStackCount, QUEST_MAX_DIVIDE_ITEM);
	// 인벤토리 타입만 검사합니다. 장착된것이나, 패션, 팻은 검색하지 않습니다.

	//CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(ItemID);
	//if(!pItemInfo)
	//{
	//	char szError[512] = {0,};
	//	sprintf(szError, "CheckHaveItemForMission() -- if(!pItemInfo)\n");
	//	SC_ERROR(szError);
	//	sprintf(szError, "    CharName = %s[%d], ItemID = %d, uiStackCount = %d\n", pPC->GetName(), pPC->GetCharID(), ItemID, uiStackCount);
	//	SC_ERROR(szError);
	//	return false;
	//}
	//return pPC->CheckHaveItem((UINT8)pItemInfo->m_InventoryType, ItemID, uiStackCount, QUEST_MAX_DIVIDE_ITEM);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.10.04 dhpark
// Note		: 퀘스트아이템의 DB정보를 세팅합니다. 아이템검사, 슬롯검사
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::MakeAcquisitionItemForQuest(CPC* pPC, QUESTINFO* pQuestInfo, int* pItemCnt, DBPCItem* pDBPCItem)
{
	int iItemCnt = 0;
	ITEM arrItem[QUEST_MAX_ACQUISITION_ITEM];
	ZeroMemory(arrItem, sizeof(ITEM)*QUEST_MAX_ACQUISITION_ITEM);

	for(int i=0; i<QUEST_MAX_ACQUISITION_ITEM; i++)
	{
		if(0 >= pQuestInfo->arrAcquisition_Item[i].ItemID) continue;
		CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(pQuestInfo->arrAcquisition_Item[i].ItemID);
		if(!pItemInfo)  continue;
		arrItem[iItemCnt].iItemID = pQuestInfo->arrAcquisition_Item[i].ItemID;
		arrItem[iItemCnt].iStackCount = pQuestInfo->arrAcquisition_Item[i].uiCount;
		arrItem[iItemCnt].iRare = pQuestInfo->arrAcquisition_Item[i].uiRare;
		arrItem[iItemCnt].iOptPoint = pItemInfo->GetOptPoint();
		MakeItemOption(arrItem[iItemCnt].iItemID, arrItem[iItemCnt].iRare, &arrItem[iItemCnt], pItemInfo);
		iItemCnt++;
	}

	// DB데이터 생성. 아이템이 있는 경우만
	if(0 < iItemCnt)
	{
		(*pItemCnt) = pPC->ReserveContainerSlotItem(iItemCnt, arrItem, pDBPCItem);
		if(iItemCnt != (*pItemCnt)) return false;
	}

	return true;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.10.04 dhpark
// Note		: 삭제아이템의 DB정보를 세팅합니다. 아이템검사, 슬롯검사
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::MakeConsumptionItemForQuest(CPC* pPC, QUESTINFO* pQuestInfo, int* pItemCnt, DBPCItem* pDBPCItem)
{
	int iItemCnt = 0;
	ITEM arrItem[QUEST_MAX_CONSUMPTION_ITEM];
	ZeroMemory(arrItem, sizeof(ITEM)*QUEST_MAX_CONSUMPTION_ITEM);

	for(int i=0; i<QUEST_MAX_CONSUMPTION_ITEM; i++)
	{
		if(0 >= pQuestInfo->arrConsumption_Item[i].ItemID) continue;
		arrItem[iItemCnt].iItemID = pQuestInfo->arrConsumption_Item[i].ItemID;
		arrItem[iItemCnt].iStackCount = pQuestInfo->arrConsumption_Item[i].uiCount;
		iItemCnt++;
	}

	// DB데이터 생성. 아이템이 있는 경우만
	if(0 < iItemCnt)
	{
		int iTotalTrashItemCnt = 0;
		CItemInfo* pItemInfo = NULL;
		TRASH_ITEM arrTrashItem[QUEST_MAX_CONSUMPTION_ITEM*QUEST_MAX_DIVIDE_ITEM];
		ZeroMemory(arrTrashItem, sizeof(TRASH_ITEM)*QUEST_MAX_CONSUMPTION_ITEM*QUEST_MAX_DIVIDE_ITEM);
		for(int i=0; i<iItemCnt; i++)
		{
			int iTrashItemCnt = 0;
			pItemInfo = GetItemInfoManager()->GetInfo(arrItem[i].iItemID);
			if(!pItemInfo)
			{
				char szError[512] = {0,};
				sprintf(szError, "MakeConsumptionItemForQuest() -- if(!pItemInfo)\n");
				SC_ERROR(szError);
				sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, iItemID = %d\n", pPC->GetName(), pPC->GetCharID(), pQuestInfo->uiQuestID, arrItem[i].iItemID);
				SC_ERROR(szError);
				return false;
			}
			if(!pPC->MakeHaveItem2TrashItem((UINT8)pItemInfo->m_InventoryType, arrItem[i].iItemID, arrItem[i].iStackCount, &iTrashItemCnt, &arrTrashItem[iTotalTrashItemCnt], QUEST_MAX_DIVIDE_ITEM)) return false;
			iTotalTrashItemCnt += iTrashItemCnt;
		}

		(*pItemCnt) = pPC->MakeContainerSlotItemForTrash(iTotalTrashItemCnt, arrTrashItem, pDBPCItem);
		if(0 >= (*pItemCnt)) return false;
	}

	return true;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.10.04 dhpark
// Note		: 보상아이템의 DB정보를 세팅합니다. 아이템검사, 슬롯검사
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::MakeReward(CPC* pPC, QUESTINFO* pQuestInfo, UINT8 byRank, UINT8 byReward, int* pRewardID, INT64* pExp, INT64* pEly, int* pFame, int* pItemCnt, DBPCItem* pDBPCItem)
{
	// 해당 랭크의 조건검사
	if(pPC->CheckRequire(pQuestInfo->arrRank[byRank].arrRequire, pQuestInfo->arrRank[byRank].iTotalCnt_Require) < LT_COMMAND_NO_ERR)
	{
		char szError[512] = {0,};
		sprintf(szError, "MakeReward() -- if(pPC->CheckRequire(pQuestInfo->arrRank[byRank].arrRequire, pQuestInfo->arrRank[byRank].iTotalCnt_Require) < LT_COMMAND_NO_ERR) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, byRank = %d, byReward = %d \n", pPC->GetName(), pPC->GetCharID(), pQuestInfo->uiQuestID, byRank, byReward);
		SC_ERROR(szError);

		return false;
	}

	// 보상선택
	int iRewardID = 0;
	if(REWARD_TYPE_FIX == pQuestInfo->arrRank[byRank].byRewardType)
	{
		iRewardID = pQuestInfo->arrRank[byRank].arrReward[0].iRewardID;
	}
	else if(REWARD_TYPE_RANDOM == pQuestInfo->arrRank[byRank].byRewardType)
	{
		int iProbability = 0;
		int iSum0 = 0, iSum1 = 0, iSum2 = 0, iTotal = 0;
		
		iSum0 = pQuestInfo->arrRank[byRank].arrReward[0].iProbability;
		iSum1 = iSum0 + pQuestInfo->arrRank[byRank].arrReward[1].iProbability;
		iSum2 = iSum1 + pQuestInfo->arrRank[byRank].arrReward[2].iProbability;
		iTotal = iSum2;

		iProbability = GetRandom(iTotal); // 0부터 iTotal보다 작은값이 나옵니다.
		if(iSum0 > iProbability)
		{
			iRewardID = pQuestInfo->arrRank[byRank].arrReward[0].iRewardID;
		}
		else if(iSum1 > iProbability)
		{
			iRewardID = pQuestInfo->arrRank[byRank].arrReward[1].iRewardID;
		}
		else
		{
			iRewardID = pQuestInfo->arrRank[byRank].arrReward[2].iRewardID;
		}
	}
	else if(REWARD_TYPE_SELECT == pQuestInfo->arrRank[byRank].byRewardType)
	{
		iRewardID = pQuestInfo->arrRank[byRank].arrReward[byReward].iRewardID;
	}
	// 저장
	*pRewardID = iRewardID;

	// 보상검사
	QUESTREWARDINFO* pQuestRewardInfo = GetQuestRewardInfoList()->Find(iRewardID);
	if(!pQuestRewardInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "MakeReward() -- if(!pQuestRewardInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, byRank = %d, byReward = %d, iRewardID = %d \n", pPC->GetName(), pPC->GetCharID(), pQuestInfo->uiQuestID, byRank, byReward, iRewardID);
		SC_ERROR(szError);

		return false;
	}

	// 보상 경험치, 돈, 명성치 검사.
	// 2006.06.20 dhpark 황규석씨와 회의결과 경험치, 돈, 명성치가 맥스값일때도 퀘스트가 완료 되야한다고 결정됨
	INT64 iExp = pQuestRewardInfo->iExp + pPC->GetCurrExp();
	INT64 iEly = pQuestRewardInfo->iEly + pPC->GetMoney();
	int iFame = pQuestRewardInfo->iFame + pPC->GetFame();
	if(GetLevelUpMgr()->GetLimitExp() < iExp) iExp = GetLevelUpMgr()->GetLimitExp();
	if(0 > iExp) iExp = 0;
	if(MAX_MONEY < iEly) iEly = MAX_MONEY;
	if(0 > iEly) iEly = 0;
	if(MAX_FAME < iFame) iFame = MAX_FAME;
	if(0 > iFame) iFame = 0;

	*pExp = iExp;
	*pEly = iEly;
	*pFame = iFame;

	// 보상아이템의 DB정보를 세팅합니다. 아이템검사, 슬롯검사
	int iItemCnt = 0;
	ITEM arrItem[QUESTREWARD_MAX_ITEM];
	ZeroMemory(arrItem, sizeof(ITEM)*QUESTREWARD_MAX_ITEM);

	for(int i=0; i<QUESTREWARD_MAX_ITEM; i++)
	{
		if(0 >= pQuestRewardInfo->arrItem[i].ItemID) continue;
		CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(pQuestRewardInfo->arrItem[i].ItemID);
		if(!pItemInfo)  continue;
		arrItem[iItemCnt].iItemID = pQuestRewardInfo->arrItem[i].ItemID;
		arrItem[iItemCnt].iStackCount = pQuestRewardInfo->arrItem[i].uiCount;
		arrItem[iItemCnt].iRare = pQuestRewardInfo->arrItem[i].uiRare;
		arrItem[iItemCnt].iOptPoint = pItemInfo->GetOptPoint();
		MakeItemOption(arrItem[iItemCnt].iItemID, arrItem[iItemCnt].iRare, &arrItem[iItemCnt], pItemInfo);
		iItemCnt++;
	}

	// DB데이터 생성. 아이템이 있는 경우만
	if(0 < iItemCnt)
	{
		(*pItemCnt) = pPC->ReserveContainerSlotItem(iItemCnt, arrItem, pDBPCItem);
		if(iItemCnt != (*pItemCnt))
		{
			char szError[512] = {0,};
			sprintf(szError, "MakeReward() -- if(iItemCnt != (*pItemCnt)) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiQuestID = %d, byRank = %d, byReward = %d, iRewardID = %d \n", pPC->GetName(), pPC->GetCharID(), pQuestInfo->uiQuestID, byRank, byReward, iRewardID);
			SC_ERROR(szError);
			sprintf(szError, "    iItemCnt = %d, (*pItemCnt) = %d \n", iItemCnt, (*pItemCnt));
			SC_ERROR(szError);

			return false;
		}
	}

	return true;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.10.06 dhpark
// Note		: DBPCItem 배열의 내용으로 TRASH_ITEM 배열을 만듭니다.
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::MakeTrashItemForQuest(CPC* pPC, int iDBPCDelItemCnt, DBPCItem* pDBPCDelItem, TRASH_ITEM * pTrashItem)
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

//////////////////////////////////////////////////////////////////////////
// Create	: 
// Note		: 이벤트 미션 체크
//////////////////////////////////////////////////////////////////////////
void CPCMain::CheckEventMission(CPC *pPC, int iMapEventID)
{
	MISSION* pMission = pPC->GetMissionList()->Find(MISSION_TYPE_EVENT, iMapEventID);
	if(pMission)
	{
		if(pMission->iFinishValue > pMission->iCurValue)
		{
			pMission->iCurValue++;
			SendPacket_MISSION_SD_UPDATE(pPC, pMission);	// Send To DB
			SendPacket_MISSION_SC_UPDATE(pPC, pMission);	// Send To Client
		}
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.06.15 dhpark
// Note		: 기본명성치를 수정합니다.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::AddFame(CPC* pPC, int iFame)
{
	pPC->AddBasicFame(iFame);

	STATUS_CHANGE tStat[2] = {
		{STATUS_FAME_BASE,	pPC->GetBasicFame()},
		{STATUS_FAME,		pPC->GetFame()},
	};
	SendUpdateStat (pPC, 2, tStat,true);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.09.19 dhpark
// Note		: 퀘스트수락타입 검사(1:NPC, 2:공유, 4:아이템, 8:이벤트)
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckQuestAcceptType(QUESTINFO* pQuestInfo, UINT8 byAcceptType)
{
	if(!pQuestInfo) return false;

	return (pQuestInfo->byAcceptType & byAcceptType);
}

void CPCMain::ClearEveryDayQuest(CPC* pPC, int iNpcID)
{
	if (pPC == NULL)
	{
		return;
	}

	CNPC *pNpc = GetNPCMgr()->GetNPCInfo(iNpcID);
	if(!pNpc)
	{
		char szError[512] = {0,};
		sprintf(szError, "ClearEveryDayQuest() -- if(!pNpc)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iNpcID = %d\n", pPC->GetName(), pPC->GetCharID(), iNpcID);
		SC_ERROR(szError);

		return;
	}

	QUESTGROUP* pstGroupInfo = pNpc->GetQuestGroupInfo();
	if (NULL == pstGroupInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "ClearEveryDayQuest() -- if(!pstGroupInfo)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iNpcID = %d\n", pPC->GetName(), pPC->GetCharID(), iNpcID);
		SC_ERROR(szError);
		return;
	}

	for (int i=0; i<QUEST_MAX_GROUP_QUESTID; i++)
	{
		if (pstGroupInfo->arrQuestID[i] == 0)
		{
			break;
		}
		
		UINT32 uiQuestID = pstGroupInfo->arrQuestID[i];

		QUESTINFO* pQuestInfo = GetQuestInfoList()->Find(uiQuestID);
		if(!pQuestInfo)
		{
			char szError[512] = {0,};
			sprintf(szError, "ClearEveryDayQuest() -- if(!pQuestInfo)\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID);
			SC_ERROR(szError);
			return;
		}

		// 퀘스트정보 검사
		QUEST* pQuest = pPC->GetQuestList()->Find(uiQuestID);
		if(!pQuest)
		{
			char szError[512] = {0,};
			sprintf(szError, "ClearEveryDayQuest() -- if(!pQuest)\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiQuestID = %d\n", pPC->GetName(), pPC->GetCharID(), uiQuestID);
			SC_ERROR(szError);
			return;
		}

		// 미션 삭제
		MISSION stMission = {0,};
		for(int i=0; i<QUEST_MAX_MISSION; i++)
		{
			stMission.uiMissionType = pQuestInfo->arrMission[i].uiType;
			stMission.uiValueID = pQuestInfo->arrMission[i].uiID;
			stMission.iFinishValue = pQuestInfo->arrMission[i].iCount;
			stMission.iCurValue = 0;

			if(MISSION_TYPE_NULL == stMission.uiMissionType || 0 >= stMission.uiValueID) continue;
			pPC->GetMissionList()->Delete(stMission.uiMissionType, stMission.uiValueID);

			SendPacket_MISSION_SD_DELETE(pPC, &stMission);
		}

		// 패킷용 퀘스트 정보 복사
		QUEST stQuest = *pQuest;
		stQuest.uiStatus = QUEST_STATUS_MAX;
		stQuest.iFinishCnt = 0;

		// 실제 퀘스트 삭제 OR 수정
		//if(0 < pQuest->iFinishCnt) // 수정
		//{
		//	pQuest->uiStatus = QUEST_STATUS_FINISH;
		//}
		//else // 삭제
		//{
			pPC->GetQuestList()->Delete(uiQuestID);
			pQuest = NULL;
		//}

		SendPacket_QUEST_SD_CANCEL(pPC, &stQuest); // Send To DB
	}

}
