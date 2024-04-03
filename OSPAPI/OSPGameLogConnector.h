// OSPGameLogConnector.h

#pragma once

#include "OSPLogConnector.h"

class COSPGameLogConnector : public COSPLogConnector
{
public:
	COSPGameLogConnector(void);
	virtual ~COSPGameLogConnector(void);

	bool Init(TCHAR* pszIPAddress,u_short usPort,int iLoggingMode = 0);

	static COSPGameLogConnector* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new COSPGameLogConnector;
		}
		return m_pInstance;
	}
	static int OnReceivedPacket(BYTE* pszBuf,int nReceived,LPVOID pThis);


private:
	static COSPGameLogConnector* m_pInstance;
	COSPGameLogConnector(const COSPGameLogConnector&);				// 복사본 생성 방지
	COSPGameLogConnector& operator=(const COSPGameLogConnector&);		// 대입에 의한 생성 방지
};

#define GetOSPLogConnector() (COSPGameLogConnector::GetInstance())