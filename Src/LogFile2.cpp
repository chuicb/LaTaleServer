// LogFile2.cpp

#include "StdAfx.h"
#include <sys/types.h>
#include <sys/stat.h>
#include <stdio.h>

#include "LogFile2.h"
#include "Util.h"

CLogFile2::CLogFile2(void) : m_pStream(NULL), m_nMaxLines(MAX_LOG_LINES),m_dwCurSize(0),m_tmBirth(0)
{
	//m_MemoryPool.SetLockObject(&m_LockObject);
	memset(&m_szFilePath,0,sizeof(m_szFilePath));

	m_dwMaxSizes = MAX_LOG_SIZE;
}

CLogFile2::~CLogFile2(void)
{
	Close();
}

void CLogFile2::Close()
{
	Flush();
}

void CLogFile2::SetOption(int nMaxLines,DWORD dwMaxSizes,int iDayForNewCreation)
{
	CGuardLock guardLock(&m_LockObject);

	//if(dwMaxSizes > MAX_LOG_SIZE)
		m_dwMaxSizes = dwMaxSizes;
	//else
	//{
	//	m_dwMaxSizes = MAX_LOG_SIZE;
	//}

	m_nMaxLines = nMaxLines;
	m_iDayForNewCreation = iDayForNewCreation;
}

// 풀패스명을 입력받아 해당 로그 파일을 오픈하거나 생성한다
bool CLogFile2::Create(TCHAR* pszLogFilePath)
{
	CGuardLock guardLock(&m_LockObject);

	m_pStream = _tfopen(pszLogFilePath,"a+");
	if(m_pStream == NULL) 
	{
		SC_ERROR("CLogFile2::Create() failed : m_pStream == NULL\n");
		return false;
	}

	bool bOK = true;

	_tcscpy(m_szFilePath,pszLogFilePath);

	fclose(m_pStream);
	m_pStream = NULL;

	if(bOK)
	{
		struct _stat fileInfo;
		int result = _tstat(pszLogFilePath, &fileInfo );

		m_tmBirth = fileInfo.st_ctime;
		m_dwCurSize = fileInfo.st_size;
	}

	return bOK;
}

// 새로운 로그 파일 생성 조건 체크
bool CLogFile2::CheckConditionForNewCreation()
{
	bool bNewCreation = false;
	if(m_dwMaxSizes > 0 && m_dwMaxSizes <= m_dwCurSize)		// m_dwMaxSizes == 0 : NOT NEW Creation
	{
		bNewCreation = true;
	}
	//else if(m_iDayForNewCreation)
	//{
	//	bNewCreation = true;
	//}

	if(bNewCreation)
	{
		TCHAR szNewFileName[MAX_PATH];

		if(!::MakeSequentialFileName(szNewFileName,m_szFilePath))
		{
			return false;
		}

		_tcscpy(m_szFilePath,szNewFileName);

		// 새로운 파일명 생성
		{
			m_pStream = _tfopen(m_szFilePath,"w");
			if(m_pStream)
			{
				fclose(m_pStream);
				m_pStream = NULL;

				// 정보 갱신
				//{
					struct _stat fileInfo;
					int result = _tstat(m_szFilePath, &fileInfo );

					m_tmBirth = fileInfo.st_ctime;
					m_dwCurSize = fileInfo.st_size;
				//}
			}
			else
			{
				SC_ERROR2(m_szFilePath,"\n");
				return false;
			}
		}

		return true;
	}

	return false;
}

// Memory pool 상에 보관
bool CLogFile2::Log(TCHAR* pszLogString,time_t tms)
{
	CGuardLock guardLock(&m_LockObject);

	CLogLine* pLogLine = m_MemoryPool.New();
	if(!pLogLine)
		return false;
	TCHAR* pszBuf = pLogLine->m_LineData;

	// 버퍼 초기화
	memset(pszBuf,0,sizeof(TCHAR)*MAX_LOG_STRING_LEN);
	int nLen = MAX_LOG_STRING_LEN;

	if(tms > 0)
	{
		FormattingDateTime(tms,pszBuf);
		_tcscat(pszBuf," ");

		nLen -= _tcslen(pszBuf);
	}
	else
	{
		// for testing
		SC_ERROR("<<<<<< tms == 0 \n");
	}

	// 빈 공간만큼 복사
	_tcsncat(pszBuf,pszLogString,(nLen-1) );

	m_qLogLines.push(pLogLine);

	m_dwCurSize += _tcslen(pszLogString);

	// 조건이 만족되면 새로운 로그 파일이 생성되고, 해당 파일에 로그가 남는다.
	bool bNewCreated = CheckConditionForNewCreation();

	if(m_qLogLines.size() >= m_nMaxLines)
	{
		Flush();
	}

	return true;
}

// 메모리 풀상에 보관된 모든 로그를 파일에 저장
bool CLogFile2::Flush()
{
	CGuardLock guardLock(&m_LockObject);

	// Open file
	m_pStream = _tfopen(m_szFilePath,"a+");
	if(m_pStream == NULL) 
	{
		SC_ERROR2(m_szFilePath,"\n");
		return false;
	}

	fseek(m_pStream,0,SEEK_END);

	// write log 
	int iReturn = EOF;
	CLogLine* pLogLine = NULL;
	if(!m_qLogLines.empty())
	{
		pLogLine = m_qLogLines.front();
		while(!m_qLogLines.empty())
		{
			iReturn = _fputts(pLogLine->m_LineData,m_pStream);
			m_qLogLines.pop();
			m_MemoryPool.Delete(pLogLine);
			pLogLine = m_qLogLines.front();
		}
	}
	iReturn = fflush(m_pStream);

	// close file
	fclose(m_pStream);
	m_pStream = NULL;

	return true;
}

bool CLogFile2::WriteToFile(TCHAR* pszLogString,time_t tms)
{
	CGuardLock guardLock(&m_LockObject);

	TCHAR szBuf[4096];

	// 버퍼 초기화
	int nLen = sizeof(szBuf);
	memset(szBuf,0,nLen);

	if(tms > 0)
	{
		FormattingDateTime(tms,szBuf);
		_tcscat(szBuf," ");

		nLen -= _tcslen(szBuf);
	}
	else
	{
		// for testing
		SC_ERROR("<<<<<< tms == 0 \n");
	}

	// 빈 공간만큼 복사
	_tcsncat(szBuf,pszLogString,(nLen-1) );

	m_dwCurSize += _tcslen(pszLogString);

	// 조건이 만족되면 새로운 로그 파일이 생성되고, 해당 파일에 로그가 남는다.
	bool bNewCreated = CheckConditionForNewCreation();

	// Open file
	FILE* pStream = _tfopen(m_szFilePath,"a+");
	if(pStream == NULL) 
	{
		SC_ERROR2(m_szFilePath,"\n");
		return false;
	}

	int iReturn = _fputts(szBuf,pStream);

	fclose(pStream);

	return true;
}
