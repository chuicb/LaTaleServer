///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.05.20 dhpark
// Note		: 클라이언트 보안툴 검사를 위한 클래스입니다.
//			: 서버의 클라이언트 관리용 데이터마다 변수로 포함되어서 사용됩니다.
//			: Query()로 클라이언트에게 보낼 검증용 데이터를 만듭니다.
//			: Answer()로 클라이언트에서 보내온 결과 데이터를 검사합니다.
//			: 클라이언트에서 보내온 결과 데이터를 패킷용 데이터인 m_stAnswerData에 저장한 후 Answer()를 호출합니다.
//			: 메모리풀 사용시 유저객체 초기화시 Init() 호출. 메모리풀로 반환시 Release() 호출.
//			: 검사주기(현재 5분)동안에 대한 해킹방지 방법이 nProtect는 없음. XTrap은 특정함수를 사용하여 정상적인 상황유무를 검사하게하고 정상적인 상황인데 응답이 없었으면 Query()함수에서 에러리턴하는 방법 있음. 하지만 통일성을 위해서 해당 기능을 사용하지 않도록 결정함.
///////////////////////////////////////////////////////////////////////////////
#pragma once

#include "SecurityManager.h"

class CSecurityChecker
{
private:
	CCSAuth2			m_objAuth;
	SECURITY_PACKDATA	m_stQueryData;
	SECURITY_PACKDATA	m_stAnswerData;
	unsigned char		m_arrBufSession[XTRAP_CS4_BUFSIZE_SESSION];
	unsigned long		m_ulSendTick;
	unsigned long		m_ulCheckTerm;
	bool				m_bShake;
	unsigned long		m_ulQueryCnt;
	unsigned long		m_ulAnswerCnt;

public:
	CSecurityChecker(void);
	virtual ~CSecurityChecker(void);

public:
	unsigned char GetMode() { return GetSecurityMgr()->GetMode(); }
	unsigned char** GetBufMap() { return GetSecurityMgr()->GetBufMap(); }
	bool Init();
	void Release();
	bool Query(long& rError);
	bool Answer(long& rError);
	SECURITY_PACKDATA* GetQueryData() { return &m_stQueryData; }
	void SetAnswerData(SECURITY_PACKDATA* pAnswerData) { if(!pAnswerData) return; memcpy(&m_stAnswerData, pAnswerData, sizeof(SECURITY_PACKDATA)); }
	unsigned long GetSendTick() { return m_ulSendTick; }
	void SetSendTick(unsigned long ulSendTick) { m_ulSendTick = ulSendTick; }
	bool CheckSendTick();
	bool IsShake() { return m_bShake; }
	void SetShake(bool bShake) { m_bShake = bShake; }
	unsigned long GetCheckTerm() { return m_ulCheckTerm; }
	void SetCheckTerm(unsigned long ulCheckTerm) { m_ulCheckTerm = ulCheckTerm; }
	unsigned long GetQueryCnt() { return m_ulQueryCnt; }
	void IncreaseQueryCnt() { ++m_ulQueryCnt; }
	unsigned long GetAnswerCnt() { return m_ulAnswerCnt; }
	void IncreaseAnswerCnt() { ++m_ulAnswerCnt; }
	bool CheckShake();
	void Log(long lError, char* pAccountID, long lAccountNum, char* pCharID, long lCharNum, char* pServerName, long lCharLv);
};
