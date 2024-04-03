#include "StdAfx.h"
#include "monster.h"

#include "BaseAbility.h"

#include "PCManager.h"

#include "BattleSystem.h"

#include "PCMain.h"

#include "EntityFactory.h"
#include "../LataleGameLogic/DynamicObjectManager.h"

#include "../LataleGameLogic/MOBAI.h"
#include "../LataleGameLogic/MOBAIMelee.h"
#include "../LataleGameLogic/MOBAIRange.h"
#include "../LataleGameLogic/MOBAITrap.h"
#include "../LataleGameLogic/MOBAITrap2.h"
#include "../LataleGameLogic/MOBAIDummy.h"
#include "../LataleGameLogic/MOBAIFly.h"

#include "../LataleGameLogic/MotionManager.h"
#include "../LataleGameLogic/QuestDropItemInfoList.h"
	
//#define MOBAI_DEBUG
// test

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

#ifdef MOBAI_DEBUG

static TCHAR g_szBuf[MAX_PATH];

#define TRACE_STATE(FROM,TO) DebugPrint("[%s][%s] %s=>%s\n",GetName(),GetCurDateTimeStrEx(g_szBuf,"%04d/%02d/%02d %02d:%02d:%02d"),#FROM,#TO)

#else
#define TRACE_STATE(FROM,TO)
#endif


#include "./GeoObject.h"

CMonster::CMonster(void) :
	 m_fRespawnTime(0.0f)
	,m_uiTargetID(0)
	,m_fAccumulateProcessTime(0.f)
	,m_pkMOBAI(NULL)
{
	m_pLootInfo = NULL;
	memset(&m_rtWander,0,sizeof(RECT));
	m_iType = 0;
	m_iMobTypeID = 0;
	m_uiRecallID = 0;
	m_bDestroy = false;
}

CMonster::~CMonster(void)
{
	SAFE_DELETE(m_pkCoordPhysics);
	SAFE_DELETE(m_pkMOBAI);
}

void CMonster::SetLootInfo(CLoot *pLootInfo)
{
	if(!pLootInfo)
	{
		// 2007.12.20 dhpark 루팅정보가 없는 몹이 많이 생겼고 로그만 많이 남아서 주석처리합니다.
		//Log_WriteToFile(CLogManager2::LOG_START," %20s[%20d] Monster LootInfo Is Null \n", GetName(), GetID());
	}
	
	m_pLootInfo = pLootInfo;
}

CLoot* CMonster::GetLootInfo()
{
	return m_pLootInfo;
}

bool CMonster::Init()
{
	SetClassID(CLASS_ID_MOB_FIRST);

	if( !m_pkCoordPhysics )
	{
		if( m_iType == 11 )
			m_pkCoordPhysics = new SPFlyCoordPhysics(this);
		else
			m_pkCoordPhysics = new SPMonsterCoordPhysics(this);
	}
	
	if(!CCharacter::Init())
		return false;

	if( m_pkMOBAI )
	{
		if( !m_pkMOBAI->Init() )
			return false;
	}

	m_fRespawnTime = 0.0f;
	m_fDeadDelayTime = 5.0f;
	m_uiTargetID = 0;
	m_fAccumulateProcessTime = 0.f;
	m_bRespawnWait = false;

	memset(&m_rtWander,0,sizeof(RECT));

	m_bDropCurrPos = true;
	m_bDestroy = false;

	m_nInsight = 0;

	m_tLifeTime		= 0;
	m_OwnerID		= 0;
	m_OwnerClassID	= CLASS_ID_NULL;

	return true;
}

void CMonster::InitAI(int iType, int iAttackType, MOBAI_INFO* pAIInfo)
{
	m_iType = iType;

	SAFE_DELETE(m_pkMOBAI);
	if( pAIInfo == NULL )
		return;

	bool bFirstAttack = false;
	if( iAttackType )
		bFirstAttack = true;
	
	switch( iType )
	{
	case 1:
		m_pkMOBAI = new CMOBAIMelee(this, bFirstAttack);
		break;

	case 11:
		m_pkMOBAI = new CMOBAIFly(this, bFirstAttack);
		break;

	case 21:
		m_pkMOBAI = new CMOBAIDummy(this);
		break;

	case 101:
		m_pkMOBAI = new CMOBAITrap(this);
		break;

	case 102:
		m_pkMOBAI = new CMOBAITrap2(this);
		break;
	}
	
	if( m_pkMOBAI )
	{
		m_pkMOBAI->Init();
		m_pkMOBAI->SetMOBAIInfo(*pAIInfo);
	}
}


bool CMonster::GetPosInfo(LT_POSITION* pPosInfo)
{
	if(pPosInfo == NULL) return false;

	pPosInfo->fPosX			= m_pkCoordPhysics->GetPosX();				
	pPosInfo->fPosY			= m_pkCoordPhysics->GetPosY();			
	pPosInfo->fVelocityX	= m_pkCoordPhysics->GetCurVelocityX();						
	pPosInfo->fVelocityY	= m_pkCoordPhysics->GetCurVelocityY();
	pPosInfo->fAccelX		= m_pkCoordPhysics->GetAccelX();
	pPosInfo->fAccelY		= m_pkCoordPhysics->GetAccelY();			
	pPosInfo->eFacing		= m_pkCoordPhysics->GetDirection();
	pPosInfo->bgStandLayer	= m_pkCoordPhysics->GetStandLayer();

	KNOCKBACK_INFO* pKnockBackInfo = m_pkCoordPhysics->GetKnockBack();
	pPosInfo->bKnockBack = pKnockBackInfo->bKnockBack;
	pPosInfo->fKnockTime = pKnockBackInfo->fKnockBackTime;
	pPosInfo->fKnockVelocityX = pKnockBackInfo->fKnockBackVelocityX;
	pPosInfo->fKnockVelocityY = pKnockBackInfo->fKnockBackVelocityY;

	pPosInfo->fDelayTime = pKnockBackInfo->fDelayTime;
	pPosInfo->bDelay = pKnockBackInfo->bDelay;
	return true;
}

void CMonster::SetPosInfo(const LT_POSITION& posInfo)
{
	if(m_pkCoordPhysics)
	{
		m_pkCoordPhysics->SetPos(posInfo.fPosX,posInfo.fPosY);
		m_pkCoordPhysics->SetCurVelocity(posInfo.fVelocityX,posInfo.fVelocityY);
		m_pkCoordPhysics->SetAccel(posInfo.fAccelX,posInfo.fAccelY);			
		m_pkCoordPhysics->SetDirection((enum FACING)posInfo.eFacing);
		m_pkCoordPhysics->SetStandLayer((BG_ID)posInfo.bgStandLayer);	
	}
	else
	{
		assert(false && "m_pkCoordPhysics == NULL");
	}
}

void CMonster::SetLifeTime(int iLifeTime)
{
	if(iLifeTime) 
		m_tLifeTime = _time64(NULL)+iLifeTime;
	else
		m_tLifeTime = 0;
}

void CMonster::Process(const float& fElapsedTime)
{
	m_fAccumulateProcessTime += fElapsedTime;

	if( IsDead() )
	{
		if( m_bRespawnWait && m_fRespawnTime >= 0.0f )
		{
			if( m_fAccumulateProcessTime > m_fRespawnTime )
			{
				OnRespawn();
				m_fAccumulateProcessTime = 0;
			}
		}
		else
		{
			if( m_fAccumulateProcessTime > m_fDeadDelayTime )
			{
				m_bRespawnWait = true;

				OnDestroy();
				m_fAccumulateProcessTime = 0;

				m_nInsight = 0;
				if (m_fRespawnTime < 0.0f)
				{                
					GetMobManager2()->ReMoveMobFromActiveLst(GetID());
				}
			}
		}

		return;
	}
	// add by zjp 2008-12-30
	else if(GetLifeTime())
	{
		if(GetLifeTime() <	_time64(NULL)) 
		{
			// 죽음 처리
			KNOCKBACK_INFO KnockBackInfo;
			ZeroMemory(&KnockBackInfo, sizeof(KNOCKBACK_INFO));

			SetHP(0);
			OnDead(KnockBackInfo);
			return;
		}
	}

	CMovingObject::Process(fElapsedTime);
	if( m_pkMOBAI )
		m_pkMOBAI->Process(fElapsedTime);
	
	m_fCurFrameAccumulatedTickTime += fElapsedTime;
	if( m_fCurFrameAccumulatedTickTime > m_fCurAnimationAccumulateTime )
	{
		m_fCurFrameAccumulatedTickTime = 0.0f;
	}

	CPCMain::CastingDelayedStart(this);

	// 모션 끝나는 조건 체크후 해당 모션관련된 이팩트들 제거
	CMotionInfo *pMotion = GetCastingHandler()->GetMotionInfo();
	if( GetCastingHandler()->CheckMotion()) 
	{
		if(!CheckRequireStat(pMotion->m_UseRequireStatInfo, pMotion->m_iTotRequireStatInfo, 0))
		{	
			SetAction(NULL);
		}
		GetCastingHandler()->SetNextCheckTime();
	}

#if 0
	// remove by zjp 2008-12-30
	if (m_nInsight == 0)
#else
	// add by zjp 2008-12-30
	if (m_nInsight == 0 && GetLifeTime() > 0)
#endif
	{
		GetMobManager2()->ReMoveMobFromActiveLst(GetID());
		return;
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////
// MOB AI용 함수

bool CMonster::GetMonsterInfo(MONSTER_INFO* pMonsterInfo)
{
	if(pMonsterInfo == NULL) return false;

	GetCharBaseInfo(pMonsterInfo->BaseInfo);
	GetMovingInfo(pMonsterInfo->MovingStatus);
 
	if( m_pkCoordPhysics )
	{
		pMonsterInfo->MovingStatus.fMaxVelocityX = m_pkCoordPhysics->GetMaxVelocityX();
		pMonsterInfo->MovingStatus.fJumpSpeed = m_pkCoordPhysics->GetJumpSpeed();
	}
	else
	{
		pMonsterInfo->MovingStatus.fMaxVelocityX = 0.0f;
		pMonsterInfo->MovingStatus.fJumpSpeed = 0.0f;
	}

	pMonsterInfo->iType = m_iType;
	return true;
}

void CMonster::SendSynchPacket(CSessionContext* pSessionContext,const PACKETID& packetID)
{
	///add by chenhao 08.5.21
	if (NAV_SC_INSIGHT == packetID)
	{
		if (m_nInsight >= 0)
		{
			GetMobManager2()->MoveMob2ActiveLst(GetID());
		}

		m_nInsight++;
	}
	else if (NAV_SC_OUTOFSIGHT == packetID)
	{
		m_nInsight--;
		
		if (m_nInsight < 0)
		{
			m_nInsight = 0;
		}

		//if (0 == m_nInsight && !IsDead())
		//{
		//	GetMobManager2()->ReMoveMobFromActiveLst(GetID());
		//}
	}
	//////////////////////////////////////////////////////////////////////////


	if(!pSessionContext) return;

//#ifdef _USING_SENDQUEUE_2
//	SENDPACKET_WITH_SENDQUEUE_BEGIN(packetID)
//		if(!CPCMain::MakePacket2(this,packetID,packet))
//			return ;
//	SENDPACKET_WITH_SENDQUEUE_END(pSessionContext)
//#else
	CPacketComposer packet(packetID);
	if(!CPCMain::MakePacket2(this,packetID,packet))
		return ;
	
	SENDPACKET_GS(packet.GetBuffer(),packet.GetLength());

//#endif
}

int CMonster::OnAttacked(int /*iDemage*/)
{
	return 0;
}

// 피격후
int CMonster::OnKnockBack(int iValue, UINT64 uiAction, KNOCKBACK_INFO& Info)
{
	if( !IsDead() )
	{
		m_pkCoordPhysics->SetKnockBack(Info);
		if( uiAction )
		{
			UINT64 uiCurAction = m_pkCoordPhysics->GetCurAction();
			if( uiCurAction & ACTION_BEATTACKED )
				SetAccmulateIncDemage(iValue);
			
			SetAction(uiAction);
		}
		else
		{
			if( Info.bKnockBack )
			{
				RESULTCODE resultCode = LT_NO_ERROR;
				CPacketComposer packet(ACTION_SC_KNOCKBACK);
				packet << resultCode;
				packet << GetGUID();

				LT_KNOCKBACK KnockBackInfo;
				KnockBackInfo.bKnockBack = Info.bKnockBack;
				KnockBackInfo.fKnockTime = Info.fKnockBackTime;
				KnockBackInfo.fKnockVelocityX = Info.fKnockBackVelocityX;
				KnockBackInfo.fKnockVelocityY = Info.fKnockBackVelocityY;

				KnockBackInfo.bDelay = true;
				KnockBackInfo.fDelayTime = Info.fDelayTime;

				packet.PushBack(&KnockBackInfo,sizeof(LT_KNOCKBACK));
				CPCMain::SendPacketToAroundRegions(this,packet);
			}
		}

		SetAIState(AI_STATE_ATTACKED);
	}

	return 0;
}

////////////////////////////////////////////////////////////////////////////////////////////////////
// OnState

int CMonster::OnStand()
{
	return 0;
}

int CMonster::OnWalk()
{
	return 0;
}

int CMonster::OnJump()
{
	return 0;
}

int CMonster::OnAttack()
{
	return 0;
}

int CMonster::OnStop()
{
	return 0;
}

// hp < 1이고, 시체 상태가 됨
void CMonster::OnDead(KNOCKBACK_INFO&)	
{
	SetAction(ACTION_DEAD);
	m_fAccumulateProcessTime = 0.0f;

	CPCMain::RecallMob((CMonster *)this);

	if( m_pkMOBAI )
		m_pkMOBAI->EnemyClear();

	CPCMain::OnLoot((CMonster *)this);

	CPCMain::OnClearEnemy(this);

	// Effect 초기화
	GetEffectHandler().InitEffectHandler();

	// 캐스팅 매니저
	GetCastingHandler()->ClearCasting();

	// 주인에게서 나의정보를 정리시킴.
	CCharacter *pChar	= NULL; // 주인
	if(CLASS_ID_AVATAR == m_OwnerClassID)
		pChar = GetPCMgr()->Find(m_OwnerID);
	else		//CLASS_ID_MOB_FIRST == m_OwnerClassID
		pChar = GetMobManager2()->Find(m_OwnerID);

	if(pChar && pChar->DelMob(GetID()) && pChar->IsPC())
	{
		STATUS_CHANGE tStatPack1 = {STATUS_MOB_COUNT, pChar->GetMobCount()};
		CPCMain::SendUpdateStat(pChar,1,&tStatPack1);
	}
}

// 지금까지 시체 상태였엿고, 즉시 화면에서 사라지게 함
void CMonster::OnDestroy()	// NAV_SC_OUTOFSIOGHT 전송
{
	CPacketComposer packet(NAV_SC_OUTOFSIGHT);
	packet << GetGUID();
	CPCMain::SendPacketToAroundRegions(this,packet);

	GetSynchManager()->Delete(GetStageID(),GetMapGroupID(),GetRegionID(),GetGUID(),GetIndunID());

	// 2007.12.21 dhpark 싱크맵에서 제거한 후에 메모리에서 제거하도록 합니다.
	SetDestroy();
}

// 소생 대기 상태이면, 화면에 나타나게함 
void CMonster::OnRespawn()	// NAV_SC_INSIGHT 전송
{

	MOBInfo* pMOBInfo = GetMobManager2()->GetMOBInfo(m_iMobTypeID);
	if(pMOBInfo) 
	{
		// 스텟 초기화
		int i = (int)ABILITY_LUK;
		for(; i <= ABILITY_CURSE_DAM_FACTOR; ++i)
		{
			if(m_pStatus[i]) 
				m_pStatus[i]->Init();
		}

		for(i; i < ABILITY_TYPE_MAX; ++i)
		{
			if(m_pStatus[i]) 
				m_pStatus[i]->Init();
		}

		SetMOBInfo(pMOBInfo);
		GetCoordPhysics()->SetMaxDropVelocity(static_cast<float>(GetCurrentValue(ABILITY_DROP_SPEED_MAX)));
		GetCoordPhysics()->SetGravity(static_cast<float>(GetCurrentValue(ABILITY_DROP_SPEED_NOW)));
		GetCoordPhysics()->SetMaxVelocityX(static_cast<float>(GetCurrentValue(ABILITY_SPEED_X)));
		GetCoordPhysics()->SetJumpSpeed(static_cast<float>(GetCurrentValue(ABILITY_SPEED_Y)));
	}

	// HP초기화
	SetHP(GetMaxHP());

	// Looting 아이템 정보 초기화.

	if( m_pkMOBAI )
		m_pkMOBAI->Init();
	m_bRespawnWait = false;

	// Effect 초기화
	GetEffectHandler().InitEffectHandler();

	// 캐스팅 매니저
	GetCastingHandler()->ClearCasting();

	unsigned int uiAction = RecalcRespawnPos();

	CSynchMap* pSynchMapGroup = GetSynchManager()->GetSynchMap(GetStageID(),GetMapGroupID(),GetIndunID());
	if(pSynchMapGroup)
	{
		UINT32 uiRegionID = pSynchMapGroup->CalcRegion(GetPosX(),GetPosY());
		SetRegionID(uiRegionID);
	}

	// 생성시 효과붙임
	//if(m_iMobTypeID == 810000292 || m_iMobTypeID == 810000293) 
	//{
	//	DebugPrint("mob[%d] EffectID[%d %d %d %d] ", m_iMobTypeID, pMOBInfo->iEffectID[0], pMOBInfo->iEffectID[1],pMOBInfo->iEffectID[2],pMOBInfo->iEffectID[3] );
	//}

	if(pMOBInfo->iTotalEffect)
	{
		CPCMain::Effect(this, this, pMOBInfo->iTotalEffect, pMOBInfo->iEffectID, 0 , 1);
	}
	// 
	if(GetSynchManager()->Insert(GetStageID(),GetMapGroupID(),GetRegionID(),GetGUID(),GetIndunID()))
	{
		SetAction(uiAction, false);

		//CPCMain pcMain;
		m_nInsight = 0;
		CPacketComposer packet(NAV_SC_INSIGHT);
		if(CPCMain::MakePacket2(this,NAV_SC_INSIGHT,packet))
		{
			m_nInsight = CPCMain::SendPacketToAroundRegions1(this,packet);
			DebugPrint("Reborn, m_nInsight = %d", m_nInsight);
		}
		//if (0 == m_nInsight)
		//{
		//	GetMobManager2()->ReMoveMobFromActiveLst(GetID());
		//}
	}
	SetLifeTime(pMOBInfo->iLifeTime);
}

unsigned int CMonster::RecalcRespawnPos()		// 리스폰 위치 계산
{
	//1. 초기 arrange 위치를 기준으로 리스폰 위치 계산
	//2. 계산된 위치를 사용하여 regionID 계산

	if( m_pkCoordPhysics == NULL )
		return ACTION_STOP;

	int dx = m_rcRegionRgn.right - m_rcRegionRgn.left;
	int dy = m_rcRegionRgn.bottom - m_rcRegionRgn.top;

	int offsetX = 0, offsetY = 0;
	if( dx != 0 )
		offsetX = rand() % dx;
	if( dy != 0 )
		offsetY = rand() % dy;

	float fPosX, fPosY, fHeight;
	fPosX = (float)(m_rcRegionRgn.left + offsetX);
	fPosY = (float)(m_rcRegionRgn.top + offsetY);

	unsigned int uiAction = ACTION_MOVE_DROP;

	if(m_iType == 11)
	{
		uiAction = ACTION_STOP;
	}
	else
	{
		if( (fHeight = m_pkCoordPhysics->GetHeight(fPosX, fPosY)) != 0.0f )
		{
			fPosY = fHeight;
			uiAction = ACTION_STOP;
		}
	}

	m_pkCoordPhysics->SetPos(fPosX, fPosY);
	return uiAction;
}

// 2008.11.03 dhpark 몬스터 생성시/배치시에 바닥을 계산하여 위치시키도록 수정합니다.(비처럼 떨어지는 현상 보완)
// 리스폰시에는 특정영역에 랜덤위치기능계산기능이 있으나 이 함수는 특정위치에서 Y좌표만 보정합니다. 생성시나 배치시에 사용합니다.
// 스테이지/맵그룹/X/Y 등의 위치정보가 설정된 상태에서 사용되어야합니다.
unsigned int CMonster::RecalcCreatePos()
{
	float fPosX = GetPosX();
	float fPosY = GetPosY();

	if( m_pkCoordPhysics == NULL )
		return ACTION_STOP;

	unsigned int uiAction = ACTION_MOVE_DROP;

	if(m_iType == 11)
	{
		uiAction = ACTION_STOP;
	}
	else
	{
		float fHeight = 0.0f;
		if((fHeight = m_pkCoordPhysics->GetHeight(fPosX, fPosY)) != 0.0f)
		{
			fPosY = fHeight;
			uiAction = ACTION_STOP;
		}
	}

	m_pkCoordPhysics->SetPos(fPosX, fPosY);
	return uiAction;
}

void CMonster::SetRegionRgn(RECT rcRgn)
{
	m_rcRegionRgn = rcRgn;
}

bool CMonster::SetAction(UINT64 uiAction, bool bSendPacket)
{
	if( m_uiCurAction == uiAction &&
		!((uiAction & ACTION_BEATTACKED) ||
		(uiAction & ACTION_CRITICAL_BEATTACKED) ||
		(uiAction & ACTION_BEATTACKED_DOWN)) )
		return false;

	int iMotionIndex, iBeforeMotionIndex;
	iBeforeMotionIndex = (GetClassID() - 810000000) * 100 + (GetCurAnimationIndex() + 1);

	SetCurAnimationIndex(ANI_MONSTER_STAND);

	if( uiAction & ACTION_MOVE_LEFT ||
		uiAction & ACTION_MOVE_RIGHT )
		SetCurAnimationIndex(ANI_MONSTER_WALK);

	if( uiAction & ACTION_RUN_LEFT ||
		uiAction & ACTION_RUN_RIGHT )
		SetCurAnimationIndex(ANI_MONSTER_DASH);

	if( uiAction & ACTION_SIT_DOWN )
		SetCurAnimationIndex(ANI_MONSTER_SIT_DOWN);
	else if( uiAction & ACTION_SIT_WAIT )
		SetCurAnimationIndex(ANI_MONSTER_SIT_WAIT);
	else if( uiAction & ACTION_SIT_STAND )
		SetCurAnimationIndex(ANI_MONSTER_SIT_UP);

	if( uiAction & ACTION_MOVE_JUMP )
		SetCurAnimationIndex(ANI_MONSTER_JUMP);
	else if( uiAction & ACTION_MOVE_DROP )
		SetCurAnimationIndex(ANI_MONSTER_FALL);

	if( uiAction & ACTION_ATTACK_SPEEDY )
		SetCurAnimationIndex(m_eAttackSeqIndex);
	else if( uiAction & ACTION_ATTACK_MIGHTY )
		SetCurAnimationIndex(m_eAttackSeqIndex);
	else if( uiAction & ACTION_BEATTACKED )
		SetCurAnimationIndex(ANI_MONSTER_BEATTACKED);

	if( uiAction & ACTION_DEAD )
		SetCurAnimationIndex(ANI_MONSTER_DEAD);

	if( uiAction & ACTION_GUARD_DAMAGE )
		SetCurAnimationIndex(ANI_MONSTER_GUARD_DAMAGE);

	m_fCurAnimationAccumulateTime = GetBattleSystem()->GetAccumulateTimeForMOBAttackee(
		(ANIMATION_INDEX)GetCurAnimationIndex(), GetClassID());
	m_pkCoordPhysics->SetActionTime(m_fCurAnimationAccumulateTime);
	SetCurFrameTickTime(0.0f);

	if( !(uiAction & ACTION_BEATTACKED) )
		m_iAccmulateDemage = 0;

	if( uiAction & ACTION_ATTACK_SPEEDY )
		SetAttackCommand(ACTION_ATTACK_SPEEDY);
	else if( uiAction & ACTION_ATTACK_MIGHTY )
		SetAttackCommand(ACTION_ATTACK_MIGHTY);
	else
		SetAttackCommand(ACTION_NULL);

	MOVE_INFO* pMoveInfo = NULL;
	if( uiAction & ACTION_SKILL )
	{
	}
	else
	{
		iMotionIndex = (GetClassID() - 810000000) * 100 + (GetCurAnimationIndex() + 1);

		CPCMain::MotionEffect(this, iMotionIndex, iBeforeMotionIndex);
		
		CMotionInfo* pMotion = GetMotionMgr()->GetMOBMotionInfo(iMotionIndex);
		if( pMotion )
		{
			if( pMotion->m_MoveInfo.iSpeedX || pMotion->m_MoveInfo.iSpeedY )
				pMoveInfo = &pMotion->m_MoveInfo;
		}
	}

	if( uiAction != m_uiCurAction )
	{
		// 액션 변경에 따른 이팩트 소멸 
		CPCMain::RemoveEffectByActionChange(this, uiAction);

		// 액션 변경에 따른 이팩트값의 무효화.
		CPCMain::DisableEffectByActionChange(this, uiAction);
		//PCMain.DisableEffectByActionChange(this, m_uiCurAction);

		// 액션 변경에 따른 무효화된 이팩트값의 유효화.
		CPCMain::EnableEffectByActionChange(this, uiAction);
	}
	
	m_uiCurAction = uiAction;
	CMovingObject::SetAction(uiAction);
	if( m_pkMOBAI )
		m_pkMOBAI->SetCurAction(m_pkCoordPhysics->GetCurAction());

	if( pMoveInfo )
	{
		ACTIVE_VEL_INFO Info;

		// 아래에서 모든 요소에 대한 할당이 있으므로 불필요
		//ZeroMemory(&Info, sizeof(ACTIVE_VEL_INFO));

		Info.bEnable = true;
		Info.fVelocityY = (float)pMoveInfo->iSpeedY;
		Info.fTime = (float)pMoveInfo->iSpeedTime / 100.0f;

		if( m_pkCoordPhysics->GetDirection() == FACING_LEFT )
			Info.fVelocityX = -(float)pMoveInfo->iSpeedX;
		else
			Info.fVelocityX = (float)pMoveInfo->iSpeedX;

		Info.bDelay = true;
		Info.fDelayTime = (float)pMoveInfo->iSpeedDelayTime / 100.0f;
		Info.fAccmulateTime = 0.f;

		m_pkCoordPhysics->SetActicityVelocity(Info);
	}

	if( bSendPacket )
		SendActionPacket(uiAction);

	return true;
}

void CMonster::SendActionPacket(UINT64 uiAction)
{
	RESULTCODE resultCode = LT_NO_ERROR;
	LT_POSITION	posInfo = {0,};

	if(!GetPosInfo(&posInfo))
		return;

	unsigned int uiSeqIndex = m_eAttackSeqIndex;

	CPacketComposer packet(ACTION_SC_COMMAND);
	packet << resultCode;
	packet << GetGUID();
	packet << uiAction;
	packet << uiSeqIndex;
	packet.PushBack(&posInfo,sizeof(LT_POSITION));

	CPCMain::SendPacketToAroundRegions(this,packet);
}

//////////////////////////////////////////////////////////////////////////
//
// For Loot
//
//

// 2006.03.02 dhpark 루터를 나중에 결정하도록 변경합니다.
CLootingBag* CMonster::MakeLootingBag(int iItemLootProbRatio, int iFetigueRatio, int iItemRareProbRatio)
{
	CLootingBag *pLootingBag = NULL;

	CLoot *pLootInfo  = GetLootInfo();
	if(!pLootInfo) return pLootingBag;

	ITEM_DATA tLootingItems[MAX_MOB_LOOT_ITEM] ;
	memset(tLootingItems, 0, sizeof(ITEM_DATA)*MAX_MOB_LOOT_ITEM);

	UINT8 iTotalItem = pLootInfo->GetLootingItem(tLootingItems,iItemLootProbRatio, iFetigueRatio, iItemRareProbRatio);

	if(iTotalItem  == 0 ) return NULL; // 아이템이 없으면 루팅백을 출현 하지 않는다.2005. 5. 19 허세웅.

	pLootingBag = (CLootingBag*)GetDynamicObjectManager()->New(ENTITY_LOOTING_BAG);
	CLTAutoPtr <CLootingBag> apBag(pLootingBag);

	if(!pLootingBag)
	{
		assert(pLootingBag);
		return false;
	}
	pLootingBag->Init();

	pLootingBag->SetStageID(GetStageID());
	pLootingBag->SetMapGroupID(GetMapGroupID());

	pLootingBag->SetExpireTime(GetTickCount() + 60000);		// test value (1분)
	pLootingBag->SetAction(ACTION_LOOTING);					// 이 시점부터 expire time counting 시작됨
	//}


	LT_POSITION tPos = {0,};
	//if( m_iType == 11 )
	//{
	//	GU_ID HeroGUID = GetEnemyHandler()->GetHero();
	//	CPC* pHeroPC = GetPCMgr()->Find(GetGUID2InstanceID(HeroGUID));
	//	CLTAutoPtr<CPC> apHeroPC(pHeroPC);
	//	if( pHeroPC )
	//		pHeroPC->GetPosInfo(&tPos);
	//}
	//else
	//	GetPosInfo(&tPos);

	if(CheckDropCurrentPos())
	{
		GetPosInfo(&tPos);
	}
	else
	{
		GU_ID HeroGUID = GetEnemyHandler()->GetHero();
		CPC* pHeroPC = GetPCMgr()->Find(GetGUID2InstanceID(HeroGUID));
		CLTAutoPtr<CPC> apHeroPC(pHeroPC);
		if( pHeroPC )
			pHeroPC->GetPosInfo(&tPos);
	}

	pLootingBag->SetPosInfo(tPos);

	if(iTotalItem >	MAX_MOB_LOOT_ITEM)
	{
#ifdef _DEBUG
		assert(iTotalItem >	MAX_MOB_LOOT_ITEM);
#else
		Log_Error("Warning !! Mob Give Item Count > MAX_MOB_LOOT_ITEM ");
#endif
		iTotalItem = MAX_MOB_LOOT_ITEM; 

	}
	// 옵션만들기
	ITEM_DATA *pItemData = NULL;
	for(int i = 0; i< iTotalItem; ++i)
	{
		pItemData = &tLootingItems[i];
	
		CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(pItemData->iItemID);
		if(!pItemInfo) continue;
		pItemData->iOptPoint = pItemInfo->GetOptPoint();
		CPCMain::MakeItemOption(pItemData->iItemID, pItemData->iRare, pItemData, pItemInfo);
	}
	pLootingBag->SetGiveItem(tLootingItems, iTotalItem);

	return pLootingBag;
}

// 2006.06.01 dhpark 퀘스트드랍아이템용 루팅백을 만듭니다.
void CMonster::MakeQuestLootingBag(CPC* pPC)
{
	QUESTDROPITEMINFO* pQuestDropItemInfo = GetQuestDropItemInfoList()->Find(GetClassID());
	if(!pQuestDropItemInfo) return;

	UINT8 iTotalItem = 0;
	ITEM_DATA tLootingItems[QUEST_MAX_DROP_ITEM] ;
	memset(tLootingItems, 0, sizeof(ITEM_DATA)*QUEST_MAX_DROP_ITEM);
	for(int i=0; i<pQuestDropItemInfo->iTotalCnt_Drop_Item; i++)
	{
		MISSION* pMission = pPC->GetMissionList()->Find(MISSION_TYPE_ITEM, pQuestDropItemInfo->arrDrop_Item[i].uiItemID);
		if(pMission)
		{
			// 확률 결정
			if(GetRandom(QUEST_DROP_ITEM_MAX_PROBABILITY) < pQuestDropItemInfo->arrDrop_Item[i].uiProbability * (pPC->GetFetigue() * 0.01))
			{
				// 인벤 검사(이미 목표치만큼 가지고 있는지 검사)
				if(!CPCMain::CheckHaveItemInInventory(pPC, pQuestDropItemInfo->arrDrop_Item[i].uiItemID, pMission->iFinishValue))
				{
					tLootingItems[iTotalItem].iItemID = pQuestDropItemInfo->arrDrop_Item[i].uiItemID;
					tLootingItems[iTotalItem].iStackCount = 1;
					tLootingItems[iTotalItem].iRare = 1;
					iTotalItem++;
				}
			}
		}
	}

	if(0 == iTotalItem) return; // 아이템이 없으면 루팅백을 출현 하지 않는다.2005. 5. 19 허세웅.
	
	CLootingBag* pLootingBag = (CLootingBag*)GetDynamicObjectManager()->New(ENTITY_LOOTING_BAG);
	CLTAutoPtr <CLootingBag> apBag(pLootingBag);
	if(!pLootingBag) return;

	pLootingBag->Init();
	pLootingBag->SetStageID(GetStageID());
	pLootingBag->SetMapGroupID(GetMapGroupID());
	pLootingBag->SetExpireTime(GetTickCount() + 60000);		// test value (1분)
	pLootingBag->SetAction(ACTION_LOOTING);					// 이 시점부터 expire time counting 시작됨

	LT_POSITION tPos = {0,};
	//if( m_iType == 11 )
	//{
	//	GU_ID HeroGUID = GetEnemyHandler()->GetHero();
	//	CPC* pHeroPC = GetPCMgr()->Find(GetGUID2InstanceID(HeroGUID));
	//	CLTAutoPtr<CPC> apHeroPC(pHeroPC);
	//	if( pHeroPC )
	//		pHeroPC->GetPosInfo(&tPos);
	//}
	//else
	//	GetPosInfo(&tPos);

	if(CheckDropCurrentPos())
	{
		GetPosInfo(&tPos);
	}
	else
	{
		GU_ID HeroGUID = GetEnemyHandler()->GetHero();
		CPC* pHeroPC = GetPCMgr()->Find(GetGUID2InstanceID(HeroGUID));
		CLTAutoPtr<CPC> apHeroPC(pHeroPC);
		if( pHeroPC )
			pHeroPC->GetPosInfo(&tPos);
	}
	
	pLootingBag->SetPosInfo(tPos);

	if(iTotalItem >	MAX_MOB_LOOT_ITEM)
	{
#ifdef _DEBUG
		assert(iTotalItem >	MAX_MOB_LOOT_ITEM);
#else
		Log_Error("Warning !! Mob Give Item Count > MAX_MOB_LOOT_ITEM ");
#endif
		iTotalItem = MAX_MOB_LOOT_ITEM; 
	}

	pLootingBag->SetGiveItem(tLootingItems, iTotalItem);

	// 루팅백에 루터설정
	GU_ID arrOwnerGUID[TEAM_MAX_MEMBER] = {0,};
	arrOwnerGUID[0] = GetGlobalID(CLASS_ID_AVATAR, pPC->GetCharID());
	pLootingBag->SetOwner(arrOwnerGUID);

	// 루팅백을 맵에 뿌림
	pLootingBag->EnterMap(pLootingBag->GetStageID(),pLootingBag->GetMapGroupID(),(UINT)pLootingBag->GetPosX(),(UINT)pLootingBag->GetPosY(), pLootingBag->GetIndunID());
}

void CMonster::SetMOBInfo(MOBInfo* pMOBInfo)
{
	SetClassID((CLASS_ID)pMOBInfo->classID);

#ifdef _DEBUG
	TCHAR buf2[MAX_PATH];
	// for testing
	sprintf(buf2,"%d",GetCharID());
	SetName(buf2,LEN_NAME);
#else
	SetName(pMOBInfo->name,LEN_NAME);
#endif

	SetLevel(pMOBInfo->lv);

	SetBasicValue	(ABILITY_ATK,	pMOBInfo->iBase_Atk);
	SetELEBasic		(pMOBInfo->iBase_Ele);
	SetDEFBasic		(pMOBInfo->iBase_Def);
	SetLUKBasic		(pMOBInfo->iBase_Luk);
	SetAMORBasic	(pMOBInfo->iBASE_AMOR);
	SetBasicValue	(ABILITY_GUARD, pMOBInfo->iBase_Guard);
	SetBasicValue	(ABILITY_MIN_DMG_AP,pMOBInfo->iBase_Atk_Min_Dam);
	SetBasicValue	(ABILITY_MAX_DMG_AP,pMOBInfo->iBase_Atk_Max_Dam);
	SetBasicValue	(ABILITY_MIN_DMG_MP,pMOBInfo->iBase_Ele_Min_Dam);
	SetBasicValue	(ABILITY_MAX_DMG_MP,pMOBInfo->iBase_Ele_Max_Dam);
	SetBasicValue	(ABILITY_SPEED_X, pMOBInfo->iBase_Speed_X);
	SetBasicValue	(ABILITY_SPEED_Y, pMOBInfo->iBase_Speed_Y);
	SetBasicValue	(ABILITY_DROP_SPEED_NOW, pMOBInfo->iBASE_DROP_SPEED_NOW);
	SetBasicValue	(ABILITY_DROP_SPEED_MAX, pMOBInfo->iBASE_DROP_SPEED_MAX);
	SetElementBasic	(ABILITY_WATER,pMOBInfo->iBase_Water);
	SetElementBasic	(ABILITY_WIND,pMOBInfo->iBase_Wind);
	SetElementBasic	(ABILITY_FIRE,pMOBInfo->iBase_Fire);
	SetElementBasic	(ABILITY_EARTH,pMOBInfo->iBase_Earth);
	SetBasicValue	(ABILITY_ABSOLUT_DMG_INC,pMOBInfo->iBASE_DAMAGE_ABSOLUTE);
	SetBasicValue	(ABILITY_ABSOLUT_DMG_DEC,pMOBInfo->iBASE_REDUCE_DAMAGE_ABSOLUTE);
	SetBasicValue	(ABILITY_PENETRATION, pMOBInfo->iBASE_DEF_PENETRATION);
	SetBasicValue	(ABILITY_PENETRATION_MP, pMOBInfo->iBASE_ELE_PENETRATION);
	SetBasicValue	(ABILITY_JUMP_AP,pMOBInfo->iBASE_JUMP_ATK);
	SetBasicValue	(ABILITY_NORMAL_AP,pMOBInfo->iBASE_NORMAL);
	SetBasicValue	(ABILITY_HEAVY_AP,pMOBInfo->iBASE_HEAVY);
	SetBasicValue	(ABILITY_CRI_DMG, pMOBInfo->iBASE_CRITICAL_DAMAGE);
	SetBasicValue	(ABILITY_ELE_CRI_DMG,pMOBInfo->iBASE_ELE_CRITICAL_DAMAGE);
	SetBasicValue	(ABILITY_HEAL_CRI_AUGMENT,pMOBInfo->iBASE_HEAL_CRITICAL_AUGMENT);
	SetBasicValue	(ABILITY_HEAL_CRI_PROB,pMOBInfo->iBASE_HEAL_CRITICAL_PROBABILITY);


	SetBasicValue	(ABILITY_PHY_HIT_RATE,pMOBInfo->iBASE_PHY_HIT_RATE);
	SetBasicValue	(ABILITY_ELE_HIT_RATE,pMOBInfo->iBASE_ELE_HIT_RATE);
	SetBasicValue	(ABILITY_PHY_DODGE_RATE,pMOBInfo->iBASE_PHY_DODGE_RATE);
	SetBasicValue	(ABILITY_ELE_DODGE_RATE,pMOBInfo->iBASE_ELE_DODGE_RATE);
	SetBasicValue	(ABILITY_PHY_BACK_DAM,pMOBInfo->iBASE_BACK_DAM);
	SetBasicValue	(ABILITY_ELE_BACK_DAM,pMOBInfo->iBASE_ELE_BACK_DAM);
	SetBasicValue	(ABILITY_ATK_ADD_FACTOR,pMOBInfo->iBASE_ATK_ADD_FACTOR);
	SetBasicValue	(ABILITY_ATK_RATIO_FACTOR,pMOBInfo->iBASE_ATK_RATIO_FACTOR);
	SetBasicValue	(ABILITY_ELE_ADD_FACTOR,pMOBInfo->iBASE_ELE_ADD_FACTOR);
	SetBasicValue	(ABILITY_ELE_RATIO_FACTOR,pMOBInfo->iBASE_ELE_RATIO_FACTOR);
	SetBasicValue	(ABILITY_AMOR,pMOBInfo->iBASE_AMOR);
	SetBasicValue	(ABILITY_HEAL_HP_ADD,pMOBInfo->iBASE_HEAL_HP_ADD);
	SetBasicValue	(ABILITY_HEAL_SP_ADD,pMOBInfo->iBASE_HEAL_SP_ADD);
	SetBasicValue	(ABILITY_HEAL_HP_FACTOR,pMOBInfo->iBASE_HEAL_HP_FACTOR);
	SetBasicValue	(ABILITY_HEAL_SP_FACTOR,pMOBInfo->iBASE_HEAL_SP_FACTOR);
	SetBasicValue	(ABILITY_ABSOLUT_MP_DMG_INC,pMOBInfo->iBASE_ELE_DAMAGE_ABSOLUTE);
	SetBasicValue	(ABILITY_ABSOLUT_MP_DMG_DEC,pMOBInfo->iBASE_ELE_REDUCE_DAMAGE_ABSOLUTE);
	SetBasicValue	(ABILITY_WATER_MIN_DAM,pMOBInfo->iBASE_WATER_MIN_DAM);
	SetBasicValue	(ABILITY_WATER_MAX_DAM,pMOBInfo->iBASE_WATER_MAX_DAM);
	SetBasicValue	(ABILITY_WIND_MIN_DAM,pMOBInfo->iBASE_WIND_MIN_DAM);
	SetBasicValue	(ABILITY_WIND_MAX_DAM,pMOBInfo->iBASE_WIND_MAX_DAM);
	SetBasicValue	(ABILITY_FIRE_MIN_DAM,pMOBInfo->iBASE_FIRE_MIN_DAM);
	SetBasicValue	(ABILITY_FIRE_MAX_DAM,pMOBInfo->iBASE_FIRE_MAX_DAM);
	SetBasicValue	(ABILITY_EARTH_MIN_DAM,pMOBInfo->iBASE_EARTH_MIN_DAM);
	SetBasicValue	(ABILITY_EARTH_MAX_DAM,pMOBInfo->iBASE_EARTH_MAX_DAM);
	SetBasicValue	(ABILITY_WATER_RES,pMOBInfo->iBASE_RES_WATER);
	SetBasicValue	(ABILITY_WIND_RES,pMOBInfo->iBASE_RES_WIND);
	SetBasicValue	(ABILITY_FIRE_RES,pMOBInfo->iBASE_RES_FIRE);
	SetBasicValue	(ABILITY_EARTH_RES,pMOBInfo->iBASE_RES_EARTH);
	SetBasicValue	(ABILITY_WATER_DAM,pMOBInfo->iWATER_DAM);
	SetBasicValue	(ABILITY_WIND_DAM,pMOBInfo->iWIND_DAM);
	SetBasicValue	(ABILITY_FIRE_DAM,pMOBInfo->iFIRE_DAM);
	SetBasicValue	(ABILITY_EARTH_DAM,pMOBInfo->iEARTH_DAM);
	SetBasicValue	(ABILITY_PHY_IMMUNE,pMOBInfo->iPHY_IMMUNE);
	SetBasicValue	(ABILITY_ELE_IMMUNE,pMOBInfo->iELE_IMMUNE);
	SetBasicValue	(ABILITY_WATER_IMMUNE,pMOBInfo->iWATER_IMMUNE);
	SetBasicValue	(ABILITY_WIND_IMMUNE,pMOBInfo->iWIND_IMMUNE);
	SetBasicValue	(ABILITY_FIRE_IMMUNE,pMOBInfo->iFIRE_IMMUNE);
	SetBasicValue	(ABILITY_EARTH_IMMUNE,pMOBInfo->iEARTH_IMMUNE);

	SetBasicValue	(ABILITY_MOD_MHP, pMOBInfo->iMOD_BaseMHP);
	SetBasicValue	(ABILITY_MHP_FACTOR, pMOBInfo->iCLASS_MHP_FACTOR);
	SetBasicValue	(ABILITY_MOD_MSP, pMOBInfo->iMOD_BaseMSP);
	SetBasicValue	(ABILITY_MSP_FACTOR, pMOBInfo->iCLASS_MSP_FACTOR);
	SetBasicValue	(ABILITY_RHP_FACTOR, pMOBInfo->iCLASS_RECV_HP_FACTOR);
	SetBasicValue	(ABILITY_RSP_FACTOR, pMOBInfo->iCLASS_RECV_SP_FACTOR);

	SetMSPBasic	(GetBasicValue_ABILITY_MSP());
	SetMHPBasic	(GetBasicValue_ABILITY_MHP());

	SetHP(GetCurrentValue(ABILITY_MHP));
	SetSP(GetCurrentValue(ABILITY_MSP));

	if( pMOBInfo->iTargetType )
		SetTargetType(1 << (pMOBInfo->iTargetType - 1));

	// 2007.07.09 dhpark 몹이 죽을때 사용할 소환아이디
	SetRecallID(pMOBInfo->uiRecallID);
	m_bDropCurrPos = pMOBInfo->bDropCurrPos;
}

void CMonster::OnRestorePos()
{
	SetHP(0);

	SetAction(ACTION_DEAD);
	m_fAccumulateProcessTime = 0.0f;
}


///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.11.10 dhpark
// Note		: 몹 생성/배치시 m_uiCurAction == 0(ACTION_STOP)과 같아서 ACTION_STOP으로 
//			: 설정시 패스됩니다. 그런경우 GOB_STATE_NULL상태가 유지되고 이 상태에서는
//			: 공격을 당하지 않게 되는 경우가 발생하여 m_uiCurAction 상태를 입력된
//			: uiAction과 비교하는 부분을 제거한 버젼입니다. 
//			: iBeforeMotionIndex를 0으로 설정하여 MotionEffect()내에서 이전모션과
//			: 검사할때 다른 모션으로 인식하게 합니다.
///////////////////////////////////////////////////////////////////////////////
bool CMonster::SetAction2(UINT64 uiAction, bool bSendPacket)
{
	//if( m_uiCurAction == uiAction &&
	//	!((uiAction & ACTION_BEATTACKED) ||
	//	(uiAction & ACTION_CRITICAL_BEATTACKED) ||
	//	(uiAction & ACTION_BEATTACKED_DOWN)) )
	//	return false;

	int iMotionIndex, iBeforeMotionIndex;
	iBeforeMotionIndex = 0;

	SetCurAnimationIndex(ANI_MONSTER_STAND);

	if( uiAction & ACTION_MOVE_LEFT ||
		uiAction & ACTION_MOVE_RIGHT )
		SetCurAnimationIndex(ANI_MONSTER_WALK);

	if( uiAction & ACTION_RUN_LEFT ||
		uiAction & ACTION_RUN_RIGHT )
		SetCurAnimationIndex(ANI_MONSTER_DASH);

	if( uiAction & ACTION_SIT_DOWN )
		SetCurAnimationIndex(ANI_MONSTER_SIT_DOWN);
	else if( uiAction & ACTION_SIT_WAIT )
		SetCurAnimationIndex(ANI_MONSTER_SIT_WAIT);
	else if( uiAction & ACTION_SIT_STAND )
		SetCurAnimationIndex(ANI_MONSTER_SIT_UP);

	if( uiAction & ACTION_MOVE_JUMP )
		SetCurAnimationIndex(ANI_MONSTER_JUMP);
	else if( uiAction & ACTION_MOVE_DROP )
		SetCurAnimationIndex(ANI_MONSTER_FALL);

	if( uiAction & ACTION_ATTACK_SPEEDY )
		SetCurAnimationIndex(m_eAttackSeqIndex);
	else if( uiAction & ACTION_ATTACK_MIGHTY )
		SetCurAnimationIndex(m_eAttackSeqIndex);
	else if( uiAction & ACTION_BEATTACKED )
		SetCurAnimationIndex(ANI_MONSTER_BEATTACKED);

	if( uiAction & ACTION_DEAD )
		SetCurAnimationIndex(ANI_MONSTER_DEAD);

	if( uiAction & ACTION_GUARD_DAMAGE )
		SetCurAnimationIndex(ANI_MONSTER_GUARD_DAMAGE);

	m_fCurAnimationAccumulateTime = GetBattleSystem()->GetAccumulateTimeForMOBAttackee(
		(ANIMATION_INDEX)GetCurAnimationIndex(), GetClassID());
	m_pkCoordPhysics->SetActionTime(m_fCurAnimationAccumulateTime);
	SetCurFrameTickTime(0.0f);

	if( !(uiAction & ACTION_BEATTACKED) )
		m_iAccmulateDemage = 0;

	if( uiAction & ACTION_ATTACK_SPEEDY )
		SetAttackCommand(ACTION_ATTACK_SPEEDY);
	else if( uiAction & ACTION_ATTACK_MIGHTY )
		SetAttackCommand(ACTION_ATTACK_MIGHTY);
	else
		SetAttackCommand(ACTION_NULL);

	MOVE_INFO* pMoveInfo = NULL;
	if( uiAction & ACTION_SKILL )
	{
	}
	else
	{
		iMotionIndex = (GetClassID() - 810000000) * 100 + (GetCurAnimationIndex() + 1);

		CPCMain::MotionEffect(this, iMotionIndex, iBeforeMotionIndex);
		
		CMotionInfo* pMotion = GetMotionMgr()->GetMOBMotionInfo(iMotionIndex);
		if( pMotion )
		{
			if( pMotion->m_MoveInfo.iSpeedX || pMotion->m_MoveInfo.iSpeedY )
				pMoveInfo = &pMotion->m_MoveInfo;
		}
	}

	if( uiAction != m_uiCurAction )
	{
		// 액션 변경에 따른 이팩트 소멸 
		CPCMain::RemoveEffectByActionChange(this, uiAction);

		// 액션 변경에 따른 이팩트값의 무효화.
		CPCMain::DisableEffectByActionChange(this, uiAction);
		//PCMain.DisableEffectByActionChange(this, m_uiCurAction);

		// 액션 변경에 따른 무효화된 이팩트값의 유효화.
		CPCMain::EnableEffectByActionChange(this, uiAction);
	}
	
	m_uiCurAction = uiAction;
	CMovingObject::SetAction(uiAction);
	if( m_pkMOBAI )
		m_pkMOBAI->SetCurAction(m_pkCoordPhysics->GetCurAction());

	if( pMoveInfo )
	{
		ACTIVE_VEL_INFO Info;

		// 아래에서 모든 요소에 대한 할당이 있으므로 불필요
		//ZeroMemory(&Info, sizeof(ACTIVE_VEL_INFO));

		Info.bEnable = true;
		Info.fVelocityY = (float)pMoveInfo->iSpeedY;
		Info.fTime = (float)pMoveInfo->iSpeedTime / 100.0f;

		if( m_pkCoordPhysics->GetDirection() == FACING_LEFT )
			Info.fVelocityX = -(float)pMoveInfo->iSpeedX;
		else
			Info.fVelocityX = (float)pMoveInfo->iSpeedX;

		Info.bDelay = true;
		Info.fDelayTime = (float)pMoveInfo->iSpeedDelayTime / 100.0f;
		Info.fAccmulateTime = 0.f;

		m_pkCoordPhysics->SetActicityVelocity(Info);
	}

	if( bSendPacket )
		SendActionPacket(uiAction);

	return true;
}
