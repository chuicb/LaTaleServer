// BaseInfoManager.h
#pragma once

#define EVENT_LOG_ADDTIME 24*60*60

class CEventCheck
{
private:
	__time64_t	m_tmStartTime;
	__time64_t	m_tmEndTime;
	UINT		m_iEventID;
	UINT		m_iEventPoint;
	bool		m_bCheck;
	bool		m_bAddition;

public:
	CEventCheck()
	{
		Reset();
	}

	~CEventCheck(){;}

	CEventCheck& operator=(const CEventCheck& src)
	{
		m_tmStartTime	= src.m_tmStartTime;
		m_tmEndTime		= src.m_tmEndTime;
		m_iEventID		= src.m_iEventID;
		m_iEventPoint	= src.m_iEventPoint;
		m_bCheck		= src.m_bCheck;
		m_bAddition		= src.m_bAddition;
		return *this;
	}

	void Reset()
	{
		m_bCheck		= false;
		m_bAddition		= true;
		m_tmStartTime	= _time64(NULL);
		m_tmEndTime		= _time64(NULL);
		m_iEventID		= 0;
		m_iEventPoint	= 0;
	};

	void SetEventID(int iEventID){ m_iEventID = iEventID; m_bCheck= true;}
	void SetEventPoint(int iEventPoint)
	{
		if(m_iEventPoint<0)
		{
			m_bAddition = false;
			iEventPoint = abs(iEventPoint);
		}
		m_iEventPoint = iEventPoint;
	}

	UINT GetEventID(){return m_iEventID;}
	UINT GetEventPoint(){return m_iEventPoint;}
	bool IsAddition()	{ return m_bAddition;}

	void SetTime(__time64_t tmStart, __time64_t tmEnd)	
	{ 
		m_tmStartTime= tmStart - EVENT_LOG_ADDTIME; m_tmEndTime = tmEnd;
	}

	bool CheckEvent()
	{ 
		if(m_bCheck && m_tmStartTime <= _time64(NULL) && m_tmEndTime >= _time64(NULL)) return true; 
		return false;
	}

	bool IsValid()
	{
		if(m_iEventID == 0) return false;
		if(m_iEventPoint == 0 ) return false;
		return true;
	}
} ;

class CBaseInfoManager
{
public:
	CBaseInfoManager(){;}
	virtual ~CBaseInfoManager(){;}

	virtual CEventCheck* GetValidEventCheck(int iTypeID) = 0;
};