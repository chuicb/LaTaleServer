#pragma once

#ifndef CHARACTER_H
#define CHARACTER_H 1

#include "BaseAbility.h"
#include "MovingObject.h"
#include "./LockObject.h"
#include "../LataleGameLogic/Item.h"
#include "../LataleGameLogic/UDFCommand.h"
#include "../LataleGameLogic/Effect.h"
#include "../LataleGameLogic/PCSkill.h"

#include <hash_map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef struct _ENEMY_ELEMENT
{
	GU_ID		ObjectGUID;
	int			iDamage;
	UINT32		uiTeamID;
	int			iHeroPoint;

} ENEMY_ELEMENT, *PENEMY_ELEMENT;

typedef hash_map<GU_ID, ENEMY_ELEMENT>				STL_EnemyList;
typedef hash_map<GU_ID, ENEMY_ELEMENT>::iterator	STL_EnemyList_i;
typedef hash_map<GU_ID, ENEMY_ELEMENT>::value_type	STL_EnemyList_vt;
typedef pair<STL_EnemyList_i, bool>					STL_EnemyList_pr;

class CEnemyHandler
{
protected:
	STL_EnemyList	m_stlEnemyList;

public:
	bool AddEnemy(GU_ID ObjectGUID, int iDamage, UINT32 uiTeamID);
	void RemoveEnemy(GU_ID ObjectGUID);
	void ClearEnemy();
	STL_EnemyList* GetEnemyList(){ return &m_stlEnemyList; }
	GU_ID GetHero();

public:
	CEnemyHandler(){;}
	~CEnemyHandler(){;}

};
//
//
// Enemy Section End
//
//////////////////////////////////////////////////////////////////////////

class CMovingObject;
class CAbility;
class CEffectHandler;
enum APC_BEATTACKED_INDEX;
#define	MAX_MOB_ARRANGED_PER_CHAR 10

enum ABILITY_TYPE{ABILITY_BASE, ABILITY_EFFECT, ABILITY_CURRENT, ABILITY_MAX};
class CCharacter : public CMovingObject, public CAbility
{
public:
	CCharacter(void);
	~CCharacter(void);

private:

	//// Ability
	GENDER			m_Sex; 	
	CLASS_TYPE		m_ClassType;

	UINT16			m_uiLevel;	
	TCHAR			m_szName[LEN_NAME+4];	// 1(for NULL), 3(dummy for align)
	UINT32			m_uiCharID;				// DB 관련 작업을 할때만 사용할 것. 패킷 송수신은 InstanceID(GetID())를 사용
	
	CEffectHandler	m_EffectHandler;
	CEnemyHandler	m_objEnemyHandler;
	UINT			m_tmRecvTickCount; 


protected:
	UINT64			m_uiAttackCommand;

	UINT64			m_uiCurAction;
	UINT			m_uiCurAnimationIndex;
	float			m_fCurFrameAccumulatedTickTime;		// 공격 또는 이동중의 Current Frame index를 얻은데 사용 (피격시 CollitionBox를 구하기 위해 사용됨)
	float			m_fCurAnimationAccumulateTime;

	int				m_iAccmulateDemage;
	int				m_iCurBeAttackedIndex;
	int				m_iCurAttackType;

	UINT			m_uiTargetType;

	CStatusValue	m_ModMHP;
	CStatusValue	m_ModMSP;

	// 소환몹
	UINT			m_iMobID[MAX_MOB_ARRANGED_PER_CHAR];
	int				m_iMobCount;
public:

	virtual bool IsDead() = 0;
	virtual bool IsInvincible()	{ return false; }
	virtual bool IsChangeAspect();
	virtual bool IsRidePet();
	
	UINT32 GetCharID();
	void SetCharID(UINT32 charID);

	// Skill 에 필요한 아이템 체크시
	virtual bool CheckEquipItem(ITEM_KIND /*iItemKind*/, UINT8 /*iSlot = EQUIP_SLOT_WEAPON1*/) { return true;} // 기본 무기 슬롯


	TCHAR* GetName() { return m_szName;}
	void SetName(TCHAR* pszName,int len) {_tcsncpy(m_szName,pszName,len); m_szName[LEN_NAME]= '\0';}

	bool GetMovingInfo(MOVING_STATUS &MovingStatus);
	virtual bool GetCharInfo2(CHARACTER_INFO2* /*pCharInfo*/){return false;}
	virtual bool GetCharStatInfo(STATUS_INFO* pStatusInfo)=0;

	// 현재 액션 실행.	Action = {LEFT | RIGHT | DOWN | UP | ATTACK | ...}
	bool ExecuteCurAction();

	void ActionCommand(LPARAM lParam);
	void ActionCompleteCommand(LPARAM lParam);

	//void SetAttackCommand(UINT uiAttackCommand) {::InterlockedExchange((LPLONG)(&m_uiAttackCommand),(LONG)uiAttackCommand);}
	void SetAttackCommand(UINT64 uiAttackCommand) {m_uiAttackCommand = uiAttackCommand;}
	UINT64 GetAttackCommand(){return m_uiAttackCommand;}

	float GetCurFrameTickTime(){return m_fCurFrameAccumulatedTickTime;}
	void SetCurFrameTickTime(float fTime){m_fCurFrameAccumulatedTickTime = fTime;}
	unsigned int GetCurAnimationIndex(){return m_uiCurAnimationIndex;}
	void SetCurAnimationIndex(unsigned int uiAnimationIndex){m_uiCurAnimationIndex = uiAnimationIndex;}
	
	void SetAccmulateDemage(int iDemage)	{ m_iAccmulateDemage = iDemage; }
	void SetAccmulateIncDemage(int iDemage) { m_iAccmulateDemage += iDemage; }
	int GetAccmulateDemage()	{ return m_iAccmulateDemage; }

	void SetCurBeAttackedIndex(int iIndex) { m_iCurBeAttackedIndex = iIndex; }
	int GetCurBeAttackedIndex()	{ return m_iCurBeAttackedIndex; }

	void SetCurAttackType(int iType)		{ m_iCurAttackType = iType; }
	int GetCurAttackType()					{ return m_iCurAttackType; }

	void SetTargetType(unsigned int uiType)	{ m_uiTargetType = uiType; }
	unsigned int GetTargetType()			{ return m_uiTargetType; }

	//virtual void CheckAttackAction();

	virtual bool Init(void);
	virtual void Exit(void);

	UINT16		GetLevel()		{ return m_uiLevel;		}
	CLASS_TYPE	GetClass()		{ return m_ClassType;	}
	GENDER		GetGender()		{ return m_Sex;			}
	INT32 GetModMHP()	{return m_ModMHP.Get();}
	INT32 GetModMSP()	{return m_ModMSP.Get();}


	void SetLevel	( UINT16 uiValue		){ m_uiLevel	= uiValue;		}
	void SetClass	( CLASS_TYPE ClassType	){ m_ClassType	= ClassType;	}
	void SetGender	( GENDER iGender		){ m_Sex		= iGender;		}

	void SetModMHP(int iValue)	{ m_ModMHP.Set(iValue);} // 렙업시마다 변경
	void SetModMSP(int iValue)	{ m_ModMSP.Set(iValue);} // 렙업시마다 변경

	void RecvStat();
	//void RefreshBasicMHP();
	//void RefreshBasicMSP();

	//////////////////////////////////////////////////////////////////////////
	//
	//
	// Ability Section Start
	//
	//
	//


	// 능력치를 적용 Command 실행부.
	bool EffectStatus(const STATUS_CMD &tStatus);   
	bool EffectStatus(const STATUS_CMD tStatus[], int iMaxStatusCmd);   



	//////////////////////////////////////////////////////////////////////////
	//
	//	Current Ability : 각종스탯에 의한 최종값 추출 인터페이스.
	//
	
	// 물리공격력/ 마법 공격력 Damage
	/*
	**
	* 
	* 
	*/

	// Getting Interface 

	virtual int GetDefense()	{ return GetCurrentValue(ABILITY_DEF); }// 방어력
	//virtual int GetResist(ABILITY tAttackType);

	virtual UINT64 GetMoney	()			{ return 0; }
	virtual int GetFame			( )		{ return 0; }
	virtual int GetBasicFame	( )		{ return 0; }
	virtual void AddEffectFame	(int /*iFame*/ )		{ return; }
	virtual void AddBasicFame	(int /*iFame*/ )		{ return; }
	virtual void AddRatioFame	(int /*iFameRatio*/)	{ return; }	

	//
	//
	// Ability Section End
	//
	//
	//////////////////////////////////////////////////////////////////////////

	//int GetEffectAP( int iAP, int iEffectAP = 0, float fRatio = 1.0f);
	//int GetAP(ATK_TYPE tAttackType);
	//int	GetMP(ELEMENT tElement);
	//int GetEffectMP( int iMP, int iEffectMP = 0, float fRatio = 1.0f);

	//int GetEffectMP( iEffectAP, int iEffectAP, float fRatio);
	//int GetMP(ELEMENT tElement);
	

	//////////////////////////////////////////////////////////////////////////
	//
	//
	


	virtual bool CheckItemKind(ITEM_KIND /*iItemKind*/, UINT8 /*iSlot*/)  {return true;}
	bool CheckDead();
	bool CheckAction(UINT64 iAction); // 현재 액션이 파라미터 액션과 같은지를 체크

	// 요구조건 검증 Command 실행부.
	int ConsumeStat( int iNumOfConsumeStat,CONSUME_STAT ConsumeStatInfo[], int iLv = 0);
	int CheckRequire( REQUIRE_CMD ReqList[], int iMaxCheckCmd);
	bool CheckRequireStat(USE_REQ pRequireInfo[], int iNumOfUSE_REQ /* 최대 MAX_LT_COMMAND만큼 */, int iLv /* 보정 상수 */);
	//int FindID4RemoveByActionCommand(UINT32 iEffectIntanceID[], unsigned int iAction) ;// 0:아템/액션 1: 아템 장착부위에 끼고 있는지 2: 아이템 종류를 차고 있는지*/ )

	virtual int OnAttack(CCharacter* /*pTargeter*/){return 0;}					// 공격
	virtual void OnDead(KNOCKBACK_INFO&){;} 
	virtual void OnDestroy(){;}
	virtual void UseItem(){;} 
	virtual void UseSkill(CCharacter* /*pTargeter*/){;}							// 스킬 사용시

	virtual int OnAttacked(int /*iValue*/){return 0;}			// 피격시
	virtual int OnKnockBack(int, UINT64 , KNOCKBACK_INFO&){return 0;}		// 피격시
	virtual void OnRestorePos()		{}
	
	//virtual void MakeStatusPackData(CPacketComposer&){ return 0;}
	//
	void Debug();
	void GetCharBaseInfo(CREATURE_INFO &tBaseInfo);
	
	// Effect Handler
	CEffectHandler&		GetEffectHandler();

	// Enemy Handler
	CEnemyHandler*		GetEnemyHandler();

	CCastingHandler*	GetCastingHandler();

	void InitHitCount();
	int SetHitCount();

	bool AddMob(UINT iMobID);
	bool DelMob(UINT iMobID);
	void DeadChildMob();
	int  GetMobCount()	{ return m_iMobCount; }

protected:
	CCastingHandler	m_CastingHandler;

	UINT			m_LastHitTime;

};


#include "Character.inl"

#endif