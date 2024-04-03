// DBJobMsg.h

#pragma once

#include "CPacketComposer.h"
#include "GlobalDefines_Share.h"

enum CASHSHOP_JOB
{
	CASHSHOP_JOB_NULL,
	CASHSHOP_JOB_INFO,
	CASHSHOP_JOB_CASH, 
	CASHSHOP_JOB_SELL,
	CASHSHOP_JOB_BUY,
	CASHSHOP_JOB_BUY_PRESENT,
	CASHSHOP_JOB_COUPON,
	CASHSHOP_JOB_UPDATE_CASH,			//mijin 20080423 필드내 캐쉬동기화
	TRADE_JOB,							//mijin 20080311 캐쉬거래	
	AUCTION_JOB_REGISTER,				//mijin 20080319 경매등록
	AUCTION_JOB_CASH_BUY,				//mijin 20080319 캐쉬(마일리지)로 즉시구매
	AUCTION_JOB_ELY_BUY,				//mijin 20080319 아이템(게임머니)로 즉시구매
	AUCTION_JOB_BID,					//mijin 20080319 경매입찰
	AUCTION_JOB_ACCEPT,					//mijin 20080319 경매낙찰
	AUCTION_JOB_CANCEL,					//등록자에의한 경매취소
	AUCTION_JOB_BID_CANCEL,				//입찰취소
	AUCTION_JOB_FINISH_CANCEL,			//유찰
	CASHSHOP_JOB_DIRECT_BUY,			//	殮쌈賈痰듐얩뭔찜
	CASHSHOP_JOB_EFFECT,				///add by chenhao 08.7.25
};
class CCashJobMsg : public CPacketComposer
{
public:
	CCashJobMsg(void);
	virtual ~CCashJobMsg(void);

	virtual void Init(const unsigned int & iSeqID, CASHSHOP_JOB JobType, TCHAR* pszAccountID, unsigned int iCharID);

	void SetCharID(unsigned int iCharID)	{m_iCharID = iCharID;}
	void SetSeqID(unsigned int iSeqID)		{m_iSeqID = iSeqID;}
	void SetJobType(CASHSHOP_JOB JobType)	{m_JobType = JobType;}
	void SetAccountID(TCHAR* pszAccountID)	{ if(pszAccountID) _tcsncpy(m_szAccountID, pszAccountID,MAX_LEN_ID);}

	unsigned int GetSeqID()				{ return m_iSeqID;}
	unsigned int GetCharID()			{ return m_iCharID;}
	TCHAR*		 GetAccountID()			{ return m_szAccountID;}
	CASHSHOP_JOB GetJobType()			{ return m_JobType;}

	const TCHAR* GetDataBuffer() const{return GetBuffer()+16;};

private:

	TCHAR	m_szAccountID[MAX_LEN_ID];
	UINT	m_iSeqID;
	CHARID	m_iCharID;
	CASHSHOP_JOB m_JobType ;
};
