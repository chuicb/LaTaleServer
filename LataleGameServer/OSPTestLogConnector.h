#pragma once

#include "../OSPAPI/OSPLogConnector.h"

#define MAX_LOG_CONNECTOR 60 


class COSPTestLogConnector 
{
public:
	COSPTestLogConnector(void);
	virtual ~COSPTestLogConnector(void);

	bool Init(TCHAR* pszIPAddress,u_short usPort,int iLoggingMode = 0);

	static COSPTestLogConnector* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new COSPTestLogConnector;
		}
		return m_pInstance;
	}

	bool SendBuffer(int i, const TCHAR* pszBuffer,DWORD dwLen);
	COSPLogConnector m_Connector[MAX_LOG_CONNECTOR];

	void Process();

	static int OnReceivedPacket(BYTE* pszBuf,int nReceived,LPVOID pThis);

private:
	static COSPTestLogConnector* m_pInstance;
	COSPTestLogConnector(const COSPTestLogConnector&);				// 복사본 생성 방지
	COSPTestLogConnector& operator=(const COSPTestLogConnector&);		// 대입에 의한 생성 방지
};

#define GetOSPTestLogConnector() (COSPTestLogConnector::GetInstance())