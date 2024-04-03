// stdafx.h : include file for standard system include files,
// or project specific include files that are used frequently,
// but are changed infrequently

#pragma once

#ifndef _SECURE_ATL
#define _SECURE_ATL 1
#endif

#ifndef VC_EXTRALEAN
#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers
#endif

// Modify the following defines if you have to target a platform prior to the ones specified below.
// Refer to MSDN for the latest info on corresponding values for different platforms.
#ifndef WINVER				// Allow use of features specific to Windows XP or later.
#define WINVER 0x0501		// Change this to the appropriate value to target other versions of Windows.
#endif

#ifndef _WIN32_WINNT		// Allow use of features specific to Windows XP or later.                   
#define _WIN32_WINNT 0x0501	// Change this to the appropriate value to target other versions of Windows.
#endif						

#ifndef _WIN32_WINDOWS		// Allow use of features specific to Windows 98 or later.
#define _WIN32_WINDOWS 0x0410 // Change this to the appropriate value to target Windows Me or later.
#endif

#ifndef _WIN32_IE			// Allow use of features specific to IE 6.0 or later.
#define _WIN32_IE 0x0600	// Change this to the appropriate value to target other versions of IE.
#endif

#define _ATL_CSTRING_EXPLICIT_CONSTRUCTORS	// some CString constructors will be explicit

// turns off MFC's hiding of some common and often safely ignored warning messages
#define _AFX_ALL_WARNINGS

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions


#include <afxdisp.h>        // MFC Automation classes



#ifndef _AFX_NO_OLE_SUPPORT
#include <afxdtctl.h>		// MFC support for Internet Explorer 4 Common Controls
#endif
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT


using namespace std;

#pragma warning (disable : 4996)
#pragma warning (disable : 4311)

#include "IDCInfo.h"
#include "../../../Common/GUI/TreeListCtrl.h"

#include <afxsock.h>
#include <assert.h>

#include "baseTypes.h"

#include "GlobalDefines.h"

#include "DebugPrint.h"
#include "packetID.h"
#include "CPacketComposer.h"
#include "PacketMsg.h"

#include "../../../LataleToolServer/DefineForTool.h"

#include "PacketProcDefines.h"
#include "Util.h"

#define SAFE_DELETE(p)	{if(p){delete (p); (p) = NULL;} }

#define COLUMN_IDC		0
#define COLUMN_IP		1
#define COLUMN_PORT		2
#define COLUMN_STATUS	3

#define MAX_RESERVED_NOTICE_MSG	100


#define		TIMER_T0		100			// base tick
#define		TIMER_T1		1			// reservation time (minutes)
#define		TIMER_T2		2			// Display Time (Seconds)
#define		TIMER_T3		3			// Repeat Period time(minutes)


#define		TIMER_T1_STEP	11
#define		TIMER_T3_STEP	13

#define 	IDC_TREELIST	123
#define 	USER_DATA_SIZE	256


#define		TOOL_NOTICE_VER	"1.0"



typedef struct _SEND_NOTICE_OPTION 
{
	UINT16	worldID;					// 0(all)
	UINT16	serverID;					// 0(all)
	UINT8	displayTime;				// 0(forever), sec
	UINT8	optionFlags;				// reserved. display È¿°ú ¿ëµµ(Ä¯¹ÚÀÓ,Ä®¶ó,...)
}SEND_NOTICE_OPTION;
