#pragma once

class CSynchContext
{
public:

	CSynchContext(void) : m_uiCharID(0),m_Socket(INVALID_SOCKET){}
	CSynchContext(CHARID charID,SOCKET sock) : m_uiCharID(charID),m_Socket(sock){}
	virtual ~CSynchContext(void){}

	CHARID GetCharID(){return m_uiCharID;}
	SOCKET GetSocket(){return m_Socket;	}

private:
	CHARID m_uiCharID;
	SOCKET m_Socket;
};
