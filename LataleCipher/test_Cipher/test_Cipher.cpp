// test_Cipher.cpp : 콘솔 응용 프로그램에 대한 진입점을 정의합니다.
//


//#include "stdafx.h"
//#include "LataleCipherDefines.h"
//
//#include <Windows.h>
//#include <assert.h>
//
//// For Client
//// Static Library 를 사용한 버전
//#undef LATALE_CIPHER_DLL
//#pragma comment(lib,"LCD_3.lib")
//#include "../LataleCipher.h"
//
//int _tmain(int argc, _TCHAR* argv[])
//{
//}






///////////////////////////////////////////////////////////////////////////////
// 2008.01.14 dhpark 원본소스주석처리
///////////////////////////////////////////////////////////////////////////////

///*
#include "stdafx.h"

#include "LataleCipherDefines.h"

#include <Windows.h>
#include <assert.h>

//#include "nProtect/CSAuth.h"
//#pragma comment(lib,"CSAuth_MD.lib")

//#pragma comment(lib,"ServerCoreD.lib")
//#pragma comment(lib,"WS2_32.lib")

#if 1


#if 0
	// Static Library 를 사용한 버전
	#undef LATALE_CIPHER_DLL
	#pragma comment(lib,"LCD_1.lib")
	#include "../LataleCipher.h"
#else
	// Dynamic Library를 사용한 버전 : wrapping function(LataleCipherUtil.cpp)를 반드시 포함해야 함
	#include "../LataleCipher.h"
#endif

int _tmain(int argc, _TCHAR* argv[])
{
	if(!Cipher_Init(3))
		return -1;

	// 2008.01.10 dhpark Cipher_Init()내부에서 하고 있음
	//TCHAR szSvrDir[MAX_PATH];
	//TCHAR szCltDir[MAX_PATH];
	//_stprintf(szSvrDir, "D:\\Project\\Source\\LataleServer\\LataleServer\\bin\SNDC\DynCodeBin\\Server");
	//_stprintf(szCltDir, "D:\\Project\\Source\\LataleServer\\LataleServer\\bin\SNDC\DynCodeBin\\Client");
	//int nCount = (int)Cipher_LibInit(szSvrDir,szCltDir);
	//if(nCount < 1)
	//	return -1;

	int nCodeIndex = 0;
	BYTE* pClientDynCode = NULL;
	int nCodeLen = 0;

	if(!Cipher_GetClientDynCode(nCodeIndex,&pClientDynCode,nCodeLen))
		return -1;


	USHORT usMagicKey = Cipher_GetMode();

	BYTE szName[100] = LATALE_CIPHER_KEY;

	DWORD dwLen = _tcslen((TCHAR*)szName);

	BYTE szKey[10] = "LATALE";
	DWORD dwKeyLen = _tcslen((TCHAR*)szKey);

	DWORD dwRet = 0;
	DWORD dwError = 0;

	//CCSAuth auth;
	//auth.Init();

	//bool bOK = Cipher_SetInfo(&auth,sizeof(auth));
	//if(!bOK)
	//{
	//	assert("pfnSetInfo() failed");
	//	return -1;
	//}

#ifndef LATALE_CIPHER_DLL
	dwRet = Cipher_SetKey(szKey,dwKeyLen);
#endif

	int iKeyValue = 0;

	DWORD dwNewLen = Cipher_Encrypt(szName,dwLen,iKeyValue);
	if(dwNewLen == 0)
	{
		dwError = Cipher_GetLastError();
	}

	dwRet = Cipher_Decrypt(szName,dwNewLen,iKeyValue);
	if(dwRet == 0)
	{
		dwError = Cipher_GetLastError();		// dwError == 1 (원래 클라이언트 NPGameLib::EncryptPacket()에 의해 암호화된 패킷을 넣어주어야 함.
	}

	Cipher_Exit();
}

#else

#define LATALE_CIPHER_DLL
#include "../LataleCipher.h"

int _tmain(int argc, _TCHAR* argv[])
{
	DWORD dwError = 0;
	bool bOK = false;

	BYTE szBuf[100] = "1234567890ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	int len = strlen((TCHAR*)szBuf);

	HMODULE hModule = LoadLibrary("LataleCipherD.dll");
	if(hModule)
	{
		CIPHER_SETMODE pfnSetMode = (CIPHER_SETMODE)GetProcAddress(hModule,FN_CIPHER_SETMODE);
		if(!pfnSetMode)
		{
			dwError = GetLastError();
			FreeLibrary(hModule);
			return -1;
		}
		pfnSetMode(1);

		CIPHER_SETINFO pfnSetInfo= (CIPHER_SETINFO)GetProcAddress(hModule,FN_CIPHER_SETINFO);
		if(!pfnSetInfo)
		{
			dwError = GetLastError();
			FreeLibrary(hModule);
			return -1;
		}

		CIPHER_INIT pfnInit = (CIPHER_INIT)GetProcAddress(hModule,FN_CIPHER_INIT);
		if(!pfnInit)
		{
			dwError = GetLastError();
			FreeLibrary(hModule);
			return -1;
		}
		bOK = pfnInit();

		if(bOK)
		{
			CCSAuth auth;

			auth.Init();

			bOK = pfnSetInfo(&auth,sizeof(auth));
			if(!bOK)
			{
				assert("pfnSetInfo() failed");
				return -1;
			}


			CIPHER_SETKEY pfnSetKey= (CIPHER_SETKEY)GetProcAddress(hModule,FN_CIPHER_SETKEY);
			if(!pfnSetKey)
				goto end_lable;

			BYTE szKey[10] = "LATALE";
			DWORD dwKeyLen = _tcslen((TCHAR*)szKey);

			pfnSetKey(szKey,dwKeyLen);

			szBuf[10] = 0x00;
			szBuf[20] = 0x01;
			szBuf[30] = 0x02;

			CIPHER_ENCRYPT pfnEncrypt= (CIPHER_ENCRYPT)GetProcAddress(hModule,FN_CIPHER_ENCRYPT);
			if(!pfnEncrypt)
				goto end_lable;

			DWORD dwNewLen = pfnEncrypt(szBuf,len);

			CIPHER_DECRYPT pfnDecrypt= (CIPHER_DECRYPT)GetProcAddress(hModule,FN_CIPHER_DECRYPT);
			if(!pfnDecrypt)
				goto end_lable;

			len = pfnDecrypt(szBuf,dwNewLen);
			if(len == 0)
			{
				CIPHER_GETLASTERROR	pfnGetLastError = (CIPHER_GETLASTERROR)GetProcAddress(hModule,FN_CIPHER_GETLASTERROR);
				if(!pfnGetLastError)
					goto end_lable;

				dwError = pfnGetLastError();
			}

		}

end_lable:

		CIPHER_EXIT pfnExit = (CIPHER_EXIT)GetProcAddress(hModule,FN_CIPHER_EXIT);
		if(!pfnExit)
		{
			dwError = GetLastError();
			FreeLibrary(hModule);
			return -1;
		}
		bOK = pfnExit();

	}
	else
	{
		printf("Error=[%d]\n",GetLastError());
	}

	return 0;
}

#endif

//*/