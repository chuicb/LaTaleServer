#include "StdAfx.h"
#include "ConnectorThread.h"

CConnectorThread::CConnectorThread(void) : 
m_dwRunPeriodTime(100L)
,m_usPort(0)
,m_dwRetryPeriodForReconnect(3000L)
{
	memset(m_szPeerIP,0,sizeof(m_szPeerIP));
}

CConnectorThread::~CConnectorThread(void)
{
}

bool CConnectorThread::OnStartup()
{
	DebugPrint("CConnectorThread::OnStartup()\n");
	//GetStartLogFile().WriteString("CConnectorThread::OnStartup()\n",true);

	if(m_szPeerIP[0] == '\0' || m_usPort == 0)
	{
#ifdef _DEBUG
		_ASSERTE(m_szPeerIP[0] != '\0' || m_usPort != 0);
#endif
		return false;
	}

	if(!m_Connector.Init(m_szPeerIP,m_usPort)) 
		return false;

	return true;
}

bool CConnectorThread::OnCleanup()
{
	//GetStartLogFile().WriteString("CConnectorThread::OnCleanup()\n",true);
	DebugPrint("CConnectorThread::OnCleanup()\n");

	m_Connector.Exit();

	return true;
}

void CConnectorThread::SetPeerInfo(TCHAR* pszIP,USHORT usPort)
{
	_tcsncpy(m_szPeerIP,pszIP,LEN_IP);
	m_usPort = usPort;
}


DWORD WINAPI ConnectorThreadProc_(LPVOID lpData)
{
	CConnectorThread* pThis = (CConnectorThread*)lpData;
	return pThis->ThreadProc(lpData);
}

#pragma warning (disable : 4127)

DWORD WINAPI CConnectorThread::ThreadProc(LPVOID /*lpData*/)
{
	if(OnStartup())
	{
		DWORD dwLastRetryTime = GetTickCount();
		while(true)
		{
			if(WAIT_OBJECT_0 == ::WaitForSingleObject(m_hStopEvent,m_dwRunPeriodTime)) break;

			// Disconnect시, 처리 : 6초마다 연결 재시도
			if(!m_Connector.IsConnected())
			{
				if(dwLastRetryTime < m_dwRetryPeriodForReconnect + GetTickCount())
				{
					if(!m_Connector.Init(m_szPeerIP,m_usPort))
					{
						::Sleep(m_dwRetryPeriodForReconnect*2);
					}
					dwLastRetryTime = GetTickCount();
				}
			}
			else
			{
				Update();
			}

//#ifdef _DEBUG
//			_RPT1(_CRT_WARN,"CConnectorThread() : [%d]\n",GetTickCount());
//#endif
		}
	}

	OnCleanup();

	return 0L;
}

#pragma warning(default: 4127)

#include <stdio.h>
#include "CPacketComposer.h"
#include "PacketID.h"

void CConnectorThread::Update()
{
	m_Connector.CheckEvent(1);


	// for testing
	//{
		static int nCount = 0;
		static DWORD dwCurTime = GetTickCount();

		if(dwCurTime + 3000 < GetTickCount())
		{

			TCHAR szBuf[100];
			sprintf(szBuf,"[%d] %d",GetTickCount(),nCount++);

			CPacketComposer packet(ECHO_XX_PACKET);
			packet.PushBack(szBuf,_tcslen(szBuf)+1);

			m_Connector.SendBuffer(packet.GetBuffer(),packet.GetLength());

			dwCurTime = GetTickCount();
		}

	//}


}

// return value : 처리된 byte
//
int ConnectorCallbackProc_(TCHAR* pszBuffer,int nReceivedBytes)
{
#ifdef _DEBUG
	_RPT2(_CRT_WARN,"ConnectorCallbackProc_() : [%s] [%d]\n",pszBuffer+8,nReceivedBytes);
#endif


	return nReceivedBytes;
}
