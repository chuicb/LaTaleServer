/////////////////////////////////////////////////////////////////////////////////
//
// BaseAbility
//
//
inline
void CAbility::InitAbility()
{
	int i = (int)ABILITY_LUK;
	for(i = (int)ABILITY_LUK; i <= ABILITY_CURSE_DAM_FACTOR; ++i)
	{
		
		if(!m_pStatus[i]) 
		{
			m_pStatus[i] = new CStatus; //스텟
		}
		
		if(m_pStatus[i])
			m_pStatus[i]->Init();
	}

	for(i; i < ABILITY_TYPE_MAX; ++i)
	{
		
		if(!m_pStatus[i]) 
		{
			m_pStatus[i] = new CStatus2;
		}
		if(m_pStatus[i])
			m_pStatus[i]->Init();

	}

	// current HP/SP
	m_HP.Set(0);
	m_SP.Set(0);

	m_Fetigue.Set(100);
}

inline
CAbility::CAbility(void) 
{
	ZeroMemory(m_pStatus, sizeof(CStatus *)*ABILITY_TYPE_MAX);
	m_HP.Set(0);
	m_SP.Set(0);
}

inline
CAbility::~CAbility()
{
	int i = (int)ABILITY_LUK;
	for(i = (int)ABILITY_LUK; i <= ABILITY_CURSE_DAM_FACTOR; ++i)
	{
		if(m_pStatus[i])
			SAFE_DELETE(m_pStatus[i]);
	}

	for(i; i < ABILITY_TYPE_MAX; ++i)
	{
		if(m_pStatus[i])
			SAFE_DELETE(m_pStatus[i]);
	}
}

inline
void CAbility::RefreshLUK()
{
	SetBasicValue(ABILITY_LOOTING_MONEY, static_cast<int>(GetBasicValue_ABILITY_LOOTING_MONEY()));
	SetBasicValue(ABILITY_LOOTING_RARE, static_cast<int>(GetBasicValue_ABILITY_LOOTING_RARE()));
}

inline
void CAbility::SetLUKBasic( int iValue)
{
	SetBasicValue(ABILITY_LUK, iValue);
	RefreshLUK();
}

inline
void CAbility::AddLUKEffect( int iValue)
{
	AddEffectValue(ABILITY_LUK, iValue);
	RefreshLUK();
}

inline
void CAbility::AddLUKPercent( int iValue)
{
	AddPercentValue(ABILITY_LUK, iValue);
	RefreshLUK();
}

inline
void CAbility::RefreshDEF()
{
	SetMHPBasic	(GetBasicValue_ABILITY_MHP());
	RefreshAMOR();
}


inline
void CAbility::SetDEFBasic( int iValue)
{
	SetBasicValue(ABILITY_DEF, iValue);
	RefreshDEF();
}

inline
void CAbility::AddDEFEffect( int iValue)
{
	AddEffectValue(ABILITY_DEF, iValue);
	RefreshDEF();
}

inline
void CAbility::AddDEFPercent( int iValue)
{
	AddPercentValue(ABILITY_DEF, iValue);
	RefreshDEF();
}
inline
void CAbility::RefreshAMOR()
{
	m_pStatus[ABILITY_AMOR]->SetCurrent((GetBasicValue(ABILITY_AMOR) + GetCurrentValue(ABILITY_DEF)*0.5 + GetEffectValue(ABILITY_AMOR)) * GetPercentValue(ABILITY_AMOR)*0.01 );
}


inline
void CAbility::SetAMORBasic( int iValue)
{
	SetBasicValue(ABILITY_AMOR, iValue);
	RefreshAMOR();
}

inline
void CAbility::AddAMOREffect( int iValue)
{
	AddEffectValue(ABILITY_AMOR, iValue);
	RefreshAMOR();
}

inline
void CAbility::AddAMORPercent( int iValue)
{
	AddPercentValue(ABILITY_AMOR, iValue);
	RefreshAMOR();
}


inline
void CAbility::RefreshELE()
{
	SetMSPBasic	(GetBasicValue_ABILITY_MSP());
}

inline
void CAbility::SetELEBasic( int iValue)
{
	SetBasicValue(ABILITY_ELE, iValue);
	RefreshELE();
}

inline
void CAbility::AddELEEffect( int iValue)
{
	AddEffectValue(ABILITY_ELE, iValue);
	RefreshELE();
}

inline
void CAbility::AddELEPercent( int iValue)
{
	AddPercentValue(ABILITY_ELE, iValue);
	RefreshELE();
}

inline
void CAbility::SetMHPBasic( int iValue)
{
	SetBasicValue(ABILITY_MHP, iValue);
	SetBasicValue(ABILITY_RHP, GetBasicValue(ABILITY_MHP) * GetCurrentValue(ABILITY_RHP_FACTOR) / 100);
}

inline
void CAbility::SetMSPBasic( int iValue)
{
	SetBasicValue(ABILITY_MSP, iValue);
	SetBasicValue(ABILITY_RSP, GetBasicValue(ABILITY_MSP) * GetCurrentValue(ABILITY_RSP_FACTOR) / 100 );

}

inline
int CAbility::GetBasicValue_ABILITY_LOOTING_MONEY()
{
	return GetCurrentValue(ABILITY_LUK)*0.05f;
}

inline
int CAbility::GetBasicValue_ABILITY_LOOTING_RARE()
{
	return GetCurrentValue(ABILITY_LUK)*0.05f;
}

inline
int CAbility::GetBasicValue_ABILITY_MHP()
{
	return GetCurrentValue(ABILITY_DEF) * GetCurrentValue(ABILITY_MHP_FACTOR) / 100 + GetCurrentValue(ABILITY_MOD_MHP);
}
inline
int CAbility::GetBasicValue_ABILITY_MSP()
{
	return GetCurrentValue(ABILITY_ELE) * GetCurrentValue(ABILITY_MSP_FACTOR) / 100 + GetCurrentValue(ABILITY_MOD_MSP);
}


// 증감
inline
bool CAbility::AddHP(int iValue)
{
	int iHP = GetHP() + iValue;

	if(iHP<0) 
		iHP = 0;
	else if(iHP> GetMaxHP()) 
		iHP = GetMaxHP();

	SetHP(iHP);

	return true;
}


// 증감
inline
bool CAbility::AddSP(int iValue) // 증감
{
	int iSP = GetSP()+iValue;

	if(iSP<0) 
		iSP = 0;
	else if(iSP>GetMaxSP()) 
		iSP = GetMaxSP();

	SetSP(iSP);

	return true;
}
//inline
//void CAbility::RefreshMHP()
//{
//	if(GetHP() > GetMaxHP())
//		SetHP(GetMaxHP());
//}
//inline
//void CAbility::RefreshMSP()
//{
//	if(GetSP() > GetMaxSP())
//		SetSP(GetMaxSP());
//}
inline
void CAbility::SetElementBasic	(ABILITY tAbilityType, int iValue)
{
	SetBasicValue(tAbilityType, iValue);
	//RefreshElement(tAbilityType);
}
inline
void CAbility::AddElementEffect	(ABILITY tAbilityType, int iValue)
{
	AddEffectValue(tAbilityType, iValue);
	//RefreshElement(tAbilityType);

}
inline
void CAbility::AddElementPercent	(ABILITY tAbilityType, int iValue)
{
	AddPercentValue(tAbilityType, iValue);
	//RefreshElement(tAbilityType);
}


 // 해당 속성값에 의해서 변하는 값 재계산.
//inline
//void CAbility::RefreshElement(ABILITY tAbilityType)
//{
//	ABILITY tResType1, tResType2 ;
//	ABILITY tRes1Main, tRes1Sub, tRes2Main, tRes2Sub;
//
//	// 불Element값이 변경되는 경우를 디폴트로 둠.
//	tResType1 = ABILITY_FIRE_RES;  // 불저항값 변경
//	tResType2 = ABILITY_WATER_RES; // 물저항값 변경
//
//	tRes1Main	= tAbilityType;
//	tRes1Sub	= ABILITY_WIND;
//	tRes2Main	= ABILITY_WATER;
//	tRes2Sub	= tAbilityType;
//	
//	switch(tAbilityType)
//	{
//	case ABILITY_WATER : //  물속성값이 바뀜에 의해 영향받는 저항값. (물/땅)
//		tResType1 = ABILITY_WATER_RES;	tRes1Sub	= ABILITY_FIRE;
//		tResType2 = ABILITY_EARTH_RES;	tRes2Main	= ABILITY_EARTH;
//		break;
//	case ABILITY_WIND:  //바람속성값이 바뀜에 의해 영향받는 저항값. (바람/불)
//		tResType1 = ABILITY_WIND_RES;	tRes1Sub	= ABILITY_EARTH;
//		tResType2 = ABILITY_FIRE_RES;	tRes2Main	= ABILITY_FIRE;
//		break;
//	case ABILITY_EARTH :  //땅속성값이 바뀜에 의해 영향받는 저항값. (땅/바람)
//		tResType1 = ABILITY_EARTH_RES;	tRes1Sub	= ABILITY_WATER;
//		tResType2 = ABILITY_WIND_RES;	tRes2Main	= ABILITY_WIND;
//		break;
//	}
//
//	SetBasicValue(tResType1, static_cast<int>(GetCurrentValue(tRes1Main) - 0.5 * GetCurrentValue(tRes1Sub)));
//	SetBasicValue(tResType2, static_cast<int>(GetCurrentValue(tRes2Main) - 0.5 * GetCurrentValue(tRes2Sub)));
//
//}

inline
int CAbility::GetGuard()
{
	return GetCurrentValue(ABILITY_GUARD);
}



//////////////////////////////////////////////////////////////////////////
//
//	Counter
//
//
inline
void CCounter::Reset()
{
	for(int i = 0; i < COUNTER_MAX; ++i)
	{
		m_Counter[i].Set(0);
	}
}
inline 
void CCounter::Init(int iCounterMaskingType)
{
	for(int i = BATTLE; i < COUNTER_MAX; ++i)
	{
		if(iCounterMaskingType & 1 << i)
			m_Counter[i].Set(0);
	}
}
inline 
void CCounter::Set(int iCounterMaskingType)
{
	for(int i = BATTLE; i < COUNTER_MAX; ++i)
	{
		if(iCounterMaskingType & 1 << i)
			m_Counter[i].Add(1);
	}
}	

inline 
void CCounter::Unset(int iCounterMaskingType)
{
	for(int i = BATTLE; i < COUNTER_MAX; ++i)
	{
		if(iCounterMaskingType & 1 << i)
			m_Counter[i].Add(-1);
	}
}
inline
bool CCounter::IsSet(int iCounterMaskingType)
{
	for(int i = BATTLE; i < COUNTER_MAX; ++i)
	{
		if(iCounterMaskingType & 1 << i)
		{
			if(m_Counter[i].Get() > 0)
			return true;
		}
	}

	return false;
}

inline
int CCounter::Get(COUNTER iPos)
{
	return m_Counter[iPos].Get();
}
