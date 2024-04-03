#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"
#include "pcmain.h"

#include "ConnectorGS2MS.h"
extern CConnectorGS2MS g_Connector2MS;

#include "../LataleGameLogic/IndunInfoList.h"
#include "../LataleGameLogic/IndunManager.h"
#include "../LataleGameLogic/GuildRoom.h"
#include "../LataleGameLogic/GuildIndun.h"
#include "../LataleGameLogic/SoloIndun.h"
#include "../LataleGameLogic/TeamIndun.h"
#include "../LataleGameLogic/EventIndun.h"
#include "../LataleGameLogic/WeddingIndun.h"
#include "../LataleGameLogic/GuildInfoList.h"
#include "../LataleGameLogic/TeamManager.h"
#include "../LataleGameLogic/IndunMissionInfoList.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern WORLD_ID		g_WorldID;
extern SERVER_ID	g_ServerID;
extern int			g_iServerType;

// 인던 입장 요청
//INDUN_GM_IN = PI_SS_INDUN,
// UINT16			wActPCWorldID;						// 요청자의 월드아이디
// UINT16			wActPCServerID;						// 요청자의 서버아이디
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// INDUNIN			stIndunIn;							// 인던입장정보
void CPCMain::SendPacket_INDUN_GM_IN(CPC* pPC, UINT16 wWorldID, UINT16 wServerID, INDUNIN* pIndunIn)
{
	CPacketComposer packet(INDUN_GM_IN);
	packet.PushBack(wWorldID);
	packet.PushBack(wServerID);
	packet.PushBack(pPC->GetID());
	packet.PushBack(pIndunIn, sizeof(INDUNIN));
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 인던입장자 예약 결과
//INDUN_GM_RESERVE,
// UINT16			wActPCServerID;						// 요청자의 서버아이디
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// INDUNIN			stIndunIn;							// 인던입장정보
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디
void CPCMain::SendPacket_INDUN_GM_RESERVE(UINT16 wActPCServerID, INSTANCE_ID ActPCIID, INDUNIN* pIndunIn, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer packet(INDUN_GM_RESERVE);
	packet.PushBack(wActPCServerID);
	packet.PushBack(ActPCIID);
	packet.PushBack(pIndunIn, sizeof(INDUNIN));
	packet.PushBack(ErrorID);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 인던 입장 요청 결과
//INDUN_SC_IN,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디
// UINT32			uiIndunID;							// 인던 인스턴트 아이디
void CPCMain::SendPacket_INDUN_SC_IN(CPC* pPC, GLOBAL_STRING_ID ErrorID, UINT32 uiIndunID, UINT16 wServerID)
{
	CPacketComposer packet(INDUN_SC_IN);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	if(0 == ErrorID) // 성공이면
	{
		packet.PushBack(uiIndunID);
		packet.PushBack(wServerID);

		// (2008-05-29) - hoony
		SendPacket_MGMT_GM_BOOKING(pPC, wServerID);
	}
	SENDPACKET2(pPC, packet);
}

// 인던 퇴장 요청 결과
//INDUN_SC_OUT,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
void CPCMain::SendPacket_INDUN_SC_OUT(CPC* pPC)
{
	CPacketComposer packet(INDUN_SC_OUT);
	packet.PushBack(pPC->GetGUID());
	SENDPACKET2(pPC, packet);
}

// 인던파괴통보
//INDUN_GM_DESTROY,
// UINT32			uiIndunID;							// 인던아이디
void CPCMain::SendPacket_INDUN_GM_DESTROY(UINT32 uiIndunID)
{
	CPacketComposer packet(INDUN_GM_DESTROY);
	packet.PushBack(uiIndunID);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}


// 인던 초기화 요청
//INDUN_GM_INIT,
// UINT16			wActPCServerID;						// 요청자의 서버아이디
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// INT32			iActCharID;							// 요청자의 캐릭터 DB키
// UINT32			uiActTeamID;						// 요청자의 팀아이디
void CPCMain::SendPacket_INDUN_GM_INIT(CPC* pPC)
{
	CPacketComposer packet(INDUN_GM_INIT);
	packet.PushBack((UINT16)g_ServerID);
	packet.PushBack(pPC->GetID());
	packet.PushBack(pPC->GetCharID());
	packet.PushBack(pPC->GetTeamID());
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 인던 초기화 요청 결과
//INDUN_GM_INIT_RECV,
// UINT16			wActPCServerID;						// 요청자의 서버아이디
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// UINT32			uiIndunID;							// 인던아이디
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디
void CPCMain::SendPacket_INDUN_GM_INIT_RECV(UINT16 wActPCServerID, INSTANCE_ID ActPCIID, UINT32 uiIndunID, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer packet(INDUN_GM_INIT_RECV);
	packet.PushBack(wActPCServerID);
	packet.PushBack(ActPCIID);
	packet.PushBack(uiIndunID);
	packet.PushBack(ErrorID);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 인던 초기화 요청 결과. 소유하고 있는 인던이 없으면 uiIndunLDTID이 0입니다.
//INDUN_SC_INIT,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// UINT32			uiIndunLDTID;						// 인던 LDT 아이디
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디
void CPCMain::SendPacket_INDUN_SC_INIT(CPC* pPC, UINT32 uiIndunLDTID, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer packet(INDUN_SC_INIT);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(uiIndunLDTID);
	packet.PushBack(ErrorID);
	SENDPACKET2(pPC, packet);
}




////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.05.11 dhpark
// Note		: 인던입장요청
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_INDUN_CS_IN(CPC *pActPC, UINT32 uiIndunLDTID)
{
	// 상태 검사(Act)
	if(!pActPC->CheckDoing(DOING_PLAY | DOING_CUTIN))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_INDUN_CS_IN() -- if(!pActPC->CheckDoing(DOING_PLAY | DOING_CUTIN))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);

		SendPacket_INDUN_SC_IN(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 블록중인지 검사
	if(pActPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_INDUN_CS_IN() -- if(pActPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->IsBlock());
		SC_ERROR(szError);
		
		SendPacket_INDUN_SC_IN(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 죽었는지 검사
	if(pActPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_INDUN_CS_IN() -- if(pActPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);
		
		SendPacket_INDUN_SC_IN(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 전투중인지 검사(전투중에는 인던입장불가)
	if(pActPC->IsSetCounter(MASK(BATTLE))) 
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_INDUN_CS_IN() -- if(pActPC->IsSetCounter(MASK(BATTLE))) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);
		
		SendPacket_INDUN_SC_IN(pActPC, DEFAULT_ERROR_FAIL_BY_BATTLE);
		return;
	}

	// 인던정보검사
	INDUNINFO* pIndunInfo = GetIndunInfoList()->Find(uiIndunLDTID);
	if(!pIndunInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_INDUN_CS_IN() -- if(!pIndunInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiIndunLDTID = %u \n", pActPC->GetName(), pActPC->GetCharID(), uiIndunLDTID);
		SC_ERROR(szError);

		SendPacket_INDUN_SC_IN(pActPC, DEFAULT_ERROR_ID);
		return;
	}
	
	// Indun Enter Require 검사
	if(pActPC->CheckRequire(pIndunInfo->arrRequire_In, pIndunInfo->iTotalCnt_Require_In) < LT_COMMAND_NO_ERR)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_INDUN_CS_IN() -- if(pActPC->CheckRequire() < LT_COMMAND_NO_ERR) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiIndunLDTID = %u \n", pActPC->GetName(), pActPC->GetCharID(), uiIndunLDTID);
		SC_ERROR(szError);
		
		SendPacket_INDUN_SC_IN(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 길드방 입장요청이면 길드 / 길드정보 검사
	if(INDUN_TYPE_GUILD == pIndunInfo->byType)
	{
		if(0 == pActPC->GetGuild()->iGNum)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_INDUN_CS_IN() -- if(0 == pActPC->GetGuild()->iGNum) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiIndunLDTID = %u \n", pActPC->GetName(), pActPC->GetCharID(), uiIndunLDTID);
			SC_ERROR(szError);
			
			// 27000064	길드에 가입하지 않아서 입장할 수 없습니다. 
			SendPacket_INDUN_SC_IN(pActPC, 27000064);
			return;
		}

		GUILDINFO* pGuildInfo = GetGuildInfoList()->Find(pActPC->GetGuild()->byGType, pActPC->GetGuild()->byGRank);
		if(!pGuildInfo)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_INDUN_CS_IN() -- if(!pGuildInfo) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiIndunLDTID = %u, byGType = %d, byGRank = %d \n", pActPC->GetName(), pActPC->GetCharID(), uiIndunLDTID, pActPC->GetGuild()->byGType, pActPC->GetGuild()->byGRank);
			SC_ERROR(szError);
			
			SendPacket_INDUN_SC_IN(pActPC, DEFAULT_ERROR_ID);
			return;
		}

		if(pGuildInfo->uiIndunLDTID != uiIndunLDTID)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_INDUN_CS_IN() -- if(pGuildInfo->uiIndunLDTID != uiIndunLDTID) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiIndunLDTID = %u, pGuildInfo->uiIndunLDTID = %u \n", pActPC->GetName(), pActPC->GetCharID(), uiIndunLDTID, pGuildInfo->uiIndunLDTID);
			SC_ERROR(szError);
			
			SendPacket_INDUN_SC_IN(pActPC, DEFAULT_ERROR_ID);
			return;
		}
	}
	else if(INDUN_TYPE_GUILDINDUN == pIndunInfo->byType)
	{
		if(0 == pActPC->GetGuild()->iGNum)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_INDUN_CS_IN() -- if(0 == pActPC->GetGuild()->iGNum) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiIndunLDTID = %u \n", pActPC->GetName(), pActPC->GetCharID(), uiIndunLDTID);
			SC_ERROR(szError);
			
			// 27000064	길드에 가입하지 않아서 입장할 수 없습니다. 
			SendPacket_INDUN_SC_IN(pActPC, 27000064);
			return;
		}
	}
	else if(INDUN_TYPE_TEAM == pIndunInfo->byType)
	{
		if(0 == pActPC->GetTeamID())
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_INDUN_CS_IN() -- if(0 == pActPC->GetTeamID()) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiIndunLDTID = %u \n", pActPC->GetName(), pActPC->GetCharID(), uiIndunLDTID);
			SC_ERROR(szError);
			
			// 50000010 : 파티를 결성하신 후에 입장해 주시기 바랍니다.
			SendPacket_INDUN_SC_IN(pActPC, 50000010);
			return;
		}
	}

	// 인던인정보 구성
	INDUNIN stIndunIn;
	memset(&stIndunIn, 0, sizeof(INDUNIN));
	stIndunIn.uiLDTID = uiIndunLDTID;
	stIndunIn.byType = pIndunInfo->byType;
	stIndunIn.iGuildNum = pActPC->GetGuild()->iGNum;
	stIndunIn.uiTeamID = pActPC->GetTeamID();
	stIndunIn.iCharID = pActPC->GetCharID();

	// 인던입장 요청
	SendPacket_INDUN_GM_IN(pActPC, g_WorldID, g_ServerID, &stIndunIn); // MS에 송신
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.07.03 dhpark
// Note		: 인던초기화요청
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_INDUN_CS_INIT(CPC *pActPC)
{
	// 상태 검사(Act)
	if(!pActPC->CheckDoing(DOING_PLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_INDUN_CS_INIT() -- if(!pActPC->CheckDoing(DOING_PLAY))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);

		SendPacket_INDUN_SC_INIT(pActPC, 0, DEFAULT_ERROR_ID);
		return;
	}

	// 죽었는지 검사
	if(pActPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_INDUN_CS_INIT() -- if(pActPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);
		
		SendPacket_INDUN_SC_INIT(pActPC, 0, DEFAULT_ERROR_ID);
		return;
	}

	// 인던서버인 경우 실패
	if(PEERTYPE_SERVER_IDS == g_iServerType)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_INDUN_CS_INIT() -- if(PEERTYPE_SERVER_IDS == g_iServerType) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] \n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);
		
		//50000003 : 인던 내부에서는 사용 할 수 없습니다.
		SendPacket_INDUN_SC_INIT(pActPC, 0, 50000003);
		return;
	}

	// 팀원이면 팀장인지 검사
	if(0 < pActPC->GetTeamID())
	{
		CTeam* pActTeam = GetTeamMgr()->Find(pActPC->GetTeamID());
		if(pActTeam)
		{
			if(pActPC->GetCharID() != pActTeam->GetCaptainID())
			{
				char szError[512] = {0,};
				sprintf(szError, "Proc_INDUN_CS_INIT() -- if(pActPC->GetCharID() != pActTeam->GetCaptainID()) \n");
				SC_ERROR(szError);
				sprintf(szError, "    CharName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
				SC_ERROR(szError);
				
				SendPacket_INDUN_SC_INIT(pActPC, 0, DEFAULT_ERROR_ID);
				return;
			}
		}
	}

	// 인던 초기화 요청
	SendPacket_INDUN_GM_INIT(pActPC); // MS에 송신
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2008.05.28 hoony
// Note		: 클라이언트의 GAME_CS_CHANGE_CHANNEL 요청에 의한 경우가 아닌 경우에 서버가 알아서 클라이언트를 인던,PVP 서버 등으로 이동시킨다.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::SendPacket_MGMT_GM_BOOKING(CPC *_pPC, UINT16 idestChannelID)
{
	CPacketComposer packet(MGMT_GM_BOOKING);
	packet << _pPC->GetUserID() << _pPC->GetPassport() << g_ServerID << idestChannelID;
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}



////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.05.12 dhpark
// Note		: 인던생성
////////////////////////////////////////////////////////////////////////////////
CIndun* CPCMain::CreateIndun(INDUNIN* pIndunIn)
{
	if(!pIndunIn) return NULL;

	CIndun* pIndun = NULL;
	INDUNINFO* pIndunInfo = GetIndunInfoList()->Find(pIndunIn->uiLDTID);
	if(!pIndunInfo) return NULL;

	if(INDUN_TYPE_GUILD == pIndunIn->byType)
	{
		CGuildRoom* pGuildRoom = new CGuildRoom;
#ifdef __ADD_INDUN_DESTROY_TIME
		pGuildRoom->Init(pIndunIn, (UINT16)pIndunInfo->iStageID, pIndunInfo->iDestroyTime);
#else
		pGuildRoom->Init(pIndunIn, (UINT16)pIndunInfo->iStageID);
#endif
		pIndun = (CIndun*)pGuildRoom;
	}
	else if(INDUN_TYPE_TEAM == pIndunIn->byType)
	{
		CTeamIndun* pTeamIndun = new CTeamIndun;
#ifdef __ADD_INDUN_DESTROY_TIME
		pTeamIndun->Init(pIndunIn, (UINT16)pIndunInfo->iStageID, pIndunInfo->iDestroyTime);
#else
		pTeamIndun->Init(pIndunIn, (UINT16)pIndunInfo->iStageID);
#endif
		pIndun = (CIndun*)pTeamIndun;
	}
	else if(INDUN_TYPE_SOLO == pIndunIn->byType)
	{
		CSoloIndun* pSoloIndun = new CSoloIndun;
#ifdef __ADD_INDUN_DESTROY_TIME
		pSoloIndun->Init(pIndunIn, (UINT16)pIndunInfo->iStageID, pIndunInfo->iDestroyTime);
#else
		pSoloIndun->Init(pIndunIn, (UINT16)pIndunInfo->iStageID);
#endif
		pIndun = (CIndun*)pSoloIndun;
	}
	else if(INDUN_TYPE_EVENT == pIndunIn->byType)
	{
		CEventIndun* pEventIndun = new CEventIndun;
#ifdef __ADD_INDUN_DESTROY_TIME
		pEventIndun->Init(pIndunIn, (UINT16)pIndunInfo->iStageID, pIndunInfo->iDestroyTime);
#else
		pEventIndun->Init(pIndunIn, (UINT16)pIndunInfo->iStageID);
#endif
		pIndun = (CIndun*)pEventIndun;
	}
	else if(INDUN_TYPE_GUILDINDUN == pIndunIn->byType)
	{
		CGuildIndun* pGuildIndun = new CGuildIndun;
#ifdef __ADD_INDUN_DESTROY_TIME
		pGuildIndun->Init(pIndunIn, (UINT16)pIndunInfo->iStageID, pIndunInfo->iDestroyTime);
#else
		pGuildIndun->Init(pIndunIn, (UINT16)pIndunInfo->iStageID);
#endif
		pIndun = (CIndun*)pGuildIndun;
	}
	else if (INDUN_TYPE_WEDDING == pIndunIn->byType)
	{
		CWeddingIndun* pWeddingIndun = new CWeddingIndun;
#ifdef __ADD_INDUN_DESTROY_TIME
		pWeddingIndun->Init(pIndunIn, (UINT16)pIndunInfo->iStageID, pIndunInfo->iDestroyTime);
#else
		pWeddingIndun->Init(pIndunIn, (UINT16)pIndunInfo->iStageID);
#endif
		pIndun = (CIndun*)pWeddingIndun;
	}
	else
	{
		pIndun = NULL;
	}

	return pIndun;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.07.04 dhpark
// Note		: 인던미션적용. 인던미션변경요인(몹죽음,이벤트발생)이 발생했을때 적용시키는 함수
////////////////////////////////////////////////////////////////////////////////
void CPCMain::ApplyIndunMission(CPC* pPC, UINT8 byIndunMissionType, UINT32 uiIndunMissionID)
{
	if(!pPC) return;

	CIndun* pIndun = GetIndunMgr()->Find(pPC->GetIndunID());
	if(!pIndun) return;

	CIndunMission* pIndunMission = NULL;
	for(STL_IndunMissionList_i it = pIndun->GetSTLIndunMissionList()->begin(); it != pIndun->GetSTLIndunMissionList()->end(); ++it)
	{
		pIndunMission = (*it).second;
		if(!pIndunMission) continue;

		// 맵그룹검사
		if(pIndunMission->GetMapGroupID() != pPC->GetMapGroupID()) continue;

		// 입력된 미션을 찾아서 진행중이면 포인터를 리턴합니다.(완료되었다면 NULL)
		INDUNMISSION* pMission = pIndunMission->FindDoingMission(byIndunMissionType, uiIndunMissionID);
		if(!pMission) continue;

		INDUNMISSIONINFO* pInfo = GetIndunMissionInfoList()->Find(pIndunMission->GetID());
		if(!pInfo) continue;

		// 리콰이어검사
		if(pPC->CheckRequire(pInfo->arrRequire, pInfo->iTotalCnt_Require) < LT_COMMAND_NO_ERR) continue;

		// 미션카운트 업데이트
		++pMission->iCurCnt;

		// 완료되었다면 보상처리
		if(pIndunMission->CheckFinish())
		{
			for(int i=0; i<pInfo->iTotalCnt_Reward; i++)
			{
				if(INDUNMISSION_REWARD_TYPE_MAPEVENT == pInfo->arrReward[i].byType) // 맵이벤트생성타입
				{
					GetEventManager()->CreateMapEvent(pInfo->arrReward[i].uiID, pPC->GetIndunID());
				}
				else if(INDUNMISSION_REWARD_TYPE_EFFECT == pInfo->arrReward[i].byType) // 이펙트타입
				{
					// 2007.10.17 이후에 기획서를 받아서 처리하기로 결정
				}
			}
		}
	}
}



