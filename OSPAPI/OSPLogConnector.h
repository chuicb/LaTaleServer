// OSPLogConnector.h

#pragma once

#include "myAsynchSocket4Client.h"

#define MAX_LOGGING_FILE_NAME 20

class COSPLogConnector : public CmyAsynchSocket4Client
{
public:

	enum LOGGING_MODE{
		TO_NULL		= 0,
		TO_OSP		= 1,
		TO_FILE		= 1<<1,
		TO_TRACE	= 1<<2
	};

	COSPLogConnector(void);
	virtual ~COSPLogConnector(void);

	bool Init(TCHAR* pszIPAddress,u_short usPort,int iLoggingMode = 0);
	bool CheckEvent(const DWORD& dwTimeout);

	bool SendBuffer(const TCHAR* pszBuffer,DWORD dwLen);
	bool SendBuffer2FILE(const TCHAR* pszBuffer,DWORD dwLen);
	bool SendBuffer2OSP(const TCHAR* pszBuffer,DWORD dwLen);

	void SetLogginMode(int iLoggingMode){m_iLoggingMode = iLoggingMode;}
	int GetLoggingMode(){return m_iLoggingMode;}

	void SetLoggingFileName(TCHAR* pszFileName) { strncpy(m_szLoggingFileName, pszFileName, MAX_LOGGING_FILE_NAME)  ;}

private:
	int m_iLoggingMode;
	TCHAR  m_szLoggingFileName[MAX_LOGGING_FILE_NAME+1];
};

