#pragma once

#include <hash_map>

#include "ItemStruct.h"
#include "CommandManager.h"

#define MAX_ITEM_MIX_REQUIRES		4
#define MAX_ITEM_MIX_MATERIALS		5
#define MAX_ITEM_MIX_LV				40


class CItemMixInfo
{
private:
public:

	CItemMixInfo();
	~CItemMixInfo();

	bool IsValid();
	bool IsValidMaterialItem(ITEMID iItemID, UINT8 iItemCount, UINT8 iItemRare);
	void Init();
	void SetProbAcc(int i);
public:
	int				m_iMixID;
	ITEM			m_stSuccItem;				//성공시 _Result
	ITEM			m_stFailItem;				//실패시 _When_Fails

	int				m_iSkillID;					//_Skill
	UINT8			m_iMixBaseLv;					//

	MATERIAL_ITEM	m_MaterialItem[MAX_ITEM_MIX_MATERIALS];

	int				m_iReqCount;
	REQUIRE_CMD		m_ReqCmd[MAX_ITEM_MIX_REQUIRES];	//_Require1_Type~_Requie2_Value2

	int				m_ProbItemRare[MAX_ITEM_RARE][PROBABILITY_MAX]; //_Rare_Probability1 ~ _Rare_Probability5

	int				m_iMaxOptPoint;			//_Opt_Min
	int				m_iMinOptPoint;			//_Opt_Max

	int				m_iProbMod;		//_Success_Probability : 성공확율 보정값

	int				m_iSuccessMinExp;		//_Updex_Success_Min : 성공시
	int				m_iSuccessMaxExp;		//_Updex_Success_Max
	int				m_iFailMinExp;		//_Updex_Fail_Min : 실패시
	int				m_iFailMaxExp;		//_Updex_Fail_Max

	int				GetSuccExp(UINT8 iLv);//{ return GetRandom(m_iSuccessMaxExp - m_iSuccessMinExp+1) + m_iSuccessMinExp; }
	int				GetFailExp(UINT8 iLv);//{ return GetRandom(m_iFailMaxExp - m_iFailMinExp+1)+ m_iFailMinExp; }
	int				GetOptPoint(UINT8 iOptProb, UINT8 iLv) ;//{ return GetRandom(m_iMaxOptPoint + iOptProb * iLv * 0.1 - m_iMinOptPoint + iOptProb * iLv * 0.1 + 1) + m_iMinOptPoint; }
	UINT8			GetItemRare(UINT8 iItemRareProbRatio, UINT8 iLv, UINT8 iMaxRare);

	// 2007.10.11 dhpark 성공확률 계산 공식변경요청에 의해서 추가(유명상)
	int				m_iSuccessProbabilityMin;		//"_Success_Probability_Min",
	int				m_iSuccessProbabilityMax;		//"_Success_Probability_Max",
	int				m_iSuccessProbabilityRevision;	//"_Success_Probability_Revision",

	
};

typedef struct _ITEM_MIX_EXP
{
	int	iMinExp;	// 레벨 시작 경험치.
	int	iMaxExp; // 렙벨 누적 경험치.
} ITEM_MIX_EXP;

class CItemMixInfoManager
{

public:
	CItemMixInfoManager();
	~CItemMixInfoManager();

public:	
	void Clear();
	bool Init();
	CItemMixInfo* GetInfo(int iMixID);
	bool SetData(CItemMixInfo *pMixInfo);
	bool LoadItemMix(TCHAR* pszDescriptor);
	bool LoadMixExp(TCHAR* pszDescriptor);

	// 조합테이블
	typedef hash_map<int, CItemMixInfo* > ITEMMIX_INFO_LIST;
	ITEMMIX_INFO_LIST	m_ItemMixInfoList;

	// 조합 경험치 테이블
	ITEM_MIX_EXP	m_ExpPool[MAX_ITEM_MIX_LV];	

	bool		SetExpData(UINT8 iLv, ITEM_MIX_EXP &tExpInfo);
	int			GetMinExp(UINT8 iLv)	{ return m_ExpPool[iLv-1].iMinExp;}
	int			GetMaxExp(UINT8 iLv)	{ return m_ExpPool[iLv-1].iMaxExp;}
	int			GetLimitExp()			{ return m_ExpPool[MAX_ITEM_MIX_LV-1].iMaxExp - 1; }
	bool		IsValidExp(UINT8 iLv, int iCurExp) ;

private:
	static CItemMixInfoManager* m_pInstance;

	CItemMixInfoManager(const CItemMixInfoManager&);					// 복사본 생성 방지
	CItemMixInfoManager& operator=(const CItemMixInfoManager&);			// 대입에 의한 생성 방지

public:
	static CItemMixInfoManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CItemMixInfoManager;
		}
		return m_pInstance;
	}
};
#define GetItemMixManager()	(CItemMixInfoManager::GetInstance())