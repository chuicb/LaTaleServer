#include "stdafx.h"

#include ".\serverapp.h"
#include "ServerMainThread.h"

CServerApp::CServerApp(void)
{
}

CServerApp::~CServerApp(void)
{
}


bool CServerApp::OnStartup()
{
	if(!GetSessionMgr2()->Init(MAX_CLIENT_SESSION,10000,10000))
	{
		SC_ASSERT("GetSessionMgr2()->Init() == false");
		return false;
	}

	if(!m_ServerMainThread.Create((LPVOID)&m_ServerMainThread))
		return false;

	m_ServerMainThread.Run();

	//이시점부터 클라이언트 연결 허용
	CListenSocket::SetConnectable(true);

	_tprintf("App was Started!!!\n");


	return true;
}

bool CServerApp::OnCleanup()
{
	CListenSocket::SetConnectable(false);
	m_ServerMainThread.Stop();
	m_ServerMainThread.WaitForStop(10000);

	Sleep(100);

	delete GetSessionMgr2();

	return true;
}