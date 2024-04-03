// OSPConnector.h

#pragma once

#include "myAsynchSocket4Client.h"

class COSPConnector : public CmyAsynchSocket4Client
{
public:
	COSPConnector(void);
	virtual ~COSPConnector(void);

	virtual int OnConnect(DWORD Event);

	void SetOSPMode(int iMode) {m_iMode = iMode;}

	bool Init(TCHAR* pszIPAddress,u_short usPort);
	bool IsAuthenticated() {return m_bAuthenticated;}
	void SetAuthenicated(bool bValue){m_bAuthenticated = bValue;}

	UINT GetNextSequenceID(){return ::InterlockedIncrement(reinterpret_cast<volatile LONG*>(&m_uiNextSequenceID));}

	bool CMD_G2O_AUTHENTICATION(TCHAR* pszGameServiceID, TCHAR* pszProtocolVersion);
	bool CMD_G2O_GAME_LOGIN(TCHAR* pszIP,TCHAR* pszID,TCHAR* pszPW,UINT uiSequenceID);
	bool CMD_G2O_GAME_LOGOUT(TCHAR* pszID,TCHAR* pszPCRoomID);

	bool CMD_G2O_GAME_KEYLOGIN(TCHAR* pszIP,TCHAR* pszKeyID,TCHAR* pszStartTime,UINT uiSequenceID);
	bool CMD_G2O_SNDA_EKEYLOGIN(TCHAR* pszIP,TCHAR* pszEKey,UINT uiTransactionID,UINT uiSequenceID);

	bool CMD_G2O_SNDA_SNLOGIN(TCHAR* pszIP,TCHAR* pszEKeySN,UINT uiTransactionID,UINT uiSequenceID);

private:

	int		m_iMode;

	bool	m_bAuthenticated;
	UINT	m_uiNextSequenceID;

	static COSPConnector* m_pInstance;

	COSPConnector(const COSPConnector&);				// 복사본 생성 방지
	COSPConnector& operator=(const COSPConnector&);		// 대입에 의한 생성 방지

public:
	static COSPConnector* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new COSPConnector;
		}
		return m_pInstance;
	}

	static int OnReceivedPacket(BYTE* pszBuf,int nReceived,LPVOID pThis);
};

#define GetOSPConnector() (COSPConnector::GetInstance())
