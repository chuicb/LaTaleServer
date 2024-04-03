// stdafx.h 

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

#include <windows.h>
#include <winsock2.h>
#include <tchar.h>
#include <assert.h>

#if defined _DEBUG
#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

#include "Configure.h"
#include "PacketID.h"