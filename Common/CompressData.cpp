#include "StdAfx.h"
#include "CompressData.h"

#ifdef _LATALE_SERVER
	#include "../include/ZLib/zlib.h"
#endif

CCompressData::CCompressData(void)
{
	Init();
}

CCompressData::~CCompressData(void)
{
}

void CCompressData::Init()
{
	ZeroMemory(m_szData,sizeof(m_szData));
	m_uiIndex = 0;
	m_iError = 0;
}

bool CCompressData::Add(TCHAR* pszStr)
{
	int nLen2 = c_iCOMPRESS_BUF_LEN - m_uiIndex;

	int nLen1 = strlen(pszStr) +1;

	if(c_iCOMPRESS_BUF_LEN < m_uiIndex + nLen1)
	{
		m_iError = 1;
		return false;
	}

	m_iError = compress((Bytef *)m_szData+m_uiIndex,(uLongf *)&nLen2,(const Bytef *)pszStr,nLen1);
	if(m_iError != 0)
	{
		return false;
	}
	m_uiIndex += nLen2;
	return true;
}

bool CCompressData::Add(int iValue)
{
	int nLen2 = c_iCOMPRESS_BUF_LEN - m_uiIndex;

	int nLen1 = sizeof(int);

	if(c_iCOMPRESS_BUF_LEN < m_uiIndex + nLen1)
	{
		m_iError = 1;
		return false;
	}

	m_iError = compress((Bytef *)m_szData+m_uiIndex,(uLongf *)&nLen2,(const Bytef *)&iValue,nLen1);
	if(m_iError != 0)
	{
		return false;
	}
	m_uiIndex += nLen2;
	return true;
}
