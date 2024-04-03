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

#pragma warning(disable : 4996)
#pragma warning(disable : 4702)

#include <windows.h>
#include <winsock2.h>
#include <tchar.h>
#include <assert.h>
#include <map>
#include <string>
#include <queue>

#include <hash_map>

using namespace std;
using namespace stdext;

#include "Configure.h"

#include "BaseTypes.h"
#include "GlobalDefines.h"
#include "DefaultServerDefines.h"

#include "Util.h"

#include "LT_Error.h"
#include "DebugPrint.h"

#include "packetID.h"
#include "packetID4GM.h"

#include "StringFunc.h"
#include "StringTable.h"

#include "GuardLock.h"
#include "LockObject.h"

#include "../Common/ServerLog.h"

#include "OnlineUserListManager.h"

#include "PacketMsgQueue.h"
#include "PacketProcDefines.h"

#ifdef _DEBUG
#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

