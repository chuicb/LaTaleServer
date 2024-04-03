inline
void CEffectHandler::InitEffectHandler()
{
	m_iInstanceID = 1;

	EFFECT* pEffect = NULL;
	CHAR_EFFECT_LIST::iterator pos = m_EffectList.begin();
	while(pos != m_EffectList.end())
	{
		pEffect = (*pos).second;
		SAFE_DELETE(pEffect);
		++pos;
	}
	m_EffectList.clear();
	GetBuffHandler().InitBuffHandler();
}

inline
UINT32 CEffectHandler::AddEffect(const EFFECT_DATA& tEffectData, bool bEnabled, bool bAuraChild )
{
	// 캐릭터당 100 개이상의이팩트를 가질수 없음
	if(m_EffectList.size() >= MAX_CHAR_EFFECT)
	{
		TCHAR szError[1000] = {0,};
		sprintf(szError, " Somebody can't have Effect(%d, %d) any more\n",tEffectData.iEffectID, tEffectData.iEffectLv );
		SC_ERROR(szError);
		return 0;
	}


	EFFECT *pEff = new EFFECT;
	if(!pEff)
	{
		DebugPrint("Effect Allocate Fail \n");
		return 0;
	}
	
	ZeroMemory(pEff,sizeof(EFFECT));

	pEff->iInstanceID = GetInstanceID();;
	pEff->iCasterGUID = tEffectData.iCasterID;
	pEff->iEffectLv = tEffectData.iEffectLv;
	pEff->iEffectID = tEffectData.iEffectID;
	pEff->iStartTime = time(NULL)*10;
	pEff->iLifeTime	= tEffectData.iRemainTime;

	if(bAuraChild)	pEff->iAura		= 1;	// 오라효과
 	if(bEnabled)	pEff->iEnabled	= 1;

	CHAR_EFFECT_LIST::iterator itrEffect;

	m_EffectList.insert(CHAR_EFFECT_LIST::value_type(pEff->iInstanceID, pEff));
//#ifdef _DEBUG
//	DebugPrint("Add Effect InstanceID %d \n", pEff->iInstanceID);
//#endif
	return pEff->iInstanceID;
}

inline
EFFECT *CEffectHandler::GetEffect(UINT32 iEffectInstanceID) // 해당 스킬을 가졌는지 체크	. 가졌으면 tPCEffect에 담아준다.
{
	//CGuardLock lock(&m_Lock);
	CHAR_EFFECT_LIST::iterator itrEffect;

	itrEffect = m_EffectList.find(iEffectInstanceID);

	if(itrEffect != m_EffectList.end())
	{
		// ** 미결 **//
		// 시간이 되었을때 연산자 재정의로 수정.
		return (*itrEffect).second;
	
	}

	return NULL;
}

inline 
bool CEffectHandler::CheckHaveEffect(EFFECT_ID iEffectID)// EffectID 를 가지고 있는지 체크
{
	CHAR_EFFECT_LIST::iterator itrEffect;

	itrEffect = m_EffectList.begin();

	while(itrEffect != m_EffectList.end())
	{
		EFFECT *pEffect = (*itrEffect).second;
		if(pEffect->iEffectID == iEffectID )
			return true;
		++itrEffect;
	}

	return false;

}

inline
bool CEffectHandler::CheckEffectDelay(int iEffectDelayTime)
{

	// 협의 해봐야할듯.
	//if() // 바꿔도 되는 조건이면.
	{
		SetEffectDelay(iEffectDelayTime); // 
		return true;
	}
	//return false;
}

inline
bool CEffectHandler::RemoveEffect(UINT32 iInstanceID)
{
	//CGuardLock lock(&m_Lock);
	CHAR_EFFECT_LIST::iterator itrEffect;

	itrEffect = m_EffectList.find(iInstanceID);

	if(itrEffect != m_EffectList.end())
	{
#ifdef _DEBUG
		DebugPrint("Remove Effect InstanceID %d \n", iInstanceID);
#endif
		EFFECT *pEffect = (*itrEffect).second;
		m_EffectList.erase(itrEffect);
		
		if(pEffect)
		{
			CEffectInfo *pEffectInfo = GetEffectManager()->GetEffectInfo(pEffect->iEffectID);
			if(pEffectInfo && pEffectInfo->m_ApplyBuff.iBuffID )
			{
				// Buff 제거
				GetBuffHandler().RemoveBuff(pEffectInfo->m_ApplyBuff.iBuffID);
			}
		}

		SAFE_DELETE(pEffect);  
		return true;
	}

	return false;
}

inline
int CEffectHandler::RemoveByActionCommand(UINT64 iAction, EFFECT RmEffect[])
{
	CEffectInfo *pEffectInfo ;
	int iTotalResult = 0;
	CHAR_EFFECT_LIST::iterator pos = m_EffectList.begin();
	while(pos != m_EffectList.end())
	{
		EFFECT *pEffect= (*pos).second;
		if(pEffect)
		{
			pEffectInfo = GetEffectManager()->GetEffectInfo(pEffect->iEffectID);
			if(pEffectInfo)
			{
				// 지워야 할 이팩트를 찾는 조건
				if( !pEffectInfo->CheckRequireAction(iAction))
				{
					RmEffect[iTotalResult] = *pEffect;

					iTotalResult++;

					// Buff 제거
					if(pEffectInfo->m_ApplyBuff.iBuffID) 
						GetBuffHandler().RemoveBuff(pEffectInfo->m_ApplyBuff.iBuffID);

					// 해당 이팩트 리스트에서 제거
					m_EffectList.erase(pos++);
					SAFE_DELETE(pEffect);
					
					continue;
				}
			}
		}

		++pos;
	}

	return iTotalResult;
}

inline
int CEffectHandler::RemoveEffectByEffectID(int iEffectID, EFFECT RmEffect[])
{
	
	int iTotalResult = 0;
	CHAR_EFFECT_LIST::iterator pos = m_EffectList.begin();
	while(pos != m_EffectList.end())
	{
		EFFECT *pEffect= (*pos).second;
	
		if(pEffect && pEffect->iEffectID )
		{
			if(pEffect->iEffectID == iEffectID)
			{
				RmEffect[iTotalResult] = *pEffect;
				iTotalResult++;

				CEffectInfo *pEffectInfo = GetEffectManager()->GetEffectInfo(pEffect->iEffectID);

				// Buff 제거
				if( pEffectInfo && pEffectInfo->m_ApplyBuff.iBuffID )
					GetBuffHandler().RemoveBuff(pEffectInfo->m_ApplyBuff.iBuffID);

				// 해당 이팩트 리스트에서 제거
				m_EffectList.erase(pos++);
				SAFE_DELETE(pEffect);
				continue;
			}
		}

		++pos;
	}

	return iTotalResult;
}

inline
int CEffectHandler::RemoveAuraChildEffect(EFFECT RmEffect[])
{
	int iTotalResult = 0;
	CHAR_EFFECT_LIST::iterator pos = m_EffectList.begin();
	while( (pos != m_EffectList.end()) && (iTotalResult < MAX_CHAR_AURA_CHILD_EFFECT))
	{
		EFFECT *pEffect= (*pos).second;

		if(pEffect && pEffect->iAura )
		{
			RmEffect[iTotalResult] = *pEffect;
			iTotalResult++;

			CEffectInfo *pEffectInfo = GetEffectManager()->GetEffectInfo(pEffect->iEffectID);

			if( pEffectInfo && pEffectInfo->m_ApplyBuff.iBuffID )
				GetBuffHandler().RemoveBuff(pEffectInfo->m_ApplyBuff.iBuffID);

			// 해당 이팩트 리스트에서 제거
			m_EffectList.erase(pos++);
			SAFE_DELETE(pEffect);
			continue;
		}

		++pos;
	}

	return iTotalResult;
}

inline
int CEffectHandler::RemoveAuraChildEffectByCaster(EFFECT RmEffect[], GU_ID iCasterID, int iEffectID)
{
	int iTotalResult = 0;
	CEffectInfo* pEffectInfo = NULL;
	CHAR_EFFECT_LIST::iterator pos = m_EffectList.begin();
	while( (pos != m_EffectList.end()) && (iTotalResult < MAX_CHAR_AURA_EFFECT))
	{
		EFFECT *pEffect= (*pos).second;

		if(pEffect && pEffect->iAura && pEffect->iCasterGUID == iCasterID && iEffectID == pEffect->iEffectID)
		{
			pEffectInfo = GetEffectManager()->GetEffectInfo(pEffect->iEffectID);
			if(pEffectInfo)
			{
				RmEffect[iTotalResult] = *pEffect;
				iTotalResult++;

				if( pEffectInfo->m_ApplyBuff.iBuffID )
					GetBuffHandler().RemoveBuff(pEffectInfo->m_ApplyBuff.iBuffID);

				// 해당 이팩트 리스트에서 제거
				m_EffectList.erase(pos++);
				SAFE_DELETE(pEffect);
				continue;
			}
		}
		++pos;
	}

	return iTotalResult;
}

inline
int CEffectHandler::RemoveAllAuraChildEffectByCaster(EFFECT RmEffect[], GU_ID iCasterID)
{
	int iTotalResult = 0;
	CEffectInfo* pEffectInfo = NULL;
	CHAR_EFFECT_LIST::iterator pos = m_EffectList.begin();
	while((pos != m_EffectList.end()) && (iTotalResult < MAX_CHAR_AURA_EFFECT))
	{
		EFFECT *pEffect= (*pos).second;

		if(pEffect && pEffect->iAura && pEffect->iCasterGUID == iCasterID)
		{
			pEffectInfo = GetEffectManager()->GetEffectInfo(pEffect->iEffectID);
			if(pEffectInfo)
			{
				RmEffect[iTotalResult] = *pEffect;
				iTotalResult++;

				if( pEffectInfo->m_ApplyBuff.iBuffID )
					GetBuffHandler().RemoveBuff(pEffectInfo->m_ApplyBuff.iBuffID);

				// 해당 이팩트 리스트에서 제거
				m_EffectList.erase(pos++);
				SAFE_DELETE(pEffect);
				continue;
			}
		}
		++pos;
	}

	return iTotalResult;
}



inline
int CEffectHandler::RemoveByItemChange(UINT8 iChangedSlot, ITEM_KIND CurrKind, EFFECT RmEffect[])
{
	CEffectInfo *pEffectInfo ;
	int iTotalResult = 0;
	CHAR_EFFECT_LIST::iterator pos = m_EffectList.begin();
	while(pos != m_EffectList.end())
	{
		EFFECT *pEffect= (*pos).second;
		if(pEffect)
		{
			pEffectInfo = GetEffectManager()->GetEffectInfo(pEffect->iEffectID);
			if(pEffectInfo)
			{
				if( (pEffectInfo->m_RequireItemKind.EquipType && (pEffectInfo->m_RequireItemKind.EquipType == iChangedSlot)) ||
					(pEffectInfo->m_RequireItemKind.EquipKind && (pEffectInfo->m_RequireItemKind.EquipKind == CurrKind)))
				{
					RmEffect[iTotalResult] = *pEffect;
					iTotalResult++;

					// Buff 제거
					if( pEffectInfo->m_ApplyBuff.iBuffID )
						GetBuffHandler().RemoveBuff(pEffectInfo->m_ApplyBuff.iBuffID);

					// 해당 이팩트 리스트에서 제거
					m_EffectList.erase(pos++);
					SAFE_DELETE(pEffect);
					continue;
				}
			}
		}

		++pos;
	}

	return iTotalResult;
}

// Effect 값의 무효화

inline
int CEffectHandler::DisableEffectByActionCommand(UINT64 iAction, EFFECT RmEffect[])
{
	CEffectInfo *pEffectInfo ;
	int iTotalResult = 0;
	CHAR_EFFECT_LIST::iterator pos = m_EffectList.begin();
	while(pos != m_EffectList.end())
	{
		EFFECT *pEffect= (*pos).second;
		if(pEffect && pEffect->iEnabled>0) // Enable
		{
			pEffectInfo = GetEffectManager()->GetEffectInfo(pEffect->iEffectID);
			if(pEffectInfo)
			{
				// 무효화 시킬 조건
				if( !pEffectInfo->CheckEnableAction(iAction))
				{

					pEffect->iEnabled --;
					RmEffect[iTotalResult] = *pEffect;
					iTotalResult ++;
				}
			}
		}

		++pos;
	}

	return iTotalResult;
}

// 아이템 변경에 의한 값의 무효화
inline
int CEffectHandler::DisableEffectByItemChange(UINT8 iChangedSlot, ITEM_KIND CurrKind, EFFECT RmEffect[])
{
	
	CEffectInfo *pEffectInfo ;
	int iTotalResult = 0;
	CHAR_EFFECT_LIST::iterator pos = m_EffectList.begin();
	while(pos != m_EffectList.end())
	{
		EFFECT *pEffect= (*pos).second;
		if(pEffect)
		{
			pEffectInfo = GetEffectManager()->GetEffectInfo(pEffect->iEffectID);
			if(pEffectInfo && pEffect->iEnabled > 0)
			{
				// 무효화 시킬 조건
				if( (pEffectInfo->m_EnableItemKind.EquipType && (pEffectInfo->m_EnableItemKind.EquipType == iChangedSlot)) &&
					(pEffectInfo->m_EnableItemKind.EquipKind && (pEffectInfo->m_EnableItemKind.EquipKind == CurrKind)))
				{
					pEffect->iEnabled --;
					RmEffect[iTotalResult]		 = *pEffect;
					iTotalResult++;
				}
			}
		}

		++pos;
	}

	return iTotalResult;
}

// Buff Check 
inline
bool CEffectHandler::CheckBuff(int iBuffID, int iBuffLevel)
{

	if( iBuffID && (!GetBuffHandler().CheckBuff(iBuffID, iBuffLevel)))
	{
		return false;
	}

	return true;
}

inline
int CEffectHandler::GetEffectIDByBuffID(int iBuffID)
{

	if( iBuffID)
	{
		return GetBuffHandler().GetEffectIDByBuffID(iBuffID);
	}
	return 0;
}

inline
bool CEffectHandler::ApplyBuff(CHAR_BUFF *pBuff)
{

	if( pBuff->iBuffID && (!GetBuffHandler().ApplyBuff(pBuff)))
	{
		return false;
	}

	return true;
}


// 값유효화

//////////////////////////////////////////////////////////////////////////
//
//
//	Buff Handler
//
inline
void CBuffHandler::InitBuffHandler()
{

	CHAR_BUFF* pBuff = NULL;
	BUFF_LIST::iterator pos = m_BuffList.begin();
	while(pos != m_BuffList.end())
	{
		pBuff = (*pos).second;
		SAFE_DELETE(pBuff);
		++pos;
	}
	m_BuffList.clear();
}


inline
CBuffHandler::CBuffHandler()
{
	m_BuffList.clear();
}

inline
CBuffHandler::~CBuffHandler()
{
	InitBuffHandler();
}

inline
bool CBuffHandler::RemoveBuff(int iBuffID)
{
	if(!iBuffID) return false; 
	bool bResult = false;

	BUFF_LIST::iterator pos = m_BuffList.find(iBuffID);

	if(m_BuffList.end() != pos)
	{
		SAFE_DELETE(pos->second);
		m_BuffList.erase(pos);
		return true;
	}

	return bResult;
}

inline
int CBuffHandler::GetEffectIDByBuffID(int iBuffID)
{

	if(!iBuffID) return false; 

	BUFF_LIST::iterator pos = m_BuffList.find(iBuffID);

	if(m_BuffList.end() != pos)
	{
		return ((CHAR_BUFF)*(pos->second)).iEffectID;
	}

	return 0;
}

inline
bool CBuffHandler::CheckBuff(int iBuffID, int iBuffLevel )
{
	if(!iBuffID) return true; 
	bool bResult = true;
	
	BUFF_LIST::iterator pos = m_BuffList.find(iBuffID);

	if(m_BuffList.end() != pos)
	{
		if(((CHAR_BUFF)*(pos->second)).iBuffLv > iBuffLevel)
		{
			bResult = false;
		}
	}

	return bResult;
}


inline
bool CBuffHandler::ApplyBuff(CHAR_BUFF *pBuff)
{
	if(pBuff->iBuffID == 0) return false;

	BUFF_LIST::iterator pos = m_BuffList.find(pBuff->iBuffID);

	if(m_BuffList.end() != pos)
	{
#ifdef _DEBUG
		DebugPrint("CBuffHandler::ApplyBuff false( buff : %d, %d, %d)\n",pBuff->iBuffID,pBuff->iBuffLv,((CHAR_BUFF)*(pos->second)).iBuffLv);
#endif
		CHAR_BUFF *pOldBuff = pos->second;
		*pOldBuff = *pBuff;
		return false;
	}
	else // 없는 경우이므로
	{
		CHAR_BUFF *pCharBuff= new CHAR_BUFF;

		if(pCharBuff)
		{
			*pCharBuff = *pBuff;
			m_BuffList.insert(BUFF_LIST::value_type(pCharBuff->iBuffID, pCharBuff));
//#ifdef _DEBUG
//			DebugPrint("CBuffHandler::ApplyBuff true( buff : %d, %d)\n",pBuff->iBuffID,pBuff->iBuffLv);
//#endif

		}
		else
		{
			/* Logging */
		}
		
	}

	return true;	
}


// Buff Handler
inline
CBuffHandler&		CEffectHandler::GetBuffHandler()
{
	return m_BuffHandler;
}



