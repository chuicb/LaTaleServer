// CSocket.h: interface for the CSocket class.
//
//////////////////////////////////////////////////////////////////////

#pragma once

#include "basetypes.h"

class CSocket
{
public:
	CSocket();
	virtual ~CSocket();
private:
	SOCKET m_Socket;
};

