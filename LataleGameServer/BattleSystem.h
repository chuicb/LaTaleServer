#pragma once

using namespace std;

#ifndef _RECT_OPERATOR
#define _RECT_OPERATOR

namespace _RECT_OPERATOR
{
	RECT& operator+=(RECT& rect,POINT pt)
	{
		rect.top += pt.y;
		rect.bottom += pt.y;
		rect.left += pt.x;
		rect.right += pt.x;
		return rect;
	}
	RECT& operator-=(RECT& rect,POINT pt)
	{
		rect.top -= pt.y;
		rect.bottom -= pt.y;
		rect.left -= pt.x;
		rect.right -= pt.x;
		return rect;
	}

	POINT operator-(const POINT& pt1,const POINT& pt2)
	{
		POINT temp;
		temp.x = pt1.x - pt2.x;
		temp.y = pt1.y - pt2.y;
		return temp;
	}
}
#endif

class SPBattleLoader;

class CBattleSystem
{
public:
	CBattleSystem(void);
	virtual ~CBattleSystem(void);

#ifdef _DEBUG
	void Dump();
#endif

	bool Init();
	bool LoadLDTFile(std::string strBattlePath);
	

	void CalcMapCoord(RECT& rt,const POINT& ptBasePos){rt += ptBasePos;}
	void CalcRelativeCoord(RECT& rt,const POINT& ptBasePos){rt -= ptBasePos;}

	float GetAccumulateTimeForPCAttacker(const unsigned int& uiAnimationIndex);	
	float GetAccumulateTimeForMOBAttacker(const ANIMATION_INDEX& iAnimationIndex,
		unsigned int uiClassID);	

	float GetCallTickTimeForPCAttacker(const unsigned int& uiAnimationIndex);			// for Attacker
	float GetCallTickTimeForMOBAttacker(
		const ANIMATION_INDEX& iAnimationIndex, unsigned int uiClassID);		// for Attacker
	float GetAccumulateTimeForPCAttackee(const unsigned int& uiAnimationIndex);		// for Attackee(PC,MOB)
	float GetAccumulateTimeForMOBAttackee(
		const ANIMATION_INDEX& iAnimationIndex, unsigned int uiClassID);		// for Attackee(PC,MOB)

	bool CollisionDetect(const RECT& rtAttackee,const vector<ATTACKINFO>& vAttackerPoints,const FACING& facing);
	bool GetCollisionBoxForPC(unsigned int uiAnimationIndex,const float& fAccumulatedTickTime,
		RECT& rtCollisionBox, int& iBeAttackedType);
	bool GetCollisionBoxForMOB(ANIMATION_INDEX iAnimationIndex,const float& fAccumulatedTickTime,RECT& rtCollisionBox,
		unsigned int uiClassID, int& iBeAttackedType);

	// PC/MOB의 공격 범위(모든 공격 박스들을 포함하는) RECT boundary 얻기
	bool GetAttackBoundary(ANIMATION_INDEX iAnimationIndex,RECT& rtBoundary,const FACING& facing,CLASS_ID classID, int& iAttackType);

//#if 0
//	bool AttackPC2PC(const int& iAttackType,const POINT& ptAttacker,const POINT& ptAttackee);
//	bool AttackPC2MOB(const int& iAttackType,const POINT& ptAttacker,const POINT& ptAttackee);
//	bool AttackMOB2PC(const int& iAttackType,const POINT& ptAttacker,const POINT& ptAttackee);
//#endif

	bool AttackPC2PC(int iAttackType,const POINT& ptAttackerPos,const POINT& ptAttackeePos,const RECT& rtAttackee,const FACING& facing);
	bool AttackPC2MOB(int iAttackType,const POINT& ptAttackerPos,const POINT& ptAttackeePos,const RECT& rtAttackee,const FACING& facing);
	bool AttackMOB2PC(int iAttackType,const POINT& ptAttackerPos,const POINT& ptAttackeePos,const RECT& rtAttackee,const FACING& facing, unsigned int uiClassID);

private:
	SPBattleLoader m_BattleLoader;
	SPBattleCluster* m_pBattleCluster;

	void UpdateCoordinate(vector<ATTACKINFO>& vAttackerPoints,const POINT& ptAttacker);

	bool InRect(const POINT& pt,const RECT& rect) const
	{
		return InRect(pt.x,pt.y,rect);
	}
	bool InRect(const int& x,const int& y,const RECT& rect) const
	{
		return ((rect.top<=y && y<=rect.bottom) && (rect.left<=x && x<=rect.right));
	}
	bool InRect(const RECT& rcSrc, const RECT& rcDst)
	{
		return !((rcSrc.left > rcDst.right) || (rcSrc.right < rcDst.left) ||
			(rcSrc.top > rcDst.bottom) || (rcSrc.bottom < rcDst.top));
	}
public:
	static CBattleSystem* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CBattleSystem;
		}
		return m_pInstance;
	}

private:
	static CBattleSystem* m_pInstance;

	CBattleSystem(const CBattleSystem&);				// 복사본 생성 방지
	CBattleSystem& operator=(const CBattleSystem&);		// 대입에 의한 생성 방지

};

#define GetBattleSystem() (CBattleSystem::GetInstance())