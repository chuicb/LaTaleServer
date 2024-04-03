#pragma once

class CCharacter;
class CPC;

class CPacketComposer;
class CPacketComposer2;

struct CPacketMsg;
class CPCMain;
#include "../LataleGameLogic/ExpManager.h"
#include "../LataleGameLogic/CommandManager.h"
#include "../LataleGameLogic/EffectManager.h"
#include "../LataleGameLogic/Skill.h"
#include "./Monster.h"
#include "./NPC.h"
#include "../LataleGameLogic/Effect.h"
#include "CPacketProcManager.h"
#include "../LataleGameLogic/QuestInfoList.h"
#include "DBJobQueueThread.h"
#include "../LataleGameLogic/Team.h"
#include "../LataleGameLogic/CashShopInfo.h"
#include "../LataleGameLogic/CashShopInfoManager.h"
#include "../LataleGameLogic/EnchantInfoManager.h"
#include "../LataleGameLogic/FreeMarketInfoList.h"
#include "../LataleGameLogic/WayPointInfoList.h"
#include "../LataleGameLogic/CreateAvatarInfoManager.h"
#include "../LataleGameLogic/GuildInfoList.h"
#include "../LataleGameLogic/Indun.h"
#include "../LataleGameLogic/CropInfoList.h"
#include "../LataleGameLogic/BoosterInfoList.h"
#include "../LataleGameLogic/TitleInfoList.h"
#include "../LataleGameLogic/PortalInfoManager.h"
#include "../LataleGameLogic/PVPIndun.h"
#include "../LataleGameLogic/PVPIndunInfoList.h"
#include "../LataleGameLogic/AuctionInfo.h"
#include "../LataleGameLogic/CashEffect.h"

#include "ChatRoom_Object.h"

class CChatRoomIndun;

class COSPPacket4Log;

typedef bool (*FN_CALLBACK)(CPCMain* pMain,CCharacter* pPC,CCharacter* pTarget);

#define DECLARE_CHEAT_COMMAND_PROC(X)	bool CPCMain::CheatCommand_##X(UINT32 uiInstanceID,int iPermission,vector<string>& vParams)
#define DEFINE_CHEAT_COMMAND_PROC(X)	static bool CheatCommand_##X(UINT32 uiInstanceID,int iPermission,vector<string>& vParams)
#define REGISTER_CHEAT_COMMAND(X)		GetCheatCommandManager()->RegisterCommandProc(#X,CPCMain::CheatCommand_##X)

typedef bool (*FN_EFFECT_CALLBACK)(CCharacter* pPC,CCharacter* pTarget, int iNumOfList, int pEffectList[], int iEffectLv, int iTargetCount, bool bAuraChild);


// Timer Key

// 1~9 이내의 수들로 예약
enum TIMER_KEY_TYPE
{
	TIMER_KEY_EFFECT_REMOVE = 5, // 이팩트 지우기 예약(Buff 에서 이용)
	TIMER_KEY_EFFECT	= 6,
	TIMER_KEY_SKILL		= 7,
	TIMER_KEY_CHECK		= 8, // Motion Check
	TIMER_KEY_MOTION	= 9, // Motion Casting
};

//////////////////////////////////////////////////////////////////////////
//
//
//	TIMER KEY TYPE GENERATING
//
//	- Key Format
//		
//		
//				  	


#define GENERATE_TIMER_KEY(x, type, y) ( x * 10000000000 + type * 100000000 + y ) // type : TIMER_KEY_TYPE x: InstanceID y : Detail Number

// effect
//UINT64 iTimerKey = pChar->GetID() * 1000000000 + 700000000 + pEffect->m_EffectID;
//UINT64 iTimerKey = pChar->GetID() * 1000000000 + 700000000 + pEffectInfo->m_EffectID;
//
//// reserved effect
//__int64 iTimerKey = pPC->GetID() * 1000000000 + 600000000; // skill
//__int64 iTimerKey = pChar->GetID() * 1000000000 + 900000000; // motion
//
//// Motion Check 주기적
//UINT64 iTimerKey = pChar->GetID() * 1000000000 + 800000000;

enum LogicError
{
	ErrNoError				= 0,  // Error 가 없는 경우
	ErrFatalError			= -1, // 파라미터 값이 널인 경우.
	ErrPostDBJob			= -2, // DBJob 패킷 얻기실패이거나 Msg 큐 포스팅 실패인경우.
	ErrDBError				= -3,//-15,// DB관련에러
	ErrMS					= -4,//-19,// MS서버에러
	ErrFailSendOSP			= -5,//-10000,
	ErrDBQuery				= -6,//-20000,
	ErrMemoryAllocation		= -7,//-42,


	// PC 상태 ( System) 
	ErrAlreadyLogout		= -21,//-104,
	ErrInvalidDoing			= -22,//-2001, 
	ErrInvalidBlocking		= -23,//-2002,

	// PC 상태 ( Logic)
	ErrInvalidDistance  	= -31,//-4, // 각종 거리 체크에서 실패인경우.
	ErrDataInfo				= -33,//-21,// ID 에 맵핑된 Info 데이타가ㅏ 없는경우.
	ErrCheckRequire			= -34,//-22,// <-40, 으로 바뀜
	ErrNotExistLevelStat 	= -35,//-101,
	ErrNotExistMapInfo	 	= -36,//-102,
	ErrIsBattle				= -37,//-103,
	ErrCheckBuff			= -38,//-200, 
	ErrCheckCoolTime		= -39,//-41,
	ErrCheckDead			= -40,



	// 아이템 & 	// Container
	ErrNotExistItem			= -101,//-5, // 해당 포지션에 아이템 인스턴스가 존재하지 않는 경우.// 
	ErrInvalidItem			= -102,//-6, // 아이템을 신규 생성시 정보가 잘못 된경우.
	ErrInvalidItemInfo		= -103,//-7, // 해당 아이템 아이디에 대하여 아이템 정보를 얻지 못한 경우.
	ErrMakeTrashDBData		= -104,//-9, // 나누기나 이동시에 이용되는 Trash정보를 만들때 실패한 경우.
	ErrInventoryFull		= -105,//-16,// 인벤토리 부족일경우
	ErrInvalidPrice			= -106,//-17,// 가격이 이상할 경우
	ErrExpire				= -107,//-18,// 유효기간만료
	ErrInvalidContainerInfo = -108,//-30, // 잘못된 컨테이너 타입이거나 컨테이너 슬롯이다.
	ErrExistItemInPosition	= -109,//-31, // 해당 위치에 다른 아이템이 이미 존재하고 있다. 
							  
							  
	// 돈 					  
	ErrMaxMoney				= -151, //-10,// 돈이 최대값이 넘었을경우.
	ErrChangeMoney			= -152, //-11,// 돈 변화량이 1,000,000 이상인 경우.

	// Shop 
	ErrNotExistShop			= -161,//-3, // Npc Shop 에서 샵정보가 존재하지 않는 경우.
	ErrCheckTrade			= -162,//-8, // Npc Shop 거래시아이템 정보가 샵에 있는 정보와 맞지 경우.
	ErrNotAvailableSell		= -163,//-43,

	// 루팅
	ErrLootingBagSlot   	= -174,//-12,// 루팅백의슬롯 범위 에러 (0 ~ MAX_MOB_LOOTING_ITEM)
	ErrLootingBagOwner  	= -175,//-13,// 루팅백 소유자 에러
	ErrLootingBagDBWorking	= -176,//-14,// 루팅백의 해당아이템이 DB작업중일때

	// Effect
	ErrNotExistEffect		= -51,

	// ETC
	ErrInvalidScope			= -61,
	
	// Gift
	ErrInvalidGift			= -111, // GiftBox에 해당 GiftNO 가 존재하지 않을때 
	ErrInvalidGiftInfo		= -112, // GiftInfoManager에 해당 GiftID 가 존재하지 않을때.

	// CashShop
	ErrInvalidPackageInfo	= -1001,
	ErrDiffCashPackageInfo	= -1002,
	ErrDiffCashPackagePrice	= -1003, 
	ErrOverOzMax			= -1004,
	ErrUnderOzMin			= -1005,
	ErrOverMileageMax		= -1006,
	ErrUnderMileageMin		= -1007,
	ErrNotAvailablePresentToMyself= -1008,
	ErrNotOpenCashShop		= -1009,
	ErrInvalidBackPrice		= -1010,
	ErrCashShopMajorVer		= -1011, 
	ErrCashShopMinorVer		= -1012,
	ErrNotOpenHotCashShop	= -1013, // 추천상품 닫혔을때
	ErrNoExistWhereInfo		= -1014, // 轟冷훙돛야斤口

	// PVP
	ErrNotPVPUseItem		= -2001, // PVP사용불가 아이템을 PVP서버에서 사용하려고 할때

};

#ifdef __USE_SAFE_ELY				// 2008.01.25 by Hoony0109 - Ely 관련 데이터 검증 로직 추가
template<class T>
inline const T& SAFE_ELY(const T& a) { return ((a >= 0 && a <= MAX_MONEY) ? 1 : 0); }

template<class T>
inline const T& UNSAFE_ELY(const T& a) { return ((a < 0 || a > MAX_MONEY) ? 1 : 0); }
#endif

#define MIN_DAMAGE 1
#define MAX_DAMAGE 3
class CPCMain
{
public:
	CPCMain(void);
	virtual ~CPCMain(void);

//#ifdef _USING_SENDQUEUE_2
//	static bool MakePacket2(CCharacter* pPC, PACKETID packetID,CPacketComposer2& packet); 
//	static bool MakePacketForMapEvent(CEvent* pEventInfo,PACKETID packetID,CPacketComposer& packet);
//
//	static void SendPacketToPCs(const CPacketComposer& packet,const vector<CHARID>& vObjects);
//
//	// 현재 region 주위의 PC들에게 packet 전송.
//	static bool SendPacketToAroundRegions(CCharacter* pPC,const CPacketComposer& packet,CHARID uiExceptedObject = 0);
//	// 현재 region 주위의 PC들의 정보(packetID)를 수신. PCmain::MakePacket() 이용
//	//static void RecvPacketFromAroundPCs(CCharacter* pPC,const PACKETID& packetID,bool bIncludeMOB = false);
//
//	static void MakeQuickSlotInfo(CPC *pPC, CPacketComposer &packet);
//
//	static void BroadCastPacket(CPC *pc, CPacketComposer &rPacket, CHARID uiExceptedObject = 0);
//	static void MakeFigurePacket	( CPC *pc, CPacketComposer &);
//	static unsigned short MakeEffectPacket	( CCharacter *pChar, CPacketComposer &);
//
//	static void MakeFreeMarketPacket(CCharacter *pChar, CPacketComposer &packet);
//
//	static bool SendPacket3(CPC *pPC, CPacketComposer *packet);
//
//#else
	static bool MakePacket2(CCharacter* pPC, PACKETID packetID,CPacketComposer& packet);
	static bool MakePacketForMapEvent(CEvent* pEventInfo,PACKETID packetID,CPacketComposer& packet);

	static void SendPacketToPCs(const CPacketComposer& packet,const vector<CHARID>& vObjects);

	// 현재 region 주위의 PC들에게 packet 전송.
	static bool SendPacketToAroundRegions(CCharacter* pPC,const CPacketComposer& packet,CHARID uiExceptedObject = 0);
	// 2007.05.28 dhpark 이벤트 주변PC에게 브로드캐스트
	static bool SendPacketToAroundRegions(CEvent* pEvent,const CPacketComposer& packet);
	///add by chenhao
	static int SendPacketToAroundRegions1(CCharacter* pPC,const CPacketComposer& packet,CHARID uiExceptedObject = 0);
	// add by zjp 2008-11-19
	static bool SendPacketToAroundRegions(UINT uiStageID, UINT uiMapGroupID, UINT32 uiIndunID, UINT uiX, UINT uiY, const CPacketComposer& packet);
	
	// 현재 region 주위의 PC들의 정보(packetID)를 수신. PCmain::MakePacket() 이용
	static void RecvPacketFromAroundPCs(CCharacter* pPC,const PACKETID& packetID,bool bIncludeMOB = false);

	static void MakeQuickSlotInfo(CPC *pPC, CPacketComposer &packet);

	static void BroadCastPacket(CPC *pc, CPacketComposer &rPacket, CHARID uiExceptedObject = 0);
	static void MakeFigurePacket	( CPC *pc, CPacketComposer &);
	static unsigned short MakeEffectPacket	( CCharacter *pChar, CPacketComposer &);

	static void MakeFreeMarketPacket(CCharacter *pChar, CPacketComposer &packet);

	static bool SendPacket3(CPC *pPC, CPacketComposer *packet);

//#endif

	static bool UpdateDB(CPC* pPC);

	// NPC/SAVEPOINT/PORTAL 이벤트 처리
	static bool OnEvent(CPC *pPC, UINT8 iType, CEvent* pEvent);
	static bool OnPortalEvent(CPC *pPC, DEST_SPOT *pDest);
	static GLOBAL_STRING_ID EventRaise(CCharacter* pPC,UINT8 iEventType, int iMapEventID);
	static bool EventSavePoint(CCharacter* pPC,UINT iMapEventID);				// Save Point 이벤트 
	//static bool EventPortal(CCharacter* pPC,int iMapEventID);					// 포털 시도 (주위 PC들에게 OutOfSight,inSing 패킷 전송)
	static bool EventPortalByPortalInfo(CCharacter *pPC, int iEventTypeID);
	static bool EnterStage(CPC* pPC);										// 포털 시도후, 클라이언트가 새로운 맵 로딩 완료후 전송됨.

	static bool Revival(CPC* pPC, UINT iMapEventID, ITEMNO iConsumeItemNO = 0, TRASH_ITEM* pConsumeItem = NULL);		
											// 되살아나기
	static void Revival(CPC* pPC);
	static bool PortalSavePoint(CPC* pPC, UINT iMapEventID);													// 되살아나기
	static void UpdateStatWhenRevival(CPC* pChar, bool bPanelty = true);							// 부활시, 스탯 조정 & 브로드캐스팅

	static bool SendMsg(CPC* pPC,enum BROADCAST_SCOPE scope,TCHAR* pszMsg,TCHAR* pszReceiverName = NULL, CHATROOM_INFO *pChatRoomInfo = NULL);

	static int	OnAttack(CCharacter *pAttacker, CCharacter *pDefenser,  CEffectInfo *pInfo, int iEffectLv, int iTargetCount, bool& bCritical);
	static int	OnAttacked(CCharacter *pAttacker, CCharacter *pDefenser, CEffectInfo *pInfo, int iDamage, int iBeAttackedType, const bool& bCritical );

	static void		OnClearEnemy(CMonster* pMon);
	static int		GetGuard(CCharacter *pDefenser);
	static bool		ChangeClass(CPC* pChar, CLASS_TYPE eClassType);
	
	// new
	static void ClearAllEffect( CMonster* pMon);
	static bool	IsImmuneInPhysicalAttack(CCharacter *pDefenser);
	static bool	IsMissInPhysicalAttack(CCharacter* pAttacker, CCharacter* pDefenser);
	static bool	IsCritical(CCharacter* pAttacker, CCharacter* pDefenser);
	static int	GetDmgPlusPerByCritical(CCharacter *pAttacker, CCharacter *pDefenser);
	static bool	IsBackAttack(CCharacter* pAttacker, CCharacter* pDefenser);
	static int	GetDmgPlusPerByBackAttack(CCharacter *pAttacker, CCharacter *pDefenser);
	static int	GetAPPlusVal(CCharacter* pAttacker, CCharacter* pDefenser, CEffectInfo* pInfo, short iAttackerEffectLv);
	static float	GetAPPlusRate(CCharacter* pAttacker, CCharacter* pDefenser, CEffectInfo* pInfo, short iAttackerEffectLv);
	static int	GetAP(CCharacter* pAttacker, CCharacter* pDefenser, CEffectInfo* pInfo, short iAttackerEffectLv);
	static float GetDmgReduce(CCharacter* pAttacker, CCharacter* pDefenser, CEffectInfo* pInfo, short iAttackerEffectLv);;
	static int GetElementDmgInPhysicalAttack(CCharacter* pAttacker, CCharacter* pDefenser, int& iMode);
	static int GetFireDmgInPhysicalAttack(CCharacter* pAttacker, CCharacter* pDefenser);
	static int GetWindDmgInPhysicalAttack(CCharacter* pAttacker, CCharacter* pDefenser);
	static int GetEarthDmgInPhysicalAttack(CCharacter* pAttacker, CCharacter* pDefenser);
	static int GetWaterDmgInPhysicalAttack(CCharacter* pAttacker, CCharacter* pDefenser);
	static int GetDmgInPhysicalAttack(CCharacter* pAttacker, CCharacter* pDefenser, CEffectInfo* pInfo, short iEffectLv, int& iMode);
	static int GetPhysicalAttackDamage(CCharacter* pAttacker, CCharacter* pDefenser, CEffectInfo* pInfo, short iEffectLv, int iTargetCount, int& iFlag);


	static bool		IsImmuneInMagicalAttack(CCharacter *pDefenser, CEffectInfo* pInfo);
	static bool		IsMissInMagicalAttack(CCharacter* pAttacker, CCharacter* pDefenser);
	static int		GetMPPlusVal(CCharacter* pAttacker, CCharacter* /*pDefenser*/, CEffectInfo* pInfo, short iAttackerEffectLv);
	static float	GetMPPlusRate(CCharacter* pAttacker, CCharacter* pDefenser, CEffectInfo* pInfo, short iAttackerEffectLv);
	static int		GetMP(CCharacter* pAttacker, CCharacter* pDefenser, CEffectInfo* pInfo, short iAttackerEffectLv);
	static float	GetMagicDmgReduce(CCharacter* pAttacker, CCharacter* pDefenser, CEffectInfo* pInfo, short iAttackerEffectLv);
	static int		GetDmgInMagicalAttack(CCharacter* pAttacker, CCharacter* pDefenser, CEffectInfo* pInfo, short iEffectLv, int& iMode );
	static int		GetMagicalAttackDamage(CCharacter* pAttacker, CCharacter* pDefenser, CEffectInfo* pInfo, short iEffectLv, int iTargetCount, int& iMode);

	static bool IsInAttackRange(CCharacter* pPC, CCharacter* pTarget, int& iBeAttackedType);

	static bool IsChangeAspect(CCharacter* pPC);
	static bool IsRidePet(CCharacter* pPC);
	//static bool AttackRange(CCharacter* pPC);	// 공격 패킷 처리
	static bool LoadChar(CPC *pPC);

	// 공격 박스 보정
	static void ReviseAttackBoundary(enum FACING eFacing,RECT& rtAttackBoundary);

	// 주위 캐릭터 검색
	//void FindTargetAndDoSomething(CCharacter* pPC,FN_CALLBACK fn);
	
	
	//static void FindTargetAndDoSomething2(CCharacter* pPC,FN_EFFECT_CALLBACK fn, int iNumOfList, int pEffectList[], int iEffectLv, TARGET_INFO *pTargetInfo, RECT& rtAttackBoundary);
	static void FindTargetAndDoSomething_TargetPC(CCharacter* pCaster,FN_EFFECT_CALLBACK fn, int iNumOfList, int pEffectList[] , int iEffectLv, TARGET_INFO *pTargetInfo, RECT& rtAttackBoundary);
	static void FindTargetAndDoSomething_TargetMOB(CCharacter* pCaster,FN_EFFECT_CALLBACK fn, int iNumOfList, int pEffectList[] , int iEffectLv, TARGET_INFO *pTargetInfo, RECT& rtAttackBoundary, bool bModBoundary = true);

	static void EnterGameWorld(CPC* pPC);											// 게임 시작 시점
	static void LeaveGameWorld(CPC* pPC, UINT32 uiSessionID, bool bReturnPacket = true);				// 게임 종료 시점

	// Timer callback function
	//{
	static bool OnTimer4PCLogin(LPVOID lpObject,UINT64 uiTimerID,LPVOID lpExtraData);
	static bool OnTimer4LightJob(LPVOID lpObject,UINT64 uiTimerID,LPVOID lpExtraData);		
	//}

	static void OnDBJobProc(LPVOID lpData);

	static bool OnLoot(CMonster *pMob);
	static void RecallMob(CMonster *pMob);
	static void RecallMob(CPC* pActPC, UINT32 uiRecallID);

	static UINT64 CaluDemageMotion(int iDemage, CCharacter* pPC, int iAttackType, CCharacter* pTarget,
		int iBeAttackedType, KNOCKBACK_INFO& KnockBackInfo);

	typedef struct STAT_PACK
	{
		CLASS_ID ClassID;	 // 허용 클래스
		bool  bBroadCasting; // 브로드 캐스팅 여부
	};

	static void AddHP(CCharacter *pChar, int iHPOffset);
	static void AddSP(CCharacter *pChar, int iSPOffset);
	static void AddExp(CPC *pPC, EXP iExp);
	static void AddMoney(CPC *pPC, __int64 iMoney);

	static void AddOz(CPC *pPC, int iCash);
	static void AddMile(CPC *pPC, int iMile);
	static void AddCash(CPC *pPC, int iCash, int iMile);

	static void AddFame(CPC* pPC, int iFame);
	//static UINT8 MakeStatusPackData(CCharacter *pChar, STATUS_CHANGE *tStatPack);
	static void AddItemExp(CPC *pPC, EXP iExp);

	// DB 저장 관련
	static void SavePetItemExp			(CPC* pPC);
	static void SaveEquipPetItemExp		(CPC* pPC);
	static void SaveEffectRemainTime	(CPC* pPC);
	static void SaveAndReleaseItem		(CPC* pPC);
	static void SavePCLogout			(CPC* pPC, UINT32 uiSessionID);
	static void SaveLogoutInfo			(CPC* pPC, UINT32 uiSessionID);

	static 	bool Speedup(CPC *pPC, int xRatio, int yRatio);
	static bool InitStatPoint(CPC *pPC); // StatPoint 초기화.

	// for status packet 
	static void SendPacket_SKILL_SC_INFOS(CPC *pPC, CHAR_SKILL& CharSkill);
	static bool SendPacket_SKILL_SD_ADD ( CPC *pPC, CSkillInfo *pSkill, CHAR_SKILL *pCharSkill);
	static void SendMovingStat		(CCharacter *pChar);
	static void SendUpdateStat		(CCharacter *pChar, UINT8 iNumOfStatInfo, STATUS_CHANGE tChangeInfo[], bool bBroadCasting = false);		// status type 에 해당 하는 패킷 pc,mon,npc의 스탯 
	static void SendUpdateStatEx	(CCharacter *pChar, UINT8 iNumOfStatInfo, STATUS_CHANGE_EX tChangeInfo[], bool bBroadCasting = false);			// 경험치/돈 능력치 동기화 : only pc
	static void SendRefreshStat	(CCharacter *pChar);	// 기본 능력치 동기화.
	static void SendPacketForEffect(CCharacter *pChar);	// Effect 에 의해서 능력치 동기화
	static void SendPacket_EFFECT_SD_SET(CPC* pPC, int iNumOfEffect, EFFECT_DATA EffectData[]); // UPDATE & ADD
	static void SendPacket_EFFECT_SD_DEL(CPC* pPC, int iNumOfEffect, EFFECT EffectData[]); // del

	static void SendLevelUp		(CPC *pPC);							// 레벨업 : only pc
	static int AddCharEffect(CCharacter *pChar, CEffectInfo * pEffectInfo, EFFECT_DATA &tEffectData, bool bEnabled, bool bAuraChild);
	static bool SetCharEffect(CPC* pPC, EFFECT_DATA &tEffectData, bool bEnabled);
	
	static bool Effect(CCharacter *pChar, CCharacter *pTargetChar, int iNumOfList, int pEffectList[], int iEffectLv, int iTargetCount, bool bAuraChild = false);
	static bool ApplyEffect(CCharacter *pCaster, CCharacter *pChar, CEffectInfo* pEffectInfo, EFFECT_DATA& EffectData, int iTargetCount, bool bAuraChild);
	static void	OnTriggerEffect(CCharacter *pChar, CCharacter *pTarget, CEffectInfo *pSrcEffectInfo, int iTriggerCondition1, int iTriggerCondition2);

	static bool OnEffect				(CCharacter *pChar,CCharacter* pTarget, CEffectInfo *pInfo, int iEffectLv, UINT32 iEffectIntanceID, int iTargetCount);
	static bool	OnEffectForAttackType	(CCharacter* pChar,CCharacter* pTarget, CEffectInfo *pInfo, int iEffectLv, int iTargetCount);
	static bool	OnEffectForStatusType	(CCharacter* pTarget, CEffectInfo *pInfo, int iEffectLv);
	static bool	OnEffectForEventType	(CCharacter* pChar,CCharacter* pTarget, CEffectInfo *pInfo, int iEffectLv);
	static bool	OnEffectForSkillType	(CCharacter* pTarget, CEffectInfo *pInfo);
	static bool	OnEffectForHealType		(CCharacter* pChar,CCharacter* pTarget, CEffectInfo *pInfo, int iEffectLv);
	static bool	OnEffectForDamageType	(CCharacter* pChar,CCharacter* pTarget, CEffectInfo *pInfo, int iEffectLv);
	static bool	OnEffectForAuraType		(CPC* pChar,CPC* pTarget, CEffectInfo *pInfo, EFFECT* pEffect);
	static bool	OnEffectForMobType		(CCharacter* pChar, CCharacter* pTarget, CEffectInfo *pInfo, int iEffectLv);
	static bool RecallToCaster			(CCharacter* pChar, CCharacter* pTarget);
	static bool OnEffectForWeddingType	(CCharacter* pTarget, CEffectInfo *pInfo, int iEffectLv);

	static void GetAroundRegions(CCharacter* pChar, SynchRegionSet& Region);
	static bool IsInRegions(CCharacter* pChar, UINT uiStageID, UINT uiMapGroupID, SynchRegionSet& Region);
	static void OnEffectByAura(CPC* pChar, CPC* pTarget, CEffectInfo* pEffectInfo, UINT8 iEffectLv);
	static void RefreshEffectToPartyByAllAura(CPC* pChar, CTeam* pTeam, GU_ID iGID);
	static void RemoveAuraChildEffect(CPC* pChar);									// pChar에게 걸려있는 오라효과 벗기기
	static void RemoveAuraChildEffectInParty(CPC* pChar, int iEffectID);			// pChar's All Aura의한 
	static void RemoveAllAuraChildEffectInParty(CPC* pChar, CTeam* pTeam,  SynchRegionSet& RegionSet );			// pChar's All Aura의한 

	static int GetAllAuraEffect(CPC* pChar, EFFECT Effect[]);
	static void GiveChildEffectByAllAura(CPC* pChar, int iAuraCount, EFFECT EffectList[], CPC* pTarget); // pChar's Give Effect through All Aura -> pTarget

	static LogicError Proc_CHAR_CS_CHANGE_CLASS(CPC* pPC, int iClassChangeID, TRASH_ITEM& tTrashItem);
	static bool Proc_CHAR_DS_CHANGE_CLASS(CPC* pPC, UINT8 iNumOfItem, DBPCItem tDBPCItem[], DBPCItem& DBTrashItem, TRASH_ITEM& tTrashItem);

	// Proc 4 NPC
	static int BuyFromNPC(CPC *pPC, CNPC *pNpc, int iShopID,  UINT8 iSlotIndex, ITEM &tItem);
	static bool DSBuyFromNPC(CPC *pPC, int iNpcID, int iShopID,  UINT8 iSlotIndex, __int64 iGMoney, DBPCItem*pDBItem);
	static int	 SellToNPC(CPC *pPC, CNPC *pNpc, int iShopID, CONTAINER_ITEM &tContainerItem);
	static bool DSSellToNPC(CPC *pPC, __int64 iGMoney, TRASH_ITEM *pTrashItem);
	static void Proc_ITEMSKILL_CS_SELL(CPC* pPC, CONTAINER_SLOT* pSkillItemPos, int iSkillID, CONTAINER_ITEM* pSellItem);

	// Skill
	static CSkill* AddSkill(CPC *pPC, CSkillInfo *pSkillInfo);

	static bool AddSkill(CPC *pPC, int iSkillID);
	static bool InitSkillPoint(CPC *pPC); // SkillPoint 초기화.
	static bool InitSkillAndSending(CPC *pPC); // SkillPoint 초기화 및 패킷 보내기
	static bool InitItemMixSkill(CPC *pPC, bool bInitExp = true);
	static bool InitSelectiveSkillPoint(CPC *pPC, UINT32 uiInitSave); // 선택적 스킬 초기화.
	static bool InitSelectiveSkillAndSending(CPC *pPC, UINT32 iInitSave); // 선택적 스킬 초기화 및 패킷 보내기.
	static bool SendSkillInfo(CPC *pPC);
	static bool UpgradeSkill(CPC *pPC, int iSkillID);
	static bool UseSkill(CPC *pPC, int iSkillID, UINT8 iFacing);
	static void SendPacket_ITEMSKILL_SC_USING(CPC* pPC, GLOBAL_STRING_ID ErrorID, ITEM_SP* pItemSP = NULL, int iSkillID = 0, LT_POSITION* pPCPos = NULL);
	static bool UseItemSkill(CPC *pPC, CONTAINER_SLOT* pItemPos, int iSkillID, UINT8 iFacing);
	static bool UsePassiveSkill(CPC *pPC, CSkill* pSkill);
	static bool ResetPassiveSkillStatus(CPC *pPC, int iSkillLv, int iNumOfStatus, STATUS_CMD _tStatCmd[]);
	static bool ApplyBuff(CCharacter *pChar, int iBuffLevel, int iNumOfEffect,EFFECT_DATA EffectData[]);
	static bool CheckBuff(CCharacter *pChar, bool bBuffCheck, int iEffectLv, int iNumOfEffect,int iEffectID[]);
	//static bool CheckUpgradeRequireStat(CPC *pPC, CSkillInfo *pSkill, int iSkillLv);
	static bool CheckUseSkill(CPC *pPC, CSkillInfo *pSkill, int iSkillLv);
	static bool CheckUseMotion(CPC *pPC, CMotionInfo *pMotion); /* 시전자가 스킬발동 가능한지 체크*/
	static bool CheckEffectEnable(CCharacter *pChar, CEffectInfo *pEffect,int iEffectLv); //이팩트 부착 성공후 효과값의 활성화 관련
	static bool CheckEffect(CCharacter *pChar, CEffectInfo *pEffectInfo, int iEffectLv); // 이팩트 부착 성공실패 관련
	static bool CheckAction(CCharacter *pChar, ACTION_CHECK &CompAction);
	static bool CheckItemKind(CCharacter *pChar, ITEM_POS_KIND &CompItemKind);
	static void SetCasting(CCharacter *pChar, int iEffectLv, CMotionInfo *pMotionInfo, TIMER_CALLBACK fn);
	static int CastingDelayedStart(CCharacter *pChar);
	static void ExtendSkillPoint(CPC *pPC, int iAddExtendSkillPoint);
	static void Proc_SKILL_CS_OFFTOGGLE(CPC *pPC, int iSkillID);
	static GLOBAL_STRING_ID Proc_SKILL_CS_LEARN(CPC *pPC, int iSkillID, TRASH_ITEM& tTrashItem, int iUsingEly);

	static bool UseWeddingSkill(CPC *pPC, int iSkillID, UINT8 iFacing);

	// skill effect
	static bool CheckSkillEffect(LPVOID lpData,UINT64 uiTimerID, LPVOID lpExtraData);
	static bool SkillEffectStart(LPVOID lpData,UINT64 uiTimerID, LPVOID lpExtraData);
	
	// motion effect
	static bool MotionEffect(CCharacter* pCharacter, int iMotionID, int iOldMotionID);
	static bool EffectStart(LPVOID lpData,UINT64 uiTimerID, LPVOID lpExtraData); 
	static bool CheckMotionEffect(LPVOID lpData,UINT64 uiTimerID,LPVOID lpExtraData);


	// 이팩트 값 무효화
	static bool DisableEffectByActionChange	(CCharacter *pChar, UINT64 iAction);
	static bool DisableEffectByItemChange		(CCharacter *pChar, UINT8 iChangedSlot, ITEM_KIND CurrKind);
	static bool DisableEffectList				(CCharacter *pChar, int iCount, EFFECT RmEffect[]);

	// 무효화 값 유효화
	static bool EnableEffectByActionChange		(CCharacter *pChar, UINT64 iAction);
	static bool EnableEffectByItemChange		(CCharacter *pChar, UINT8 iChangedSlot, ITEM_KIND CurrKind);
	static bool EnableEffectList				(CCharacter *pChar, int iCount, EFFECT RmEffect[]);

	// 이팩트 지우기
	static bool RemoveEffectByEffectID			(CCharacter *pChar, int iNumOfEffect, int iEffectID[]);
	static void RemoveEffectByToggleItemSkill	(CCharacter *pChar, CItemInfo* pItemInfo);
	static bool RemoveEffectByActionChange		(CCharacter *pChar, UINT64 iAction);
	static bool RemoveEffectByItemChange		(CCharacter *pChar, UINT8 iChangedSlot, ITEM_KIND CurrKind);
	static bool RemoveEffectList				(CCharacter *pChar, int iNumOfEff, EFFECT RmEffect[]);

	static bool RemoveEffect(LPVOID lpData,UINT64 /*uiTimerID*/, LPVOID lpExtraData);
	static bool RepeatEffect(LPVOID lpData,UINT64 uiTimerID, LPVOID lpExtraData);


	static void SendEffectInfo(GU_ID iCaster, CCharacter *pChar, unsigned short  iNumofEffect, EFFECT_DATA EffectData[] );
	static void SendEffectRemove(CCharacter *pChar, unsigned short iNumofEffect, unsigned int iInstanceEffectID[] );
	static void SendEffectList(CPC *pPC);

	// about quick slot
	static void SendQuickSlotInfo(CPC *pPC);

	//	랙箇角뤠槨GM
	static void SendGMStatus(CPC *pPC);

// Start Item 
#define MAX_TRASH 4 // 아이템 사용/팔기/거래등에 의해서 한번에 만들어 질수 있는 최대 TRASH_ITEM 갯수. 현재는 유저간 거래가 가장 많다.

	static bool IsEquipProc(CONTAINER_TYPE ContainerType);

	// Packet 보내기
	static void SendPacket_CONTAINER_INFO	( CPC *pc,		CONTAINER_ITEM *					);
	static void SendPacket_CONTAINER_INFOS	( CPC *pc,		CONTAINER_ITEM_LIST *pList			);
	static void SendPacket_CHANGE_SLOT		( CPC *pc,		CHANGE_SLOT *tSlotItem				);
	static void SendPacket_TRASH			( CPC *pc,		UINT8 iNumOfTrashItem, TRASH_ITEM pTrashItem[] );
	static void SendPacket_ITEM_SC_DIVIDE	( CPC* pPC,		GLOBAL_STRING_ID ErrorID, TRASH_ITEM* pTrashItem, CONTAINER_ITEM* pContainerItem );
	static void SendPacket_NPC_SHOP_SC_BUY	( CPC *pPC,		GLOBAL_STRING_ID ErrorID );
	static void SendPacket_FIGURE_INFOS		( CPC *pc,		CONTAINER_ITEM_LIST *pItemList		);
	static void SendPacket_LOOTING			( CPC *pc,		GU_ID iLootingBagID, GLOBAL_STRING_ID ErrorID, LOOTING_ITEM *pLootingItem, GU_ID ActCharGUID = 0, UINT8 byRare = 0 );
	static void SendToggleWeaponSet			( CPC *pc,		RESULTCODE iError, UINT8 iActiveWeaponSet);
	static bool SendContainerSlotItemInfo	( CPC *pc,		CONTAINER_TYPE ContainerType, UINT8 iSlot );
	static void SendPacket_ITEM_SC_DESTROY_BY_TIME(CPC *pc, TRASH_ITEM* pTrashItem);
	static void SendPacket_ITEM_SC_ENCHANT(CPC *pPC, GLOBAL_STRING_ID ErrorID, int iEnchantID, UINT8 iEnchanted = false);
	static void SendPacket_ITEM_SC_UPGRADE(CPC *pPC, GLOBAL_STRING_ID ErrorID, int iUpgradeID, UINT8 iUpgraded = false);
	static void SendPacket_ITEM_SC_MIX(CPC *pPC, GLOBAL_STRING_ID ErrorID, UINT8 iMixd, int iMixID = 0,UINT8 iNumOfMeterial = 0, TRASH_ITEM stMeterial[] = NULL, CONTAINER_ITEM* stResult = NULL);
	static void SendPacket_ITEM_SC_ADDTIME(CPC *pPC, int iItemAddTimeID, GLOBAL_STRING_ID ErrorID, ITEM_LIFETIME* pItemLifeTime = NULL);
	static void SendPacket_ITEM_SD_UPDATE_LIFETIME(CPC* pPC, int iNumOfItem, DBPCItem tDBPCItem[]);
	// 유효기간 만료
	static void SendPacket_ITEM_SC_EXPIRE(CPC *pPC, CONTAINER_SLOT* pItemPos);
	// 아이템경험치 변경
	static void SendPacket_ITEM_SD_ITEMEXP(INT64 iItemNo, INT64 iItemExp);
	static void SendPacket_ITEM_SC_ITEMEXP(CPC *pPC, ITEM_EXP* pItemExp);
	// 아이템SP 변경
	static void SendPacket_ITEM_SD_ITEMSP(INT64 iItemNo, INT16 sItemSP);
	static void SendPacket_ITEM_SD_ADDSP(INT64 iMainItemNo, INT16 sMainItemSP, INT64 iMaterialItemNo, UINT8 byMaterialItemCount);
	static void SendPacket_ITEM_SC_EFFECTUPGRADE(CPC *pPC, GLOBAL_STRING_ID ErrorID, int iUpgradeID, UINT8 iUpgraded = false);	// add by zjp 2008-09-04

	//////////////////////////////////////////////////////////////////////////
	//
	// Logical 영역
	//
	// 
	static void ReserveTimeTypeItemExpire(CItem* pItem, CPC *pPC,int iAddtionalSec = 0);	// 유효기간만료
	static bool ExpireItemByTime(LPVOID pData,UINT64 uiTimerID,LPVOID pExtraData) ;			// 유효기간만료

	// Worker Thread 에서 호출함.
	static bool ExtendedContainer(CPC *pPC, CONTAINER_TYPE ContainerType,int iOptionalSlotCnt);
	static void SendExtendedContainer(CPC *pPC);

	//
	void Test(CPC *pc);
	static void SendItemInfo			( CPC *pc );
	static int Looting				( CPC *pc, CLootingBag *pLootingBag, LOOTING_ITEM *tLootingItem);

	static void DSLooting			( CPC *pc, GU_ID iBagID, LOOTING_ITEM *tLootingItem, DBPCItem *pContainerItem);
	static void DSDivideItem		( CPC *pc, DBPCItem *pcItem,DBPCItem *pcItem2, TRASH_ITEM *tTrashItem);
	static void DSChangeSlotCount	(CPC *pc, DBPCItem *pcItem,DBPCItem *pcItem2 , CHANGE_SLOT *pChangeSlot);

	static void UpdateDBQuickSlot	( CPC *pc );
	static int	Trash				( CPC *pc, TRASH_ITEM *tTrashItem);
	static bool TrashItem(CPC* pPC, CItemInfo* pItemInfo, TRASH_ITEM* pTrashItem, int iLogType, bool bLogging);
	static bool ChangeSlot			( CPC *pc, CHANGE_SLOT *tChangeSlot);
	static bool ChangeItemPosition ( CPC *pc, 
		const CONTAINER_TYPE SrcContainerType, const UINT8 iSrcSlot, CItem *pSrcItem,
		const CONTAINER_TYPE DestContainerType, const UINT8 iDestSlot, CItem *pDestItem);
	static bool DivideItem			( CPC *pc, CHANGE_SLOT *tChangeSlot);
	static int CreateItem			( CPC *pc, CONTAINER_TYPE ContainerType, ITEM &rItem, bool bClear=true);
	static int  UseItem				( CPC *pc, CCharacter *pTargetChar, CONTAINER_SLOT &ContainerSlot); // 소비 아이템
	static int  UseChatItem			( CPC* pc,	CONTAINER_SLOT& UsingItemPos, ITEMNO iUsingItemNo, BROADCAST_SCOPE iScope, TCHAR* szMsg)	;
	static int  UseCheatItem_Where  ( CPC *pc, char *pTargetChar,CONTAINER_SLOT &ContainerSlot,UINT32 uiSeq,int iWhereID);
	static int  UseItem_MsgBoard	( CPC *pc, CONTAINER_SLOT &ContainerSlot, INT iPosX, INT iPosY, UINT8 uiType, char * szMsg);	
	static int  UseItem_DelMsgBoard	( CPC *pc, CONTAINER_SLOT &ContainerSlot, GU_ID guid);	
	static int  UseCheatItem_Trace	( CPC *pc, char *pTargetChar,CONTAINER_SLOT &ContainerSlot);

	static void EquipProc			( CPC *pPC,CHANGE_SLOT *tChangeInfo);
	static void ToggleWeaponSet		( CPC *pc );  // [13,14]와 [15,16]의 활성화 토글
	static bool ReqContainerInfos	( CPC *pPC /* 요청자 */, CPC *pTargetPC, CONTAINER_TYPE iTargetContainer);
	static bool ReqFigureInfos		( CPC *pReqPC /* 요청자 */, CPC *pPC, INT8 iNumOfContainer , CONTAINER_TYPE iTargetContainer[]);
	static bool CheckHaveItemInInventory(CPC* pPC, ITEMID ItemID, UINT8 uiStackCount, UINT8 uiMaxDivideItem  = 0);
	static bool CheckHaveItemInEquip(CPC* pPC, CONTAINER_TYPE eContainerType, UINT8 iSlotIndex );
	static bool CheckHaveItemMotionInEquip(CPC* pPC, CONTAINER_TYPE eContainerType, UINT8 iSlotIndex, int iMotionTypeID );

	//	劤藤속돨좔莖츱즈 2008-8-18 ,侊價츰
	static int  ChatUseCash(CPC* pc, CSessionContext* pSessionContext,CONTAINER_SLOT& UsingItemPos, ITEMNO iUsingItemNo, BROADCAST_SCOPE iScope, TCHAR* szMsg, ITEMID itemID);

	static GLOBAL_STRING_ID Proc_ITEM_CS_ADDTIME( CPC *pPC, int iItemAddTimeID, CONTAINER_TYPE iMainContainerType, UINT8 iMainContainerSlot, ITEMNO iMainItemNo, 
		CONTAINER_TYPE iMaterialContainerType, UINT8 iMaterialContainerSlot, ITEMNO iMaterialItemNo, UINT8 iMaterialItemCount);
	static void SendPacket_ITEM_SC_ADDSP(CPC* pPC, GLOBAL_STRING_ID ErrorID, ITEM_SP* pItemSP);
	static void Proc_ITEM_CS_ADDSP(CPC* pPC, CONTAINER_SLOT* pMainItemPos, ITEMNO iMainItemNo, CONTAINER_SLOT* pMaterialItemPos, ITEMNO iMaterialItemNo);

	static GLOBAL_STRING_ID CheckOptEnchantMainItem(CItem* pMainItem, CItemInfo *pMainItemInfo, CEnchantInfo *pEnchantInfo);
	static GLOBAL_STRING_ID CheckEnchantMaterialItem(const ITEM& MaterialItem, CItemInfo *pMaterialItemInfo, CEnchantInfo *pEnchantInfo);

	static bool AvailableMoveItemsToOtherPlayer( CPC *pSrcPC,UINT8 iSrcNumOfContainerSlot, DBPCItem DBItem[], CPC *pDestPC);
	static void MoveItemsToEmptySlot(CPC *pSrcPC,UINT8 iSrcNumOfContainerSlot,DBPCItem pDBItem[] , CPC *pDestPC);
	static bool  ChangeSlotPC2PC	( CPC *pPC1,UINT8 iNumOfContainerSlot1, DBPCItem pDBItem1[], 
		CPC *pPC2,UINT8 iNumOfContainerSlot2,  DBPCItem pDBItem2[]  ); // pc 간 복수개의 아이템을 교환하고 싶을때.. 

	static void SendEquip(CPC *pPC, CHANGE_SLOT *tChangeInfo, ITEMID tItemID, bool bExpire = false);
	static bool SendSaveLastLoginTime	( CPC *pc );

	// 옵션 붙이기
	static bool MakeItemOption(ITEMID iItemID, int iRare, ITEM *pItemData, CItemInfo* pItemInfo);
	static bool Logging_Storage(CPC *pPC,CContainer *pSrcContainer, CContainer *pDestContainer, CItem *pItem, CItemInfo *pItemInfo, int iCount);

	static void ConvertItemToItemData(const ITEM* pItem, ITEM_DATA *pItemData);
	static void ConvertItemDataToItem(const ITEM_DATA* pItemData, ITEM *pItem);

	// 인첸트/업그레이드/MIX
	static GLOBAL_STRING_ID Proc_ITEM_CS_ENCHANT( CPC *pPC, int iEnchantID, 
				CONTAINER_TYPE iMainContainerType, UINT8 iMainContainerSlot, ITEMNO iMainItemNo, 
				CONTAINER_TYPE iMaterialContainerType, UINT8 iMaterialContainerSlot, ITEMNO iMaterialItemNo, UINT8 iMaterialItemCount);
	static GLOBAL_STRING_ID Proc_ITEM_CS_UPGRADE( CPC *pPC, int iUpgradeID, 
				CONTAINER_TYPE iMainContainerType, UINT8 iMainContainerSlot, ITEMNO iMainItemNo, 
				UINT8 iNumOfMaterial, MATERIAL_DATA MaterialItemData[]);
	// {{{ 2008-11-23 add by zjp
	static GLOBAL_STRING_ID Proc_ITEM_CS_ENCHANT( CPC *pPC, int iEnchantID, 
				CONTAINER_TYPE iMainContainerType, UINT8 iMainContainerSlot, ITEMNO iMainItemNo, 
				CONTAINER_TYPE iMaterialContainerType, UINT8 iMaterialContainerSlot, ITEMNO iMaterialItemNo, UINT8 iMaterialItemCount,
				UINT8 iNumOfOpt, MATERIAL_DATA OptItemData[]);
	static GLOBAL_STRING_ID Proc_ITEM_CS_UPGRADE( CPC *pPC, int iUpgradeID, 
				CONTAINER_TYPE iMainContainerType, UINT8 iMainContainerSlot, ITEMNO iMainItemNo, 
				UINT8 iNumOfMaterial, MATERIAL_DATA MaterialItemData[],
				UINT8 iNumOfOpt, MATERIAL_DATA OptItemData[]);
	// }}} 2008-11-23 add by zjp

	static GLOBAL_STRING_ID Proc_ITEM_CS_MIX( CPC *pPC, int iMixID, UINT8 iNumOfMaterial, MATERIAL_DATA MaterialItemData[]);
	static void Proc_ITEM_DS_MIX(CPC* pPC, UINT8 iSuccessed, int iMixID, DBPCItem& tDBPCItem, UINT8 iNumOfMeterial, DBPCItem MaterialItem[], TRASH_ITEM tMeterialTrash[]);
	// {{{ add by zjp 2008-09-04
	static GLOBAL_STRING_ID Proc_ITEM_CS_EFFECTUPGRADE( CPC *pPC, int iUpgradeID, 
				CONTAINER_TYPE iMainContainerType, UINT8 iMainContainerSlot, ITEMNO iMainItemNo, 
				UINT8 iNumOfMaterial, MATERIAL_DATA MaterialItemData[]);
	// }}} add by zjp 2008-09-04


//////////////////////////////////////////////////////////////////////////
//
//	PCStatus
//

public:
	static void SendPacket_PCSTATUS_SD_MONEY(CPC* pPC, UINT64 uiMoney);
	static void SendPacket_PCSTATUS_SD_EXP(CPC* pPC, EXP Exp);
	static void SendPacket_PCSTATUS_SD_POS(UINT32 CharID, PCSTATUS_POS* pPos);
	static void SendPacket_PCSTATUS_SD_LEVELUPDOWN(CPC* pPC, EXP Exp, UINT16 uiLV, short sSkillPoint);
	static void SendPacket_PCSTATUS_SD_LOGOUT(CPC* pPC, DBDataPC * pDBDataPC, UINT32 uiSessionID,__int64 iStorageMoney, PVP_STATUS& stPVPStatus);
	static void SendPacket_PCSTATUS_SD_FAME(CPC* pPC, short sFame);
	static void SendPacket_PCSTATUS_SD_TITLEID(CPC* pPC, UINT32 uiTitleID);
	static void SendPacket_PCSTATUS_SD_CHARINFO_LEVELUP(WORLD_ID worldID,TCHAR* pszCharName, UINT8 iClassType, UINT16 uiLevel,UINT64 uiMoney,UINT64 uiStorageMoney,UINT64 uiExp, PVP_STATUS& stPVPStatus);
	static void SendPacket_PCSTATUS_SD_PREVIOUS_POS(CPC* pPC, PCSTATUS_POS* pPos);

public:
	static void Proc_PCSTATUS_SD_MONEY(CHARID CharID, UINT64 uiMoney);
	static void Proc_PCSTATUS_SD_EXP(CHARID CharID, EXP Exp);
	static void Proc_PCSTATUS_SD_POS(CHARID CharID, PCSTATUS_POS* pPos);
	static void Proc_PCSTATUS_SD_LEVELUPDOWN(CHARID CharID, EXP Exp, UINT16 uiLV,short sSkillPoint, short Stat[],TCHAR* pszCharName);
	static void Proc_PCSTATUS_SD_LOGOUT(CHARID CharID, DBDataPC * pDBDataPC,__int64 iStorageMoney, PVP_STATUS& stPVPStatus);
	static void Proc_PCSTATUS_SD_FAME(CHARID CharID, short sFame);
	static void Proc_PCSTATUS_SD_TITLEID(CHARID CharID, UINT32 uiTitleID);
	static void Proc_PCSTATUS_SD_CHARINFO_LEVELUP(WORLD_ID worldID,TCHAR* pszCharName, UINT8 ClassType, short uiLevel,__int64 uiMoney,__int64 uiStorageMoney,__int64 uiExp, PVP_STATUS& stPVPStatus);
	static void Proc_PCSTATUS_SD_PREVIOUS_POS(CHARID CharID, PCSTATUS_POS* pPos);
//
//	PCStatus
//
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
//
//	Storage
//

public:
	static void SendPacket_STORAGE_SC_INMONEY(CPC* pPC, UINT64 uiMoney, UINT64 uiStorageMoney);
	static void SendPacket_STORAGE_SC_OUTMONEY(CPC* pPC, UINT64 uiMoney, UINT64 uiStorageMoney);
	static void SendPacket_STORAGE_SD_MONEY(CPC* pPC, UINT64 uiMoney, UINT64 uiStorageMoney);

public:
	static void Proc_STORAGE_CS_INMONEY(CPC *pPC, __int64 iMoney);
	static void Proc_STORAGE_CS_OUTMONEY(CPC *pPC, __int64 iMoney);
	static void Proc_STORAGE_SD_MONEY(USERID UserID, CHARID CharID, UINT64 uiMoney, UINT64 uiStorageMoney);
	// 潼흙뎠품陋구돨녘膠돨圈玖斤口
	static void SendPacket_PET_SD_LoadActivePet(CPC* pPC);

//
//	Storage
//
//////////////////////////////////////////////////////////////////////////



//////////////////////////////////////////////////////////////////////////
//
//	Trade
//

public:
	static void SendPacket_TRADE_SC_REQUEST(CPC* pPC, GU_ID SrcCharGUID, char* pszSrcCharName, GU_ID DstCharGUID, char* pszDstCharName, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_TRADE_SC_RESPONSE(CPC* pPC, GU_ID SrcCharGUID, char* pszSrcCharName, GU_ID DstCharGUID, char* pszDstCharName, UINT8 byAccept, GLOBAL_STRING_ID ErrorID);
#ifndef __USE_TRADE_CASH
	static void SendPacket_TRADE_SC_PUSHMONEY(CPC* pPC, GU_ID ActCharGUID, UINT64 uiMoney);
#else
	static void SendPacket_TRADE_SC_PUSHMONEY(CPC* pPC, GU_ID ActCharGUID, UINT64 uiMoney, int iCash, int iMile);
#endif
	static void SendPacket_TRADE_SC_PUSHITEM(CPC* pPC, GU_ID ActCharGUID, TRADE_ITEM* pTradeItem, ITEM* pItem);
	static void SendPacket_TRADE_SC_POPITEM(CPC* pPC, GU_ID ActCharGUID, SLOT_INDEX TradeSlotIndex);
#ifdef __ADD_PCTRADE
	static void SendPacket_TRADE_SC_WAIT(CPC* pPC, GU_ID ActCharGUID, UINT8 byAllWait);
#endif
	static void SendPacket_TRADE_SC_ACCEPT(CPC* pPC, GU_ID ActCharGUID, UINT8 byFinish, GLOBAL_STRING_ID ErrorID = 0, GU_ID ErrCharGUID = 0);
	static void SendPacket_TRADE_SD_ACCEPT(CPC* pActPC, UINT64 uiActMoney, int iActItemCnt, DBPCItem* pActDBPCItem, CPC* pRcvPC, UINT64 uiRcvMoney, int iRcvItemCnt, DBPCItem* pRcvDBPCItem);
	static void SendPacket_TRADE_SC_CANCEL(CPC* pPC, GU_ID ActCharGUID);

public:
	static void Proc_TRADE_CS_REQUEST(CPC* pSrcPC, GU_ID DstCharGUID,UINT32 uiRequestCount);
	static void Proc_TRADE_CS_RESPONSE(CPC* pDstPC, UINT8 byAccept);

#ifndef __USE_TRADE_CASH
	static void Proc_TRADE_CS_PUSHMONEY(CPC* pActPC, UINT64 uiMoney);
#else
	static void Proc_TRADE_CS_PUSHMONEY(CPC* pActPC, UINT64 uiMoney, int iCash, int iMile);
#endif

	static void Proc_TRADE_CS_PUSHITEM(CPC* pActPC, TRADE_ITEM* pTradeItem);
	static void Proc_TRADE_CS_POPITEM(CPC* pActPC, SLOT_INDEX TradeSlotIndex);
#ifdef __ADD_PCTRADE
	static void Proc_TRADE_CS_WAIT(CPC* pActPC);
#endif
	static void Proc_TRADE_CS_ACCEPT(CPC* pActPC);
	static void Proc_TRADE_SD_ACCEPT(USERID ActUserID, CHARID ActCharID, UINT64 uiActMoney, DBPCItem* pActDBPCItem, USERID RcvUserID, CHARID RcvCharID, UINT64 uiRcvMoney, DBPCItem* pRcvDBPCItem);
	static void Proc_TRADE_CS_CANCEL(CPC* pActPC);

public:
	static void GetCheckItemListForTrade(CPC* pActPC, DBPCItem arrActDBPCItem[], UINT8& byActDBPCItemCnt, CPC* pRcvPC, DBPCItem arrRcvDBPCItem[], UINT8& byRcvDBPCItemCnt);
	static bool CheckMoney(GU_ID& ErrCharGUID, CPC* pActPC, CPC* pRcvPC);
	static bool CheckItemListForTrade(GU_ID& ErrCharGUID, CPC* pActPC, DBPCItem arrActDBPCItem[], UINT8 byActDBPCItemCnt, CPC* pRcvPC, DBPCItem arrRcvDBPCItem[], UINT8 byRcvDBPCItemCnt);
	static bool CheckInterval(CPC* pSrcPC, CPC* pDstPC);

	static bool CheckCash(GU_ID& ErrCharGUID, CPC* pActPC, CPC* pRcvPC);

//
//	Trade
//
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
//
//	Title
//

public:
	static void SendPacket_TITLE_SC_LIST(CPC* pPC);
	static void SendPacket_TITLE_SD_INSERT(CPC* pPC, UINT32 uiTitleID);
	static void SendPacket_TITLE_SC_INSERT(CPC* pPC, UINT32 uiTitleID);
	static void SendPacket_TITLE_SC_CHANGE(CPC* pPC, UINT32 uiTitleID);

public:
	static void Proc_TITLE_SD_INSERT(CHARID CharID, UINT32 uiTitleID);
	static void Proc_TITLE_CS_CHANGE(CPC* pPC, UINT32 uiTitleID);
	static bool AddTitle(CPC *pPC, UINT32 uiTitleID);
	static bool CheckHaveTitle(CPC *pPC, UINT32 uiTitleID);
	static bool SetEffectByTitle(CPC *pPC, TITLEINFO* pTitleInfo);
	static bool UnsetEffectByTitle(CPC *pPC, TITLEINFO* pTitleInfo);
	static bool SetEffectByTitleForLogin(CPC *pPC);

//
//	Title
//
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
//
//	Quest
//

public:
	static void SendPacket_MISSION_SC_LIST(CPC* pPC);
	static void SendPacket_MISSION_SC_UPDATE(CPC* pPC, MISSION* pMission);
	static void SendPacket_MISSION_SC_ACTION(CPC* pPC, UINT32 uiActionID);
	static void SendPacket_MISSION_SD_INSERT(CPC* pPC, MISSION* pMission);
	static void SendPacket_MISSION_SD_UPDATE(CPC* pPC, MISSION* pMission);
	static void SendPacket_MISSION_SD_DELETE(CPC* pPC, MISSION* pMission);
	static void SendPacket_QUEST_SC_LIST(CPC* pPC);
	static void SendPacket_QUEST_SD_ACCEPT(CPC* pPC, QUEST* pQuest, int iItemCnt, DBPCItem* pDBPCItem);
	static void SendPacket_QUEST_DS_ACCEPT(INSTANCE_ID InstanceID, UINT8 uiResult, QUEST* pQuest, int iItemCnt, DBPCItem* pDBPCItem);
	static void SendPacket_QUEST_SC_ACCEPT(CPC* pPC, GLOBAL_STRING_ID ErrorID, QUEST* pQuest);
	static void SendPacket_QUEST_SD_CANCEL(CPC* pPC, QUEST* pQuest);
	static void SendPacket_QUEST_SC_CANCEL(CPC* pPC, UINT32 uiQuestID);
	static void SendPacket_QUEST_SD_FINISH(CPC* pPC, QUEST* pQuest, int iDBPCDelItemCnt, DBPCItem* pDBPCDelItem, int iRewardID, INT64 iExp, INT64 iEly, int iFame, int iItemCnt, DBPCItem* pDBPCItem);
	static void SendPacket_QUEST_DS_FINISH(INSTANCE_ID InstanceID, UINT8 uiResult, QUEST* pQuest, int iDBPCDelItemCnt, DBPCItem* pDBPCDelItem, int iRewardID, int iItemCnt, DBPCItem* pDBPCItem);
	static void SendPacket_QUEST_SC_FINISH(CPC* pPC, GLOBAL_STRING_ID ErrorID, QUEST* pQuest);
	static void SendPacket_QUEST_SC_SHARE(CPC* pPC, GLOBAL_STRING_ID ErrorID, char* pszRcvCharName);
	static void SendPacket_QUEST_SC_SHARE_RECV(CPC* pPC, UINT32 uiQuestID, INT32 iActCharID);
	static void SendPacket_QUEST_SD_ACCEPT2(CPC* pPC, QUEST* pQuest, int iItemCnt, DBPCItem* pDBPCItem, UINT8 byAcceptType);
	static void SendPacket_QUEST_DS_ACCEPT2(INSTANCE_ID InstanceID, UINT8 uiResult, QUEST* pQuest, int iItemCnt, DBPCItem* pDBPCItem, UINT8 byAcceptType);
	static void SendPacket_QUEST_SC_ACCEPT2(CPC* pPC, GLOBAL_STRING_ID ErrorID, QUEST* pQuest = NULL, UINT8 byAcceptType = 0);

public:
	static void Proc_MISSION_CS_ACTION(CPC* pPC, UINT32 uiActionID);
	static void Proc_MISSION_SD_INSERT(CHARID CharID, MISSION* pMission);
	static void Proc_MISSION_SD_UPDATE(CHARID CharID, MISSION* pMission);
	static void Proc_MISSION_SD_DELETE(CHARID CharID, MISSION* pMission);
	static void Proc_QUEST_CS_ACCEPT(CPC* pPC, int iNpcID, UINT32 uiQuestID,CPacketMsg* pPacketMsg); 
	static void Proc_QUEST_SD_ACCEPT(INSTANCE_ID InstanceID, USERID UID, CHARID CharID, QUEST* pQuest, int iItemCnt, DBPCItem* pDBPCItem);
	static void Proc_QUEST_DS_ACCEPT(CPC* pPC, UINT8 uiResult, QUEST* pQuest, int iItemCnt, DBPCItem* pDBPCItem);
	static void Proc_QUEST_CS_CANCEL(CPC* pPC, UINT32 uiQuestID);
	static void Proc_QUEST_SD_CANCEL(CHARID CharID, QUEST* pQuest);
	static void Proc_QUEST_CS_FINISH(CPC* pPC, int iNpcID, UINT32 uiQuestID, UINT8 byRank, UINT8 byReward);
	static void Proc_QUEST_SD_FINISH(INSTANCE_ID InstanceID, USERID UID, CHARID CharID, QUEST* pQuest, int iDBPCDelItemCnt, DBPCItem* pDBPCDelItem, int iRewardID, INT64 iExp, INT64 iEly, int iFame, int iItemCnt, DBPCItem* pDBPCItem);
	static void Proc_QUEST_DS_FINISH(CPC* pPC, UINT8 uiResult, QUEST* pQuest, int iDBPCDelItemCnt, DBPCItem* pDBPCDelItem, int iRewardID, int iItemCnt, DBPCItem* pDBPCItem);
	static void Proc_QUEST_CS_SHARE(CPC* pPC, UINT32 uiQuestID);
	static bool Proc_QUEST_CS_ACCEPT2(CPC* pPC, UINT8 byAcceptType, INT32 iValue, UINT32 uiQuestID,CPacketMsg* pPacketMsg);
	static void Proc_QUEST_SD_ACCEPT2(INSTANCE_ID InstanceID, USERID UID, CHARID CharID, QUEST* pQuest, int iItemCnt, DBPCItem* pDBPCItem, UINT8 byAcceptType);
	static void Proc_QUEST_DS_ACCEPT2(CPC* pPC, UINT8 uiResult, QUEST* pQuest, int iItemCnt, DBPCItem* pDBPCItem, UINT8 byAcceptType);

public:
	static void CheckEventMission(CPC *pPC, int iMapEventID);
	static bool CheckHaveItemForMission(CPC* pPC, ITEMID ItemID, UINT8 uiStackCount);
	static bool MakeAcquisitionItemForQuest(CPC* pPC, QUESTINFO* pQuestInfo, int* pItemCnt, DBPCItem* pDBPCItem);
	static bool MakeConsumptionItemForQuest(CPC* pPC, QUESTINFO* pQuestInfo, int* pItemCnt, DBPCItem* pDBPCItem);
	static bool MakeReward(CPC* pPC, QUESTINFO* pQuestInfo, UINT8 byRank, UINT8 byReward, int* pRewardID, INT64* pExp, INT64* pEly, int* pFame, int* pItemCnt, DBPCItem* pDBPCItem);
	static bool MakeTrashItemForQuest(CPC* pPC, int iDBPCDelItemCnt, DBPCItem* pDBPCDelItem, TRASH_ITEM * pTrashItem);
	static bool CheckQuestAcceptType(QUESTINFO* pQuestInfo, UINT8 byAcceptType);
//
//	Quest
//
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
//
//	Npc
//

public:
	static void SendPacket_CUTIN_SC_OPEN(CPC* pPC);
	static void SendPacket_CUTIN_SC_CLOSE(CPC* pPC);

public:
	static void Proc_CUTIN_CS_OPEN(CPC* pPC, int iNpcID);
	static void Proc_CUTIN_CS_CLOSE(CPC* pPC, int iNpcID);
	static bool Proc_NPC_CS_PORTAL(CPC* pPC, int iNpcID, int iNpcEventIndex, int iPortalIndex,int iPortalID, TRASH_ITEM& tTrashItem, ITEMNO iUsingItemNo, int iUsingEly);

	
	static bool Proc_NPC_CS_REWARD(CPC* pPC, int iNpcID, int iNpcRewardGroupID,  int iRewardIndex ,int iNumOfReqItem, TRASH_ITEM tTrashItem[], ITEMNO iUsingItemNo[], int iUsingEly, int iUsingPVPPoint);
	static void Proc_NPC_DS_REWARD(CPC* pPC, __int64 iGMoney, int NumOfItem, DBPCItem tDBPCItem[], int iNumOfTrash, DBPCItem DBTrashItem[], TRASH_ITEM tTrashItem[], int iPVPPoint);

//
//	Npc
//
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//
// Gift Box
//

	static GLOBAL_STRING_ID Proc_GIFT_CS_LIST(CPC *pPC);
	static int Proc_GIFT_CS_GET(CPC *pPC, __int64 iGiftNO);
	static void Proc_GIFT_DS_LIST(CPC *pPC, int iNumGift, USER_GIFT tUserGift[]);
	static void Proc_GIFT_DS_GET(CPC *pPC, __int64 iGiftNO, __int64 iGMoney, int iNum, DBPCItem *tDBPCItem);


//
// Gift Box
//
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//
//	Team
//

public:
	static void SendPacket_TEAM_GM_REQUEST(CPC* pPC, char* pszRcvCharName);
	static void SendPacket_TEAM_GM_REQUEST_RECV(UINT16 wActServerID, INSTANCE_ID ActPCIID, char* pszRcvCharName, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_TEAM_SC_REQUEST(CPC* pPC, char* pszCharName, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_TEAM_GM_JOIN(CPC* pPC, char* pszActCharName);
	static void SendPacket_TEAM_SC_JOIN(CPC* pPC, char* pszActCharName, GU_ID RcvCharGUID, char* pszRcvCharName, GLOBAL_STRING_ID ErrorID, UINT8 byLootingRule = 0, int iCnt = 0, TEAM_MEMBER* pTeam_Member = NULL);
	static void SendPacket_TEAM_GM_SECEDE(CPC* pPC);
	static void SendPacket_TEAM_SC_SECEDE(CPC* pPC, GU_ID ActCharGUID);
	static void SendPacket_TEAM_SC_SECEDE2(CPC* pPC, INT32 iActCharID);
	static void SendPacket_TEAM_GM_EXPEL(CPC* pPC, INT32 iRcvCharID);
	static void SendPacket_TEAM_SC_EXPEL(CPC* pPC, GU_ID RcvCharGUID);
	static void SendPacket_TEAM_SC_EXPEL2(CPC* pPC, INT32 iRcvCharID);
	static void SendPacket_TEAM_GM_CHANGECAPTAIN(CPC* pPC, INT32 iRcvCharID);
	static void SendPacket_TEAM_SC_CHANGECAPTAIN(CPC* pPC, GU_ID RcvCharGUID);
	static void SendPacket_TEAM_SC_CHANGECAPTAIN2(CPC* pPC, INT32 iRcvCharID);
	static void SendPacket_TEAM_GM_CHANGELOOTINGRULE(CPC* pPC, UINT8 byLootingRule);
	static void SendPacket_TEAM_SC_CHANGELOOTINGRULE(CPC* pPC, UINT8 byLootingRule);
	static void SendPacket_TEAM_SC_UPDATEMEMBER(CPC* pPC, TEAM_MEMBER* pTeam_Member);
	static void SendPacket_TEAM_SC_INFO(CPC* pPC);

public:
	static void Proc_TEAM_CS_REQUEST(CPC* pActPC, char* pszRcvCharName);
	static void Proc_TEAM_CS_REQUEST2(CPC* pActPC, char* pszRcvCharName);
	static void Proc_TEAM_CS_JOIN(CPC* pRcvPC, char* pszActCharName);
	static void Proc_TEAM_CS_JOIN2(CPC* pRcvPC, char* pszActCharName);
	static void Proc_TEAM_CS_SECEDE(CPC* pActPC);
	static void Proc_TEAM_CS_SECEDE2(CPC* pActPC);
	static void Proc_TEAM_CS_EXPEL(CPC* pActPC, GU_ID RcvCharGUID);
	static void Proc_TEAM_CS_EXPEL2(CPC* pActPC, INT32 iRcvCharID);
	static void Proc_TEAM_CS_CHANGECAPTAIN(CPC* pActPC, GU_ID RcvCharGUID);
	static void Proc_TEAM_CS_CHANGECAPTAIN2(CPC* pActPC, INT32 iRcvCharID);
	static void Proc_TEAM_CS_CHANGELOOTINGRULE(CPC* pActPC, UINT8 byLootingRule);
	static void Proc_TEAM_CS_CHANGELOOTINGRULE2(CPC* pActPC, UINT8 byLootingRule);
	static void Proc_TEAM_CS_UPDATEMEMBER(CPC* pActPC, GU_ID RcvCharGUID);
	static void Proc_TEAM_CS_UPDATEMEMBER2(CPC* pActPC, GU_ID RcvCharGUID);

public:
	static void UpdateMemberForTeam(CPC* pActPC);
	static void MakeTeamMemberInfo(CTeam* pTeam, TEAM_MEMBER* pTeam_Member);
	static bool MakeTeamMemberInfo(CPC* pPC, TEAM_MEMBER* pTeam_Member);
	static bool MakeTeamMemberInfo(TEAM_MEMBER_FORSERVER* pMember, TEAM_MEMBER* pTeam_Member);
	static EXP CalcLootExp(CPC* pPC, CMonster* pMob, int iMobLv, int iLv, int iMemberCnt, int iTeamLv, int iDamage, int iMobMaxHP, EXP MonsterExp, int iMaxLv);
	static INT64 CalcLootMoney(CPC* pPC, CMonster* pMob, int iMobLv, int iLv, int iMemberCnt, INT64 iMonsterMoney);
	static bool CheckDistance(CPC* pSrcPC, CPC* pDstPC, float fDistX, float fDistY);
	static void GetValidMembers(CPC* pSrcPC, CTeam* pTeam, VALID_MEMBER* pValid_Member);
	static void GetLootItemOwner(CTeam* pTeam, VALID_MEMBER* pValid_Member, CHARID arrCharID[]);
	static void CheckDeleteTeam(CPC* pActPC);

//
//	Team
//
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
//
//	FreeMarket
//

public:
	static void SendPacket_FREEMARKET_SC_OPEN(CPC* pPC, GLOBAL_STRING_ID ErrorID, UINT8 byType, char* pszFMName);
	static void SendPacket_FREEMARKET_SC_CLOSE(CPC* pPC, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_FREEMARKET_SC_IN(CPC* pPC, GLOBAL_STRING_ID ErrorID, int iCnt, FM_VIEWITEM arrFM_ViewItem[]);
	static void SendPacket_FREEMARKET_SC_OUT(CPC* pPC);
	static void SendPacket_FREEMARKET_SC_BUY(CPC* pPC, GU_ID BuyerGUID, GLOBAL_STRING_ID ErrorID, FM_ITEM* pFM_Item);
	static void SendPacket_FREEMARKET_SD_BUY(CPC* pActPC, UINT64 uiActMoney, DBPCItem* pActDBPCItem, CPC* pRcvPC, UINT64 uiRcvMoney);

	static void Proc_FREEMARKET_CS_OPEN(CPC* pPC, UINT8 byType, char* pszFMName, int iCnt, FM_SELLITEM arrFM_SellItem[]);
	static void Proc_FREEMARKET_CS_CLOSE(CPC* pPC);
	static void Proc_FREEMARKET_CS_IN(CPC* pPC, GU_ID FMGUID);
	static void Proc_FREEMARKET_CS_OUT(CPC* pPC, GU_ID FMGUID);
	static void Proc_FREEMARKET_CS_BUY(CPC* pPC, GU_ID FMGUID, FM_ITEM* pFM_Item);
	static void Proc_FREEMARKET_SD_BUY(USERID ActUserID, CHARID ActCharID, UINT64 uiActMoney, DBPCItem* pActDBPCItem, USERID RcvUserID, CHARID RcvCharID, UINT64 uiRcvMoney);

	static bool CheckOtherFM(CPC* pPC, FMINFO* pFMInfo);
	static bool CheckMapGroupType(UINT uiStageID, UINT uiMapGroupID, int iMapGroupType, UINT32 uiIndunID);

//
//	FreeMarket
//
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
//
//	WayPoint
//

public:
	static void SendPacket_WAYPOINT_SC_LIST(CPC* pPC);
	static void SendPacket_WAYPOINT_SC_FIND(CPC* pPC, GLOBAL_STRING_ID ErrorID, int iWayPointID);
	static void SendPacket_WAYPOINT_SD_FIND(CPC* pPC, int* pWayPoint);
	static void SendPacket_WAYPOINT_SC_MOVE(CPC* pPC, GLOBAL_STRING_ID ErrorID, int iWayPointID);
	static void SendPacket_WAYPOINT_SD_MOVE(CPC* pPC, int iDBPCDelItemCnt, DBPCItem* pDBPCDelItem);

public:
	static void Proc_WAYPOINT_CS_FIND(CPC* pPC, int iWayPointID);
	static void Proc_WAYPOINT_SD_FIND(CHARID CharID, int* pWayPoint);
	static void Proc_WAYPOINT_CS_MOVE(CPC* pPC, int iWayPointID, UINT8 byRank);
	static void Proc_WAYPOINT_SD_MOVE(USERID UserID, CHARID CharID, int iDBPCDelItemCnt, DBPCItem* pDBPCDelItem);

public:
	static bool CheckPosition(UINT uiSrcStageID, UINT uiSrcMapGroupID, float fSrcPosX, float fSrcPosY, UINT uiDstStageID, UINT uiDstMapGroupID, float fDstPosX, float fDstPosY, float fDistanceX, float fDistanceY);
	static bool MakeConsumptionItemForWayPoint(CPC* pPC, WAYPOINTINFO* pWayPointInfo, BYTE byRank, int* pItemCnt, DBPCItem* pDBPCItem);
	static bool MakeTrashItemForWayPoint(CPC* pPC, int iDBPCDelItemCnt, DBPCItem* pDBPCDelItem, TRASH_ITEM * pTrashItem);
//
//	WayPoint
//
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
//
//	Event Mission 
//
	static void Proc_EVENTMISSION_CS_RAISE(CPC* pPC, int iMissionID);
	static void Proc_EVENTMISSION_SD_RAISE(INSTANCE_ID InstanceID, USERID UserID, CHARID CharID, int iMissionID, UINT8 iMissionType, int iMissionFlag, int* pEventMission, int iItemCnt, DBPCItem* pDBPCItem);
	static void Proc_EVENTMISSION_DS_RAISE(CPC* pPC, UINT8 uiResult, int iMissionID, UINT8 iMissionType, int iMissionFlag, int NumOfItem, DBPCItem tDBPCItem[]);
	static void SendPacket_EVENTMISSION_SC_LIST(CPC* pPC);
	static void SendPacket_EVENTMISSION_SC_RAISE(CPC* pPC, GLOBAL_STRING_ID iErrorMsg, int iMissionID = 0, UINT8 iMissionType = 0, int iMissionFlag = 0, UINT8 byItemCnt = 0, CONTAINER_ITEM tItem[] = NULL);
	static void SendPacket_EVENTMISSION_SD_RAISE(CPC* pPC, int iMissionID, UINT8 iMissionType, int iMissionFlag, int arrMissionFlag[], int iItemCount, DBPCItem tPCItem[]);
	static void SendPacket_EVENTMISSION_DS_RAISE(INSTANCE_ID InstanceID, UINT8 uiResult, int iMissionID, UINT8 iMissionType, int iMissionFlag, int iItemCnt, DBPCItem* pDBPCItem);
	static bool CheckHaveEventMissionFlag(CPC* pPC, int iMissionFlag);

//
//	Event Mission 
//
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//
//	Guild
//

public:
	static void SendPacket_GUILD_SC_PCGUILD(CPC* pPC);
	static void SendPacket_GUILD_GM_GUILD_COMMON(CPC* pPC, INT32 iGNum);
	static void SendPacket_GUILD_SC_GUILD_COMMON(CPC* pPC, GLOBAL_STRING_ID ErrorID, GUILD_COMMON* pGuildCommon = NULL);
	static void SendPacket_GUILD_GM_MEMBERLIST(CPC* pPC, INT32 iGNum);
	static void SendPacket_GUILD_SC_MEMBERLIST(CPC* pPC, GLOBAL_STRING_ID ErrorID, INT32 iMemberCnt = 0, GUILD_MEMBER* pGuildMember = NULL);
	static void SendPacket_GUILD_GM_RESERVENAME(CPC* pPC, GUILD* pGuild);
	static void SendPacket_GUILD_SD_CREATE(CPC* pPC, UINT8 byGrade, GUILD* pGuild, INT64 iRemainEly, int iDBPCDelItemCnt, DBPCItem* pDBPCDelItem);
	static void SendPacket_GUILD_DS_CREATE(INSTANCE_ID InstanceID, UINT8 uiResult, UINT8 byGrade, GUILD* pGuild, INT64 iRemainEly, int iDBPCDelItemCnt, DBPCItem* pDBPCDelItem);
	static void SendPacket_GUILD_GM_CREATE(CPC* pPC, GUILD* pGuild, UINT8 byResult, GUILD_MEMBER* pGuildMember = NULL);
	static void SendPacket_GUILD_SC_CREATE(CPC* pPC, GLOBAL_STRING_ID ErrorID, PCGUILD* pPCGuild = NULL);
	static void SendPacket_GUILD_GM_DESTROY(CPC* pPC, INT32 iGNum);
	static void SendPacket_GUILD_SC_DESTROY(CPC* pPC, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_GUILD_GM_UPDATE_SLOGAN(CPC* pPC, INT32 iGNum, char* pszGSlogan);
	static void SendPacket_GUILD_SC_UPDATE_SLOGAN(CPC* pPC, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_GUILD_SC_MSG_MEMBER(CPC* pPC, UINT8 byMemberMsgType, GUILD_MEMBER* pGuildMember);
	static void SendPacket_GUILD_SC_MSG_GUILD(CPC* pPC, UINT8 byGuildMsgType, GUILD_COMMON* pGuildCommon);
	static void SendPacket_GUILD_GM_REQUEST(CPC* pPC, INT32 iGNum, char* pszRcvCharName);
	static void SendPacket_GUILD_SC_REQUEST(CPC* pPC, char* pszGName, char* pszCharName, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_GUILD_GM_JOIN(CPC* pPC, INT32 iGNum, GUILD_MEMBER* pGuild_Member);
	static void SendPacket_GUILD_SC_JOIN(CPC* pPC, GLOBAL_STRING_ID ErrorID, PCGUILD* pPCGuild = NULL);
	static void SendPacket_GUILD_GM_SECEDE(CPC* pPC, INT32 iGNum, INT32 iActCharID);
	static void SendPacket_GUILD_SC_SECEDE(CPC* pPC, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_GUILD_GM_EXPEL(CPC* pPC, INT32 iGNum, INT32 iActCharID, INT32 iRcvCharID);
	static void SendPacket_GUILD_SC_EXPEL(CPC* pPC, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_GUILD_SC_EXPEL_ME(CPC* pPC);
	static void SendPacket_GUILD_GM_CHANGEGRADE(CPC* pPC, INT32 iGNum, INT32 iActCharID, INT32 iRcvCharID, UINT8 byGrade);
	static void SendPacket_GUILD_SC_CHANGEGRADE(CPC* pPC, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_GUILD_SC_CHANGEGRADE_ME(CPC* pPC, UINT8 byGrade);
	static void SendPacket_GUILD_GM_CHANGEMASTER(CPC* pPC, INT32 iGNum, INT32 iActCharID, INT32 iRcvCharID);
	static void SendPacket_GUILD_SC_CHANGEMASTER(CPC* pPC, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_GUILD_SC_CHANGEMASTER_ME(CPC* pPC);
	static void SendPacket_GUILD_GM_CHECKPLANT(CPC* pPC, UINT32 uiIndunID, INT32 iGNum, UINT32 uiCropID, TRASH_ITEM* pConsumeItem);
	static void SendPacket_GUILD_GM_PLANT(CPC* pPC, INT32 iGNum, UINT32 uiCropID, INT32 iRemainTime);
	static void SendPacket_GUILD_SC_PLANT(CPC* pPC, GLOBAL_STRING_ID ErrorID, UINT32 uiCropID = 0);
	static void SendPacket_GUILD_SD_PLANT(CPC* pPC, INT32 iGNum, UINT32 uiCropID, INT32 iRemainTime, DBPCItem* pDBPCDelItem);
	static void SendPacket_GUILD_GM_GRUB(CPC* pPC, UINT32 uiIndunID, INT32 iGNum);
	static void SendPacket_GUILD_SC_GRUB(CPC* pPC, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_GUILD_GM_CHECKNOURISH(CPC* pPC, UINT32 uiIndunID, INT32 iGNum, UINT32 uiBoosterID, UINT8 byBoosterType, UINT32 uiBoosterTime, TRASH_ITEM* pConsumeItem);
	static void SendPacket_GUILD_GM_NOURISH(CPC* pPC, INT32 iGNum, UINT8 byBoosterType, UINT32 uiBoosterTime);
	static void SendPacket_GUILD_SC_NOURISH(CPC* pPC, GLOBAL_STRING_ID ErrorID, UINT32 uiRemainTime = 0, UINT32 uiNourishTime = 0, UINT32 uiHastenSumTime = 0);
	static void SendPacket_GUILD_SD_NOURISH(CPC* pPC, DBPCItem* pDBPCDelItem); // 채널에서는 아이템 삭제만 전담. 비료에 의한 시간계산 저장은 MS에 일임
	static void SendPacket_GUILD_SC_GROWTHCROP(UINT32 uiIndunID);
	static void SendPacket_GUILD_GM_CHECKRANKUP(CPC* pPC, UINT32 uiIndunID, INT32 iGNum, INT32 iRankUpPoint, UINT8 byNewGRank, TRASH_ITEM* pConsumeItem);
	static void SendPacket_GUILD_GM_RANKUP(CPC* pPC, INT32 iGNum, UINT8 byNewGRank);
	static void SendPacket_GUILD_SC_RANKUP(CPC* pPC, GLOBAL_STRING_ID ErrorID, INT32 iGNum = 0, UINT8 byNewGRank = 0);
	static void SendPacket_GUILD_SD_RANKUP(CPC* pPC, INT32 iGNum, UINT8 byGRank, INT64 iRemainEly, DBPCItem* pDBPCDelItem);
	static void SendPacket_GUILD_GM_GPOINT(CPC* pPC, INT32 iGNum, INT32 iGPoint);
	static void SendPacket_GUILD_SD_GPOINT(CPC* pPC, INT32 iGNum, INT32 iGPoint);
	static void SendPacket_GUILD_GM_CHANGEMARK(CPC* pPC, INT32 iGNum, UINT8* pGMark);
	static void SendPacket_GUILD_SC_CHANGEMARK(CPC* pPC, GLOBAL_STRING_ID ErrorID, INT32 iGNum = 0, UINT8* pGMark = NULL);
	static void SendPacket_GUILD_SD_CHANGEMARK(CPC* pPC, INT32 iGNum, UINT8* pGMark, INT64 iRemainEly, DBPCItem* pDBPCDelItem);

	static void Proc_GUILD_CS_GUILD_COMMON(CPC *pPC);
	static void Proc_GUILD_CS_MEMBERLIST(CPC *pPC);
	static void Proc_GUILD_CS_CREATE(CPC *pPC, char* pszGName, UINT8 byGType, UINT8* pGMark, UINT8 byGRank);
	static void Proc_GUILD_SD_CREATE(INSTANCE_ID InstanceID, CHARID iCharID, UINT8 byGrade, GUILD* pGuild, INT64 iRemainEly, int iDBPCDelItemCnt, DBPCItem* pDBPCDelItem);
	static void Proc_GUILD_DS_CREATE(CPC* pPC, UINT8 uiResult, UINT8 byGrade, GUILD* pGuild, INT64 iRemainEly, int iDBPCDelItemCnt, DBPCItem* pDBPCDelItem);
	static void Proc_GUILD_CS_DESTROY(CPC *pPC);
	static void Proc_GUILD_CS_UPDATE_SLOGAN(CPC *pPC, char* pszGSlogan);
	static void Proc_GUILD_CS_REQUEST(CPC* pActPC, char* pszRcvCharName);
	static void Proc_GUILD_CS_JOIN(CPC* pRcvPC, char* pszActCharName);
	static void Proc_GUILD_CS_SECEDE(CPC* pActPC);
	static void Proc_GUILD_CS_EXPEL(CPC* pActPC, INT32 iRcvCharID);
	static void Proc_GUILD_CS_CHANGEGRADE(CPC *pPC, INT32 iRcvCharID, UINT8 byGrade);
	static void Proc_GUILD_CS_CHANGEMASTER(CPC *pPC, INT32 iRcvCharID);
	static void Proc_GUILD_CS_PLANT(CPC *pPC, UINT32 uiCropID, TRASH_ITEM* pConsumeItem);
	static void Proc_GUILD_SD_PLANT(CHARID iCharID, INT32 iGNum, UINT32 uiCropID, INT32 iRemainTime, DBPCItem* pDBPCDelItem);
	static void Proc_GUILD_CS_GRUB(CPC *pPC);
	static void Proc_GUILD_CS_NOURISH(CPC *pPC, UINT32 uiBoosterID, TRASH_ITEM* pConsumeItem);
	static void Proc_GUILD_SD_NOURISH(CHARID iCharID, DBPCItem* pDBPCDelItem);
	static void Proc_GUILD_CS_RANKUP(CPC *pPC, UINT8 byNewGRank, TRASH_ITEM* pConsumeItem);
	static void Proc_GUILD_SD_RANKUP(CHARID iCharID, INT32 iGNum, UINT8 byGRank, INT64 iRemainEly, DBPCItem* pDBPCDelItem);
	static void Proc_GUILD_SD_GPOINT(CHARID iCharID, INT32 iGNum, INT32 iGPoint);
	static void Proc_GUILD_CS_CHANGEMARK(CPC *pPC, UINT32 uiGMarkID, TRASH_ITEM* pConsumeItem);
	static void Proc_GUILD_SD_CHANGEMARK(CHARID iCharID, INT32 iGNum, UINT8* pGMark, INT64 iRemainEly, DBPCItem* pDBPCDelItem);

	static bool MakeConsumptionItemForCreateGuild(CPC* pPC, GUILDINFO* pGuildInfo, int* pItemCnt, DBPCItem* pDBPCItem);
	static void MakeGuildPacket(CCharacter *pChar, CPacketComposer &packet);
	static void MakePetPacket(CCharacter *pChar, CPacketComposer &packet);
#ifdef __ADD_WEDDING
	static void MakeMarriageInfo(CCharacter *pChar, CPacketComposer &packet);
#endif
#ifdef _ADD_WEDDING
	static void MakeWeddingInfo(CCharacter *pChar, CPacketComposer &packet);
#endif
	static bool IsInGuildRoom(UINT32 uiIndunID);
	static bool CheckIndunActionBlock(UINT32 uiIndunID);
	static void SetIndunActionBlock(UINT32 uiIndunID);
	static void UnsetIndunActionBlock(UINT32 uiIndunID);
	static bool CheckGuildRank(CPC* pPC, UINT8 byGRank);
	static bool CheckGuildType(CPC* pPC, UINT8 byGType);
	static bool CheckConsumeItem4CreateCrop(CPC *pPC, TRASH_ITEM* pConsumeItem, CROPINFO* pCropInfo);
	static bool CheckConsumeItem4Nourish(CPC *pPC, TRASH_ITEM* pConsumeItem, BOOSTERINFO* pBoosterInfo);
	static bool CheckConsumeItem(CPC *pPC, ITEMID uiConsumeItemID, TRASH_ITEM* pConsumeItem, UINT8 byConsumeItemCnt = 1);
	static bool SetStatusByGuild(CPC *pPC);
	static bool UnsetStatusByGuild(CPC *pPC);

//
//	Guild
//
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
//
//	Indun
//

public:
	static void SendPacket_INDUN_GM_IN(CPC* pPC, UINT16 wWorldID, UINT16 wServerID, INDUNIN* pIndunIn);
	static void SendPacket_INDUN_GM_RESERVE(UINT16 wActPCServerID, INSTANCE_ID ActPCIID, INDUNIN* pIndunIn, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_INDUN_SC_IN(CPC* pPC, GLOBAL_STRING_ID ErrorID, UINT32 uiIndunID = 0, UINT16 wServerID = 0);
	static void SendPacket_INDUN_SC_OUT(CPC* pPC);
	static void SendPacket_INDUN_GM_DESTROY(UINT32 uiIndunID);
	static void SendPacket_INDUN_GM_INIT(CPC* pPC);
	static void SendPacket_INDUN_GM_INIT_RECV(UINT16 wActPCServerID, INSTANCE_ID ActPCIID, UINT32 uiIndunID, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_INDUN_SC_INIT(CPC* pPC, UINT32 uiIndunID, GLOBAL_STRING_ID ErrorID);

	static void SendPacket_MGMT_GM_BOOKING(CPC *_pPC, UINT16 idestChannelID);

public:
	static void Proc_INDUN_CS_IN(CPC *pPC, UINT32 uiIndunLDTID);
	static void Proc_INDUN_CS_INIT(CPC *pPC);

public:
	static CIndun* CreateIndun(INDUNIN* pIndunIn);
	static void ApplyIndunMission(CPC* pPC, UINT8 byIndunMissionType, UINT32 uiIndunMissionID);

//
//	Indun
//
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
//
//	PVP
	//

public:
	static void SendPacket_PVP_GM_REGIST(CPC* pPC, PVPWAIT* pPVPWait, UINT8 byPVPType, UINT32 uiPVPScale);
	static void SendPacket_PVP_SC_REGIST(CPC* pPC, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_PVP_GM_CANCEL(CPC* pPC, PVPWAIT* pPVPWait);
	static void SendPacket_PVP_SC_CANCEL(CPC* pPC, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_PVP_GM_RESERVE(PVPIN* pPVPIn, INT32 iMemberCnt, PVPWAIT* pPVPWait, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_PVP_SC_IN(CPC* pPC, GLOBAL_STRING_ID ErrorID, UINT32 uiIndunID, UINT16 wServerID);
	static void SendPacket_PVP_GM_DESTROY(UINT32 uiIndunID);
	static void SendPacket_PVP_SC_LOADSTATUS(CPC* pPC, INT32 iMemberCnt, PVPLOADSTATUS* pPVPLoadStatus);
	static void SendPacket_PVP_SC_START(CPC* pPC, UINT32 uiLDTID);
	static void SendPacket_PVP_SC_START(STL_PVPIndunMemberList* pPVPIndunMemberList, UINT32 uiLDTID);
	static void SendPacket_PVP_SC_OUT(CPC* pPC);
	static void SendPacket_PVP_SC_RANK(CPC* pPC, INT32 iMemberCnt, PVPRANK* pPVPRank);
	static void SendPacket_PVP_SC_RANK(STL_PVPIndunMemberList* pPVPIndunMemberList, INT32 iMemberCnt, PVPRANK* pPVPRank);
	static void SendPacket_PVP_SC_FINISH(CPC* pPC, INT32 iMemberCnt, PVPRANK* pPVPRank);
	static void SendPacket_PVP_SC_FINISH(STL_PVPIndunMemberList* pPVPIndunMemberList, INT32 iMemberCnt, PVPRANK* pPVPRank);
	static void SendPacket_PVP_SD_FINISH(STL_PVPIndunMemberList* pPVPIndunMemberList);
	static void SendPacket_PVP_SD_FINISH(CPC* pPC, PVP_STATUS* pPVP_Status);

public:
	static void Proc_PVP_CS_REGIST(CPC *pActPC, UINT8 byPVPType, UINT32 uiPVPScale);
	static void Proc_PVP_CS_CANCEL(CPC *pActPC);
	static void Proc_PVP_CS_OUT(CPC *pActPC);
	static void Proc_PVP_SD_FINISH(CHARID CharID, PVP_STATUS* pPVP_Status);

public:
	static CPVPIndun* CreatePVPIndun(PVPIN* pPVPIn);
	static void EnterPVPServer(CPC* pPC);
	static void GetPVPRandomPos(CPC* pPC, PVPINDUN_POS* pPVPIndunPos);
	static void AddPVPDamage(CPC* pPC, INT32 iDamage);
	static void AddPVPKillCnt(CPC* pPC);
	static void AddPVPDeathCnt(CPC* pPC);
	static void AddPVPResult(INT32 iMemberCnt, PVPRANK* pPVPRank);
	static void Revival(STL_PVPIndunMemberList* pPVPIndunMemberList);

//
//	PVP
//
//////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////
//
//	Chat Room
//

public:
	static void SendPacket_CHATROOM_GM_CREATE(CPC* _pPC, UINT16 _wWorldID, UINT16 _wServerID, INDUNIN* pIndunIn, CHATROOM_INFO* _pChatRoomInfo, TRASH_ITEM *pConsumeItem = NULL, UINT8 iAdvertLen = 0, TCHAR *pAdvert = NULL);
	static void SendPacket_CHATROOM_GM_RESERVE(UINT16 wActPCServerID, INSTANCE_ID ActPCIID, UINT8 byIsCreate, INDUNIN* pIndunIn, GLOBAL_STRING_ID ErrorID, CHATROOM_INFO* _pChatRoomInfo, TRASH_ITEM *pConsumeItem = NULL, UINT8 iAdvertLen = 0, TCHAR *pAdvert = NULL);
	static void SendPacket_CHATROOM_GM_INVITE_REQ(CPC* pPC, UINT16 wWorldID, UINT16 wServerID, TCHAR* pTargetCharName, CHATROOM_INFO *pRoomInfo);
	static void SendPacket_CHATROOM_GM_INVITE_CHECK(INSTANCE_ID TargetPCIID, UINT16 wWorldID, UINT16 wServerID, GLOBAL_STRING_ID _ErrorID, TCHAR* pTargetCharName, TCHAR* pActorName, CHATROOM_INFO* pRoomInfo);
	static void SendPacket_CHATROOM_GM_INVITE_ANS(INSTANCE_ID TargetPCIID, UINT16 wWorldID, UINT16 wServerID, GLOBAL_STRING_ID _ErrorID, TCHAR* pTargetCharName, UINT8 iAllowed, TCHAR* pActorName, CHATROOM_INFO* pRoomInfo);
	static void SendPacket_CHATROOM_GM_JOIN(INSTANCE_ID ActPCIID, UINT16 wWorldID, UINT16 wServerID, INDUNIN* pIndunIn, CHATROOM_INFO* pChatRoomInfo);
	static void SendPacket_CHATROOM_GM_OTHERPC_INFO_REQ(INSTANCE_ID ActPCIID, UINT16 wWorldID, UINT16 wServerID, TCHAR* pTargetCharName);
	static void SendPacket_CHATROOM_GM_OTHERPC_INFO_ANS(GLOBAL_STRING_ID _ErrorID, INSTANCE_ID ActPCIID, UINT16 wWorldID, UINT16 wServerID, CPC* pTarget = NULL);

public:
	static void SendPacket_CHATROOM_GR_PCINOUT(CPC *pPC, UINT16 wWorldID, UINT16 wServerID, UINT8 uiInOut);
	static void SendPacket_CHATROOM_GR_PCINFO_MODIFY(CPC *pPC);
	static void SendPacket_CHATROOM_GR_RESULT(CPC* pPC, UINT8 byIsCreate, INDUNIN* pIndunIn, CHATROOM_INFO* pChatRoomInfo, TRASH_ITEM *pConsumeItem = NULL, UINT8 iAdvertLen = 0, TCHAR* pAdvert = NULL);
	static void SendPacket_CHATROOM_GR_MODIFY(CPC* pPC, UINT16 wWorldID, UINT16 wServerID, CHATROOM_INFO *_pChatRoomInfo);
	//static void SendPacket_CHATROOM_GR_OUT(CPC *_pPC, UINT32 _uiIndunID, UINT32 iCategory, UINT32 uiNewMaster);
	//static void SendPacket_CHATROOM_GR_FORCEOUT(CPC *_pPC, UINT8 iCategory, UINT32 iIndunID, UINT32 _iTargetCharID);
	static void SendPacket_CHATROOM_GR_ROOMLIST(CPC *_pPC, UINT32 _WorldID, UINT32 _ServerID, UINT8 iRoomType);
	static void SendPacket_CHATROOM_GR_USERLIST(CPC *_pPC, UINT32 _WorldID, UINT32 _ServerID, UINT8 iSex, UINT16 iMinLevel, UINT16 iMaxLevel, PCSTATUS_STYLE *pStyle);
	static void SendPacket_CHATROOM_GR_DESTROY(UINT32 uiID, UINT8 iCategory);
	//static void SendPacket_CHATROOM_GR_CHANGEMASTER(UINT32 uiID, UINT32 _iTargetCharID, CHATROOM_INFO *pChatRoomInfo);
	static void SendPacket_CHATROOM_GR_ROOMINFO_CHECK(UINT32 uiID, UINT32 uiRoomNo, UINT8 iCategory = MAX_CHATROOM_CATEGORY, UINT8 iFlag = 0);
	static void SendPacket_CHATROOM_GR_ROOMINFO_UPDATE(CHATROOM_INFO *pRoomInfo);

public:
	static void SendPacket_CHATROOM_SD_SET_PCSTYLE(CPC* pPC, PCSTATUS_STYLE* pStyle);
	static void SendPacket_CHATROOM_SD_GET_PCSTYLE(CPC* pPC);
	static void Proc_CHATROOM_SD_SET_PCSTYLE(CHARID CharID, PCSTATUS_STYLE* pStyle);
	static void Proc_CHATROOM_SD_GET_PCSTYLE(CHARID CharID);

	static void CHATROOM_Out_Processing(CPC *pPC, UINT8 iOtherChatRoom = 0, CIndun* pIndun = NULL);

public:
	static void SendPacket_CHATROOM_SC_CREATE(CPC* _pPC, UINT8 iAdvert, GLOBAL_STRING_ID _ErrorID, UINT32 _uiIndunID = 0, UINT16 _wServerID = 0, CHATROOM_INFO* _pChatRoomInfo = NULL);
	static void SendPacket_CHATROOM_SC_ROOMINFO_CHECK(CPC* _pPC, GLOBAL_STRING_ID _ErrorID, CHATROOM_INFO* _pChatRoomInfo = NULL);
	static void SendPacket_CHATROOM_SC_JOIN(CPC* _pPC, GLOBAL_STRING_ID _ErrorID, UINT32 _uiIndunID = 0, UINT16 _wServerID = 0, CHATROOM_INFO* _pChatRoomInfo = NULL);
	static void SendPacket_CHATROOM_SC_MODIFY(CPC* _pPC, GLOBAL_STRING_ID _ErrorID, CHATROOM_INFO* _pChatRoomInfo = NULL);
	static void SendPacket_CHATROOM_SC_OUT(CPC* _pPC, GLOBAL_STRING_ID _ErrorID);
	static void SendPacket_CHATROOM_SC_FORCEOUT(CPC* _pPC, GLOBAL_STRING_ID _ErrorID, UINT8 iFlag = 0);
	static void SendPacket_CHATROOM_SC_CHANGEMASTER(CPC* _pPC, GLOBAL_STRING_ID _ErrorID);
	static void SendPacket_CHATROOM_SC_BROADCAST_UNITED_MESSAGE(CChatRoomIndun *pChatRoomIndun, UINT8 iFlag, ROOM_MEMBER* pRoomMember);
	static void SendPacket_CHATROOM_SC_ADVERT(CPC* _pPC, GLOBAL_STRING_ID _ErrorID);
	static void SendPacket_CHATROOM_SC_GET_MYSTYLE(CPC* _pPC, PCSTATUS_STYLE* _pStyle);
	static void SendPacket_CHATROOM_SC_INVITE_REQ(CPC* _pPC, GLOBAL_STRING_ID _ErrorID, TCHAR* pTargetName, TCHAR* pActorName = NULL, CHATROOM_INFO *pRoomInfo = NULL);
	static void SendPacket_CHATROOM_SC_MEMBERLIST(CPC *pPC, CChatRoomIndun *pChatRoomIndun, bool bAllinRoom = false);

public:
	static void Proc_CHATROOM_CS_CREATE(CPC *_pPC, UINT8 iAdvert, CHATROOM_INFO *_pChatRoomInfo, TRASH_ITEM *pConsumeItem = NULL, UINT8 iAdvertLen = 0, TCHAR *pAdvert = NULL);
	static void Proc_CHATROOM_CS_ROOMINFO_CHECK(CPC *_pPC, UINT32 uiRoomNo);
	static void Proc_CHATROOM_CS_JOIN(CPC *_pPC, CHATROOM_INFO *_pChatRoomInfo);
	static void Proc_CHATROOM_CS_MODIFY(CPC *_pPC, CHATROOM_INFO *_pChatRoomInfo, UINT8 _iPassWord = 0);
	static bool Proc_CHATROOM_CS_OUT(CPC *_pPC, UINT8 iOtherChatRoom = 0);
	static void Proc_CHATROOM_CS_FORCEOUT(CPC *_pPC, UINT32 _iTargetCharID, UINT32 _uiID, UINT32 _uiRoomNo);
	static void Proc_CHATROOM_CS_CHANGEMASTER(CPC *_pPC, INT32 _iTargetCharID, UINT32 _uiID, UINT32 _uiRoomNo);
	static void Proc_CHATROOM_CS_ADVERT(CPC *_pPC, UINT32 _uiRoomID, TRASH_ITEM *_pTrashItem, TCHAR *_pAdvertMessage);
	static void Proc_CHATROOM_CS_INVITE_REQ(CPC *_pPC, TCHAR *_pRcvCharName, CHATROOM_INFO *pChatRoomInfo);
	static void Proc_CHATROOM_CS_INVITE_ANS(CPC *_pPC, TCHAR* pActorName, UINT8 iAllowed, CHATROOM_INFO* pChatRoomInfo);
	static void Proc_CHATROOM_CS_OTHERPC_INFO(CPC *_pPC, TCHAR *_pCharName);
	static void Proc_CHATROOM_CS_SET_MYSTYLE(CPC *_pPC, PCSTATUS_STYLE *_pStyle);
	static void Proc_CHATROOM_CS_GET_MYSTYLE(CPC *_pPC);

	static void Proc_CHATROOM_CS_ROOMLIST(CPC *_pPC, UINT8 iRoomType);
	static void Proc_CHATROOM_CS_USERLIST(CPC *_pPC, UINT8 iSex, UINT16 iMinLevel, UINT16 iMaxLevel, PCSTATUS_STYLE *pStyle);

public:
	static CIndun* CreateChatRoom(INDUNIN* pIndunIn, CHATROOM_INFO *pChatRoomInfo);
	static bool CheckOtherChatRoomObject(CPC* pPC);

//
//	Chat Room
//
//////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////
//
//	Extend Container

	static bool UpdateExtendCountForStorage(CPC *pPC);
	static bool UpdateExtendCountExceptionStorage(CPC *pPC);


//////////////////////////////////////////////////////////////////////////



//
//
//
//////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////
//
//	Cash Shop
//
	
	static bool OpenCashShop();// 열기
	static void CloseCashShop(); // 캐쉬샵 닫기
	static bool ReLoadCashShopVersion(TCHAR* pszDescriptor, int& iMajorVer, int& iMinorVer);
	static bool ProcReLoadCashShop(TCHAR* pszDescriptor);
	static bool ReLoadCashShop(UINT32 uiSessionIDForTS, UINT32 uiSessionID, UINT16 worldID, UINT16 serverID, UINT8 optionFlags);
	static void SendPacket_TOOL_GM_CASHSHOP(UINT32 uiSessionIDForTS, UINT32 uiSessionID, UINT16 worldID, UINT16 serverID, UINT8 optionFlags, UINT uiErrorID);

	static int FieldOutForCashShop(CPC* pPC);

	static void LogWrite_CASHSHOP_DS_SELL(CPC* pPC, int iError, TCHAR* pszAccountID, TCHAR* pszCharName, unsigned int iMileage, DBPCItem &tDBPCItem, TRASH_ITEM &tTrashItem); // 서버 시스템 로그를 남긴다

	static void SendPacket_CASHSHOP_SC_MINOR_INFO(CPC *pPC, GLOBAL_STRING_ID iErrorMsg);

#ifndef __USE_FIELD_CASH
	static int Proc_CASHSHOP_CS_IN(CPC *pPC, int iMajorVer, int iMinorVer);
#else
	static int Proc_CASHSHOP_CS_IN(CPC *pPC, int iMajorVer, int iMinorVer, int iHotVer);
#endif

	static int Proc_CASHSHOP_CS_OUT(CPC *pPC);
	static int Proc_CASHSHOP_CS_INFO(CPC *pPC);
	static int Proc_CASHSHOP_CS_CASH(CPC *pPC);
	static int Proc_CASHSHOP_CS_BUY(CPC *pPC, CCashShopInfo *pPackageInfo, int iBuyOz, int iBuyMileage, UINT8 uiBuyType = 0);
	static int Proc_CASHSHOP_CS_BUY_PRESENT(CPC *pPC, CCashShopInfo *pPackageInfo, int iBuyOz, int iBuyMileage, TCHAR *pTargetCharName, TCHAR *pszComment);
	static int Proc_CASHSHOP_CS_SELL(CPC *pPC, CONTAINER_ITEM *pSellItem);
	static void Proc_CASHSHOP_DS_BUY(CPC *pPC, int iPackageID, int iOz, int iMileage, int iTotalItem, CASHITEM CashItem[]);
	static GLOBAL_STRING_ID Proc_CASHSHOP_DS_CHECK_PRESENT(CPC *pPC, CCashShopInfo *pPackageInfo, int iBuyOz, int iBuyMileage,TCHAR* pTargetAccountID ,TCHAR *pTargetCharName, int iTotalItem,  PRESENT_CASHITEM CashItem[], TCHAR *pszComment);
	static void Proc_CASHSHOP_DS_BUY_PRESENT(CPC *pPC, int iPackageID, int iOz, int iMileage, TCHAR *pTargetCharName);
	static int Proc_CASHSHOP_DS_SELL(CPC *pPC, TCHAR* pszAccountID, TCHAR* pszCharName, unsigned int iMileage, DBPCItem &tDBPCItem, TRASH_ITEM &tTrashItem);
	static int Proc_CASHSHOP_CS_COUPON(CPC *pPC,TCHAR* pszCouponCode,int iCodeLen);
	
	static void Proc_CASHSHOP_JOB_INFO(CPC *pPC, int iError, int iOz, int iMileage, const TCHAR *pBuffer);
	static void Proc_CASHSHOP_JOB_CASH(CPC *pPC, int iError, int iOz, int iMileage, const TCHAR *pBuffer);
	static void Proc_CASHSHOP_JOB_BUY(CPC *pPC, GLOBAL_STRING_ID iError, int iOz, int iMileage, const TCHAR *pBuffer);
	static void Proc_CASHSHOP_JOB_BUY_PRESENT(CPC *pPC, GLOBAL_STRING_ID iError, int iOz, int iMileage, const TCHAR *pBuffer);
	static void Proc_CASHSHOP_JOB_SELL(CPC *pPC, int iError,int iMileage, const TCHAR *pBuffer);
	static void Proc_CASHSHOP_JOB_COUPON(CPC *pPC,GLOBAL_STRING_ID iErrorMsg,UINT8 uiRewardType,int iAdditionalValue,int iRemainValue, UINT32 uiItemID,int iCount, const TCHAR *pBuffer);

	///add by chenhao 08.7.25
	static int Proc_CASHSHOP_CS_EFFECT(CPC *pPC, int iCliSeqID, CASH_EFFECT *pCashEffect, TCHAR* pszOpt, int iOptLen);

	//	賈痰듐얩殮쌈뭔찜,2008-8-18 侊價츰,itemid 膠틔돨ID，흔벎청唐옵鹿눈뒵0，pszItemName膠틔돨츰냔，흔벎청唐，눈뒵NULL
	static int PROC_CASHSHOP_CS_DIRECT_BUY(CPC *pPC, int iBuyOz, int iBuyMileage, void *pData, UINT uDataLen, ITEMID itemID, TCHAR* pszItemName);
	static void Proc_CASHSHOP_JOB_DIRECT_BUY(CPC *pPC, GLOBAL_STRING_ID iError, int iOz, int iMileage, const TCHAR *pBuffer);

#ifndef __USE_FIELD_CASH
	static void SendPacket_CASHSHOP_SC_IN(CPC *pPC, GLOBAL_STRING_ID iErrorMsg,int iMinorVer = 0 );
#else
	static void SendPacket_CASHSHOP_SC_IN(CPC *pPC, GLOBAL_STRING_ID iErrorMsg,int iMinorVer = 0 , int iHotVer = 0);
#endif
	static void SendPacket_CASHSHOP_SC_OUT(CPC *pPC, GLOBAL_STRING_ID iErrorMsg);
	static void SendPacket_CASHSHOP_SC_INFO(CPC *pPC, GLOBAL_STRING_ID iErrorMsg, unsigned int iOz = 0, unsigned int iMileage = 0,UINT16 iNumOfItem = 0, CONTAINER_ITEM tContainerItems[] = NULL);
	static void SendPacket_CASHSHOP_SC_CASH(CPC *pPC, GLOBAL_STRING_ID iErrorMsg, int iOz = 0 , int iMileage = 0);
	static void SendPacket_CASHSHOP_SC_BUY(CPC *pPC, GLOBAL_STRING_ID iErrorMsg, int iPackageID = 0, int iOz = 0, int iMileage = 0, UINT16 iNumOfItem = 0, CONTAINER_ITEM tContainerItems[] = NULL);
	static void SendPacket_CASHSHOP_SC_BUY_PRESENT(CPC *pPC, GLOBAL_STRING_ID iErrorMsg, int iPackageID = 0, int iOz = 0, int iMileage = 0, TCHAR *pszTargetCharName = NULL);
	static void SendPacket_CASHSHOP_SC_SELL(CPC *pPC, GLOBAL_STRING_ID iErrorMsg, int iMileage = 0, TRASH_ITEM *pTrashItem = NULL, bool bSkipUpdate = false);

	static void Proc_CASHSHOP_CS_WISH_ADD(CPC *pPC, int iPackageID);
	static void Proc_CASHSHOP_SD_WISH_ADD(USERID uiUserID, int iPackageID);
	static void Proc_CASHSHOP_CS_WISH_DEL(CPC *pPC, int iPackageID);
	static void Proc_CASHSHOP_SD_WISH_DEL(USERID uiUserID, int iPackageID);
	static void SendPacket_CASHSHOP_SC_WISH_LIST(CPC *pPC);
	static void SendPacket_CASHSHOP_SD_WISH_ADD(CPC *pPC, int iPackageID);
	static void SendPacket_CASHSHOP_SC_WISH_ADD(CPC *pPC, GLOBAL_STRING_ID iErrorMsg, int iPackageID);
	static void SendPacket_CASHSHOP_SD_WISH_DEL(CPC *pPC, int iPackageID);
	static void SendPacket_CASHSHOP_SC_WISH_DEL(CPC *pPC, GLOBAL_STRING_ID iErrorMsg, int iPackageID);

	//mijin 20080311 캐쉬거래(기지팀과 협의후 수정)
	static int Proc_CASHSHOP_CS_TRADE(CPC *pActPC, UINT8 byActDBPCItemCnt, DBPCItem arrActDBPCItem[], CPC *pRcvPC, UINT8 byRcvDBPCItemCnt, DBPCItem arrRcvDBPCItem[]);
	static void Proc_CASHSHOP_JOB_TRADE(CPC *pActPC, int iActCash, int iActMile, CPC *pRcvPC, int iRcvCash, int iRcvMile, int iError, const TCHAR *pBuffer);
	static void SendPack_CASHSHOP_SC_TRADE(int iError, CPC *pActPC, CPC *pRcvPC, DBPCItem arrActDBPCItem[] = NULL, UINT8 byActDBPCItemCnt = 0, DBPCItem arrRcvDBPCItem[] = NULL, UINT8 byRcvDBPCItemCnt = 0);

	///add by chenhao 08.7.25
	static void Proc_CASHSHOP_JOB_EFFECT(CPC *pPC, GLOBAL_STRING_ID iError, int iOz, int iMileage, const TCHAR *pBuffer);

	//mijin 20080407 캐쉬,추천상품 버전체크
	static int Proc_CASHSHOP_CS_VERSION(CPC *pPC, int iMajorVer, int iMinorVer, int iHotVer);
	static void SendPacket_CASHSHOP_SC_HOT_INFO(CPC *pPC, GLOBAL_STRING_ID iErrorMsg);
	static void SendPacket_CASHSHOP_SC_VERSION(CPC *pPC, GLOBAL_STRING_ID iErrorMsg, int iMinorVer = 0, int iHotVer = 0);

	//20080415 mijin 추천상품
	static bool OpenHotCashShop();
	static void CloseHotCashShop();
	static bool ReLoadHotCashShop( UINT32 uiSessionIDForTS, UINT32 uiSessionID, UINT16 worldID, UINT16 serverID, UINT8 optionFlags);

	static bool ReLoadHotCashShopVersion(TCHAR* pszDescriptor, int& iHotVer);
	static bool ProcReLoadHotCashShop(TCHAR* pszDescriptor);

	// 20080417 mijin 추천상품 물품체크
	static int Proc_CASHSHOP_CS_PRICE(CPC *pPC, int iHotVer, int iPackageID, int iShopPrice, int iSalePrice, int iMaxOz, int iMaxMileage);
	static void SendPacket_CASHSHOP_SC_PRICE(CPC *pPC, GLOBAL_STRING_ID iErrorMsg, int iHotVer, int iPackageID = 0, int iShopPrice = 0, int iSalePrice = 0, int iMaxOz = 0, int iMaxMileage = 0);

	// 20080423 mijin 필드내 캐쉬정보 갱신
	static int Proc_CASHSHOP_SS_CASH_INFO(CPC *pPC);
	static void Proc_CASHSHOP_JOB_UPDATE_CASH(CPC *pPC, int iError, int iOz, int iMileage, const TCHAR* /*pBuffer*/);

	// 헝헹뭔찜	{{{ add by zjp 2008-08-28
	static void Proc_CASHSHOP_CS_ASK_BUY(CPC* pRequester,TCHAR* pszCharName,TCHAR* pszMsg, int nPackageID, int iPackageID[]);
	static void SendPacket_CASHSHOP_SC_ASK_BUY(CPC* pPC, GLOBAL_STRING_ID iErrorMsg, int nPackageID, int iPackageID[], TCHAR* pszRcvCharName);
	static void SendPacket_CASHSHOP_SC_ASK_BUY_RECV(CPC* pPC, TCHAR* szRequestName,TCHAR* pszMsg, int nPackageID, int iPackageID[]);
	// }}} add by zjp 2008-08-28

//
//	Cash Shop
//
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
//	Auction
//
	static void WriteAuctionError(AUCTION_SS& stAuction);

	static void MakeAUCTION_HEADER(AUCTION_HEADER* pHeader, const AUCTION_SS* pAuction);
	static void MakeAUCTION_GOODS_ITEM(AUCTION_GOODS_ITEM* pGoods, const AUCTION_SS* pAuction);
	static void MakeAUCTION_GOODS_POINT(AUCTION_GOODS_POINT* pGoods, const AUCTION_SS* pAuction);
	static void MakeITEM_AUCTION(ITEM_AUCTION* pstItemAuction, const AUCTION_SS* pAuction);
	static void MakePOINT_AUCTION(POINT_AUCTION* pstPointAuction, const AUCTION_SS* pAuction);

	// 경매매일
	static void MakeMAIL_INFO_SS4AuctionBuy(AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail);	 // 낙찰즉구시 구매자용
	static void MakeMAIL_INFO_SS4AuctionSell(AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail);	 // 낙찰즉구시 판매자용
	static void MakeMAIL_INFO_SS4AuctionCancel4Bidder(MAIL_TYPE eMailType, AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail); /* game 서버와 공통*/
	
	// 
	static void ProcAuctionOutBid(AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail);
	static void ProcAuctionFinish4Bidder(AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail);	// 즉구시 전입찰자에게 종료알림/메일처리
	static void ProcAuctionFinish4Seller(AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail);  // 즉구시 판매자에게 종료알리고/메일처리
	static void ProcAuctionFinish4Buyer(AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail);   // 즉구시 구매자에게 종료알리고/메일처리

	// 
	static int Proc_AUCTION_CS_CASH(int iSeqID, OSP_TRADE eOSPTrade, TCHAR* pszUseAccountID,  char* szBillingKey, int iOz, int iMile, int iFee, int iPeriod = 0, TCHAR* pszBuyAccountID = NULL);
	static void SendPack_AUCTION_SC_CASH(OSP_TRADE eOSPTrade, int iError, CPC *pUsePC, CPC *pBuyPC);


	static void SendPacket_AUCTION_GB_BLOCK_RELEASE(short iCategory, __int64 iAuctionID);
	static void SendPacket_AUCTION_SC_FINISH(CPC* pPC, GLOBAL_STRING_ID iErrorID, __int64 iAuctionID);
	static void SendPacket_AUCTION_SC_FINISH_SELL(CPC* pPC, __int64 iAuctionID, USERID	iBuyerID);
	static void SendPacket_AUCTION_SC_CANCEL(CPC* pPC, GLOBAL_STRING_ID iErrorID, __int64 iAuctionID);

	// 경매생성 
	static GLOBAL_STRING_ID Proc_AUCTION_CS_CREATE(CPC* pPC, AUCTION_SS* pAuction, __int64 iEnrolPrice, TRASH_ITEM* pConsumeItem);
	static GLOBAL_STRING_ID Proc_AUCTION_CS_CREATE_ELY(CPC* pPC, AUCTION_SS* pAuction, __int64 iEnrolPrice, TRASH_ITEM* pConsumeItem);
	static GLOBAL_STRING_ID Proc_AUCTION_CS_CREATE_CASH(CPC* pPC, AUCTION_SS* pAuction, __int64 iEnrolPrice, TRASH_ITEM* pConsumeItem);
	static GLOBAL_STRING_ID CreateAuction(CPC* pPC, AUCTION_INFO* pAuctionInfo, AUCTION_SS* pAuction, TRASH_ITEM* pConsumeItem, DBPCItem& tConsumeDBItem);
	static bool Proc_AUCTION_DS_CREATE(CPC* pPC, AUCTION_SS* pAuction, DBPCItem* pConsumeItem, TRASH_ITEM* pTrashItem,  TRASH_ITEM* pUpTrashItem);
	static bool SendPacket_AUCTION_SD_CREATE(CPC* pPC, AUCTION_SS* pAuction, DBPCItem* pConsumeItem, TRASH_ITEM* pTrashItem, TRASH_ITEM* pUpTrashItem);
	static void SendPacket_AUCTION_SC_CREATE(CPC* pPC, GLOBAL_STRING_ID iErrorID, AUCTION_SS* pAuction, TRASH_ITEM* pTrashItem, TRASH_ITEM *pUpTrashItem);
	static void SendPacket_AUCTION_GB_CREATE(AUCTION_SS* pAuction);
	static GLOBAL_STRING_ID Proc_AUCTION_JOB_REGISTER( CPC *pPC, TCHAR* szBillingKey,int iCurrCash, int iCurrMile, int iError, const TCHAR *pBuffer);


	// 경매입찰
	static GLOBAL_STRING_ID Proc_AUCTION_JOB_BID( CPC *pPC, TCHAR* szBillingKey,int iCurrCash, int iCurrMile, int iError, const TCHAR *pBuffer);
	static bool SendPacket_AUCTION_SD_BID(CPC* pPC, AUCTION_SS* pszAuction, AUCTION_CHAR* pstBidder3, MAIL_INFO_SS* tMail);
	static bool SendPacket_AUCTION_G2O_BID(CPC* pPC, AUCTION_SS* pszAuction, AUCTION_CHAR* pstBidder3, MAIL_INFO_SS* tMail);
	static void SendPacket_AUCTION_SC_BID(CPC* pPC, GLOBAL_STRING_ID iErrorID, AUCTION_SS* pAuction);
	static void SendPacket_AUCTION_SC_BIDDEL(AUCTION_CHAR* pUserInfo, __int64 iAuctionID);
	static void SendPacket_AUCTION_GB_BID(AUCTION_SS& stAuction);
	static void SendPacket_AUCTION_GM_BID(AUCTION_CHAR& UserInfo, AUCTION_SS& stAuction);

	// 경매즉구
	static bool Proc_AUCTION_BG_BUYOUT_CASH(   CPC *pPC, UINT8 iRefresh, AUCTION_KEY& stKey,  AUCTION_SS& stAuction, AUCTION_CHAR& stBidder , MAIL_INFO_SS& stMail, MAIL_INFO_SS& stMail2, MAIL_INFO_SS& stMail3);
	static bool Proc_AUCTION_BG_BUYOUT_ELY(  CPC *pPC, UINT8 iRefresh, AUCTION_KEY& stKey,  AUCTION_SS& stAuction, AUCTION_CHAR& stBidder , MAIL_INFO_SS& stMail, MAIL_INFO_SS& stMail2, MAIL_INFO_SS& stMail3);
	static GLOBAL_STRING_ID Proc_AUCTION_JOB_BUYOUT( CPC *pBidder, int iBidderOz, int iBidderMile, TCHAR* szBillingKey, int iSellerOz, int iSellerMile ,int iError, const TCHAR *pBuffer);
	static void SendPacket_AUCTION_SC_BUYOUT(CPC* pPC, GLOBAL_STRING_ID iErrorID, __int64 iAuctionID);
	static bool SendPacket_AUCTION_SD_BUYOUT(CPC* pPC, UINT8 iRefresh, AUCTION_KEY* pstKey, AUCTION_SS* pszAuction, AUCTION_CHAR* pstBidder3, MAIL_INFO_SS* pstMail, MAIL_INFO_SS* pstMail2, MAIL_INFO_SS* pstMail3);
	static void SendPacket_AUCTION_GB_BUYOUT(UINT8 iRefresh, INSTANCE_ID InstanceID, CHARID iCharID, AUCTION_SS& stAuction, AUCTION_KEY& stKey);

	// GS -> MS 
	static void SendPacket_AUCTION_GM_FINISH(AUCTION_CHAR* pUserInfo,GLOBAL_STRING_ID iErrorID,  __int64 iAuctionID, UINT8 iRefreshCash = 0);
	static void SendPacket_AUCTION_GM_FINISH_SELL(AUCTION_CHAR* pUserInfo,AUCTION_CHAR* pBuyerInfo,  __int64 iAuctionID, UINT8 iRefreshCash = 0);
	static void SendPacket_AUCTION_GM_BIDDEL(AUCTION_CHAR* pUserInfo, __int64 iAuctionID);
	static void SendPacket_GM_Notice(UINT16 worldID, UINT16 serverID, UINT8 displayTime, UINT8 optionFlags, UINT16 uiLen = 0, TCHAR* szMsg = NULL);
	//	Auction
//
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
//	Beauty Shop
//
	static GLOBAL_STRING_ID Proc_ITEM_CS_BASIC_FIGURE_CHANGE(CPC* pPC, int iBeautyShopID, CONTAINER_SLOT tUseItemPos[], ITEMNO iUseItemNo[]);
	static void SendPacket_ITEM_SC_BASIC_FIGURE_CHANGE(CPC *pPC, GLOBAL_STRING_ID ErrorID, int iShopID = 0, TRASH_ITEM tUseItem[] = NULL, ITEMNO iUseItemNo[] = NULL, CONTAINER_ITEM* tBasicItem = NULL);

//
//  Beauty Shop
//////////////////////////////////////////////////////////////////////////

	// MailBox

	static void SendPacket_MAILBOX_SC_SEND(CPC* pPC, GLOBAL_STRING_ID iError, UINT8 flagTrashItem, TRASH_ITEM* tAttachItem , TRASH_ITEM* tStampItem, TCHAR* szReceiver);
	static void SendPacket_MAILBOX_SC_NEWMAIL(GLOBAL_STRING_ID iError,UINT32 uiReceiverUserID,UINT32 uiReceiverCharID,_MAIL_HEADER_ATTACHMENT_SS& mailHeaderInfo,CONTAINER_ITEM& containerItem);
	static bool MailBox_CheckPosition(CPC* pPC,UINT32 uiMailBoxID,GLOBAL_STRING_ID& uiErrorID);
	static GLOBAL_STRING_ID Proc_MAILBOX_CS_SEND(CPC* pPC,UINT32 uiMailBoxID, MAIL_INFO_SS& mailInfo);
	static int Proc_MAILBOX_DS_RECEIVER_CHECK(	CPC* pPC, USERID uiReceiverUserID, CHARID uiReceiverCharID, MAIL_INFO_SS& mailInfo);
	
//////////////////////////////////////////////////////////////////////////
//
//	Lottery
//

public:
	static void ProcessLottery();;
	static void Proc_LOTTERY_SC_START();
	static int Proc_LOTTERY_CS_UPDATE(CPC* pPC, UINT32 iVer);
	static void SendPacket_LOTTERY_SC_UPDATE(CPC* pPC, GLOBAL_STRING_ID iErrorMsg, UINT32 iOldVer);
	static GLOBAL_STRING_ID Proc_LOTTERY_CS_CHOICE(CPC* pPC, UINT32 iVer, UINT16 iIndex, TRASH_ITEM& tTrashItem, ITEMNO iUsingItemNo, int iUsingEly);
	static void SendPacket_LOTTERY_SC_CHOICE(CPC* pPC, GLOBAL_STRING_ID iErrorMsg, UINT16 iRewardID, TRASH_ITEM* pTrashItem, CONTAINER_ITEM* pContainerItem);
	static void Proc_LOTTERY_DS_CHOICE(CPC* pPC, UINT16 iRewardID, __int64 iGMoney, DBPCItem& tDBPCItem, DBPCItem& DBTrashItem, TRASH_ITEM& tTrashItem);

//
//	Lottery
//
//////////////////////////////////////////////////////////////////////////

	
	// Gamble
	static GLOBAL_STRING_ID Proc_GAMBLE_CS_REQ( CPC *pPC, int iGambleID, UINT8 iBattleCount, UINT8 iNumOfUseItem, TRASH_ITEM MaterialItemData[], UINT8	iNumOfAutoSell, int iAutoSellRewardID[]);
	static bool Proc_GAMBLE_DS_REQ(CPC* pPC, UINT8 iNumOfItem, DBPCItem tDBPCItem[], UINT8 iNumOfMaterial,DBPCItem DBTrashItem[], TRASH_ITEM tTrashItem[]);

//////////////////////////////////////////////////////////////////////////
//
// 각종 게임 Event 관련.
//
	static bool OnLoginEvent(CPC *pPC);


//
//
//////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////
//
//	PVP

public:
	static void SendPacket_SECURITY_SC_CHECK(CPC* pPC);
	static void SendPacket_SECURITY_SC_INFO(CPC* pPC, GLOBAL_STRING_ID ErrorID);

public:
	static void Proc_SECURITY_CS_CHECK(CPC *pPC, SECURITY_PACKDATA* pPackData);

public:
	static void CheckSecuritySend(CPC *pPC);

//
//	PVP
//
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
//	CoolTime
//
	static void SendPacket_COOLTIME_SD_SET(CPC* pPC, int iCoolTimeID, int iApplyCoolTime);
	static void SendPacket_COOLTIME_SC_INFO(CPC* pPC);
	
//
//	CoolTime
//
//////////////////////////////////////////////////////////////////////////

	static void SendPacket_FRIEND_SC_ADD(CPC* pPC, GLOBAL_STRING_ID iErrorMsg, TCHAR* pszAccepterName);
	static void SendPacket_FRIEND_SC_ACCEPT(CPC* pPC, GLOBAL_STRING_ID iErrorMsg, FRIEND_INFO& tFriendInfo);
	static void SendPacket_FRIEND_SC_ADD_RECV(CPC* pPC, GLOBAL_STRING_ID iErrorMsg,USERID iRequesterUserID, CHARID iRequesterCharID, TCHAR* pszRequesterName);
	static GLOBAL_STRING_ID Proc_FRIEND_MG_ADD_RECV(CPC* pAccepter, USERID uiUserID, CHARID uiCharID, TCHAR* pszCharName);
	static GLOBAL_STRING_ID Proc_FRIEND_CS_ADD(CPC* pPC,TCHAR* pszCharName);
	static GLOBAL_STRING_ID Proc_FRIEND_CS_ACCEPT(CPC* pAccepter, CPC* pRequester);
	static GLOBAL_STRING_ID Proc_FRIEND_CS_ACCEPT(CPC* pAccepter,  UINT8 iFlag, USERID iRequesterUserID, CHARID iRequesterCharID,TCHAR* pszCharName);
	static GLOBAL_STRING_ID AvailableFriendAdd(CPC* pPC, TCHAR* pszCharName);
	static GLOBAL_STRING_ID Proc_FRIEND_MG_ACCEPT(CPC* pPC, FRIEND_INFO* pFriendInfo);



	static int FriendList_GetList(CPC* pPC);
	static int FriendList_Add(CPC* pPC,TCHAR* pszCharName);
	static int FriendList_Delete(CPC* pPC,TCHAR* pszCharName);
	static int BlockList_GetList(CPC* pPC);
	static int BlockList_Add(CPC* pPC,TCHAR* pszCharName);
	static int BlockList_Delete(CPC* pPC,TCHAR* pszCharName);
	static int BlockList_IsBlocked(CPC* pPC,TCHAR* pszTargetName);

	static void Logging_Event(CPC *pOwner, CEventCheck* pEventCheck, int iCount =1, TCHAR* pszEtc = NULL);
	static bool Log_Connect(CPC* pPC,int eConnectLogType);

	static bool Log_Item_Base(CPC* pPC,int iLogType,UINT uiItemID,UINT64 uiSerialNO,int eItemLogType,COSPPacket4Log& log);
	static bool Log_ItemEx(CPC* pPC,int iLogType,UINT uiItemID,UINT64 uiSerialNO,int eItemLogType,CPC* pTarget,TCHAR* pszEtc /*= NULL*/);

	static void Log_Item_Base(TCHAR* pszAccount, TCHAR* pszCharName, TCHAR* pszIP, int iStageID, int iMapGroupID, int iPosX, int iPosY, 
							int iLogType, UINT uiItemID, UINT64 uiSerialNO, int eItemLogType, COSPPacket4Log& log);
	static void Log_Item_Ex(COSPPacket4Log& log, TCHAR* pszAccount, TCHAR* pszCharName, TCHAR* pszIP, UINT64 nCount, UINT64 iCurrMoney);
	static void Log_Item_Cash(COSPPacket4Log& log, TCHAR* pszAccount, UINT iOz, UINT iMile, UINT64 nCount, UINT64 iCurrMoney);
	static void Log_Auction_Create(AUCTION_SS *pstAuction, TCHAR* pszIP,  int iStageID, int iMapGroupID, int iPosX, int iPosY,  UINT64 iCurrMoney);
	static void Log_Auction_Bid(AUCTION_SS *pstAuction, TCHAR* pszIP,  int iStageID, int iMapGroupID, int iPosX, int iPosY,  UINT64 iCurrMoney);
	static void Log_Auction_Cancel_Bid(AUCTION_SS *pstAuction);
	static void Log_Auction_BuyOut_Seller(AUCTION_SS *pstAuction);
	static void Log_Auction_BuyOut_Buyer(AUCTION_SS *pstAuction, TCHAR* pszIP,  int iStageID, int iMapGroupID, int iPosX, int iPosY,  UINT64 iCurrMoney);

	static bool Log_Item(CPC* pPC,UINT uiItemID,UINT64 uiSerialNO,int eItemLogType,int nCount,CPC* pTarget);
	static bool Log_Item2(CPC* pPC,UINT uiItemID,UINT64 uiSerialNO,int eItemLogType,int nCount,TCHAR* pTargetCharName);
	static bool Log_Ely(CPC* pPC,int eItemLogType,UINT64 nElyAmount,CPC* pTarget);
	static bool Log_Ely2(CPC* pPC,int eItemLogType,UINT64 nElyAmount,TCHAR* pTargetCharName);
	static bool Log_Say(CPC* pPC,int eSayLogType,TCHAR* pszTargetLoginID,TCHAR* pszTargetCharName,TCHAR* pszMsg,int nMsg);
	static bool Log_CheatKey(CPC* pPC,int eLogType_Cheatkey,CPC* pTarget,TCHAR* pszEtc);
	static bool Log_Char_Etc(CPC* pPC,int eLogType,TCHAR* pszEtc,int iValue);

	static bool IsGameServer(UINT16 wServerID);

#ifdef _NEW_LOG_CONN
	static bool Log_CurrentUsers(UINT uiWorldID, UINT uiServerID, int iCurUsers);
#else
	static bool Log_CurrentUsers(int iCurUsers);
	static bool Log_CurrentUsers(INT32 iProviderNo, int iCurUsers);
#endif
	static bool Log_AdditionalCharInfo();
	static bool Log_CashItem(CPC* pPC,UINT uiItemID,UINT64 uiSerialNO,int eItemLogType,int nCount,int iOz, int iMileage, TCHAR* pTargetCharName,TCHAR* pszETC = NULL);

	// 소모성 캐쉬아이템의 사용로그 (시간제 아이템 연장,뷰티샵의 쿠폰 사용,...등등)
	// pszEtc상에 대상 아이템에 대한 부가적인 정보 남김
	//{
		//		시간제 아이템 연장	: <serialNo>:<itemID>,[<oldTime>]=>[<newTime>]
		//		뷰티샵				: <serialNo>:<oldItemID>,<newItemID>[,<serialNo>:<oldItemID>,<newItemID>,...]
		static bool Log_Use(CPC* pPC,int eLogType,int eSubLogType,UINT uiItemID,UINT64 uiSerialNO,TCHAR* pszEtc);
	//}

	//static bool LoggingCreateItem(CPC *pOwner, ITEM &NewItem, ITEM_CREATE_TYPE CreateType, int iCount );
	static bool LoggingUpgradeItem(CPC *pOwner, ITEM *pItem, int loggingType,int nCount,CPC* pTarget, bool bSuccess, bool bDestroy,bool bCashItem = false);
	static bool Logging_Item2(CPC *pOwner, CItem *pNewItem,int loggingType,int nCount,CPC* pTarget);
	static bool Logging_Item(CPC *pOwner, ITEM *pItem,int loggingType,int nCount,CPC* pTarget = NULL ,TCHAR* pszEtc = NULL);

	static bool Logging_CashItem(CPC *pOwner, ITEM *pItem,int loggingType,int nCount,int iOz, int iMileage, TCHAR *szTargetName,TCHAR* pszEtc = NULL);
    
	// 피로도 시스템
	static void	FDS_Notice(UINT32 uiUserID,int iOnlineMinutes,int iOfflineMinutes,UINT32 uiOption);
	static void	FDS_QueryState(UINT32 uiUserID,int iOnlineMinutes,int iOfflineMinutes,UINT32 uiOption);

	// 2008.03.03 dhpark 서버시간/정보 송신
	static void SendPacket_SERVERTIME_SC_INFO(CPC* pPC, SYSTEMTIME* pServerTime);
	static void Proc_SERVERTIME_CS_INFO(CPC *pPC);

	static void ClearEveryDayQuest(CPC* pPC, int iNpcID);
	
	//	2008-8-18 랙箇윙걷句口，侊價츰
	static void BroadCastMsgUseCash(char *pszData, UINT uDataLen);

	//	2008-9-17 뭔찜겟괜芎， 侊價츰
	static int BuyGambleCH(CPC *pPC, UINT64 uGambleVersion, UINT uIndex, CONTAINER_SLOT& UsingItemPos, ITEMNO& iUsingItemNo, unsigned short usServerPoint);
	//	뒤랗늴뭔찜宅겟괜芎청唐밑溝
	static int BuyGambleCHSecond(CPC *pPC, UINT64 uGambleVersion, UINT uIndex, CONTAINER_SLOT& UsingItemPos, ITEMNO& iUsingItemNo, unsigned short usServerPoint);

	//	2008-9-18 뭔찜겟괜芎，侊價츰
	static void BuyGambleUsingCashFirst(CPC *pPC, char *pszData, UINT uDataLen);
	static void BuyGambleUsingCashSecond(CPC *pPC, char *pszData, UINT uDataLen);	
	static void CheckGambleResultAndGiveItemToPC(CPC *pPC);			//	쇱꿴鯤소돨뭔찜榴檄，깻할쉥鯤소돨膠틔警속돕鯤소꾑욋櫓

	//	2008－10－14 못鯤소꾑욋警속膠틔
	static int SDAddItem(CPC *pPC, ITEMID itemID, UINT16 uCount = 1, int nLevel = 0, size_t sIndex = 0);
	static int DSAddItem(CPC *pPC, DBPCItem* tContainerItem);
	// {{{ add by zjp 2008-11-03 녘膠圈玖斤口
	static void SendPacket_SD_GetPetDetail(CPC* pPC);
	static void SendPacket_SD_RemovePetDetail(ITEMNO& iItemNo);
	static void SendPacket_SD_SetPetDetail(ITEMNO& iItemNo, t_PetAttr_Info& info);
	static void AddPetFromLDT(CPC *pPC, CItem* pItem, UINT8 uSlotIndex);
	// }}} add by zjp 2008-11-03

	// 2008-11-19 zjp 쏵흙뒈暠離댕훙鑒掘齡
	static bool CheckEventMaxPC(CEvent* pEvent);
	static GLOBAL_STRING_ID CheckEventLimit(CEvent* pEvent);

	//	角뤠찮璃써삯係숭 2008－12－16 wsm
	static bool CanMarry(CPC* pPC);
	static void Marriage_DB_Save(CPC* pPC, CPC* pPCBegging);
	static void ProcessAndBroadCastMarriage(DBMARRIAGE& stDBMarriage);
	static bool CheckDivorceMarriage(CPC* pPC);
	static void ProcessAndBroadCastDivorce(DBDIVORCE& dbDivorce);
	static void DivorceCompensate(CPC* pPC, DBDIVORCEINFO& DBDivorceInfo);

	// mijin Weddding
	static void AddLovePoint(CPC *pPC, int iLP);
	static bool AddLovePointMax(CPC *pPC, int iLP, bool bDBUpdate = true, bool bLPMUpdateTime = false); //레벨업 했을때 true 리턴

	static int CheckWeddingPartingTime(CPC* pPC);

	static bool MakeConsumptionItemForWedding(CPC* pPC, UINT32 iItemID, DBPCItem* pDBPCItem, TRASH_ITEM * pTrashItem);

	static void ProcessWeddingCeremony();

	//static bool OnWeddingPortalEvent(CPC *pPC, DEST_SPOT *pDest, int iFacing);

	static void SendPacket_WEDDING_SC_INFO(CPC* pPC);
	static void SendPacket_WEDDING_SC_REQUEST(CPC* pPC, char* pszCharName, UINT8 iWeddingType, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_WEDDING_SC_REQUEST_RECV(CPC* pPC, UINT8 iWeddingType, char* pszCharName);
	static void SendPacket_WEDDING_SC_RESPONSE(CPC* pPC, char* pszCharName, UINT8 iWeddingType, GLOBAL_STRING_ID ErrorID, UINT8 iAccept = 0, int iTrashItemCnt = 0, TRASH_ITEM* pTrashItem = NULL);
	static void SendPacket_WEDDING_SC_PARTING(CPC* pPC, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_WEDDING_SC_MOTION_STARTEND(CPC* pPC, UINT8	iStartEnd);
	static void SendPacket_WEDDING_SC_UPDATEMEMBER(CPC* pPC, GU_ID PartnerID, UINT16 iServerID, int usStageID, int usMapGroupID);
	static void SendPacket_WEDDING_SC_SUMMON_RESPONSE(CPC* pPC, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_WEDDING_SC_SUMMON_RESPONSE_RECV(CPC* pPC, GLOBAL_STRING_ID ErrorID, UINT8 byAccept);
	static void SendPacket_WEDDING_SC_SUMMON_REQUEST(CPC* pPC);
	static void SendPacket_WEDDING_SC_WEDDING_CANCEL(CPC* pPC);
	static void SendPacket_WEDDING_SC_SUMMON_REQUEST_ERR(CPC* pPC, GLOBAL_STRING_ID ErrorID);

	static void SendPacket_WEDDING_GM_REQUEST(CPC* pPC, char* pszCharName);
	static void SendPacket_WEDDING_GM_REQUEST_RECV(UINT16 wActServerID, INSTANCE_ID ActPCIID, char* pszRcvCharName, GLOBAL_STRING_ID ErrorID);
	static void SendPacket_WEDDING_GM_RESPONSE(CPC* pPC, char* pszCharName, UINT8 iAccept);
	static void SendPacket_WEDDING_GM_RESPONSE_RECV(CPC* pPC, char* pszCharName, GLOBAL_STRING_ID ErrorID, UINT64 iWeddingID = 0);
	static void SendPacket_WEDDING_GM_UPDATEMEMBER(CPC* pPC, CHARID charID);
	static void SendPacket_WEDDING_GM_PARTING(UINT64 iWeddingID, CPC* pActPC, CHARID PartCharID, TIMESTAMP_STRUCT partingTime);
	static void SendPacket_WEDDING_GM_PARTLOGIN(UINT64 iWeddingID, CPC* pActPC, CHARID PartCharID);
	static void SendPacket_WEDDING_GM_UPDATE_LPM(UINT64 iWeddingID, CPC* pActPC, CHARID PartCharID, UINT8 iLv, int iLPM);

	static void SendPacket_WEDDING_SD_RESPONSE(UINT8 iWeddingType, UINT64 iWeddingID, CPC* pActPC, CHARID RcvCharID, char* RcvCharName, INT64 iActEly = 0, int iActDBPCDelItemCnt = 0, DBPCItem* pActDBPCDelItem = NULL, TRASH_ITEM* pTrashItem = NULL);
	static void SendPacket_WEDDING_DS_RESPONSE(UINT8 iWeddingType, UINT64 iWeddingID, CHARID ActCharID, CHARID RcvCharID, char* ActCharName, char* RcvCharName, int iTrashItemCnt, TRASH_ITEM* pTrashItem);
	static void SendPacket_WEDDING_SD_LEVELUP(CPC* pPC);
	static void SendPacket_WEDDING_SD_UPDATE_LP(CPC* pPC);
	static void SendPacket_WEDDING_SD_PARTING(UINT64 iWeddingID, CPC* pActPC, CHARID PartCharID, INT64 iActEly, UINT8 oldStatus);
	static void SendPacket_WEDDING_SD_UPDATE_LPM(CPC* pPC, bool bLPMUpdateTime);
	static void SendPacket_WEDDING_DS_PARTING(UINT64 iWeddingID, TIMESTAMP_STRUCT partingTime, CHARID ActCharID, CHARID PartCharID);
	static void SendPacket_WEDDING_SD_CHAT(UINT64 iWeddingID);
	
	static void Proc_WEDDING_CS_REQUEST(CPC* pActPC, UINT8 iWeddingType, TCHAR* pszRcvCharName, int iEly = 0, CONTAINER_SLOT* pItemSlot = NULL);
	static void Proc_WEDDING_CS_RESPONSE(CPC* pActPC, UINT8 iWeddingType, TCHAR* pszActCharName, UINT8 iAccept);
	static void Proc_WEDDING_CS_PARTING(CPC* pPC, int iEly);
	static void Proc_WEDDING_CS_CHAT(CPC* pPC);
	static void Proc_WEDDING_CS_UPDATEMEMBER(CPC* pPC);
	static void Proc_WEDDING_CS_SUMMON_RESPONSE(CPC* pPC, UINT8 byAccept);

	static void Proc_WEDDING_SC_WEDDING_CANCEL(CPC* pPC);

	static void Proc_WEDDING_SD_RESPONSE(UINT8 iWeddingType, UINT64 iWeddingID, CHARID ActCharID, CHARID RcvCharID, char* ActCharName, char* RcvCharName, UINT64 iActEly = 0, int iActDBPCDelItemCnt = 0, DBPCItem* pActDBPCDelItem = NULL , TRASH_ITEM* pTrashItem = NULL);
	static void Proc_WEDDING_DS_RESPONSE(UINT8 iWeddingType, UINT64 iWeddingID, CHARID ActCharID, CHARID RcvCharID, char* ActCharName, char* RcvCharName, int iTrashItemCnt, TRASH_ITEM* pTrashItem);
	static void Proc_WEDDING_SD_LEVELUP(UINT64 iWeddingID, UINT8 iLv);
	static void Proc_WEDDING_SD_UPDATE_LP(UINT64 iWeddingID, CHARID CharID, int iLP);
	static void Proc_WEDDING_SD_PARTING(UINT64 iWeddingID, CHARID ActCharID, CHARID PartCharID, UINT64 iEly, UINT8 oldStatus);
	static void Proc_WEDDING_SD_UPDATE_LPM(UINT64 iWeddingID, int iLPM, UINT8 iLPMUpdateTime);
	static void Proc_WEDDING_DS_PARTING(UINT64 iWeddingID, TIMESTAMP_STRUCT partingTime, CHARID ActCharID, CHARID PartCharID);
	static void Proc_WEDDING_SD_CHAT(UINT64 iWeddingID);
	
	// Cheat Command
	//{
		static void RegisterCheatCommand();

		DEFINE_CHEAT_COMMAND_PROC(Portal);
		DEFINE_CHEAT_COMMAND_PROC(Goto);
		DEFINE_CHEAT_COMMAND_PROC(Haul);

		DEFINE_CHEAT_COMMAND_PROC(HP);
		DEFINE_CHEAT_COMMAND_PROC(SP);
		DEFINE_CHEAT_COMMAND_PROC(Ely);
		DEFINE_CHEAT_COMMAND_PROC(Exp);
		DEFINE_CHEAT_COMMAND_PROC(SkillPoint);
		DEFINE_CHEAT_COMMAND_PROC(Level);
		DEFINE_CHEAT_COMMAND_PROC(GiveItem);
		DEFINE_CHEAT_COMMAND_PROC(LearnSkill);
		DEFINE_CHEAT_COMMAND_PROC(AddTitle);
		DEFINE_CHEAT_COMMAND_PROC(ClearSkill);
		DEFINE_CHEAT_COMMAND_PROC(MapEvent);
		DEFINE_CHEAT_COMMAND_PROC(Notice);
		DEFINE_CHEAT_COMMAND_PROC(ServerStatus);
		DEFINE_CHEAT_COMMAND_PROC(ChangeClass);

		DEFINE_CHEAT_COMMAND_PROC(Where);
		DEFINE_CHEAT_COMMAND_PROC(Version);

		DEFINE_CHEAT_COMMAND_PROC(ExtendSlot);
		DEFINE_CHEAT_COMMAND_PROC(Speedup);
		DEFINE_CHEAT_COMMAND_PROC(Fatigue);

		DEFINE_CHEAT_COMMAND_PROC(Offline);
		DEFINE_CHEAT_COMMAND_PROC(Reconnect);
		DEFINE_CHEAT_COMMAND_PROC(ForceChannelChange);

		DEFINE_CHEAT_COMMAND_PROC(Hide);
		DEFINE_CHEAT_COMMAND_PROC(SubLogic);

		DEFINE_CHEAT_COMMAND_PROC(Kickout);
		DEFINE_CHEAT_COMMAND_PROC(CashShop);

		DEFINE_CHEAT_COMMAND_PROC(Stat);

		// Test
		DEFINE_CHEAT_COMMAND_PROC(Test_Gift);

		// 테스트
		DEFINE_CHEAT_COMMAND_PROC(Wish);

		// Test
		DEFINE_CHEAT_COMMAND_PROC(PVPPoint);

		// 몹생성
		DEFINE_CHEAT_COMMAND_PROC(CreateMob);

		// 맵이벤트생성(동적생성타입만 가능)
		DEFINE_CHEAT_COMMAND_PROC(CreateMapEvent);

		// 맵이벤트삭제(동적생성된것만 가능)
		DEFINE_CHEAT_COMMAND_PROC(DeleteMapEvent);

		DEFINE_CHEAT_COMMAND_PROC(AddItemExp);

};
