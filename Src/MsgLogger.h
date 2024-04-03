#pragma once

class CMsgLogger
{
public:
	CMsgLogger(void);
	virtual ~CMsgLogger(void);

	enum {TOFILE=1, STDOUT=2, STDERR=4, SYSLOG=8, SLIENT=16};

//	static CMsgLogger* Instance();

	int Open(UINT32 flags = CMsgLogger::STDOUT,TCHAR* pszFileName = NULL);

	int LogMsg(TCHAR* pszMsg=NULL);
	int LogMsg(UINT32 logPriority,TCHAR* pszMsg=NULL);

private:
	HANDLE m_hLogFile;
public:
	void Close(void);
};
