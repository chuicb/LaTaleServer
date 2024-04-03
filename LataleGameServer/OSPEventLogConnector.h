// OSPEventLogConnector.h

#pragma once

class COSPEventLogConnector : public COSPLogConnector
{
public:
	COSPEventLogConnector(void);
	virtual ~COSPEventLogConnector(void);

	bool Init(TCHAR* pszIPAddress,u_short usPort,int iLoggingMode = 0);
	bool SendBuffer(const TCHAR* pszBuffer,DWORD dwLen);

	static COSPEventLogConnector* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new COSPEventLogConnector;
		}
		return m_pInstance;
	}
	static int OnReceivedPacket(BYTE* pszBuf,int nReceived,LPVOID pThis);


private:
	static COSPEventLogConnector* m_pInstance;
	COSPEventLogConnector(const COSPEventLogConnector&);				// 복사본 생성 방지
	COSPEventLogConnector& operator=(const COSPEventLogConnector&);		// 대입에 의한 생성 방지
};

inline bool COSPEventLogConnector::SendBuffer(const TCHAR* pszBuffer,DWORD dwLen)
{
	// OSP Log Receiver로 전송
	if(GetLoggingMode() & TO_OSP)
	{
		if(!SendBuffer2OSP(pszBuffer, dwLen))
		{
			SendBuffer2FILE(pszBuffer, dwLen); // 파일기록
		}
	}

	// Local File에 저장
	if(GetLoggingMode() & TO_FILE)
	{
		SendBuffer2FILE(pszBuffer, dwLen);
	}

	// Trace에 출력
	if(GetLoggingMode() & TO_TRACE)
	{
		DebugPrint("Log : [TO_TRACE] : %s\n",pszBuffer);
	}
	return true;
}
#define GetOSPEventLogConnector() (COSPEventLogConnector::GetInstance())

