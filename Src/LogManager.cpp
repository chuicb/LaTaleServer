#include "StdAfx.h"
#include <stdio.h>
#include ".\logmanager.h"

#define EVENT_SOURCE_NAME	TEXT("Latale")

CLogManager* CLogManager::m_pInstance = NULL;

CLogManager::CLogManager(void) : m_bEventLogging(false),m_hEventLog(NULL)
		,m_LogStartFile()
		,m_LogTraceFile()
		,m_LogWarningFile()
		,m_LogNULLFile()
{
}

CLogManager::~CLogManager(void)
{
	m_LogStartFile.Close();
	m_LogTraceFile.Close();
	m_LogWarningFile.Close();

	if(m_hEventLog)
		CloseHandle(m_hEventLog);
}

bool CLogManager::Init(TCHAR* pszLogDir,UINT uiServerID,bool bEventLog /*= false*/)
{
	TCHAR szStart[MAX_PATH],szTrace[MAX_PATH],szWarning[MAX_PATH];
	_stprintf(szStart,TEXT("_S%02d%s"),uiServerID,LOGFILENAME_START);
	_stprintf(szTrace,TEXT("_S%02d%s"),uiServerID,LOGFILENAME_TRACE);
	_stprintf(szWarning,TEXT("_S%02d%s"),uiServerID,LOGFILENAME_WARNING);

	if( !m_LogStartFile.Create2(szStart,pszLogDir) ||
		!m_LogTraceFile.Create2(szTrace,pszLogDir) ||
		!m_LogWarningFile.Create2(szWarning,pszLogDir))
	{
		SC_ERROR("m_Log***File.Create() was failed\n");
		return false;
	}

	m_LogStartFile.SetDateTimeFormat();
	m_LogTraceFile.SetDateTimeFormat();
	m_LogWarningFile.SetDateTimeFormat();

	if(bEventLog)
	{
		m_bEventLogging = bEventLog;
		m_hEventLog = ::RegisterEventSource(NULL,EVENT_SOURCE_NAME);    // source name 
		if(m_hEventLog == NULL)
		{
			SC_ERROR("ResigterEventSource()was failed.\n");
			return false;
		}

	}
	return true;
}

void CLogManager::CloseLogFile(int iLogType)
{
	switch(iLogType)
	{
	case LOG_START:
		m_LogStartFile.Close();
		break;
	case LOG_ERROR:
		//m_LogErrorFile.Close();
		break;
	case LOG_TRACE:
		m_LogTraceFile.Close();
		break;
	case LOG_WARNING:
		m_LogWarningFile.Close();
		break;
	default:
		break;
	}
}

CLogFile& CLogManager::GetLogFile(int iLogType)
{
	if(m_hEventLog)
		::DeregisterEventSource(m_hEventLog); 

	switch(iLogType)
	{
	case LOG_START:
		return m_LogStartFile;
	case LOG_ERROR:
		break;
	case LOG_TRACE:
		return m_LogTraceFile;
	case LOG_WARNING:
		return m_LogWarningFile;
	default:
		return m_LogNULLFile;
		break;
	}
	return m_LogTraceFile;
}

void CLogManager::Log(int iLogType,TCHAR* pszLogMsg,bool bCloseAfterLogging /*= false*/)
{
	switch(iLogType) 
	{
		case LOG_START:
			m_LogStartFile.WriteString(pszLogMsg);
			m_LogStartFile.Flush();
			break;
		case LOG_ERROR:
			break;
		case LOG_TRACE:
			m_LogTraceFile.WriteString(pszLogMsg);
			m_LogTraceFile.Flush();
			break;
		case LOG_WARNING:
			m_LogWarningFile.WriteString(pszLogMsg);
			m_LogWarningFile.Flush();
			break;
		default:
			break;
	}

	if(bCloseAfterLogging)
		CloseLogFile(iLogType);
}

//
// MessageId: MSG_ERR_EXIST
// MessageText:
//  File %1 does not exist.
//
#define MSG_ERR_EXIST                         ((DWORD)0x00000004L)

void CLogManager::ReportEvent(TCHAR* pszLogMs,WORD wEventLogType)
{
	if(m_bEventLogging && !::ReportEvent(m_hEventLog,		// event log handle 
		wEventLogType,									// event type (EVENTLOG_INFORMATION_TYPE,...)
		0,												// category zero 
		MSG_ERR_EXIST,									// event identifier 
		NULL,											// no user security identifier 
		1,												// one substitution string 
		0,												// no data 
		(LPCSTR*)&pszLogMs,										// pointer to string array 
		NULL))											// pointer to data 
	{
		SC_ERROR(TEXT("Could not report the event.\n")); 
	}
}