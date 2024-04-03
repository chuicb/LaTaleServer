#pragma once


#include "Motion.h"
#include "ItemStruct.h"

//////////////////////////////////////////////////////////////////////////
//
//	Skill Information
//
//
//		\\Belos\FileServerShare\998_LDT\SKILL.xls 에 근거한 디자인. 
//				designed by 유명상 팀장님.
//		
//		1. 스킬 베이스 
//			1.1. 목표 
//				- 기본스킬이 가능한 스킬풀 및 스킬 프레임웍.
//				- PC 스킬 관리.
//			1.2. 기간
//				- 2005. 7. 30
//
//		2. 1차 확장 
//			2.1. 목표 : 타임 스케줄링이 필요한 스킬. (쿨타임/버프/디버프)
//			2.2. 기간 : 2005. 8,9월
//
//		3. 2차 확장 
//			3.1. 콤보.


enum SKILL_SPECIAL_TYPE
{
	SST_NULL = 0, SST_AUTO_LOOTING, SST_ITEM_SELL, SST_AUTO_ITEM_USED, SST_NUM
};

class CSkillInfo : public CMotionInfo
{

public:

	// Constructor & Destructor

	CSkillInfo();
	~CSkillInfo(){;}
	
	void Clear();
public:
	// In/Out/Validation Checking Interface 

	bool IsValid();
	int GetUpRequireSkillPoint(int iCurrSkillLv);
	int GetUpRequireStatValue(int iElement, int iCurrSkillLv);
	int GetCoolTime(int iElement, int iCurrSkillLv);

	bool CheckActiveType(ACTIVE_TYPE Type)
	{
		if(m_iActiveType == Type ) return true;
		return false;
	}

public:


	int			m_iSkillID; 

	int			m_iMotionIDForBuckler;
	short		m_iBaseSlv;
	int			m_iMaxSlv;
	int			m_iGetSkillLv;
	int			m_iGetSkillID;

	UINT8		m_iSaveCheck;
	int			m_iUpRequireSkillPoint;
	int			m_iUpRequireSkillPointSlv;
	int			m_iUpRequireSkillPointResult; // m_iUpRequireSkillPoint * m_iUpRequireSkillPointSlv

	USE_REQ		m_UpRequireStatInfo[MAX_SKILL_UP_REQUIRE]; // 스텟 포인트 부여시

	ITEM_POS_KIND	m_RequireItemKind;  // 스킬을 사용시 요구 장착 아이템(전투/패션/펫)
	ACTION_CHECK	m_RequireAction;	// 스킬을 사용시 요구 액션

	// LearnSkill 용
	int				m_iReqCount; // 
	REQUIRE_CMD		m_stReqCmd[MAX_SKILL_LEARN_REQUIRES];	//_Require1_Type~_Requie2_Value2 LearnSkill 용
	CONSUME_ITEM	m_stReqItem;
	int				m_iReqEly;		//_ReueireEly
	UINT8			m_iLearnType;	// 0: 1: 트리를 통해서 습득 가능
	//

	// Passive Skill - Status 용
	int				m_iTotalStatusCnt;
	STATUS_CMD		m_StatusList[MAX_STATUS_PASSIVE_SKILL];

	// Skill Level Up 시 Ely 소모
	int				m_iUpConsumption_Ely;
	int				m_iUpConsumption_SlvEly;

	// 2006.11.23 dhpark 펫 / 아이템 스킬 관련
	int			m_iSpecialSkillType;
	int			m_iToggleCheck;
	int			m_iRequirepet;

}; 