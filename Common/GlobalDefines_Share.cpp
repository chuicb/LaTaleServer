#ifdef _LATALE_SERVER
	#include "stdafx.h"
#else
	#ifdef _LATALE_CLIENT
		#include "SPCommon.h"
	#else
		#include "stdafx.h"
		#include <assert.h>
	#endif
#endif

#include "GlobalDefines_Share.h"
#include "packetID.h"

//// ID/PW Length definition
////{
//	int g_LEN_ID = 12;//LEN_ID;
//	int g_LEN_PW = 12;//LEN_PW;
//	int g_MIN_LEN_ID = 2;/* = MIN_LEN_ID*/;
//	int g_MIN_LEN_PW = 6;/* = MIN_LEN_PW*/;
////}

/*
 *	
				g_LEN_	MIN_LEN_	MAX_LEN_

	Actoz :	SITE_ACTOZ								대소문자 구별(X)		
		ID		12		2			24
		PW		12		6			24

	GamePot: SITE_GAMEPOT							대소문자 구별(X)							
		ID		16		4			24
		PW		16		8			24

	Sanda: SITE_SANDA								대소문자 구별(X)
		ID		16		4			24
		PW		12		4			24

	BuddyBuddy: SITE_BUDDYBUDDY						대소문자 구별(X), 전각문자(O)
		ID		19		1			24
		PW		12		1			24
*/

//
//// 해당 Locale에 합당한 ID 길이를 설정
//bool SetLength_ID(int iIDLen)
//{
//	if(iIDLen < 0 || iIDLen >= MAX_LEN_ID)
//	{
//		assert(false && "iIDLen < 0 || iIDLen >= MAX_LEN_ID");
//		return false;
//	}
//	g_LEN_ID = iIDLen;
//	return true;
//}
//
//// 해당 Locale에 합당한 PW 길이를 설정
//bool SetLength_PW(int iPWLen)
//{
//	if(iPWLen < 0 || iPWLen >= MAX_LEN_PW)
//	{
//		assert(false && "iPWLen < 0 || iPWLen >= MAX_LEN_PW");
//		return false;
//	}
//	g_LEN_PW = iPWLen;
//	return true;
//}
//
//// 해당 Locale에 합당한 MinID 길이를 설정
//bool SetLength_MinID(int iMinIDLen)
//{
//	if(iMinIDLen < 0 || iMinIDLen >= MAX_LEN_ID)
//	{
//		assert(false && "iMinIDLen < 0 || iMinIDLen >= MAX_LEN_ID");
//		return false;
//	}
//	g_MIN_LEN_ID = iMinIDLen;
//	return true;
//}
//
//// 해당 Locale에 합당한 MinPW 길이를 설정
//bool SetLength_MinPW(int iMinPWLen)
//{
//	if(iMinPWLen < 0 || iMinPWLen >= MAX_LEN_PW)
//	{
//		assert(false && "iMinPWLen < 0 || iMinPWLen >= MAX_LEN_PW");
//		return false;
//	}
//	g_MIN_LEN_PW = iMinPWLen;
//	return true;
//}
//
//// 설정된 ID/PW 검증
//bool CheckLength_IDPW()
//{
//	if(g_LEN_ID < 0 || g_LEN_PW < 0 || g_MIN_LEN_ID < 0 || g_MIN_LEN_PW < 0)
//	{
//		return false;
//	}
//	if(g_LEN_ID >= MAX_LEN_ID || g_LEN_PW >= MAX_LEN_PW || g_MIN_LEN_ID >= MAX_LEN_ID || g_MIN_LEN_PW >= MAX_LEN_PW)
//	{
//		return false;
//	}
//	if(g_LEN_ID < g_MIN_LEN_ID || g_LEN_PW < g_MIN_LEN_PW)
//	{
//		return false;
//	}
//	return true;
//}
//
//bool SetLength_Init(TCHAR* pszIniFile)
//{
//	DECLARE_VAR(TCHAR,szIniFile,MAX_PATH);
//
//	TCHAR* pszSecion	= "Global";
//	TCHAR* pszLenID		= "LEN_ID";
//	TCHAR* pszMinLenID	= "MIN_LEN_ID";
//	TCHAR* pszLenPW		= "LEN_PW";
//	TCHAR* pszMinLenPW	= "MIN_LEN_PW";
//
//	g_LEN_ID = GetPrivateProfileInt(pszSecion,pszLenID,g_LEN_ID,pszIniFile);
//	g_LEN_PW = GetPrivateProfileInt(pszSecion,pszLenPW,g_LEN_PW,pszIniFile);
//	g_MIN_LEN_ID = GetPrivateProfileInt(pszSecion,pszMinLenID,g_MIN_LEN_ID,pszIniFile);
//	g_MIN_LEN_PW = GetPrivateProfileInt(pszSecion,pszMinLenPW,g_MIN_LEN_PW,pszIniFile);
//
//	return CheckLength_IDPW();
//}