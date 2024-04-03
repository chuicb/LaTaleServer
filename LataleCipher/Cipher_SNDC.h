// Cipher_SNDC.h

#pragma once

#include "sndc/SDSvrDynCode.h"
#include "sndc/SDCltDynCode.h"
#include "LataleCipherDefines.h"

class CCipher_SNDC 
{
public:
	CCipher_SNDC(void);
	virtual ~CCipher_SNDC(void);

private:

	bool m_bKeyInit;

	int m_nTotalDynCodeCount;

	SGDP::ISDSvrDynCode* m_pDynCode_Server;
	SGDP::ISDCltDynCode* m_pDynCode_Client;

public:
	unsigned short GetMode(){return CIPHER_LIB_SNDC;}
	bool SetKey(BYTE* pszKey,DWORD dwKeyLen);
	bool SetInfo(LPVOID lpData,DWORD dwLen);

	DWORD Encrypt(BYTE* pszData,DWORD dwLen,int iDynCodeIndex);
	DWORD Decrypt(BYTE* pszData,DWORD dwLen,int iDynCodeIndex);
	DWORD GetLastError();

	int LoadDynCode(TCHAR* pszServerDynCodeBin,TCHAR* pszClientDynCodeBin);
	bool GetClientDynCode(int& nCodeIndex,BYTE** pClientDynCode,int& nCodeLen);
};