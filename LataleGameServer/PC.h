#pragma once

#include "Character.h"
#include "ODBC4GameDB.h"

class CIOCPThread;
class CLataleWorkerThread;
class CPacketComposer;

class CContainer;
class CItem;
class CItemInfo;


//#ifdef _USING_NPROTECT
//	#include "nProtect/ggsrv.h"
//#endif


#include "../LataleGameLogic/ItemManager.h"
#include "../LataleGameLogic/Container.h"
#include "../LataleGameLogic/UDFCommand.h"
#include "../LataleGameLogic/PCSkill.h"
#include "../LataleGameLogic/Trade.h"
#include "../LataleGameLogic/QuestList.h"
#include "../LataleGameLogic/MissionList.h"
#include "../LataleGameLogic/TitleList.h"

#include "../LataleGameLogic/BlockList.h"
#include "../LataleGameLogic/FriendList.h"

#include "../LataleGameLogic/GameOptions.h"
#include "../LataleGameLogic/PermissionInfo.h"
#include "../LataleGameLogic/FestivalHandler.h"
#include "../LataleGameLogic/Cash.h"
#include "../LataleGameLogic/WishList.h"
#include "../LataleGameLogic/CashShopInfo.h"
#include "../LataleGameLogic/FreeMarket.h"
#include "../LataleGameLogic/BitArray.h"
#include "../LataleGameLogic/gamblemanagerch.h"
#include "../LataleGameLogic/gamblepersonalinfo.h"
#include "../LataleGameLogic/Wedding.h"

#include ".\petmanager.h"
#include ".\marriageinfo.h"
#include "SecurityChecker.h"

// 10분마다 PC(스탯/Item/Skill) 정보를 저장
#define TIME_SAVEDB_PERIOD	600000			// 10분마다 SaveDB

//------------------------------------------------------------------------------
const int DOING_NONE		= 1 << 0;	// 1
const int DOING_LOGIN		= 1 << 1;	// 2
const int DOING_PORTAL		= 1 << 2;	// 4
const int DOING_PLAY		= 1 << 3;	// 8
const int DOING_LOGOUT		= 1 << 4;	// 16
const int DOING_TRADE		= 1 << 5;	// 32
const int DOING_CUTIN		= 1 << 6;	// 64
const int DOING_CASHSHOP	= 1 << 7;	// 128
const int DOING_CASHSHOP_OUT= 1 << 8;	// 256
const int DOING_RCVTRADE	= 1 << 9;	// 512
const int DOING_FMOPEN		= 1 << 10;	// 1024
const int DOING_FMIN		= 1 << 11;	// 2048
const int DOING_RCVINVITE_CHATROOM	= 1 << 12;	// 4096			// 대화초대 받은 상태
const int DOING_GAMBLE_CH	= 1 << 13;	//	鯤소뭔찜겟괜芎
const int DOING_WEDDING		= 1 << 14;							//결혼식 하는중인 상태

// 플레이중이지 않은 상태를 따로 정의합니다.
const int DOING_NOTPLAY		= DOING_NONE | DOING_LOGIN | DOING_LOGOUT;
//------------------------------------------------------------------------------

#define UPDATE_DB_INTERVAL (10*60) // per sec 
#define CHAT_AVAILABLE_INTERVAL (1*1000) // 1m sec 

class CPCBaseAbility
{
	UINT16 m_uiStatPercent[STAT_TOTAL] ;
};

class CPCEffectAbility
{
	INT16 m_uiStatPercent[STAT_TOTAL];
};


class CPC : public CCharacter, public CSkillHandler
{
public:
	CPC(void);
	virtual ~CPC(void);


	bool IsValid();			// pc로딩시 유효성 검증.
	bool IsValidExp();		// 레벨당 경험치 구간 검증.

	void OnDisconnect();

	inline UINT32 GetUserID()		{return m_uiUserID;};
	inline PASSPORT GetPassport()	{return m_uiPassport;	}

	inline EXP GetCurrExp()			{return m_iExp;};
	inline EXP GetNextExp()			{return GetLevelUpMgr()->GetNextExp(GetLevel());}
	inline EXP GetBaseExp()			{return GetLevelUpMgr()->GetBaseExp(GetLevel());}

	inline int GetFame( )			{ return m_Fame.GetCurrStatus(); }
	inline int GetBasicFame	( )		{ return m_Fame.GetStatus(STAT_VALUE_BASIC); }
	
	inline void AddEffectFame	(int iFame )		{ m_Fame.AddStatus(STAT_VALUE_EFFECT,iFame); }
	inline void AddBasicFame	(int iFame )		{ m_Fame.AddStatus(STAT_VALUE_BASIC,iFame); }
	inline void AddRatioFame	(int iFameRatio)	{ m_Fame.AddStatus(STAT_VALUE_PERCENT,iFameRatio); }

	inline int GetBuyRatio()	{return 100;} // 추가
	inline int GetSellRatio()	{return 100;} // 추가

	inline UINT64 GetMoney()		{return m_uiMoney;}
	inline UINT64 GetStorageMoney() { return m_uiStorageMoney; }
	inline UINT32 GetTitleID()		{ return m_uiTitleID; }
	inline void SetExp(EXP iExp)	{ m_iExp = iExp; }
	inline void SetMoney(UINT64 uiMoney) { m_uiMoney = uiMoney; }
	inline void SetStorageMoney(UINT64 uiStorageMoney) { m_uiStorageMoney = uiStorageMoney; }
	inline void SetTitleID(UINT32 uiTitleID) { m_uiTitleID = uiTitleID; }

	// 2005.07.27 dhpark Trade관련
	inline CTrade* GetTrade()		{ return &m_objTrade; }
	inline UINT32 GetTradePCID()	{ return m_uiTradePCID; }
	inline void SetTradePCID(UINT32 uiTradePCID) { m_uiTradePCID = uiTradePCID; }

	// 2005.09.13 dhpark Quest관련
	inline CQuestList* GetQuestList()		{ return &m_objQuestList; }
	inline CMissionList* GetMissionList()	{ return &m_objMissionList; }

	// 2005.09.30 dhpark PCStatus관련
	void MakePos(PCSTATUS_POS* pPos);

	// 2005.11.14 dhpark 팀관련
	inline UINT32 GetTeamID()				{ return m_uiTeamID; }
	inline void SetTeamID(UINT32 uiTeamID)	{ m_uiTeamID = uiTeamID; }

	// 2006.03.31 dhpark 타이틀관련
	inline CTitleList* GetTitleList()		{ return &m_objTitleList; }

	// 2006.04.11 dhpark 찜관련
	inline CWishList* GetWishList()			{ return &m_objWishList; }

	// 2006.05.15 dhpark 개인상점
	inline CFreeMarket* GetFreeMarket()		{ return &m_objFreeMarket; }

	// 캐쉬 체크 mijin 20080305
	inline CHARACTER_CASH_INFO& GetCashInfo()	{return m_stCASH;}
	inline int GetCash()						{return m_stCASH.iCash;	}
	inline int GetMile()						{return m_stCASH.iMile; }
	
	inline void SetOz(int iOz)					{if( iOz >= 0) m_stCASH.iCash = iOz; else m_stCASH.iCash = 0;}
	inline void SetMile(int iMile)				{if( iMile >= 0) m_stCASH.iMile = iMile; else m_stCASH.iMile = 0;}
	inline void SetCash(int iCash, int iMile)	{SetOz(iCash); SetMile(iMile);}	

	inline void SetHotInfo(UINT8 uiHotCashShopMode)	{m_stCASH.uiHotCashShopMode = uiHotCashShopMode;}
		

//-----------------------------------------------------------------------------
// 상태제어

	inline int CheckDoing(int iDoing) { if(m_iDoing & iDoing) return m_iDoing; return 0; }
	inline void SetDoing(int iDoing) { m_iDoing = iDoing; }
	inline int GetDoing() { return m_iDoing; }

	inline bool IsBlock() { return m_bBlock; }
	inline void SetBlock() { m_bBlock = true; }
	inline void UnsetBlock() { m_bBlock = false; }

// 상태제어
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// 2006.06.21 dhpark 웨이포인트

	void GetWayPoint(int arrWayPoint[]);
	void SetWayPoint(int arrWayPoint[]);
	void SetWayPoint(int iWayPointID);
	bool CheckWayPoint(int iWayPointID);

// 웨이포인트
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// 2007.04.14 dhpark 길드

	void SetGuild(PCGUILD* pPCGuild) { if(!pPCGuild) return; memcpy(&m_stPCGuild, pPCGuild, sizeof(PCGUILD)); }
	void SetGuild(DBPCGUILD* pDBPCGuild); // 2007.06.05 dhpark 시간정보를 계산하여 PCGUILD정보에 저장하는 함수
	PCGUILD* GetGuild() { return &m_stPCGuild; }
	//2007.08.24 dhpark 길드포인트 / 길드포인트획득량증가율
	bool AddGPoint(INT32 iGPoint);
	bool AddGPointFactor(INT32 iGPointFactor);
	INT32 GetGPointFactor() { return m_iGPointFactor; }
	void SetGPointFactor(INT32 iGPointFactor) { m_iGPointFactor = iGPointFactor; }

// 길드
//-----------------------------------------------------------------------------

	bool CheckMissionFlag(int iMissionFlag);
	void GetMissionFlag(int arrMissionFlag[]);
	void SetMissionFlag(int iMissionFlag);
	void SetMissionFlag(int arrMissionFlag[]);

	virtual bool IsDead(){return (GetHP() < 1 || m_State == GOB_STATE_DEAD)? true:false;};
	virtual bool IsInvincible();
	bool IsWeaponChange();


	void SetUserID(UINT32 userID) {::InterlockedExchange(reinterpret_cast<LPLONG>(&m_uiUserID),userID);};
	void SetPassport(UINT32 passport){::InterlockedExchange(reinterpret_cast<LPLONG>(&m_uiPassport),passport);};
	void SetLoginID(TCHAR* pszLoginID);
	void SetPeerIPAddress(TCHAR* pszIP);
	TCHAR* GetLoginID(){return m_szLoginID;}
	TCHAR* GetPeerIPAddress(){return m_szIP;}
	void InitLoginTime();
	time_t GetLoginTime(){return m_tmLoginTime;}

	void SetWorldID(WORLD_ID worldID){m_uiWorldID = worldID;}
	WORLD_ID GetWorldID(){return m_uiWorldID;}

	virtual bool GetCharInfo2(CHARACTER_INFO2* pCharInfo);

	//void MakePacket(PACKETID packetID,CPacketComposer& packet);

	bool LevelUp();
	void SetStatPoint(short iStatPoint);
	bool LevelDown();
	bool RefreshLevelStat(PC_STAT &tBaseStat);

	
	void OnLogin();
	void OnLogout();
	virtual void OnDead(KNOCKBACK_INFO& Info);

	void ApplyCoolTime(int iNumOfCoolTime, COOL_TIME CoolTimeInfo[], int iCurrEffectLv);

	unsigned short SendCoolTimeInfos(CPacketComposer& packet);
	
	//////////////////////////////////////////////////////////////////////////////
	// DataBase Section
	//////////////////////////////////////////////////////////////////////////////

	void SaveDB();
	bool SaveDB(CODBC4GameDB *pGameDB);


	//////////////////////////////////////////////////////////////////////////
	// Setting Member by Selected DB Data 
	//////////////////////////////////////////////////////////////////////////

	bool LoadItem(DBPCItem *tPCItemData, TIMESTAMP_STRUCT&	CurrTime );
	bool SetItemInfo(DBPCItem *tPCItem);
	
	bool UnSetItem(CONTAINER_TYPE ContainerType, UINT8 iContainerSlot);

	void SetBaseStat	( PC_STAT &tBaseStat	);
	void SetPVPStat		( PC_PVP_STAT &tStat	);
	bool SetDBData		( DBDataPC *pDBDataPC	);
	bool SetFestival	( FESTIVAL &Festival	);
	int  LoadComplete();

	void GetEffectStatusInfo(EFFECT_STATUS_INFO &tEffectStat);
	// db에 save 할때
	void GetBasicInfo(DBDataPC &tPCData);

	// DBJobQueue를 사용한 Save DB
	//{
		inline UINT64 MakeTimerID4DBJobQueue(int iIDType);
		inline DWORD GetSavePeriod4DBJobQueue();
	//}

	// Lock
	//{
		CLockObject* GetLockObject(){return &m_LockObject;}
		void Lock(){m_LockObject.Lock();}
		void Unlock(){m_LockObject.Unlock();}
	//}
		// Cool time Handler
		CCoolTimeHandler m_CoolTimeHandler;

//#ifdef _USING_NPROTECT
//public:
//
////private:
//	CCSAuth2* m_pCSA;
//#endif
		int		GetStatProb(STAT tStatType, STAT_VALUE_TYPE tValueType);
		void	SetStatProb(STAT tStatType, STAT_VALUE_TYPE tValueType, int iValue);

		void GiveAura(SynchRegionSet& RegionSet);
		void RemoveAura(SynchRegionSet& RegionSet);

		//DWORD	GetLogoutTime() {return m_tmLogoutTime;}
		void	SetLogout() {m_bIsLogout = true;}
		bool	GetLogout() {return m_bIsLogout;}
		void	UnsetLogout() {m_bIsLogout = false;}

		void	SetLogoutBlock(unsigned int uiDuringTime);
		void	UnsetLogoutBlock();
		bool	GetLogoutBlock() {return m_bLogoutBlock;}
		bool	CheckLogout();

//-----------------------------------------------------------------------------
// 2008.05.22 dhpark 보안툴 검증

		CSecurityChecker* GetSecurity() { return &m_objSecurityChecker; };
		bool	IsWillBeDisconnect() { return m_bWillBeDisconnect; }
		void	SetWillBeDisconnect(bool bSet) { m_bWillBeDisconnect = bSet; }
		void	Log_Security(long lError);

// 보안툴 검증
//-----------------------------------------------------------------------------

private:

	friend class CPCMain;

	CLockObject m_LockObject;

	//CCash	m_Cash;
	BOOL	m_bDeleting;

	WORLD_ID m_uiWorldID;
	UINT32	m_uiUserID;
	UINT32	m_uiPassport;
	TCHAR	m_szLoginID[MAX_LEN_ID];
	TCHAR	m_szIP[LEN_IP+4];
	time_t	m_tmLoginTime;


	bool	m_bLogoutBlock;		// mijin 로그아웃블럭하기 위함
	bool	m_bIsLogout;		// mijin 로그아웃 이벤트가 들어왔는지
	DWORD	m_dwLogoutBlockTime; // mijin 블럭 해제 되어야 되는시간
	//DWORD	m_dwDuringTime;		// mijin LogoutBlock설정후 설정해제되어야되는 시간

	UINT64	m_uiMoney;
	UINT64	m_uiStorageMoney;
	EXP		m_iExp;
	UINT32	m_uiTitleID;
	
	GOB_SEQ_INDEX m_eCurSeqIndex;
	GOB_SEQ_INDEX m_eRevAttackSeqIndex;

	
	CStatus m_Fame;			// 명성치 

	int		m_iTownMap;	// 여관
	int		m_iRevivalMap;	// 임의 위치 (DBDataPC::uiRevivalMap)

	float	m_fAccumulateProcessTime;
	float	m_fRemainProccessTime;

	DWORD	m_dwRevivalTime;
	DWORD	m_dwGiftReqDBTime;
	UINT8	m_iGiftReqCount;
	DWORD	m_dwUpdateDBTime;

	bool m_bBucklerEquip;
	unsigned int m_uiCurActivitySkillID;

	CContainer *m_Containers[CONTAINER_MAX]; // 컨테이너	

	// quick slot
	CQuickSlot	m_QuickSlot;

	// 2005.07.27 dhpark Trade관련
	CTrade			m_objTrade;			// 트레이드객체
	// 2006.04.17 dhpark 상태관련 수정하면서 거래요청자정보를 여기에 추가합니다.
	CHARID			m_uiTradePCID;

	// Community : Frind/Block list,...
	CFriendList m_FriendList;
	CBlockList m_BlockList;				// BlockList

	// 2005.09.13 dhpark Quest관련
	CQuestList		m_objQuestList;
	CMissionList	m_objMissionList;
	
	// 2005.11.14 dhpark 팀관련
	UINT32			m_uiTeamID;

	CGameOptions	m_GameOptions;
	CPermissionInfo	m_PermissionInfo;

	// 각종 이벤트 관려
	CFestivalHandler m_FestivalHandler;
	CGiftBox		 m_GiftBox;
//-----------------------------------------------------------------------------
// 상태제어

	int m_iDoing;
	bool m_bBlock;

// 상태제어
//-----------------------------------------------------------------------------

	// 2006.03.08 dhpark PC의 유저정보를 저장하게하여 MgmtServer 재시작시 송신용으로 사용합니다.
	// 다른 정보들은 만들수있는데 패스포트정보나 로그인시간등은 저장하고 있어야해서 전체를 저장하도록 했습니다.
	ONLINE_USER_INFO	m_stUser;

	// 2006.03.31 dhpark 타이틀관련
	CTitleList		m_objTitleList;

	// 2006.04.11 dhpark 찜관련
	CWishList		m_objWishList;

	// 2006.05.15 dhpark 개인상점
	CFreeMarket		m_objFreeMarket;

//-----------------------------------------------------------------------------
// 2006.06.21 dhpark 웨이포인트

	CBitArray		m_objWayPoint;

// 웨이포인트
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// 2007.04.14 dhpark 길드

	PCGUILD			m_stPCGuild;
	INT32			m_iGPointFactor;

// 길드
//-----------------------------------------------------------------------------

	// for shanda & buddybuddy
	//{
		__int64	m_iDID;
		int		m_iRealGender;				// 0(Male),1(Female)
		TCHAR	m_szSSN[12];
		TCHAR	m_szRealName[MAX_LEN_NAME];

		bool	m_bEnableCashshopFlag;
	//}

// about Chatting 
//-----------------------------------------------------------------------------
	UINT		m_tLastChattingTime; // 1m sec

// about Combo 
//-----------------------------------------------------------------------------

	COMBO_INFO	m_ComboInfo;

// about Item Mix 
//-----------------------------------------------------------------------------
	ITEMMIX_INFO	m_stItemMix;

// about PVP
//-----------------------------------------------------------------------------
	PVP_STATUS		m_stPVP;

//-----------------------------------------------------------------------------
// about EventMission 2007.10. rowid 

	CBitArray		m_objMissionFlag;

	// 2007.12.14 dhpark Account 채널링을 위한 ProviderNo
	INT32			m_iProviderNo;

	///add by chenhao 07.8.28
	USER_EXTEND_DATA m_tExtendData;

// about cash 20080306 mijin
	CHARACTER_CASH_INFO		m_stCASH;

#ifdef __ADD_CHATROOM
	//-----------------------------------------------------------------------------
	// 2008.03.17 hoony0109 (대화방 - DB 저장된 나의 이상형 정보)
	PCSTATUS_STYLE	m_stMyStyle;
	//-----------------------------------------------------------------------------
#endif

//-----------------------------------------------------------------------------
// 2008.05.22 dhpark 보안툴 검증

	CSecurityChecker	m_objSecurityChecker;
	bool				m_bWillBeDisconnect;
//-----------------------------------------------------------------------------
//	벴벌Wedding
	CWedding			m_objWedding;

// 보안툴 검증
//-----------------------------------------------------------------------------

public:

	PVP_STATUS&		GetPVPStat(){ return m_stPVP;}
	bool AddPVPGlory(__int64 iAddGlory);
	bool AddPVPPoint(int iPoint) ;// -값이 올수있음
	int	GetPVPPoint() {return GetPVPStat().iPoint;} // 20071127 mijin pvp 추가
	inline void SetPVPPoint(int iPoint) { m_stPVP.iPoint = iPoint; }

	ITEMMIX_INFO*	GetItemMixInfo() { return &m_stItemMix;}
	bool AddItemMixExp(int iAddMixExp);
	bool IsComboChecking(UINT64 uiCommandBuf);
	void SetCombo(COMBO_INFO* pComboInfo) {	m_ComboInfo = *pComboInfo;}

	COMBO_INFO* GetNextComboInfo(){	return &m_ComboInfo;}

	// for shanda & buddybuddy
	//{
		__int64 GetDID(){return m_iDID;}
		int		GetRealGender(){return m_iRealGender;}
		TCHAR*	GetSSN(){return m_szSSN;}
		TCHAR*	GetRealName(){return m_szRealName;}
		bool	GetEnableCashshopFlag(){return m_bEnableCashshopFlag;}

		void	SetDID(__int64 iDID) {m_iDID = iDID;}
		void	SetRealGender(int iGender) {m_iRealGender = iGender;}
		void	SetSSN(TCHAR* pszSSN){_tcsncpy(m_szSSN,pszSSN,11);}
		void	SetRealName(TCHAR* pszRealName){_tcsncpy(m_szRealName,pszRealName,MAX_LEN_NAME-1);}
		void	SetEnableCashshopFlag(int iValue){ m_bEnableCashshopFlag = (iValue == TRUE)?true:false;}
	//}

	// 2007.12.14 dhpark Account 채널링을 위한 ProviderNo
	INT32 GetProviderNo() { return m_iProviderNo; }
	void SetProviderNo(INT32 iProviderNo) { m_iProviderNo = iProviderNo; }
	
	// About 
	void	SetChattingTime(UINT tLastChattingTime)	{ m_tLastChattingTime = tLastChattingTime;}
	bool 	AvailableChat()	;

	CFriendList& GetFriendList()	{	return m_FriendList;}
	CBlockList& GetBlockList()		{	return m_BlockList;}
	CQuickSlot& GetQuickSlotInfo()	{	return m_QuickSlot;}
	CFestivalHandler& GetFestivalHandler() { return m_FestivalHandler; }

	// Game Option & Action Restriction
	//{
		int		GetGameOptions()				{return m_GameOptions.Get();}
		void	SetGameOptions(int iOptions)	{m_GameOptions.Set(iOptions);}
		bool	ActionRestrict_IsAllowed(int eGameOption);
	//}

	// PC Permission
	//{
		int		GetPermission() {return m_PermissionInfo.Get();}
		void	SetPermission(int uiPermission) {m_PermissionInfo.Set(uiPermission);}
		bool	CheckPermission(UINT uiAction){return m_PermissionInfo.Check(uiAction);}
	//}


	//////////////////////////////////////////////////////////////////////////
	//
	//		Item Container Section
	//
	//


	bool		ChangeItemPosition	( const CONTAINER_TYPE SrcContainerType, const UINT8 iSrcSlot, CItem *pSrcItem,									   CONTAINER_TYPE DestContainerType, const UINT8 iDestSlot,  CItem *pDestItem);
	int			AddContainerSlotCount(CONTAINER_TYPE tType, UINT8 iSlot, int iCount);
	bool		CreateContainers	( );	
	bool		InitReservedCount	( CONTAINER_TYPE ContainerType);
	int			TrashItem			( CONTAINER_TYPE , UINT8 , UINT8 iCount);
	int			SetItem				( CONTAINER_TYPE , UINT8 , CItem* pItem);
	void		OnItemEquipStatus	( CONTAINER_TYPE , UINT8 , CItem* pItem);
	void		OffItemEquipStatus	( CONTAINER_TYPE , UINT8 );

	UINT8		GetMaxSlot			( CONTAINER_TYPE ) ;
	CItem*		GetItem				( CONTAINER_TYPE , UINT8 iSlot);
	CContainer* GetContainer		( CONTAINER_TYPE );

	// validation interface
	bool		AvailableItemChange	( CONTAINER_TYPE );
	bool		IsValidContainerType( CONTAINER_TYPE );
	bool		IsValidContainerSlot( CONTAINER_TYPE, UINT8 iSlot );

	// for Parameter data 
	bool		MakeItem			( CONTAINER_TYPE ContainerType,UINT8 iSlot,ITEM &RItem); // for client packet
	bool		MakeContainerItem	( CONTAINER_TYPE ContainerType,UINT8 iSlot,CONTAINER_ITEM *tContainerItem); // for client packet
	bool		MakeContainerDBItem	( CONTAINER_TYPE ContainerType,UINT8 iSlot, DBPCItem *pDBItem); // for 

	int			MakeContainerDBItem2( const CONTAINER_TYPE ContainerType,
									  const UINT8 iSlot, 
									  const ITEM &ItemData, 
									  DBPCItem *pDBItem); // for DB 갱신용

	UINT8		ReserveContainerSlot ( CONTAINER_TYPE tType, ITEMID iItemID, int iCount); // 아이템을 예약 한다
	int			ReserveContainerSlotItem ( int iNumOfSrc, ITEM tSrcItemPack[], DBPCItem tDestContainerItem[], bool bClear=true);
	int			ReserveCashInventoryItem ( int iNumOfSrc, CASHITEM tCashItem[]);
	int			MakeCashPresentItem ( int iNumOfSrc, PRESENT_CASHITEM tCashItem[]);

	int			MakeContainerSlotItemForTrash (int iNumOfSrc, TRASH_ITEM tTrashItem[], 
		DBPCItem tDestContainerItem[]);

	int			ReserveItemToDest (ITEM &tSrcItemPack, DBPCItem &tDestContainerItem,	CONTAINER_TYPE iDestType,	UINT8 iDestSlot	);

	// clear 
	void		ResetContainer(); 

	// test & debugging
	void		DebugContainer();
	void		SetTestContainer();

	bool		CheckItem(UINT8 iContainerType, UINT8 iContainerSlot, ITEMNO iItemNo);
	bool		CheckContainrItem(CONTAINER_ITEM *pContainerItem);
	bool		CheckCloneContainerItem(DBPCItem *pDBPCItem);
	bool		CheckEquipItem		(ITEM_KIND iItemKind, UINT8 iSlot = EQUIP_SLOT_WEAPON1) ; // 기본 무기 슬롯
	bool		CheckItemKind		(ITEM_KIND iTargetItemKind, UINT8 iSlot); // 아이템 종류 체크시이용. 
	bool		CheckEmptySlotInInventory(const UINT8 iReqCount);
	bool		CheckEmptySlot(CONTAINER_TYPE tContainerType, const UINT8 iReqCount);	// add by zjp 2008-10-06


	// 2005.09.30 dhpark
	bool		CheckHaveItem		(UINT8 uiContainerType, ITEMID ItemID, UINT8 uiStackCount, UINT8 uiMaxDivideItem = 0); // 해당 컨테이너에 아이템이 수량만큼 존재하는지 검사
	// 2005.10.05 dhpark
	bool		MakeHaveItem2TrashItem(UINT8 uiContainerType, ITEMID ItemID, UINT8 uiStackCount, int* pItemCnt, TRASH_ITEM* pTrashItem, UINT8 uiMaxDivideItem);

	// 20080422 mijin 필드구매시 아이템 인벤으로 들어가겐 한다
	int			ReserveCashContainerSlotItem (int iNumOfSrc, CASHITEM tCashItem[]);

	//mijin
	bool		CheckHaveWeddingItem(UINT8 uiContainerType, ITEMID ItemID);
	void		OffWeddingItemStatus(UINT8 uiContainerType);

	//
	//
	//	Item Container Section End
	//
	//////////////////////////////////////////////////////////////////////////

	// 2006.03.08 dhpark 유저정보
	void SetUser(ONLINE_USER_INFO stUser) { m_stUser = stUser; }
	ONLINE_USER_INFO* GetUser() { return &m_stUser; }
	void UpdateUserInfo();													// m_stUser 구조체에 현재 정보를 갱신

	
	int	 GetAttackMotionTypeID () ;
	GOB_SEQ_INDEX GetCurSeqIndex()	{ return m_eCurSeqIndex; }
	virtual int OnAttacked(int iValue);			// 피격시
	virtual int OnKnockBack(int iValue, UINT64 uiAction, KNOCKBACK_INFO& Info);			// 피격시
	
	virtual bool SetAction(UINT64 uiAction, bool bSendPacket = true);
	bool SetAction1(UINT64 uiAction, bool bSendPacket );
	void SetState(GOB_STATE_TYPE state);
	bool SendActionPacket(UINT64 uiAction);
	bool IsSkipSendAction(UINT64 uiAction);
	void SetRevAttackIndex(unsigned int uiIndex)	{ m_eRevAttackSeqIndex = (GOB_SEQ_INDEX)uiIndex; }
	
	void SendSkillPacket(unsigned int uiSkillID);
	bool SetSkill(unsigned int uiSkillID);

	unsigned int GetAnimationIndex(unsigned int uiKeyIndex, bool bSkill);

	bool AddExp(EXP iExp);
	bool AddMoney(__int64 iMoney);
	bool AddStorageMoney(__int64 iMoney);

	//bool AddCash(int iCash, int iMile);

	void SetUpdateDBTime(unsigned int iTime)		{ m_dwUpdateDBTime = iTime;		}
	void SetRevivalMap(int iRevivalMap)				{ m_iRevivalMap = iRevivalMap;	}
	DWORD GetRevivalTime()							{ return m_dwRevivalTime;	}
	void SetRevivalTime(unsigned int iTime)			{ m_dwRevivalTime = iTime;		}
	void SetGiftReqDBTime(unsigned int iTime)		{ m_dwGiftReqDBTime = iTime;}
	void SetGiftReqCount(UINT8 iCount)				{ m_iGiftReqCount = iCount;		}
	void SetTownMap(int iTownMap)					{ m_iTownMap = iTownMap;		}
	int GetRevivalMap()								{ return m_iRevivalMap;			}
	int GetTownMap()								{ return m_iTownMap;			}
	DWORD GetGiftReqDBTime()						{ return m_dwGiftReqDBTime;		}
	UINT8 GetGiftReqCount()							{ return m_iGiftReqCount;	}


	void CheckAndRevival();
	void CheckAndUpdateDB();
	bool CheckCoolTime(int iCoolTimeID);

	bool GetCharStatInfo(STATUS_INFO* pStatusInfo);

	virtual void MakeStatusPackData(CPacketComposer&);

	// 2007.11.29 dhpark PVP
	bool AddPVPPointWithFactor(INT32 iPVPPoint);
	bool AddPVPGloryWithFactor(INT64 iPVPGlory);

#ifdef __ADD_CHATROOM	// 2008.03.24 hoony0109 
	void SetStyle(PCSTATUS_STYLE *pStyle)			{ memcpy(&m_stMyStyle, pStyle, sizeof(PCSTATUS_STYLE)); };
	PCSTATUS_STYLE* GetStyle()						{ return &m_stMyStyle; };
#endif

	/////////////////////////////////////////////////////////////////////
	// 벴벌Wedding
	CWedding* GetWedding()		{ return &m_objWedding; }
	bool				AddLovePoint(int iLP);
	bool				AddLovePointMax(int iLP);

	void				SendWeddingSkillPacket(unsigned int uiSkillID);
	bool				LoveLevelUp();
	void				OnWeddingEffect();
	void				OffWeddingEffect();
	/////////////////////////////////////////////////////////////////////

	///add by chenhao 08.7.28
	USER_EXTEND_DATA * GetExtendData()									{ return &m_tExtendData;}

	void SetExtendData(USER_EXTEND_DATA * pData)	
	{
		memcpy(&m_tExtendData, (void *)pData, sizeof(USER_EXTEND_DATA));
		if (0 == m_tExtendData.nFetchLevel)
		{
			m_tExtendData.nFetchLevel = 1;
		}
	}

	void SetTryRecords(int nCount, ITEMID * ItemID)
	{
		m_tExtendData.nTryItemCount = nCount;
		memset(&m_tExtendData.tTryItem, 0, sizeof(ITEMID)*40);
		memcpy(&m_tExtendData.tTryItem, (void *)ItemID, sizeof(ITEMID)*nCount);
	}

	int GetFetchLevel()		{ return m_tExtendData.nFetchLevel;}
	void SetFetchLevel(int nFetchLvl)	{ m_tExtendData.nFetchLevel = nFetchLvl; }

	int SetNewWhereItem(char * pszTargetName, int iTimes, CONTAINER_SLOT &ContainerSlot);
	bool CheckWhereItem(int iID, char * pszTargetName);
	bool CheckDestoryWhereItem(int iID);
	bool CleanWhereItemInfo(int iID, bool bCheck=false);

////////////////////////////////////////////////////////////////////////////////////////////////////
//{
	virtual void Exit();
	virtual bool Init(void);
	virtual void Process(const float& fElapsedTime);		// unit = second

	void SendSynchPacket(CSessionContext* pSessionContext,const PACKETID& packetID);

//}

	//	겟괜芎溝固 2008-9-16 侊價츰
private:
	CGamblePersonalInfo m_GambleInfo;
public:
	CGamblePersonalInfo& GetGambleInfo();
private:
	//	2008-11-4 侊價츰 警속鯤소녘膠밗잿
	CPetManager m_PetManager;
public:
	CPetManager& GetPetManager();

#ifdef __ADD_WEDDING 
private:
	CMarriageInfo m_MarriageInfo;
public:
	CMarriageInfo& GetMarriageInfo();
#endif
};
