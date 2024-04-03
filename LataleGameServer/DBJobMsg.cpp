#include "StdAfx.h"
#include "DBJobMsg.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

CDBJobMsg::CDBJobMsg(void) : CPacketComposer(0), m_ClientSocket(INVALID_SOCKET),m_uiMsgID(0),m_dwCreateTime(0L)
{
}

CDBJobMsg::~CDBJobMsg(void)
{
}

void CDBJobMsg::Init(const unsigned int& packetID,const SOCKET& s /* = INVALID_SOCKET */)
{
	m_ClientSocket = s;
	m_uiMsgID = 0;
	m_dwCreateTime = 0;
	CPacketComposer::Init(packetID);
}