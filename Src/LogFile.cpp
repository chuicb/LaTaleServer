// logfile.cpp

#include "stdafx.h"

#include <stdio.h>

#include "logfile.h"
#include "Util.h"

CLogFile::CLogFile(void) : m_pStream(NULL),m_bHasDateTime(false)
{
}

CLogFile::~CLogFile(void)
{
	if(!m_pStream)
		Close();
}

// 일자별 로그 파일명 only
// EX) ./20050331_S01_Trace.txt
bool CLogFile::Create(TCHAR* pszPartial)
{
	GetFileName((TCHAR*)&m_szFileName,pszPartial,"log");
	m_pStream = _tfopen(m_szFileName,"r+");
	if(m_pStream == NULL) 
	{
		m_pStream = _tfopen(m_szFileName,"w");
	}

	if(m_pStream == NULL) 
	{
		DWORD dwError = GetLastError();
		SC_ERROR("CLogFile::Create() failed : m_pStream == NULL\n");
		return false;
	}

	memset(m_szDateTimeFormat,0,sizeof(m_szDateTimeFormat));

	return true;
}

 //로그 폴더 정보 + 일자별 로그 파일명
 //EX) d:/Server/Bin/Log/20050331_S01_Trace.txt
bool CLogFile::Create2(TCHAR* pszPartial,TCHAR* pszDir)
{
	TCHAR szBuf[MAX_PATH];
	_tcscpy(szBuf,pszDir);
	GetFileName((TCHAR*)&m_szFileName,pszPartial,"log");
	_tcscat(szBuf,m_szFileName);
	_tcscpy(m_szFileName,szBuf);

	m_pStream = _tfopen(m_szFileName,"r+");
	if(m_pStream == NULL) 
	{
		m_pStream = fopen(m_szFileName,"w");
	}

	if(m_pStream == NULL) 
	{
		DWORD dwError = GetLastError();
		DebugPrint("CLogFile::Create2() failed : m_pStream == NULL. ErrCode=[%d] file=[%s]\n",dwError,m_szFileName);
		return false;
	}

	memset(m_szDateTimeFormat,0,sizeof(m_szDateTimeFormat));

	return true;
}

bool CLogFile::Close()
{
	if(!m_pStream) return false;
	bool bOK = (EOF == fclose(m_pStream))?false:true;
	m_pStream = NULL;
	return bOK;
}

void CLogFile::SetDateTimeFormat(TCHAR* pszFormat)
{
	if(pszFormat)
	{
		int len = (int)min(_tcslen(pszFormat),MAXLEN_FORMATSTR);
		memcpy(m_szDateTimeFormat,pszFormat,len);
		m_bHasDateTime = true;
	}
	else 
		m_bHasDateTime = false;
}

bool CLogFile::WriteString(TCHAR* pszStr,bool bHasDateTime)
{
	if(!m_pStream) return false;

	fseek(m_pStream,0,SEEK_END);
	if(bHasDateTime)
	{
		char buf[MAXLEN_FORMATSTR+1];
		//GetCurDateTimeStr(buf,"[%04d/%02d/%02d %02d:%02d:%02d] ");
		GetCurDateTimeStr(buf,m_szDateTimeFormat);
		_fputts(buf,m_pStream);
	}

	return (EOF == _fputts(pszStr,m_pStream))?false:true;
}

bool CLogFile::Flush()
{
	if(!m_pStream) return false;
	return (EOF == fflush(m_pStream))?false:true;
}

void CLogFile::GetFileName(TCHAR* pszFileName,TCHAR* pszPartial,TCHAR* pszExt)
{
	SYSTEMTIME st;
	GetLocalTime(&st);
	_stprintf(pszFileName,TEXT("%02d%02d%02d%s.%s"),st.wYear,st.wMonth,st.wDay,pszPartial,pszExt);
}