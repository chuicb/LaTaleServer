#pragma once


#include "PacketID.h"
////////////////////////////////////////////////////////////
// Stat Type Define
///////////////////////////////////////////////////////////

#define STAT_ARRAY_TOTAL STAT_TOTAL


#define GetRandom(X) ((int)( (float)(X)*rand()/(RAND_MAX + 1.0) ) )
////////////////////////////////////////////////////////////
// Element Type Define
////////////////////////////////////////////////////////////

#define ELEMENT_ARRAY_TOTAL ELEMENT_TOTAL


/////////////////////////////////////////////////////////////
// 
//  CBaseAbility
//  Description.
//
//		ƒ≥∏Ø≈Õ ∞Ì¿Ø¿« ¥…∑¬ƒ°. 
//
/////////////////////////////////////////////////////////////

//class CBaseAbility
//{
//public:
//	CBaseAbility(void);
//	~CBaseAbility(void);
//private:
//	UINT16 m_Stat[STAT_ARRAY_TOTAL];
//	UINT32 m_uiMaxHP;	// Maximum
//	UINT32 m_uiMaxSP;
//
//public:
//	UINT16 GetStat(STAT tStatType);
//	UINT32 GetMaxHP();
//	UINT32 GetMaxSP();
//
//	void SetStat(STAT tStatType, UINT16 uiValue);
//	void SetMaxHP(UINT32 uiValue);
//	void SetMaxSP(UINT32 uiValue);
//
//};



///////////////////////////////////////////////////////////////////////
// 
//	CEffectAbility 
//
//	Description.
//
//		æ∆¿Ã≈€/Ω∫≈≥/Ω∫≈©∑—ø° ¿««œø© øµ«‚¿ª πﬁ¥¬ AbilityµÈ¿« +/- √ﬂ∞°∞™.
//
//


class CStatusValue // ¥‹¿ßΩ∫≈◊¿Ã≈ÕΩ∫∞™
{
public:
	CStatusValue(){ Set(0);}
	~CStatusValue(){;}

	virtual int		Get()			{ return m_iValue;	  }
	virtual void	Set(int iValue)	{ ::InterlockedExchange(reinterpret_cast<LPLONG>(&m_iValue), iValue); }
	virtual void	Add(int iValue) { ::InterlockedExchangeAdd(reinterpret_cast<LPLONG>(&m_iValue), iValue);  }

private:
	int m_iValue;
};

enum STAT_VALUE_TYPE
{
	STAT_VALUE_BASIC,
	STAT_VALUE_EFFECT,
	STAT_VALUE_PERCENT,
	STAT_VALUE_MAX,
};


class CStatus
{
public:

	CStatus()
	{
		m_Status[STAT_VALUE_PERCENT].Set(100);
	}

	~CStatus(){;}

	void	SetStatus ( STAT_VALUE_TYPE StatType, int iValue )	
	{ 	
		m_Status[StatType].Set(iValue);	
		RefreshCurrentStatus();
	}

	void	AddStatus ( STAT_VALUE_TYPE StatType, int iValue)	
	{
		m_Status[StatType].Add(iValue);	
		RefreshCurrentStatus();
	}

	int		GetStatus		( STAT_VALUE_TYPE StatType )	{	return m_Status[StatType].Get();		}
	int		GetCurrStatus	( )								{   return m_CurrStatus.Get();				}

	void Init()
	{
		m_Status[STAT_VALUE_BASIC].Set(0);
		m_Status[STAT_VALUE_EFFECT].Set(0);
		m_Status[STAT_VALUE_PERCENT].Set(100);
		m_CurrStatus.Set(0);
		return ;
	}

	virtual void	RefreshCurrentStatus()
	{
		m_CurrStatus.Set((int)(GetStatus(STAT_VALUE_BASIC) * (GetStatus(STAT_VALUE_PERCENT)*0.01) + GetStatus(STAT_VALUE_EFFECT)));
	}

	virtual void SetCurrent(int iValue) { m_CurrStatus.Set(iValue);}
	
protected:
	CStatusValue m_Status[STAT_VALUE_MAX];
	CStatusValue m_CurrStatus;

};

class CStatus2 : public CStatus
{
public:
	CStatus2(){;}//CStatus()::CStatus();}
	~CStatus2(){;}

private:
	virtual void	RefreshCurrentStatus()
	{
		m_CurrStatus.Set((int)((GetStatus(STAT_VALUE_BASIC) + GetStatus(STAT_VALUE_EFFECT)) * (GetStatus(STAT_VALUE_PERCENT)*0.01)));
	}
};

enum ABILITY
{
	ABILITY_LUK,	// luck
	ABILITY_ATK,	// attack
	ABILITY_DEF,	// defense
	ABILITY_ELE,	// element

	ABILITY_MHP,    // max hp
	ABILITY_MSP,	// max sp
	ABILITY_RHP,	// recovery hp
	ABILITY_RSP,	// recovery sp

	ABILITY_WATER, 
	ABILITY_EARTH,
	ABILITY_FIRE,
	ABILITY_WIND,

	ABILITY_WATER_RES, 
	ABILITY_EARTH_RES,
	ABILITY_FIRE_RES,
	ABILITY_WIND_RES,

	ABILITY_GUARD,

	ABILITY_ABSOLUT_DMG_INC,	// ¿˝¥Î ¡ı∞°
	ABILITY_ABSOLUT_DMG_DEC,	// ¿˝¥Î ∞®º“

	ABILITY_PENETRATION,// ∞¸≈Î∑¬
	ABILITY_PENETRATION_MP,// ∞¸≈Î∑¬

	// π∞∏Æ ∞¯∞› µ•πÃ¡ˆ ∆—≈Õ
	ABILITY_MIN_DMG_AP, // 
	ABILITY_MAX_DMG_AP, // 

	// ∏∂π˝ ∞¯∞› µ•πÃ¡ˆ ∆—≈Õ
	ABILITY_MIN_DMG_MP,
	ABILITY_MAX_DMG_MP,

	// CRITICALø° ¿««— µ•¿Ã¡ˆ √ﬂ∞° πË¿≤
	ABILITY_CRI_RANGE, // ≈©∏Æ∆ºƒÆ µ•πÃ¡ˆ √ﬂ∞° »Æ∑¸
	ABILITY_CRI_DMG,
    
	// pc ∏∏ « ø‰«— ¥…∑¬ƒ° ¿Ã¡ˆ∏∏ ¿œ¥‹ ¡§¿«¥¬ «œ∞Ì CAbility∏¶ ¬˜∫∞»≠ «œ¥¬ πÊπ˝¿ª ª˝∞¢«ÿ∫∏¿⁄.
	ABILITY_LOOTING_EXP,	
	ABILITY_LOOTING_MONEY,	
	ABILITY_LOOTING_ITEM,	
	ABILITY_LOOTING_RARE,

	// Ω∫≈› ∫–πËΩ√ø° « ø‰
	ABILITY_LUK_PROB, 
	ABILITY_ATK_PROB, 
	ABILITY_DEF_PROB, 
	ABILITY_ELE_PROB,

	// 2006. 6. 23
	ABILITY_ELE_CRI_DMG,
	ABILITY_ELE_CRI_RANGE,
	ABILITY_HEAL_CRI_AUGMENT,
	ABILITY_HEAL_CRI_PROB,
	ABILITY_PHY_HIT_RATE,
	ABILITY_ELE_HIT_RATE,
	ABILITY_PHY_DODGE_RATE,
	ABILITY_ELE_DODGE_RATE,
	ABILITY_PHY_BACK_DAM,
	ABILITY_ELE_BACK_DAM,
	ABILITY_ATK_ADD_FACTOR,
	ABILITY_ATK_RATIO_FACTOR,
	ABILITY_ELE_ADD_FACTOR,
	ABILITY_ELE_RATIO_FACTOR,
	ABILITY_WATER_DAM,
	ABILITY_WIND_DAM,
	ABILITY_FIRE_DAM,
	ABILITY_EARTH_DAM,
	ABILITY_HEAL_HP_ADD,
	ABILITY_HEAL_SP_ADD,
	ABILITY_HEAL_HP_FACTOR,
	ABILITY_HEAL_SP_FACTOR,
	ABILITY_ABSOLUT_MP_DMG_INC,
	ABILITY_ABSOLUT_MP_DMG_DEC,
	ABILITY_MOD_MHP,
	ABILITY_MOD_MSP,
	ABILITY_MHP_FACTOR,
	ABILITY_MSP_FACTOR,
	ABILITY_RHP_FACTOR,
	ABILITY_RSP_FACTOR,
	ABILITY_WATER_MIN_DAM,
	ABILITY_WATER_MAX_DAM,
	ABILITY_WIND_MIN_DAM,
	ABILITY_WIND_MAX_DAM,
	ABILITY_FIRE_MIN_DAM,
	ABILITY_FIRE_MAX_DAM,
	ABILITY_EARTH_MIN_DAM,
	ABILITY_EARTH_MAX_DAM,
	ABILITY_PHY_IMMUNE,
	ABILITY_ELE_IMMUNE,
	ABILITY_WATER_IMMUNE,
	ABILITY_WIND_IMMUNE,
	ABILITY_FIRE_IMMUNE,
	ABILITY_EARTH_IMMUNE,

	ABILITY_HEAL_HP_RATIO,
	ABILITY_HEAL_SP_RATIO,
	ABILITY_POISON_IMMUNE,
	ABILITY_BLOOD_IMMUNE,
	ABILITY_CURSE_IMMUNE,
	ABILITY_POISON_DAM_ADD,
	ABILITY_BLOOD_DAM_ADD,
	ABILITY_CURSE_DAM_ADD,
	ABILITY_POISON_DAM_RATIO,
	ABILITY_BLOOD_DAM_RATIO,
	ABILITY_CURSE_DAM_RATIO,
	ABILITY_POISON_DAM_FACTOR,
	ABILITY_BLOOD_DAM_FACTOR,
	ABILITY_CURSE_DAM_FACTOR,
	ABILITY_REQ_LV,
	ABILITY_ENCHANT_PROB,
	ABILITY_EXP_FACTOR,
	ABILITY_PPOINT_FACTOR,
	ABILITY_PGLORY_FACTOR,
	ABILITY_LV_FACTOR,

	//-------------------------------
	// CStatus2
	// π´±‚∞¯∞›∑¬
	// Speed Factor
	ABILITY_SPEED_X,
	ABILITY_SPEED_Y,
	ABILITY_ROPE_SPEED_X,
	ABILITY_ROPE_SPEED_Y,
	ABILITY_DROP_SPEED_NOW,
	ABILITY_DROP_SPEED_MAX,
	ABILITY_HEAVY_AP,
	ABILITY_NORMAL_AP,
	ABILITY_JUMP_AP,

	ABILITY_AMOR,

	// add by zjp 2008-10-13£¨”√”⁄±‰…Ì◊¥Ã¨
	ABILITY_CHANGE_ASPECT,
	// add by zjp 2009-01-04£¨”√”⁄∆Ô≥ËŒÔ
	ABILITY_RIDE_PET,

	ABILITY_TYPE_MAX,
};

class CAbility
{

public:
	CAbility();
	~CAbility();

	int		GetBasicValue		( ABILITY tAbilityType ) { return GetStat(tAbilityType, STAT_VALUE_BASIC);	}
	int		GetCurrentValue		( ABILITY tAbilityType ) { return GetCurrStat(tAbilityType);}
	int		GetEffectValue		( ABILITY tAbilityType ) { return GetStat(tAbilityType, STAT_VALUE_EFFECT);}
	int		GetPercentValue		( ABILITY tAbilityType ) { return GetStat(tAbilityType, STAT_VALUE_PERCENT);}
	
	void	SetBasicValue		( ABILITY tAbilityType, int iValue ) { m_pStatus[tAbilityType]->SetStatus(STAT_VALUE_BASIC, iValue); }
	void	AddEffectValue		( ABILITY tAbilityType, int iValue ) 
	{ 
		m_pStatus[tAbilityType]->AddStatus(STAT_VALUE_EFFECT, iValue);	
	}
	void	AddPercentValue		( ABILITY tAbilityType, int iValue ) 
	{ 
		m_pStatus[tAbilityType]->AddStatus(STAT_VALUE_PERCENT, iValue); 
	}

	int GetMaxHP		( ) { return GetCurrentValue(ABILITY_MHP);}
	int GetMaxSP		( ) { return GetCurrentValue(ABILITY_MSP);}

	INT32 GetHP()	{return m_HP.Get();}
	INT32 GetSP()	{return m_SP.Get();}
	INT32 GetFetigue()	{return m_Fetigue.Get();}

	void SetHP(int iValue)	{ m_HP.Set(iValue); }
	void SetSP(int iValue)	{ m_SP.Set(iValue); }
	void SetFetigue(int iValue)	{ m_Fetigue.Set(iValue); }

	bool AddHP(int iValue); // ¡ı∞®
	bool AddSP(int iValue); // ¡ı∞®

	void SetLUKBasic( int iValue);
	void AddLUKEffect( int iValue);
	void AddLUKPercent( int iValue);
	void RefreshLUK();

	void SetDEFBasic( int iValue);
	void AddDEFEffect( int iValue);
	void AddDEFPercent( int iValue);
	void RefreshDEF();

	void SetELEBasic( int iValue);
	void AddELEEffect( int iValue);
	void AddELEPercent( int iValue);
	void RefreshELE();

	void SetAMORBasic( int iValue);
	void AddAMOREffect( int iValue);
	void AddAMORPercent( int iValue);
	void RefreshAMOR();

	void SetMHPBasic( int iValue);
	void SetMSPBasic( int iValue);

	// º”º∫∞™∫Ø∞Ê¿∫ ¥Ÿ∏• ∞¯Ωƒø° øµ«‚¿ª πÃƒ°π«∑Œ ∫∞µµ¿« ¿Œ≈Õ∆‰¿ÃΩ∫∑Œ
	void SetElementBasic	(ABILITY tAbilityType, int iValue);
	void AddElementEffect	(ABILITY tAbilityType, int iValue);
	void AddElementPercent	(ABILITY tAbilityType, int iValue);

	int	 GetGuard();

	int GetBasicValue_ABILITY_LOOTING_MONEY();
	int GetBasicValue_ABILITY_LOOTING_RARE();
	int GetBasicValue_ABILITY_MHP();
	int GetBasicValue_ABILITY_MSP();

	void InitAbility();
	CStatus *m_pStatus[ABILITY_TYPE_MAX]; //Ω∫≈›
private:

	int	GetStat( ABILITY tAbilityType, STAT_VALUE_TYPE tType )	{ return m_pStatus[tAbilityType]->GetStatus( tType ) ;}
	int	GetCurrStat( ABILITY tAbilityType )						{ return m_pStatus[tAbilityType]->GetCurrStatus()	;}

	// current HP/SP
	CStatusValue    m_HP;
	CStatusValue    m_SP;

	CStatusValue	m_Fetigue;

};

// ªÛ≈¬ƒ´øÓ≈Õ
//enum COUNTER   
//{
//	STATUS_BATTLE,       
//	UNABLE_TARGET, // ∫∏¿Ã¡ˆµµ æ ¿Ω
//	UNABLE_ATTACK,
//	ATTACK_HIT,
//	UNABLE_TARGET_ONLY,	// ∫∏¿Ã∞Ì ≈∏∞Ÿ∏∏ æ»µ .
//	COUNTER_MAX,
//};


// ªÛ≈¬ƒ´øÓ≈Õ
enum COUNTER   
{
	BATTLE,  // ¿¸≈ıªÛ≈¬
	UNMOVABLE,      // ¿Ãµø∫“∞°ªÛ≈¬
	UNTARGETABLE,	// ≈∏∞Ÿ∫“∞°ªÛ≈¬
	INVISIBLE,		// ∫∏¿Ã∫“∞°ªÛ≈¬
	ATTACK_HIT,
	COUNTER_MAX,
};

#define MASK(x)			( 1 << x )
// ªÛ≈¬ƒ´øÓ≈Õ
//const int 	STATUS_BATTLE		= 	MASK(BATTLE);			// ¿¸≈ıªÛ≈¬
//const int 	STATUS_UNMOVABLE    =   MASK(UNMOVABLE);      // ¿Ãµø∫“∞°ªÛ≈¬
//const int 	STATUS_UNTARGETABLE	=	MASK(UNTARGETABLE);	// ≈∏∞Ÿ∫“∞°ªÛ≈¬
//const int 	STATUS_INVISIBLE	= 	MASK(INVISIBLE);		// ∫∏¿Ã∫“∞°ªÛ≈¬
//const int 	STATUS_ATTACK_HIT	= 	MASK(ATTACK_HIT);

#define CASHSHOP_STATUS (MASK(INVISIBLE)|MASK(UNTARGETABLE))

class CCounter
{

public:
	CCounter()	{	Reset(); }
	~CCounter()	{	Reset(); }

	void Reset();
	void Set(int iCounterMaskingType);
	void Unset(int iCounterMaskingType);
	bool IsSet(int iCounterMaskingType);
	void Init(int iCounterMaskingType);
	int  Get(COUNTER eCounter);

private:
	CStatusValue m_Counter[COUNTER_MAX];
};


//////////////////////////////////////////////////////////////////////////
//
//	Restriction : Charater ¿« «‡µø ¡¶æ‡ ªÁ«◊ ∞¸∏Æ
//
//


#include "./BaseAbility.inl"