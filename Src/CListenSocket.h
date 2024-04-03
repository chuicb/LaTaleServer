// CListenSocket.h: interface for the CListenSocket class.
//
//////////////////////////////////////////////////////////////////////

#pragma once


#include "basetypes.h"

class CListenSocket
{
public:
	SOCKET Accept();
	bool Create(UINT16 serverPort);
	void Close();
	CListenSocket();
	virtual ~CListenSocket();

	static bool IsConnectable(){return m_bConnecable;}
	static void SetConnectable(bool bConnectable = true){m_bConnecable = bConnectable;}

private:
	SOCKET m_Socket;

	static bool m_bConnecable;
};

#define ERRORCHECK(x) (SOCKET_ERROR == x)