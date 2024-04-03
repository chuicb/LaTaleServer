// Cipher_nProtect.h

#pragma once

#include "nProtect/CSAuth.h"
#include "LataleCipherDefines.h"


#if defined(LATALE_CIPHER_DLL)
class CCipher_nProtect 
#else
#include "Cipher_Base.h"
class CCipher_nProtect : public CCipher_Base
#endif
{
public:
	CCipher_nProtect(void);
	virtual ~CCipher_nProtect(void);

private:

	bool m_bKeyInit;
	BYTE m_KeyBuf[MAX_PATH];
	DWORD m_dwKeyLen;

	CCSAuth* m_pcsAuth;

public:
	VIRTUAL unsigned short GetMode(){return CIPHER_LIB_NPROTECT;}
	VIRTUAL bool SetKey(BYTE* pszKey,DWORD dwKeyLen);
	VIRTUAL bool SetInfo(LPVOID lpData,DWORD dwLen);

	VIRTUAL DWORD Encrypt(BYTE* pszData,DWORD dwLen,int iKeyValue);
	VIRTUAL DWORD Decrypt(BYTE* pszData,DWORD dwLen,int iKeyValue);
	VIRTUAL DWORD GetLastError();

	VIRTUAL int LoadDynCode(TCHAR* pszServerDynCodeBin,TCHAR* pszClientDynCodeBin);
	VIRTUAL bool GetClientDynCode(int& nCodeIndex,BYTE** pClientDynCode,int& nCodeLen);
	VIRTUAL bool SetClientDynCode(BYTE* pClientDynCode,int& nCodeLen);
};