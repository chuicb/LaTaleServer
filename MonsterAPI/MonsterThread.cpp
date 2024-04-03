// MonsterThread.cpp

/*
		Monster MSA 와 연동하는 쓰레드 : M2G_COMMAND 수신 메세지 폴링 용도
*/

#include "StdAfx.h"
#include <time.h>
#include "MonsterThread.h"

#include "MonsterAPI.h"
#include "UDPSocket4Monster.h"

extern UINT16 g_ServerPort;
extern void StopServer();
extern int GetCurUserCount();
//extern void RegisterServerToMGMTServer();

CMonsterThread* CMonsterThread::m_pInstance = NULL;

CMonsterThread::CMonsterThread(void) : m_pMonsterSocket(NULL)
{
}

CMonsterThread::~CMonsterThread(void)
{
	if(m_pMonsterSocket)
	{
		SAFE_DELETE(m_pMonsterSocket);
	}
}

bool CMonsterThread::OnStartup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CMonsterThread::OnStartup(%d)\n",GetThreadID());

	//Set PriorityClass & ThreadPriority
	SetThreadPriority(THREAD_PRIORITY_NORMAL);

	time_t tms;
	time(&tms);
	srand((unsigned int)tms);

	assert(m_pMonsterSocket == NULL);

	m_pMonsterSocket = new CUDPSocket4Monster();
	if(!m_pMonsterSocket)
	{
		return false;
	}

	if(!m_pMonsterSocket->Create(g_usUDPPort4Monster))
	{
		return false;
	}

	return true;
}

bool CMonsterThread::OnCleanup()
{
	if(m_pMonsterSocket)
	{
		SAFE_DELETE(m_pMonsterSocket);
	}

	Log_WriteToFile(CLogManager2::LOG_START,"CMonsterThread::OnCleanup(%d)\n",GetThreadID());

	return true;
}

int CMonsterThread::ProcessMonsterCommand(int iMonsterCommand)
{
	switch(iMonsterCommand)
	{
		case 0:
			break;
		case SERVER_SHUTDOWN:
			{
				Log_WriteToFile(CLogManager2::LOG_START,"MONSTER_CMD : SERVER_SHUTDOWN \n",GetThreadID());

				::StopServer();
				return -1;
			}
			break;
		case REFRESH_CURRENT_USERS:
			{
				int iCurrentUsers = ::GetCurUserCount();
				
				(g_ServerPort,MONSTER_SERVERSTATUS_ON,iCurrentUsers);
			}
			break;

		//// MGMT ==> Login/Lobby/Game : MGMT 서버 restart 후 해당 서버들에 register 요청
		//case LATALE_SUBCOMMAND_RECONNECT_TO_MGMT:
		//	{
		//		RegisterServerToMGMTServer();
		//	}
		//	break;
		// MGMT ==> Login/Lobby/Game : MGMT 서버 restart 후 Online User List 재전송 요청
		case LATALE_SUBCOMMAND_RESEND_ONLINE_USER_LIST:
			{
			}
			break;
		default:
			break;
	}

	return 0;
}


bool CMonsterThread::Input(float fCurTime)
{
	return CThread_Base::Input(fCurTime);
}

bool CMonsterThread::Update(float fCurTime)
{
	CThread_Base::Update(fCurTime);

	static int iMonsterCommand = 0;

	if(m_pMonsterSocket)
	{
		iMonsterCommand = m_pMonsterSocket->Recv_M2G_Command();
		if(ProcessMonsterCommand(iMonsterCommand) < 0)
			return false;
	}
	return true;
}