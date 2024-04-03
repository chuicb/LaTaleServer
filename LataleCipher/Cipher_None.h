// Cipher_None.h

#pragma once

#include "LataleCipherDefines.h"

#if defined(LATALE_CIPHER_DLL)
class CCipher_None 
#else
#include "Cipher_Base.h"
class CCipher_None : public CCipher_Base
#endif
{
public:
	CCipher_None(void);
	virtual ~CCipher_None(void);

public:
	VIRTUAL unsigned short GetMode(){return CIPHER_LIB_NONE;}
	VIRTUAL bool SetKey(BYTE* pszKey,DWORD dwLen);
	VIRTUAL bool SetInfo(LPVOID lpData,DWORD dwLen);

	VIRTUAL DWORD Encrypt(BYTE* pszData,DWORD dwLen,int iKeyValue);
	VIRTUAL DWORD Decrypt(BYTE* pszData,DWORD dwLen,int iKeyValue);
	VIRTUAL DWORD GetLastError();

	VIRTUAL bool GetClientDynCode(int& nCodeIndex,BYTE** pClientDynCode,int& nCodeLen);
	VIRTUAL int LoadDynCode(TCHAR* pszServerDynCodeBin,TCHAR* pszClientDynCodeBin);
	VIRTUAL bool SetClientDynCode(BYTE* pClientDynCode,int& nCodeLen);

};
