// LataleCipher.cpp
//

#include "stdafx.h"
#include "LataleCipher.h"
#include <stdio.h>

#ifdef LC_NPROTECT
	#include "Cipher_nProtect.h"
	CCipher_nProtect* g_pLataleCipher = NULL;
#elif LC_SIMPLE
	#include "Cipher.h"
	CCipher* g_pLataleCipher = NULL;
#elif LC_SNDC

	#ifdef LATALE_CIPHER_DLL
		#include "Cipher_SNDC.h"
		CCipher_SNDC* g_pLataleCipher = NULL;
	#else
		#include "Cipher_SNDC_C.h"
		CCipher_SNDC_C* g_pLataleCipher = NULL;
	#endif

#else
	#include "Cipher_None.h"
	CCipher_None* g_pLataleCipher = NULL;
#endif


#define USING_EXTERN_C		extern "C" 

#ifdef LATALE_CIPHER_DLL
	#pragma message (">>>> LATALE_CIPHER_DLL" "\n")

	#ifdef LC_NPROTECT
		#pragma comment(lib,"CSAuth_MD.lib")
	#elif LC_SNDC
		#ifdef _DEBUG
			#pragma comment(lib,"..\\Lib\\SNDC\\SDSvrDynCodeD.lib")
		#else
			#pragma comment(lib,"..\\Lib\\SNDC\\SDSvrDynCode.lib")
		#endif
	#endif

	BOOL APIENTRY DllMain(HANDLE /*hModule*/, DWORD  ul_reason_for_call, LPVOID /*lpReserved*/)
	{
		switch (ul_reason_for_call)
		{
			case DLL_PROCESS_ATTACH:
				//if(!Cipher_Init()) return FALSE;
				break;
			case DLL_THREAD_ATTACH:
			case DLL_THREAD_DETACH:
				break;
			case DLL_PROCESS_DETACH:
				//if(!Cipher_Exit()) return FALSE;
				break;
		}
		return TRUE;
	}
#else
	#pragma message (">>>> LATALE_CIPHER_LIB" "\n")
#endif

int g_nLataleCipherLevel = 1;

//USING_EXTERN_C LATALECIPHER_API TCHAR  g_szDynCodePath[MAX_PATH] = "";

USING_EXTERN_C LATALECIPHER_API bool Cipher_Init(int iMode)
{
	iMode;

	if(g_nLataleCipherLevel > 0)
	{
		if(!g_pLataleCipher)
		{

#ifdef LC_NPROTECT
			#pragma message (">>>> LC_NPROTECT : CCipher_nProtect" "\n")
			g_pLataleCipher = new CCipher_nProtect();
#elif LC_SIMPLE
			#pragma message (">>>> LC_SIMPLE : CCipher" "\n")
			g_pLataleCipher = new CCipher();
#elif LC_SNDC
			#pragma message (">>>> LC_SNDC : CCipher" "\n")
			assert(iMode == CIPHER_LIB_SNDC);
			#ifdef LATALE_CIPHER_DLL
					g_pLataleCipher = new CCipher_SNDC();		// for server
			#else
					g_pLataleCipher = new CCipher_SNDC_C();
			#endif
#else
			#pragma message (">>>> LC_NONE : CCipher_None" "\n")
			g_pLataleCipher = new CCipher_None();
#endif
		}

		if(g_pLataleCipher)
		{
			if(CIPHER_LIB_SNDC == Cipher_GetMode()) 
			{
#ifdef LATALE_CIPHER_DLL								// for server
				TCHAR szSvrDir[MAX_PATH];
				TCHAR szCltDir[MAX_PATH];

				//if(g_szDynCodePath[0] == '\0')
				{
					// %BIN% - SNDC - DynCodeBin - Server and Client
					TCHAR szPath[MAX_PATH];
					GetModuleFileName( GetModuleHandle( NULL ), szPath, MAX_PATH );
					*(_tcsrchr( szPath, '\\')) = 0;

					_stprintf(szSvrDir, "%s\\SNDC\\DynCodeBin\\Server",szPath);
					_stprintf(szCltDir, "%s\\SNDC\\DynCodeBin\\Client",szPath);
				}
				//else
				//{
				//	// configure.ini - [해당 서버 섹션] - DynCodePath 값

				//	*(_tcsrchr( g_szDynCodePath, '\\')) = 0;

				//	_stprintf(szSvrDir, "%s\\Server",g_szDynCodePath);
				//	_stprintf(szCltDir, "%s\\Client",g_szDynCodePath);

				//}

				int nCount = (int)Cipher_LibInit(szSvrDir,szCltDir);
#endif
			}
			else
			{
				if(!g_pLataleCipher->SetKey((BYTE*)LATALE_CIPHER_KEY,(DWORD)_tcslen(LATALE_CIPHER_KEY)))
				{
					return false;
				}
			}

			OutputDebugString("C_Init() OK\n");

			return true;
		}
		else
		{
			OutputDebugString("g_pLataleCipher == NULL\n");
		}
	}

	return false;
}

USING_EXTERN_C LATALECIPHER_API LPVOID Cipher_LibInit(LPVOID pParam1,LPVOID pParam2)
{
#ifdef LATALE_CIPHER_DLL
	//if(g_nLataleCipherLevel > 0)
	{
		if(g_pLataleCipher)
		{
			if(CIPHER_LIB_SNDC == Cipher_GetMode()) 
			{
				int nDynCodeCount = g_pLataleCipher->LoadDynCode((TCHAR*)pParam1,(TCHAR*)pParam2);

				return (LPVOID)nDynCodeCount;
			}
		}
	}
#endif
	return 0;
}

USING_EXTERN_C LATALECIPHER_API bool Cipher_GetClientDynCode(int& nCodeIndex,BYTE** pClientDynCode,int& nCodeLen)
{
#ifdef LATALE_CIPHER_DLL
	if(g_pLataleCipher)
	{
		if(CIPHER_LIB_SNDC == Cipher_GetMode()) 
		{
			if(g_pLataleCipher->GetClientDynCode(nCodeIndex,(BYTE**)pClientDynCode,nCodeLen))
			{
				return true;
			}
		}
	}
#else
	nCodeLen;
	pClientDynCode;
#endif


	return false;
}

USING_EXTERN_C LATALECIPHER_API bool Cipher_SetClientDynCode(BYTE* pClientDynCode,int& nCodeLen)
{
#ifdef LATALE_CIPHER_DLL
	nCodeLen;
	pClientDynCode;
#else
	if(g_pLataleCipher)
	{
		if(CIPHER_LIB_SNDC == Cipher_GetMode()) 
		{
			if(g_pLataleCipher->SetClientDynCode(pClientDynCode,nCodeLen))
			{
				return true;
			}
		}
	}
#endif

	return false;
}




USING_EXTERN_C LATALECIPHER_API bool Cipher_Exit()
{
	if(g_pLataleCipher)
	{
		delete g_pLataleCipher;
		g_pLataleCipher = NULL;
	}

	OutputDebugString("C_Exit() OK\n");

	return true;
}

// magic number
USING_EXTERN_C LATALECIPHER_API unsigned short Cipher_GetMode()
{
	if(!g_pLataleCipher || g_nLataleCipherLevel < 1) return 0;
	return g_pLataleCipher->GetMode();
}

USING_EXTERN_C LATALECIPHER_API bool Cipher_SetInfo(LPVOID lpData,DWORD dwLen)
{
	if(!g_pLataleCipher || g_nLataleCipherLevel < 1) return 0;
	return g_pLataleCipher->SetInfo(lpData,dwLen);
}

USING_EXTERN_C LATALECIPHER_API bool Cipher_SetKey(BYTE* pszKey,DWORD dwLen)
{
	if(!g_pLataleCipher || g_nLataleCipherLevel < 1) return false;
	return g_pLataleCipher->SetKey(pszKey,dwLen);
}

USING_EXTERN_C LATALECIPHER_API DWORD Cipher_Encrypt(BYTE* pszData,DWORD dwLen,int iKeyValue)
{
	if(!g_pLataleCipher || g_nLataleCipherLevel < 1) return 0;
	return g_pLataleCipher->Encrypt(pszData,dwLen,iKeyValue);
}

USING_EXTERN_C LATALECIPHER_API DWORD Cipher_Decrypt(BYTE* pszData,DWORD dwLen,int iKeyValue)
{
	if(!g_pLataleCipher || g_nLataleCipherLevel < 1) return 0;
	return g_pLataleCipher->Decrypt(pszData,dwLen,iKeyValue);
}

USING_EXTERN_C LATALECIPHER_API DWORD Cipher_GetLastError()
{
	if(!g_pLataleCipher || g_nLataleCipherLevel < 1) return 0;
	return g_pLataleCipher->GetLastError();
}
