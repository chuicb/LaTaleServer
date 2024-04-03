// Cipher_SNDC_C.cpp

#include "StdAfx.h"

#include "Cipher_SNDC_C.h"

#define DebugPrint 

using namespace SGDP;

CCipher_SNDC_C::CCipher_SNDC_C() : m_bKeyInit(false),m_pDynCode_Client(NULL)
{
}

CCipher_SNDC_C::~CCipher_SNDC_C(void)
{
	if(m_pDynCode_Client)
		m_pDynCode_Client->Release();
}

bool CCipher_SNDC_C::SetKey(BYTE* pCode,DWORD dwCodeLen)
{
	pCode;
	dwCodeLen;

	return true;
}

bool CCipher_SNDC_C::SetInfo(LPVOID lpData,DWORD dwLen)
{
	lpData;
	dwLen;
	return true;
}

// Client Side Only : 서버단에서 받은 ClientDynCode를 설치한다.
bool CCipher_SNDC_C::SetClientDynCode(BYTE* pClientDynCode,int& nCodeLen)
{
	if(m_pDynCode_Client)
	{
		m_pDynCode_Client->Release();
		m_pDynCode_Client = NULL;
	}

	m_pDynCode_Client = SDCreateCltDynCode();
	if(NULL == m_pDynCode_Client)
	{
		DebugPrint("Create CltDynCode component failed.\n");
		return false;
	}

	m_bKeyInit = m_pDynCode_Client->SetDynCode(pClientDynCode, nCodeLen);

	return m_bKeyInit;
}

DWORD CCipher_SNDC_C::Encrypt(BYTE* pszData,DWORD dwLen,int iKeyValue)
{
	iKeyValue;

	if(!m_bKeyInit)
	{
		return 0 ;
	}

	if(!m_pDynCode_Client->Encode(pszData, dwLen))
	{
		DebugPrint("Encrypt : FAILED : Len=[%d]\n",dwLen);
		return 0;
	}

	return dwLen;
}

DWORD CCipher_SNDC_C::Decrypt(BYTE* pszData,DWORD dwLen,int iKeyValue)
{
	iKeyValue;

	if(!m_bKeyInit)
	{
		return 0;
	}

	if(!m_pDynCode_Client->Decode(pszData, dwLen))
	{
		DebugPrint("Decrypt : FAILED : Len=[%d] DynCodeIndex=[%d]\n",dwLen);
		return 0;
	}

	return dwLen;
}

DWORD CCipher_SNDC_C::GetLastError()
{
	return 0;
}
