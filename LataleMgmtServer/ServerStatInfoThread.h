// ServerStatInfoThread.h

#error "NOT SUPPORT!!!"

#pragma once

#include "Thread.h"
#include "ServerStatisticsManager.h"
#include "../Common/UDPSocket2MServer.h"

class CServerStatInfoThread : public CThread
{
public:
	CServerStatInfoThread(void);
	virtual ~CServerStatInfoThread(void);

	bool OnStartup();
	bool OnCleanup();

	virtual void Stop();

	DWORD WINAPI ThreadProc(LPVOID lpData);

	void LoadConfig(TCHAR* pszIniFile);
	void SetUDPPort(USHORT usPort){m_usUDPPort = usPort;}

	void RecvServerStatistics();
#ifdef _DEBUG
void DumpStatInfo(SERVER_STATISTICS_INFO* pStatInfo);
#endif	
	static void LogStatInfo(SERVER_STATISTICS_INFO* pStatInfo);

private:

	USHORT m_usUDPPort;						// UDP 패킷 수신 대기 포트
	CUDPSocket2MServer m_UDPSocket;

};

extern DWORD WINAPI ServerStatInfoThreadProc_(LPVOID lpData);
