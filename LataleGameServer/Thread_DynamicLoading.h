#pragma once

#include "Thread.h"

extern DWORD WINAPI DynamicLoadingThreadProc_(LPVOID lpData);


class CDynamicLoadingJobMsg : public CPacketComposer
{
public:
	CDynamicLoadingJobMsg(void);
	virtual ~CDynamicLoadingJobMsg(void);

	virtual void Init(const unsigned int& packetID);
};


class CThread_DynamicLoading  : public CThread
{
public:
	CThread_DynamicLoading(void);
	virtual ~CThread_DynamicLoading(void);


	static bool ProcJob(int iMsgID, const TCHAR* pBuffer,const DWORD& dwLen);

	DWORD WINAPI ThreadProc(LPVOID /*lpData*/);
	bool Create()
	{
		return CThread::Create(DynamicLoadingThreadProc_,this);
	}

	CDynamicLoadingJobMsg* GetJobMsg() { return &m_DynamicLoadingJobMsg; }

private:
	
	CDynamicLoadingJobMsg m_DynamicLoadingJobMsg;
	
	bool OnStartup();
	bool OnCleanup();

};

