// MyStackWalker.h

#pragma once

#include "..\common\stackwalker.h"

class CMyStackWalker : public StackWalker
{
public:
	CMyStackWalker(void);
	CMyStackWalker(DWORD dwProcessId, HANDLE hProcess);
	virtual void OnOutput(LPCSTR szText);
};
