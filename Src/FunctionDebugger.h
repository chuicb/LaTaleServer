#pragma once

class CFunctionDebugger
{
public:
	CFunctionDebugger(TCHAR* pszFunctionName);
	virtual ~CFunctionDebugger(void);
private:
	TCHAR* m_pszFunctionName;
};



/*
 using:

	int OnPacketHandler1()
	{
		CFunctionDebugger("OnPacketHandler1");
		//...
	}
	
 */