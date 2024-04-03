#include "StdAfx.h"
#include ".\securitychecker.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

CSecurityChecker::CSecurityChecker(void)
{
	m_ulSendTick = 0;
	m_ulCheckTerm = SECURITY_TIME_CHECK_START;
	m_bShake = true;
	m_ulQueryCnt = 0;
	m_ulAnswerCnt = 0;
	memset(&m_stQueryData, 0, sizeof(SECURITY_PACKDATA));
	memset(&m_stAnswerData, 0, sizeof(SECURITY_PACKDATA));
	memset(m_arrBufSession, 0, XTRAP_CS4_BUFSIZE_SESSION);
}

CSecurityChecker::~CSecurityChecker(void)
{
	if(SECURITY_MODE_NPROTECT == GetMode())
	{
		m_objAuth.Close();
	}
}

bool CSecurityChecker::Init()
{
	m_ulSendTick = 0;
	m_ulCheckTerm = SECURITY_TIME_CHECK_START;
	m_bShake = true;
	m_ulQueryCnt = 0;
	m_ulAnswerCnt = 0;
	memset(&m_stQueryData, 0, sizeof(SECURITY_PACKDATA));
	memset(&m_stAnswerData, 0, sizeof(SECURITY_PACKDATA));
	memset(m_arrBufSession, 0, XTRAP_CS4_BUFSIZE_SESSION);

	if(SECURITY_MODE_XTRAP == GetMode())
	{
		unsigned long ulRet = XTrap_S_SessionInit(SECURITY_TIME_TIMEOUT, SECURITY_CNT_DATA, GetBufMap(), m_arrBufSession);
		if(0 != ulRet)
		{
			//char szError[1024] = {0,};
			//sprintf(szError, "CSecurityChecker::XTrap_S_SessionInit() -- [M:%d][E:%ld] - FAILED!!! [%lu:%lu] \n", GetMode(), ulRet, GetQueryCnt(), GetAnswerCnt());
			//SC_ERROR(szError);
			return false;
		}

		//char szError[1024] = {0,};
		//sprintf(szError, "CSecurityChecker::XTrap_S_SessionInit() -- [M:%d][E:%ld] - SUCCESS!!! [%lu:%lu] \n", GetMode(), ulRet, GetQueryCnt(), GetAnswerCnt());
		//SC_ERROR(szError);
	}
	else if(SECURITY_MODE_NPROTECT == GetMode())
	{
		m_objAuth.Init();
	}

	return true;
}

void CSecurityChecker::Release()
{
	if(SECURITY_MODE_NPROTECT == GetMode())
	{
		m_objAuth.Close();
	}
}

bool CSecurityChecker::Query(long& rError)
{
	if(SECURITY_MODE_XTRAP == GetMode())
	{
		unsigned long ulRet = XTrap_CS_Step1(m_arrBufSession, m_stQueryData.arrBufPackData);
		if(0 != ulRet)
		{
			rError = (long)ulRet;
			return false;
		}
	}
	else if(SECURITY_MODE_NPROTECT == GetMode())
	{
		unsigned long ulRet = m_objAuth.GetAuthQuery();
		if(ERROR_SUCCESS != ulRet)
		{
			rError = (long)ulRet;
			return false;
		}
		// 쿼리하여 얻은 보안툴 검증용 데이터를 패킷용 데이터에 복사합니다.
		memcpy(&m_stQueryData.stAuthData, &m_objAuth.m_AuthQuery, sizeof(GG_AUTH_DATA));
	}
	else if(SECURITY_MODE_CRACKPROOF == GetMode())
	{
		// Query데이터를 초기화를 합니다.
		PHtGECAData pDataQ = (PHtGECAData)m_stQueryData.arrCPFData;
		pDataQ->iMax = SECURITY_CPF_DATA_SIZE;
		pDataQ->iLen = 0; memset(pDataQ->abData, 0, pDataQ->iMax);

		BOOL bResult = HtGECAQuery(pDataQ);
		if(!bResult)
		{
			rError = -1;
			return false;
		}
	}

	if(IsShake())
	{
		IncreaseQueryCnt();
	}

	return true;
}

bool CSecurityChecker::Answer(long& rError)
{
	if(SECURITY_MODE_XTRAP == GetMode())
	{
		unsigned long ulRet = XTrap_CS_Step3(m_arrBufSession, m_stAnswerData.arrBufPackData);

		// 2008.07.01 dhpark 모든 오류검사를 Step1()에서 처리하도록 변경되었다고함. XTrap
		//if(0 != ulRet)
		//{
		//	rError = (long)ulRet;
		//	return false;
		//}
	}
	else if(SECURITY_MODE_NPROTECT == GetMode())
	{
		// 클라이언트에서 보내온 패킷용 데이터의 정보를 복사합니다.
		memcpy(&m_objAuth.m_AuthAnswer, &m_stAnswerData.stAuthData, sizeof(GG_AUTH_DATA));

		unsigned long ulRet = m_objAuth.CheckAuthAnswer();
		if(ERROR_SUCCESS != ulRet)
		{
			rError = (long)ulRet;
			return false;
		}
	}
	else if(SECURITY_MODE_CRACKPROOF == GetMode())
	{
		PHtGECAData pDataA = (PHtGECAData)m_stAnswerData.arrCPFData;

		//DWORD dwTick = GetTickCount();
		int iRet = HtGECAAnswer(pDataA);
		//DWORD dwElapsedTime = GetTickCount() - dwTick;

		//char szElapsedTime[512];
		//sprintf(szElapsedTime, "dwElapsedTime = %u \n", dwElapsedTime);
		//OutputDebugString(szElapsedTime);

		if (0x00 != iRet)
		{
			rError = (long)iRet;
			return false;
		}
	}

	if(IsShake())
	{
		IncreaseAnswerCnt();
	}

	return true;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.06.09 dhpark
// Note		: 검증주기가 되었는지 검사합니다.
///////////////////////////////////////////////////////////////////////////////
bool CSecurityChecker::CheckSendTick()
{
	if(GetCheckTerm() <= GetTickCount() - GetSendTick())
	{
		SetSendTick(GetTickCount());
		return true;
	}

	return false;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.06.18 dhpark
// Note		: 초기 검증패킷 송수신 검사. 클라이언트가 응답을 정상적으로 보내는지 
//			: 초기에 검사합니다. 이미 해킹된 클라이언트가 검사주기(현재 5분)동안
//			: 해킹하는것을 막기위해서 추가된 기능
///////////////////////////////////////////////////////////////////////////////
bool CSecurityChecker::CheckShake()
{
	if(IsShake())
	{
		if(GetQueryCnt() != GetAnswerCnt())
		{
			return false;
		}

		// 초기 검증패킷 송수신 검사완료 처리
		if(SECURITY_SHAKE_CNT == GetQueryCnt())
		{
			SetShake(false);
			if(SECURITY_MODE_XTRAP == GetMode())
			{
				SetCheckTerm(SECURITY_TIME_CHECK_XTRAP);
			}
			else if(SECURITY_MODE_NPROTECT == GetMode())
			{
				SetCheckTerm(SECURITY_TIME_CHECK_NPROTECT);
			}
			else if(SECURITY_MODE_CRACKPROOF == GetMode())
			{
				SetCheckTerm(SECURITY_TIME_CHECK_CRACKPROOF);
			}
			else
			{
				SetCheckTerm(SECURITY_TIME_CHECK_DEFAULT);
			}
			return true;
		}
	}

	return true;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.06.10 dhpark
// Note		: 로그
///////////////////////////////////////////////////////////////////////////////
void CSecurityChecker::Log(long lError, char* pAccountID, long lAccountNum, char* pCharID, long lCharNum, char* pServerName, long lCharLv)
{
	char szError[1024] = {0,};
	sprintf(szError, "CSecurityChecker::Log() -- [M:%d][E:%ld] - %s[%ld], %s[%ld], %s, %ld, [%lu:%lu] \n", GetMode(), lError, pAccountID, lAccountNum, pCharID, lCharNum, pServerName, lCharLv, GetQueryCnt(), GetAnswerCnt());
	SC_ERROR(szError);

	if(SECURITY_MODE_XTRAP == GetMode())
	{
		XTrap_S_SaveLog
			(
				m_arrBufSession
				, XTRAP_PROTECT_PE | XTRAP_PROTECT_TEXT | XTRAP_PROTECT_EXCEPT_VIRUS
				, szError
				, pAccountID
				, pServerName
				, pCharID
				, ""
				, lCharLv
			);
		sprintf(szError, "%s \n", szError);
		SC_ERROR(szError);
	}
	else if(SECURITY_MODE_NPROTECT == GetMode())
	{
		sprintf(szError, "[ERRCODE:%d] Query : %08X %08X %08X %08X [UserID : %s] \n", lError, m_objAuth.m_AuthQuery.dwIndex, m_objAuth.m_AuthQuery.dwValue1, m_objAuth.m_AuthQuery.dwValue2, m_objAuth.m_AuthQuery.dwValue3, pAccountID);
		SC_ERROR(szError);
		sprintf(szError, "[ERRCODE:%d] Answer : %08X %08X %08X %08X [UserID : %s] \n", lError, m_objAuth.m_AuthAnswer.dwIndex, m_objAuth.m_AuthAnswer.dwValue1, m_objAuth.m_AuthAnswer.dwValue2, m_objAuth.m_AuthAnswer.dwValue3, pAccountID);
		SC_ERROR(szError);
	}
}