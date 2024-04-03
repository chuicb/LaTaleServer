// Cipher.cpp

#include "StdAfx.h"
#include "Cipher.h"

CCipher::CCipher() : m_uiKey(0)
{ 
}

CCipher::~CCipher(void)
{
}

bool CCipher::SetKey(BYTE* pszKey,DWORD /*dwLen*/)
{
	m_uiKey = *pszKey;
	m_uiDeKey = *pszKey;

	//OutputDebugString("SetKey\n");

	return true;
}

bool CCipher::SetInfo(LPVOID lpData,DWORD dwLen)
{
	lpData;
	dwLen;

	return true;
}

DWORD CCipher::Encrypt(BYTE* pszData,DWORD dwLen,int iKeyValue)
{
	iKeyValue;

	DWORD dwRet = dwLen;

	if(!m_uiKey)
	{
		OutputDebugString("Key is NULL\n");
		return 0;
	}

	BYTE* pszKey= (BYTE*)(&m_uiKey);

	pszData[0] = pszData[0] ^ pszKey[0];
	for(DWORD i = 1; i < dwLen; ++i) 
	{
		//pszData[i] = pszData[i] ^ pszData[i - 1] ^ pszKey[i & 7];
		pszData[i] = pszData[i] ^ pszData[i - 1];
	}

	//m_uiKey+=iSize;

	return dwRet;
}

DWORD CCipher::Decrypt(BYTE* pszData,DWORD dwLen,int iKeyValue)
{
	iKeyValue;

	DWORD dwRet = dwLen;

	if(!m_uiDeKey)
	{
		OutputDebugString("Key is NULL\n");
		return 0;
	}

	DWORD i;

	BYTE* pszKey= (BYTE*)(&m_uiDeKey);
	BYTE source;
	BYTE next_source;

	source = pszData[0];
	pszData[0] = pszData[0] ^ pszKey[0];
	for (i = 1; i < dwLen; ++i) 
	{
		next_source = pszData[i];
		//pszData[i] = pszData[i] ^ source ^ pszKey[i & 7];
		pszData[i] = pszData[i] ^ source;
		source = next_source;
	}

	//m_uiDeKey+=iSize;

	return dwRet;
}


DWORD CCipher::GetLastError()
{
	return 0;
}

bool CCipher::GetClientDynCode(int& nCodeIndex,BYTE** pClientDynCode,int& nCodeLen)
{
	nCodeIndex;
	pClientDynCode;
	nCodeLen;
	return true;
}


int CCipher::LoadDynCode(TCHAR* pszServerDynCodeBin,TCHAR* pszClientDynCodeBin)
{
	pszServerDynCodeBin;
	pszClientDynCodeBin;
	return 0;
}

bool CCipher::SetClientDynCode(BYTE* pClientDynCode,int& nCodeLen)
{
	pClientDynCode;
	nCodeLen;
	return true;
}