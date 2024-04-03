#include "stdafx.h"
#include "PacketID.h"
#include "Connector4SubLogic.h"

#include "../LataleMapLoader/LataleVersionDef.h"

CConnector4SubLogic g_connector;

TCHAR g_szEKey[100] = "";

int _tmain(int argc, _TCHAR* argv[])
{
	TCHAR* pszParam[2] = {0,};

	pszParam[0] = argv[1];
	pszParam[1] = argv[2];
	_tcscpy(g_szEKey,argv[3]); 

	g_connector.Init();

	g_connector.Connect("hoshim",10000);

	g_connector.CheckEvent(100);


	CPacketComposer packet(AUTH_CS_LOGIN_EX);
	packet << (UINT32)0;
	packet << (UINT16)VER_MAJOR;
	packet << (UINT16)VER_MINOR;


	UINT8 lenParam[2] = {0,};

	lenParam[0] = _tcslen(pszParam[0]);		// ID
	lenParam[1] = _tcslen(pszParam[1]);		// PW or AUTHCODE
	
	// ID,PW
	packet << (UINT8)(lenParam[0]+1);
	packet.PushBack(pszParam[0],lenParam[0]+1);		// ID

	packet << (UINT8)(lenParam[1]+1);
	packet.PushBack(pszParam[1],lenParam[1]+1);		// PW or AUTHCODE

	g_connector.SendBufferEx(packet.GetBuffer(),packet.GetLength());

	while (true) 
	{
		g_connector.CheckEvent(10);

		if(g_connector.IsConnected())
		{
			g_connector.SendFromQueue();
		}
	}

	g_connector.Exit();

	return 0;
}

