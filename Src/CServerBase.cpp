// CServerBase.cpp: implementation of the CServerBase class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "CServerBase.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CServerBase::CServerBase(SERVER_ID id) : 
	m_ServerID(id), 
	m_ServerMode(SERVERMODE_DEBUG),
	m_MaxClientCount(MAX_CLIENT_SESSION),
	m_ServerPort(0),
	m_Version(ENGINE_VERSION_MAJOR,ENGINE_VERSION_MINOR),
	m_Mutex(NULL)
{
	::ZeroMemory(m_ServerName,sizeof(m_ServerName));
	int version = m_Version.GetVersion();
	version;

}

CServerBase::~CServerBase()
{
	if(m_Mutex) ::CloseHandle(m_Mutex);
}

SERVER_ID CServerBase::GetServerID() const
{
	return m_ServerID;
}

void CServerBase::SetServerMode(const SERVER_MODE serverMode)
{
	m_ServerMode = serverMode;
}

void CServerBase::SetServerPort(const SERVER_PORT serverPort)
{
	m_ServerPort = serverPort;
}

void CServerBase::SetServerName(const TCHAR* lpszName)
{
	lstrcpy(m_ServerName,lpszName);
}

SERVER_MODE CServerBase::GetServerMode() const
{
	return m_ServerMode;
}

void CServerBase::ParseCommandLine(int argc, char *argv[])
{
#ifdef _DEBUG
	if(argc < 2) return;
	else
	{
		for(int i=0;i<argc;i++)
		{
			DebugPrint("[%d]=[%s]\n",i,argv[i]);
		}
	}
#else
	UNREFERENCED_PARAMETER(argc);
	UNREFERENCED_PARAMETER(argv);
#endif
}

SERVER_PORT CServerBase::GetServerPort() const
{
	return m_ServerPort;
}

bool CServerBase::FindServerInstance(const TCHAR *pServerName)
{
	m_Mutex = ::CreateMutex(NULL,TRUE,pServerName);
	if(ERROR_SUCCESS != GetLastError())
	{
		// 이미 pServerName의 이름을 갖는 서버 인스턴스가 실행중
		return true;
	}
	// 이전에 pServerName으로 실행된 서버 인스턴스가 없음
	return false;
}

/*
using:

	if(g_app.IsRunning(g_app.GetServerName()))
	{
		assert(!"Already the server is running...");
		exit(0);
	}

*/
bool CServerBase::IsRunning(const TCHAR *pServerName)
{
	return FindServerInstance(pServerName);
}
