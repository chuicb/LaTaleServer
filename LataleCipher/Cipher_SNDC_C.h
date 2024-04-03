// Cipher_SNDC_C.h

#pragma once

#include "LataleCipherDefines.h"

#include "sndc/SDCltDynCode.h"


#if defined(LATALE_CIPHER_DLL)
class CCipher_SNDC_C 
#else
#include "Cipher_Base.h"
class CCipher_SNDC_C : public CCipher_Base
#endif
{
public:
	CCipher_SNDC_C(void);
	virtual ~CCipher_SNDC_C(void);

private:

	bool m_bKeyInit;

	SGDP::ISDCltDynCode* m_pDynCode_Client;

public:
	VIRTUAL unsigned short GetMode(){return CIPHER_LIB_SNDC;}
	VIRTUAL bool SetKey(BYTE* pszKey,DWORD dwKeyLen);
	VIRTUAL bool SetInfo(LPVOID lpData,DWORD dwLen);

	VIRTUAL DWORD Encrypt(BYTE* pszData,DWORD dwLen,int iKeyValue);
	VIRTUAL DWORD Decrypt(BYTE* pszData,DWORD dwLen,int iKeyValue);
	VIRTUAL DWORD GetLastError();

	VIRTUAL bool SetClientDynCode(BYTE* pClientDynCode,int& nCodeLen);
};