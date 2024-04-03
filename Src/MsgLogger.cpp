#include "StdAfx.h"
#include ".\msglogger.h"
#include "MsgLog_Priority.h"

CMsgLogger::CMsgLogger(void) : m_hLogFile(INVALID_HANDLE_VALUE)
{
}

CMsgLogger::~CMsgLogger(void)
{
}

int CMsgLogger::Open(UINT32 flags,TCHAR* pszFileName)
{
	if(NULL != pszFileName)
		::CloseHandle(m_hLogFile);

	if(SC_BIT_ENABLED(flags,CMsgLogger::TOFILE) && pszFileName)
	{
		m_hLogFile = ::CreateFile(pszFileName,NULL,NULL,NULL,NULL,NULL,NULL); 
		if (INVALID_HANDLE_VALUE == m_hLogFile)
			return -1;
	}
	else if(SC_BIT_ENABLED(flags,CMsgLogger::STDOUT))
	{
		m_hLogFile = ::GetStdHandle(STD_OUTPUT_HANDLE); 
		if (INVALID_HANDLE_VALUE == m_hLogFile)	
			return -1;
	}
	else
	{
		return -1;
	}

	return 0;
}

int CMsgLogger::LogMsg(UINT32 logPriority,TCHAR* pszMsg)
{
	if(NULL == pszMsg)
		return -1;

	if(SC_BIT_ENABLED(logPriority,LOG_TRACE))
	{
	}
	else if(SC_BIT_ENABLED(logPriority,LOG_DEBUG))
	{
	}
	else if(SC_BIT_ENABLED(logPriority,LOG_WARNING))
	{
	}
	else if(SC_BIT_ENABLED(logPriority,LOG_ERROR))
	{
	}
	else if(SC_BIT_ENABLED(logPriority,LOG_CRITICAL))
	{
	}
	else
	{
		return -1;
	}
	return 0;
}

int CMsgLogger::LogMsg(TCHAR* pszMsg)
{
#if 0
	DWORD dwWritten;

	nLen = _tcslen(pszMsg)+1;	// include NULL

	::WriteFile(m_hLogFile,pszMsg,nLen,&dwWritten,NULL);
#else
	DWORD cchWritten; 
	BOOL fRet;

	while (*pszMsg != '\0') 
	{
		fRet = ::WriteFile(m_hLogFile, pszMsg, 1, &cchWritten, NULL); 
		if( (FALSE == fRet) || (1 != cchWritten) )
			return -1;
		++pszMsg;
	}
#endif
	return 0;
}

void CMsgLogger::Close(void)
{
	if(m_hLogFile != INVALID_HANDLE_VALUE)
	{
		::CloseHandle(m_hLogFile);
		m_hLogFile = INVALID_HANDLE_VALUE;
	}
}
