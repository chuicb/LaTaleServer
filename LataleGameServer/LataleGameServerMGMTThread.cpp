#include "StdAfx.h"
#include "LataleGameServerMGMTThread.h"

CLataleGameServerMGMTThread::CLataleGameServerMGMTThread(void)
{
}

CLataleGameServerMGMTThread::~CLataleGameServerMGMTThread(void)
{
}

bool CLataleGameServerMGMTThread::OnStartup()
{
	TCHAR szBuf[MAX_PATH];
	_stprintf(szBuf,"CLataleGameServerMGMTThread::OnStartup(%d)\n",GetThreadID());

	CLogFile& log = GetStartLogFile();
	log.WriteString(szBuf,true);
	log.Flush();

	return true;
}

bool CLataleGameServerMGMTThread::OnCleanup()
{
	TCHAR szBuf[MAX_PATH];
	_stprintf(szBuf,"CLataleGameServerMGMTThread::OnCleanup(%d)\n",GetThreadID());

	CLogFile& log = GetStartLogFile();
	log.WriteString(szBuf,true);
	log.Flush();

	m_NamedPipe.Close();

	return true;
}

DWORD CLataleGameServerMGMTThread::ReadMsg(PNMP_MSG pMsg)
{	
	assert(pMsg);
	if(!pMsg) return 0L;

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

DWORD CLataleGameServerMGMTThread::WriteMsg(PNMP_MSG pMsg,bool bAutoDelete)
{
	DWORD dwWritten = m_NamedPipe.Write(pMsg->szMsg,pMsg->sLen);
	if(bAutoDelete) SAFE_DELETE(pMsg);
	return dwWritten;
}

DWORD WINAPI ServerMGMTThreadProc_(LPVOID lpData)
{
	CLataleGameServerMGMTThread* pThis = (CLataleGameServerMGMTThread*)lpData;
	return pThis->ThreadProc(lpData);
}

#pragma warning (disable : 4127)

DWORD WINAPI CLataleGameServerMGMTThread::ThreadProc(LPVOID /*lpData*/)
{
	if(OnStartup())
	{
		if(m_NamedPipe.Connect(DEFAULT_SERVER_PIPE))
		{
			DWORD dwRead,dwWritten;
			NMP_MSG msg;
			while(true)
			{
				if(WAIT_OBJECT_0 == WaitForSingleObject(m_hStopEvent,0)) break;

				strcpy(msg.szMsg,"test");
				msg.sLen = (short)_tcslen(msg.szMsg);

				dwWritten = WriteMsg(&msg);
				DebugPrint("[%ld] [W] [%d][%d][%s]\n",::GetTickCount(),msg.sLen,dwWritten,msg.szMsg);

				Sleep(1);

				dwRead = ReadMsg(&msg);
				DebugPrint("[%ld] [R] [%d][%d][%s]\n",::GetTickCount(),msg.sLen,dwRead,msg.szMsg);

				Sleep(1000);
			}
		}
	}
	OnCleanup();

	return 0L;
}

#pragma warning (default : 4127)
