// ServerLog.h

#pragma once

#include "LogManager2.h"

extern void Init_LogManager2(int g_IsLoggingForConnect = 0);
extern void Exit_LogManager2();

// 유저의 로긴 정보를 기록
extern bool Log_Connect(TCHAR* pszUserID,TCHAR* pszCharID,TCHAR* pszIP,bool bLogin,bool bFlush = false);

// 오류 관련 로그 기록
extern bool Log_Error(TCHAR* lpOutputString,...);

// 로그 기록 : LOG_START,LOG_TRACE,LOG_WARNING
extern bool Log_WriteToFile(int eLogType,TCHAR* lpOutputString,...);

// 툴서버관련 로그
extern bool Log_Tool(TCHAR* lpOutputString,...);



