// ICMPEcho.h

#pragma once

#include <winsock2.h>
#include <iphlpapi.h>
#include <icmpapi.h>

class CICMPEcho
{
public:
	CICMPEcho(void);
	~CICMPEcho(void);

	bool Init();
	int Ping(TCHAR* pszRemoteAddress, int iPingTimeout);
	void Exit();

	DWORD GetLastError(){return m_dwLastError;}

private:
	unsigned long ResolveIP(TCHAR* pszIP);
	unsigned long ResolveName(TCHAR* pszHostName);
	//TCHAR* GetIP(unsigned long ulIP_HostOrder);

private:
	HANDLE m_hICMP;
	unsigned long m_ulIPAddr_NetworkOrder;
	DWORD	m_dwLastError;

};
