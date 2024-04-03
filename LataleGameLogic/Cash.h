#pragma once

// PC가 가진 캐쉬정보
class CCash
{
public:
	CCash()			{ Reset();}
	~CCash()		{ Reset();}

	void Reset();
	
	CStatusValue m_Oz;
	CStatusValue m_BounusOz;
	CStatusValue m_Mileage;

	int GetOz()				{ return m_Oz.Get();		}
	int GetBounusOz()		{ return m_BounusOz.Get();	}
	int GetMileage()		{ return m_Mileage.Get();	}

	void SetCash(int iRemainOz, int iBounusOz, int iMileage);

private:

};

#include "Cash.inl"