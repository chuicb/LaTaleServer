#pragma  once 

#include "stdafx.h"
#include "../LataleGameServer/BaseAbility.h"
#include "../LataleGameServer/Serial.h"

//#define		MakeCommandID(x)	(100000 + (x)) // 기획팀 이 정한 번호화 서버 팀이 정한 번호 맵핑
//#define		MakeCheckID(x)      (200000 + (x))


typedef struct _COOL_TIME
{
	int iTime;
	int iTimeSlv;
	int iApplyID;
} COOL_TIME, *PCOOL_TIME;

typedef struct _CONSUME_STAT
{
	int iStat;
	int iValue;
	int iValueSlv;
	int iComboValue;
} CONSUME_STAT, *PCONSUME_STAT;

typedef struct _USE_REQ
{
	int	Type;
	int	SubType;
	int	iValue;
	int	iValueSlv;
	int	iValue2;
	int	iValueSlv2;
	int	iComboValue;

} USE_REQ, *PUSE_REQ;

typedef struct _TARGET_INFO
{
	int iType;    //
	int iMaxCount;
	int iMaxCountSlv;

} TARGET_INFO, *PTARGET_INFO;

typedef struct _MOVE_INFO
{
	int iSpeedX;
	int iSpeedY;
	int iSpeedTime;
	int iSpeedDelayTime;
} MOVE_INFO, *PMOVE_INFO;

typedef struct _WHERE_ITEM_INFO
{
	int				iID;
	char			szTargetName[LEN_NAME+1];
	int				iTimes;
	CONTAINER_SLOT	ContainerSlot;
	bool			bDestory;
}WHERE_ITEMINFO, *PWHERE_ITEMINFO;

typedef struct _USER_EXTEND_DATA
{
	int nTryItemCount;
	ITEMID tTryItem[40];

	int nWhereItemCount;
	WHERE_ITEMINFO tWhereItem[10+1];

	int nFetchLevel;				//劤癎쉽쟨된섬

	time_t tLastLogin;
}USER_EXTEND_DATA, *PUSER_EXTEND_DATA;

//////////////////////////////////////////////////////////////////////////
//
// 주의: 값이 dbLatale::tbluPC 필드의 데이타형의 값을 절대엄수함.
//
typedef struct _DBDataPC
{
	CHARID	uiCharID;
	char	szName[LEN_NAME+1];
	UINT	Sex;
	UINT16	uiLv;
	short	iHP; // now : 0 ~ 30000
	short	iSP; // now : 0 ~ 30000
	INT64	iExp;    // bigint 0 ~ 999999999999999  
	UINT64	uiMoney;  // bigint 0 ~ 999999999999 
	UINT	uiClass;  // tinyint 0 ~ 3
	UINT16	uiStageID;// 
	UINT16	uiMapGroupID;
	int		iRevivalMap ;
	int		iTownMap ;
	UINT16	uiLayer ;
	int		iX ;
	int		iY ;
	short   iSkillFreePoint;
	short   iSkillExtendPoint;
	short	iFame;
	int		iGameOptions;			// 서버 옵션
	UINT8	uiPermission;			// 캐릭터 등급
	UINT8	uiDir;
	short	Stat[STAT_TOTAL];
	int		iTitleID;				// 장착중인 타이틀 아이디

	///add by chenhao 08.7.28
	USER_EXTEND_DATA tExtendData;
	int		iWeddingID;					// 벴벌Wedding
	//UINT16	iWeddingPartingStatus;	// 벴벌Wedding
	int		iWeddingPartingNum;			// 벴벌Wedding
	//weddingTime						// 벴벌Wedding

} DBDataPC, *PDBDataPC;

typedef struct _NPC_TRADE_ITEM
{
	int		iPackageID;
	int		SellRatio;	// npc 입장에서 팔기
	ITEM	Item;
} NPC_TRADE_ITEM, *PNPC_TRADE_ITEM;

typedef struct _NPC_TRADE
{
	int		iShopID;
	int		iBuyPercent;	//백분율
	int		iPackageID[MAX_NPC_TRADE_ITEM];

	_NPC_TRADE()
	{
		iShopID = 0;
		iBuyPercent = 100;
	}

} NPC_TRADE, *PNPC_TRADE;

// 2005.09.15 dhpark 퀘스트관련
#define NPC_MAX_EVENT	4

typedef struct _tagNPC_EVENT
{
	UINT8	uiEventType;
	UINT32	uiEventID;

} NPC_EVENT, *PNPC_EVENT;


//
// DB 관련 데이타 스트럭쳐
//
//////////////////////////////////////////////////////////////////////////
typedef struct _USER_GIFT
{
	__int64 iGiftNO;
	int		iGiftID;
}USER_GIFT, *PUSER_GIFT;

typedef struct _MATERIAL_ITEM
{
	ITEMID	iItemID;
	UINT8	iItemCount;
	UINT8	iItemRare;
} MATERIAL_ITEM, *PMATERIAL_ITEM;

#define DB_MAX_EXTEND_CONTANER_INFO		10
#define DB_MAX_ITEM_UPDATE_LIFETIME		20 // 저장 단위

// 결혼 DB데이타
typedef struct _DBDataPCWedding
{
	int		iWeddingID;
	CHARID	uiCharID1;
	CHARID	uiCharID2;
	char	szName1[LEN_NAME+1];
	char	szName2[LEN_NAME+1];
	UINT16	uiLv;
	UINT64	uiLP1;  // bigint 0 ~ 999999999999 
	UINT64	uiLP2;  // bigint 0 ~ 999999999999 
	UINT64	uiLPM;  // bigint 0 ~ 999999999999 
	int		iDay;
	UINT8	uiStatus;
	int		iLPMUpdateDay;	//LPM이 update 된 날짜
	UINT8	uiChat; //결혼식 외치기를 했는지
	
	UINT64	uiPartingNum;
	TIMESTAMP_STRUCT tmPartingTime;

} DBDataPCWedding, *PDBDataPCWedding;

