// LogFile2.h

/*
 *	
	새로운 로그 파일 생성 조건
		1. 일정 크기 도달
		2. 일정 기간 마다 새로운 생성

 */

#pragma once

#include <stdlib.h>

#include <queue>
#include "MemoryPoolWithDirtyList.h"
#include "LockObject.h"

using namespace std;

#define MAX_LOG_STRING_LEN		MAX_PATH
#define MAX_LOG_LINES			1000

#define MAX_LOG_SIZE			(1*1024*1024)	// 1MB

class CLogLine
{
public :
	TCHAR m_LineData[MAX_LOG_STRING_LEN];
};

class CLogFile2
{
public:
	CLogFile2(void);
	virtual ~CLogFile2(void);

	bool Create(TCHAR* pszLogFile2Path);
	void Close();

	bool CheckConditionForNewCreation();

	bool Log(TCHAR* pszLogString,time_t tms = 0);
	bool Flush();

	bool WriteToFile(TCHAR* pszLogString,time_t tms = 0);

	void SetOption(int nMaxLines,DWORD dwMaxSizes,int iDayForNewCreation);

private:
	
	CMemoryPoolWithDirtyList<CLogLine,MAX_LOG_LINES> m_MemoryPool;
	queue<CLogLine*>	m_qLogLines;
	
	FILE* m_pStream;

	CLockObject			m_LockObject;

	TCHAR		m_szFilePath[MAX_PATH];
	int			m_nMaxLines;			// 해당 라인 초과시, 큐 내용 flush()
	DWORD		m_dwMaxSizes;			// 해당 크기 초과시, 새파일 생성.  0(NOT new creation)
	int			m_iDayForNewCreation;	// 매 해당 일자마다, 새 로그파일 생성
	time_t		m_tmBirth;				// 로그파일 생성 일자
	DWORD		m_dwCurSize;			// 현재 로그 파일 크기
};
