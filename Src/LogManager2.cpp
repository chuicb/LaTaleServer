// LogManager2.cpp

#include "StdAfx.h"
#include <stdio.h>

#include "LogManager2.h"

CLogManager2* CLogManager2::m_pInstance = NULL;

CLogManager2::CLogManager2(void)
{
}

CLogManager2::~CLogManager2(void)
{
}

bool CLogManager2::Register(int iLogID,TCHAR* pszLogFilePath,int nMaxLines /*= MAX_LOG_LINES*/,DWORD dwMaxSizes /*=MAX_LOG_SIZE*/)
{
	CGuardLock guardLock(&m_LockObject);

	CLogFile2* pLogFile = new CLogFile2;
	if(!pLogFile || !pLogFile->Create(pszLogFilePath))
	{
		SAFE_DELETE(pLogFile);
		return false;
	}
	pLogFile->SetOption(nMaxLines,dwMaxSizes,1);

	m_mapLogFiles.insert(mapLogFiles::value_type(iLogID,pLogFile));
	return true;
}

void CLogManager2::Unregister(int iLogID)
{
	CGuardLock guardLock(&m_LockObject);

	mapLogFiles::iterator pos = m_mapLogFiles.find(iLogID);
	if(pos != m_mapLogFiles.end())
	{
		CLogFile2* pLogFile = (*pos).second;
		if(pLogFile)
		{
			pLogFile->Close();
			SAFE_DELETE(pLogFile);
		}
		m_mapLogFiles.erase(pos);
	}
}

void CLogManager2::Flush(int iLogID)
{
	CGuardLock guardLock(&m_LockObject);

	mapLogFiles::iterator pos = m_mapLogFiles.find(iLogID);
	if(pos != m_mapLogFiles.end())
	{
		CLogFile2* pLogFile = (*pos).second;
		if(pLogFile)
		{
			pLogFile->Flush();
		}
	}
}

void CLogManager2::FlushAll()
{
	CGuardLock guardLock(&m_LockObject);

	mapLogFiles::iterator pos = m_mapLogFiles.begin();
	while(pos != m_mapLogFiles.end())
	{
		CLogFile2* pLogFile = (*pos).second;
		if(pLogFile)
		{
			pLogFile->Flush();
		}
		++pos;
	}
}

bool CLogManager2::Log(int iLogID,TCHAR* pszLog)
{
	CGuardLock guardLock(&m_LockObject);

	mapLogFiles::iterator pos = m_mapLogFiles.find(iLogID);
	if(pos != m_mapLogFiles.end())
	{
		CLogFile2* pLogFile = (*pos).second;
		if(pLogFile)
		{
			time_t tms;
			time(&tms);
			return pLogFile->Log(pszLog,tms);
		}
	}
	return false;
}

bool CLogManager2::WriteToFile(int iLogID,TCHAR* pszLog)
{
	CGuardLock guardLock(&m_LockObject);

	mapLogFiles::iterator pos = m_mapLogFiles.find(iLogID);
	if(pos != m_mapLogFiles.end())
	{
		CLogFile2* pLogFile = (*pos).second;
		if(pLogFile)
		{
			time_t tms;
			time(&tms);
			return pLogFile->WriteToFile(pszLog,tms);
		}
	}
	return false;
}
