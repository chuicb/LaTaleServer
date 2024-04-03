#pragma once

#include <hash_map>
#include "PacketID.h"
#include "DataStructure.h"
#include "BaseInfoManager.h"


class CODBC4GameDB;

typedef int EFFECT_ID;
typedef int BUFF_ID;

enum EFFECT_TYPE 
{
	EFFECT_TYPE_NON,
	EFFECT_TYPE_AP,
	EFFECT_TYPE_MP,
	EFFECT_TYPE_STATUS,
	EFFECT_TYPE_EVENT,
	EFFECT_TYPE_TRIGGER,
	EFFECT_TYPE_SKILL,
	EFFECT_TYPE_HEAL,
	EFFECT_TYPE_DAMAGE,
	EFFECT_TYPE_AURA,
	EFFECT_TYPE_MOB,
	EFFECT_TYPE_MAX,
};

typedef int EFFECT_SUB_TYPE;
#define MAX_EFFECT_PARAM 9

enum EFFECT_KIND
{
	EFFECT_KIND_INSTANT = 1,	// 인스턴스형
	EFFECT_KIND_KEEP,			// 유지형
};

// 시스템에서 정한 최대 이팩트 수

#define MAX_EFFECT 4
#define MAX_EFFECT_REQUIRE 2

typedef struct _ITEM_POS_KIND
{
	int EquipType;
	int EquipKind;
} ITEM_POS_KIND, *PITEM_POS_KIND;

typedef struct _ACTION_CHECK
{
	int Stand; // 1: 스탠드 체크
	__int64 Other;
} ACTION_CHECK;

#define MAX_EFFECT_NAME 50

class CEffectInfo
{
public:
	CEffectInfo()	;
	~CEffectInfo(){;}


	typedef struct _BUFF
	{
		int iBuffID; //"Buff_ID",
		int iBuffLv; //"Buff_Lv",
		int iBuffELv;//"Buff_Slv",
	}BUFF, *PBUFF;

	EFFECT_ID				m_EffectID;				//"ID",	// 번호
	TCHAR					m_szName[MAX_EFFECT_NAME + 1];
	int						m_iAttackType;

	BUFF					m_ApplyBuff;					//적용용 "_BuffID",//"_BuffLv",//"_BuffElv",	
	BUFF					m_CheckBuff;					//적용용 "_BuffID",//"_BuffLv",//"_BuffElv",	

	EFFECT_KIND				m_Type;					//"_EffectType",	
	int						m_iApplyTime;			//"_ApplyTime",					// 적용 시간
	int						m_iApplyTimeElv;		//"_ApplyTimeElv",				// 적용 시간 factor

	ITEM_POS_KIND			m_RequireItemKind;
	ACTION_CHECK			m_RequireAction;

	ITEM_POS_KIND			m_EnableItemKind;
	ACTION_CHECK			m_EnableAction;

	EFFECT_TYPE				m_EffectType;			//"_StatusEffect",	
	EFFECT_SUB_TYPE			m_EffectSubType;		//"_StatusEffectType",	
	float					m_fEffectValueFactor;
	
	int						m_iEffectParam[MAX_EFFECT_PARAM];	//"EffectParameter1"~"EffectParameter6"	
	int						m_iEffectDelayTime;			//"_EffectDelayTime",	,	// Period time(반복 간격)
	int						m_iEffectDelayTimeElv;		//"_EffectDelayTimeElv"		// Effect Level (계산 factor)
	int						m_iEffectStartDelayTime;
	
	int						m_bKeep;					//"_SaveCheck",	
	int						m_bRestoration;				//"_EffectValueType" // 이팩트가 끝낫을때 값을 환원할지 말지를 결정하는 변수

	// Require
	int						m_iTotRequireStatInfo; // USE_REQ중 유효총갯수
	USE_REQ					m_UseRequireStatInfo[MAX_EFFECT_REQUIRE];

	int						m_iSuccProb;
	int						m_iSuccProbElv;	// 렙별 보정치

	int						m_iAuraEffect;
	CEventCheck				m_EventCheck;

	void Debug();
	void Clear();
	bool CheckRequireAction(UINT64 uiCurrAction);
	bool CheckEnableAction(UINT64 uiCurrAction);
	
};


typedef hash_map<EFFECT_ID,CEffectInfo> EFFECT_INFO_LIST;
typedef EFFECT_INFO_LIST::iterator EFFECT_INFO_ITR;

class CEffectManager: public CBaseInfoManager
{

public:
	
	CEffectManager(){;}
	virtual ~CEffectManager();

	void Clear(){;}
	bool Init();
	void Test();
	void Debug();

	CEffectInfo *GetInfo(EFFECT_ID iEffectID)
	{
		EFFECT_INFO_ITR pos = m_EffectList.find(iEffectID);

		if(pos != m_EffectList.end())
			return (CEffectInfo *)&((*pos).second);
		return NULL;
	}

	CEventCheck* GetValidEventCheck(int iTypeID);

	bool CheckValidEffect(int iEffectID);

	CEffectInfo * GetEffectInfo(int iEffectID);
	// DB -> LDT 로드로 변경됨에 의하여 코드 정리할 가능성 매우 높음.
	//bool LoadData(CODBC4GameDB *pGameDB);
	bool SetData(CEffectInfo &Data);

	EFFECT_INFO_LIST m_EffectList;
	unsigned short m_iTotalCount; 
	bool m_bError ; // 0: 성공 1: Not Available

private:
	static CEffectManager* m_pInstance;

	CEffectManager(const CEffectManager&);					// 복사본 생성 방지
	CEffectManager& operator=(const CEffectManager&);			// 대입에 의한 생성 방지

public:
	static CEffectManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CEffectManager;
		}
		return m_pInstance;
	}
};

#define GetEffectManager() (CEffectManager::GetInstance())




