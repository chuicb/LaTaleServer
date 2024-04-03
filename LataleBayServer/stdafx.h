// stdafx.h : 자주 사용하지만 자주 변경되지는 않는
// 표준 시스템 포함 파일 및 프로젝트 관련 포함 파일이 
// 들어 있는 포함 파일입니다.
//

#pragma once


// TODO: 프로그램에 필요한 추가 헤더는 여기에서 참조합니다.
// stdafx.h 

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

#include "PacketMsgQueue.h"
#include "PacketProcDefines.h"
#include "CPacketComposer.h"
#include "GlobalDefines_Share.h"

#include "../OSPAPI/OSPAPI.h"
#include "../OSPAPI/OSPPacket4Log.h"
#include "../OSPAPI/OSPLogConnector.h"
#include "../OSPAPI/OSPGameLogConnector.h"

#ifdef _DEBUG
#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

