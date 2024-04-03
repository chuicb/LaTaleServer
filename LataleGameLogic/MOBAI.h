// MOBAI.h

#pragma once

#define MOBAI_ATTACK_NUM_MAX			6
#define MOBAI_IDLE_NUM_MAX				5

enum AI_STATE {
	AI_STATE_IDLE,
	AI_STATE_ATTACKED,			// ÇÇ°Ý
	AI_STATE_BATTLE,			// °ø°Ý
	AI_STATE_RETREAT,			// Åð°¢
};

struct MOBAI_ATTACK_INFO
{
	float fDefaultDelayTime;

	bool bCheckUsed[MOBAI_ATTACK_NUM_MAX];
	bool bCheckAttackRgn[MOBAI_ATTACK_NUM_MAX];
	RECT rcAttackRgn[MOBAI_ATTACK_NUM_MAX];

	int iTargetRequireType[MOBAI_ATTACK_NUM_MAX];
	int iTargetRequireID[MOBAI_ATTACK_NUM_MAX];
	int iTargetRequireValue1[MOBAI_ATTACK_NUM_MAX];
	int iTargetRequireValue2[MOBAI_ATTACK_NUM_MAX];

	int iRequireType[MOBAI_ATTACK_NUM_MAX];
	int iRequireID[MOBAI_ATTACK_NUM_MAX];
	int iRequireValue1[MOBAI_ATTACK_NUM_MAX];
	int iRequireValue2[MOBAI_ATTACK_NUM_MAX];

	int iProbability[MOBAI_ATTACK_NUM_MAX];
	float fDelayMinTime[MOBAI_ATTACK_NUM_MAX];
	float fDelayMaxTime[MOBAI_ATTACK_NUM_MAX];
	float fCoolTime[MOBAI_ATTACK_NUM_MAX];
};


// MOB_ACTION.LDT
struct MOBAI_INFO
{
	int iValidAction;
	int iIdleAction[MOBAI_IDLE_NUM_MAX];
	int iIdleProbability[MOBAI_IDLE_NUM_MAX];
	float fIdleMinTime[MOBAI_IDLE_NUM_MAX];
	float fIdleMaxTime[MOBAI_IDLE_NUM_MAX];
	int iTotalProbability;

	float fTargetScanTime;
	float fTargetChangeTime;
	float fTraceLimiteCheckTime;
	float fTraceCheckTime;
	float fTraceGiveupTime;

	RECT rcScanRgn;					// _Rect_Left,...
	RECT rcTraceRgn;				// _Chase_Rect_Left,...
	RECT rcTraceLimiteRgn;			// _Charge_Rect_Left,...

	int iTraceMoveProbability;		// ÃßÀû °ü·Ã È®·ü
	int iTraceRunProbability;
	int iTotalTraceProbability;
	int iRetreatMoveProbability;	// Åð°¢ °ü·Ã È®·ü
	int iRetreatRunProbability;
	int iTotalRetreatProbability;

	float fTraceActionMinTime;
	float fTraceActionMaxTime;
	float fRetreatActionMinTime;
	float fRetreatActionMaxTime;
	
	bool bRetreatType;
	int iRetreatHP;

	bool bCallType;
	float bCallDelayTime;
	RECT rcCallRgn;

	MOBAI_ATTACK_INFO AttackInfo;
};

class CMOBAI
{
public:
	virtual ~CMOBAI()	{}

	virtual bool Init() = 0;
	virtual void Process(float fElapsedTime) = 0;
	virtual void ChangeState(AI_STATE eState) = 0;
	virtual void SetMOBAIInfo(MOBAI_INFO& info) = 0;
	virtual void SetCurAction(UINT64 uiAction) = 0;
	virtual void EnemyClear() = 0;

protected:
	CMOBAI()	{}
};


/*
enum AI_STATE {
	AI_STATE_IDLE,
	AI_STATE_ATTACKED,
	AI_STATE_BATTLE,
};

struct MOBAI_INFO
{
	float fMinMoveTime;
	float fMaxMoveTime;
	float fMinStandTime;
	float fMaxStandTime;

	float fTargetScanTime;
	float fTargetChangeTime;

	float fTraceCheckTime;
	float fMinMeleeAttackDelayTime;
	float fMaxMeleeAttackDelayTime;
	float fMinRangeAttackDelayTime;
	float fMaxRangeAttackDelayTime;
	float fTraceGiveupTime;

	RECT rcScanRgn;
	RECT rcTraceRgn;
	RECT rcMeleeRgn;
	RECT rcRangeRgn;
};

class CCharacter;
class CMOBAI
{
public:
	virtual ~CMOBAI()	{}

	virtual bool Init() = 0;
	virtual void Process(float fElapsedTime) = 0;
	virtual void ChangeState(AI_STATE eState) = 0;
	virtual void SetMOBAIInfo(MOBAI_INFO& info) = 0;
	virtual void SetCurAction(UINT64 uiAction) = 0;
	virtual void EnemyClear() = 0;

protected:
	CMOBAI()	{}
};
*/
