#pragma once

#include "character.h"
#include "LataleGameServerDefines.h"
#include "PC.h"

#include "../LataleGameLogic/Loot.h"
#include "../LataleGameLogic/MOBAI.h"

#include "../LataleMapLoader/SPGOBCoordPhysics.h"
#include "../LataleMapLoader/SPMonsterCoordPhysics.h"
#include "../LataleMapLoader/SPFlyCoordPhysics.h"

class CLootingBag;
class CMOBAI;
class CMOBAIMelee;

class CMonster : public CCharacter
{
public:
	CMonster(void);
	virtual ~CMonster(void);

	void Process(const float& fElapsedTime);		// unit = second

	virtual bool Init(void);

	unsigned int RecalcRespawnPos();		// 리스폰 위치 계산
	unsigned int RecalcCreatePos();			// 2008.11.03 dhpark 몹 생성/배치시 Y좌표를 보정합니다.

	virtual bool GetPosInfo(LT_POSITION* pPosInfo);
	virtual void SetPosInfo(const LT_POSITION& posInfo);

	void SetJumpSpeed(float fSpeed){m_pkCoordPhysics->SetJumpSpeed(fSpeed);}

	bool GetMonsterInfo(MONSTER_INFO* pMonsterInfo);
	bool GetCharStatInfo(STATUS_INFO* /*pStatusInfo*/){return false;}

	virtual void SendSynchPacket(CSessionContext* pSessionContext,const PACKETID& packetID);

	virtual int OnStand();
	virtual int OnWalk();
	virtual int OnStop();
	virtual int OnAttack();
	virtual int OnJump();
	virtual void OnDead(KNOCKBACK_INFO&);					// 죽음 처리
	void OnDestroy();				// NAV_SC_OUTOFSIOGHT 전송
	void OnRespawn();				// NAV_SC_INSIGHT 전송

	virtual int OnAttacked(int iValue);			// 피격시
	virtual int OnKnockBack(int iValue, UINT64 uiAction, KNOCKBACK_INFO& Info);			

	virtual bool IsDead(){return (GetHP() < 1 || m_State == GOB_STATE_DEAD)? true:false;}

	void SetWanderRect(RECT& rect){memcpy(&m_rtWander,&rect,sizeof(RECT));}
	int GetWanderLeft(){return m_rtWander.left;}
	int GetWanderTop(){return m_rtWander.top;}
	int GetWanderRight(){return m_rtWander.right;}
	int GetWanderBottom(){return m_rtWander.bottom;}
	void SetRespawnTime(float fTime){m_fRespawnTime = fTime;}
	float GetRespawnTime(){return m_fRespawnTime;}
	void SetLifeTime(int iLifeTime);
	__time64_t GetLifeTime(){return m_tLifeTime;}

	virtual float GetPosX() {return m_pkCoordPhysics->GetPosX();}
	virtual float GetPosY() {return m_pkCoordPhysics->GetPosY();}

	virtual bool SetAction(UINT64 uiAction, bool bSendPacket = true);
	virtual bool SetAction2(UINT64 uiAction, bool bSendPacket = true); // 2008.11.10 dhpark 몹생성/배치시 사용
	void SendActionPacket(UINT64 uiAction);

	virtual void SetFacing(FACING facing){return m_pkCoordPhysics->SetDirection(facing);}
	virtual FACING GetFacing(){return m_pkCoordPhysics->GetDirection();}
	
	void SetRegionRgn(RECT rcRgn);

	// for Looting
	// 기여도에 관한 부분은 AI와 연관된 부분이므로 디테일 한 기획이 나올때까지 임시 코드.

	void SetLootInfo(CLoot *pLootInfo);
	CLoot *GetLootInfo();
	
	void InitAI(int iType, int iAttackType, MOBAI_INFO* pAIInfo);
	void SetType(int iType)		{ m_iType = iType; }
	int	GetType()				{ return m_iType; }

	// 2007.07.09 dhpark 몹이 죽을때 사용할 소환아이디
	void SetRecallID(UINT32 uiRecallID) { m_uiRecallID = uiRecallID; }
	UINT32 GetRecallID() { return m_uiRecallID; }
	
	bool CheckDropCurrentPos() { return m_bDropCurrPos; }

	CLootingBag *MakeLootingBag(int iItemLootProbRatio, int iFetigueRatio, int iItemRareProbRatio);
	void MakeQuestLootingBag(CPC* pPC);

	void SetAttackSeqIndex(ANIMATION_INDEX eIndex)	{ m_eAttackSeqIndex = eIndex; }
	void SetMOBInfo(MOBInfo* pMobInfo);
	void SetAIState( AI_STATE tAIState) { if( m_pkMOBAI ) m_pkMOBAI->ChangeState(tAIState);}
	virtual void OnRestorePos();

	MOBID m_iMobTypeID;

	// 2007.12.21 dhpark 싱크맵에서 제거한 후 인지 여부(OnDestroy())
	bool IsDestroy() { return m_bDestroy; }
    void SetDestroy() { m_bDestroy = true; }

    void SetInsight(int nInsight)   { m_nInsight = nInsight; }

	CMOBAI* GetMobAI()	{ return m_pkMOBAI; }

	void SetOwner(CCharacter* pChar)		
	{ 
		if(!pChar) return;
		GetLocalID(pChar->GetGUID(), m_OwnerClassID, m_OwnerID);
	}

	INSTANCE_ID GetOwnerID() {return m_OwnerID;}
	CLASS_ID	GetOwnerClassID() {return m_OwnerClassID;}
	bool		IsPCOwner()		{if(m_OwnerClassID == CLASS_ID_AVATAR) return true; return false;}

private:
	INSTANCE_ID	m_OwnerID;
	CLASS_ID	m_OwnerClassID;

	RECT	m_rtWander;				// 배회 영역
	float	m_fRespawnTime;
	bool	m_bRespawnWait;
	ANIMATION_INDEX m_eAttackSeqIndex;

	UINT	m_uiTargetID;			// 타겟 ID
	CMOBAI* m_pkMOBAI;
	
	float	m_fDeadDelayTime;
	float	m_fAccumulateProcessTime;
	
	RECT	m_rcRegionRgn;

	// 루팅 관련
	CLoot*	m_pLootInfo;
	
	int		m_iType;

	bool	m_bDropCurrPos;

	// 2007.07.09 dhpark 몹이 죽을때 사용할 소환아이디
	UINT32	m_uiRecallID;

	// 2007.12.21 dhpark 싱크맵에서 제거한 후 인지 여부(OnDestroy())
	bool	m_bDestroy;

	//2008.5.21 chenhao 션쩌밍膠굳밖꿎뚤蹶鑒좆
	int     m_nInsight;

	// 2008.09.02 dhpark 항상 Process()를 돌아야하는 몹인지 여부
	// bool	m_bAlwaysActive;

	// 수명
	__time64_t m_tLifeTime;

};

