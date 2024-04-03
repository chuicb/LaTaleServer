//OSPPacket4Log.h

#pragma once

#define MAX_OSPPACKET4LOG_LEN	1024
#define LEN_ACTOZ_STRING		3

class COSPPacket4Log
{
public:

	enum LOGTYPE_CONNECT
	{
		LOGOUT				= 100,
		ERR_DUPLICATED		= 101,
		LOGIN				= 109
	};
	enum LOGTYPE_ITEM
	{
		LOOTING_PRIORITY	= 201,		// Drop Item 습득
		PRIORITY_DELETE		= 202,		// Drop Item 이 일정 시간후 사라짐
		GET_BY_QUEST		= 203,		// 퀘스트 보상 아이템
		BUY_FROM_NPC		= 204,		// 구매
		SELL_TO_NPC			= 205,		// 판매
		GIVE_TRADE			= 206,		// 교환을 통해 건네준 아이템
		RECV_TRADE			= 207,		// 교환을 통해 받은 아이템
		ENCHANT_LOG			= 208,		// 
		BUY_MARKET			= 209,		// 개인 상점에서 산 아이템
		SELL_MARKET			= 210,		// 개인 상점에 판 아이템
		GET_STORAGE			= 211,		// 창고에 맡긴 아이템
		PUT_STORAGE			= 212,		// 창고에서 찾은 아이템
		DESTROY_ITEM		= 213,		// 유저의 선택에 의한 파괴
		USE_ITEM			= 214,		// 아이템 사용에 의한 소멸(휘귀성 아이템으로 한정. 물약 종류 배제). 캐쉬 아이템은 별도 로그에서 구현됨
		MAIL_ATTACHMENT		= 215,		// 메일에 첨부된 아이템 
		UPGRADE_ITEM		= 216,		// 아이템 강화
		MIX_ITEM_XXX		= 217,		// 아이템 조합 (사용하지 말것)
		GIFT				= 218,		// dbAccount::Gift 테이블에 의해 생성되는 아이템 로그(Coupon,WEB,...등에 의해 발생)
		EXT_LIFETIME		= 219,		// 시간제 아이템의 시간 연장 
		PET_EAT				= 220,		// PET에게 먹여서 아이템 소멸됨		
		LOTTERY_ITEM		= 221,		// 뽑기에 의해 아이템 얻음
		MIX_ITEM_CREATE		= 222,		// 아이템 조합 보상
		MIX_ITEM_MATERIAL	= 223,		// 아이템 조합 재료
		NPC_REWARD_CREATE	= 224,		// NPC 보상 대상
		NPC_REWARD_MATERIAL	= 225,		// NPC 보상 재료
		EVENTMISSION_ITEM = 226,	// 강제이벤트 아이템 
		GAMBLING_ITEM_CREATE	= 227,		// 겜블링 생성
		GAMBLING_ITEM_MATERIAL	= 228,		// 겜블링 재료
		GET_BY_CHANGE_CLASS		= 229,		// 전직에 의한 아이템 생성

		REG_AUCTION			= 232,		// Reg_Auction	아이템 경매 등록	Middle
		CANCEL_AUCTION		= 233,	//Cancel_Auction	경매등록된 아이템 경매등록취소	Middle
		REG_BID				= 234,	//Reg_Bid	아이템(일반아이템, Ely)를 경매에 입찰	Middle
		CANCEL_BID			= 235,	//Cancel_Bid	다른 입찰자에 의한 강제 경매 입찰취소	Middle
		FAIL_AUCTION		= 236,	//	경매에 입찰자가 없어 유찰	Middle
		SUCCESS_AUCTION		= 237,	//Success_Auction	경매 낙찰	Middle
		BUY_DIRECT_AUCTION	= 238,	//Buy_Direct_Auction	경매 즉시구매	Middle
		USE_QUEST			= 239,  // 퀘스트를 위한 아이템사용


		MAX_LOGTYPE_ITEM	
	};
	enum LOGTYPE_SAY
	{
		NORMAL				= 301,	
		WHISPER				= 302
	};
	enum LOGTYPE_CHEAT
	{
		LEVEL				= 501,		// 레벨 변경		
		ELY					= 502,		// 엘리				
		GIVEITEM			= 503,		// 아이템 수여		
		SPEEDUP				= 504,		// 이동 속도 변경	
		EXP					= 505,		// 경험치 추가
		SKILLPOINT			= 506,		// 스킬 포인트 추가
		LEARNSKILL			= 507,		// 스킬 습득
		ADDTITLE			= 508,		// 타이틀 획득
		EXTENDSLOT			= 509		// 슬롯 확장
	};

	// 2006/9/4일자 'Latale 게임 로그 구선.Doc'에 의해 추가 
	enum LOG_CHAR_ETC
	{
		LEVELUP				= 601,		// 레벨업
		DIE					= 602,		// 죽음
		SKILLUP				= 603,		// 스킬 업그레이드
		Q_START				= 604,		// 퀘스트 시작
		Q_GIVEUP			= 605,		// 퀘스트 포기
		Q_SUCCESS			= 606,		// 퀘스트 성공
		GUILD_CREATE		= 607,		// 길드 생성
		GUILD_DELETE		= 608,		// 길드 해체
		EVENT_MISSION		= 609,		// 강제이벤트
		CHANGE_CLASS		= 610,		// 전직
	};

	enum LOGTYPE_CASHITEM
	{
		CASHITEM_LOOTING_PRIORITY	= 901,		// Drop Item 습득
		CASHITEM_GET_BY_QUEST		= 903,		// 퀘스트 보상 아이템
		CASHITEM_BUY			= 904,		// 구매
		CASHITEM_SELL			= 905,		// 판매
		CASHITEM_GIVE_TRADE		= 906,		// 교환을 통해 건네준 캐시샵 아이템
		CASHITEM_ENCHANT_LOG	= 908,		// 
		CASHITEM_BUY_MARKET		= 909,		// 개인 상점에서 산 아이템
		CASHITEM_SELL_MARKET	= 910,		// 개인 상점에 판 아이템
		CASHITEM_GET_STORAGE	= 911,		// 창고에 맡긴 캐시샵 아이템
		CASHITEM_PUT_STORAGE	= 912,		// 창고에서 찾은 캐시샵 아이템
		CASHITEM_DESTROY_ITEM	= 913,		// 유저의 선택에 의한 파괴
		CASHITEM_USE			= 914,		// 캐시샵 아이템 사용에 의한 소멸
		CASHITEM_MAIL_ATTACHMENT= 915,		// 메일에 첨부된 캐시샵 아이템 
		CASHITEM_UPGRADE_ITEM	= 916,		// 아이템 강화
		CASHITEM_MIX_ITEM_XXX	= 917,		// 아이템 조합 (사용하지 말것)
		CASHITEM_GIFT			= 918,		// dbAccount::Gift 테이블에 의해 생성되는 아이템 로그(Coupon,WEB,...등에 의해 발생)
		CASHITEM_EXT_LIFETIME	= 919,		// 시간제 아이템의 시간 연장 
		CASHITEM_PET_EAT		= 920,		// PET에게 먹여서 아이템 소멸됨		
		CASHITEM_LOTTERY_ITEM	= 921,		// 뽑기에 의해 캐시 아이템 얻음

		CASHITEM_MIX_ITEM_CREATE		= 922,		// 아이템 조합 보상
		CASHITEM_MIX_ITEM_MATERIAL		= 923,		// 아이템 조합 재료
		CASHITEM_NPC_REWARD_CREATE		= 924,		// NPC 보상 대상
		CASHITEM_NPC_REWARD_MATERIAL	= 925,		// NPC 보상 재료
		
		CASHITEM_EVENTMISSION_ITEM		= 926,	// 강제이벤트 아이템 
		CASHITEM_GAMBLING_ITEM_CREATE	= 927,		// 겜블링 생성
		CASHITEM_GAMBLING_ITEM_MATERIAL	= 928,		// 겜블링 재료
		CASHITEM_GET_BY_CHANGE_CLASS				= 929,		// 전직(이용되지 않음)
		CASHITEM_GET_CASHINVEN			= 930,		// 캐쉬인벤에 빼기
		CASHITEM_PUT_CASHINVEN			= 931,		// 캐쉬인벤에 넣기

		CASHITEM_REG_AUCTION			= 932,		// Reg_Auction	아이템 경매 등록	Middle
		CASHITEM_CANCEL_AUCTION			= 933,	//Cancel_Auction	경매등록된 아이템 경매등록취소	Middle
		CASHITEM_REG_BID				= 934,	//Reg_Bid	아이템(일반아이템, Ely)를 경매에 입찰	Middle
		CASHITEM_CANCEL_BID				= 935,	//Cancel_Bid	다른 입찰자에 의한 강제 경매 입찰취소	Middle
		CASHITEM_FAIL_AUCTION			= 936,	//	경매에 입찰자가 없어 유찰	Middle
		CASHITEM_SUCCESS_AUCTION		= 937,	//Success_Auction	경매 낙찰	Middle
		CASHITEM_BUY_DIRECT_AUCTION		= 938,	//Buy_Direct_Auction	경매 즉시구매	Middle

		CASHITEM_USE_QUEST				= 939,  //퀘스트를 위한 캐쉬아이템 사용

		MAX_LOGTYPE_CASHITEM	
	};

	COSPPacket4Log(void);
	virtual ~COSPPacket4Log(void);

	int GetLength() {return (int)_tcslen(m_szCommand);}
	TCHAR* GetBuffer() {return m_szCommand;}

	void Reset() {memcpy(m_szCommand,0,sizeof(m_szCommand));}
	void SetCommand(OSPCommandID4Log commandID);

	void PushBack(TCHAR* pszData,int len);

	void PushBack(const TCHAR* pszParam){PushBack((TCHAR*)pszParam);};
	void PushBack(TCHAR* pszParam);
	void PushBack(UINT uiPatam);
	void PushBack(UINT64 uiPatam);
	void PushBack(enum LOGTYPE_CONNECT eLogType);
	void PushBack(enum LOGTYPE_ITEM eLogType);
	void PushBack(enum LOGTYPE_SAY eLogType);
	void Finalize();

	TCHAR* FormatDate(time_t tms);

#ifdef _DEBUG
	void Dump();
#endif

private:

	const TCHAR* GetActozString(TCHAR c);

	TCHAR* EncodeToActozString(TCHAR* pszString);							// ASCII ==> Actoz string

	TCHAR	m_szCommand[MAX_OSPPACKET4LOG_LEN];
	TCHAR	m_szTempBuffer[MAX_OSPPACKET4LOG_LEN];

	TCHAR*	m_pBuffer;
	int		m_nLen;
	int		m_nSeparatorLen;
};

extern TCHAR* g_pszOSPCommandID4Log[MAX_LOG_COMMANDID+1];

extern const TCHAR* DEFAULT_PCROOM_NO;


/*

using:

	COSPPacket4Log packet;
	packet.SetCommand(LOG_CONNECT);
	packet.AddParam(serverindex);
	packet.AddParam(accountID);
	//...
	packet.Finalize();
*/