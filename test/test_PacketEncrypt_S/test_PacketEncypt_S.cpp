// test_PacketEncypt_S.cpp : 콘솔 응용 프로그램에 대한 진입점을 정의합니다.
//

#include "stdafx.h"

#include "../../include/nProtect/CSAuth.h"
#include "DebugPrint.h"

#include <Windows.h>
#include "Timer.h"

#pragma comment(lib,"CSAuth.lib")
#pragma comment(lib,"ws2_32.lib")

int _tmain(int argc, _TCHAR* argv[])
{

	DebugInit();

	InitPacketProtect("123.456",1);



	TCHAR szBuf[10000] = "1234567890ABCDEFGHIJKLMNOPQRSTUVWXYZABCDEFGHIJKLMNOPQRSTUVWXYZABCDEFGHIJK";//LMNOPQRSTUVWXYZ1234567890ABCDEFGHIJKLMNOPQRSTUVWXYZABCDEFGHIJKLMNOPQRSTUVWXYZABCDEFGHIJKLMNOPQRSTUVWXYZ";
	DWORD dwLen = _tcslen(szBuf);
	DWORD dwPacketLen = 0;

	DebugPrint("szBuf=[%s] nLen=[%d]\n",szBuf,dwLen);

	DWORD dwTick = 0;
	DWORD dwTick2 = 0;

	timeBeginPeriod(1);

	for(int i=1;i<9000;++i)
	{
		memset(szBuf,0,sizeof(szBuf));
		for(int j=0;j<i;++j)
		{
			szBuf[j] = 'X';
		}
		dwLen = _tcslen(szBuf);

		dwTick = latale::GetTickCount();

		CCSAuth   csa;
		csa.Init();

		dwPacketLen = csa.EncryptPacket(szBuf,dwLen);

		dwTick2 = latale::GetTickCount();

		DebugPrint("[%d]-[%d]=[%d] [%d]-[%d]=[%d]\n",dwPacketLen,dwLen,dwPacketLen - dwLen,dwTick2,dwTick,dwTick2-dwTick);
		//printf("[%d]-[%d]=[%d] szBuf=[%s] \n",dwPacketLen,dwLen,dwPacketLen - dwLen,szBuf);

		//csa.DecryptClientPacket(szBuf,dwPacketLen);
		//DebugPrint("szBuf=[%s] nLen=[%d]\n",szBuf,dwPacketLen);


	}

	timeEndPeriod(1);
	return 0;
}

