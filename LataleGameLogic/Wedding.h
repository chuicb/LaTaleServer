#pragma once

#include "CommandManager.h"
#include "UDFCommand.h"

#define WEDDING_MAX_STATUS	4

class CWedding
{
public:
	CWedding(void);
	~CWedding(void);

private:
	WEDDING_INFO		m_stInfo;
	UINT64				m_iID;
	TIMESTAMP_STRUCT	m_PartingTime;					//	이별시각
	UINT32				m_PartCharID;						//	상대방 charID
	//결혼식
	bool				m_bChat;						//	결혼외치기를 했는지
	bool				m_bIng;							//	결혼식진행중인지

	//부부소환시 이펙트아이디 셋팅
	int					m_iSummonEffectID;

	//LPM이 update 된 날짜
	int					m_iLPMUpdateDay;


public:
	//파티시 stat 주기
	STATUS_CMD		    m_iOldStat[WEDDING_MAX_STATUS];	//	파티시 걸었던 stat값을 가지고 있는다
	UINT8				m_iOldStatCnt;

	// 결혼
	WEDDING_INFO*		GetInfo()			{ return &m_stInfo; }
	TIMESTAMP_STRUCT	GetPartingTime()	{ return m_PartingTime; }
	UINT32				GetPartCharID()		{ return m_PartCharID;}

	UINT64				GetID()				{ return m_iID; }
	UINT8				GetLv()				{ return GetInfo()->iLv; }
	int					GetLP()				{ return GetInfo()->iLP; }
	int					GetLPM()			{ return GetInfo()->iLPM; }
	int					GetDay()			{ return GetInfo()->iDay; }
	UINT8				GetStatus()			{ return GetInfo()->iStatus; }
	bool				GetChat()			{ return m_bChat; }
	int					GetEffectID()		{ return m_iSummonEffectID; }
	int					GetLPMUpdateDay()	{ return m_iLPMUpdateDay; }


	void				SetID(UINT64 iID)							{ m_iID = iID; }
	void				SetLv(UINT8 iLv)							{ GetInfo()->iLv = iLv; }
	void				SetLP(int iLP)								{ GetInfo()->iLP = iLP; }
	void				SetLPM(int iLPM)							{ GetInfo()->iLPM = iLPM; }
	void				SetDay(int iDay)							{ GetInfo()->iDay = iDay; }
	void				SetStatus(UINT8 iStatus)					{ GetInfo()->iStatus = iStatus; }
	void				SetPartingNum(int iPartingNum)				{ GetInfo()->iPartingNum = iPartingNum; }
	void				SetPartName(TCHAR* pszName,int len)			{_tcsncpy(GetInfo()->szPartName,pszName,len); GetInfo()->szPartName[LEN_NAME]= '\0'; }

	void				SetPartingTime(TIMESTAMP_STRUCT PartingTime)		{ m_PartingTime = PartingTime; }
	void				SetPartCharID(UINT32 PartCharID)					{ m_PartCharID = PartCharID; }
	void				SetChat(bool bChat)									{ m_bChat = bChat; }
	void				SetIng(bool bIng)									{ m_bIng = bIng; }
	void				SetEffectID(int iEffectID)							{ m_iSummonEffectID = iEffectID; }
	void				SetLPMUpdateDay(int iDay)							{ m_iLPMUpdateDay = iDay; }

	//로그인시 레벨이 레벨테이블과 맞는지 처리
	bool				SetInitLv(); 

	void				InitInfo(UINT8 iWeddingType, TCHAR* pszName = NULL, UINT32 PartCharID = 0);
};