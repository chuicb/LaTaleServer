#include "StdAfx.h"
#include ".\securitymanager.h"

#include <io.h>
#include <process.h>

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

CSecurityManager* CSecurityManager::m_pInstance = NULL;

// XTrap
PFN_XTrap_S_Start			XTrap_S_Start			= 0;
PFN_XTrap_S_SessionInit		XTrap_S_SessionInit		= 0;
PFN_XTrap_CS_Step1			XTrap_CS_Step1			= 0;
PFN_XTrap_CS_Step3			XTrap_CS_Step3			= 0;
PFN_XTrap_S_SessionReset	XTrap_S_SessionReset	= 0;
PFN_XTrap_S_SetModuleOn		XTrap_S_SetModuleOn		= 0;
PFN_XTrap_S_SetModuleOff	XTrap_S_SetModuleOff	= 0;
PFN_XTrap_S_SetOption		XTrap_S_SetOption		= 0;
PFN_XTrap_S_SaveLog			XTrap_S_SaveLog			= 0;
PFN_XTrap_CS_Loading		XTrap_CS_Loading		= 0;
PFN_XTrap_S_SendGamePacket	XTrap_S_SendGamePacket	= 0;
PFN_XTrap_S_RecvGamePacket	XTrap_S_RecvGamePacket	= 0; 

// nProtect
#pragma comment(lib,"ggsrvlib25_Win32_MD.lib")

// CrackProof
#pragma comment(lib,"HtGECASrv.lib")

void ThreadProc_Reload(void* pData)
{
	GetSecurityMgr()->Loop_Reload();
}

CSecurityManager::CSecurityManager(void)
{
	m_hModule = 0;
	m_byMode = SECURITY_MODE_NONE;
	memset(m_szDataPath, 0, SECURITY_MAX_PATH);
	memset(m_arrBufMap, 0, SECURITY_CNT_DATA*XTRAP_CS4_BUFSIZE_MAP);
	m_lReload = SECURITY_RELOAD_NONE;
	memset(m_arrBufMapNew, 0, SECURITY_CNT_DATA*XTRAP_CS4_BUFSIZE_MAP);
}

CSecurityManager::~CSecurityManager(void)
{
	Release();
}

bool CSecurityManager::LoadXTrapData(unsigned char* pBufMap)
{
	if(!pBufMap) return false;

	//초기화
	memset(pBufMap, 0, SECURITY_CNT_DATA*XTRAP_CS4_BUFSIZE_MAP);

	size_t	lRead = 0;
	FILE*	fi = 0;
	bool	bLoad = false;
	char	szFileName[SECURITY_MAX_PATH] = {0,};

	for (int i = 0; i < SECURITY_CNT_DATA; i++)
	{
		sprintf(szFileName, "map%d.cs3", i);

		char szFullPath[SECURITY_MAX_PATH] = {0,};
		strcat(szFullPath, m_szDataPath);
		strcat(szFullPath, szFileName);

		if(0 == _access(szFullPath, 0))
		{
			fi = fopen(szFullPath, "rb");
			if(fi == NULL) return false;

			lRead = fread((unsigned char*)(pBufMap + i*XTRAP_CS4_BUFSIZE_MAP), XTRAP_CS4_BUFSIZE_MAP, 1, fi);
			if(lRead != 1) return false;

			if(fclose(fi))	return false;

			// 보안툴 검사용 데이터를 1개라도 로드했는지 검사합니다. 1개도 로드 못했으면 실패
			bLoad = true;
		}
		// 첫번째 CMF데이터가 없으면 실패
		if(0 == i && false == bLoad) return false;

		// XTrap_S_Start()시 CMB가 모두 정상이어야 성공하므로 첫번째데이터로 채워놓습니다.
		if(0 == i)
		{
			for(int j=1; j<SECURITY_CNT_DATA; j++)
			{
				memcpy((unsigned char*)(pBufMap+j*XTRAP_CS4_BUFSIZE_MAP), pBufMap, XTRAP_CS4_BUFSIZE_MAP);
			}
		}
	}

	if(!bLoad) return false;
	
	return true;
}

bool CSecurityManager::LoadXTrapDll()
{
	char szDllBinFile[]	="XTrap4Server.Dll";

	m_hModule = LoadLibrary(szDllBinFile);

	if (!m_hModule)
	{	
		return false;
	}

	XTrap_S_Start			= (PFN_XTrap_S_Start)			GetProcAddress(m_hModule, "XTrap_S_Start");
	XTrap_S_SessionInit		= (PFN_XTrap_S_SessionInit)		GetProcAddress(m_hModule, "XTrap_S_SessionInit");
	XTrap_CS_Step1			= (PFN_XTrap_CS_Step1)			GetProcAddress(m_hModule, "XTrap_CS_Step1");
	XTrap_CS_Step3			= (PFN_XTrap_CS_Step3)			GetProcAddress(m_hModule, "XTrap_CS_Step3");
	XTrap_S_SessionReset	= (PFN_XTrap_S_SessionReset)	GetProcAddress(m_hModule, "XTrap_S_SessionReset");
	XTrap_S_SetModuleOn		= (PFN_XTrap_S_SetModuleOn)		GetProcAddress(m_hModule, "XTrap_S_SetModuleOn");
	XTrap_S_SetModuleOff	= (PFN_XTrap_S_SetModuleOff)	GetProcAddress(m_hModule, "XTrap_S_SetModuleOff");
	XTrap_S_SetOption		= (PFN_XTrap_S_SetOption)		GetProcAddress(m_hModule, "XTrap_S_SetOption");
	XTrap_S_SaveLog			= (PFN_XTrap_S_SaveLog)			GetProcAddress(m_hModule, "XTrap_S_SaveLog");
	XTrap_CS_Loading		= (PFN_XTrap_CS_Loading)		GetProcAddress(m_hModule, "XTrap_CS_Loading");
	XTrap_S_SendGamePacket  = (PFN_XTrap_S_SendGamePacket)	GetProcAddress(m_hModule, "XTrap_S_SendGamePacket");
	XTrap_S_RecvGamePacket  = (PFN_XTrap_S_RecvGamePacket)	GetProcAddress(m_hModule, "XTrap_S_RecvGamePacket");

	if(	(XTrap_S_Start			== NULL	)	||
		(XTrap_S_SessionInit	== NULL	)	||
		(XTrap_CS_Step1			== NULL	)	||
		(XTrap_CS_Step3			== NULL	)	||
		(XTrap_S_SessionReset	== NULL	)	||
		(XTrap_S_SetModuleOn	== NULL	)	||
		(XTrap_S_SetModuleOff	== NULL	)	||
		(XTrap_S_SetModuleOff	== NULL	)	||
		(XTrap_S_SetOption		== NULL )	||
		(XTrap_CS_Loading		== NULL	)	||
		(XTrap_S_SendGamePacket	== NULL	)	||
		(XTrap_S_RecvGamePacket	== NULL	)	)
	{
		return false;
	}

	return true;
}

bool CSecurityManager::Init(unsigned char byMode, char* pszDataPath)
{
	if(SECURITY_MODE_NONE > byMode || SECURITY_MODE_MAX <= byMode)
	{
		return false;
	}
	
	if(!pszDataPath)
	{
		return false;
	}

	m_byMode = byMode;
	strcpy(m_szDataPath, pszDataPath);

	if(SECURITY_MODE_XTRAP == m_byMode)
	{
		if(!LoadXTrapData((unsigned char*)GetBufMap()))
		{
			return false;
		}
		if(!LoadXTrapDll())
		{
			return false;
		}
		unsigned long ulRet = XTrap_S_Start(SECURITY_TIME_TIMEOUT, SECURITY_CNT_DATA, m_arrBufMap, NULL);
		if(0 != ulRet)
		{
			return false;
		}
		ulRet = XTrap_S_SetModuleOn(XTRAP_CS_MODULE_LOG_BUF);
		if(0 != ulRet)
		{
			return false;
		}
	}
	else if(SECURITY_MODE_NPROTECT == m_byMode)
	{
		unsigned long ulRet = InitGameguardAuth("", SECURITY_UPDATE_ACTIVEUSERCOUNT, true, NPLOG_DEBUG | NPLOG_ERROR);
		if(ERROR_SUCCESS != ulRet)
		{
			return false;
		}
		SetUpdateCondition(SECURITY_UPDATE_CHECKTIME, SECURITY_UPDATE_ACTIVEUSERPERCENT); // 30분동안 50% 이상
	}
	else if(SECURITY_MODE_CRACKPROOF == m_byMode)
	{
		BOOL bResult = HtGECASetDirectory(pszDataPath);
		if(!bResult)
		{
			return false;
		}
	}
	
	return true;
}

void CSecurityManager::Release()
{
	if(SECURITY_MODE_NPROTECT == m_byMode)
	{
		CleanupGameguardAuth();
	}

	if(m_hModule)
	{
		if(FreeLibrary(m_hModule))
		{
			m_hModule = 0;
		}
	}
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.05.21 dhpark
// Note		: 보안툴 검증용 데이터를 다시 로드합니다.
//			: nProtect는 공개키가 수정되었을때 Init()에서 결정된 조건을 만족하는 경우 모듈을 교체합니다.
//			: XTrap은 클라이언트 패치시 변경된 데이터를 로드하기 위해서 10분마다 리로드하여 갱신합니다.
//			: 로드할수있는 상태(SECURITY_RELOAD_NONE)면 로드용 쓰레드를 생성하고 1분후 호출되로록 시간을 조정합니다.
//			: 갱신해야하는 상태(SECURITY_RELOAD_NEW)면 갱신하고 9분후 호출되도록 시간을 조정합니다.
///////////////////////////////////////////////////////////////////////////////
bool CSecurityManager::Update()
{
	static DWORD s_dwTerm = SECURITY_TIME_UPDATE;
	static DWORD s_dwTick = GetTickCount();
	if(s_dwTerm > GetTickCount() - s_dwTick) return true;
	s_dwTick = GetTickCount();

	if(SECURITY_MODE_XTRAP == m_byMode)
	{
		if(SECURITY_RELOAD_NONE == m_lReload)
		{
			// 리로드쓰레드 생성
			HANDLE hThread = (HANDLE)_beginthread(ThreadProc_Reload, 0, NULL);
			if(!hThread)
			{
				return false;
			}

			// 텀설정
			s_dwTerm = SECURITY_TIME_SWAP;
		}
		else if(SECURITY_RELOAD_NEW == m_lReload)
		{
			// 리로드된 데이터를 본데이터로 복사
			memcpy(m_arrBufMap, m_arrBufMapNew, SECURITY_CNT_DATA*XTRAP_CS4_BUFSIZE_MAP);

			// 텀설정
			s_dwTerm = SECURITY_TIME_RELOAD;
			// 리로드상태 설정
			InterlockedExchange(&m_lReload, SECURITY_RELOAD_NONE);

			// 신규 검증데이터를 로드했다고 로그로 남김니다.
			char szError[1024] = {0,};
			sprintf(szError, "CSecurityManager::Update() -- Reload complete!!! \n");
			SC_ERROR(szError);
		}
		else if(SECURITY_RELOAD_FAILED == m_lReload) // 로딩시 실패함.
		{
			// 리로드상태 설정
			InterlockedExchange(&m_lReload, SECURITY_RELOAD_NONE);

			// 다시 로드할수있도록 상태변경하고 에러를 기록하도록 false리턴함.
			return false;
		}
	}
	else if(SECURITY_MODE_NPROTECT == m_byMode)
	{
		GGAuthUpdateTimer();
	}

	return true;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.06.09 dhpark
// Note		: 쓰레드에 의해서 보안툴 검증용 데이터를 다시 로드합니다.
///////////////////////////////////////////////////////////////////////////////
void CSecurityManager::Loop_Reload()
{
	if(SECURITY_MODE_XTRAP == m_byMode)
	{
		if(SECURITY_RELOAD_NONE == m_lReload)
		{
			// 리로드상태 설정
			InterlockedExchange(&m_lReload, SECURITY_RELOAD_DOING);

			if(!LoadXTrapData((unsigned char*)GetBufMapNew()))
			{
				// 리로드상태 설정
				InterlockedExchange(&m_lReload, SECURITY_RELOAD_FAILED);
				return;;
			}

			// 리로드상태 설정
			InterlockedExchange(&m_lReload, SECURITY_RELOAD_NEW);
		}
	}
}