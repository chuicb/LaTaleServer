// Cipher_SNDC.cpp

#include "StdAfx.h"

#include "Cipher_SNDC.h"

#include "sndc/SDSvrDynCode.h"
#include "sndc/SDCltDynCode.h"


#define DebugPrint 

using namespace SGDP;

CCipher_SNDC::CCipher_SNDC() : m_bKeyInit(false),m_pDynCode_Server(NULL),m_nTotalDynCodeCount(0)
{
}

CCipher_SNDC::~CCipher_SNDC(void)
{
	if(m_pDynCode_Server != NULL)
		m_pDynCode_Server->Release();
}

bool CCipher_SNDC::SetKey(BYTE* pCode,DWORD dwCodeLen)
{
	pCode;
	dwCodeLen;
	return true;
}
bool CCipher_SNDC::SetInfo(LPVOID lpData,DWORD dwLen)
{
	lpData;
	dwLen;
	return true;
}

//TCHAR szSvrDir[MAX_PATH];
//TCHAR szCltDir[MAX_PATH];
//
//_stprintf(szSvrDir, ".\\SNDC\\DynCodeBin\\Server0");
//_stprintf(szCltDir, ".\\SNDC\\DynCodeBin\\Client0");
//
int CCipher_SNDC::LoadDynCode(TCHAR* pszServerDynCodeBin,TCHAR* pszClientDynCodeBin)
{
	m_pDynCode_Server = SDCreateSvrDynCode();
	if(NULL == m_pDynCode_Server)
	{
		DebugPrint("Create SvrDynCode component failed\n");
		return 0;
	}

	m_nTotalDynCodeCount = m_pDynCode_Server->LoadBinary(pszServerDynCodeBin, pszClientDynCodeBin);

	DebugPrint("Load Binary: %d binary are loaded.\n", m_nTotalDynCodeCount);

	return m_nTotalDynCodeCount;
}

// Server Side Only : 클라이언트단에 내려줄 ClientDynCode를 얻어낸다.
bool CCipher_SNDC::GetClientDynCode(int& nCodeIndex,BYTE** pClientDynCode,int& nCodeLen)
{
	nCodeIndex = m_pDynCode_Server->GetRandIdx();
	if(nCodeIndex > m_nTotalDynCodeCount)
	{
		assert(nCodeIndex <= m_nTotalDynCodeCount);
		return false;
	}

	nCodeLen = m_pDynCode_Server->GetCltDynCode(nCodeIndex,(const unsigned char**) pClientDynCode);
	if(nCodeLen < 0)
	{
		return false;
	}

	m_bKeyInit = true;

	return true;
}

// Server Side Only
DWORD CCipher_SNDC::Encrypt(BYTE* pszData,DWORD dwLen,int iDynCodeIndex)
{
	if(iDynCodeIndex < 0)
	{
		assert(false && iDynCodeIndex < 0);
		return 0;
	}

	if(!m_bKeyInit || iDynCodeIndex >= m_nTotalDynCodeCount)
	{
		return 0 ;
	}

	if(!m_pDynCode_Server->Encode(pszData, dwLen,iDynCodeIndex))
	{
		DebugPrint("Encrypt : FAILED : Len=[%d]\n",dwLen);
		return 0;
	}

	return dwLen;
}

// Server Side Only
DWORD CCipher_SNDC::Decrypt(BYTE* pszData,DWORD dwLen,int iDynCodeIndex)
{
	if(iDynCodeIndex < 0)
	{
		assert(false && iDynCodeIndex < 0);
		return 0;
	}

	if(!m_bKeyInit || iDynCodeIndex >= m_nTotalDynCodeCount)
	{
		return 0;
	}

	if(!m_pDynCode_Server->Decode(pszData, dwLen, iDynCodeIndex))
	{
		DebugPrint("Decrypt : FAILED : Len=[%d] DynCodeIndex=[%d]\n",dwLen,iDynCodeIndex);
		return 0;
	}

	return dwLen;
}

DWORD CCipher_SNDC::GetLastError()
{
	return 0;
}
