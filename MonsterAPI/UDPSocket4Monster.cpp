#include "StdAfx.h"

#include "MonsterAPI.h"
#include "UDPSocket4Monster.h"

CUDPSocket4Monster::CUDPSocket4Monster(void) : m_dwPeriod4SendServerStatus(10000L)
{
	memset(&m_szMonsterIP,0,sizeof(m_szMonsterIP));
	m_usPeerPort = 0;
}

CUDPSocket4Monster::~CUDPSocket4Monster(void)
{
}

void CUDPSocket4Monster::SetPeerInfo(TCHAR* pszPeerIP,USHORT usPeerPort)
{
	if(pszPeerIP)
		_tcsncpy(m_szMonsterIP,pszPeerIP,20);
	m_usPeerPort = usPeerPort;
}

// iServerID(MonsterUDPPort#) 는 MSA에서 해당 서버 구별자로 사용됨
int CUDPSocket4Monster::Send_G2M_Status(int iServerID,int iServerStatus,int iCurrentUsers)
{
	return Send_G2M_Status_BigMonster(iServerID,iServerStatus,iCurrentUsers,NULL);
}

// return value : 0(error), 1(shutdown) , 2(Refresh current Users)
int CUDPSocket4Monster::Recv_M2G_Command()
{
	TCHAR szBuf[MAX_PATH];

	int nRead = RecvFrom(szBuf,MAX_PATH);
	if(nRead > 0)
	{
		if(g_iConnectMonster_Mode == 2)		// 연동 + SendLog + RecvLog
		{
			_tcscat(szBuf,"\n");
			OutputDebugString(szBuf);
		}

		int iCommandID = 0;
		int iSubCommandID = 0;

		_stscanf(szBuf,"%d %d",&iCommandID,&iSubCommandID);
		
		if(iCommandID == MONSTER_M2G_COMMAND)
		{
			return iSubCommandID;
		}
	}

	return 0;
}

int CUDPSocket4Monster::Send_G2M_Status_BigMonster(int iServerID, int iServerSTatus, int iCurrentUsers,TCHAR* pszReservedFields)
{
	TCHAR szBuf[MAX_PATH];

	if(pszReservedFields && pszReservedFields[0] != '\0')
		_stprintf(szBuf,"%d %d %d %d %s\r\n",MONSTER_G2M_STATUS,iServerID,iServerSTatus,iCurrentUsers,pszReservedFields);	
	else
		_stprintf(szBuf,"%d %d %d %d\r\n",MONSTER_G2M_STATUS,iServerID,iServerSTatus,iCurrentUsers);	

	int nLen = (int)_tcslen(szBuf);				// to be included separator('\r\n')
	int nSent = 0;
	nSent = SendTo(m_szMonsterIP,m_usPeerPort,szBuf,nLen);
	if(nSent != nLen)
	{
		assert(false && "nSent != nLen");
		return nSent;
	}

	if(g_iConnectMonster_Mode == 2)			// 연동 + SendLog + RecvLog
	{
		OutputDebugString(szBuf);
	}

	return nSent;
}