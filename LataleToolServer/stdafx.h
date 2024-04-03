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
#include <map>
#include <string>
#include <time.h>
#include <stdlib.h>
#include <list>

using namespace std;

#include "Configure.h"

#include "BaseTypes.h"

#include "GlobalDefines.h"
#include "DefaultServerDefines.h"

#include "LT_Error.h"
#include "DebugPrint.h"

#include "StringFunc.h"
#include "StringTable.h"

#include "GuardLock.h"
#include "LockObject.h"

#include "Util.h"
#include "PacketID.h"
#include "packetID4GM.h"
#include "PacketMsgQueue.h"

#include "../LataleGameLogic/ItemStruct.h"

#include "../OSPAPI/OSPAPI.h"
#include "../OSPAPI/OSPPacket.h"
#include "../OSPAPI/OSPConnector.h"

#include "../ospapi/OSPLogConnector.h"
#include "../ospapi/OSPPacket4Log.h"

#include "../Common/ServerLog.h"

#include "../Common/UserManager.h"
#include "PacketProcDefines.h"

extern bool Log_CurrentUsers(int iCurUsers);

#if defined _DEBUG
#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

#include "DefineForTool.h"

