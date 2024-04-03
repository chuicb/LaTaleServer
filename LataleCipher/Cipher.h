// Cipher.h

#pragma once

#include "LataleCipherDefines.h"

#if defined(LATALE_CIPHER_DLL)
class CCipher  
#else
#include "Cipher_Base.h"
class CCipher  : public CCipher_Base
#endif
{
public:
	CCipher(void);
	virtual ~CCipher(void);

private:
	UINT64 m_uiKey;
	UINT64 m_uiDeKey;
public:
	VIRTUAL unsigned short GetMode(){return CIPHER_LIB_SIMPLE;}
	VIRTUAL bool SetKey(BYTE* pszKey,DWORD dwLen);
	VIRTUAL bool SetInfo(LPVOID lpData,DWORD dwLen);

	VIRTUAL DWORD Encrypt(BYTE* pszData,DWORD dwLen,int iKeyValue);
	VIRTUAL DWORD Decrypt(BYTE* pszData,DWORD dwLen,int iKeyValue);
	VIRTUAL DWORD GetLastError();

	VIRTUAL bool GetClientDynCode(int& nCodeIndex,BYTE** pClientDynCode,int& nCodeLen);
	VIRTUAL int LoadDynCode(TCHAR* pszServerDynCodeBin,TCHAR* pszClientDynCodeBin);
	VIRTUAL bool SetClientDynCode(BYTE* pClientDynCode,int& nCodeLen);

};

/*
 Using : 


	CCipher key;

	key.SetKey(1);

	char szBuf[100] = "1234567890ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	DWORD len = strlen(szBuf);

	szBuf[10] = 0x00;
	szBuf[20] = 0x01;
	szBuf[30] = 0x02;

	key.Encrypt(szBuf,len);

	key.Decrypt(szBuf,len);

 */