// LogManager3.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CLogManager3
// Comment     : Log Manager
//
//					Memory Pool를 이용하여 추가된 로그를 메모리상에 가지고 있다가
//					  MaxLines를 초과하는 시점에 실제 로그파일에 쓰고, 닫는다
//
//
// Creation    : hoshim 2005-10-05 오후 4:19:00
//***************************************************************************

#pragma once

#include <map>
using namespace std;

#include "LogFile2.h"
#include "LockObject.h"

class CLogManager2
{
public:

	enum{LOG_ERROR,LOG_CONNECT,LOG_START,LOG_TRACE,LOG_TOOL,MAX_LOG_TYPE};

	CLogManager2(void);
	virtual ~CLogManager2(void);

	bool Register(int iLogID,TCHAR* pszLogFilePath,int nMaxLines = MAX_LOG_LINES,DWORD dwMaxSizes=MAX_LOG_SIZE);
	void Unregister(int iLogID);

	bool Log(int iLogID,TCHAR* pszLog);
	void Flush(int iLogID);
	void FlushAll();

	bool WriteToFile(int iLogID,TCHAR* pszLog);

public:
	static CLogManager2* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CLogManager2;
		}
		return m_pInstance;
	}

private:

	typedef map<int,CLogFile2*>		mapLogFiles;
	mapLogFiles						m_mapLogFiles;

	CLockObject						m_LockObject;

	static CLogManager2* m_pInstance;
	
	CLogManager2(const CLogManager2&);					// 복사본 생성 방지
	CLogManager2& operator=(const CLogManager2&);		// 대입에 의한 생성 방지

};

#define GetLogManager2() (CLogManager2::GetInstance())


/*
 *	
 using:

	void Init_LogManager2()
	{
		TCHAR szCurDir[MAX_PATH];
		GetCurrentDir(szCurDir);
		
		TCHAR szLog_Connection[MAX_PATH];
		_stprintf(szLog_Connection,"%s%sW%03dS%03d_%s",szCurDir,DEFAULT_DIR_LOG,g_WorldID,g_ServerID,DEFAULT_LOGFILE_CONNECTION);

		GetLogManager2()->Register(CLogManager2::LOG_CONNECT,szLog_Connection);

		TCHAR szLog[MAX_PATH];
		for(int i=0;i<900;++i)
		{
			_stprintf(szLog,"%d\n",i);
			GetLogManager2()->Log(CLogManager2::LOG_CONNECT,szLog);
		}

		GetLogManager2()->FlushAll();

		GetLogManager2()->Unregister(CLogManager2::LOG_CONNECT);
	}

 */
