// Connector2MW.cpp

#include "StdAfx.h"
#include "Connector2MW.h"
#include "PacketComposer2.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

CConnector2MW	g_Connector2MW;

CConnector2MW::CConnector2MW(void) : m_usPort(DEFAULT_MW_SERVER_PORT),m_iMode(MODE_LOCAL)
{
	m_sIP.clear();
}

CConnector2MW::~CConnector2MW(void)
{
}

bool CConnector2MW::LoadConfig(TCHAR* pszIniFile)
{
	// MW에 대한 설정
	//{	
		TCHAR* pszMWSection = "Global";
		TCHAR szTemp[100];

		m_iMode = (SERVER_PORT)GetPrivateProfileInt(pszMWSection,"MW_MODE",m_iMode,pszIniFile);

		GetPrivateProfileString(pszMWSection,"MW_IP","",szTemp,100,pszIniFile);
		m_sIP = szTemp;
		m_usPort = (SERVER_PORT)GetPrivateProfileInt(pszMWSection,"MW_PORT",m_usPort,pszIniFile);
	//}

	// rewrite
	//{
		_itot(m_iMode,szTemp,10);
		WritePrivateProfileString(pszMWSection,"MW_MODE",szTemp,pszIniFile);
		WritePrivateProfileString(pszMWSection,"MW_IP",m_sIP.c_str(),pszIniFile);
		_itot(m_usPort,szTemp,10);
		WritePrivateProfileString(pszMWSection,"MW_PORT",szTemp,pszIniFile);
	//}

	return true;
}

bool CConnector2MW::OnConnect()
{
	if(!CConnectOnly::OnConnect())
		return false;


	DebugPrint("Connector2MW::OnConnect() : IP=[%s:%d] Mode=[%d] \n",GetIP(),GetPort(),GetMode());


	return true;
}

bool CConnector2MW::OnClose()
{
	if(!CConnectOnly::OnClose())
		return false;

	return true;
}

void CConnector2MW::SendLogout(CSessionContext* pSessionContext,UINT16 uiServerID,int iOSPMode)
{
	assert(pSessionContext);
	if(!pSessionContext)
		return;
	
	// LOGOUT ==> MW 
	if(iOSPMode == 2)		// GamePot(JP)
	{
		// ID,iCafeID,ServerID,loginTime,PlayTime,IP
		int					iCafeID = pSessionContext->GetCafeID();
		TIMESTAMP_STRUCT	tmLogin = {0,};
		int					iPlayMinute = 0;

		time_t tmsLoginTime = pSessionContext->GetConnectTime();
		if(tmsLoginTime > 0)
		{
			struct tm * ptm;
			ptm = ::localtime(&tmsLoginTime);
			if(ptm)
			{
				tmLogin.year	= (SQLSMALLINT)ptm->tm_year+1900;
				tmLogin.month	= (SQLSMALLINT)ptm->tm_mon+1;
				tmLogin.day		= (SQLSMALLINT)ptm->tm_mday;
				tmLogin.hour	= (SQLSMALLINT)ptm->tm_hour;
				tmLogin.minute	= (SQLSMALLINT)ptm->tm_min;
				tmLogin.second	= (SQLSMALLINT)ptm->tm_sec;
			}
		}
		time_t tmsCurTime = 0;
		time(&tmsCurTime);
		double elapsed_time = difftime( tmsCurTime, tmsLoginTime ) + 30.f;		// 분단위로 반올림 지원
		iPlayMinute = max(0,(int)(elapsed_time/60.f));

		SENDPACKET2MW_BEGIN(AUTH_SMW_LOGOUT)
			packet.PushBack(pSessionContext->GetID(),MAX_LEN_ID);
			packet.PushBack(pSessionContext->GetIP(),LEN_IP+1);
			packet << iCafeID << uiServerID;
			packet.PushBack((BYTE*)&tmLogin,sizeof(tmLogin));
			packet << iPlayMinute;
		SENDPACKET2MW_END()
	}
}
