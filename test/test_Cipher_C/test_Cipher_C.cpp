// test_Cipher_C.cpp : 콘솔 응용 프로그램에 대한 진입점을 정의합니다.
//

#include "stdafx.h"

#include "packetID.h"
#include "packetID4GM.h"

#include "Connector2GS.h"
#include "CPacketComposer.h"

#include "LataleCipherDefines.h"
#include "../LataleCipher/LataleCipher.h"

#include "../../include/nProtect/NPGameLib.h"

#include "../../LataleMapLoader/LataleVersionDef.h"

#pragma comment(lib,"NPGameLib.lib")
#pragma comment(lib,"winmm.lib")

#ifndef LATALE_CIPHER_DLL
	#pragma comment(lib,"LCD_1.lib")
#endif

extern bool g_bUseEncryption;

//////////////////////////////////////////////////////////////////////////
//
//	게임 가드 콜백 함수
//

BOOL CALLBACK NPGameMonCallback( DWORD dwMsg , DWORD dwArg )
{
	TCHAR msg[128];
	LPCTSTR lpszMsg = NULL;
	BOOL bAppExit;

	switch (dwMsg)
	{
		// AJJIYA [1/18/2006 AJJIYA]
		// Auth2 호출의 결과 메세지
#ifdef _USED_GAME_GUARD
		case NPGAMEMON_CHECK_CSAUTH2:
			{
				GG_AUTH_DATA	stAuthData;
				memcpy( &stAuthData , (PVOID)dwArg , sizeof(GG_AUTH_DATA) );

				CPacket packet( PROTOCOL_CS_START_RES );

				UINT8 uiStartDataLen = sizeof( stAuthData );
				packet.AddUINT8( uiStartDataLen );
				packet.AddData( &stAuthData , uiStartDataLen );

				if( g_pNetworkManager != NULL )
					g_pNetworkManager->GetPacketHandler()->PostMsg(&packet);

				return TRUE;
			}
#endif
		case NPGAMEMON_COMM_ERROR:
		case NPGAMEMON_COMM_CLOSE:
			bAppExit = TRUE;
			return false;
		case NPGAMEMON_INIT_ERROR:
			bAppExit = TRUE;
			wsprintf(msg, "게임가드 초기화 에러 : %lu", dwArg);
			lpszMsg = msg;
			break;
		case NPGAMEMON_SPEEDHACK:
			bAppExit = TRUE;
			lpszMsg = "스피드핵이 감지되었습니다.";
			break;
		case NPGAMEMON_GAMEHACK_KILLED:
			bAppExit = TRUE;
			lpszMsg = "게임핵이 발견되었습니다.";
			break;
		case NPGAMEMON_GAMEHACK_DETECT:
			bAppExit = TRUE;
			lpszMsg = "게임핵이 발견되었습니다.";
			break;
		case NPGAMEMON_GAMEHACK_DOUBT:
			bAppExit = TRUE;
			lpszMsg = "게임이나 게임가드가 변조되었습니다.\n\n게임을 삭제한 후 다시 설치 해주시기 바랍니다.\n\n";
			break;
		default:
			// 적절한 종료 메시지 출력
			lpszMsg = "게임가드 실행 중 에러가 발생하였습니다. 게임 폴더 안의 GameGuard 폴더에 있는 *.erl 파일들을 game@inca.co.kr로 첨부하여 메일 보내주시기 바랍니다.";
			bAppExit = TRUE;
			break;
	}

	if (lpszMsg)
	{
		MessageBox( NULL , lpszMsg , "nProtect GameGuard", MB_OK ); // 또는 게임 UI 사용
	}

	// 게임 종료시에만 false를 리턴
	if ( bAppExit == TRUE )
	{
		SendMessage( NULL , WM_CLOSE , bAppExit , 1 );
		return false;
	}

	return TRUE;
}

#include "LataleCipherDefines.h"

#if 1
int _tmain(int argc, _TCHAR* argv[])
{
#ifdef USING_LATALE_CIPHER 
	//InitPacketProtect(LATALE_CIPHER_KEY);
	Cipher_Init(LATALE_SECURITY_KEY);
#endif

	//DebugInit();

	CConnector2GS connector;

	connector.Init();

	connector.SetEncryptMode(true);

	connector.Connect("192.168.2.97",10000);

	connector.CheckEvent(100);
	while (connector.CheckEvent(1)) 
	{
		TCHAR	szBuf[1000];
		TCHAR	ID[LEN_ID+1] = "hoshim";
		TCHAR	PW[LEN_PW+1] = "tlagnsdhr";

		memset(&szBuf,'X',sizeof(szBuf));

		UINT16			major = VER_MAJOR;								// Build #
		UINT16			minor = VER_MINOR;
		UINT32			option = LATALE_SECURITY_KEY;			// VERSION_OPTION 참고
#if 0
		CPacketComposer packet(AUTH_CS_LOGIN_WITH_VERSION);
		packet.PushBack(ID,LEN_ID+1);
		packet.PushBack(PW,LEN_PW+1);
#else
		TCHAR	KEY_ID[100] = "68FD6B452C12A51F3A042452669DDFB3A293BCA453AC32099FD7F46E";
		TCHAR	KEY_DATE[100] = "2006-7-13\\_315:34:26";

		UINT8	uiLenID = _tcslen(KEY_ID)+1;
		UINT8	uiLenDate= _tcslen(KEY_DATE)+1;

		CPacketComposer packet(AUTH_CS_KEYLOGIN);
		packet << uiLenID;
		packet.PushBack(KEY_ID,uiLenID);
		packet << uiLenDate;
		packet.PushBack(KEY_DATE,uiLenDate);

#endif
		packet << major << minor << option;

		//packet.PushBack(szBuf,1000);
		//packet.PushBack(szBuf,1000);

		USHORT usOriginLen = packet.GetLength();
		memcpy(szBuf,packet.GetBuffer(),usOriginLen);
#if 0
	//#if 1 //def USING_LATALE_CIPHER 

	//	USHORT usPacketDataLen = usOriginLen-4;

	//	if(connector.GetEncryptMode())
	//	{
	//		usPacketDataLen = EncryptPacket(szBuf+4,usPacketDataLen);
	//	}
	//	usPacketDataLen += 4;

	//	memcpy(&szBuf,&usPacketDataLen,sizeof(USHORT));

	//	connector.SendBuffer(szBuf,usPacketDataLen);

	//	DebugPrint("[%d] %s\n",usPacketDataLen,szBuf);

	//#else
	//	connector.SendBuffer(szBuf,usOriginLen);
	//#endif
#else
		Cipher_Encrypt((BYTE*)(szBuf+4),usOriginLen-4);
		szBuf[2] = LATALE_SECURITY_KEY;

		connector.SendBuffer(szBuf,usOriginLen);

#endif
		connector.SendFromQueue();

		Sleep(100);

		//connector.SendBuffer(packet.GetBuffer(),packet.GetLength());
	}

	connector.Exit();


	return 0;
}

#else
int _tmain(int argc, _TCHAR* argv[])
{
	CConnector2GS connector;

	connector.Init();

	TCHAR	szBuf[1000];
	TCHAR	ID[LEN_ID+1] = "hoshim";
	TCHAR	PW[LEN_PW+1] = "tlagnsdhr";

	memset(&szBuf,'X',sizeof(szBuf));

	UINT16			major = 235;								// Build #
	UINT16			minor = 199;
	UINT32			option = LATALE_SECURITY_KEY;			// VERSION_OPTION 참고

	connector.SetEncryptMode(false);

#if 0

	connector.Connect("192.168.2.97",9001);

	CPacketComposer packet(TOOL_CS_LOGIN);
	packet.PushBack(ID,LEN_ID+1);
	packet.PushBack(PW,LEN_PW+1);
	packet << 0 << major << minor << option;
#else 

	// LS
	//connector.Connect("192.168.2.97",10001);

	//CPacketComposer packet(GM_FORCE_OFFLINE);
	//packet.PushBack(ID,LEN_ID);

	//GS
	connector.Connect("192.168.2.97",10003);

	UINT32 uiUserID = 7;
	PASSPORT uiPassport = 0;

	CPacketComposer packet(USER_CS_IN);
	packet << uiUserID << uiPassport;

#endif

	packet.PushBack(szBuf,1000);
	packet.PushBack(szBuf,1000);
	packet.PushBack(szBuf,1000);

	connector.CheckEvent(100);


	connector.SendBuffer(packet.GetBuffer(),packet.GetLength());

	while (connector.CheckEvent(1)) 
	{
		connector.SendFromQueue();

		Sleep(10);
		connector.SendBuffer(packet.GetBuffer(),packet.GetLength());

	}

	connector.Exit();


	return 0;
}

#endif
