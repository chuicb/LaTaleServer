// CheckValidation.h

#pragma once


// 캐릭터명,ID,PW 길이 타당성 검증 : LataleLobbyServer::ServerMainThread_char.cpp
//{
	// 캐릭터 이름 길이 오류 (CharName:2~16)
	// ID 길이 오류 (ID:2~12)
	// PW 길이 오류 (PW:6~12)

	#define CHECK_LEN_CHARNAME(LEN)			((MIN_LEN_NAME <= LEN && LEN <= MAX_LEN_NAME_DB)?true:false)
	#define CHECK_LEN_ID(LEN)				((LEN <= MAX_LEN_ID_DB)?true:false)
	#define CHECK_LEN_PW(LEN)				((LEN <= MAX_LEN_PW_DB)?true:false)
	
	//#define CHECK_LEN_ID(LEN)				((g_MIN_LEN_ID <= LEN && LEN <= MAX_LEN_ID_DB)?true:false)

//}



