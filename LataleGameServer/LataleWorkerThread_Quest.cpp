#include "stdafx.h"

#include "LataleGameLogicThread.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// 액션형 미션 성공
// MISSION_CS_ACTION,
// UINT32			uiActionID;		// 액션아이디
DEFINE_PACKET_PROC2(MISSION_CS_ACTION,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT32			uiActionID;		// 퀘스트아이디

	GETVALUE(uiActionID);

	CPCMain::Proc_MISSION_CS_ACTION(pPC, uiActionID);
}
DEFINE_PACKET_END()

// 퀘스트 수락
//QUEST_CS_ACCEPT,
// UINT8			byAcceptType;	// 퀘스트 수락 타입(1:NPC, 2:공유, 4:아이템, 8:이벤트)
// INT32			iValue;			// 타입에 따른 검사용아이디(NPC아이디, 공유한 캐릭터DB키, 등등)
// UINT32			uiQuestID;		// 퀘스트아이디
DEFINE_PACKET_PROC2(QUEST_CS_ACCEPT,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);
#ifdef __ADD_QUEST_SHARE
	UINT8			byAcceptType;	// 수락타입
	INT32			iValue;			// 수락타입에 따른 부가정보
	UINT32			uiQuestID;		// 퀘스트아이디

	GETVALUE(byAcceptType);
	GETVALUE(iValue);
	GETVALUE(uiQuestID);

	CPCMain::Proc_QUEST_CS_ACCEPT2(pPC, byAcceptType, iValue, uiQuestID,pPacketMsg);
#else
	int				iNpcID;			// NPC아이디
	UINT32			uiQuestID;		// 퀘스트아이디

	GETVALUE(iNpcID);
	GETVALUE(uiQuestID);

	CPCMain::Proc_QUEST_CS_ACCEPT(pPC, iNpcID, uiQuestID,pPacketMsg);
#endif
}
DEFINE_PACKET_END()

// 퀘스트수락시 DB저장결과
// QUEST_DS_ACCEPT,
// INSTANCE_ID		InstanceID;		// PC의 키
// UINT8			uiResult;		// 성공/실패
// QUEST			stQuest;		// 퀘스트 정보
// int				iItemCnt;		// DB저장용아이템 개수
// DBPCItem			stDBPCItem;		// DB저장용아이템 정보
// DBPCItem			stDBPCItem;		// DB저장용아이템 정보
// DBPCItem			stDBPCItem;		// DB저장용아이템 정보
// ...								// DB저장용아이템 개수만큼
// UINT8			byAcceptType;	// 퀘스트 수락 타입(1:NPC, 2:공유, 4:아이템, 8:이벤트)
DEFINE_PACKET_PROC(QUEST_DS_ACCEPT)
{
	INSTANCE_ID		InstanceID = 0;
	UINT8			uiResult;
	QUEST			stQuest;
	int				iItemCnt;
	DBPCItem		arrDBPCItem[QUEST_MAX_ACQUISITION_ITEM];
	UINT8			byAcceptType = 0;	// 퀘스트 수락 타입(1:NPC, 2:공유, 4:아이템, 8:이벤트)

	ZeroMemory(arrDBPCItem, sizeof(DBPCItem)*QUEST_MAX_ACQUISITION_ITEM);

	GETVALUE(InstanceID);
	GETVALUE(uiResult);
	GETDATA(&stQuest, sizeof(QUEST));
	GETVALUE(iItemCnt);
	for(int i=0; i<iItemCnt; i++)
	{
		GETDATA(&arrDBPCItem[i], sizeof(DBPCItem));
	}
#ifdef __ADD_QUEST_SHARE
	GETVALUE(byAcceptType);
#endif

	CPC *pPC = GetPCMgr()->Find(InstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(QUEST_DS_ACCEPT) -- if(!pPC)\n");
		SC_ERROR(szError);
		sprintf(szError, "    InstanceID = %d, uiResult = %d, uiQuestID = %d, iFinishCnt = %d, uiStatus = %d\n", InstanceID, uiResult, stQuest.uiQuestID, stQuest.iFinishCnt, stQuest.uiStatus);
		SC_ERROR(szError);
		return;
	}

#ifdef __ADD_QUEST_SHARE
	CPCMain::Proc_QUEST_DS_ACCEPT2(pPC, uiResult, &stQuest, iItemCnt, arrDBPCItem, byAcceptType);
#else
	CPCMain::Proc_QUEST_DS_ACCEPT(pPC, uiResult, &stQuest, iItemCnt, arrDBPCItem);
#endif
}
DEFINE_PACKET_END()

// 퀘스트 포기
// QUEST_CS_CANCEL,
// UINT32			uiQuestID;		// 퀘스트아이디
DEFINE_PACKET_PROC2(QUEST_CS_CANCEL,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT32			uiQuestID;		// 퀘스트아이디

	GETVALUE(uiQuestID);

	CPCMain::Proc_QUEST_CS_CANCEL(pPC, uiQuestID);
}
DEFINE_PACKET_END()

// 퀘스트 완료
// QUEST_CS_FINISH,
// int				iNpcID;			// NPC아이디
// UINT32			uiQuestID;		// 퀘스트아이디
// UINT8			byRank;			// 0, 1, 2
// UINT8			byReward;		// 선택형일때 유저가 선택한 보상인덱스(0, 1, 2)
DEFINE_PACKET_PROC2(QUEST_CS_FINISH,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	int				iNpcID;			// NPC아이디
	UINT32			uiQuestID;		// 퀘스트아이디
	UINT8			byRank = 0;		// 0, 1, 2
	UINT8			byReward = 0;	// 선택형일때 유저가 선택한 보상인덱스(0, 1, 2)

	GETVALUE(iNpcID);
	GETVALUE(uiQuestID);
	GETVALUE(byRank);
	GETVALUE(byReward);

	CPCMain::Proc_QUEST_CS_FINISH(pPC, iNpcID, uiQuestID, byRank, byReward);
}
DEFINE_PACKET_END()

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
DEFINE_PACKET_PROC(QUEST_DS_FINISH)
{
	INSTANCE_ID		InstanceID = 0;
	UINT8			uiResult;
	QUEST			stQuest;
	int				iDBPCDelItemCnt;
	DBPCItem		arrDBPCDelItem[QUEST_MAX_CONSUMPTION_ITEM*QUEST_MAX_DIVIDE_ITEM];
	int				iRewardID;
	int				iItemCnt;
	DBPCItem		arrDBPCItem[QUESTREWARD_MAX_ITEM];

	ZeroMemory(arrDBPCDelItem, sizeof(DBPCItem)*QUEST_MAX_CONSUMPTION_ITEM*QUEST_MAX_DIVIDE_ITEM);
	ZeroMemory(arrDBPCItem, sizeof(DBPCItem)*QUEST_MAX_ACQUISITION_ITEM);

	GETVALUE(InstanceID);
	GETVALUE(uiResult);
	GETDATA(&stQuest, sizeof(QUEST));
	GETVALUE(iDBPCDelItemCnt);
	for(int i=0; i<iDBPCDelItemCnt; i++)
	{
		GETDATA(&arrDBPCDelItem[i], sizeof(DBPCItem));
	}
	GETVALUE(iRewardID);
	GETVALUE(iItemCnt);
	for(int i=0; i<iItemCnt; i++)
	{
		GETDATA(&arrDBPCItem[i], sizeof(DBPCItem));
	}

	CPC *pPC = GetPCMgr()->Find(InstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(QUEST_DS_FINISH) -- if(!pPC)\n");
		SC_ERROR(szError);
		sprintf(szError, "    InstanceID = %d, uiResult = %d, uiQuestID = %d, iFinishCnt = %d, uiStatus = %d\n", InstanceID, uiResult, stQuest.uiQuestID, stQuest.iFinishCnt, stQuest.uiStatus);
		SC_ERROR(szError);
		return;
	}

	CPCMain::Proc_QUEST_DS_FINISH(pPC, uiResult, &stQuest, iDBPCDelItemCnt, arrDBPCDelItem, iRewardID, iItemCnt, arrDBPCItem);

}
DEFINE_PACKET_END()

// 퀘스트 공유
//QUEST_CS_SHARE,
// UINT32			uiQuestID;		// 퀘스트아이디
DEFINE_PACKET_PROC2(QUEST_CS_SHARE,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT32			uiQuestID;		// 퀘스트아이디

	GETVALUE(uiQuestID);

	CPCMain::Proc_QUEST_CS_SHARE(pPC, uiQuestID);
}
DEFINE_PACKET_END()
