#pragma  once
//
// User 소유의 스킬
//
#include "PacketID.h"
#include "LockObject.h"
#include "TimerQueue.h"
#include "Motion.h"

#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	// .NET2003 전용 해시맵 사용때문에.. 
#endif
#include <hash_map>

using namespace stdext;

// 스킬 요소 관리
class CSkill
{
public :

	CSkill(){ Reset();}
	

	void Learn(int iSkillID, short iSkillLv, short iSkillNo)
	{
		SetID(iSkillID);	// 
		SetBaseLv(iSkillLv);	// 
		SetNo(iSkillNo);	// 
		SetLearn(true);
	}
	void MakeData(CHAR_SKILL &tCharSkill)
	{
		tCharSkill.iSkillID = m_iSkillID		;	// 
		tCharSkill.iSkillLv = m_iSkillLv		;	// 
		tCharSkill.iSkillCurrLv = m_iSkillCurrLv		;	// 
		tCharSkill.iSkillNo = m_iSkillNo		;	// 
	}
	void Reset()
	{
		m_iSkillID			= 0;	// 
		m_iSkillLv			= 0;	// 
		m_iSkillEffLv		= 0; 
		m_iSkillCurrLv		= 0;
		m_iSkillNo			= 0;	// 
		m_bLearn			= false;
	}

	int		GetID()		{return m_iSkillID;}
	short	GetBaseLv()	{return m_iSkillLv;}
	short	GetCurrLv()	{return m_iSkillCurrLv;}
	short	GetEffLv()	{return m_iSkillEffLv;}
	UINT16	GetNo()		{return m_iSkillNo;}
	bool	IsLearn()	{return m_bLearn;}

	void	SetID		(int	iSkillID)	{ m_iSkillID = iSkillID;}
	void	SetBaseLv	(short	iBaseLv	)	{ m_iSkillLv = iBaseLv; m_iSkillCurrLv = m_iSkillLv + m_iSkillEffLv;}	
	void	SetEffLv	(short	iEffLv	)	{ m_iSkillEffLv = iEffLv; m_iSkillCurrLv = m_iSkillLv + m_iSkillEffLv;}
	void	SetNo		(UINT16 iNo		)	{ m_iSkillNo = iNo;}
	void	SetLearn	(bool bLearn	)	{ m_bLearn = bLearn;}

	~CSkill(){ Reset();}

private:
	int				m_iSkillID;	// SKILL.LDT::ItemID
	short			m_iSkillLv;	// PC가 포인트를 찍어서 올린 고유값.
	short			m_iSkillEffLv; // 이팩트값(아이템 장착/스킬/버프 등을 통해서 올린 임시적인 값)
	short			m_iSkillCurrLv;// m_iSkillEffLv + m_iSkillLv
	UINT16			m_iSkillNo;	// 스킬 오더링용
	bool 			m_bLearn;
	

};

class CSkillHandler
{
public:
	typedef hash_map<int, CSkill*> CHAR_SKILL_LIST;

public:
	CSkillHandler();
	~CSkillHandler();

	bool	AddSkillList		(CSkill *pSkill	);
	void	SetLastSkillNo		(unsigned short iSkillNo		);
	unsigned short	GetNextSkillNo		(){	return ++m_iLastSkillNo;	}
	void 	ResetSkillHandler	(); 
	CSkill* GetSkill			(int iSkillID);
	bool 	UpgradeSkill		(int iSkillID);

	short	GetSkillPoint		(){ return (short)m_iSkillFreePoint.Get(); } // 예제임.
	short	GetExtendSkillPoint	() { return (short)m_iExtendSkillPoint.Get(); } // 예제임.
	void 	SetSkillPoint		(int iValue){ m_iSkillFreePoint.Set(iValue);}
	void 	SetExtendSkillPoint	(int iValue){ m_iExtendSkillPoint.Set(iValue);}
	void 	AddSkillPoint		(int iValue){ m_iSkillFreePoint.Add(iValue);}

	bool	CheckSkillDelay		(int);
	void	SetSkillDelay		(int iTime) {::InterlockedExchange(reinterpret_cast<LPLONG>(&m_iAccSkillDelay),iTime);}
	int		GetSkillDelay		();
	bool	CheckLearnSkill		(int iSkillID);
	
	CHAR_SKILL_LIST& GetSkillList(){return m_SkillList;}


protected:
	
	int m_iAccSkillDelay;

	CStatusValue m_iSkillFreePoint;	// 현재남아있는 스킬포인트.

	// 스킬포인트 = 렙업시발생하는 포인트 + 퀘스트등 외부적으로 발생하는 포인트
	CStatusValue m_iExtendSkillPoint;	// 렙업이 아닌 외부적 환경에 의해서 얻어진 스킬 포인트의 총합. ( read only)
	
	unsigned short m_iLastSkillNo;
	CHAR_SKILL_LIST m_SkillList;
};


//////////////////////////////////////////////////////////////////////////
// 
// COOL TIME
//
#ifdef __USE_UINT64_TIMER
typedef UINT64 APPLY_COOL_TIME;
#else
typedef DWORD APPLY_COOL_TIME;
#endif

// mijin 디비에 applyCoolTime이 1800초(30분)일때만 저장된다
#define COOLTIME_SAVE_TIME 1800

class CCoolTimeHandler
{
public:
	typedef hash_map<int, APPLY_COOL_TIME> COOL_TIME_LIST; // COOL TIME ID , ApplyCoolTime
	typedef hash_map<int, COOLTIME_DATA> COOL_TIME_SAVELIST; // COOL TIME ID , COOLTIME_DATA

public:
	CCoolTimeHandler();
	~CCoolTimeHandler();

	bool CheckCoolTime(int iCheckCoolTimeID);
	bool ApplyCoolTime(int iApplyCoolTimeID, APPLY_COOL_TIME &ApplyCoolTime); //

	//저장형쿨타임
	bool SaveCoolTime(COOLTIME_DATA &tPCCoolTime);

	void Reset();

	COOL_TIME_SAVELIST& GetCoolTimeSaveList(){return m_CoolTimeSaveList;}

protected:
	COOL_TIME_LIST m_CoolTimeList;

	//저장형쿨타임
	COOL_TIME_SAVELIST m_CoolTimeSaveList;

};

//////////////////////////////////////////////////////////////////////////
//
// Quick Slot
//
//



class CQuickSlot
{

public:
	CQuickSlot()
	{
		Clear();
	}
	~CQuickSlot(){;}

public:

	void Clear()	{ memset(m_QuickSlot,0,sizeof(QUICK_SLOT)*MAX_QUICK_SLOT);}
	void Reset()	{ Clear(); }

	bool GetSlotData(UINT8 iSlot,LINKED_DATA &SlotData) 
	{
		if(iSlot >= MAX_QUICK_SLOT) return false;
		SlotData = m_QuickSlot[iSlot].LinkedData;
		return true;
	}

	bool SetSlotData( UINT8 iSlot, LINKED_DATA &LinkedData) 
	{
		if(iSlot >= MAX_QUICK_SLOT) return false;
		m_QuickSlot[iSlot].LinkedData	= LinkedData;
		return true;
	}


public:

	QUICK_SLOT m_QuickSlot[MAX_QUICK_SLOT];
};


class CCastingHandler
{
private:
	unsigned int	m_iTotalCount;
	DWORD			m_iStartTime[MAX_SKILL_EFFECT_REPEAT];

	CMotionInfo::MOTION_EFFECT  m_MotionEffect[MAX_SKILL_EFFECT_REPEAT];

	TIMER_CALLBACK	m_fn;		// fn을 StartTime 때 발동한다.
	CMotionInfo*	m_pMotion;	// skill/motion
	int				m_iEffectLv;	
	DWORD			m_iCheckTime;

public:
	CCastingHandler(){;}
	~CCastingHandler(){;}

	void			SetCastingDelay(int iStartDelay,  CMotionInfo::MOTION_EFFECT& pMotionEffect );
	void			SetStartTime(int iPos, int iTime)	{ m_iStartTime[iPos] = iTime;}

	CMotionInfo::MOTION_EFFECT*	GetMotionEffect(int i);
	bool			SetCastingFunc(TIMER_CALLBACK fn, CMotionInfo *pMotion, int iEffectLv);
	void			ClearCasting()							;
	DWORD			GetDelayedStartTime(int i)				;
	int				GetTotalCount()							;
	TIMER_CALLBACK	GetFunc()								;
	void			RemoveCastingDelay(int i)				;
	CMotionInfo*	GetMotionInfo()							;

	bool CheckMotion()					;					
	void SetNextCheckTime()				;	// 다음 체크타임을 세팅.
	int  GetEffectLv()					;

};