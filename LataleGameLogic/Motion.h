#pragma once

#include "CommandManager.h"
#include "DataStructure.h"
#include "EffectManager.h"

//////////////////////////////////////////////////////////////////////////
//
//	Skill Information
//

enum ACTIVE_TYPE
{
	ACTIVE_NULL,
	ACTIVE_NOW = 1,
	ACTIVE_TOGGLE,
	ACTIVE_PASSIVE,
};

#define MAX_SKILL_LEARN_REQUIRES 8
#define MAX_SKILL_UP_REQUIRE	2
#define MAX_SKILL_USE_REQUIRE	2
#define MAX_SKILL_CONSUME_STAT  2
#define MAX_SKILL_EFFECT_REPEAT	4	
#define MAX_SKILL_SELF_EFFECT	4
#define MAX_SKILL_TARGET_EFFECT 4
#define MAX_SKILL_COOLTIME_INFO	2
#define MAX_SKILL_MOTION_INFO	2
#define SKILL_NAME_LEN			32
#define MOTION_INFO_FILE_LEN	32

#define __USE_NEW_MOTION 

#define MAX_STATUS_PASSIVE_SKILL		4

typedef struct _COMBO_INFO
{
	bool		bComboCheck;
	int			iComboID;
	int			iComboTimeDelay;
	int			iComboTime;
	int			iComboApplyID;
	DWORD		iAllowStart;
	DWORD		iAllowEnd;
}COMBO_INFO, *PCOMBOINFO;


class CMotionInfo
{
public:
	CMotionInfo();
	~CMotionInfo(){;}

	virtual void Clear();
	bool IsValid();

	// member
	int			m_iMotionID; 
	char		m_strName[SKILL_NAME_LEN+1];
	ACTIVE_TYPE	m_iActiveType;

	// Require
	int			m_iTotRequireStatInfo; // USE_REQ중 유효총갯수
	USE_REQ		m_UseRequireStatInfo[MAX_SKILL_USE_REQUIRE];

	// about cool time
	int				m_iCoolTimeID;
	COOL_TIME		m_CoolTimeInfo[MAX_SKILL_COOLTIME_INFO];

	int				m_iConsumptionStatInfoCount;
	CONSUME_STAT	m_ConsumptionStatInfo[MAX_SKILL_CONSUME_STAT];
	int				m_iRequireCheckTime;

	bool			m_bBuffCheck; // true:모든 버프 중복 체크 false: 버프체크 스킵

	// 반복횟수 및 딜레이

	bool			m_bLoop;
	int				m_iEffectStartDelay;
	typedef struct _MOTION_EFFECT
	{
		int iDelay;
		int iSelfEffectID;
		int iTargetEffectID;

	} MOTION_EFFECT, *PMOTION_EFFECT;

	int				m_iTotalEffectInfo;
	MOTION_EFFECT   m_EffectInfo[MAX_SKILL_EFFECT_REPEAT];

	int				m_iTotalSelfEffect;
	int				m_SelfEffectList[MAX_SKILL_SELF_EFFECT]; //지우기 위해 필요함

	TARGET_INFO		m_TargetInfo;

	MOVE_INFO		m_MoveInfo;

	// about combo
	COMBO_INFO m_ComboInfo;
	//bool		m_bComboCheck;
	//int			m_iComboID;
	//int			m_iComboTimeDelay;
	//int			m_iComboTime;
	//int			m_iComboApplyID;


};