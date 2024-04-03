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

#include "LT_Error.h"
#include "DebugPrint.h"

#include "PacketID.h"
#include "PacketID4GM.h"

#include "StringFunc.h"
#include "StringTable.h"

#include "Util.h"
#include "CPacketComposer.h"
#include "PacketComposer2.h"

#include "../OSPAPI/OSPAPI.h"
#include "../OSPAPI/OSPPacket.h"
#include "../OSPAPI/OSPConnector.h"

#include "../ospapi/OSPGameLogConnector.h"
#include "../ospapi/OSPPacket4Log.h"

#include "../Common/ServerLog.h"

#include "../Common/OnlineUserInfo.h"
#include "../Common/UserManager.h"
#include "../common/ServerStatistics.h"

#include "PacketMsgQueue.h"
#include "PacketProcDefines.h"

#include "IOCPThread2.h"

//#ifdef XXX_JP
	#include "../common/Connector2MW.h"
//#endif
#include "SessionManager2.h"

#include "GlobalDefines_Share.h"

extern bool Log_CurrentUsers(int iCurUsers);

#if defined _DEBUG
#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif
