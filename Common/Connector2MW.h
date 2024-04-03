// Connector2MW.h

#pragma once

#include "../Common/ConnectOnly.h"

class CConnector2MW : public CConnectOnly
{
public:
	CConnector2MW(void);
	virtual ~CConnector2MW(void);

	virtual bool OnConnect();
	virtual bool OnClose();

	void SendLogout(CSessionContext* pSessionContext,UINT16 uiServerID,int iOSPMode);

	bool LoadConfig(TCHAR* pszIniFile);

	// configure
	int		GetMode(){return m_iMode;}
	const TCHAR*	GetIP(){return m_sIP.c_str();}
	USHORT	GetPort(){return m_usPort;}

	//bool	CheckMode(){return GetMode() > MODE_LOCAL;}
	bool	CheckMode(){return GetMode() == MODE_GAMEPOT;}

	enum {MODE_LOCAL,MODE_OSP,MODE_GAMEPOT,MAX_MODE};

private:

	int m_iMode;				// 0(Local),1(OSPLogin),2(GamePot)
	string m_sIP;
	USHORT m_usPort;
};

extern CConnector2MW g_Connector2MW;
