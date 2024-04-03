// OSPConnectorThread.h

#pragma once

#include "Thread.h"

class COSPConnectorThread : public CThread
{
public:
	COSPConnectorThread(void);
	virtual ~COSPConnectorThread(void);

	bool OnStartup();
	bool OnCleanup();


	DWORD WINAPI ThreadProc(LPVOID lpData);

};


extern DWORD WINAPI OSPConnectorThreadProc_(LPVOID lpData);
