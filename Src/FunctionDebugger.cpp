#include "StdAfx.h"
#include "functiondebugger.h"

CFunctionDebugger::CFunctionDebugger(TCHAR* pszFunctionName) : m_pszFunctionName(pszFunctionName)
{
	SC_TRACE("============================================================\n");
	SC_TRACE2(m_pszFunctionName,"() Start\n"); 
}

CFunctionDebugger::~CFunctionDebugger(void)
{
	SC_TRACE2(m_pszFunctionName,"() End\n");
	SC_TRACE("============================================================\n");
}
