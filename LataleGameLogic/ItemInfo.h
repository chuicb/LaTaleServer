#pragma once

#include <hash_map>
#include "PacketID.h"
#include "ItemStruct.h"
#include "EffectManager.h"
#include "BaseInfoManager.h"

///////////////////////////////////////////////////////////////////////////////
//
//  아이템 정의
//

#define MAX_SET_ITEM_COUNT 12
#define MIN_SET_ITEM_COUNT 2
#define ITEM_SET_ARRAY_COUNT 11 
#define MAX_ITEM_STACK_LIMIT 99		



// 아이템 개별정보
class CItemInfo  
{
public:
	CItemInfo();
	~CItemInfo(){;}

	ITEMID			m_iItemID;			// 번호

	int				m_iLevel;			// 
	char			m_strItemName[MAX_ITEM_NAME+1];

	INT64			m_iPrice;	// 게임머니의 시세
	INT64			m_iCash;	// cash 시세

	UINT8			m_iRare;
	UINT8			m_iStackCount;	// 스텍커블 .

	int				m_iCoolTimeID;
	COOL_TIME		m_CoolTimeInfo[MAX_ITEM_COOLTIME_INFO];

	/** 아이템 npc 거래/교환/버리기 등의 이동및 소멸에 관한 제약 사항 <br> */
	bool			m_bAvailables[ITEM_AVAILABLE_MAX];
	bool			m_bSerial;		// 시리얼 남김 여부.
	bool			m_bLog;			// 로그를 남김 여부.
	bool			m_bCash;		// 캐쉬 여부

	bool			m_bSpecialBasicFigure;

	// 루팅혹은 아이템 해제시 이용될 인벤토리 컨테이너 타입.
	CONTAINER_TYPE		m_InventoryType;
	ITEM_USE_TYPE		m_UseType;			// 아이템의 기능성 타입 // 내부적으로만 사용

	ITEM_KIND			m_Kind;

	int					m_iOptType;
	int					m_iOptClass;
	int					m_iMinOptPoint;
	int					m_iMaxOptPoint;

	UINT8				m_iTimeType;
	UINT32				m_iLifeTime;

	// 효과발현되기 위한 카테고리와 예약슬랏 위치
	ITEM_TYPE			m_Type;				// ITEM.LDT::타입
	UINT32				m_SubType;			// ITEM.LDT::서브타입

	CONTAINER_TYPE		m_EffectContainer;			// 발동 컨테이너
	EFFECT_POSITION		m_EffectPos[MAX_USE_POS];	// 장비/패션/팻의 패션/팻/

	//세트효과 정보
	int					m_iSetID;				// 공통세트
	//SET_STATUS			m_stSetStatus[ITEM_SET_ARRAY_COUNT]; //개별세트 ( 배열 첨자 : 세트카운트-2 )

	// 2006.11.14 dhpark 펫 경험치
	int					m_iLimitExp;	// 한번에 획득할수있는 최대 경험치
	INT64				m_iMaxExp;	// 최대 경험치(100%)

	// 2006.11.23 dhpark 아이템스킬
	int					m_iTotalCnt_ItemSkill;
	ITEM_SKILL			m_arrItemSkill[MAX_ITEM_SKILL];

	// 2007.11.26 dhpark PVP서버에서 아이템사용가능여부
	UINT8				m_byPVPUse;

	// 마일리지 올릴때
	int					m_iMileage;

	short				m_iItemLv;
	int					m_iAuctionCategory;
	UINT8				m_iQuality;
	UINT32				m_uiItemPublicFlag;

	//	角뤠灌일녘膠 侊價츰 2008－11－12
	UINT8				m_uIsOldPet;

	UINT8				m_iWeddingItem;

////////////////////////////////////////////////////////////////////////////////////////////////////
//{
	// 스탯 변경 (지속성) : CStatus value에 대한 변경 초래함

	int			m_iTotalStatusCnt;
	STATUS_CMD m_StatusList[MAX_ITEM_STATUS];

	int			m_iTotalRequireCnt;
	REQUIRE_CMD m_RequireList[MAX_ITEM_REQUIRES];

	// 효과(사용/발동 효과)
	bool m_bBuffCheck; // true:모든 버프 중복 체크 false: 버프체크 스킵
	int m_iTotalEffect;
	int m_EffectList[MAX_ITEM_EFFECTS];

	CEventCheck			m_EventCheck;
//}
////////////////////////////////////////////////////////////////////////////////////////////////////

	
	int m_WeaponMotionID[WEAPON_SET_MAX];
	bool MakeInfo(ITEM_DATA &tItemInfo);
	bool SetInfo(ITEM_INFO *pItemDBInfo);
	void Debug();
	int GetOptPoint() { return GetRandom(m_iMaxOptPoint - m_iMinOptPoint + 1) + m_iMinOptPoint; }

	UINT8			GetStackMax()				{ return (UINT8) m_iStackCount;		}
	UINT8			GetEffectContainer()		{ return (UINT8) m_EffectContainer;	}
	UINT8			GetPosID(int i, int j)		{ return (UINT8) m_EffectPos[i].iPart[j];}
	bool			ValidEffectPos(UINT8 iSlot)	
	{
		for(UINT8 i=0; MAX_USE_POS >i;++i)
		{
			if(m_EffectPos[i].iPart[0] == iSlot) return true;
		}
		return false;
	}

	int	 GetLevel()						{ return m_iLevel ; }
	bool IsValid(); // 유효성 검사
	bool CheckAvailable(ITEM_AVAILABLE eAvailable);
	bool CheckSellToCashShop();
	bool CheckAuction();
	bool CheckBackPrice();
	int FindItemSkill(int iSkillID);
	// 2007.11.26 dhpark PVP서버에서 아이템사용가능여부
	bool CheckPVPUse() { return (0 != m_byPVPUse); }
};

//////////////////////////////////////////////////////////////////////////
// 
//	ItemInfo 의 집합 관리 클래스.
//	Singleton 적용.
//

#define MAX_ITEM_OPT_KIND		50  // 최대 옵션 분류 
#define MAX_OPT_GROUP_LIST		20	// 분류당 20개로 랜덤을 굴린다
#define MAX_OPT_GROUP_INFO_LIST	(MAX_ITEM_OPT_KIND * MAX_OPT_GROUP_LIST) // 최대경우의 수
#define MAX_OPT_PER_GROUP		10

typedef struct _OPT_PROB
{
	int iOptID;
	int iProb;
	int iAccProb;
}OPT_PROB, *POPT_PROB;

#define MAX_OPT_NAME 50
typedef struct _OPT_INFO
{
	short iOptID;
	TCHAR szOptName[MAX_OPT_NAME];
	int iMode;			//_Application_Type 편집혹은 추가 모드 
	int iOptGroup;		//_OptionGroup
	int iOptLv;			//_OptionLevel
	int Type;
	int SubType;
	short iBaseMin;
	short iBaseMax;
	int iEnchMin;// 
	int iEnchMax;

}OPT_INFO, *POPT_INFO;


typedef struct _SET_EFFECT
{
	UINT8	iKind;//_OptionType1 : false: Status true: Effect
	int		iTypeID;//_OptionID1 
	int		iValue;	//_OptionValue1
	_SET_EFFECT()
	{
		iKind = false;
		iTypeID = 0;
		iValue	= 0;
	}
} SET_EFFECT, *PSET_EFFECT;

typedef struct _ITEM_SET
{
	int			iSetID;	//_SetID
	//_SetName
	SET_EFFECT	stSetEffect[ITEM_SET_ARRAY_COUNT];//_OptionType1 ~ _OptionValue11 // 배열 첨자 : 세트카운트-2 
	INT8		iMaxSetCount;	// _MaxCount
	SET_EFFECT	stFullSetEffect[MAX_ITEM_STATUS];//_MaxType1 ~ _Maxvalue4 // 
} ITEM_SET, *PITEM_SET;

typedef hash_map<ITEMID, CItemInfo*> ITEM_INFO_LIST;
typedef ITEM_INFO_LIST::iterator ITEM_INFO_ITR;

typedef hash_map<int, ITEM_SET*> ITEM_SET_LIST;
typedef ITEM_SET_LIST::iterator ITEM_SET_ITR;

typedef hash_map<short, OPT_INFO*> ITEM_OPT_INFO_LIST;
typedef ITEM_OPT_INFO_LIST::iterator ITEM_OPT_INFO_ITR;

typedef struct _OPT_KIND_GROUP_LIST
{
	int iTotalGroup; 
	int	KindGroupList[MAX_OPT_GROUP_LIST];	
}OPT_KIND_GROUP_LIST, *POPT_KIND_GROUP_LIST;


typedef struct _OPT_GROUP_INFO
{
	int iTotalOptProb; // 0 ~ MAX_OPT_PER_GROUP
	OPT_PROB	OptProbList[MAX_OPT_PER_GROUP];

}OPT_GROUP_INFO, *POPT_GROUP_INFO;

class CItemInfoManager : public CBaseInfoManager
{
public:
	CItemInfoManager(){;};
	~CItemInfoManager();

	void Clear(){;}
	bool Init();
	void Debug();
	void Reset();

	// Item Info Section
	CItemInfo*	GetInfo(ITEMID iItemID);
	bool		IsValidItem(ITEMID iItemID);
	bool		SetData(ITEM_INFO &ItemData);
	bool		LoadItemSetInfoList(TCHAR* pszDescriptor);
	bool		LoadItemSetStatus(TCHAR* pszDescriptor);
	CEventCheck* GetValidEventCheck(int iTypeID);

	// Item Option
	bool		SetOptData(OPT_INFO *pOptData);
	bool		SetOptKindGroupList(int iOptKind, int iTotal, int *GroupIDs);
	bool		SetOptGroupInfoList(int iGroupID, int iTotal, OPT_PROB *OptProbs);
	
	int				GetOptGroupID(int iOptKind, int iOptCount ,int ResultGroupID[]);
	OPT_GROUP_INFO*	GetOptGroupInfo(int iGroupID);
	short			GetOptValue(short iOptID);
	OPT_INFO*		GetOptInfo(short iOptID);

	// Set Info
	ITEM_SET*		GetSetInfo(int iSetID);

public:
	// 옵션 결정 팩터 정보
	OPT_KIND_GROUP_LIST	m_OptKindGroupList[MAX_ITEM_OPT_KIND+1];
	OPT_GROUP_INFO		m_OptGroupInfoList[MAX_OPT_GROUP_INFO_LIST+1];

	// 기본 아이템 풀정보리스트
	ITEM_INFO_LIST			m_ItemInfoList;

	// 공통세트
	ITEM_SET_LIST			m_ItemSetList;

	// Option  정보 List
	ITEM_OPT_INFO_LIST	m_ItemOptInfoList;

public:
	static CItemInfoManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CItemInfoManager;
		}
		return m_pInstance;
	}

private:
	static CItemInfoManager* m_pInstance;

	CItemInfoManager(const CItemInfoManager&);					// 복사본 생성 방지
	CItemInfoManager& operator=(const CItemInfoManager&);		// 대입에 의한 생성 방지

};


#define GetItemInfoManager()	(CItemInfoManager::GetInstance())



