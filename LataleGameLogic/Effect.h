#pragma once

#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	// .NET2003 전용 해시맵 사용때문에.. 
#endif
#include <hash_map>

using namespace stdext;

#include "EffectManager.h"
#include "../LataleGameServer/BaseEntity.h"
#include "./ItemManager.h"

typedef struct _CHAR_BUFF
{
	int iBuffID;
	int iBuffLv;
	int iEffectInatnaceID;
	int iEffectID;
} CHAR_BUFF;

class CBuffHandler
{
public:
	typedef hash_map<int, CHAR_BUFF *> BUFF_LIST; // Buff ID , Buff Level

public:
	CBuffHandler();
	~CBuffHandler();

	void InitBuffHandler();
	bool CheckBuff(int iCheckBuffID, int iBuffLevel);
	bool RemoveBuff(int iBuffID);	
	bool ApplyBuff(CHAR_BUFF *pBuff); // 있는 경우 적용하고 false를 낸다.
	int GetEffectIDByBuffID(int iBuffID);


private:
	BUFF_LIST m_BuffList;
};

typedef  struct _EFFECT
{
	unsigned int iInstanceID;
	int		iEffectID	;
	INT8	iEnabled	; // 효과값적용카운터
	GU_ID	iCasterGUID	;
	UINT8	iEffectLv	;
	time_t	iStartTime	; // 단위 : 0.1초
	int 	iLifeTime	; // 단위 : 0.1초
	INT8	iAura		; // 오라에 의해서 받은 효과
} EFFECT, *PEFFECT;

#define MAX_CHAR_EFFECT		 50
#define MAX_CHAR_AURA_EFFECT 10
#define MAX_CHAR_AURA_CHILD_EFFECT (MAX_CHAR_AURA_EFFECT * TEAM_MAX_MEMBER)

//////////////////////////////////////////////////////////////////////////
//
// PC/MONSTER의 Effect 관리
//
//
//	일회성인 것들은 바로 처리하고 끝내 버리고 
//	KEEP & TOGGLE 형에 대해서만 리스트 관리를 한다.


typedef hash_map<UINT32, EFFECT *> CHAR_EFFECT_LIST; // KEY : m_iInstanceID 
class CEffectHandler
{


public:
	CEffectHandler(){ InitEffectHandler();}
	virtual ~CEffectHandler(){InitEffectHandler();}

	CBuffHandler	 m_BuffHandler;

	UINT32 AddEffect(const EFFECT_DATA &tEffectData, bool bEnabled, bool bAuraChild);
	void InitEffectHandler(); 
	EFFECT* GetEffect(UINT32 iEffectInstanseID); // 해당 스킬을 가졌는지 체크	. 가졌으면 tPCEffect에 담아준다.
	bool CheckHaveEffect(EFFECT_ID iEffectID);// EffectID 를 가지고 있는지 체크

	// Buff Handler
	CBuffHandler&	GetBuffHandler();
	bool CheckBuff(int iBuffID, int iBuffLevel);
	bool ApplyBuff(CHAR_BUFF *pBuff);
	int GetEffectIDByBuffID(int iBuffID);

	// 이팩트를 지우기.
	bool RemoveEffect(UINT32 iInstanceID);
	int RemoveEffectByEffectID(int iEffectID, EFFECT RemoveEffect[]);

	// 오라에 의한 파생이팩트 지우기
	int RemoveAuraChildEffect(EFFECT RmEffect[]);
	int RemoveAuraChildEffectByCaster(EFFECT RmEffect[], GU_ID iCasterID, int iEffectID);
	int RemoveAllAuraChildEffectByCaster(EFFECT RmEffect[], GU_ID iCasterID);
	

	int RemoveByActionCommand(UINT64 iAction, EFFECT RemoveEffect[]);
	int RemoveByItemChange(UINT8 iChangedSlot, ITEM_KIND CurrKind, EFFECT RemoveEffect[]);

	// 이팩트를 유지하면서 효과값만 적용시키지 않음.
	int DisableEffectByActionCommand(UINT64 iAction, EFFECT RemoveEffect[]);
	int DisableEffectByItemChange(UINT8 iChangedSlot, ITEM_KIND CurrKind, EFFECT RemoveEffect[]);


	bool CheckEffectDelay(int);
	void SetEffectDelay(int iTime) {::InterlockedExchange(reinterpret_cast<LPLONG>(&m_iAccEffectDelay),iTime);}
	int GetEffectDelay();


	CHAR_EFFECT_LIST m_EffectList;
protected:
	UINT32 GetInstanceID()	{ return m_iInstanceID++;}

	int m_iAccEffectDelay;
	UINT32 m_iInstanceID;

	//int		m_iPhysicNorDamAttackerTriger;			// 일반공격 공격자 발동 이팩트 있는지 유무
	//int		m_iPhysicNorDamDefenserTriger;			// 일반공격 피격자 발동 이팩트 있는지 유무
	//int		m_iPhysicCriDamAttackerTriger;			// 크리공격 공격자 발동 이팩트 있는지 유무
	//int		m_iPhysicCriDamDefenserTriger;			// 크리공격 피격자 발동 이팩트 있는지 유무

	//int		m_iMagicNorDamAttackerTriger;			// 마법공격 공격자 발동 이팩트 있는지 유무
	//int		m_iMagicNorDamDefenserTriger;			// 마법공격 피격자 발동 이팩트 있는지 유무
	//int		m_iMagicCriDamAttackerTriger;			// 마법공격 공격자 발동 이팩트 있는지 유무
	//int		m_iMagicCriDamDefenserTriger;			// 마법공격 피격자 발동 이팩트 있는지 유무


	CLockObject m_Lock;
};






#include "Effect.inl"

//class CEffectHandler
//{
//public:
//	CEffectHandler();
//	~CEffectHandler();
//
//	typedef multimap<int, EFFECT> CHAR_EFFECT_LIST; // effectId, apply remain time
//
//public:
//	CHAR_EFFECT_LIST  m_EffectList;
//
//private:
//
//};


// 발동된 이후


//class CCToggleEffect
//{
//public:
//	typedef list<int, int> TOGGLE_TYPE_LIST; // effect id , Checking 시간(GetTickCount)
//
//	CCToggleEffect();
//	~CCToggleEffect();
//
//	AddEffect();			// 이팩트가 발동되었을때.
//	RemoveEffect();			// 이팩트가 빠지는 조건이 되었을때 사용.
//
//protected:
//	TOGGLE_TYPE_LIST m_ToggleList;
//
//};