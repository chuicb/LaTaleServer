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

#pragma warning (disable : 4702)

#include <windows.h>
#include <winsock2.h>
#include <tchar.h>
#include <assert.h>
#include <time.h>
#include <map>
#include <string>

using namespace std;

#include "Configure.h"

#include "BaseTypes.h"
#include "GlobalDefines.h"
#include "DefaultServerDefines.h"

#include "LataleASDefines.h"

#include "LT_Error.h"
#include "DebugPrint.h"

#include "PacketID.h"
#include "PacketID4GM.h"

#include "StringFunc.h"
#include "StringTable.h"

#include "Util.h"
#include "CPacketComposer.h"

#include "../Common/ServerLog.h"

#include "PacketMsgQueue.h"
#include "PacketProcDefines.h"

#include "IOCPThread2.h"

#include "DBJobMsg.h"
#include "DBJobQueueEx.h"

#include "SessionManager2.h"

#include "GlobalDefines_Share.h"

#include "CPacketComposer.h"

#include "../LataleMGMTServer/OnlineUserListManager.h"


#include "../Common/ServerStatisticsDefines.h"

#include "../LataleMGMTServer/ServerInfo.h"
#include "../LataleMGMTServer/ServerManager.h"

