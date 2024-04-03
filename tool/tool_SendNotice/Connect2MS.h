// Connect2MS.h

#pragma once

#include "myAsynchSocket4Client.h"

class CConnect2MS : public CmyAsynchSocket4Client
{
public:
	CConnect2MS(void);
	virtual ~CConnect2MS(void);

	bool Init();
	bool Exit();

	virtual int OnConnect(DWORD Event);
	virtual int OnClose(DWORD Event);

	CALLBACK_RECV_FN GetCallback(){return OnReceivedPacketEx;}

	static int DispatchPacketChunk(TCHAR* pszBuf,int nReceived);
	static int OnReceivedPacketEx(TCHAR* pszBuf,int nReceived);

};
