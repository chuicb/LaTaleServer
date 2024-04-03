#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"
#include "pcmain.h"
#include "PacketID.h"
#include "SessionManager2.h"


#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

//-----------------------------------------------------------------------------
// Security CallBack Functions

GGAUTHS_API void NpLog(int mode, char* msg)
{
	//각 게임사의 로그 작성 정책에 맞게 로그를 남깁니다.
	if(mode & (NPLOG_DEBUG | NPLOG_ERROR)) //Select log mode.
	{
		char szError[512] = {0,};
		sprintf(szError, msg);
		sprintf(szError, "%s \n", szError);
		SC_ERROR(szError);
	}
}

GGAUTHS_API void GGAuthUpdateCallback(PGG_UPREPORT report)
{
	char szError[512] = {0,};
	sprintf(szError, "GGAuthUpdateCallback >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> \n");
	SC_ERROR(szError);
	sprintf(szError, "GGAuth version update [%s] : [%ld] -> [%ld] \n", report->nType==1?"GameGuard Ver":"Protocol Num \n", report->dwBefore, report->dwNext);
	SC_ERROR(szError);
	sprintf(szError, "<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< \n");
	SC_ERROR(szError);
}

//-----------------------------------------------------------------------------


// 서버에서 Query()를 통해서 생성된 검증용 데이터 송신
//SECURITY_SC_CHECK = SECURITY_CS_BASE,
// SECURITY_PACKDATA	stPackData;				// 보안툴 검증용 데이터
void CPCMain::SendPacket_SECURITY_SC_CHECK(CPC* pPC)
{
	CPacketComposer packet(SECURITY_SC_CHECK);
	packet.PushBack(pPC->GetSecurity()->GetQueryData(), sizeof(SECURITY_PACKDATA));
	SENDPACKET2(pPC, packet);
}

// 보안툴 검사 결과 통보. 메세지창을 통해서 클라이언트 재시작을 유도합니다.
//SECURITY_SC_INFO,
// GLOBAL_STRING_ID		ErrorID;				// 에러아이디
void CPCMain::SendPacket_SECURITY_SC_INFO(CPC* pPC, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer packet(SECURITY_SC_INFO);
	packet.PushBack(ErrorID);
	SENDPACKET2(pPC, packet);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2008.05.22 dhpark
// Note		: 클라이언트에서 보안툴을 이용해서 검증한 데이터 수신
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_SECURITY_CS_CHECK(CPC *pPC, SECURITY_PACKDATA* pPackData)
{
	// 클라이언트가 보내온 검증데이터 설정
	pPC->GetSecurity()->SetAnswerData(pPackData);

	GLOBAL_STRING_ID ErrorID = 0;
	long lError = 0;
	if(!pPC->GetSecurity()->Answer(lError))
	{
		pPC->Log_Security(lError);

		char szError[512] = {0,};
		sprintf(szError, "CPCMain::Proc_SECURITY_CS_CHECK() -- if(!pPC->GetSecurity()->Answer())\n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d], lError = %ld \n", pPC->GetName(), pPC->GetCharID(), lError);
		SC_ERROR(szError);

		// 보안툴 검사 결과 통보. 메세지창을 통해서 클라이언트 재시작을 유도합니다.
		ErrorID = 90002; // 보안모듈이 업데이트되었습니다. 게임을 재시작하여 보안모듈을 업데이트 하세요.
		SendPacket_SECURITY_SC_INFO(pPC, ErrorID);

		// 커넥션 종료를 예약합니다.
		pPC->SetWillBeDisconnect(true);
		return;
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2008.05.22 dhpark
// Note		: 보안툴 검증용 데이터 생성 / 송신
////////////////////////////////////////////////////////////////////////////////
void CPCMain::CheckSecuritySend(CPC *pPC)
{
	if(SECURITY_MODE_NONE == pPC->GetSecurity()->GetMode()) return;

	// 서버진입후 로딩중인지 검사
	if(pPC->CheckDoing(DOING_NONE | DOING_LOGIN)) return;

	if(!pPC->GetSecurity()->CheckSendTick()) return;

	GLOBAL_STRING_ID ErrorID = 0;

	// 초기 검증패킷 송수신 검사
	if(!pPC->GetSecurity()->CheckShake())
	{
		char szError[512] = {0,};
		sprintf(szError, "CPCMain::CheckSecuritySend() -- if(!pPC->GetSecurity()->CheckShake()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d], QueryCnt = %u, AnswerCnt = %u \n", pPC->GetName(), pPC->GetCharID(), pPC->GetSecurity()->GetQueryCnt(), pPC->GetSecurity()->GetAnswerCnt());
		SC_ERROR(szError);

		// 보안툴 검사 결과 통보. 메세지창을 통해서 클라이언트 재시작을 유도합니다.
		ErrorID = 90002; // 보안모듈이 업데이트되었습니다. 게임을 재시작하여 보안모듈을 업데이트 하세요.
		SendPacket_SECURITY_SC_INFO(pPC, ErrorID);

		// 커넥션 종료를 예약합니다.
		pPC->SetWillBeDisconnect(true);
		return;
	}

	long lError = 0;
	if(!pPC->GetSecurity()->Query(lError))
	{
		pPC->Log_Security(lError);

		char szError[512] = {0,};
		sprintf(szError, "CPCMain::CheckSecuritySend() -- if(!pPC->GetSecurity()->Query())\n");
		SC_ERROR(szError);
		sprintf(szError, "    Name = %s[%d], lError = %ld \n", pPC->GetName(), pPC->GetCharID(), lError);
		SC_ERROR(szError);

		// 2008.07.01 dhpark 오류시에도 클라이언트에서 로그를 보여주고 송신하게 하기위해서 클라이언트에 보내기를 요청받음. XTrap
		// 검증된 데이터 송신
		SendPacket_SECURITY_SC_CHECK(pPC);

		// 보안툴 검사 결과 통보. 메세지창을 통해서 클라이언트 재시작을 유도합니다.
		ErrorID = 90002; // 보안모듈이 업데이트되었습니다. 게임을 재시작하여 보안모듈을 업데이트 하세요.
		SendPacket_SECURITY_SC_INFO(pPC, ErrorID);

		// 커넥션 종료를 예약합니다.
		pPC->SetWillBeDisconnect(true);
		return;
	}

	// 검증된 데이터 송신
	SendPacket_SECURITY_SC_CHECK(pPC);
}
