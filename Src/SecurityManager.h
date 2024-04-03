///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.06.09 dhpark
// Note		: 클라이언트 보안툴 검사를 위한 관리자클래스입니다.
//			: 서버시작시 초기화용 Init()함수 호출
//			: 게임쓰레드에서 주기적으로 검증데이터를 갱신하는 Update()함수 호출
///////////////////////////////////////////////////////////////////////////////
#pragma once

#include "SecurityDefines.h"

class CSecurityManager
{
private:
	unsigned char	m_byMode;
	HMODULE			m_hModule;
	char			m_szDataPath[SECURITY_MAX_PATH];
	unsigned char	m_arrBufMap[SECURITY_CNT_DATA][XTRAP_CS4_BUFSIZE_MAP];
	long			m_lReload;
	unsigned char	m_arrBufMapNew[SECURITY_CNT_DATA][XTRAP_CS4_BUFSIZE_MAP];

private:
	bool LoadXTrapData(unsigned char* pBufMap);
	bool LoadXTrapDll();

public:
	CSecurityManager(void);
	virtual ~CSecurityManager(void);

public:
	bool Init(unsigned char byMode, char* pszDataPath);
	bool Update();
	void Release();
	unsigned char** GetBufMap() { return (unsigned char**)m_arrBufMap; }
	unsigned char** GetBufMapNew() { return (unsigned char**)m_arrBufMapNew; }
	unsigned char GetMode() { return m_byMode; }
	void Loop_Reload();


// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CSecurityManager*	m_pInstance;

public:
	static CSecurityManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CSecurityManager;
		}
		return m_pInstance;
	}
};

#define GetSecurityMgr()	(CSecurityManager::GetInstance())