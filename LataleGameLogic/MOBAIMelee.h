
#pragma once

enum TARGET_DIRECTION
{
	TD_OUT		= 0,
	TD_IN_X		= 1<<0,
	TD_IN_Y		= 1<<1,
	TD_LEFT		= 1<<2,
	TD_RIGHT	= 1<<3,
	TD_UP		= 1<<4,
	TD_DOWN		= 1<<5,
};

class CMOBAI;
class CMOBAIMelee : public CMOBAI
{
public:
	CMOBAIMelee(CMonster* pkMonster, bool bFirstAttack = true);
	virtual ~CMOBAIMelee();

	virtual bool Init();
	virtual void Process(float fElapsedTime);
	virtual void ChangeState(AI_STATE eState);
	virtual void SetMOBAIInfo(MOBAI_INFO& info);
	virtual void SetCurAction(UINT64 uiAction);
	virtual void EnemyClear();

protected:
	virtual void OnStateIdle();
	virtual void OnStateBattle();
	virtual void OnStateAttacked();
	virtual void OnStateRetreat();
	inline void StateProcess();

	virtual bool SendParentAction(UINT64 uiAction);
	
	virtual bool IsEnemyScan();
	virtual bool ChangeEnemy();
	virtual bool CheckGiveupEnemy();
	virtual bool CheckAttack();
	virtual bool CheckTrace();
	virtual bool CheckRetreat();

	virtual bool CheckRange(RECT& rcSelfRgn, RECT& rcEnemyRgn, unsigned int& uiDirection);
	virtual int GetTrargetRange();
	
	virtual void SetTraceActionType();
	virtual void CheckTraceAction(unsigned int uiDirection);

	virtual void SetRetreatActionType();

	virtual bool CheckAttribute(unsigned int uiDirection,
		float fPosX, float fPosY, float fEnemyPosX, float fEnemyPosY);
	virtual int CheckMovable(unsigned __int64 uiAction);

	void GetCollisionRgn(RECT& rcSelf, RECT& rcEnemy, RECT* pCollisionRgn = NULL);
	
	virtual void SetIdleAction();
	void BatteTimeInit();

	bool IsAttackAction();
	static ANIMATION_INDEX GetAniIndex(int iAttackNo);

protected:
	AI_STATE m_eCurState;
	MOBAI_INFO m_AIInfo;
	UINT64 m_uiAction;

	float m_fChangeIdleTime;
	float m_fEnemyScanTime;
	float m_fAccumulateTime;
	float m_fChangeEnemyAccuTime;
	float m_fTraceLimiteAccuTime;
	float m_fTraceAccuTime;
	float m_fTraceGiveupAccuTime;
	float m_fAttackAccuTime;
	float m_fAttackDelayTime;
	float m_fRetreatAccuTime;
	float m_fRetreatDelayTime;
	
	float m_fAttackCoolAccuTime[MOBAI_ATTACK_NUM_MAX];
	bool m_bAttackCoolTime[MOBAI_ATTACK_NUM_MAX];

	float m_fTraceActionAccuTime;
	float m_fTraceActionDelayTime;
	int m_iTraceActionType;

	float m_fRetreatActionAccuTime;
	float m_fRetreatActionDelayTime;
	int m_iRetreatActionType;

	bool m_bFirstAttack;
	bool m_bOnceRetreat;

	GU_ID m_iCurEnemyID;
	CLTAutoPtr<CPC> m_spCurEnemy;

	CMonster* m_pkParent;
};