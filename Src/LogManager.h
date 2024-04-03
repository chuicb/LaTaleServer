#pragma once

#error "NOT SUPPORT!!!"

#include "LogFile.h"

#define LOGFILENAME_START	"_Start"			// YYYYMMDD_S00_Start.txt
#define LOGFILENAME_ERROR	"_Error"			// YYYYMMDD_S00_Error.txt
#define LOGFILENAME_TRACE	"_Trace"			// YYYYMMDD_S00_Trace.txt
#define LOGFILENAME_WARNING	"_Warning"			// YYYYMMDD_S00_Warning.txt


enum {LOG_NULL,				// Log를 남기지 않음
		LOG_START,			// 서버 시작 과정에 대한 메세지 로깅
		LOG_ERROR,			// 오류 메세지 로깅
		LOG_TRACE,			// Trace 메세지 로깅
		LOG_WARNING,		// 경고 메세지 로깅
		MAX_LOG
};

class CLogManager
{
public:
	CLogManager(void);
	virtual ~CLogManager(void);

	bool Init(TCHAR* pszLogDir,UINT uiServerID,bool bEventLog = false);
	void Log(int iLogType,TCHAR* pszLogMsg,bool bCloseAfterLogging = false);
	void ReportEvent(TCHAR* pszLogMs,WORD wEventLogType = EVENTLOG_INFORMATION_TYPE);

	void CloseLogFile(int iLogType);

	CLogFile& GetLogFile(int iLogType);

private:
	CLogFile m_LogStartFile;
	//CLogFile m_LogErrorFile;
	CLogFile m_LogTraceFile;
	CLogFile m_LogWarningFile;
	CLogFile m_LogNULLFile;

	bool m_bEventLogging;
	HANDLE m_hEventLog;

public:
	static CLogManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CLogManager;
		}
		return m_pInstance;
	}

private:
	static CLogManager* m_pInstance;

	CLogManager(const CLogManager&);				// 복사본 생성 방지
	CLogManager& operator=(const CLogManager&);		// 대입에 의한 생성 방지

};

#define GetLogManager() (CLogManager::GetInstance())
//
//#define WriteStartLog(X)	GetLogManager()->Log(LOG_START,X)
//#define WriteErrorLog(X)	GetLogManager()->Log(LOG_ERROR,X)
//#define WriteTraceLog(X)	GetLogManager()->Log(LOG_TRACE,X)
//#define WriteWarningLog(X)	GetLogManager()->Log(LOG_WARNING,X)
//
//#define GetStartLogFile() GetLogManager()->GetLogFile(LOG_START)
//#define GetErrorLogFile() GetLogManager()->GetLogFile(LOG_ERROR)
//#define GetTraceLogFile() GetLogManager()->GetLogFile(LOG_TRACE)
//#define GetWarningLogFile() GetLogManager()->GetLogFile(LOG_WARNING)
//#define GetNULLLogFile()	GetLogManager()->GetLogFile(LOG_NULL)
