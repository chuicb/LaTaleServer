#pragma once

#include <stdlib.h>

#define MAXLEN_FORMATSTR	100

class CLogFile
{
public:
	CLogFile(void);
	virtual ~CLogFile(void);
	
	bool Create(TCHAR* pszPartial = "");
	bool Create2(TCHAR* pszPartial = "",TCHAR* pszDir = "");
	bool Close();
	bool Flush();

	bool WriteString(TCHAR* pszStr,bool bHasDateTime = false);

	void GetFileName(TCHAR* pszFileName,TCHAR* pszPartial,TCHAR* pszExt);

	CLogFile& operator <<(const TCHAR* pszStr)
	{
		WriteString((TCHAR*)pszStr,false);
		return *this;
	}
	CLogFile& operator <<(TCHAR* pszStr)
	{
		WriteString(pszStr,false);
		return *this;
	}
	CLogFile& operator <<(int value)
	{
		WriteString(itoa(value,m_szTempBuf,10),false);
		return *this;
	}
	void SetDateTimeFormat(TCHAR* pszFormat = "[%04d/%02d/%02d %02d:%02d:%02d] ");

private:
	FILE* m_pStream;
	TCHAR m_szFileName[MAX_PATH];

	bool m_bHasDateTime;
	TCHAR m_szDateTimeFormat[MAXLEN_FORMATSTR+1];

	TCHAR m_szTempBuf[MAX_PATH];
};
