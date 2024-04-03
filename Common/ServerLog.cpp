//ServerLog.cpp

#include "stdafx.h"
#include <stdarg.h>

#include "Util.h"
#include "LogManager2.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern WORLD_ID g_WorldID;
extern SERVER_ID g_ServerID;

#define DEFAULT_DIR_LOG				"Log\\"
#define DEFAULT_LOGFILE_CONNECTION	"Connect.log"
#define DEFAULT_LOGFILE_ERROR		"Error.log"
#define DEFAULT_LOGFILE_START		"Start.log"
#define DEFAULT_LOGFILE_TRACE		"Trace.log"
#define DEFAULT_LOGFILE_TOOL		"Tool.log"


int g_IsLoggingForConnect = 0;			// XXXX_Connect.log상에 접속 정보 로깅 여부 (Default : 남기지 않음)

void Init_LogManager2(int iIsLoggingForConnect)
{
	TCHAR szCurDir[MAX_PATH];
	GetCurrentDir(szCurDir);

	g_IsLoggingForConnect = iIsLoggingForConnect;

	TCHAR szLogFile[MAX_PATH];
	TCHAR szCurDate[20];

	GetCurDateStr(szCurDate,"%04d%02d%02d");

	// ../Log/W001S001_YYYYMMDD_Error.log
	_stprintf(szLogFile,"%s%sW%03dS%03d_%s_%s",szCurDir,DEFAULT_DIR_LOG,g_WorldID,g_ServerID,szCurDate,DEFAULT_LOGFILE_ERROR);
	GetLogManager2()->Register(CLogManager2::LOG_ERROR,szLogFile);

	// ../Log/W001S001_YYYYMMDD_Connect.log
	_stprintf(szLogFile,"%s%sW%03dS%03d_%s_%s",szCurDir,DEFAULT_DIR_LOG,g_WorldID,g_ServerID,szCurDate,DEFAULT_LOGFILE_CONNECTION);
	GetLogManager2()->Register(CLogManager2::LOG_CONNECT,szLogFile);

	// ../Log/W001S001_YYYYMMDD_Start.log
	_stprintf(szLogFile,"%s%sW%03dS%03d_%s_%s",szCurDir,DEFAULT_DIR_LOG,g_WorldID,g_ServerID,szCurDate,DEFAULT_LOGFILE_START);
	GetLogManager2()->Register(CLogManager2::LOG_START,szLogFile);

	// ../Log/W001S001_YYYYMMDD_Trace.log
	_stprintf(szLogFile,"%s%sW%03dS%03d_%s_%s",szCurDir,DEFAULT_DIR_LOG,g_WorldID,g_ServerID,szCurDate,DEFAULT_LOGFILE_TRACE);
	GetLogManager2()->Register(CLogManager2::LOG_TRACE,szLogFile);

	// ../Log/YYYYMMDD_Tool.log
	_stprintf(szLogFile,"%s%s%s_%s",szCurDir,DEFAULT_DIR_LOG,szCurDate,DEFAULT_LOGFILE_TOOL);
	GetLogManager2()->Register(CLogManager2::LOG_TOOL,szLogFile);
}

void Exit_LogManager2()
{
	GetLogManager2()->Unregister(CLogManager2::LOG_START);
	GetLogManager2()->Unregister(CLogManager2::LOG_TRACE);
	GetLogManager2()->Unregister(CLogManager2::LOG_CONNECT);
	GetLogManager2()->Unregister(CLogManager2::LOG_ERROR);
	GetLogManager2()->Unregister(CLogManager2::LOG_TOOL);
	delete GetLogManager2();
}

// 유저의 로긴 정보를 기록
bool Log_Connect(TCHAR* pszUserID,TCHAR* pszCharID,TCHAR* pszIP,bool bLogin,bool /*bFlush*/ /*= false*/)
{
	if(g_IsLoggingForConnect > 0)
	{
		TCHAR szLog[MAX_PATH];

		//_stprintf(szLog,"[%s] userID=[%s] charID=[%s] : IP=[%s]\n",(bLogin)?"LOGIN":"LOGOUT",pszUserID,pszCharID,pszIP);
		// [date],type,userID,charID,ip
		_stprintf(szLog,",%s,%s,%s,%s\n",(bLogin)?"LOGIN":"LOGOUT",pszUserID,pszCharID,pszIP);

		//bool bOK = GetLogManager2()->Log(CLogManager2::LOG_CONNECT,szLog);

		//if(bFlush)
		//	GetLogManager2()->Flush(CLogManager2::LOG_CONNECT);

		//return bOK;

		return GetLogManager2()->WriteToFile(CLogManager2::LOG_CONNECT,szLog);
	}

	return true;
}

// 오류 관련 로그 기록
bool Log_Error(TCHAR* lpOutputString,...)
{
	va_list args;
	TCHAR szLog[1024];

	va_start(args, lpOutputString);
	_vsnprintf(szLog,1024, lpOutputString, args);
	va_end(args);

//#ifdef _LATALE_SERVER
//	bool bOK = GetLogManager2()->Log(CLogManager2::LOG_ERROR,szLog);
//	if(bOK)
//		GetLogManager2()->Flush(CLogManager2::LOG_ERROR);
//
//	return bOK;
//#else
//	OutputDebugString(szLog);
//#endif

	//return true;

	return GetLogManager2()->WriteToFile(CLogManager2::LOG_ERROR,szLog);
}

// 로그 기록
//#ifdef _DEBUG
bool Log_WriteToFile(int eLogType,TCHAR* lpOutputString,...)
{
	va_list args;
	TCHAR szLog[1024];

	va_start(args, lpOutputString);
	_vsnprintf(szLog,1024, lpOutputString, args);
	va_end(args);

	//bool bOK = GetLogManager2()->Log(eLogType,szLog);
	//if(bOK)
	//	GetLogManager2()->Flush(eLogType);

	//return bOK;

	return GetLogManager2()->WriteToFile(eLogType,szLog);
}
//#else
//bool Log_WriteToFile(int eLogType,TCHAR* lpOutputString,...)
//{
//	return true;
//}
//#endif

// 툴서버관련 로그
bool Log_Tool(TCHAR* lpOutputString,...)
{
	va_list args;
	TCHAR szLog[1024];

	va_start(args, lpOutputString);
	_vsnprintf(szLog,1024, lpOutputString, args);
	va_end(args);

	return GetLogManager2()->WriteToFile(CLogManager2::LOG_TOOL,szLog);
}


