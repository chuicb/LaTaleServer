//ServerStatistics.h

#pragma once

#include "ServerStatisticsManager.h"
#include "Connector.h"

#include "CallbackTimer.h"
#include "../Common/perfmon.h"

class CServerStatistics
{
public:
	CServerStatistics(void);
	virtual ~CServerStatistics(void);

	bool Init(TCHAR* pszIniFile);
	void LoadConfig(TCHAR* pszIniFile);
	int GetMode(){return m_iMode;}

	void SendStatistics(SERVER_STATISTICS_INFO* pStatInfo);

	void SetConnector2MS(CConnector* pConnector){m_pConnector = pConnector;}
	bool SendDataToMS(const TCHAR* pszData,int nLen);

private:
	CConnector* m_pConnector;

	int		m_iMode;
	DWORD	m_dwSendPeriod;
	TCHAR	m_szMServerIP[20];
	USHORT	m_usMServerPort;

	CPerfMon	m_PerfMon;
	int			m_nCpuIndex;
	int			m_nMemIndex;

	CCallbackTimer		m_CallbackTimer;
	TIMERQUEUE_PARAM	m_TQParam;

	static CServerStatistics* m_pInstance;

	CServerStatistics(const CServerStatistics&);						// 복사본 생성 방지
	CServerStatistics& operator=(const CServerStatistics&);				// 대입에 의한 생성 방지

public:
	static CServerStatistics* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CServerStatistics;
		}
		return m_pInstance;
	}

};

#define GetServerStatistics() (CServerStatistics::GetInstance())



/*
 *	

 ; 각 서버에서 MGMTServer로 통계값 전송관련 정보 설정
 [ServerStatistics]
 Mode = 1					; 미전송(0), 전송(1)
 SendPeriod = 10000			; 전송 주기
 ; MGMT Server IP
 IP = 127.0.0.1	
 Port = 10010				; MGMT Server UDP port

*/