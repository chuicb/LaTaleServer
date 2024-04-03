// stdafx.h : 자주 사용하지만 자주 변경되지는 않는
// 표준 시스템 포함 파일 및 프로젝트 관련 포함 파일이 
// 들어 있는 포함 파일입니다.
//

#pragma once

#pragma warning(disable : 4702)

#define WIN32_LEAN_AND_MEAN		
#include <windows.h>
#include <winsock2.h>
#include <stdlib.h>
#include <crtdbg.h>

#include <string>
#include <tchar.h>
#include <assert.h>

#include "GlobalDefines.h"
#include "DebugPrint.h"

#include "BaseTypes.h"

// #ifdef _DEBUG
// #define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
// #endif
