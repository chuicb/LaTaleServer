#pragma once

#include "Socket4UDP.h"

class CUDPSocket4Monster : public CSocket4UDP
{
public:
	CUDPSocket4Monster(void);
	virtual ~CUDPSocket4Monster(void);

	int Send_G2M_Status_BigMonster(int iServerID, int iServerStatus, int iCurrentUsers,TCHAR* pszReservedFields);

	int Send_G2M_Status(int iServerID, int iServerStatus, int iCurrentUsers);
	int Recv_M2G_Command();

	void SetPeriod4SendServerStatus(DWORD dwTime = 10000)
	{
		m_dwPeriod4SendServerStatus = dwTime;
	}
	DWORD GetPeriod4SendServerStatus(){return m_dwPeriod4SendServerStatus;}

	void SetPeerInfo(TCHAR* pszPeerIP,USHORT usPeerPort);
	TCHAR* GetPeerIP(){return m_szMonsterIP;}
	USHORT GetPeerPort(){return m_usPeerPort;}

private:
	DWORD m_dwPeriod4SendServerStatus;
	TCHAR m_szMonsterIP[20];
	USHORT m_usPeerPort;
};
