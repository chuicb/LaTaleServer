#include "stdafx.h"
#include "../../include/Shanda/FCMsdkBase.h"

#pragma comment(lib,"../../lib/fcmsdk.lib")

int func_callback(const char* szUserID, const char* szRoleID,int iOnlineMinutes,int iOfflineMinutes)
{
	printf("call back id %s role %s ontime:%d offtime:%d\n",szUserID, szRoleID,iOnlineMinutes,iOfflineMinutes);
	return 1;

}

void func_switch(int iNeedFCM)
{
	printf("call back iNeedFCM %d\n",iNeedFCM);
}

void func_Querycallback(const char* szUserID, const char* szRoleID,int istate,int iOnlineMinutes,int iOfflineMinutes)
{
	printf("[%u] call back query id [%s] role [%s] state [%d] ontime:[%d] offtime:[%d]\n",
		GetTickCount(),szUserID, szRoleID,istate ,iOnlineMinutes,iOfflineMinutes);

}



int _tmain(int argc, _TCHAR* argv[])
{
	int nRetCode = 0;

		unsigned short gametype = 39;
		unsigned short areacode = 1;
		unsigned short serverCode = 1;

		CFCMSDKBase *pPointer = CreateSDKInstance();
		int iRet = pPointer->initFCMSDK(gametype, areacode, serverCode,&func_callback,&func_switch,&func_Querycallback);
		int time_val, time_val2;

		printf("11111111111\n");

		pPointer->FCMIDOnline("abc","abc","192.168.0.1");
		//pPointer->FCMQueryState("abc","abc","192.168.0.1",&time_val,&time_val2);
		printf("2222222\n");

		char szbuf[1000];
		while(true)
		{
			sprintf(szbuf,"%d",GetTickCount());
			pPointer->FCMQueryStateNoBlock ("abc",szbuf,"192.168.0.1");

			Sleep(1000);
		}

		pPointer->FCMIDOffline("abc","abc","192.168.0.1");

		return nRetCode;
}
