// stdafx.h : 자주 사용하지만 자주 변경되지는 않는
// 표준 시스템 포함 파일 및 프로젝트 관련 포함 파일이 
// 들어 있는 포함 파일입니다.
//

#pragma once


#ifndef VC_EXTRALEAN
#define VC_EXTRALEAN		// Windows 헤더에서 거의 사용되지 않는 내용을 제외시킵니다.
#endif

#ifndef WINVER				
#define WINVER 0x0500		
#endif

#ifndef _WIN32_WINNT	
#define _WIN32_WINNT 0x0500
#endif						

#ifndef _WIN32_WINDOWS		
#define _WIN32_WINDOWS 0x0500
#endif

#ifndef _WIN32_IE			
#define _WIN32_IE 0x0600	
#endif


#define WIN32_LEAN_AND_MEAN		

#define _LATALE_CLIENT		1
#define USING_LATALE_CIPHER


#include <Windows.h>
#include <WinSock2.h>

#include <assert.h>

#include <iostream>
#include <tchar.h>

#include "basetypes.h"

#include "DebugPrint.h"
#include "Globaldefines.h"
#include "DefaultServerDefines.h"


#define USING_LATALE_CIPHER
//#define LATALE_CIPHER_DLL

#include "PacketMsg.h"
#include "PacketProcDefines.h"

//#include "../LataleCipher/LataleCipher.h"

