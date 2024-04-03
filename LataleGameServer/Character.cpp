#include "StdAfx.h"
#include "BaseAbility.h"
#include ".\character.h"

#include "PCMain.h"
#include "BattleSystem.h"

#include "../LataleMapLoader/SPCommandConvert.h"
#include "../LataleGameLogic/UDFCommand.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern int g_iServerType;

CCharacter::CCharacter(void) : 
	CMovingObject()
	,m_uiCharID(0)
	,m_Sex(MALE)
	,m_uiLevel(1)
	,m_fCurFrameAccumulatedTickTime(0.f)
	,m_uiCurAnimationIndex(0)
	,m_uiAttackCommand(ACTION_NULL)
	,m_ClassType(CLASS_NULL)
{
}

CCharacter::~CCharacter(void)
{
}

bool CCharacter::Init(void)
{
	if(!CMovingObject::Init())
	{
		return false;
	}

	m_uiCharID	= 0;
	m_Sex		= MALE;
	m_uiLevel	= 1;
	m_fCurFrameAccumulatedTickTime = 0.f;
	m_fCurAnimationAccumulateTime = 0.0f;
	m_uiCurAnimationIndex = 0;
	m_iAccmulateDemage = 0;
	
	m_uiCurAction = 0;
	m_uiAttackCommand = ACTION_NULL;
	m_iCurBeAttackedIndex = 0;
	m_iCurAttackType = 0;
	m_uiTargetType = 0;

	SetClassID(CLASS_ID_NULL);

	memset(m_szName,0,sizeof(m_szName));

	GetEnemyHandler()->ClearEnemy();
	GetEffectHandler().InitEffectHandler();

	// 능력치 초기화
	InitAbility();

	// 캐스팅 매니저
	GetCastingHandler()->ClearCasting();
	
	m_LastHitTime = 0;

	return true;
}

void CCharacter::Exit()
{

}

UINT32 CCharacter::GetCharID()
{
	return m_uiCharID;
}

void CCharacter::SetCharID(UINT32 charID)
{
	::InterlockedExchange(reinterpret_cast<LPLONG>(&m_uiCharID),charID);
}

bool CCharacter::ExecuteCurAction()
{
	

	/*
	if(m_PlayerCoordPhysics.IsAction())  
	{
		//DebugPrint("[%ld]Now acting...\n",GetTickCount());
		return true;
	}

	// 클라이언트 소스와 공유하기 위함
	//{
	SPPlayerCoordPhysics*	m_pPlayerCoordPhysics = &m_PlayerCoordPhysics;
	STATE State = STATE_NULL;
	//}

	m_pPlayerCoordPhysics->TriggerCoordStopX();  

	if( m_pPlayerCoordPhysics->IsJumpEnable() && m_uiCurAction & ACTION_ATTACK_SPEEDY 
		&& (m_pPlayerCoordPhysics->GetClimb() != 3 && m_pPlayerCoordPhysics->GetClimbState() == CLIMB_KIND_NONE) 
		&& m_pPlayerCoordPhysics->GetHanging() < 1 )
	{
		//WILL 수정필요합니다...각 클래스마다 어택 딜래이가 틀리니..
		float fAttackDelay =	GetBattleSystem()->GetAccumulateTimeForPCAttacker(ANI_NORMAL_ATTACK00);
		if(m_pPlayerCoordPhysics->TriggerAttack(fAttackDelay) == true ) {				
			State = STATE_ATTACK_SPEEDY;
			m_uiCurAction &= ~(ACTION_MOVE_LEFT);
			m_uiCurAction &= ~(ACTION_MOVE_RIGHT);
			m_uiCurAction &= ~(ACTION_MOVE_JUMP);

			SetAttackCommand(ACTION_ATTACK_SPEEDY);

		} else {
			m_uiCurAction &= ~(ACTION_ATTACK_SPEEDY);
		}
	}

	if( m_pPlayerCoordPhysics->IsJumpEnable() && m_uiCurAction & ACTION_ATTACK_MIGHTY 
		&& (m_pPlayerCoordPhysics->GetClimb() != 3 && m_pPlayerCoordPhysics->GetClimbState() == CLIMB_KIND_NONE)
		&& m_pPlayerCoordPhysics->GetHanging() < 1 )
	{
		//WILL 수정필요합니다...각 클래스마다 어택 딜래이가 틀리니..
		float fAttackDelay =	GetBattleSystem()->GetAccumulateTimeForPCAttacker(ANI_NORMAL_ATTACK01);
		if(m_pPlayerCoordPhysics->TriggerAttack(fAttackDelay) == true ) {				
			State = STATE_ATTACK_MIGHTY;
			m_uiCurAction &= ~(ACTION_MOVE_LEFT);
			m_uiCurAction &= ~(ACTION_MOVE_RIGHT);
			m_uiCurAction &= ~(ACTION_MOVE_JUMP);

			SetAttackCommand(ACTION_ATTACK_MIGHTY);

		} else {
			m_uiCurAction &= ~(ACTION_ATTACK_MIGHTY);
		}
	}

	// 둘중에 하나라도 눌렸을때..			
	if( (m_uiCurAction & ACTION_MOVE_LEFT) || (m_uiCurAction & ACTION_MOVE_RIGHT) ) {				
		if(m_uiCurAction & ACTION_MOVE_LEFT) {
			if(m_pPlayerCoordPhysics->TriggerCoordMoveX(FACING_LEFT)) {				// move one step (4pixels)		
				State = STATE_WALK;
				m_pPlayerCoordPhysics->TriggerCoordMoveY(CLIMB_STATE_NONE);
			} else {
				//m_uiCurAction &= ~(ACTION_MOVE_LEFT);
			}
		}
		if(m_uiCurAction & ACTION_MOVE_RIGHT) {
			if(m_pPlayerCoordPhysics->TriggerCoordMoveX(FACING_RIGHT)) {					
				State = STATE_WALK;
				m_pPlayerCoordPhysics->TriggerCoordMoveY(CLIMB_STATE_NONE);
			} else {
				//m_uiCurAction &= ~(ACTION_MOVE_RIGHT);
			}
		}				
	}

	if( (m_uiCurAction & ACTION_MOVE_UP) || (m_uiCurAction & ACTION_MOVE_DOWN) ) {
		if(m_uiCurAction & ACTION_MOVE_UP) {
			if(CLIMB_STATE_NONE != m_pPlayerCoordPhysics->TriggerCoordMoveY(CLIMB_STATE_UP)){
				State = STATE_UP;
			}
		}

		if(m_uiCurAction & ACTION_MOVE_DOWN) {
			if(CLIMB_STATE_NONE != m_pPlayerCoordPhysics->TriggerCoordMoveY(CLIMB_STATE_DOWN)){
				State = STATE_DOWN;
			}					
		}
	}

	if( m_pPlayerCoordPhysics->IsJumpEnable() && m_uiCurAction & ACTION_MOVE_JUMP) {
		if(m_pPlayerCoordPhysics->TriggerCoordJump() == true) 
		{
		} else 
		{
			m_uiCurAction &= ~(ACTION_MOVE_JUMP);
		}				
	}

	if( m_pPlayerCoordPhysics->IsJump() ) {		
		State = STATE_JUMP;	
		m_pPlayerCoordPhysics->TriggerCoordMoveY(CLIMB_STATE_NONE);//[2005/2/28]
	}

	if( m_pPlayerCoordPhysics->IsDrop()) {
		State = STATE_FLY;
	}			

	if(State == STATE_NULL && m_pPlayerCoordPhysics->IsStand())
		State = STATE_STAND;

	if(State != STATE_NULL)
		SetState(State);

	//if(!m_bLocalPlayer) 
	//{
	m_uiCurAction &= (~ACTION_MOVE_JUMP);
	m_uiCurAction &= (~ACTION_ATTACK_SPEEDY);
	m_uiCurAction &= (~ACTION_ATTACK_MIGHTY);
	//}
	*/

	return true;
}

void CCharacter::ActionCommand(LPARAM lParam)
{
	UINT64 uiTempAction = m_uiCurAction;
	UINT64 uiAction = *((UINT64*)lParam);
	uiTempAction |= uiAction;

	bool bSendPacket = true;
	if( uiAction & ACTION_MOVE_DROP ||
		uiAction & ACTION_MOVE_LAND ||
		uiAction & ACTION_SIT_WAIT )
		bSendPacket = false;

	if( uiAction & ACTION_MOVE_HANGING_LEFT ||
		uiAction & ACTION_MOVE_HANGING_RIGHT )
		bSendPacket = false;

	if( uiTempAction == ACTION_STOP )
		bSendPacket = false;

	SetAction(uiTempAction, bSendPacket);
}

void CCharacter::ActionCompleteCommand(LPARAM lParam)
{
	UINT64 uiTempAction = m_uiCurAction;
	UINT64 uiAction = *((UINT64*)lParam);
	uiTempAction &= ~uiAction;

	bool bSendPacket = true;
	if( uiAction == 0xFFFFFFFFFFFFFFFF )
		bSendPacket = false;
	else
	{
		if( uiAction & ACTION_MOVE_JUMP ||
			uiAction & ACTION_MOVE_DROP )
			bSendPacket = false;

		if( uiAction & ACTION_MOVE_JUMP )
			uiTempAction |= ACTION_MOVE_DROP;

		if( uiAction & ACTION_BEATTACKED_DOWN )
		{
			if( IsDead() )
				uiTempAction = ACTION_DEAD;
			else
				uiTempAction = ACTION_BEATTACKED_DOWN_STAND;

			bSendPacket = false;
		}

		if( IsPC() )
		{
			if( uiAction & ACTION_GUARD_DAMAGE )
				uiTempAction = ACTION_GUARD;
		}
	}

	if( uiTempAction == ACTION_STOP )
		bSendPacket = false;
	
	SetAction(uiTempAction, bSendPacket);
}
bool CCharacter::CheckAction(UINT64 iAction)
{

	if( iAction && !(iAction & m_uiCurAction))
	{
		return false;
	}

	return true;
}

//void CCharacter::CheckAttackAction()
//{
//	if( m_uiAttackCommand == 0 )
//		return;
//
//	float fActionTime = GetBattleSystem()->GetCallTickTimeForPCAttacker(m_uiCurAnimationIndex);
//
//	float fTime = GetCurFrameTickTime();
//	if(fTime > fActionTime - ACCUMULATE_PROCESS_TICK)		// 1Frame 정도 미리 판단
//	{
//		CPCMain pcMain;
//		pcMain.AttackRange(this);
//		SetAttackCommand(ACTION_NULL);
//	}
//}

void CCharacter::Debug()
{
#if _DEBUG
	//DebugPrint("=========================================\n");
	//DebugPrint("  [%10d ] %15s %3d \n",GetClassID(), GetName(), GetLevel());
	//DebugPrint("-----------------------------------------\n");

	//// 스탯
	//DebugPrint(" %10s [%5d][%5d] \n","LUK", GetStat(STAT_LUK), GetStat(STAT_LUK, ABILITY_BASE));
	//DebugPrint(" %10s [%5d][%5d] \n","ATK", GetStat(STAT_ATK), GetStat(STAT_ATK, ABILITY_BASE));
	//DebugPrint(" %10s [%5d][%5d] \n","ELE", GetStat(STAT_ELE), GetStat(STAT_ELE, ABILITY_BASE));
	//DebugPrint(" %10s [%5d][%5d] \n","DEF", GetStat(STAT_DEF), GetStat(STAT_DEF, ABILITY_BASE));
	//DebugPrint(" %10s [%5d][%5d][%5d] \n","HP", GetHP(), GetMaxHP(),GetMaxHP(ABILITY_BASE));
	//DebugPrint(" %10s [%5d][%5d][%5d] \n","SP", GetSP(), GetMaxSP(),GetMaxSP(ABILITY_BASE));
	//DebugPrint(" %10s [%5d][%5d][%5d][%5d] \n","ELEMENT",
	//	GetElement(EARTH), GetElement(FIRE), GetElement(WATER),GetElement(WIND));
	//	
	//DebugPrint("=========================================\n\n");
#endif
}

bool CCharacter::GetMovingInfo(MOVING_STATUS &MovingStatus)
{
	// Speed

	MovingStatus.fJumpSpeed			= (float) GetCurrentValue(ABILITY_SPEED_Y);
	MovingStatus.fMaxVelocityX		= (float) GetCurrentValue(ABILITY_SPEED_X);
	MovingStatus.fHangingVelocity	= (float) GetCurrentValue(ABILITY_ROPE_SPEED_X);
	MovingStatus.fUpDownVelocity	= (float) GetCurrentValue(ABILITY_ROPE_SPEED_Y);
	MovingStatus.fDropSpeedNow	= (float) GetCurrentValue(ABILITY_DROP_SPEED_NOW);
	MovingStatus.fDropSpeedMax	= (float) GetCurrentValue(ABILITY_DROP_SPEED_MAX);
	return true;
}


 
bool CEnemyHandler::AddEnemy(GU_ID ObjectGUID, int iDamage, UINT32 uiTeamID)
{
	bool bFirst = false;

	// 일단 적리스트에 추가합니다.(이미 있으면 데미지/기여도증가)
	STL_EnemyList_i it = m_stlEnemyList.find(ObjectGUID);
	if(it != m_stlEnemyList.end())
	{
		((*it).second).iDamage += iDamage;
		((*it).second).uiTeamID = uiTeamID;
		((*it).second).iHeroPoint += iDamage;
	}
	else
	{
		ENEMY_ELEMENT stEnemyElement;

		// 하단에서 모든 요소가 값이 할당되므로 불필요
		//memset(&stEnemyElement, 0, sizeof(ENEMY_ELEMENT));

		stEnemyElement.ObjectGUID = ObjectGUID;
		stEnemyElement.iDamage = iDamage;
		stEnemyElement.uiTeamID = uiTeamID;
		stEnemyElement.iHeroPoint = iDamage;

		m_stlEnemyList.insert(STL_EnemyList_vt(ObjectGUID, stEnemyElement));
		bFirst = true;
	}

	// 팀원이면 자신을 제외한 팀원들에게 기여도(HeroPoint)를 증가시킵니다.
	if(0 == uiTeamID) return bFirst;

	for(it = m_stlEnemyList.begin(); it != m_stlEnemyList.end(); ++it)
	{
		if(((*it).second).ObjectGUID == ObjectGUID) continue; // 자신제외. 이미 HeroPoint를 증가시켰습니다.
		if(((*it).second).uiTeamID == uiTeamID) ((*it).second).iHeroPoint += iDamage;
	}
	return bFirst;
}
 
void CEnemyHandler::RemoveEnemy(GU_ID ObjectGUID)
{
	m_stlEnemyList.erase(ObjectGUID);
}

void CEnemyHandler::ClearEnemy()
{
	m_stlEnemyList.clear();
}

GU_ID CEnemyHandler::GetHero()
{
	int iMaxDamage = 0;
	GU_ID HeroGUID = 0;
	for(STL_EnemyList_i it = m_stlEnemyList.begin(); it != m_stlEnemyList.end(); ++it)
	{
		if(((*it).second).iDamage > iMaxDamage)
		{
			iMaxDamage = ((*it).second).iDamage;
			HeroGUID = ((*it).second).ObjectGUID;
		}
	}
	return HeroGUID;
}

// 회복할 시간인경우

#define RECV_STAT_INTERVAL 2000 // 1/1000 초 
void CCharacter::RecvStat()
{
	int tmCurrTickCount = GetTickCount();
	int tmRecvTickCountMod = 0;
	if(m_tmRecvTickCount >= tmCurrTickCount)
	{
		// 시간 갱신
		tmRecvTickCountMod = (tmCurrTickCount - m_tmRecvTickCount)%RECV_STAT_INTERVAL ;
		
		m_tmRecvTickCount = tmCurrTickCount + (RECV_STAT_INTERVAL - tmRecvTickCountMod); // 다음 실행할 시간

		// 이하 조건인 경우는 효과적용하지 않음.
		if(IsDead()) return;
		//if( pChar->IsSetCounter(MASK(BATTLE)) return; 

		int iMod= (tmCurrTickCount - m_tmRecvTickCount)/RECV_STAT_INTERVAL;

		if(iMod<1) iMod = 1;

		int iRHP = GetCurrentValue(ABILITY_RHP)*iMod;
		int iRSP = GetCurrentValue(ABILITY_RSP)*iMod;

		AddHP(iRHP);
		AddSP(iRSP);
	}
}

bool CCharacter::IsChangeAspect()
{
	if (PEERTYPE_SERVER_GS != g_iServerType)
		return false;

	return ((GetCurrentValue(ABILITY_CHANGE_ASPECT) > 0) ? true:false);
}

bool CCharacter::IsRidePet()
{
	return ((GetCurrentValue(ABILITY_RIDE_PET) > 0) ? true:false);
}

bool CCharacter::AddMob(UINT iMobID)
{
	if(m_iMobCount>=MAX_MOB_ARRANGED_PER_CHAR) return false;

    for(int i = 0; i < MAX_MOB_ARRANGED_PER_CHAR ; ++i)
	{
		if(m_iMobID[i] == 0)
		{
			m_iMobID[i] = iMobID;
			m_iMobCount ++;
			return true;
		}
	}
	return false;
}

bool CCharacter::DelMob(UINT iMobID)
{
	if(m_iMobCount<=0) return false;

	for(int i = 0; i < MAX_MOB_ARRANGED_PER_CHAR ; ++i)
	{
		if(m_iMobID[i] == iMobID)
		{
			m_iMobID[i] = 0;
			m_iMobCount--;
			return true;
		}
	}

	return false;
}

void CCharacter::DeadChildMob()
{
	for(int i = 0; i < MAX_MOB_ARRANGED_PER_CHAR ; ++i)
	{
		if(m_iMobID[i])
		{
			CMonster* pMOB = GetMobManager2()->Find(m_iMobID[i]);
			if(!pMOB) continue;

			KNOCKBACK_INFO KnockBackInfo;
			ZeroMemory(&KnockBackInfo, sizeof(KNOCKBACK_INFO));
			pMOB->SetHP(0);
			pMOB->OnDead(KnockBackInfo);
		}
	}

	return;
}

