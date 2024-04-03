#pragma once

#include "PacketID.h"
#include "CommandManager.h"
#include "DataStructure.h"
#include <list>

using namespace std;

#define MAX_ITEM_STACK_LIMIT	99		
#define MAX_ITEM_RARE			5
#define MAX_LOOTING_ITEM_SET	20
#define MAX_ITEM_COOLTIME_INFO	2

enum WEAPON_SET
{
	WEAPON_SET_WEAPON,
	WEAPON_SET_BUCKLER,
	WEAPON_SET_MAX
};


//enum ITEM_CREATE_TYPE
//{
//	ITEM_CREATE_TYPE_NULL,
//	ITEM_CREATE_TYPE_BASIC,
//	ITEM_CREATE_TYPE_LOOTING,   // 루팅
//	ITEM_CREATE_TYPE_BUY_GMONEY,// 겜내 상점 혹은 외부상점.
//	ITEM_CREATE_TYPE_QUEST,
//	ITEM_CREATE_TYPE_OP,
//	//ITEM_CREATE_TYPE_DIVIDE,   // 아이템 나누기
//	ITEM_CREATE_TYPE_GIFT,   // 아이템 나누기
//	ITEM_CREATE_TYPE_LOTTERY,   // 아이템뽑기
//	ITEM_CREATE_TYPE_NPCREWARD,
//	ITEM_CREATE_TYPE_MIX,
//	ITEM_CREATE_TYPE_TOTAL=31, // 31 이상 넘어갈수 없다.
//};

//////////////////////////////////////////////////////////////////////////
// 
//
//	For Item Info Define 
//
//

#define	MAX_ITEM_DESC		60
#define MAX_USE_POS			3
#define MAX_ITEM_SKILL		4

// DB 
// 기획/프로그램팀이 공유하는 아이디.. (
typedef int ITEM_KIND ;
//enum ITEM_KIND
//{
//	// 예제임.
//	WEAPON_SHORT_SWORD=21,
//
//};
enum ITEM_TYPE
{
	ITEM_TYPE_NULL,
	ITEM_TYPE_FIGURE,
	ITEM_TYPE_CONSUME,
	ITEM_TYPE_ETC,
	ITEM_TYPE_EVENT,
	ITEM_TYPE_PET,
	ITEM_TYPE_HOUSING, 
	ITEM_TYPE_MAX,
	
};

#define ITEM_SUB_TYPE_MAX 10



// 서버에서 사용하는 기능성 분류
// 실제의 행동 패턴은 모두 이걸로 구분한다. 
// 맵핑요구됨.

enum ITEM_USE_TYPE
{
	ITEM_USE_NULL,
	ITEM_USE_EQUIP,           
	ITEM_USE_CONSUME_DESTROY, // 소모품 : 사용하면 아이템 자체가 사라지는 형.
	ITEM_USE_CONSUME_KEEPING, // 아이템 인스턴스 자체는 사라지지 않지만 해제하여 재활용 불가능한 아이템.
	ITEM_USE_MAX,
};

// 이동 제약 사항
enum ITEM_AVAILABLE
{
	ITEM_AVAILABLE_NULL,
	ITEM_AVAILABLE_SELL, // 추가.
	ITEM_AVAILABLE_TRADE,
	ITEM_AVAILABLE_DESTROY,
	ITEM_AVAILABLE_STORAGE,
	ITEM_AVAILABLE_CASH,
	ITEM_AVAILABLE_MAX,
};

#define MAX_PART 3
#define MAIN_PART 0

typedef struct _EFFECT_POSITION
{
	bool  bUse;
	UINT8 iPart[MAX_PART]; 
} EFFECT_POSITION;

// ITEM OPTION
/////// ///////////////////////////////////////////////////////////////////

enum OPT_TYPE
{
	OPT_NULL,
	OPT_TOTAL,
};

typedef struct _OPT
{
	OPT_TYPE	m_iType;
	UINT8		m_iValue;
} OPT;


// 일단 이것만


typedef struct _ITEM_DATA : public ITEM
{
	int						IsCash; 
	UINT8					iTimeType;
	TIMESTAMP_STRUCT		StartTime;
} ITEM_DATA;

typedef struct _CONSUME_ITEM
{
	int			iItemID;	//_RequireItem
	int			iItemCount;
}CONSUME_ITEM, *PCONSUME_ITEM;

// 아이템 갯수 체크
#define CHECK_ITEM_COUNT(x) ((x<= MAX_ITEM_STACK_LIMIT && x > 0)? true:false)

// 레어도 범위 체크
#define CHECK_ITEM_RARE(x) ((x<= MAX_ITEM_RARE && x > 0)? true:false)
//////////////////////////////////////////////////////////////////////////
//
// Inventory, Figure, Bank 등의 컨테이너
//
//

// 인벤토리
//#define MAX_CONTAINER_SIZE      80

#define DEFAULT_MAX_INVENTORY_SIZE	28
#define MAX_INVENTORY_PET_SIZE		4
#define DEFAULT_MAX_STORAGE_SIZE	4

#ifdef _NEW_CONTAINER_SLOT
#define DEFAULT_MAX_INVENTORY_CASH_SIZE	120
#else
#define DEFAULT_MAX_INVENTORY_CASH_SIZE	80
#endif

#define MAX_EQUIP_SIZE			EQUIP_SLOT_MAX		// 장비 
#define MAX_FASHION_SIZE		FASHION_SLOT_MAX	// FASHION
#define MAX_FIGURE_SIZE			FIGURE_BASIC_MAX	// 기본
#define MAX_PET_SIZE			PET_SLOT_MAX		// PET
#define MAX_EFFECT_SIZE			EFFECT_SLOT_FORCEENUMMAX		// EFFECT

enum CONTAINER_KIND
{
	CONTAINER_INVENTORY,
	CONTAINER_FIGURE,
	CONTAINER_STORAGE,
};

// 컨테이너에 속한 아텝배열 하나의 ELEMENT
// 최상위는 인벤토리기준으로 놓고 구현
// 장비같은 것들은 하위에서 구분하라
#define ANYWHERE 0

#define SLOT_START_INDEX 1

//////////////////////////////////////////////////////////////////////////
//
//	For Database Interface 
// 
#define MAX_ITEM_STATUS		4
#define MAX_ITEM_EFFECTS	4
#define MAX_ITEM_REQUIRES	4


typedef struct _DBSlotInfo
{
	UINT8 ContainerType;
	UINT8 SlotIndex;

} DBSlotInfo;


typedef struct _DBPCItem
{
	DBSlotInfo ContainerInfo;
	ITEM_DATA ItemData;

} DBPCItem, *PDBPCItem;

typedef struct _CASHITEM
{
	DBPCItem	DBItem;
	int			iCashPrice;
	int			iMileagePrice;

	_CASHITEM()
	{
		ZeroMemory(&DBItem, sizeof(DBPCItem));
		iCashPrice	= 0;
		iMileagePrice = 0;
	}

} CASHITEM, *_PCASHITEM;

typedef struct _PRESENT_CASHITEM : public CASHITEM
{

	__int64		iMailID;
	TCHAR		szSubject[MAILBOX_MAX_SUBJECT_LEN+1];

	_PRESENT_CASHITEM()
	{
		ZeroMemory(szSubject, sizeof(TCHAR)*MAILBOX_MAX_SUBJECT_LEN+1);
		iMailID	= 0;
		_CASHITEM();
	}

} PRESENT_CASHITEM, *_PPRESENT_CASHITEM;

typedef struct _tagITEM_SKILL
{
	int iSkillID;
	int iSkillLv;
	int iConsumeSP;

} ITEM_SKILL, *PITEM_SKILL;


// For Static Item Pool
typedef struct _ITEM_INFO
{
	int				iItemID;						// 번호
	char			strItemName[MAX_ITEM_NAME+1];	// 아이템명.
	//char			strDesc[MAX_ITEM_DESC+1];		// 아이템 설명. 디버깅시 유용할듯 하여 넣었으나 이후 제거 가능성 높음.
	INT64			iPrice;							// 게임머니의 시세
	INT64			iCash;							// CashPrice : cash 시세
	UINT8			iRare;							// RareLimit : 아이템 생성시 아이템 레어단계 제한.
	UINT8			iStackCount;					// 스텍커블  


	// 쿨링 타임핸들.  소모아이템에서 구현하자.
	int				iCoolTimeID;						// 쿨링타임아이디. 
	COOL_TIME		CoolTimeInfo[MAX_ITEM_COOLTIME_INFO];

	bool			bSerial;						// 시리얼 남김 여부.
	bool			bLog;							// 로그를 남김 여부.
	bool			bCash;							// 캐쉬 여부


	bool			bAvailables[ITEM_AVAILABLE_MAX];	// 아이템 이동에 관한 제약사항.

	int				iKind;
	int				Type;							// 아이템의 기능성 타입 ( 인벤토리 타입과 같음)
	int				SubType;						// 아이템의 서브 타입.

	EFFECT_POSITION		EffectPos[MAX_USE_POS];		// 효과 위치. 장비일 경우 장비 슬롯위치.
	STATUS_CMD			Status[MAX_ITEM_STATUS];					// 아이템의 status 효과및 effect 효과에 대한 정보 를 담고 있음
	REQUIRE_CMD			Requires[MAX_ITEM_REQUIRES];					// 장착및 사용시 요구되는 제한사항.
	int					WeaponMotionID[WEAPON_SET_MAX];
	int					Effects[MAX_ITEM_EFFECTS];					// 아이템의 status 효과및 effect 효과에 대한 정보 를 담고 있음
	int					iLevel;

	int					iOptType;		// 아이템 등급.
	int					iOptClass;
	int					iMinOptPoint;
	int					iMaxOptPoint;

	// 시간 관려
	UINT8				iTimeType;
	UINT32				iLifeTime;	// 존속 시간

	// 디폴트 스페셜 아이템
	bool				bSpecialBasicFigure;

	// 2006.11.14 dhpark 펫 경험치
	int					iLimitExp;	// 한번에 획득할수있는 최대 경험치
	INT64				iMaxExp;	// 최대 경험치(100%)

	// 2006.11.23 dhpark 아이템스킬
	int					iTotalCnt_ItemSkill;
	ITEM_SKILL			arrItemSkill[MAX_ITEM_SKILL];
	int					iSetID;

	// 2007.11.26 dhpark PVP서버에서 아이템사용가능여부
	UINT8				byPVPUse;

	// 아이템으로 마일리지 올릴때
	int					iMileage;	// _CashPoint

	// 아이템 레벨
	short				iItemLv; // ITEM_X.LDT::_ItemLvValue

	// 옥션
	int					iAuctionCategory;
	UINT8				iQuality;
	//	侊價츰 2008－11－12
	UINT8				uIsOldPet;

	// 痰黨뒈暠櫓숀혤돛야珂밤꺄돨깃羚
	UINT32				uiItemPublicFlag;

	// 벴벌Wedding
	UINT8				iWeddingItem;

} ITEM_INFO;



// Client 의 요청으로 init시 컨테이너 순서를 결정해줌.
#define	MAX_CONTAINER_ORDER	12
const UINT8 INIT_CONTAINER_ORDER[MAX_CONTAINER_ORDER]=
{
	INVENTORY_EQUIP,
	INVENTORY_CONSUME,
	INVENTORY_ETC,
	INVENTORY_EVENT,
	INVENTORY_PET,
	INVENTORY_HOUSING,
	FIGURE_BASIC,
	FIGURE_EQUIP,
	FIGURE_FASHION,
	FIGURE_PET,
	STORAGE,
	FIGURE_EFFECT			// add by zjp 2008-08-29
};





//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
/////
///// 서버내부에서 사용 하는 아이디와 DB 분류 아이들을 맵핑
/////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

const int MAPPING_EFFECT_CONTAINER_TYPE[ITEM_TYPE_MAX][ITEM_SUB_TYPE_MAX] = // DB의 ITEM_TYPE 과 프로그램의 인벤토리 타입을 매핑.
{
	// 0 번째
	{CONTAINER_MAX,0,0,0,0,0,0,0,0,0},

	//ITEM_TYPE_FIGURE,
	{0,FIGURE_EQUIP, FIGURE_FASHION,FIGURE_EFFECT,0,0,0,0,0,0},

	//ITEM_TYPE_CONSUME,
	{0, 0,0,FIGURE_BASIC,0,0,0,0,0,0},

	//ITEM_TYPE_ETC,
	{0,0,0,0,0,0,0,0,0,0},

	//ITEM_TYPE_EVENT,
	{0,0,0,0,0,0,0,0,0,0},

	//ITEM_TYPE_PET,
	{0,FIGURE_PET,0,0,0,0,0,0,0,0},

	//ITEM_TYPE_HOUSING, 
	{0,0,0,0,0,0,0,0,0,0},

};

const CONTAINER_TYPE MAPPING_INVENTORY_TYPE[ITEM_TYPE_MAX] = // DB의 ITEM_TYPE 과 프로그램의 인벤토리 타입을 매핑.
{
		CONTAINER_MAX,
		INVENTORY_EQUIP,
		INVENTORY_CONSUME,
		INVENTORY_ETC,
		INVENTORY_EVENT,
		INVENTORY_PET,
		INVENTORY_HOUSING,
};

#define MAX_BROADCAST_CATEGORY 5
const CONTAINER_TYPE FIGURE_BROADCAST_CATEGORY[MAX_BROADCAST_CATEGORY]=
{
	FIGURE_BASIC,
	FIGURE_EQUIP,
	FIGURE_FASHION,
	FIGURE_PET,
	FIGURE_EFFECT,				// add by zjp 2008-08-29
};

//////////////////////////////////////////////////////////////////////////
//	루팅등에 의한 생성에 관여되는 스트럭트
//

enum PROBABILITY_TYPE
{	
	PROBABILITY_CUR,
	PROBABILITY_ACC,
	PROBABILITY_MAX,
};


typedef struct _ITEM_PROB
{
	ITEMID	ItemID;
	int		Probability;
} ITEM_PROB, *PITEM_PROB;

typedef struct _ITEM_ACC_PROB // accumulate 
{
	ITEMID	iItemID;
	int		iProb;
	int		iProbAcc;

	_ITEM_ACC_PROB()
	{
		iItemID = 0;
		iProb = 0;
		iProbAcc = 0;
	}

} ITEM_ACC_PROB, *PITEM_ACC_PROB;


typedef struct _ITEM_SET_PROB
{
	int ItemSetID;
	int Probability;

} ITEM_SET_PROB, *PITEM_SET_PROB;


typedef list<CONTAINER_ITEM> CONTAINER_ITEM_LIST;
typedef CONTAINER_ITEM_LIST::iterator CONTAINER_ITEM_ITOR;





