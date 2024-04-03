// MyStackWalker.cpp

#include "StdAfx.h"
#include "MyStackWalker.h"
#include <stdio.h>

CMyStackWalker::CMyStackWalker(void) : StackWalker(0xF,NULL,GetCurrentProcessId(),GetCurrentProcess())
{
}

CMyStackWalker::CMyStackWalker(DWORD dwProcessId, HANDLE hProcess) : StackWalker(dwProcessId, hProcess)
{
}

void CMyStackWalker::OnOutput(LPCSTR szText) 
{ 
#ifdef _DEBUG
	_tprintf(szText); 
#else
	ErrorLog(szText);
#endif	

	StackWalker::OnOutput(szText); 
}