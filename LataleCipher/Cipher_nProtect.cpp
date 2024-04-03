// Cipher_nProtect.cpp

#include "StdAfx.h"
#include "Cipher_nProtect.h"

#include "nProtect/CSAuth.h"

CCipher_nProtect::CCipher_nProtect() : m_bKeyInit(false),m_dwKeyLen(0),m_pcsAuth(NULL)
{
}

CCipher_nProtect::~CCipher_nProtect(void)
{
}

bool CCipher_nProtect::SetKey(BYTE* pszKey,DWORD dwKeyLen)
{
	DWORD dwRet = InitPacketProtect((LPCSTR)pszKey,1);		// 0(failed), 1(success)
	if(dwRet == 0)
	{
		return false;
	}

	memset(m_KeyBuf,0,sizeof(m_KeyBuf));
	memcpy(m_KeyBuf,pszKey,dwKeyLen);
	m_dwKeyLen = dwKeyLen;

	m_bKeyInit = true;

	return true;
}
bool CCipher_nProtect::SetInfo(LPVOID lpData,DWORD dwLen)
{
	if(!lpData || dwLen != sizeof(CCSAuth))
	{
		return false;
	}
	m_pcsAuth = (CCSAuth*)lpData;

	return true;
}

DWORD CCipher_nProtect::Encrypt(BYTE* pszData,DWORD dwLen,int iKeyValue)
{
	iKeyValue;

	if(!m_bKeyInit || !m_pcsAuth)
	{
		return 0 ;
	}
	return m_pcsAuth->EncryptPacket(pszData, dwLen);		// 0(failed), >0(new length of encrypted data)
}

DWORD CCipher_nProtect::Decrypt(BYTE* pszData,DWORD dwLen,int iKeyValue)
{
	iKeyValue;

	if(!m_bKeyInit || !m_pcsAuth)
	{
		return 0;
	}

	return m_pcsAuth->DecryptPacket(pszData,dwLen);		// 0(failed), >0(origin data length)
}

DWORD CCipher_nProtect::GetLastError()
{
	if(!m_pcsAuth)
		return 0;

	return m_pcsAuth->PPGetLastError();					// DecryptPacket 실패시, 실패한 에러코드를 알려줍니다
}
/*
 *	
	ERROR# : Desc
		1	키 불일치
		2	시퀸스 넘버가 바로 직접과 중복됨 (리플라이 공경 가능성)
		3	시퀸스 넘버 잘못됨
		4	패킷 CRC 체크 실패 (조작된 패킷 가능성)

 */


bool CCipher_nProtect::GetClientDynCode(int& nCodeIndex,BYTE** pClientDynCode,int& nCodeLen)
{
	nCodeIndex;
	pClientDynCode;
	nCodeLen;
	return true;
}


int CCipher_nProtect::LoadDynCode(TCHAR* pszServerDynCodeBin,TCHAR* pszClientDynCodeBin)
{
	pszServerDynCodeBin;
	pszClientDynCodeBin;
	return 0;
}

bool CCipher_nProtect::SetClientDynCode(BYTE* pClientDynCode,int& nCodeLen)
{
	pClientDynCode;
	nCodeLen;
	return true;
}