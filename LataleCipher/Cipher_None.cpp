// Cipher_None.cpp

#include "StdAfx.h"
#include "Cipher_None.h"

CCipher_None::CCipher_None() 
{ 
}

CCipher_None::~CCipher_None(void)
{
}

bool CCipher_None::SetKey(BYTE* pszKey,DWORD dwLen)
{
	pszKey;
	dwLen;

	return true;
}

bool CCipher_None::SetInfo(LPVOID lpData,DWORD dwLen)
{
	lpData;
	dwLen;

	return true;
}

DWORD CCipher_None::Encrypt(BYTE* pszData,DWORD dwLen,int iKeyValue)
{
	pszData;
	iKeyValue;

	return dwLen;
}

DWORD CCipher_None::Decrypt(BYTE* pszData,DWORD dwLen,int iKeyValue)
{
	pszData;
	iKeyValue;

	return dwLen;
}


DWORD CCipher_None::GetLastError()
{
	return 0;
}

bool CCipher_None::GetClientDynCode(int& nCodeIndex,BYTE** pClientDynCode,int& nCodeLen)
{
	nCodeIndex;
	pClientDynCode;
	nCodeLen;

	return true;
}

int CCipher_None::LoadDynCode(TCHAR* pszServerDynCodeBin,TCHAR* pszClientDynCodeBin)
{
	pszServerDynCodeBin;
	pszClientDynCodeBin;
	return 0;
}

bool CCipher_None::SetClientDynCode(BYTE* pClientDynCode,int& nCodeLen)
{
	pClientDynCode;
	nCodeLen;
	return true;
}