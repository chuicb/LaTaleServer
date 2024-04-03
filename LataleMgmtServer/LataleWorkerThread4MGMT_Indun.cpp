// // LataleWorkerThread4MGMT_proc.cpp

#include "stdafx.h"
#include "ServerMainThread.h"
#include "FunctionDebugger.h"
#include "ServerManager.h"

#include "CPacketComposer.h"
#include "SessionManager2.h"

#ifdef _AS_SUPPORTED
	#include "ConnectorMS2AS.h"	
	extern CConnectorMS2AS g_ConnectorMS2AS;
#endif

#include "IndunInManager.h"
#include "GuildManager.h"
#include "../LataleGameLogic/TeamManager.h"
#include "PVPInManager.h"

DEFINE_PACKET_PROC(INDUN_GM_IN)
{
	UINT16				wActPCWorldID;						// 요청자의 월드아이디
	UINT16				wActPCServerID;						// 요청자의 서버아이디
	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
	INDUNIN				stIndunIn;							// 인던입장 정보
	memset(&stIndunIn, 0, sizeof(INDUNIN));

	GETVALUE(wActPCWorldID);
	GETVALUE(wActPCServerID);
	GETVALUE(ActPCIID);
	GETDATA(&stIndunIn, sizeof(INDUNIN));

	GLOBAL_STRING_ID	ErrorID = 0;
	BYTE				byIsCreate = 0;
	UINT32				uiCropID = 0;						// 묘목아이디
	INT32				iEventID = 0;						// 길드인던포탈이벤트아이디
	UINT8				byIndunFinish = 0;					// 길드인던점령여부(0:미점령, 1:점령완료)

	// 팀 / 길드 무결성검사
	if(0 < stIndunIn.uiTeamID)
	{
		CTeam* pTeam = GetTeamMgr()->Find(stIndunIn.uiTeamID);
		if(!pTeam)
		{
			char szError[512] = {0,};
			sprintf(szError, "INDUN_GM_IN -- if(!pTeam) \n");
			SC_ERROR(szError);
			sprintf(szError, "    byType = %d, uiTeamID = %u \n", stIndunIn.byType, stIndunIn.uiTeamID);
			SC_ERROR(szError);

			ErrorID = DEFAULT_ERROR_ID;
			CPacketComposer packet(INDUN_MG_IN);
			packet << ActPCIID;
			packet << ErrorID;
			SENDPACKET_PLAINTEXT(packet);
			return;
		}
	}
	if(0 < stIndunIn.iGuildNum)
	{
		CGuild* pGuild = GetGuildMgr()->Find(stIndunIn.iGuildNum);
		if(!pGuild)
		{
			char szError[512] = {0,};
			sprintf(szError, "INDUN_GM_IN -- if(!pGuild) \n");
			SC_ERROR(szError);
			sprintf(szError, "    byType = %d, iGuildNum = %u \n", stIndunIn.byType, stIndunIn.iGuildNum);
			SC_ERROR(szError);

			ErrorID = DEFAULT_ERROR_ID;
			CPacketComposer packet(INDUN_MG_IN);
			packet << ActPCIID;
			packet << ErrorID;
			SENDPACKET_PLAINTEXT(packet);
			return;
		}
	}

	// 인던리스트에서 인던검사
	CIndunIn* pIndunIn = GetIndunInMgr()->Find(stIndunIn.byType, stIndunIn.uiLDTID, stIndunIn.iGuildNum, stIndunIn.uiTeamID, stIndunIn.iCharID);
	if(pIndunIn) // 있으면 입장자 예약
	{
		if(INDUNIN_STATUS_CREATE != pIndunIn->GetStatus())
		{
			char szError[512] = {0,};
			sprintf(szError, "INDUN_GM_IN -- if(INDUNIN_STATUS_CREATE != pIndunIn->GetStatus()) \n");
			SC_ERROR(szError);
			sprintf(szError, "    uiID = %u, byStatus = %d \n", pIndunIn->GetID(), pIndunIn->GetStatus());
			SC_ERROR(szError);

			ErrorID = 50000009; //50000009 : 인던을 생성하고 있습니다. 잠시후 입장해 주시기 바랍니다. 
			CPacketComposer packet(INDUN_MG_IN);
			packet << ActPCIID;
			packet << ErrorID;
			SENDPACKET_PLAINTEXT(packet);
			return;
		}

		// 인던 생성 여부 설정
		byIsCreate = 0;

		// 기존 서버 아이디 설정
		stIndunIn.wServerID = pIndunIn->GetData()->wServerID;
		// 인던 아이디 설정
		stIndunIn.uiID = pIndunIn->GetID();
	}
	else // 없으면 생성 / 입장자 예약
	{
		UINT16 wBestIndunServerID = GetServerManager()->GetBestIndunServerID(wActPCWorldID);
		if(0 == wBestIndunServerID)
		{
			char szError[512] = {0,};
			sprintf(szError, "INDUN_GM_IN -- if(0 == wBestIndunServerID) \n");
			SC_ERROR(szError);
			sprintf(szError, "    new failed... \n");
			SC_ERROR(szError);

			// 50000002 : 더 이상 인던을 생성 할 수 없습니다. 잠시후 다시 시도해 주시기 바랍니다. 
			ErrorID = 50000002;
			CPacketComposer packet(INDUN_MG_IN);
			packet << ActPCIID;
			packet << ErrorID;
			SENDPACKET_PLAINTEXT(packet);
			return;
		}

		// 중복되지않는 인던아이디 생성
		pIndunIn = GetIndunInMgr()->New();
		if(!pIndunIn)
		{
			char szError[512] = {0,};
			sprintf(szError, "INDUN_GM_IN -- if(!pIndunIn) \n");
			SC_ERROR(szError);
			sprintf(szError, "    new failed... \n");
			SC_ERROR(szError);

			// 50000002 : 더 이상 인던을 생성 할 수 없습니다. 잠시후 다시 시도해 주시기 바랍니다. 
			ErrorID = 50000002;
			CPacketComposer packet(INDUN_MG_IN);
			packet << ActPCIID;
			packet << ErrorID;
			SENDPACKET_PLAINTEXT(packet);
			return;
		}

		// 생성된 아이디로 설정하고 인던인정보를 저장합니다. *** 주의 : 인던아이디를 저장하지 않고 SetData()를 사용하면 아이디가 수정되는 비극이 벌어집니다. 
		// 인던인클래스 생성시 예약상태와 예약시간은 자동으로 설정됩니다.
		stIndunIn.uiID = pIndunIn->GetID();
		pIndunIn->SetData(&stIndunIn);

		// 인던입장정보추가
		if(!GetIndunInMgr()->Add(pIndunIn->GetID(), pIndunIn))
		{
			char szError[512] = {0,};
			sprintf(szError, "INDUN_GM_IN -- if(!GetIndunInMgr()->Add()) \n");
			SC_ERROR(szError);
			sprintf(szError, "    uiID = %u, byStatus = %d \n", pIndunIn->GetID(), pIndunIn->GetStatus());
			SC_ERROR(szError);
			
			delete pIndunIn;

			ErrorID = DEFAULT_ERROR_ID; // 에러 : New 실패
			CPacketComposer packet(INDUN_MG_IN);
			packet << ActPCIID;
			packet << ErrorID;
			SENDPACKET_PLAINTEXT(packet);
			return;
		}

		// 인던 생성 여부 설정
		byIsCreate = 1;

		// 길드방이면 길드정보를 같이 보냅니다.
		if(INDUN_TYPE_GUILD == pIndunIn->GetData()->byType)
		{
			CGuild* pGuild = GetGuildMgr()->Find(pIndunIn->GetData()->iGuildNum);
			if(pGuild)
			{
				uiCropID = pGuild->GetCropID();
				iEventID = pGuild->GetEventID();
				byIndunFinish = pGuild->GetIndunFinish();
			}
		}

		// 선택된 인던서버 아이디 설정
		stIndunIn.wServerID = wBestIndunServerID;
		pIndunIn->GetData()->wServerID = stIndunIn.wServerID;
	}
	
	// 예약 요청 송신
	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(stIndunIn.wServerID);
	if(!pServerInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "INDUN_GM_IN -- if(!pServerInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiID = %u, wServerID = %d \n", stIndunIn.uiID, stIndunIn.wServerID);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID; // 에러 : 아직 안만들어졌습니다. 잠시 후 다시 시도하세요.
		CPacketComposer packet(INDUN_MG_IN);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 예약요청
	CPacketComposer packet(INDUN_MG_RESERVE);
	packet << wActPCServerID;
	packet << ActPCIID;
	packet.PushBack(&stIndunIn, sizeof(INDUNIN));
	packet << byIsCreate;
	packet << uiCropID;
	packet << iEventID;
	packet << byIndunFinish;
	CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(INDUN_GM_RESERVE)
{
	UINT16				wActPCServerID;						// 요청자의 서버아이디
	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
	INDUNIN				stIndunIn;							// 인던입장 정보
	GLOBAL_STRING_ID	ErrorID = 0;
	memset(&stIndunIn, 0, sizeof(INDUNIN));

	GETVALUE(wActPCServerID);
	GETVALUE(ActPCIID);
	GETDATA(&stIndunIn, sizeof(INDUNIN));
	GETVALUE(ErrorID);

	CIndunIn* pIndunIn = GetIndunInMgr()->Find(stIndunIn.uiID);
	if(!pIndunIn)
	{
		// *** 치명적인 오류
		char szError[512] = {0,};
		sprintf(szError, "INDUN_GM_RESERVE -- if(!pIndunIn) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiID = %u \n", stIndunIn.uiID);
		SC_ERROR(szError);
		return;
	}
	
	if(0 != ErrorID) // 결과가 실패면서 인던입장정보의 상태가 예약중이면 인던입장정보 삭제
	{
		if(INDUNIN_STATUS_RESERVE == pIndunIn->GetStatus())
		{
			GetIndunInMgr()->Delete(stIndunIn.uiID);
		}
	}
	else // 결과가 성공이면서 인던입장정보의 상태가 예약중이면 생성완료상태로 수정
	{
		if(INDUNIN_STATUS_RESERVE == pIndunIn->GetStatus())
		{
			pIndunIn->SetStatus(INDUNIN_STATUS_CREATE);
		}
	}

	// 인던입장요청자의 서버정보를 가져옴
	CServerInfo* pActPCServerInfo = GetServerManager()->GetServerInfo(wActPCServerID);
	if(!pActPCServerInfo)
	{
		// 이 경우 예약관련 상태를 남겨놓으면 실패인경우는 일정시간후 CheckTimeout()에 의해서 인던입장정보가 삭제되고 
		// 성공인 경우는 인던서버에서 인던생성후 입장예약자가 일정시간까지 안오면 CheckTimeout()에 의해서 입장예약자를 삭제하고 Process()에 의해서
		// 인던에 아무도 없는것이 확인되면 일정시간후 인던이 삭제됩니다. 이때 INDUN_GM_DESTROY 패킷에 의해서 인던입장정보도 삭제됩니다.
		char szError[512] = {0,};
		sprintf(szError, "INDUN_GM_RESERVE -- if(!pActPCServerInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiID = %u, wActPCServerID = %d \n", stIndunIn.uiID, wActPCServerID);
		SC_ERROR(szError);
		return;
	}

	// 인던입장요청결과
	CPacketComposer packet(INDUN_MG_IN);
	packet << ActPCIID;
	packet << ErrorID;
	packet.PushBack(&stIndunIn, sizeof(INDUNIN));
	CIOCPThread2::SendPacket_PlainText(pActPCServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(INDUN_GM_DESTROY)
{
	UINT32				uiIndunID;							// 인던아이디

	GETVALUE(uiIndunID);

	CIndunIn* pIndunIn = GetIndunInMgr()->Find(uiIndunID);
	if(!pIndunIn)
	{
		// *** 치명적인 오류
		char szError[512] = {0,};
		sprintf(szError, "INDUN_GM_DESTROY -- if(!pIndunIn) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiID = %u \n", uiIndunID);
		SC_ERROR(szError);
		return;
	}

	// 파괴되는 인던의 정보를 로그로 남깁니다. 임시코드
	{
		char szError[512] = {0,};
		sprintf(szError, "INDUN_GM_DESTROY -- Log \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiID = %u, uiLDTID = %u, byType = %d, iGuildNum = %d \n", uiIndunID, pIndunIn->GetData()->uiLDTID, pIndunIn->GetData()->byType, pIndunIn->GetData()->iGuildNum);
		SC_ERROR(szError);
		sprintf(szError, "    uiTeamID = %u, iCharID = %d, wServerID = %d \n", pIndunIn->GetData()->uiTeamID, pIndunIn->GetData()->iCharID, pIndunIn->GetData()->wServerID);
		SC_ERROR(szError);
	}

	GetIndunInMgr()->Delete(uiIndunID);
}
DEFINE_PACKET_END()

// 인던 초기화 요청
//INDUN_GM_INIT,
// UINT16			wActPCServerID;						// 요청자의 서버아이디
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// INT32			iActCharID;							// 요청자의 캐릭터 DB키
// UINT32			uiActTeamID;						// 요청자의 팀아이디
DEFINE_PACKET_PROC(INDUN_GM_INIT)
{
	UINT16				wActPCServerID;						// 요청자의 서버아이디
	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
	INT32				iActCharID;							// 요청자의 캐릭터 DB키
	UINT32				uiActTeamID;						// 요청자의 팀아이디

	GETVALUE(wActPCServerID);
	GETVALUE(ActPCIID);
	GETVALUE(iActCharID);
	GETVALUE(uiActTeamID);

	GLOBAL_STRING_ID	ErrorID = 0;
	bool bHaveIndun = false; // 인던소유여부

	CIndunIn* pIndunIn = NULL;
	for(STL_IndunInList_i it = GetIndunInMgr()->GetIndunInList()->begin(); it != GetIndunInMgr()->GetIndunInList()->end();)
	{
		pIndunIn = (*it).second;
		if(pIndunIn)
		{
			if(INDUN_TYPE_SOLO == pIndunIn->GetData()->byType && pIndunIn->GetData()->iCharID == iActCharID)
			{
				CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pIndunIn->GetData()->wServerID);
				if(!pServerInfo)
				{
					char szError[512] = {0,};
					sprintf(szError, "INDUN_GM_INIT -- if(!pServerInfo) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiID = %u, wServerID = %d, byType = %d, uiLDTID = %u \n", pIndunIn->GetID(), pIndunIn->GetData()->wServerID, pIndunIn->GetData()->byType, pIndunIn->GetData()->uiLDTID);
					SC_ERROR(szError);

					delete pIndunIn;
					it = GetIndunInMgr()->GetIndunInList()->erase(it);
					continue;
				}

				bHaveIndun = true;

				// 인던초기화요청
				CPacketComposer packet(INDUN_MG_INIT_RECV);
				packet << wActPCServerID;
				packet << ActPCIID;
				packet << pIndunIn->GetID();
				CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
			}
			else if(INDUN_TYPE_TEAM == pIndunIn->GetData()->byType && 0 < uiActTeamID && pIndunIn->GetData()->uiTeamID == uiActTeamID)
			{
				CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pIndunIn->GetData()->wServerID);
				if(!pServerInfo)
				{
					char szError[512] = {0,};
					sprintf(szError, "INDUN_GM_INIT -- if(!pServerInfo) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiID = %u, wServerID = %d, byType = %d, uiLDTID = %u \n", pIndunIn->GetID(), pIndunIn->GetData()->wServerID, pIndunIn->GetData()->byType, pIndunIn->GetData()->uiLDTID);
					SC_ERROR(szError);

					delete pIndunIn;
					it = GetIndunInMgr()->GetIndunInList()->erase(it);
					continue;
				}

				bHaveIndun = true;

				// 인던초기화요청
				CPacketComposer packet(INDUN_MG_INIT_RECV);
				packet << wActPCServerID;
				packet << ActPCIID;
				packet << pIndunIn->GetID();
				CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
			}
		}
		++it;
	}

	if(!bHaveIndun) // 소유인던이 없으면 초기화할 인던 없다는 메세지필요
	{
		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(INDUN_MG_INIT);
		packet << ActPCIID;
		packet << 0;
		packet << 50000007; // 현재 소유한 인던이 존재 하지 않습니다
		SENDPACKET_PLAINTEXT(packet);
	}
}
DEFINE_PACKET_END()

// 인던 초기화 요청 결과
//INDUN_GM_INIT_RECV,
// UINT16			wActPCServerID;						// 요청자의 서버아이디
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// UINT32			uiIndunID;							// 인던아이디
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디
DEFINE_PACKET_PROC(INDUN_GM_INIT_RECV)
{
	UINT16				wActPCServerID;						// 요청자의 서버아이디
	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
	UINT32				uiIndunID;							// 인던아이디
	GLOBAL_STRING_ID	ErrorID;							// 에러아이디

	GETVALUE(wActPCServerID);
	GETVALUE(ActPCIID);
	GETVALUE(uiIndunID);
	GETVALUE(ErrorID);

	UINT32 uiIndunLDTID = 0;
	
	if(0 != ErrorID) // 실패인경우
	{
		if(0 < uiIndunID)
		{
			CIndunIn* pIndunIn = GetIndunInMgr()->Find(uiIndunID);
			if(!pIndunIn)
			{
				// *** 치명적인 오류
				char szError[512] = {0,};
				sprintf(szError, "INDUN_GM_INIT_RECV -- if(!pIndunIn) \n");
				SC_ERROR(szError);
				sprintf(szError, "    uiID = %u \n", uiIndunID);
				SC_ERROR(szError);
				return;
			}

			uiIndunLDTID = pIndunIn->GetData()->uiLDTID;
		}
	}
	else // 성공인경우(인던입장정보삭제)
	{
		if(0 < uiIndunID)
		{
			CIndunIn* pIndunIn = GetIndunInMgr()->Find(uiIndunID);
			if(!pIndunIn)
			{
				// *** 치명적인 오류
				char szError[512] = {0,};
				sprintf(szError, "INDUN_GM_INIT_RECV -- if(!pIndunIn) \n");
				SC_ERROR(szError);
				sprintf(szError, "    uiID = %u \n", uiIndunID);
				SC_ERROR(szError);
				return;
			}

			uiIndunLDTID = pIndunIn->GetData()->uiLDTID;

			// 파괴되는 인던의 정보를 로그로 남깁니다. 임시코드
			{
				char szError[512] = {0,};
				sprintf(szError, "INDUN_GM_INIT_RECV -- Log \n");
				SC_ERROR(szError);
				sprintf(szError, "    uiID = %u, uiLDTID = %u, byType = %d, iGuildNum = %d \n", uiIndunID, pIndunIn->GetData()->uiLDTID, pIndunIn->GetData()->byType, pIndunIn->GetData()->iGuildNum);
				SC_ERROR(szError);
				sprintf(szError, "    uiTeamID = %u, iCharID = %d, wServerID = %d \n", pIndunIn->GetData()->uiTeamID, pIndunIn->GetData()->iCharID, pIndunIn->GetData()->wServerID);
				SC_ERROR(szError);
			}

			GetIndunInMgr()->Delete(uiIndunID);
		}
	}

	// 인던입장요청자의 서버정보를 가져옴
	CServerInfo* pActPCServerInfo = GetServerManager()->GetServerInfo(wActPCServerID);
	if(!pActPCServerInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "INDUN_GM_INIT_RECV -- if(!pActPCServerInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiID = %u, wActPCServerID = %d \n", uiIndunID, wActPCServerID);
		SC_ERROR(szError);
		return;
	}

	// 인던입장요청결과
	CPacketComposer packet(INDUN_MG_INIT);
	packet << ActPCIID;
	packet << uiIndunLDTID;
	packet << ErrorID;
	CIOCPThread2::SendPacket_PlainText(pActPCServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(INDUNIN_GM_REGISTER)
{
	int					iCnt = 0;
	INDUNIN				stIndunIn = {0,};

	GETVALUE(iCnt);
	if(iCnt > INDUNIN_MAX_PERPACKET) return; // 안전장치

	for(int i=0; i<iCnt; i++)
	{
		GETDATA(&stIndunIn, sizeof(INDUNIN));

		// 등록.
		GetIndunInMgr()->Add(&stIndunIn);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(PVPIN_GM_REGISTER)
{
	int					iCnt = 0;
	PVPIN				stPVPIn = {0,};

	GETVALUE(iCnt);
	if(iCnt > PVPIN_MAX_PERPACKET) return; // 안전장치

	for(int i=0; i<iCnt; i++)
	{
		GETDATA(&stPVPIn, sizeof(PVPIN));

		// 등록.
		GetPVPInMgr()->Add(&stPVPIn);
	}
}
DEFINE_PACKET_END()
