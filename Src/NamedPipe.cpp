// NamedPipe.cpp

#include "StdAfx.h"
#include ".\namedpipe.h"
#include "StringFunc.h"

CNamedPipe::CNamedPipe(void) : m_hPipe(NULL), m_bConnected(FALSE)
{
}

CNamedPipe::~CNamedPipe(void)
{
	Close();

	if(m_hPipe) 
	{
		::CloseHandle(m_hPipe);
	}
}

void CNamedPipe::Close()
{
	if(m_hPipe) 
	{
		::FlushFileBuffers(m_hPipe);			// 버퍼내의 모든 데이터를 해제
		::DisconnectNamedPipe(m_hPipe);		// 클라이언트 접속 해제
		m_hPipe = NULL;
		m_bConnected = FALSE;
	}
}

bool CNamedPipe::Create(TCHAR* pszPipeName /* = NULL */)
{
	// \\servername\pipe\pipename
	if(pszPipeName == NULL)
	{
		strcpy(m_szPipeName,DEFAULT_SERVER_PIPE);
	}
	else
		COPYSTRING(m_szPipeName,MAX_PATH,pszPipeName,_tcslen(pszPipeName));

	m_hPipe = ::CreateNamedPipe(
		m_szPipeName,				// 파이프명
		PIPE_ACCESS_DUPLEX,			// 양방향 통신
		PIPE_TYPE_MESSAGE |			// 스트림 타입(바이트,메시지)
		PIPE_READMODE_MESSAGE |		// 메시지 타입의 읽기 모드 설정
		PIPE_WAIT,					// 블록킹 모드
		PIPE_UNLIMITED_INSTANCES,	// 네임드 파이프에 대해 생성될 수 있는 인스턴스의 최대 수 (255)
		LEN_PIPE_BUFFER,			// 입력 버퍼 크기
		LEN_PIPE_BUFFER,			// 출력 버퍼 크기
		PIPE_TIMEOUT,				// 클라이언트 접속 대기 시간
		NULL);						// 보안 속성

	if(INVALID_HANDLE_VALUE == m_hPipe)
	{
		SC_ERROR("CreateNamedPipe() was failed.\n");
		return false;
	}
	return true;
}

bool CNamedPipe::Listen()
{
	// 클라이언트의 접속 대기. ERROR_PIPE_CONNECTED는 해당 파이프가 이미 클라이언트가 접속된 상태이다.
	m_bConnected = ::ConnectNamedPipe(m_hPipe,NULL)?TRUE:(::GetLastError()==ERROR_PIPE_CONNECTED);

	return true;
}

bool CNamedPipe::Connect(TCHAR* pszPipeName)
{
	// \\servername\pipe\pipename
	if(pszPipeName == NULL)
	{
		strcpy(m_szPipeName,DEFAULT_SERVER_PIPE);
	}
	else
		COPYSTRING(m_szPipeName,MAX_PATH,pszPipeName,_tcslen(pszPipeName));

	// 서버측이 리슨 상태가 될때까지 대기
	if(::WaitNamedPipe(m_szPipeName, NMPWAIT_USE_DEFAULT_WAIT) == 0)
	{	
		SC_ERROR("WaitNamedPipe() was failed\n");
		return false;
	}

	m_hPipe = ::CreateFile(m_szPipeName,GENERIC_READ|GENERIC_WRITE,0,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,(HANDLE)NULL);
	if(m_hPipe == INVALID_HANDLE_VALUE)
	{
		SC_ERROR("CreateFile() was failed\n");
		return false;
	}

	return true;
}

DWORD CNamedPipe::Read(LPVOID pszData,int nMaxLen)
{
	DWORD dwReadBytes = 0L;
	if(m_bConnected)
	{
		if(pszData == NULL)
			pszData = m_szBuffer;

		BOOL bSuccess = ::ReadFile(m_hPipe,
			pszData,			// 수신 버퍼
			nMaxLen,			// 버퍼 크기
			&dwReadBytes,		// 수신된 데이터 크기
			NULL);				// Overlapped IO 여부
		if(!bSuccess || dwReadBytes == 0)
			return dwReadBytes;
	}
	return dwReadBytes;
}

DWORD CNamedPipe::Write(LPVOID pszData,int nLen)
{
	DWORD dwSendBytes = 0L;
	if(m_bConnected && ::WriteFile(m_hPipe,pszData,nLen,&dwSendBytes,NULL) == 0)
	{
		return dwSendBytes;
	}

	return dwSendBytes;
}