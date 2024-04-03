// DBJobMsg.h

#pragma once

#include "CPacketComposer.h"

class CDBJobMsg : public CPacketComposer
{
public:
	CDBJobMsg(void);
	virtual ~CDBJobMsg(void);

	virtual void Init(const unsigned int& packetID,const SOCKET& s = INVALID_SOCKET);

	SOCKET GetClientSocket(){return m_ClientSocket;}

	void SetMsgID(UINT32 uiMsgID){m_uiMsgID = uiMsgID;}
	UINT32	GetMsgID(){return m_uiMsgID;}
	void SetCreateTime(DWORD dwTime){m_dwCreateTime = dwTime;}
	UINT32 GetCreateTime(){return m_dwCreateTime;}

private:
	UINT32	m_uiMsgID;
	DWORD	m_dwCreateTime;
	SOCKET	m_ClientSocket;
};
