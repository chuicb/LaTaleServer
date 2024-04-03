// OSPAPI.h

#pragma once

// Actoz String 

#define ACTOZCHAR_1	'\n'
#define ACTOZCHAR_2	'\r'
#define ACTOZCHAR_3	' '
#define ACTOZCHAR_4	'\"'
#define ACTOZCHAR_5	'\''
#define ACTOZCHAR_6	'`'
#define ACTOZCHAR_7	':'
#define ACTOZCHAR_8	';'

#define IS_CONVERTABLE(X)	((X == ACTOZCHAR_1)||(X == ACTOZCHAR_2)||(X == ACTOZCHAR_3)||(X == ACTOZCHAR_4)||(X == ACTOZCHAR_5)||(X == ACTOZCHAR_6)||(X == ACTOZCHAR_7)||(X == ACTOZCHAR_8))



// Protocol General Rule
/*

	String Packet
	
	Packet 구조

		<Packet Format>::=<PacketHeader><body><PacketTerminator>
		<PacketHeader>::= <'*'><Separator><ParameterCount>
		<PacketTerminator>::=<Separator><\n>
		<ParameterCount>::=COUNT(<PacketBody>) + 1( for <ParameterCount>)
		<Separator>::=<' '>
		<PacketBody>::=<COMMAND><Separator><SequenceNumber><Separator><INFORMATION>
		<COMMAND>::=<Digit String>
		
			Ex)   "* 4 101 123 ipaddress userID password \n"

				<Header> <count> <command> {<param1>[,<param2>]} <terminator>

		Length

			<PacketHeader>		: char(1)
			<PacketTerminater>	: char(1)
			<Separator>			: char(1)
			<ParameterCount>	: char(1)
			<COMMAND>			: char(3)

	Actoz String

		Actoz String	:	Char
		\_0					\_ 
		\_1					\n	(0x0D)
		\_2					\r	(0x0A)
		\_3					' '	(0x20)
		\_4					"	(0x34)		큰 따음표
		\_5					'	(0x39)		작은 따음표
		\_6					`	(0x96)
		\_7					:	(0x58)
		\_8					;	(0x59)


	PayMode

		'001'	: new User(10 days free)
		'098'	: IP:free(actoz,monitor pcroom)
		'099'	: IP:free(actoz members,vivabox events)
		'100'	: ID:fixed amount(like monthy card)
		'200'	: IP:fixed amount
		'300'	: IP:fixed quantity
		'400'	: ID:fixed quantity(like point card)
		'500'	: Open Beta
		'000'	: Deny Connect to game
		'091'	: certify error in process of belling(1 day free)
		'092'	: certify error in process of billing(1 day free)
		other	: reserved

*/

#define OSP_GAMESERCIVEID_LATALE		"001"

//#define OSP_PROTOCOL_VERSION			"PV2.0"			// for Actoz Only
#define OSP_PROTOCOL_VERSION			"PV2.1"			// 2007.1.9 : GamePot,BuddyBuddy,Sanda


#define MAX_COMMAND_PARAM	20


enum OSPCommandID4Log
{
	LOG_NONE = 0,
	LOG_CONNECT,				
	LOG_ITEM,						// 일반 NPC에서 구매된 아이템 및 루팅된 아이템 로그
	LOG_SAY,
	LOG_CURRRENT_USERS,
	LOG_CHEATKEY,
	LOG_CHAR_ETC,
	//LOG_GARAGE,
	//LOG_ADDITIONAL_CHAR_INFO,
	LOG_ITEM_CASHSHOP,				// CashShop에서 구매된 아이템에 대한 모든 로그
	MAX_LOG_COMMANDID
};


enum OSPCommandID_V21
{
	INVALID_COMMAND_ID = 0,

	G20_AUTHENTICATION,						// "* 4 100 001 PV2.0 \n"
	// Game Service ID		char(3)		// 각 게임 서비스 ID		라테일("001")
	// Protocol Version		char(5)		// 프로토콜 버전

	O2G_AUTNENTICATION,						// "* 3 200 O \n"
	// returnValue			char(1)		// 인증 성공('O'), 인증 실패('X')


	G2O_GAME_LOGIN,						// "* 6 101 123 ipaddress userid pw \n"
	// Sequence Number		~			// 각 메세지별 ID
	// Player IP			~
	// Player ID			~
	// Player PW			~

	O2G_GAME_LOGIN,							// "* 7 201 123 userID 0 options O \n"
	// Sequence Number		~
	// Player ID			~
	// PC-Room ID			~			// 개인의 경우("0")
	// Reserved Fields		~			// 기타 account 관련 정보(없으면, "-")
	// ReturnCode			char(1)		// O(success),P(missmatchPW),X(accessDeny),I(invalidID),B(blockedID),A,G,C,D


	G2O_GAME_LOGOUT,						// "* 9 102 124 userID ipaddress 000 102034 20050512010100" 20050512020000 \n"
	// Sequence Number		~			// 각 메세지별 ID
	// Player ID			~
	// PC-Room ID			char(3)		// 개인("0")
	// Reserved Fields		~			// 기타 account 관련 정보(없으면, "-")

	O2G_ERROR,
	// Sequence Number		~
	// ErrorCode			~			// 001(DB 연결 오류), 002(메세지 포맷 오류), 003 (미인증 서버), 004(알수 없는 오류)


	G2O_GET_MONEY,						// "* 4 110 123 userID \n"
	// Sequence Number		~
	// Player ID			~

	O2G_GET_MONEY,		
	// Sequence Number		~
	// Player ID			~
	// Remained Cash		~			// 충전된 금액 (환불 가능)
	// Service Mile			~			// 게임에 종속적인 마일리지
	// Reserved Fields		~


	G2O_USE_MONEY,						
	// Sequence Number		~
	// Player ID			~
	// Used Cash			~			// 충전된 금액 (환불 가능)
	// Used Service Mile	~			// 게임에 종속적인 마일리지
	// Get Service Mile		~			// 유료서비스를 이용해서 얻어지는 마일리지
	// Reserved Fields		~			// <ServerId>:<CharName>:<ItemName>:<ItemCnt>:<UserDesc>

	O2G_USE_MONEY,					
	// Sequence Number		~
	// Player ID			~
	// Remain Cash			~			// 남은 금액 (환불 가능)
	// Remain Service Mile	~			// 남은 마일리지
	// Result				1
	// Reserved Fields		~			// ResultDesc


	G2O_USE_COUPON,					
	// Sequence Number		~
	// Player ID			~
	// CouponCode 			~
	// Reserved Fields		~			// <ServerID> : <CharName>

	O2G_USE_COUPON,						
	// Sequence Number		~
	// Player ID			~
	// Character			~
	// ItemType				1			// 획득 아이템 종류 ( 'I' or 'M')
	// Item Desc			~			// <아이템명> : <수량>
	// Result				1			// 결과
	// Reserved Fields		~			// resultDesc


	G2O_SET_MILE,					
	// Sequence Number		~
	// Player ID			~
	// Set Type 			~			// 마일리지 적립 타입
	// Get Service Mile		~			// 적립될 추가 마일리지
	// Reserved Fields		~			// <ServerID> : <CharName>

	O2G_SET_MILE,						
	// Sequence Number		~
	// Player ID			~
	// remain Mile			~			// 남은 마일리지
	// Result				1			// 결과
	// Reserved Fields		~			// resultDesc


	G2O_GET_BILLING,					
	// Sequence Number		~
	// Player ID			~
	// PC-Room ID			~			// 개인('0')

	O2G_GET_BILLING,						
	// Sequence Number		~
	// Player ID			~
	// PayMode				3			// 과금 유형
	// PC-Room ID			~			// 개인('0')
	// End Date				14			// 종료시간 ('yyyymmddhhnnss'
	// Remain Time			~			// 남은 시간 (분 단위)

	G2O_GAME_KEYLOGIN,
	// Sequence Number		~			// 각 메세지별 ID
	// Player IP			~
	// Player KEY ID		~			// 인코딩 된 KEY
	// Web Login Time		~			// 웹상에서 게임 start 를 누른 시각

	G2O_SNDA_EKEYLOGIN,
	// Sequence Number		~			// 각 메세지별 ID
	// Player IP			~
	// Player EKEY			~			// EKEY
	// TransctionID			~			// G2O_GAME_LOGIN에서 수신된 값

	G2O_SNDA_SNLOGIN,
	// Sequence Number		~			// 각 메세지별 ID
	// Player IP			~
	// EKEY SN				~			// EKEY machine's SN (끝에서 6자리)
	// TransctionID			~			// G2O_GAME_LOGIN에서 수신된 값


	//20080317 mijin 
	G2O_USE_TRADE,						
	// Sequence Number		~
	// Billing Type			~			// 1.직거래, 2:경매등록, 3:캐쉬(마일리지)로 즉시구매, 4:아이템(ely)으로 즉시구매, 5:경매입찰, 6;경매낙찰, 9:경매취소
	// Player ID			~			// 캐쉬거래 아이디
	// Used Cash			~			// 사용할 오즈 캐쉬
	// Used Service Mile	~			// 사용할 마일리지
	// Fee					~			// 수수료
	// Period				~			// 제한시간 : 초 (-1 : unlimited)
	// Reserved Fields		~			// <WorldID>:<ServerID>:<BillingKey>:<RecvID>:<RecvFee>:<UIP>:<Desc>:<ICNT>:<IList>:<RecvICNT>:<RecvIList>

	//20080317 mijin 
	O2G_USE_TRADE,						
	// Sequence Number			~
	// Billing Type				~			// 1.직거래, 2:경매등록, 3:캐쉬(마일리지)로 즉시구매, 4:아이템(ely)으로 즉시구매, 5:경매입찰, 6;경매낙찰, 9:경매취소
	// Billing Key				~
	// Player ID				~			// 캐쉬거래 아이디
	// Used Cash				~			// 사용할 오즈 캐쉬
	// Used Service Mile		~			// 사용할 마일리지
	// Recv_Player ID			~			// 캐쉬거래 아이디
	// Recv_Used Cash			~			// 사용할 오즈 캐쉬
	// Recv_Used Service Mile	~			// 사용할 마일리지
	// Result					~			// 결제 결과
	// Reserved Fields		~				// 


	MAX_COMMAND_ID,
};


enum 
{
	OSP_G20_AUTHENTICATION = 100,						// "* 4 100 001 PV2.0 \n"
	// Game Service ID		char(3)		// 각 게임 서비스 ID		라테일("001")
	// Protocol Version		char(5)		// 프로토콜 버전
	OSP_O2G_AUTNENTICATION = 200,						// "* 3 200 O \n"
	// returnValue			char(1)		// 인증 성공('O'), 인증 실패('X')

	OSP_G2O_GAME_LOGIN = 101,						// "* 6 101 123 ipaddress userid pw \n"
	// Sequence Number		~			// 각 메세지별 ID
	// Player IP			~
	// Player ID			~
	// Player PW			~
	OSP_O2G_GAME_LOGIN = 201,							// "* 7 201 123 userID 0 options O \n"
	// Sequence Number		~
	// Player ID			~
	// PC-Room ID			~			// 개인의 경우("0")
	// Reserved Fields		~			// 기타 account 관련 정보(없으면, "-")
	// ReturnCode			char(1)		// O(success),P(missmatchPW),X(accessDeny),I(invalidID),B(blockedID),A,G,C,D

	OSP_G2O_GAME_LOGOUT = 102,						// "* 9 102 124 userID ipaddress 000 102034 20050512010100" 20050512020000 \n"
	// Sequence Number		~			// 각 메세지별 ID
	// Player ID			~
	// PC-Room ID			char(3)		// 개인("0")
	// Reserved Fields		~			// 기타 account 관련 정보(없으면, "-")
	OSP_O2G_ERROR = 203,
	// Sequence Number		~
	// ErrorCode			~			// 001(DB 연결 오류), 002(메세지 포맷 오류), 003 (미인증 서버), 004(알수 없는 오류)

	OSP_G2O_GET_MONEY = 110,						// "* 4 110 123 userID \n"
	// Sequence Number		~
	// Player ID			~
	OSP_O2G_GET_MONEY = 210,		
	// Sequence Number		~
	// Player ID			~
	// Paid Cash			~			// 충전된 금액 (환불 가능)
	// Service Mile			~			// 게임에 종속적인 마일리지
	// Reserved Fields		~

	OSP_G2O_USE_MONEY = 111,						
	// Sequence Number		~
	// Player ID			~
	// Used Cash			~			// 충전된 금액 (환불 가능)
	// Used Service Mile	~			// 게임에 종속적인 마일리지
	// Get Service Mile		~			// 유료서비스를 이용해서 얻어지는 마일리지
	// Reserved Fields		~			// <ServerId>:<CharName>:<ItemName>:<ItemCnt>:<UserDesc>
	OSP_O2G_USE_MONEY = 211,					
	// Sequence Number		~
	// Player ID			~
	// Remain Cash			~			// 남은 금액 (환불 가능)
	// Remain Service Mile	~			// 남은 마일리지
	// Reserved Fields		~			// ResultDesc

	OSP_G2O_USE_COUPON = 112,					
	// Sequence Number		~
	// Player ID			~
	// CouponCode 			~
	// Reserved Fields		~			// <ServerID> : <CharName>
	OSP_O2G_USE_COUPON = 212,						
	// Sequence Number		~
	// Player ID			~
	// Character			~
	// ItemType				1			// 획득 아이템 종류 ( 'I' or 'M')
	// Item Desc			~			// <아이템명> : <수량>
	// Result				1			// 결과
	// Reserved Fields		~			// resultDesc

	OSP_G2O_SET_MILE = 113,					
	// Sequence Number		~
	// Player ID			~
	// Set Type 			~			// 마일리지 적립 타입
	// Get Service Mile		~			// 적립될 추가 마일리지
	// Reserved Fields		~			// <ServerID> : <CharName>
	OSP_O2G_SET_MILE = 213,						
	// Sequence Number		~
	// Player ID			~
	// remain Mile			~			// 남은 마일리지
	// Result				1			// 결과
	// Reserved Fields		~			// resultDesc

	OSP_G2O_GET_BILLING = 121,					
	// Sequence Number		~
	// Player ID			~
	// PC-Room ID			~			// 개인('0')
	OSP_O2G_GET_BILLING = 221,						
	// Sequence Number		~
	// Player ID			~
	// PayMode				3			// 과금 유형
	// PC-Room ID			~			// 개인('0')
	// End Date				14			// 종료시간 ('yyyymmddhhnnss'
	// Remain Time			~			// 남은 시간 (분 단위)

	OSP_G2O_GAME_KEYLOGIN = 103,
	// Sequence Number		~			// 각 메세지별 ID
	// Player IP			~
	// Player KEY ID		~			// 인코딩 된 KEY
	// Web Login Time		~			// 웹상에서 게임 start 를 누른 시각

	OSP_G2O_SNDA_EKEYLOGIN = 104,
	// Sequence Number		~			// 각 메세지별 ID
	// Player IP			~
	// Player EKEY			~			// EKEY
	// TransctionID			~			// G2O_GAME_LOGIN에서 수신된 값

	OSP_G2O_SNDA_SNLOGIN = 105,
	// Sequence Number		~			// 각 메세지별 ID
	// Player IP			~
	// EKEY SN				~			// EKEY machine's SN (끝에서 6자리)
	// TransctionID			~			// G2O_GAME_LOGIN에서 수신된 값

	//20080317 mijin 
	OSP_G2O_USE_TRADE = 115,						
	// Sequence Number		~
	// Billing Type			~			// 1.직거래, 2:경매등록, 3:캐쉬(마일리지)로 즉시구매, 4:아이템(ely)으로 즉시구매, 5:경매입찰, 6;경매낙찰, 9:경매취소
	// Player ID			~			// 캐쉬거래 아이디
	// Used Cash			~			// 사용할 오즈 캐쉬
	// Used Service Mile	~			// 사용할 마일리지
	// Fee					~			// 수수료
	// Period				~			// 제한시간 : 초 (-1 : unlimited)
	// Reserved Fields		~			// <WorldID>:<ServerID>:<BillingKey>:<RecvID>:<RecvFee>:<UIP>:<Desc>:<ICNT>:<IList>:<RecvICNT>:<RecvIList>

	//20080317 mijin 
	OSP_O2G_USE_TRADE = 215,						
	// Sequence Number			~
	// Billing Type				~			// 1.직거래, 2:경매등록, 3:캐쉬(마일리지)로 즉시구매, 4:아이템(ely)으로 즉시구매, 5:경매입찰, 6;경매낙찰, 9:경매취소
	// Billing Key				~
	// Player ID				~			// 캐쉬거래 아이디
	// Used Cash				~			// 사용할 오즈 캐쉬
	// Used Service Mile		~			// 사용할 마일리지
	// Recv_Player ID			~			// 캐쉬거래 아이디
	// Recv_Used Cash			~			// 사용할 오즈 캐쉬
	// Recv_Used Service Mile	~			// 사용할 마일리지
	// Result					~			// 결제 결과
	// Reserved Fields		~				// 


};
