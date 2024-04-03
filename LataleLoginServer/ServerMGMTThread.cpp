#include "StdAfx.h"
#include ".\servermgmtthread.h"

CServerMGMTThread::CServerMGMTThread(void)
{
}

CServerMGMTThread::~CServerMGMTThread(void)
{
}


bool CServerMGMTThread::OnStartup()
{
	DebugPrint("CServerMGMTThread::OnStartup()\n");

	if(!m_NamedPipe.Create(DEFAULT_SERVER_PIPE)) return false;

	return true;
}

bool CServerMGMTThread::OnCleanup()
{
	DebugPrint("CServerMGMTThread::OnStartup()\n");

	m_NamedPipe.Close();

	return true;
}

DWORD CServerMGMTThread::ReadMsg(PNMP_MSG pMsg)
{	
	assert(pMsg);

	DWORD dwReadBytes = 0L;

	memset(pMsg,0,sizeof(NMP_MSG));

	dwReadBytes = m_NamedPipe.Read(&pMsg->sLen,sizeof(pMsg->sLen));
	if(pMsg->sLen > 0 && (short)dwReadBytes == pMsg->sLen)
	{
		if((short)(dwReadBytes = m_NamedPipe.Read(pMsg->szMsg,pMsg->sLen)) == pMsg->sLen)
		{
			return dwReadBytes;
		}
	}
	return dwReadBytes;
}

DWORD CServerMGMTThread::WriteMsg(PNMP_MSG pMsg,bool bAutoDelete)
{
	DWORD dwWritten = m_NamedPipe.Write(&pMsg->sLen,sizeof(pMsg->sLen));

	dwWritten = m_NamedPipe.Write(pMsg->szMsg,pMsg->sLen);

	if(bAutoDelete) SAFE_DELETE(pMsg);
	return dwWritten;
}

DWORD WINAPI ServerMGMTThreadProc_(LPVOID lpData)
{
	CServerMGMTThread* pThis = (CServerMGMTThread*)lpData;
	return pThis->ThreadProc(lpData);
}

#pragma warning (disable : 4127)

DWORD WINAPI CServerMGMTThread::ThreadProc(LPVOID /*lpData*/)
{
	if(OnStartup())
	{
		if(m_NamedPipe.Listen())
		{
			DWORD dwRead,dwWritten;
			NMP_MSG msg;
			while(true)
			{
				if(WAIT_OBJECT_0 == WaitForSingleObject(m_hStopEvent,0)) break;
				dwRead = ReadMsg(&msg);
				DebugPrint("[%ld] [R] [%d][%d][%s]\n",::GetTickCount(),msg.sLen,dwRead,msg.szMsg);

				Sleep(1);

				dwWritten = WriteMsg(&msg);
				DebugPrint("[%ld] [W] [%d][%d][%s]\n",::GetTickCount(),msg.sLen,dwWritten,msg.szMsg);
			}
		}
	}
	OnCleanup();

	return 0L;
}

#pragma warning (default : 4127)
