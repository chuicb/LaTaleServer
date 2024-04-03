// Namedpipe.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CNamedPipe
// Comment     : GameServer <== NamedPipe ==> MGMGServer
//
// Creation    : hoshim 2004-11-24 ¿ÀÀü 1:52:00
//***************************************************************************

#pragma once

#define DEFAULT_SERVER_PIPE				("\\\\.\\pipe\\ServerPipe")

#define LEN_PIPE_BUFFER	1024
#define PIPE_TIMEOUT	60000		// 60 seconds

class CNamedPipe
{
public:
	CNamedPipe(void);
	CNamedPipe(TCHAR* pszPipeName);
	virtual ~CNamedPipe(void);

	bool Create(TCHAR* pszPipeName = NULL);
	void Close();

	bool Listen();
	bool Connect(TCHAR* pszPipeName);

	DWORD Read(LPVOID pszData,int nMaxLen);
	DWORD Write(LPVOID pszData,int nLen);

protected:
	TCHAR m_szPipeName[MAX_PATH];
	HANDLE m_hPipe;
	TCHAR m_szBuffer[LEN_PIPE_BUFFER];

	BOOL m_bConnected;
};



// <Len:2><Data:Len>
typedef struct _NMP_MSG
{
	short sLen;
	TCHAR szMsg[LEN_PIPE_BUFFER];

}NMP_MSG,*PNMP_MSG;


/*
 *	



 */