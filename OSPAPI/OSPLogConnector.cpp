// OSPLogConnector.cpp

#include "StdAfx.h"

#include "OSPAPI.h"
#include "Connector.h"
#include "OSPLogConnector.h"

#include "OSPPacket.h"

#include "LogFile.h"

COSPLogConnector::COSPLogConnector(void) : m_iLoggingMode(0)
{
}

COSPLogConnector::~COSPLogConnector(void)
{
}

bool COSPLogConnector::Init(TCHAR* pszIPAddress,u_short usPort,int iLoggingMode)
{
	if(pszIPAddress[0] == '\0' || usPort == 0)
	{
#ifdef _DEBUG
		_ASSERTE(pszIPAddress[0] != '\0' || usPort != 0);
#endif
		return false;
	}

	if(IsConnected())
	{
		Exit();
	}

	SetLogginMode(iLoggingMode);

	// OSP Log Receiver 와의 실제 연결 설정시에만 connect를 맺음
	if((m_iLoggingMode & TO_OSP) && !CmyAsynchSocket4Client::Init()) 
	{
		return false;
	}

	return Connect(pszIPAddress,usPort);
}

bool COSPLogConnector::SendBuffer(const TCHAR* pszBuffer,DWORD dwLen)
{
	bool bOK = true;

	// OSP Log Receiver로 전송
	if(GetLoggingMode() & TO_OSP)
	{
		bOK = SendBuffer2OSP(pszBuffer, dwLen);
		//bOK = CmyAsynchSocket4Client::SendBuffer(pszBuffer,dwLen);
		//if(!bOK)
		//{
		//	DebugPrint("%s(%s,%d) ErrCode=[%ld]\n",__FILE__,__FUNCTION__,__LINE__,::WSAGetLastError());
		//	bOK =  false;
		//}
	}
	// Local File에 저장
	if(GetLoggingMode() & TO_FILE)
	{
		bOK = SendBuffer2FILE(pszBuffer, dwLen);
		//CLogFile logFile;
		//if(logFile.Create2(m_szLoggingFileName,g_szLogDir))
		//{
		//	logFile << pszBuffer;
		//	logFile.Close();
		//}
		//else
		//	bOK =  false;

	}
	// Trace에 출력
	if(GetLoggingMode() & TO_TRACE)
	{
		DebugPrint("Log : [TO_TRACE] : %s\n",pszBuffer);
	}
	return bOK;
}

bool COSPLogConnector::SendBuffer2OSP(const TCHAR* pszBuffer,DWORD dwLen)
{
	bool bOK = CmyAsynchSocket4Client::SendBuffer(pszBuffer,dwLen);

	// OSP Log Receiver로 전송
	if(!bOK)
	{
		DebugPrint("%s(%s,%d) ErrCode=[%ld]\n",__FILE__,__FUNCTION__,__LINE__,::WSAGetLastError());
	}
	return bOK;
}
bool COSPLogConnector::SendBuffer2FILE(const TCHAR* pszBuffer,DWORD dwLen)
{
	bool bOK = true;

	// Local File에 저장
	CLogFile logFile;
	if(logFile.Create2(m_szLoggingFileName,g_szLogDir))
	{
		logFile << pszBuffer;
		logFile.Close();
	}
	else 
		bOK = false;

	if(!bOK)
	{
		DebugPrint("%s(%s,%d) ErrCode=[%ld]\n",__FILE__,__FUNCTION__,__LINE__,::WSAGetLastError());
	}

	return bOK;
}

bool COSPLogConnector::CheckEvent(const DWORD& dwTimeout)
{
	if(!(GetLoggingMode() & TO_OSP))
		return true;
	return CmyAsynchSocket4Client::CheckEvent(dwTimeout);
}


