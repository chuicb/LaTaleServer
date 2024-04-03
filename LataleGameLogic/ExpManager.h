#pragma once 


#include "../LataleGameServer/Character.h"
#include "./GameLogicDefines.h"
//////////////////////////////////////////////////////////////////////////
//	
// 경험치 테이블
//
//

typedef __int64 EXP;


#define SZ_LV_POOL			(CHAR_LIMIT_LV + 1)


typedef struct _EXP_INFO
{
	EXP		iMinExp;	// 레벨 시작 경험치.
	EXP		iMaxExp; // 렙벨 누적 경험치.

} EXP_INFO;

class CExpManager
{
public:
	CExpManager();
	~CExpManager();

	EXP_INFO	m_ExpPool[SZ_LV_POOL];	
	bool		Init();
	bool		SetData(UINT16  iLv,EXP_INFO &tExpInfo);

	EXP			GetMinExp(UINT16 iLv)	{ return m_ExpPool[iLv].iMinExp;}
	EXP			GetMaxExp(UINT16 iLv)	{ return m_ExpPool[iLv].iMaxExp;}
	
private:

};

//////////////////////////////////////////////////////////////////////////
//
// 성장 테이블관리와 레벨업에 관여한다.
//
typedef struct _STAT_INFO
{
	UINT32 iMaxHP;  // 레벨상승에 따른 기본 HP값
	UINT32 iMaxSP;  
	int iStatProb[STAT_TOTAL];
	UINT32 iGuard;
	UINT32 iAtkMinDmg;
	UINT32 iAtkMaxDmg;
	UINT32 iEleMinDmg;
	UINT32 iEleMaxDmg;
	short iStatPoint;
	short iAccStatPoint;
	short iSkillPoint;
	short iAccSkillPoint;
	UINT32 iElement[ELEMENT_ARRAY_TOTAL];
} STAT_INFO;

typedef struct _SPEED_INFO
{
	int iSpeedX;
	int iSpeedY;
	int iRopeSpeedX;
	int iRopeSpeedY;
	int iDropSpeedNow;
	int iDropSpeedMax;
} SPEED_INFO;

enum PVP_STAT{
	PVP_STAT_NULL,
	PVP_ADD_MHP,		
	PVP_ADD_MSP,
	PVP_ADD_ATK,
	PVP_ADD_DEF,
	PVP_ADD_ELE,
	PVP_ADD_LUK,
	PVP_ADD_ATK_MIN_DAM,
	PVP_ADD_ATK_MAX_DAM,
	PVP_ADD_ELE_MIN_DAM,
	PVP_ADD_ELE_MAX_DAM,
	PVP_ADD_Speed_X,
	PVP_ADD_Speed_Y,
	PVP_ADD_Rope_Speed_X,
	PVP_ADD_Rope_Speed_Y,
	PVP_ADD_WATER,
	PVP_ADD_WIND,
	PVP_ADD_FIRE,
	PVP_ADD_EARTH,
	PVP_ADD_DAMAGE_ABSOLUTE,
	PVP_ADD_REDUCE_DAMAGE_ABSOLUTE,
	PVP_ADD_DEF_PENETRATION,
	PVP_ADD_ELE_PENETRATION,
	PVP_ADD_JUMP_ATK,
	PVP_ADD_NORMAL,
	PVP_ADD_HEAVY,
	PVP_BASE_CRITICAL_DAMAGE,
	PVP_BASE_ELE_CRITICAL_DAMAGE,
	PVP_ADD_RECV_HP_FACTOR,
	PVP_ADD_RECV_SP_FACTOR,
	PVP_ADD_PHY_HIT_RATE,
	PVP_ADD_ELE_HIT_RATE,
	PVP_ADD_PHY_DODGE_RATE,
	PVP_ADD_ELE_DODGE_RATE,
	PVP_ADD_BACK_DAM,
	PVP_ADD_ELE_BACK_DAM,
	PVP_ADD_ATK_ADD_FACTOR,
	PVP_ADD_ATK_RATIO_FACTOR,
	PVP_ADD_ELE_ADD_FACTOR,
	PVP_ADD_ELE_RATIO_FACTOR,
	PVP_ADD_AMOR,
	PVP_ADD_ELE_DAMAGE_ABSOLUTE,
	PVP_ADD_ELE_REDUCE_DAMAGE_ABSOLUTE,
	PVP_ADD_WATER_MIN_DAM,
	PVP_ADD_WATER_MAX_DAM,
	PVP_ADD_WIND_MIN_DAM,
	PVP_ADD_WIND_MAX_DAM,
	PVP_ADD_FIRE_MIN_DAM,
	PVP_ADD_FIRE_MAX_DAM,
	PVP_ADD_EARTH_MIN_DAM,
	PVP_ADD_EARTH_MAX_DAM,
	PVP_ADD_RES_WATER,
	PVP_ADD_RES_WIND,
	PVP_ADD_RES_FIRE,
	PVP_ADD_RES_EARTH,
	PVP_STAT_MAX,
};

typedef struct _PC_PVP_STAT
{
	int aryStat[PVP_STAT_MAX];
} PC_PVP_STAT;

typedef struct _PC_STAT
{
	STAT_INFO	Stat;									
	SPEED_INFO  Speed;
	int			iMinMagicDmgPercent;
	int			iMaxMagicDmgPercent;
	int			iMinAttackDmgPercent;
	int			iMaxAttackDmgPercent;
	int			iAbsoluteIncDmgRatio;	// 절대 증가
	int			iAbsoluteDecDmgRatio;	// 절대 감소
	int			iPenetrationDmgRatio;	// 관통율
	int			iPenetrationMagicDmgRatio;
	int			iCriDmgRatio;
	int			iJumpAtk;		// 점프공격력
	int			iNormalAtk;
	int			iHeavyAtk;
	int			iExpFactor;
	int			iItemDropFactor;
	int iBASE_ELE_CRITICAL_DAMAGE;
	int iBASE_HEAL_CRITICAL_AUGMENT;
	int iBASE_HEAL_CRITICAL_PROBABILITY;
	int iCLASS_MHP_FACTOR;
	int iCLASS_MSP_FACTOR;
	int iCLASS_RECV_HP_FACTOR;
	int iCLASS_RECV_SP_FACTOR;
	int iBASE_PHY_HIT_RATE;
	int iBASE_ELE_HIT_RATE;
	int iBASE_PHY_DODGE_RATE;
	int iBASE_ELE_DODGE_RATE;
	int iBASE_BACK_DAM;
	int iBASE_ELE_BACK_DAM;
	int iBASE_ATK_ADD_FACTOR;
	int iBASE_ATK_RATIO_FACTOR;
	int iBASE_ELE_ADD_FACTOR;
	int iBASE_ELE_RATIO_FACTOR;
	int iBASE_AMOR;
	int iBASE_HEAL_HP_ADD;
	int iBASE_HEAL_SP_ADD;
	int iBASE_HEAL_HP_FACTOR;
	int iBASE_HEAL_SP_FACTOR;
	int iBASE_ELE_DAMAGE_ABSOLUTE;
	int iBASE_ELE_REDUCE_DAMAGE_ABSOLUTE;
	int iBASE_WATER_MIN_DAM;
	int iBASE_WATER_MAX_DAM;
	int iBASE_WIND_MIN_DAM;
	int iBASE_WIND_MAX_DAM;
	int iBASE_FIRE_MIN_DAM;
	int iBASE_FIRE_MAX_DAM;
	int iBASE_EARTH_MIN_DAM;
	int iBASE_EARTH_MAX_DAM;
	int iBASE_RES_WATER;
	int iBASE_RES_WIND;
	int iBASE_RES_FIRE;
	int iBASE_RES_EARTH;
	int iEffectExpFactor;
	int aryEffectID[2];
} PC_STAT;


class CLevelUpManager
{
public:
	CLevelUpManager();
	~CLevelUpManager();


	CExpManager m_ExpMgr;

	
	PC_STAT		m_LvPool[SZ_LV_POOL][CLASS_MAX];
	PC_PVP_STAT	m_PVPStat[SZ_LV_POOL][CLASS_MAX];

	// 레벨 스텟 
	bool		Init();
	bool		SetData				(UINT16  iLv, UINT8 ClassType, PC_STAT);
	bool		SetData				(UINT16  iLv, UINT8 ClassType, PC_PVP_STAT);
	void		Debug();
	EXP			GetBaseExp			(UINT16 iLv)					{ return m_ExpMgr.GetMinExp(iLv);}
	EXP			GetNextExp			(UINT16 iLv)					{ return m_ExpMgr.GetMaxExp(iLv);}
	EXP			GetLimitExp			()								{ return m_ExpMgr.m_ExpPool[CHAR_LIMIT_LV].iMaxExp - 1; }
	bool		GetData				(UINT16 iLv, CLASS_TYPE ClassType, PC_STAT& tStat);
	bool		GetData				(UINT16 iLv, CLASS_TYPE ClassType, PC_PVP_STAT& tStat);
	short		GetSkillPoint		(UINT16  iLv, UINT8 ClassType);
	short		GetAccSkillPoint	(UINT16  iLv, UINT8 ClassType);
	short		GetStatPoint		(UINT16  iLv, UINT8 ClassType);
	short		GetAccStatPoint		(UINT16  iLv, UINT8 ClassType);

	bool LoadPVPStatus(TCHAR* pszDescriptor);

	CExpManager &GetExpMgr			()	{ return m_ExpMgr;}
	// Team Facter
	

	
private:
	

public:
	static CLevelUpManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CLevelUpManager;
		}
		return m_pInstance;
	}

private:
	static CLevelUpManager* m_pInstance;

	CLevelUpManager(const CLevelUpManager&);					// 복사본 생성 방지
	CLevelUpManager& operator=(const CLevelUpManager&);		// 대입에 의한 생성 방지

};


#define GetLevelUpMgr()	(CLevelUpManager::GetInstance())

