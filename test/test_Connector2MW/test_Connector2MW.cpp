// test_Connector2MW.cpp : 콘솔 응용 프로그램에 대한 진입점을 정의합니다.
//

#include "stdafx.h"

#include "PacketID.h"
#include "Connector2MW.h"

#include "CPacketComposer.h"

int _tmain(int argc, _TCHAR* argv[])
{
	CConnector2MW connector;

	connector.Init();

	connector.Connect("hoshim",10000);
	connector.CheckEvent(100);

	//int uiUserID = 7;
	//int uiPassport = 0;

	//CPacketComposer packet(USER_CS_IN);
	//packet << uiUserID << uiPassport;
	//
	//connector.SendBuffer(packet.GetBuffer(),packet.GetLength());

	//while (connector.CheckEvent(1)) 
	//{
	//	connector.SendFromQueue();

	//	Sleep(10);
	//	connector.SendBuffer(packet.GetBuffer(),packet.GetLength());
	//}

	while(1)
	{
		connector.CheckEvent(10);
	}

	connector.Exit();

	return 0;
}

