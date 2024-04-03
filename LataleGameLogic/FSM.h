// FSM.h : ai state 관리 only



#pragma once

//enum AI_STATE {
//	AI_STATE_NULL,
//	AI_STATE_STAND,
//	AI_STATE_WALK,
//	AI_STATE_JUMP,
//	AI_STATE_ATTACK_SPEEDY,
//	AI_STATE_ATTACK_MIGHTY,
//	//AI_STATE_FLY,
//	//AI_STATE_UP,
//	//AI_STATE_DOWN,
//	AI_STATE_ATTACKED,
//	AI_STATE_TURN,
//	AI_STATE_STOP,				// WALK => STOP => STAND
//	AI_STATE_CORPSE,			// Corpse 상태
//	AI_STATE_DEAD,				// respawn 대기 상태
//	AI_STATE_RESPAWN,			// 위치/스탯 초기화후
//	AI_STATE_MAX
//};
//
//enum MOBAI_TERM_COND			// Termination Condition
//{
//	TERM_NULL,
//	TERM_TIMEOUT,
//	TERM_POS,
//	MAX_TERM
//};

//
//class CFSM
//{
//public:
//	CFSM(void);
//	virtual ~CFSM(void);
//
//	void SetTermCondition(MOBAI_TERM_COND condition,DWORD dwTimeout,UINT uiPosX,UINT uiPosY);
//	MOBAI_TERM_COND GetTermCondition(){return m_TermCondition;}
//	DWORD GetTimeout(){return m_TermCondParam.dwTimeout;}
//	POINT GetDestination(){return m_TermCondParam.ptPos;}
//
//	void SetCurAIState(AI_STATE state){::InterlockedExchange((LPLONG)(&m_CurState),(LONG)state);}
//	void SetNextAIState(AI_STATE state){::InterlockedExchange((LPLONG)(&m_NextState),(LONG)state);}
//
//	AI_STATE GetCurAIState(){return m_CurState;}
//	AI_STATE GetNextAIState(){return m_NextState;}
//
//	bool Init();
//	void Reset();
//
//private:
//
//	AI_STATE m_CurState;
//	AI_STATE m_NextState;
//	MOBAI_TERM_COND m_TermCondition;
//
//	union TERM_CONDITION_DATA
//	{
//		DWORD dwTimeout;
//		POINT ptPos;
//	};
//
//	TERM_CONDITION_DATA m_TermCondParam;		// 종료 조건관련 데이터
//};
