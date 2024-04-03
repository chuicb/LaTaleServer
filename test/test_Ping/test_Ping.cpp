// test_Ping.cpp : 콘솔 응용 프로그램에 대한 진입점을 정의합니다.
//

#include "stdafx.h"

#include "LTPing2.h"

int _tmain(int argc, _TCHAR* argv[])
{
	if (argc != 2)
	{
		printf("Usage: CPing HostName | IPAddress\n");
		return -1;
	}

	CPingReply pr2;
	CLTPing2 p2;

	int iRet = 0;

	if(p2.Init())
	{
		for (int i=0;i<100;++i)
		{
			iRet = p2.Ping2(argv[1], pr2,200);

			if(iRet >= 0)
			{
				printf("%d.%d.%d.%d, replied in RTT:%dms \n", 
					pr2.Address.S_un.S_un_b.s_b1, pr2.Address.S_un.S_un_b.s_b2, pr2.Address.S_un.S_un_b.s_b3, 
					pr2.Address.S_un.S_un_b.s_b4, pr2.RTT);
			}
			else if(iRet == -1)
			{
				printf("timout ... \n");
			}
			else if(iRet == -2)
			{
				printf("Failed in call to ping, GetLastError returns: %d \n", p2.GetLastError());
			}
			else
			{
				printf("Failed in call to ping, GetLastError returns: %d \n", p2.GetLastError());
			}

			Sleep(1000); 
		}
		p2.Exit();
	}
}

//#include <stdio.h>
//#include "ICMPEcho.h"
//
//int _tmain(int argc, _TCHAR* argv[])
//{
//	int iTime = 0;
//	CICMPEcho ping;
//
//	if(ping.Init())
//	{
//		for(int i=0;i<100;++i)
//		{
//			iTime = ping.Ping(argv[1],5000);
//			if(iTime >= 0)
//			{
//				printf("pingtime : %d \n",iTime);
//			}
//			else if(iTime == -1)
//			{
//				printf("time out...\n");
//			}
//			else if(iTime == -2)
//			{
//				printf("Can't resolve the ip address(%s)...\n",argv[1]);
//			}
//			else
//			{
//				printf("system error.\n");
//			}
//
//			Sleep(1000);
//		}
//
//		ping.Exit();
//	}
//
//	return 0;
//}

//
//
//#include "LTPing.h"
//
//int _tmain(int argc, _TCHAR* argv[])
//{
//
//	CLTPing ping;
//
//	if(ping.Init())
//	{
//#if 1
//		int iTime = 0;
//		for(int i=0;i<100;++i)
//		{
//			//iTime = ping.Ping("www.latale.jp",1000);
//			iTime = ping.Ping(argv[1],1000);
//			if(iTime >= 0)
//			{
//				printf("pingtime : %d \n",iTime);
//			}
//			else if(iTime == -1)
//				printf("timeout\n");
//			else 
//				printf("system error\n");
//
//			Sleep(1);
//		}
//#else
//		ping.Process(argv[1]);
//#endif
//		ping.Exit();
//	}
//
//	return 0;
//}
//
