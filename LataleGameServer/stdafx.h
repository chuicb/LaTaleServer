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

#pragma warning(disable : 4702)

#define WIN32_LEAN_AND_MEAN		

#include <windows.h>
#include <winsock2.h>
#include <tchar.h>

#include <assert.h>
#include <map>
#include <vector>

#pragma warning(disable:4244)

using namespace std;

#include "Configure.h"

#include "BaseTypes.h"
#include "DefaultServerDefines.h"

#include "GlobalDefines.h"

#include "DebugPrint.h"

#include "PacketID.h"
#include "packetID4GM.h"

#include "StringTable.h"

#include "SPGameObjectDEF.h"
#include "../LataleMapLoader/SPGameObject.h"
#include "../LataleMapLoader/SPOptionDef.h"

#include "../LataleGameLogic/SynchMap.h"
#include "../LataleGameLogic/SynchStage.h"
#include "../LataleGameLogic/SynchManager.h"

#include "../LataleBattleSystem/SPGOBClusterDef.h"
#include "../LataleBattleSystem/SPBattleLoader.h"
#include "../LataleBattleSystem/SPBattleCluster.h"

#include "../LataleMapLoader/SPAvatarModelUnitDef.h"
#include "../LataleMapLoader/SPPlayerEquipDefine.h"
#include "../LataleMapLoader/SPMAINGameDEF.h"
#include "../LataleMapLoader/SPCommandConvert.h"

#include "../LataleMapLoader/SPStage.h"
#include "../LataleMapLoader/SPStageLoader.h"

#include "../LataleMapLoader/SPTerrainAttribute.h"
#include "../LataleMapLoader/SPGOBCoordPhysics.h"
#include "../LataleMapLoader/SPPlayerCoordPhysics.h"
#include "../LataleMapLoader/SPMainGameDef.h"

#include "../LataleGameLogic/ItemInfo.h"
#include "../LataleGameLogic/Container.h"
#include "../LataleGameLogic/ItemManager.h"

#include "TimerQueue.h"

#include "Util.h"


#include "DBJobMsg.h"
#include "DBJobQueueEx.h"

#include "LTAutoPtr.h"
#include "LT_Error.h"
#include "CPacketComposer.h"
#include "PacketComposer2.h"

#ifdef _OSP_LOGGING
	#include "../OSPAPI/OSPAPI.h"
	#include "../OSPAPI/OSPPacket4Log.h"
	#include "../OSPAPI/OSPLogConnector.h"
	#include "../OSPAPI/OSPGameLogConnector.h"
#endif

#include "../Common/ServerLog.h"
#include "../Common/OnlineUserInfo.h"

#include "FunctionDebugger.h"

#include "PacketMsgQueue.h"
#include "SessionManager2.h"

#include "LataleGameServerDefines.h"

#include "Thread.h"
#include "IOCPThread2.h"

#include "GlobalDefines_Share.h"

extern SERVER_ID g_ServerID;

#if defined _DEBUG
#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

