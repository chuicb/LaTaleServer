#pragma once

#include "MemoryPoolEx.h"
#include "MOBAI.h"
#include "EffectManager.h"
class CCharacter;

//#include <hash_set>
#include <map>
#include <hash_map>
using namespace stdext;

#define MAX_MOB					1000			// MOB 정보 최대값
#define MAX_MOB_ARRANGE_INFO	10000		// MOB 배치 정보 최대값

#define MAX_MOB_ARRANGED		5000	// 맵상 배치 가능 최대 MOB 수

// tblsMOBInfo (MOB 생성시 사용되는 기본 스탯 정보)
typedef struct _MOBInfo
{
	INT32 classID;			// CLASS_ID_MONSTER_*
	UINT32 mobID;			// MOB ID
	int iTargetType;

	int iMOD_BaseMHP;;
	int iMOD_BaseMSP;
	int iBase_Atk;
	int iBase_Def;
	int iBase_Ele;
	int iBase_Luk;
	int iBase_Guard;
	int iBase_Atk_Min_Dam;
	int iBase_Atk_Max_Dam;
	int iBase_Ele_Min_Dam;
	int iBase_Ele_Max_Dam;
	int iBase_Speed_X;
	int iBase_Speed_Y;
	int iBase_Water;
	int iBase_Wind;
	int iBase_Fire;
	int iBase_Earth;
	int iBASE_DAMAGE_ABSOLUTE;
	int iBASE_REDUCE_DAMAGE_ABSOLUTE;
	int iBASE_DEF_PENETRATION;
	int iBASE_ELE_PENETRATION;
	int iBASE_JUMP_ATK;
	int iBASE_NORMAL;
	int iBASE_HEAVY;
	int iBASE_CRITICAL_DAMAGE;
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
	int iWATER_DAM;
	int iWIND_DAM;
	int iFIRE_DAM;
	int iEARTH_DAM;
	int iPHY_IMMUNE;
	int iELE_IMMUNE;
	int iWATER_IMMUNE;
	int iWIND_IMMUNE;
	int iFIRE_IMMUNE;
	int iEARTH_IMMUNE;
	int iBASE_DROP_SPEED_NOW;
	int iBASE_DROP_SPEED_MAX;
	int iTotalEffect;
	int iEffectID[MAX_EFFECT];
	UINT32 uiRecallID;
	bool bDropCurrPos; // true : 자기위치 false : pc 위치
	int iActive; // 2008.09.09 dhpark 브로드캐스트 여부와 무관하게 항상 Process()를 실행할지 여부
	int iLifeTime; // 2008.09.25 rowid PC에 의한 몹소환시 살아있는 시간

	INT16	lv;
	short	dummy1;
	TCHAR	name[LEN_NAME+1];		// MOB name
	TCHAR	dummy2[3];

}MOBInfo,*PMOBInfo;

typedef struct _MOBArrangeInfo
{
	MAPID	stageID;
	MAPID	mapGroupID;			// 맵그룹 ID
	MAPID	mapID;				// 맵 ID
	RECT	rtRegion;			// 배회 영역
	MOBID	mobID;				// 생성될 몹
	INT16	nCount;				// 해당 영역에 생성될 몹수
	INT32	nRespawnTime;		// 리스폰 시간(ms단위)

}MOBArrangeInfo,*PMOBArrangeInfo;

typedef struct _MOBLootingInfo
{
	UINT32	mobID;	
	INT32	exp;
	INT32	ely_probability;
	INT32	ely_min;
	INT32	ely_max;
}MOBLootingInfo,*PMOBLootingInfo;

struct MOBAI_TABLE
{
	UINT32 uiClassID;			// MOB_ACTION::ITEM_ID (몹ID)
	
	int iType;					// MOB_ACTION::_Type (일반,비행,고정,트랩1,트랩2)(tinyint)
	int iAttackType;			// MOB_ACTION::_AttackType  (비전투 상태시 주위 스캔 여부)(yn)
	int iAttackID;				// MOB_ACTION::_AttackID ( 몹의 공격 AI Pattern)

	MOBAI_INFO AIInfo;
};

#define MAX_ITEMSET_DECISION 20
typedef struct _DECISION_ITEMSET
{
	int iDecisionID;
	int iDecisionSet[MAX_ITEMSET_DECISION];
	int iCount;
} DECISION_ITEMSET, *PDECISION_ITEMSET;

class CMonster;
class CLoot;

typedef hash_map<UINT32, MOBInfo*> MAPMOBBASE; 

class CMobManager2
{
public:
	CMobManager2(void);
	virtual ~CMobManager2(void);

	bool Init();								// MOB 정보 & 배치 정보 목록 질의
	MOBInfo* GetMOBInfo(UINT32 mobID);			// 특정 MOB에 대한 정보 

	// 2007.05.27 dhpark 인던/스테이지아이디별로 동적으로 배치가 가능하도록 수정. 0xFFFFFFFF이면 전체 스테이지 배치
	int ArrangeMOB(UINT32 uiIndunID=0, UINT32 uiStageID=0xFFFFFFFF);							// Init()에서 Load된 MOB 배치 정보를 사용하여 맵상에 MOB를 배치
	bool SetLootInfo(CLoot *pLootInfo);
	bool SetDecisionInfo(int i, DECISION_ITEMSET* pDecisionInfo);


	void Process(const float& fElapsedTime);

	CMonster* New();
	void Delete(CMonster* pMOB);
	void DeleteMob(UINT32 uiIndunID);
	CMonster* Find(UINT32 instanceID);

	//bool ExecuteCheatCommand(TCHAR* pszCommand);

	typedef std::map<UINT32, CLoot *>	MAPMOBLOOT; // MOB Looting
	typedef std::map<UINT32, DECISION_ITEMSET*>	ITEMSET_DECISION_LIST; // Looting 아이템 세트 결정

	// for Loot
	MAPMOBLOOT & GetMobLootInfo()	{ return m_mapLootInfoList;}
	DECISION_ITEMSET* GetDecisionInfo(int iDecisionOrder,int iDecisionID) 
	{ 
		if(iDecisionOrder > 1 || iDecisionOrder < 0) return 0;
		ITEMSET_DECISION_LIST::iterator pos = m_mapDecisionItemSet[iDecisionOrder].find(iDecisionID);
		if(pos != m_mapDecisionItemSet[iDecisionOrder].end()) return (DECISION_ITEMSET*)((*pos).second);
		return NULL;
	};

	//
	MOBAI_TABLE* GetMOBAITable(unsigned int uiClassID);
	MOBAI_ATTACK_INFO* GetMOBAIAttackInfo(int iID);

	int GetCount(){return (int)m_mapMOBList.size();}

	bool RecallMOB(UINT32 uiMobID, CCharacter* pChar);
#if 0
	// remove by zjp 2008-12-30
	bool CreateMOB(UINT32 uiMobID, float fRespawnTime, UINT32 uiStageID, UINT32 uiMapGroupID, float fPosX, float fPosY, UINT32 uiIndunID);
#endif
	// add by zjp 2008-12-30
	CMonster* CreateMOB(UINT32 uiMobID, float fRespawnTime, UINT32 uiStageID, UINT32 uiMapGroupID, float fPosX, float fPosY, UINT32 uiIndunID, FACING eFacing = FACING_LEFT);

	MAPMOBBASE m_hmMOBInfoList;

	bool LoadMOBBase(TCHAR* pszDescripter);						// RES_FNAME_LDT_MOBBASE

	///add by chenhao 警속뇰랙뚠죗
	bool MoveMob2ActiveLst(UINT32 instanceID);
	bool ReMoveMobFromActiveLst(UINT32 instanceID);

private:

//	UINT32 GetNextID(){	return ::InterlockedIncrement((LPLONG)&m_uiNextID);	}

//	UINT32 m_uiNextID;


	int m_iMOBAITableCount;
	MOBAI_TABLE* m_pkMOBAITableList;			// MOBAI
	std::map< int, MOBAI_ATTACK_INFO > m_vMOBAIAttackList;
	
	
	MAPMOBLOOT m_mapLootInfoList;
	ITEMSET_DECISION_LIST m_mapDecisionItemSet[2];

	int m_nMOBArrangeInfoCount;
    MOBArrangeInfo * m_pMOBArrangeInfoList;		// MOB 배치 정보 목록

	CMemoryPoolEx<CMonster,MAX_MOB_ARRANGED>	m_pMOBList;

	typedef std::map<UINT32,CMonster*>  MAPMOBLIST;
	MAPMOBLIST m_mapMOBList;

	///밍膠뇰랙뚠죗 modify by chenhao 08.5.20
	typedef std::map<UINT32,CMonster*>  MAPMOBLIST;
	MAPMOBLIST m_mapActiveMOBList;

	CLockObject m_LockObject;

	static CMobManager2* m_pInstance;

	CMobManager2(const CMobManager2&);					// 복사본 생성 방지
	CMobManager2& operator=(const CMobManager2&);		// 대입에 의한 생성 방지

public:
	static CMobManager2* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CMobManager2;
		}
		return m_pInstance;
	}

};

#define GetMobManager2() (CMobManager2::GetInstance())


