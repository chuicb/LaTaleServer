// LataleCipherLib.cpp
//

#include "stdafx.h"
#include "../LataleCipher/LataleCipher.h"
#include <stdio.h>

#pragma message (">>>> LATALE_CIPHER_LIB" "\n")

#define USING_EXTERN_C		extern "C" 


#ifdef LATALE_CIPHER_DLL

#else

	#include "../LataleCipher/Cipher_None.h"
	#include "../LataleCipher/Cipher.h"

	#ifdef LC_NPROTECT
		#include "../LataleCipher/Cipher_nProtect.h"
	#elif LC_SNDC
		#include "../LataleCipher/Cipher_SNDC_C.h"
	#endif

	CCipher_Base* g_pLataleCipher = NULL;
#endif

USING_EXTERN_C LATALECIPHER_API bool Cipher_Init(int iMode)
{
	//{
		if(!g_pLataleCipher)
		{
			switch(iMode) 
			{
				case CIPHER_LIB_SIMPLE:
					g_pLataleCipher = new CCipher();
					break;
#ifdef LC_NPROTECT
				case CIPHER_LIB_NPROTECT:
					g_pLataleCipher = new CCipher_nProtect();
					break;
#elif LC_SNDC
				case CIPHER_LIB_SNDC:
					g_pLataleCipher = new CCipher_SNDC_C();
					break;
#endif
				case CIPHER_LIB_NONE:
				default:
					g_pLataleCipher = new CCipher_None();
					break;
			}

			if(g_pLataleCipher)
			{
				if(!g_pLataleCipher->SetKey((BYTE*)LATALE_CIPHER_KEY,(DWORD)_tcslen(LATALE_CIPHER_KEY)))
				{
					return false;
				}
				OutputDebugString("C_Init() OK\n");

				return true;
			}
			else
			{
				OutputDebugString("g_pLataleCipher == NULL\n");
			}
		}
	//}

	return false;
}

USING_EXTERN_C LATALECIPHER_API LPVOID Cipher_LibInit(LPVOID pParam1,LPVOID pParam2)
{
	pParam1;
	pParam2;

	return 0;
}

USING_EXTERN_C LATALECIPHER_API bool Cipher_SetClientDynCode(BYTE* pClientDynCode,int& nCodeLen)
{
	pClientDynCode;
	nCodeLen;

#ifdef LC_SNDC
	if(g_pLataleCipher)
	{
		//if(CIPHER_LIB_SNDC == Cipher_GetMode()) 
		//{
			if(g_pLataleCipher->SetClientDynCode(pClientDynCode,nCodeLen))
			{
				return true;
			}
		//}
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
	if(!g_pLataleCipher) return 0;
	return g_pLataleCipher->GetMode();
}

USING_EXTERN_C LATALECIPHER_API bool Cipher_SetInfo(LPVOID lpData,DWORD dwLen)
{
	if(!g_pLataleCipher) return 0;
	return g_pLataleCipher->SetInfo(lpData,dwLen);
}

USING_EXTERN_C LATALECIPHER_API bool Cipher_SetKey(BYTE* pszKey,DWORD dwLen)
{
	if(!g_pLataleCipher) return 0;
	return g_pLataleCipher->SetKey(pszKey,dwLen);
}

USING_EXTERN_C LATALECIPHER_API DWORD Cipher_Encrypt(BYTE* pszData,DWORD dwLen,int iKeyValue)
{
	if(!g_pLataleCipher) return 0;
	return g_pLataleCipher->Encrypt(pszData,dwLen,iKeyValue);
}

USING_EXTERN_C LATALECIPHER_API DWORD Cipher_Decrypt(BYTE* pszData,DWORD dwLen,int iKeyValue)
{
	if(!g_pLataleCipher) return 0;
	return g_pLataleCipher->Decrypt(pszData,dwLen,iKeyValue);
}

USING_EXTERN_C LATALECIPHER_API DWORD Cipher_GetLastError()
{
	if(!g_pLataleCipher) return 0;
	return g_pLataleCipher->GetLastError();
}
