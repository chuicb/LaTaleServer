// MonsterAPI.cpp


#include "stdafx.h"
#include "MonsterAPI.h"

#include "UDPSocket4Monster.h"

#include "MonsterThread.h"

CMonsterThread g_MonsterThread;

const int MONSTER_SERVERSTATUS_ON = 1;
const int MONSTER_SERVERSTATUS_OFF = 0;


CUDPSocket4Monster g_UDPSocket4Monster;

// Monster 연동 여부 결정
int		g_iConnectMonster_Mode = 0;							// 기본값 : 연동 안함

TCHAR	g_szMonsterUDP_IP[30]	= "127.0.0.1";
USHORT	g_usMonsterUDP_Port		= 6769;
DWORD	g_dwMonsterUDP_Period	= 10000L;					// STATUS 패킷 전송 주기

USHORT	g_usUDPPort4Monster = 10005;						// Monster로부터의 M2G_COMMAND 수신용 포트


// for BigMonster
TCHAR	g_szReservedFields_Init[1024] = "-";
TCHAR	g_szReservedFields_Temp[1024] = "";
int		g_iPID = 0;
int		g_iVerMajor = 0;
int		g_iVerMinor = 0;


void Monster_LoadConfig(TCHAR* pszIniFile)
{
	if(!pszIniFile) return;

	TCHAR* pszSection = _T("Monster");

	g_iConnectMonster_Mode = GetPrivateProfileInt(pszSection,"Mode",g_iConnectMonster_Mode,pszIniFile);
	GetPrivateProfileString(pszSection,"IP",g_szMonsterUDP_IP,g_szMonsterUDP_IP,30,pszIniFile);
	g_usMonsterUDP_Port = (USHORT)GetPrivateProfileInt(pszSection,"Port",g_usMonsterUDP_Port,pszIniFile);
	g_dwMonsterUDP_Period = GetPrivateProfileInt(pszSection,"SendStatusPeriod",g_dwMonsterUDP_Period,pszIniFile);
}

bool Monster_Init(TCHAR* pszMonsterIP,USHORT usPort,DWORD dwPeriod4SendServerStatus /*= 10000*/)
{
	if(!g_UDPSocket4Monster.Init())
	{
		return false;
	}

	g_UDPSocket4Monster.SetPeriod4SendServerStatus(dwPeriod4SendServerStatus);

	if(!g_UDPSocket4Monster.Create())
	{
		return false;
	}

	g_UDPSocket4Monster.SetPeerInfo(pszMonsterIP,usPort);

	if(!g_MonsterThread.Create((LPVOID)&g_MonsterThread))
		return false;

	g_MonsterThread.Run();


	return true;
}

bool Monster_Exit()
{
	g_MonsterThread.Stop();
	g_MonsterThread.WaitForStop(3000L);

	bool bOK = g_UDPSocket4Monster.Close();

	bOK = g_UDPSocket4Monster.Exit();

	return bOK;
}

//int Monster_SendServerStatus(int /*iServerID*/, int iServerStatus,int iCurrentUsers)
//{
//#ifdef _BIG_MONSTER
//	return BigMonster_SendServerStatus(iServerStatus,iCurrentUsers);
//#else
//	// g_usUDPPort4Monster(10005)는 해당 서버의 ID로 대신 사용된다
//	return g_UDPSocket4Monster.Send_G2M_Status(g_usUDPPort4Monster,iServerStatus,iCurrentUsers);
//#endif
//}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// BigMonster


//int BigMonster_Desc_Init(TCHAR* pszDesc)
//{
//	if(pszDesc || pszDesc[0])
//		_tcscpy(g_szReservedFields_Init,pszDesc);
//	else
//		ZeroMemory(g_szReservedFields_Init,sizeof(g_szReservedFields_Init));
//
//	ZeroMemory(g_szReservedFields_Temp,sizeof(g_szReservedFields_Temp));
//
//}
#include "../ospapi/OSPAPI.h"
#include "../ospapi/OSPPacket.h"
void BigMonster_Desc_Init()
{
	_tcscpy(g_szReservedFields_Temp,"DES=");
}

int BigMonster_Desc_Add(TCHAR* pszKey,TCHAR* pszValue)
{
	if(g_szReservedFields_Temp[0] != '\0')
	{
		_tcscat(g_szReservedFields_Temp,":");
	}

	_tcscat(g_szReservedFields_Temp,pszKey);
	_tcscat(g_szReservedFields_Temp,"=[");
	_tcscat(g_szReservedFields_Temp,pszValue);
	_tcscat(g_szReservedFields_Temp,"]");

	return _tcslen(g_szReservedFields_Temp);
}
int BigMonster_Desc_Add(TCHAR* pszKey,int iValue)
{
	if(g_szReservedFields_Temp[0] != '\0')
	{
		_tcscat(g_szReservedFields_Temp,":");
	}
	_tcscat(g_szReservedFields_Temp,pszKey);
	_tcscat(g_szReservedFields_Temp,"=[");

	TCHAR szValue[100];
	_itot(iValue,szValue,10);
	_tcscat(g_szReservedFields_Temp,szValue);
	_tcscat(g_szReservedFields_Temp,"]");

	return _tcslen(g_szReservedFields_Temp); 
}

int BigMonster_SendServerStatus(int iServerStatus,int iCurrentUsers)
{
#ifdef _BIG_MONSTER
	TCHAR szDesc[2048] = "";

	_tcscpy(szDesc,g_szReservedFields_Init);
	_tcscat(szDesc,";");

	COSPPacket ospPacket;
	TCHAR* pstr = ospPacket.EncodeToActozString(g_szReservedFields_Temp);

	_tcscat(szDesc,pstr);

	return g_UDPSocket4Monster.Send_G2M_Status_BigMonster(g_usUDPPort4Monster,iServerStatus,iCurrentUsers,szDesc);
#else
	return g_UDPSocket4Monster.Send_G2M_Status(g_usUDPPort4Monster,iServerStatus,iCurrentUsers);
#endif
}

// szReservedFields ::= <PID>;<VER>;<DES>
int	BigMonster_SetAdditionalInfo(int iPID,int iVer_Major,int iVer_Minor)
{
	g_iPID = iPID;
	g_iVerMajor = iVer_Major;
	g_iVerMinor = iVer_Minor;

	_stprintf(g_szReservedFields_Init,"PID=%d;VER=%d.%d",iPID,iVer_Major,iVer_Minor);
	ZeroMemory(g_szReservedFields_Temp,sizeof(g_szReservedFields_Temp));

	return _tcslen(g_szReservedFields_Init);
}
