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
#include <WinSock2.h>
#include <tchar.h>
#include <stdlib.h>
#include <crtdbg.h>

#include <assert.h>
#include <vector>
#include <list>
#include <map>

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

#include <hash_set>
#include <hash_map>

using namespace std;
using namespace stdext;

#pragma warning(disable:4244)

#include "Configure.h"

#include "BaseTypes.h"
#include "DefaultServerDefines.h"

#include "GlobalDefines.h"

#include "DebugPrint.h"

#ifdef _DEBUG
#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

