//-----------------------------------------------------------------------------
// Create	: 2006.01.23 dhpark 
// Note		: 툴서버와 툴클라이언트간의 약속들을 정의합니다.
//-----------------------------------------------------------------------------

#pragma once

#include <sqlext.h>	// ODBC v 3.x 라이브러리

#define TOOL_VERSION	17	// 2007.03.22 dhpark 버젼업 -- CharDelCount추가

const int DEFAULT_INVENTORY_SLOT	= 28;		/**< 기본 인벤토리 크기 <br> */
const int DEFAULT_EQUIP_SLOT		= 16;		/**< 기본 장비 인벤토리 크기 <br> */
const int DEFAULT_FIGURE_BASIC_SIZE	= 5;		/**< Figure Basic Slot size <br> */
const int DEFAULT_STORAGE_SIZE		= 4;		/**< 기본 창고 크기 <br> */
const int DEFAULT_INVENTORY_PET_SLOT = 4;		/**< 기본 펫인벤토리 크기 <br> */
const int DEFAULT_FIGURE_PET_SLOT	= 1;		/**< 기본 펫장비 크기 <br> */
const int MAX_INVENTORY_SLOT		= 80;		/**< 최대 인벤토리 슬롯 <br> */

// 패킷크기를 4096Byte로 계산합니다.
const int MAX_WORLD_PERPACKET		= 64;	// 월드리스트의 패킷당 최대수(현재는 MAX값대용). 월드의 수는 64개면 넉넉할것으로 생각됨
const int MAX_PC_PERPACKET			= 32;	// PC리스트의 패킷당 최대수(현재는 MAX값대용). 크기를 128Byte로 계산함. 이것보다 많으면 안보여줌
const int MAX_ITEM_PERPACKET		= 64;	// 아이템리스트의 패킷당 최대수. 크기를 64Byte로 계산함. 나머지는 계속 보냄
const int MAX_SKILL_PERPACKET		= 128;	// 스킬리스트의 패킷당 최대수. 크기를 32Byte로 계산함. 나머지는 계속 보냄
const int MAX_QUEST_PERPACKET		= 128;	// 퀘스트리스트의 패킷당 최대수. 크기를 32Byte로 계산함. 나머지는 계속 보냄
const int MAX_MISSION_PERPACKET		= 128;	// 미션리스트의 패킷당 최대수. 크기를 32Byte로 계산함. 나머지는 계속 보냄
const int MAX_MAIL_PERPACKET		= 8;	// 메일리스트의 패킷당 최대수. 크기를 512Byte로 계산함. 나머지는 계속 보냄
const int MAX_GIFT_PERPACKET		= 32;	// 선물꾸러미리스트의 패킷당 최대수. 크기를 128Byte로 계산함. 나머지는 계속 보냄
const int MAX_EFFECT_PERPACKET		= 128;	// 이펙트리스트의 패킷당 최대수. 크기를 32Byte로 계산함. 나머지는 계속 보냄
const int MAX_TITLE_PERPACKET		= 128;	// 타이틀리스트의 패킷당 최대수. 크기를 32Byte로 계산함. 나머지는 계속 보냄
const int MAX_ACCOUNT_PERPACKET		= 32;	// 지엠계정리스트의 패킷당 최대수. 크기를 128Byte로 계산함. 나머지는 계속 보냄
const int MAX_GUILDMEMBER_PERPACKET	= 64;	// 길드멤버리스트의 패킷당 최대수. 크기를 64Byte로 계산함. 나머지는 계속 보냄

#pragma pack(push,1) // 1바이트 얼라인을 사용합니다. 시작

typedef struct _tagGM_ACCOUNT
{
	int m_GMNum;
	TCHAR m_GMID[21];
	TCHAR m_GMPW[21];
	BYTE m_GMPermit;
#ifdef __ADD_GLOBALEVENT
	BYTE m_GMSubPermit;
#endif
	TCHAR m_GMName[21];

} GM_ACCOUNT, *PGM_ACCOUNT;

typedef struct _tagGM_WORLD
{
	int m_wid;
	TCHAR m_name[13];
	int m_lobbySID;
	TCHAR m_ip[17];
	int m_port;

} GM_WORLD, *PGM_WORLD;

typedef struct _tagGM_PC
{
	int m_uID;
	int m_charID;
	TCHAR m_charName[21];
	BYTE m_sex;
	SHORT m_lv;
	int m_revivalMap;
	int m_townMap;
	SHORT m_curStage;
	SHORT m_curMapGroup;
	SHORT m_layer;
	int m_x;
	int m_y;
	BYTE m_dir;
	SHORT m_speed;
	SHORT m_statLuk;
	SHORT m_statAtk;
	SHORT m_statDef;
	SHORT m_statEle;
	SHORT m_hp;
	SHORT m_sp;
	LONGLONG m_exp;
	LONGLONG m_money;
	BYTE m_class;
	SHORT m_skillPoint;
	SHORT m_skillExtendPoint;
	BYTE m_Del;
	SHORT m_fame;
	TIMESTAMP_STRUCT m_createdTime;
	TIMESTAMP_STRUCT m_deletedTime;
	int m_gameOptions;
	BYTE m_permission;
	int m_TitleID;

} GM_PC, *PGM_PC;

typedef struct _tagGM_ITEM
{
	LONGLONG m_ItemNo;					/**< DB Key <br> */
	int m_UID;							/**< User DB Key <br> */
	int m_CharID;						/**< Char ID <br> */
	BYTE m_ContainerType;				/**< Inven Type <br> */
	BYTE m_ContainerSlot;				/**< Inven Slot Index <br> */
	int m_TypeID;						/**< Item ID <br> */
	BYTE m_Cnt;							/**< Item Stack Count <br> */
	BYTE m_Rare;						/**< Rear <br> */
	SHORT m_OptType1;
	SHORT m_OptVal1;
	SHORT m_OptType2;
	SHORT m_OptVal2;
	SHORT m_OptType3;
	SHORT m_OptVal3;
	SHORT m_OptType4;
	SHORT m_OptVal4;
	SHORT m_OptType5;
	SHORT m_OptVal5;
	SHORT m_OptPoint;
	int m_BackPrice;
	SHORT m_IsCash;
	BYTE m_TimeType;
	TIMESTAMP_STRUCT m_StartTime;
	int m_LifeTime;
	LONGLONG m_ItemExp;					// 아이템경험치
	SHORT m_ItemSP;						// 아이템SP

} GM_ITEM, *PGM_ITEM;

typedef struct _tagGM_SKILL
{
	int m_CharID;							//Char ID
	int m_SkillID;							//ID
	SHORT m_SkillLv;						//Level
	SHORT m_SkillNo;						//Sort 용
	SHORT m_BaseLv;							//초기화용 (초기화 되었을때 레벨)
	BYTE m_InitSave;						//초기화용 (확장인지?)

} GM_SKILL, *PGM_SKILL;

typedef struct _tagGM_QUEST
{
	int m_CharID;							//Char ID
	int m_QuestID;							//Quest ID
	int m_FinishCnt;						//완료 횟수
	BYTE m_Status;							//QUEST_STATUS_ACTIVE = 0,QUEST_STATUS_FINISH = 1	
} GM_QUEST, *PGM_QUEST;

typedef struct _tagGM_MISSION
{
	int m_CharID;							//Char ID
	BYTE m_MissionType;						//Mission type
	int m_ValueID;							//Mission ID
	int m_FinishValue;						//Mission Finish
	int m_CurValue;							//Mission Current

} GM_MISSION, *PGM_MISSION;

typedef struct _tagGM_MAIL
{
	LONGLONG m_MailID;
	TCHAR m_Receiver[21];
	TIMESTAMP_STRUCT m_SendTime;
	TIMESTAMP_STRUCT m_DeliveryTime;
	TIMESTAMP_STRUCT m_VerifyTime;
	TIMESTAMP_STRUCT m_ExpireTime;
	TCHAR m_Sender[21];
	TCHAR m_Subject[51];
	TCHAR m_Memo[101];
	LONGLONG m_Ely;
	LONGLONG m_ItemNo;					//시리얼
	int m_SenderUserID;
	int m_SenderCharID;
	int m_ReceiverUserID;
	int m_ReceiverCharID;
	SHORT m_ReadFlag;
	int m_TypeID;						//메일로 온 아이템의 아이디
	BYTE m_Cnt;
	BYTE m_Rare;
	SHORT m_OptType1;
	SHORT m_OptVal1;
	SHORT m_OptType2;
	SHORT m_OptVal2;
	SHORT m_OptType3;
	SHORT m_OptVal3;
	SHORT m_OptType4;
	SHORT m_OptVal4;
	SHORT m_OptType5;
	SHORT m_OptVal5;
	SHORT m_OptPoint;
	int m_BackPrice;
	SHORT m_IsCash;
	BYTE m_TimeType;
	TIMESTAMP_STRUCT m_StartTime;
	int m_LifeTime;
	int m_UID;
	int m_CharID;
	BYTE m_ContainerType;
	BYTE m_ContainerSlot;

} GM_MAIL, *PGM_MAIL;

typedef struct _tagGM_GIFT
{
	LONGLONG m_GiftNO;
	TCHAR m_MemberID[21];
	int m_GiftID;
	BYTE m_Flag;
	TIMESTAMP_STRUCT m_CreateTime;
	TIMESTAMP_STRUCT m_ExpireTime;
	TIMESTAMP_STRUCT m_GetTime;
	TCHAR m_GetCharName[21];

} GM_GIFT, *PGM_GIFT;

typedef struct _tagGM_EFFECT
{
	int m_CharID;
	int m_EffectID;
	int m_RemainTime;		// 1/10초 단위 ex) 1000 ==> 100초 남았다는 뜻
	SHORT m_EffectLv;
	int m_EffectValue;		// 2006.08.09 현재 사용되지 않는 필드

} GM_EFFECT, *PGM_EFFECT;

typedef struct _tagGM_TITLE
{
	int m_CharID;
	int m_TitleID;
	TIMESTAMP_STRUCT m_CreatedTime;

} GM_TITLE, *PGM_TITLE;

typedef struct _tagGM_WAYPOINT
{
	int m_CharID;
	int m_WayPoint1;
	int m_WayPoint2;
	int m_WayPoint3;
	int m_WayPoint4;

} GM_WAYPOINT, *PGM_WAYPOINT;

typedef struct _tagGM_GUILD
{
	int m_GNum;
	TCHAR m_GName[21];
	BYTE m_GMark1;
	BYTE m_GMark2;
	BYTE m_GType;
	BYTE m_GRank;
	TCHAR m_GSlogan[101];
	int m_CropID;
	int m_RemainTime;
	int m_NourishTime;
	TIMESTAMP_STRUCT m_NourishStartTime;
	int m_HastenSumTime;
	int m_IndunEventID;

} GM_GUILD, *PGM_GUILD;

typedef struct _tagGM_GUILDMEMBER
{
	int m_CharID;
	BYTE m_class;
	TCHAR m_charName[21];
	SHORT m_lv;
	BYTE m_Grade;
	int m_point; //20071115 mijin 길드포인트 추가

} GM_GUILDMEMBER, *PGM_GUILDMEMBER;

//20071116 mijin 강제이벤트 
typedef struct _tagGM_EVENT
{
	int m_CharID;
	int m_Event1;
	int m_Event2;
	int m_Event3;
	int m_Event4;
	int m_Event5;
	int m_Event6;
	int m_Event7;
	int m_Event8;
	int m_Event9;
	int m_Event10;
	int m_Event11;
	int m_Event12;
	int m_Event13;
	int m_Event14;
	int m_Event15;
	int m_Event16;
	int m_Event17;
	int m_Event18;
	int m_Event19;
	int m_Event20;
	int m_Event21;
	int m_Event22;
	int m_Event23;
	int m_Event24;
	int m_Event25;
	int m_Event26;
	int m_Event27;
	int m_Event28;
	int m_Event29;
	int m_Event30;
	int m_Event31;
	int m_Event32;

} GM_EVENT, *PGM_EVENT;

#pragma pack(pop) // 1바이트 얼라인을 사용합니다. 끝