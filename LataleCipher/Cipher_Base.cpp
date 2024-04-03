// Cipher_Base.cpp

#include "StdAfx.h"
#include "Cipher_Base.h"

CCipher_Base::CCipher_Base() 
{ 
}

CCipher_Base::~CCipher_Base(void)
{
}

bool CCipher_Base::SetKey(BYTE* pszKey,DWORD dwLen)
{
	pszKey;
	dwLen;

	return true;
}

bool CCipher_Base::SetInfo(LPVOID lpData,DWORD dwLen)
{
	lpData;
	dwLen;

	return true;
}

DWORD CCipher_Base::Encrypt(BYTE* pszData,DWORD dwLen,int iKeyValue)
{
	pszData;
	iKeyValue;

	return dwLen;
}

DWORD CCipher_Base::Decrypt(BYTE* pszData,DWORD dwLen,int iKeyValue)
{
	pszData;
	iKeyValue;

	return dwLen;
}


DWORD CCipher_Base::GetLastError()
{
	return 0;
}

bool CCipher_Base::GetClientDynCode(int& nCodeIndex,BYTE** pClientDynCode,int& nCodeLen)
{
	nCodeIndex;
	pClientDynCode;
	nCodeLen;
	return true;
}

int CCipher_Base::LoadDynCode(TCHAR* pszServerDynCodeBin,TCHAR* pszClientDynCodeBin)
{
	pszServerDynCodeBin;
	pszClientDynCodeBin;
	return 0;
}

bool CCipher_Base::SetClientDynCode(BYTE* pClientDynCode,int& nCodeLen)
{
	pClientDynCode;
	nCodeLen;
	return true;
}