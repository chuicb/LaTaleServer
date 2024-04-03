// ServerMainThread_Char.cpp

#include "stdafx.h"
#include "ServerMainThread.h"

#include "ODBC4AccountDB.h"
#include "ODBC4GameDB.h"

#include "../Common/ServerLog.h"
#include "../LataleMapLoader/LataleVersionDef.h"

#include "GlobalDefines_Share.h"

extern SERVER_ID g_ServerID;
extern WORLD_ID	g_WorldID;
extern CConnectorTS2MS	g_Connector2MS;

//-----------------------------------------------------------------------------
// Create	: 2006.02.01 dhpark
// Note		: 에러코드만 보내는 일반적인 패킷인 경우에 사용합니다.(성공/실패)
//-----------------------------------------------------------------------------
void CServerMainThread::SendPacket_S2C_Result(CSessionContext* pSessionContext, int iPacketID, GLOBAL_STRING_ID uiErrorID)
{
	CPacketComposer packet(iPacketID);
	packet << uiErrorID;
	SENDPACKET_PLAINTEXT(packet);
}

// 로그인
DEFINE_PACKET_PROC(TOOL_CS_LOGIN)
{
	TCHAR szID[MAX_LEN_ID_DB+1];
	TCHAR szPW[MAX_LEN_PW_DB+1];
	int iVersion;
	UINT16 major = 0;
	UINT16 minor = 0;
	UINT32 option = 0;

	GETDATA(szID, MAX_LEN_ID_DB+1);
	GETDATA(szPW, MAX_LEN_PW_DB+1);
	GETVALUE(iVersion);
	GETVALUE(major);
	GETVALUE(minor);
	GETVALUE(option);

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// 버젼 검사
	if(TOOL_VERSION != iVersion)
	{
		// 실패 송신
		uiErrorID = 8000008; // Version Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_LOGIN, uiErrorID);
		return;
	}

	// 게임서버용 버젼도 검사합니다.
	if(!VersionCheck(major,minor,option))
	{
		// 실패 송신
		uiErrorID = 8000008; // Version Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_LOGIN, uiErrorID);
		return;
	}

	// 아이디 길이 검사
	if(1 > strlen(szID))
	{
		// 실패 송신
		uiErrorID = 8000001; // ID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_LOGIN, uiErrorID);
		return;
	}
	
	// 패스워드 길이 검사
	if(1 > strlen(szPW))
	{
		// 실패 송신
		uiErrorID = 8000002; // Password Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_LOGIN, uiErrorID);
		return;
	}

	UINT8 byPermit = 0, bySubPermit = 0;
	TCHAR	szPW_DB[MAX_LEN_PW_DB+1];
	TCHAR	szName[LEN_NAME+1];
	memset(szPW_DB, 0, MAX_LEN_PW_DB+1);
	memset(szName, 0, LEN_NAME+1);
	GM_ACCOUNT stGM_Account;
	memset(&stGM_Account, 0, sizeof(GM_ACCOUNT));

	if(!pThis->m_AccountDB.GetGM(szID, &stGM_Account))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_LOGIN, uiErrorID);
		return;
	}
	
	// DB값을 임시변수에 저장
	byPermit = stGM_Account.m_GMPermit;
	memcpy(szPW_DB, stGM_Account.m_GMPW, MAX_LEN_PW_DB+1);
	memcpy(szName, stGM_Account.m_GMName, LEN_NAME+1);
#ifdef __ADD_GLOBALEVENT
	bySubPermit = stGM_Account.m_GMSubPermit;
#endif
	

	// 패스워드 검사
	if(0 != strcmp(szPW, szPW_DB))
	{
		// 실패 송신
		uiErrorID = 8000002; // Password Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_LOGIN, uiErrorID);
		return;
	}

	// 권한 검사
	if(0 >= stGM_Account.m_GMPermit)
	{
		// 실패 송신
		uiErrorID = 8000001; // ID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_LOGIN, uiErrorID);
		return;
	}

	// 2006.09.25 dhpark GM계정의 DB키를 pSessionContext->SetUserID()로 저장하여 세션을 구별합니다.
	pSessionContext->SetUserID(stGM_Account.m_GMNum);

	// 성공 송신
	uiErrorID = 0;
	CPacketComposer packet(TOOL_SC_LOGIN);
	packet << uiErrorID;
	packet << byPermit;
	packet.PushBack(szName, LEN_NAME+1);
#ifdef __ADD_GLOBALEVENT
	packet << bySubPermit;
#endif
	SENDPACKET_PLAINTEXT(packet);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_LOGIN]{%s}[%u] : %s\n", szIPAddress, pSessionContext->GetUserID(), 
		szID);
}
DEFINE_PACKET_END()

// 공지사항
DEFINE_PACKET_PROC(TOOL_CS_NOTICE)
{
	UINT16 worldID = 0;				// 0(all)
	UINT16 serverID = 0;			// 0(all)
	UINT8 displayTime = 0;			// 0(forever), sec
	UINT8 optionFlags = 0;			// reserved. display 효과 용도(캄박임,칼라,...)
	UINT16 uiLen = 0;
	DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);

	GETVALUE(worldID);
	GETVALUE(serverID);
	GETVALUE(displayTime);
	GETVALUE(optionFlags);
	GETVALUE(uiLen);
	if(0 < uiLen) GETDATA(szMsg,uiLen);


#ifdef _DEBUG
	DebugPrint("TOOL_CS_NOTICE : %d,%d [%d,%d] [%d][%s] \n",worldID,serverID,displayTime,optionFlags,uiLen,szMsg);
#endif

	// 송신
	CPacketComposer packet(TOOL_TA_NOTICE);
	packet << worldID;
	packet << serverID;
	packet << displayTime;
	packet << optionFlags;
	packet << uiLen;
	if(0 < uiLen) packet.PushBack(szMsg,uiLen);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_NOTICE]{%s}[%u] : %d, %d, %d, %d, %d, %s\n", szIPAddress, pSessionContext->GetUserID(), 
		worldID, serverID, displayTime, optionFlags, uiLen, szMsg);
}
DEFINE_PACKET_END()

// 게임서버내의 유저를 추방합니다.
DEFINE_PACKET_PROC(TOOL_CS_KICKOUT)
{
	UINT32 uiUserID;

	GETVALUE(uiUserID);

	// 송신
	CPacketComposer packet(TOOL_TA_KICKOUT);
	packet << pSessionContext->GetSessionID();
	packet << uiUserID;
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_KICKOUT]{%s}[%u] : %d\n", szIPAddress, pSessionContext->GetUserID(), 
		uiUserID);
}
DEFINE_PACKET_END()

// 월드리스트
DEFINE_PACKET_PROC(TOOL_CS_WORLDLIST)
{
	GLOBAL_STRING_ID uiErrorID = 0;
	
	GM_WORLD stGM_World;
	memset(&stGM_World, 0, sizeof(GM_WORLD));

	if(!pThis->m_AccountDB.GetWorldList(&stGM_World))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_WORLDLIST, uiErrorID);
		return;
	}

	int iCnt = 0;
	GM_WORLD arrGM_World[MAX_WORLD_PERPACKET];
	memset(arrGM_World, 0, sizeof(GM_WORLD)*MAX_WORLD_PERPACKET);
	while(pThis->m_AccountDB.GetData())
	{
		if(MAX_WORLD_PERPACKET <= iCnt) break;
		arrGM_World[iCnt++] = stGM_World;
	}

	// 성공 송신
	uiErrorID = 0;
	CPacketComposer packet(TOOL_SC_WORLDLIST);
	packet << uiErrorID;
	packet << iCnt;
	for(int i=0; i<iCnt; i++)
	{
		packet.PushBack(&arrGM_World[i], sizeof(GM_WORLD));
	}
	SENDPACKET_PLAINTEXT(packet);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_WORLDLIST]{%s}[%u]\n", szIPAddress, pSessionContext->GetUserID());
}
DEFINE_PACKET_END()

// AccountName으로 피씨리스트를 가져옵니다.
DEFINE_PACKET_PROC(TOOL_CS_PCLISTBYACCOUNT)
{
	int iWID;
	TCHAR	szAccountName[MAX_LEN_ID_DB+1];

	GETVALUE(iWID);
	GETDATA(szAccountName, MAX_LEN_ID_DB+1);

	GLOBAL_STRING_ID uiErrorID = 0;

	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_PCLISTBYACCOUNT, uiErrorID);
		return;
	}
	
	// UserID를 가져옵니다.
	UINT32 uiUserID = 0;
	if(!pThis->m_AccountDB.GetUserIDByAccountName(szAccountName, uiUserID))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_PCLISTBYACCOUNT, uiErrorID);
		return;
	}

	// PCList를 가져옵니다.
	GM_PC stGM_PC;
	memset(&stGM_PC, 0, sizeof(GM_PC));
	if(!pThis->m_GameDB[iWID-1].GetPCList(uiUserID, &stGM_PC))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_PCLISTBYACCOUNT, uiErrorID);
		return;
	}

	int iCnt = 0;
	GM_PC arrGM_PC[MAX_PC_PERPACKET];
	memset(arrGM_PC, 0, sizeof(GM_PC)*MAX_PC_PERPACKET);
	while(pThis->m_GameDB[iWID-1].GetData())
	{
		if(MAX_PC_PERPACKET <= iCnt) break;
		arrGM_PC[iCnt++] = stGM_PC;
	}
	
	// Block을 가져옵니다.
	UINT8 byBlock = 0;
	if(!pThis->m_AccountDB.GetBlock(uiUserID, byBlock))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_PCLISTBYACCOUNT, uiErrorID);
		return;
	}

	// 창고머니를 가져옵니다.
	UINT8 byExpandSlot = 0;
	INT64 iStorageMoney = 0;
#ifdef __ADD_CHARDELCOUNT
	UINT8 byCharDelCount = 0; // 2007.03.22 dhpark 캐릭터삭제횟수 추가
	if(!pThis->m_GameDB[iWID-1].GetStorage(uiUserID, iStorageMoney, byExpandSlot, byCharDelCount))
#else
	if(!pThis->m_GameDB[iWID-1].GetStorage(uiUserID, iStorageMoney, byExpandSlot))
#endif
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_PCLISTBYACCOUNT, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	CPacketComposer packet(TOOL_SC_PCLISTBYACCOUNT);
	packet << uiErrorID;
	packet << uiUserID;
	packet << byBlock;
	packet << iStorageMoney;
	packet.PushBack(szAccountName, MAX_LEN_ID_DB+1);
	packet << iCnt;
	for(int i=0; i<iCnt; i++)
	{
		packet.PushBack(&arrGM_PC[i], sizeof(GM_PC));
	}
#ifdef __ADD_CHARDELCOUNT
	packet << byCharDelCount; // 2007.03.22 dhpark 캐릭터삭제횟수 추가
#endif
	SENDPACKET_PLAINTEXT(packet);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_PCLISTBYACCOUNT]{%s}[%u] : %d, %s\n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, szAccountName);
}
DEFINE_PACKET_END()

// CharName으로 피씨리스트를 가져옵니다.
DEFINE_PACKET_PROC(TOOL_CS_PCLISTBYCHAR)
{
	int iWID;
	char szCharName[LEN_NAME+1];

	GETVALUE(iWID);
	GETDATA(szCharName, LEN_NAME+1);

	GLOBAL_STRING_ID uiErrorID = 0;

	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_PCLISTBYCHAR, uiErrorID);
		return;
	}
	
	// UserID를 가져옵니다.
	UINT32 uiUserID = 0;
	if(!pThis->m_GameDB[iWID-1].GetUserIDByCharName(szCharName, uiUserID))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_PCLISTBYCHAR, uiErrorID);
		return;
	}
	
	// AccountName을 가져옵니다.
	char szAccountName[MAX_LEN_ID_DB+1] = {0,};
	if(!pThis->m_AccountDB.GetAccountNameByUserID(uiUserID, szAccountName))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_PCLISTBYCHAR, uiErrorID);
		return;
	}

	// PCList를 가져옵니다.
	GM_PC stGM_PC;
	memset(&stGM_PC, 0, sizeof(GM_PC));
	if(!pThis->m_GameDB[iWID-1].GetPCList(uiUserID, &stGM_PC))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_PCLISTBYCHAR, uiErrorID);
		return;
	}

	int iCnt = 0;
	GM_PC arrGM_PC[MAX_PC_PERPACKET];
	memset(arrGM_PC, 0, sizeof(GM_PC)*MAX_PC_PERPACKET);
	while(pThis->m_GameDB[iWID-1].GetData())
	{
		if(MAX_PC_PERPACKET <= iCnt) break;
		arrGM_PC[iCnt++] = stGM_PC;
	}
	
	// Block을 가져옵니다.
	UINT8 byBlock = 0;
	if(!pThis->m_AccountDB.GetBlock(uiUserID, byBlock))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_PCLISTBYCHAR, uiErrorID);
		return;
	}

	// 창고머니를 가져옵니다.
	UINT8 byExpandSlot = 0;
	INT64 iStorageMoney = 0;
#ifdef __ADD_CHARDELCOUNT
	UINT8 byCharDelCount = 0; // 2007.03.22 dhpark 캐릭터삭제횟수 추가
	if(!pThis->m_GameDB[iWID-1].GetStorage(uiUserID, iStorageMoney, byExpandSlot, byCharDelCount))
#else
	if(!pThis->m_GameDB[iWID-1].GetStorage(uiUserID, iStorageMoney, byExpandSlot))
#endif
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_PCLISTBYCHAR, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	CPacketComposer packet(TOOL_SC_PCLISTBYCHAR);
	packet << uiErrorID;
	packet << uiUserID;
	packet << byBlock;
	packet << iStorageMoney;
	packet.PushBack(szAccountName, MAX_LEN_ID_DB+1);
	packet << iCnt;
	for(int i=0; i<iCnt; i++)
	{
		packet.PushBack(&arrGM_PC[i], sizeof(GM_PC));
	}
#ifdef __ADD_CHARDELCOUNT
	packet << byCharDelCount; // 2007.03.22 dhpark 캐릭터삭제횟수 추가
#endif
	SENDPACKET_PLAINTEXT(packet);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_PCLISTBYCHAR]{%s}[%u] : %d, %s\n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, szCharName);
}
DEFINE_PACKET_END()

// PC의 권한을 수정합니다.
DEFINE_PACKET_PROC(TOOL_CS_UPDATE_PC_PERMISSION)
{
	int iWID;
	int iCharID;
	UINT8 byPermission;

	GETVALUE(iWID);
	GETVALUE(iCharID);
	GETVALUE(byPermission);

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_PC_PERMISSION, uiErrorID);
		return;
	}
	
	if(!pThis->m_GameDB[iWID-1].UPDATE_PC_PERMISSION(iCharID, byPermission))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_PC_PERMISSION, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_PC_PERMISSION, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_PC_PERMISSION]{%s}[%u] : %d, %d, %d\n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, iCharID, byPermission);
}
DEFINE_PACKET_END()

// PC의 이름을 수정합니다.
DEFINE_PACKET_PROC(TOOL_CS_UPDATE_PC_CHARNAME)
{
	int iWID;
	int iCharID;
	char szOldCharName[LEN_NAME+1];
	char szNewCharName[LEN_NAME+1];

	GETVALUE(iWID);
	GETVALUE(iCharID);
	GETDATA(szOldCharName, LEN_NAME+1);
	GETDATA(szNewCharName, LEN_NAME+1);

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_PC_CHARNAME, uiErrorID);
		return;
	}
	
	// dbAccount의 tbluUsedCharName을 SP내부에서 검사하고 수정하는 기능도 포함되었습니다.
	if(!pThis->m_GameDB[iWID-1].UPDATE_PC_CHARNAME(iCharID, szOldCharName, szNewCharName))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_PC_CHARNAME, uiErrorID);
		return;
	}
	
	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_PC_CHARNAME, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_PC_CHARNAME]{%s}[%u] : %d, %d, %s, %s\n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, iCharID, szOldCharName, szNewCharName);
}
DEFINE_PACKET_END()

//  Account의 블록타입을 수정합니다.
DEFINE_PACKET_PROC(TOOL_CS_UPDATE_USER_BLOCK)
{
	UINT32 uiUserID;
	UINT8 byBlock;

	GETVALUE(uiUserID);
	GETVALUE(byBlock);

	GLOBAL_STRING_ID uiErrorID = 0;
	
	if(!pThis->m_AccountDB.UPDATE_USER_BLOCK(uiUserID, byBlock))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_USER_BLOCK, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_USER_BLOCK, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_USER_BLOCK]{%s}[%u] : %d, %d\n", szIPAddress, pSessionContext->GetUserID(), 
		uiUserID, byBlock);
}
DEFINE_PACKET_END()

// 컨테이너 타입에 따라 아이템리스트를 가져옵니다.
DEFINE_PACKET_PROC(TOOL_CS_ITEMLIST)
{
	int				iWID;			// 월드아이디
	UINT32			uiUserID;		// 유저아이디(유저의 디비키)
	int				iCharID;		// PC의 DB키
	UINT8			byContainerType;// 컨테이너타입

	GETVALUE(iWID);
	GETVALUE(uiUserID);
	GETVALUE(iCharID);
	GETVALUE(byContainerType);

	GLOBAL_STRING_ID uiErrorID = 0;

	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_ITEMLIST, uiErrorID);
		return;
	}
	
	// 확장슬롯수를 가져옵니다.
	UINT8 byExpandSlot = 0;
	INT64 iStorageMoney = 0;
#ifdef __ADD_CHARDELCOUNT
	UINT8 byCharDelCount = 0; // 2007.03.22 dhpark 캐릭터삭제횟수 추가
#endif
	if(STORAGE == byContainerType) // 창고인 경우
	{
#ifdef __ADD_CHARDELCOUNT
		if(!pThis->m_GameDB[iWID-1].GetStorage(uiUserID, iStorageMoney, byExpandSlot, byCharDelCount))
#else
		if(!pThis->m_GameDB[iWID-1].GetStorage(uiUserID, iStorageMoney, byExpandSlot))
#endif
		{
			// 실패 송신
			uiErrorID = 8000003; // DB Error!!!
			SendPacket_S2C_Result(pSessionContext, TOOL_SC_ITEMLIST, uiErrorID);
			return;
		}
	}
	else if(INVENTORY_CASH == byContainerType) // 캐쉬인벤
	{
		byExpandSlot = 0; // 캐쉬인벤은 최대크기(80개)로 설정되어있습니다. 확장불가
	}
	else // 창고/캐쉬인벤이 아닌 경우
	{
		UINT8 arrExpandSlot[CONTAINER_MAX];
		ZeroMemory(arrExpandSlot, sizeof(UINT8)*CONTAINER_MAX);
		if(!pThis->m_GameDB[iWID-1].GetExpandSlot(iCharID, arrExpandSlot))
		{
			// 실패 송신
			uiErrorID = 8000003; // DB Error!!!
			SendPacket_S2C_Result(pSessionContext, TOOL_SC_ITEMLIST, uiErrorID);
			return;
		}
		byExpandSlot = arrExpandSlot[byContainerType];
	}

	// ItemList를 가져옵니다.
	GM_ITEM stGM_Item;
	memset(&stGM_Item, 0, sizeof(GM_ITEM));
	if(!pThis->m_GameDB[iWID-1].GetItemList(uiUserID, iCharID, byContainerType, &stGM_Item))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_ITEMLIST, uiErrorID);
		return;
	}

	int iCnt = 0, iTotalCnt = 0;
	GM_ITEM arrGM_Item[MAX_ITEM_PERPACKET];
	memset(arrGM_Item, 0, sizeof(GM_ITEM)*MAX_ITEM_PERPACKET);
	while(pThis->m_GameDB[iWID-1].GetData())
	{
		iTotalCnt++;
		arrGM_Item[iCnt++] = stGM_Item;
		if(MAX_ITEM_PERPACKET <= iCnt)
		{
			// 성공 송신
			uiErrorID = 0;
			CPacketComposer packet(TOOL_SC_ITEMLIST);
			packet << uiErrorID;
			packet << byContainerType;
			packet << byExpandSlot;
			packet << iCnt;
			for(int i=0; i<iCnt; i++)
			{
				packet.PushBack(&arrGM_Item[i], sizeof(GM_ITEM));
			}
			SENDPACKET_PLAINTEXT(packet);
			iCnt = 0;
		}
		//mijin 초기화가 안되서 디비에 null으로 들어간 데이터는 앞 데이터와 동일하게 적용된다
		memset(&stGM_Item, 0, sizeof(GM_ITEM));
	}

	// 아무것도 없어도 패킷은 보내야합니다.
	if(0 < iCnt || 0 == iTotalCnt)
	{
		// 성공 송신
		uiErrorID = 0;
		CPacketComposer packet(TOOL_SC_ITEMLIST);
		packet << uiErrorID;
		packet << byContainerType;
		packet << byExpandSlot;
		packet << iCnt;
		for(int i=0; i<iCnt; i++)
		{
			packet.PushBack(&arrGM_Item[i], sizeof(GM_ITEM));
		}
		SENDPACKET_PLAINTEXT(packet);
	}

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_ITEMLIST]{%s}[%u] : %d, %d, %d, %d\n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, uiUserID, iCharID, byContainerType);
}
DEFINE_PACKET_END()

// PC의 정보들을 수정합니다.
DEFINE_PACKET_PROC(TOOL_CS_UPDATE_PC)
{
	int iWID;
	GM_PC stGM_PC;

	GETVALUE(iWID);
	GETDATA(&stGM_PC, sizeof(GM_PC));

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_PC, uiErrorID);
		return;
	}
	
	if(!pThis->m_GameDB[iWID-1].UPDATE_PC(stGM_PC.m_charID, &stGM_PC))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_PC, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_PC, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_PC]{%s}[%u] : %d, %d, %d, %s, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %04d-%02d-%02d %02d:%02d:%02d, %04d-%02d-%02d %02d:%02d:%02d, %d, %d\n", szIPAddress, pSessionContext->GetUserID(),
		iWID,
		stGM_PC.m_uID,
		stGM_PC.m_charID,
		stGM_PC.m_charName,
		stGM_PC.m_sex,
		stGM_PC.m_lv,
		stGM_PC.m_revivalMap,
		stGM_PC.m_townMap,
		stGM_PC.m_curStage,
		stGM_PC.m_curMapGroup,
		stGM_PC.m_layer,
		stGM_PC.m_x,
		stGM_PC.m_y,
		stGM_PC.m_dir,
		stGM_PC.m_speed,
		stGM_PC.m_statLuk,
		stGM_PC.m_statAtk,
		stGM_PC.m_statDef,
		stGM_PC.m_statEle,
		stGM_PC.m_hp,
		stGM_PC.m_sp,
		stGM_PC.m_exp,
		stGM_PC.m_money,
		stGM_PC.m_class,
		stGM_PC.m_skillPoint,
		stGM_PC.m_skillExtendPoint,
		stGM_PC.m_Del,
		stGM_PC.m_fame,
		stGM_PC.m_createdTime.year,
		stGM_PC.m_createdTime.month,
		stGM_PC.m_createdTime.day,
		stGM_PC.m_createdTime.hour,
		stGM_PC.m_createdTime.minute,
		stGM_PC.m_createdTime.second,
		stGM_PC.m_deletedTime.year,
		stGM_PC.m_deletedTime.month,
		stGM_PC.m_deletedTime.day,
		stGM_PC.m_deletedTime.hour,
		stGM_PC.m_deletedTime.minute,
		stGM_PC.m_deletedTime.second,
		stGM_PC.m_gameOptions,
		stGM_PC.m_permission,
		stGM_PC.m_TitleID);
}
DEFINE_PACKET_END()

// 창고머니를 수정합니다.
DEFINE_PACKET_PROC(TOOL_CS_UPDATE_STORAGE_MONEY)
{
	int iWID;
	UINT32 uiUserID;
	INT64 iStorageMoney;

	GETVALUE(iWID);
	GETVALUE(uiUserID);
	GETVALUE(iStorageMoney);

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_STORAGE_MONEY, uiErrorID);
		return;
	}
	
	if(!pThis->m_GameDB[iWID-1].UPDATE_STORAGE_MONEY(uiUserID, iStorageMoney))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_STORAGE_MONEY, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_STORAGE_MONEY, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_STORAGE_MONEY]{%s}[%u] : %d, %d, %I64d\n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, uiUserID, iStorageMoney);
}
DEFINE_PACKET_END()

// 캐릭터삭제횟수를 수정합니다.
DEFINE_PACKET_PROC(TOOL_CS_UPDATE_CHARDELCOUNT)
{
	int iWID;
	UINT32 uiUserID;
	UINT8 byCharDelCount;

	GETVALUE(iWID);
	GETVALUE(uiUserID);
	GETVALUE(byCharDelCount);

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_CHARDELCOUNT, uiErrorID);
		return;
	}
	
	if(!pThis->m_GameDB[iWID-1].UPDATE_CHARDELCOUNT(uiUserID, byCharDelCount))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_CHARDELCOUNT, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_CHARDELCOUNT, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_CHARDELCOUNT]{%s}[%u] : %d, %d, %d \n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, uiUserID, byCharDelCount);
}
DEFINE_PACKET_END()

// 확장슬롯수를 수정합니다.
DEFINE_PACKET_PROC(TOOL_CS_UPDATE_EXPANDSLOT)
{
	int iWID;
	UINT32 uiUserID;
	int iCharID;
	UINT8 byContainerType;
	UINT8 byExpandSlot;

	GETVALUE(iWID);
	GETVALUE(uiUserID);
	GETVALUE(iCharID);
	GETVALUE(byContainerType);
	GETVALUE(byExpandSlot);

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_EXPANDSLOT, uiErrorID);
		return;
	}
	
	if(STORAGE == byContainerType) // 창고인 경우
	{
		if(!pThis->m_GameDB[iWID-1].UPDATE_STORAGE_EXPANDSLOT(uiUserID, byExpandSlot))
		{
			// 실패 송신
			uiErrorID = 8000003; // DB Error!!!
			SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_EXPANDSLOT, uiErrorID);
			return;
		}
	}
	else // 창고가 아닌 경우
	{
		if(!pThis->m_GameDB[iWID-1].UPDATE_EXPANDSLOT(iCharID, byContainerType, byExpandSlot))
		{
			// 실패 송신
			uiErrorID = 8000003; // DB Error!!!
			SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_EXPANDSLOT, uiErrorID);
			return;
		}
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_EXPANDSLOT, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_EXPANDSLOT]{%s}[%u] : %d, %d, %d, %d, %d\n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, uiUserID, iCharID, byContainerType, byExpandSlot);
}
DEFINE_PACKET_END()

// 아이템의 정보들을 수정합니다.
DEFINE_PACKET_PROC(TOOL_CS_UPDATE_ITEM)
{
	int iWID;
	GM_ITEM stGM_Item;

	GETVALUE(iWID);
	GETDATA(&stGM_Item, sizeof(GM_ITEM));

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_ITEM, uiErrorID);
		return;
	}
	
	if(!pThis->m_GameDB[iWID-1].UPDATE_ITEM(stGM_Item.m_ItemNo, &stGM_Item))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_ITEM, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_ITEM, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_ITEM]{%s}[%u] : %d, %I64d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %04d-%02d-%02d %02d:%02d:%02d, %d, %I64d, %d \n", szIPAddress, pSessionContext->GetUserID(),
		iWID, 
		stGM_Item.m_ItemNo,
		stGM_Item.m_UID,
		stGM_Item.m_CharID,
		stGM_Item.m_ContainerType,
		stGM_Item.m_ContainerSlot,
		stGM_Item.m_TypeID,
		stGM_Item.m_Cnt,
		stGM_Item.m_Rare,
		stGM_Item.m_OptType1,
		stGM_Item.m_OptVal1,
		stGM_Item.m_OptType2,
		stGM_Item.m_OptVal2,
		stGM_Item.m_OptType3,
		stGM_Item.m_OptVal3,
		stGM_Item.m_OptType4,
		stGM_Item.m_OptVal4,
		stGM_Item.m_OptType5,
		stGM_Item.m_OptVal5,
		stGM_Item.m_OptPoint,
		stGM_Item.m_BackPrice,
		stGM_Item.m_IsCash,
		stGM_Item.m_TimeType,
		stGM_Item.m_StartTime.year,
		stGM_Item.m_StartTime.month,
		stGM_Item.m_StartTime.day,
		stGM_Item.m_StartTime.hour,
		stGM_Item.m_StartTime.minute,
		stGM_Item.m_StartTime.second,
		stGM_Item.m_LifeTime,
		stGM_Item.m_ItemExp,
		stGM_Item.m_ItemSP
		);
}
DEFINE_PACKET_END()

// 아이템을 생성합니다.
DEFINE_PACKET_PROC(TOOL_CS_CREATE_ITEM)
{
	int iWID;
	GM_ITEM stGM_Item;

	GETVALUE(iWID);
	GETDATA(&stGM_Item, sizeof(GM_ITEM));

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_CREATE_ITEM, uiErrorID);
		return;
	}
	
	if(!pThis->m_GameDB[iWID-1].CREATE_ITEM(&stGM_Item))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_CREATE_ITEM, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	CPacketComposer packet(TOOL_SC_CREATE_ITEM);
	packet << uiErrorID;
	packet << stGM_Item.m_ItemNo;
	SENDPACKET_PLAINTEXT(packet);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_CREATE_ITEM]{%s}[%u] : %d, %I64d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %04d-%02d-%02d %02d:%02d:%02d, %d, %I64d, %d \n", szIPAddress, pSessionContext->GetUserID(),
		iWID, 
		stGM_Item.m_ItemNo,
		stGM_Item.m_UID,
		stGM_Item.m_CharID,
		stGM_Item.m_ContainerType,
		stGM_Item.m_ContainerSlot,
		stGM_Item.m_TypeID,
		stGM_Item.m_Cnt,
		stGM_Item.m_Rare,
		stGM_Item.m_OptType1,
		stGM_Item.m_OptVal1,
		stGM_Item.m_OptType2,
		stGM_Item.m_OptVal2,
		stGM_Item.m_OptType3,
		stGM_Item.m_OptVal3,
		stGM_Item.m_OptType4,
		stGM_Item.m_OptVal4,
		stGM_Item.m_OptType5,
		stGM_Item.m_OptVal5,
		stGM_Item.m_OptPoint,
		stGM_Item.m_BackPrice,
		stGM_Item.m_IsCash,
		stGM_Item.m_TimeType,
		stGM_Item.m_StartTime.year,
		stGM_Item.m_StartTime.month,
		stGM_Item.m_StartTime.day,
		stGM_Item.m_StartTime.hour,
		stGM_Item.m_StartTime.minute,
		stGM_Item.m_StartTime.second,
		stGM_Item.m_LifeTime,
		stGM_Item.m_ItemExp,
		stGM_Item.m_ItemSP
		);
}
DEFINE_PACKET_END()

// 아이템을 삭제합니다.
DEFINE_PACKET_PROC(TOOL_CS_DELETE_ITEM)
{
	int iWID;
	INT64 iItemNo;

	GETVALUE(iWID);
	GETVALUE(iItemNo);

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_ITEM, uiErrorID);
		return;
	}
	
	if(!pThis->m_GameDB[iWID-1].DELETE_ITEM(iItemNo))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_ITEM, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_ITEM, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_DELETE_ITEM]{%s}[%u] : %d, %I64d\n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, iItemNo);
}
DEFINE_PACKET_END()

// 유저를 검색합니다.
DEFINE_PACKET_PROC(TOOL_CS_FINDUSER)
{
	UINT32 uiUserID;

	GETVALUE(uiUserID);

	// 송신
	CPacketComposer packet(TOOL_TA_FINDUSER);
	packet << pSessionContext->GetSessionID();
	packet << uiUserID;
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_FINDUSER]{%s}[%u] : %d\n", szIPAddress, pSessionContext->GetUserID(), 
		uiUserID);
}
DEFINE_PACKET_END()

// PC의 삭제여부를 수정합니다.
DEFINE_PACKET_PROC(TOOL_CS_UPDATE_PC_DEL)
{
	int iWID;
	int iCharID;
	UINT8 byDel; // 2006.07.19 dhpark 복구만 가능하도록 수정합니다. 받기만하고 사용하지 않습니다. *** 미결 : 삭제해야하는 항목
				 // 2007.02.22 dhpark 복구 / 삭제가 가능하도록 수정합니다. 비매너 캐릭명에 대한 삭제용도

	GETVALUE(iWID);
	GETVALUE(iCharID);
	GETVALUE(byDel);

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_PC_DEL, uiErrorID);
		return;
	}
	
	if(!pThis->m_GameDB[iWID-1].UPDATE_PC_DEL(iCharID, iWID, byDel))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_PC_DEL, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_PC_DEL, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_PC_DEL]{%s}[%u] : %d, %d, %d\n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, iCharID, byDel);
}
DEFINE_PACKET_END()

// 스킬리스트를 가져옵니다.
DEFINE_PACKET_PROC(TOOL_CS_SKILLLIST)
{
	int				iWID;			// 월드아이디
	int				iCharID;		// PC의 DB키

	GETVALUE(iWID);
	GETVALUE(iCharID);

	GLOBAL_STRING_ID uiErrorID = 0;

	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_SKILLLIST, uiErrorID);
		return;
	}

	// SkillList를 가져옵니다.
	GM_SKILL stGM_Skill;
	memset(&stGM_Skill, 0, sizeof(GM_SKILL));
	if(!pThis->m_GameDB[iWID-1].GetSkillList(iCharID, &stGM_Skill))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_SKILLLIST, uiErrorID);
		return;
	}

	int iCnt = 0, iTotalCnt = 0;
	GM_SKILL arrGM_Skill[MAX_SKILL_PERPACKET];
	memset(arrGM_Skill, 0, sizeof(GM_SKILL)*MAX_SKILL_PERPACKET);
	while(pThis->m_GameDB[iWID-1].GetData())
	{
		arrGM_Skill[iCnt++] = stGM_Skill;
		if(MAX_SKILL_PERPACKET <= iCnt)
		{
			// 성공 송신
			uiErrorID = 0;
			CPacketComposer packet(TOOL_SC_SKILLLIST);
			packet << uiErrorID;
			packet << iCnt;
			for(int i=0; i<iCnt; i++)
			{
				packet.PushBack(&arrGM_Skill[i], sizeof(GM_SKILL));
			}
			SENDPACKET_PLAINTEXT(packet);
			iCnt = 0;
		}
	}

	// 아무것도 없어도 패킷은 보내야합니다.
	if(0 < iCnt || 0 == iTotalCnt)
	{
		// 성공 송신
		uiErrorID = 0;
		CPacketComposer packet(TOOL_SC_SKILLLIST);
		packet << uiErrorID;
		packet << iCnt;
		for(int i=0; i<iCnt; i++)
		{
			packet.PushBack(&arrGM_Skill[i], sizeof(GM_SKILL));
		}
		SENDPACKET_PLAINTEXT(packet);
	}

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_SKILLLIST]{%s}[%u] : %d, %d\n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, iCharID);
}
DEFINE_PACKET_END()

// 스킬정보를 수정합니다.
DEFINE_PACKET_PROC(TOOL_CS_UPDATE_SKILL)
{
	int iWID;
	GM_SKILL stGM_Skill;

	GETVALUE(iWID);
	GETDATA(&stGM_Skill, sizeof(GM_SKILL));

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_SKILL, uiErrorID);
		return;
	}
	
	if(!pThis->m_GameDB[iWID-1].UPDATE_SKILL(&stGM_Skill))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_SKILL, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_SKILL, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_SKILL]{%s}[%u] : %d, %d, %d, %d, %d, %d, %d \n", szIPAddress, pSessionContext->GetUserID(),
		iWID, 
		stGM_Skill.m_CharID,
		stGM_Skill.m_SkillID,
		stGM_Skill.m_SkillLv,
		stGM_Skill.m_SkillNo,
		stGM_Skill.m_BaseLv,
		stGM_Skill.m_InitSave);
}
DEFINE_PACKET_END()

// 스킬을 생성합니다.
DEFINE_PACKET_PROC(TOOL_CS_CREATE_SKILL)
{
	int iWID;
	GM_SKILL stGM_Skill;

	GETVALUE(iWID);
	GETDATA(&stGM_Skill, sizeof(GM_SKILL));

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_CREATE_SKILL, uiErrorID);
		return;
	}
	
	if(!pThis->m_GameDB[iWID-1].CREATE_SKILL(&stGM_Skill))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_CREATE_SKILL, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_CREATE_SKILL, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_CREATE_SKILL]{%s}[%u] : %d, %d, %d, %d, %d, %d\n", szIPAddress, pSessionContext->GetUserID(),
		iWID, 
		stGM_Skill.m_CharID,
		stGM_Skill.m_SkillID,
		stGM_Skill.m_SkillLv,
		stGM_Skill.m_SkillNo,
		stGM_Skill.m_BaseLv,
		stGM_Skill.m_InitSave);
}
DEFINE_PACKET_END()

// 스킬을 삭제합니다.
DEFINE_PACKET_PROC(TOOL_CS_DELETE_SKILL)
{
	int iWID;
	GM_SKILL stGM_Skill;

	GETVALUE(iWID);
	GETDATA(&stGM_Skill, sizeof(GM_SKILL));

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_SKILL, uiErrorID);
		return;
	}
	
	if(!pThis->m_GameDB[iWID-1].DELETE_SKILL(&stGM_Skill))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_SKILL, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_SKILL, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_CREATE_SKILL]{%s}[%u] : %d, %d, %d, %d, %d, %d\n", szIPAddress, pSessionContext->GetUserID(),
		iWID, 
		stGM_Skill.m_CharID,
		stGM_Skill.m_SkillID,
		stGM_Skill.m_SkillLv,
		stGM_Skill.m_SkillNo,
		stGM_Skill.m_BaseLv,
		stGM_Skill.m_InitSave);
}
DEFINE_PACKET_END()

// 퀘스트리스트를 가져옵니다.
DEFINE_PACKET_PROC(TOOL_CS_QUESTLIST)
{
	int				iWID;			// 월드아이디
	int				iCharID;		// PC의 DB키

	GETVALUE(iWID);
	GETVALUE(iCharID);

	GLOBAL_STRING_ID uiErrorID = 0;

	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_QUESTLIST, uiErrorID);
		return;
	}

	// QuestList를 가져옵니다.
	GM_QUEST stGM_Quest;
	memset(&stGM_Quest, 0, sizeof(GM_QUEST));
	if(!pThis->m_GameDB[iWID-1].GetQuestList(iCharID, &stGM_Quest))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_QUESTLIST, uiErrorID);
		return;
	}

	int iCnt = 0, iTotalCnt = 0;
	GM_QUEST arrGM_Quest[MAX_QUEST_PERPACKET];
	memset(arrGM_Quest, 0, sizeof(GM_QUEST)*MAX_QUEST_PERPACKET);
	while(pThis->m_GameDB[iWID-1].GetData())
	{
		arrGM_Quest[iCnt++] = stGM_Quest;
		if(MAX_QUEST_PERPACKET <= iCnt)
		{
			// 성공 송신
			uiErrorID = 0;
			CPacketComposer packet(TOOL_SC_QUESTLIST);
			packet << uiErrorID;
			packet << iCnt;
			for(int i=0; i<iCnt; i++)
			{
				packet.PushBack(&arrGM_Quest[i], sizeof(GM_QUEST));
			}
			SENDPACKET_PLAINTEXT(packet);
			iCnt = 0;
		}
	}

	// 아무것도 없어도 패킷은 보내야합니다.
	if(0 < iCnt || 0 == iTotalCnt)
	{
		// 성공 송신
		uiErrorID = 0;
		CPacketComposer packet(TOOL_SC_QUESTLIST);
		packet << uiErrorID;
		packet << iCnt;
		for(int i=0; i<iCnt; i++)
		{
			packet.PushBack(&arrGM_Quest[i], sizeof(GM_QUEST));
		}
		SENDPACKET_PLAINTEXT(packet);
	}

	// MissionList를 가져옵니다.
	GM_MISSION stGM_Mission;
	memset(&stGM_Mission, 0, sizeof(GM_MISSION));
	if(!pThis->m_GameDB[iWID-1].GetMissionList(iCharID, &stGM_Mission))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_MISSIONLIST, uiErrorID);
		return;
	}

	iCnt = 0, iTotalCnt = 0;
	GM_MISSION arrGM_Mission[MAX_MISSION_PERPACKET];
	memset(arrGM_Mission, 0, sizeof(GM_MISSION)*MAX_MISSION_PERPACKET);
	while(pThis->m_GameDB[iWID-1].GetData())
	{
		arrGM_Mission[iCnt++] = stGM_Mission;
		if(MAX_MISSION_PERPACKET <= iCnt)
		{
			// 성공 송신
			uiErrorID = 0;
			CPacketComposer packet(TOOL_SC_MISSIONLIST);
			packet << uiErrorID;
			packet << iCnt;
			for(int i=0; i<iCnt; i++)
			{
				packet.PushBack(&arrGM_Mission[i], sizeof(GM_MISSION));
			}
			SENDPACKET_PLAINTEXT(packet);
			iCnt = 0;
		}
	}

	// 아무것도 없어도 패킷은 보내야합니다.
	if(0 < iCnt || 0 == iTotalCnt)
	{
		// 성공 송신
		uiErrorID = 0;
		CPacketComposer packet(TOOL_SC_MISSIONLIST);
		packet << uiErrorID;
		packet << iCnt;
		for(int i=0; i<iCnt; i++)
		{
			packet.PushBack(&arrGM_Mission[i], sizeof(GM_MISSION));
		}
		SENDPACKET_PLAINTEXT(packet);
	}

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_QUESTLIST]{%s}[%u] : %d, %d\n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, iCharID);
}
DEFINE_PACKET_END()

// 퀘스트정보를 수정합니다.
DEFINE_PACKET_PROC(TOOL_CS_UPDATE_QUEST)
{
	int iWID;
	GM_QUEST stGM_Quest;

	GETVALUE(iWID);
	GETDATA(&stGM_Quest, sizeof(GM_QUEST));

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_QUEST, uiErrorID);
		return;
	}
	
	if(!pThis->m_GameDB[iWID-1].UPDATE_QUEST(&stGM_Quest))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_QUEST, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_QUEST, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_QUEST]{%s}[%u] : %d, %d, %d, %d\n", szIPAddress, pSessionContext->GetUserID(),
		iWID, 
		stGM_Quest.m_CharID,
		stGM_Quest.m_QuestID,
		stGM_Quest.m_FinishCnt,
		stGM_Quest.m_Status);
}
DEFINE_PACKET_END()

// 퀘스트을 생성합니다.
DEFINE_PACKET_PROC(TOOL_CS_CREATE_QUEST)
{
	int iWID;
	GM_QUEST stGM_Quest;

	GETVALUE(iWID);
	GETDATA(&stGM_Quest, sizeof(GM_QUEST));

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_CREATE_QUEST, uiErrorID);
		return;
	}
	
	if(!pThis->m_GameDB[iWID-1].CREATE_QUEST(&stGM_Quest))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_CREATE_QUEST, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_CREATE_QUEST, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_CREATE_QUEST]{%s}[%u] : %d, %d, %d, %d, %d, %d\n", szIPAddress, pSessionContext->GetUserID(),
		iWID, 
		stGM_Quest.m_CharID,
		stGM_Quest.m_QuestID,
		stGM_Quest.m_FinishCnt,
		stGM_Quest.m_Status);
}
DEFINE_PACKET_END()

// 퀘스트을 삭제합니다.
DEFINE_PACKET_PROC(TOOL_CS_DELETE_QUEST)
{
	int iWID;
	GM_QUEST stGM_Quest;

	GETVALUE(iWID);
	GETDATA(&stGM_Quest, sizeof(GM_QUEST));

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_QUEST, uiErrorID);
		return;
	}
	
	if(!pThis->m_GameDB[iWID-1].DELETE_QUEST(&stGM_Quest))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_QUEST, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_QUEST, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_CREATE_QUEST]{%s}[%u] : %d, %d, %d, %d, %d, %d\n", szIPAddress, pSessionContext->GetUserID(),
		iWID, 
		stGM_Quest.m_CharID,
		stGM_Quest.m_QuestID,
		stGM_Quest.m_FinishCnt,
		stGM_Quest.m_Status);
}
DEFINE_PACKET_END()

// 미션리스트를 가져옵니다.
DEFINE_PACKET_PROC(TOOL_CS_MISSIONLIST)
{
	int				iWID;			// 월드아이디
	int				iCharID;		// PC의 DB키

	GETVALUE(iWID);
	GETVALUE(iCharID);

	GLOBAL_STRING_ID uiErrorID = 0;

	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_MISSIONLIST, uiErrorID);
		return;
	}

	// MissionList를 가져옵니다.
	GM_MISSION stGM_Mission;
	memset(&stGM_Mission, 0, sizeof(GM_MISSION));
	if(!pThis->m_GameDB[iWID-1].GetMissionList(iCharID, &stGM_Mission))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_MISSIONLIST, uiErrorID);
		return;
	}

	int iCnt = 0, iTotalCnt = 0;
	GM_MISSION arrGM_Mission[MAX_MISSION_PERPACKET];
	memset(arrGM_Mission, 0, sizeof(GM_MISSION)*MAX_MISSION_PERPACKET);
	while(pThis->m_GameDB[iWID-1].GetData())
	{
		arrGM_Mission[iCnt++] = stGM_Mission;
		if(MAX_MISSION_PERPACKET <= iCnt)
		{
			// 성공 송신
			uiErrorID = 0;
			CPacketComposer packet(TOOL_SC_MISSIONLIST);
			packet << uiErrorID;
			packet << iCnt;
			for(int i=0; i<iCnt; i++)
			{
				packet.PushBack(&arrGM_Mission[i], sizeof(GM_MISSION));
			}
			SENDPACKET_PLAINTEXT(packet);
			iCnt = 0;
		}
	}

	// 아무것도 없어도 패킷은 보내야합니다.
	if(0 < iCnt || 0 == iTotalCnt)
	{
		// 성공 송신
		uiErrorID = 0;
		CPacketComposer packet(TOOL_SC_MISSIONLIST);
		packet << uiErrorID;
		packet << iCnt;
		for(int i=0; i<iCnt; i++)
		{
			packet.PushBack(&arrGM_Mission[i], sizeof(GM_MISSION));
		}
		SENDPACKET_PLAINTEXT(packet);
	}

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_MISSIONLIST]{%s}[%u] : %d, %d\n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, iCharID);
}
DEFINE_PACKET_END()

// 미션정보를 수정합니다.
DEFINE_PACKET_PROC(TOOL_CS_UPDATE_MISSION)
{
	int iWID;
	GM_MISSION stGM_Mission;

	GETVALUE(iWID);
	GETDATA(&stGM_Mission, sizeof(GM_MISSION));

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_MISSION, uiErrorID);
		return;
	}
	
	if(!pThis->m_GameDB[iWID-1].UPDATE_MISSION(&stGM_Mission))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_MISSION, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_MISSION, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_MISSION]{%s}[%u] : %d, %d, %d, %d, %d, %d\n", szIPAddress, pSessionContext->GetUserID(),
		iWID, 
		stGM_Mission.m_CharID,
		stGM_Mission.m_MissionType,
		stGM_Mission.m_ValueID,
		stGM_Mission.m_FinishValue,
		stGM_Mission.m_CurValue);
}
DEFINE_PACKET_END()

// 미션을 생성합니다.
DEFINE_PACKET_PROC(TOOL_CS_CREATE_MISSION)
{
	int iWID;
	GM_MISSION stGM_Mission;

	GETVALUE(iWID);
	GETDATA(&stGM_Mission, sizeof(GM_MISSION));

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_CREATE_MISSION, uiErrorID);
		return;
	}
	
	if(!pThis->m_GameDB[iWID-1].CREATE_MISSION(&stGM_Mission))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_CREATE_MISSION, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_CREATE_MISSION, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_CREATE_MISSION]{%s}[%u] : %d, %d, %d, %d, %d, %d\n", szIPAddress, pSessionContext->GetUserID(),
		iWID, 
		stGM_Mission.m_CharID,
		stGM_Mission.m_MissionType,
		stGM_Mission.m_ValueID,
		stGM_Mission.m_FinishValue,
		stGM_Mission.m_CurValue);
}
DEFINE_PACKET_END()

// 미션을 삭제합니다.
DEFINE_PACKET_PROC(TOOL_CS_DELETE_MISSION)
{
	int iWID;
	GM_MISSION stGM_Mission;

	GETVALUE(iWID);
	GETDATA(&stGM_Mission, sizeof(GM_MISSION));

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_MISSION, uiErrorID);
		return;
	}
	
	if(!pThis->m_GameDB[iWID-1].DELETE_MISSION(&stGM_Mission))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_MISSION, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_MISSION, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_CREATE_MISSION]{%s}[%u] : %d, %d, %d, %d, %d, %d\n", szIPAddress, pSessionContext->GetUserID(),
		iWID, 
		stGM_Mission.m_CharID,
		stGM_Mission.m_MissionType,
		stGM_Mission.m_ValueID,
		stGM_Mission.m_FinishValue,
		stGM_Mission.m_CurValue);
}
DEFINE_PACKET_END()

// 메일리스트를 가져옵니다.
DEFINE_PACKET_PROC(TOOL_CS_MAILLIST)
{
	int				iWID;			// 월드아이디
	int				iCharID;		// PC의 DB키

	GETVALUE(iWID);
	GETVALUE(iCharID);

	GLOBAL_STRING_ID uiErrorID = 0;

	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_MAILLIST, uiErrorID);
		return;
	}

	// MailList를 가져옵니다.
	GM_MAIL stGM_Mail;
	memset(&stGM_Mail, 0, sizeof(GM_MAIL));
	if(!pThis->m_GameDB[iWID-1].GetMailList(iCharID, &stGM_Mail))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_MAILLIST, uiErrorID);
		return;
	}

	int iCnt = 0, iTotalCnt = 0;
	GM_MAIL arrGM_Mail[MAX_MAIL_PERPACKET];
	memset(arrGM_Mail, 0, sizeof(GM_MAIL)*MAX_MAIL_PERPACKET);
	while(pThis->m_GameDB[iWID-1].GetData())
	{
		arrGM_Mail[iCnt++] = stGM_Mail;
		if(MAX_MAIL_PERPACKET <= iCnt)
		{
			// 성공 송신
			uiErrorID = 0;
			CPacketComposer packet(TOOL_SC_MAILLIST);
			packet << uiErrorID;
			packet << iCnt;
			for(int i=0; i<iCnt; i++)
			{
				packet.PushBack(&arrGM_Mail[i], sizeof(GM_MAIL));
			}
			SENDPACKET_PLAINTEXT(packet);
			iCnt = 0;
		}
		// 2007.07.30 dhpark 아이템과 조인시 아이템이 없어서 널인경우 값이 0으로 초기화가 안되어서 초기화를 추가합니다.
		memset(&stGM_Mail, 0, sizeof(GM_MAIL));
	}

	// 아무것도 없어도 패킷은 보내야합니다.
	if(0 < iCnt || 0 == iTotalCnt)
	{
		// 성공 송신
		uiErrorID = 0;
		CPacketComposer packet(TOOL_SC_MAILLIST);
		packet << uiErrorID;
		packet << iCnt;
		for(int i=0; i<iCnt; i++)
		{
			packet.PushBack(&arrGM_Mail[i], sizeof(GM_MAIL));
		}
		SENDPACKET_PLAINTEXT(packet);
	}

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_MAILLIST]{%s}[%u] : %d, %d\n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, iCharID);
}
DEFINE_PACKET_END()

// 메일을 삭제합니다.
DEFINE_PACKET_PROC(TOOL_CS_DELETE_MAIL)
{
	int iWID;
	GM_MAIL stGM_Mail;

	GETVALUE(iWID);
	GETDATA(&stGM_Mail, sizeof(GM_MAIL));

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_MAIL, uiErrorID);
		return;
	}
	
	if(!pThis->m_GameDB[iWID-1].DELETE_MAIL(&stGM_Mail))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_MAIL, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_MAIL, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_DELETE_MAIL]{%s}[%u] : %d, %I64d, %s, %04d-%02d-%02d %02d:%02d:%02d, %04d-%02d-%02d %02d:%02d:%02d, %04d-%02d-%02d %02d:%02d:%02d, %04d-%02d-%02d %02d:%02d:%02d, %s, %s, %s, %I64d, %I64d, %d, %d, %d, %d, %d \
		, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %04d-%02d-%02d %02d:%02d:%02d, %d \n", szIPAddress, pSessionContext->GetUserID(),
		iWID, 
		stGM_Mail.m_MailID,
		stGM_Mail.m_Receiver,
		stGM_Mail.m_SendTime.year,
		stGM_Mail.m_SendTime.month,
		stGM_Mail.m_SendTime.day,
		stGM_Mail.m_SendTime.hour,
		stGM_Mail.m_SendTime.minute,
		stGM_Mail.m_SendTime.second,
		stGM_Mail.m_DeliveryTime.year,
		stGM_Mail.m_DeliveryTime.month,
		stGM_Mail.m_DeliveryTime.day,
		stGM_Mail.m_DeliveryTime.hour,
		stGM_Mail.m_DeliveryTime.minute,
		stGM_Mail.m_DeliveryTime.second,
		stGM_Mail.m_VerifyTime.year,
		stGM_Mail.m_VerifyTime.month,
		stGM_Mail.m_VerifyTime.day,
		stGM_Mail.m_VerifyTime.hour,
		stGM_Mail.m_VerifyTime.minute,
		stGM_Mail.m_VerifyTime.second,
		stGM_Mail.m_ExpireTime.year,
		stGM_Mail.m_ExpireTime.month,
		stGM_Mail.m_ExpireTime.day,
		stGM_Mail.m_ExpireTime.hour,
		stGM_Mail.m_ExpireTime.minute,
		stGM_Mail.m_ExpireTime.second,
		stGM_Mail.m_Sender,
		stGM_Mail.m_Subject,
		stGM_Mail.m_Memo,
		stGM_Mail.m_Ely,
		stGM_Mail.m_ItemNo,
		stGM_Mail.m_SenderUserID,
		stGM_Mail.m_SenderCharID,
		stGM_Mail.m_ReceiverUserID,
		stGM_Mail.m_ReceiverCharID,
		stGM_Mail.m_ReadFlag,
		stGM_Mail.m_UID,
		stGM_Mail.m_CharID,
		stGM_Mail.m_ContainerType,
		stGM_Mail.m_ContainerSlot,
		stGM_Mail.m_TypeID,
		stGM_Mail.m_Cnt,
		stGM_Mail.m_Rare,
		stGM_Mail.m_OptType1,
		stGM_Mail.m_OptVal1,
		stGM_Mail.m_OptType2,
		stGM_Mail.m_OptVal2,
		stGM_Mail.m_OptType3,
		stGM_Mail.m_OptVal3,
		stGM_Mail.m_OptType4,
		stGM_Mail.m_OptVal4,
		stGM_Mail.m_OptType5,
		stGM_Mail.m_OptVal5,
		stGM_Mail.m_OptPoint,
		stGM_Mail.m_BackPrice,
		stGM_Mail.m_IsCash,
		stGM_Mail.m_TimeType,
		stGM_Mail.m_StartTime.year,
		stGM_Mail.m_StartTime.month,
		stGM_Mail.m_StartTime.day,
		stGM_Mail.m_StartTime.hour,
		stGM_Mail.m_StartTime.minute,
		stGM_Mail.m_StartTime.second,
		stGM_Mail.m_LifeTime);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TOOL_CS_UPDATE_MAIL)
{
	int iWID;
	GM_MAIL stGM_Mail;

	GETVALUE(iWID);
	GETDATA(&stGM_Mail, sizeof(GM_MAIL));

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_MAIL, uiErrorID);
		return;
	}

	if(!pThis->m_GameDB[iWID-1].UPDATE_MAIL(&stGM_Mail))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_MAIL, uiErrorID);
		return;
	}	

	// MailList를 가져옵니다.
	GM_MAIL stGM_Mail1;
	memset(&stGM_Mail1, 0, sizeof(GM_MAIL));
	if(!pThis->m_GameDB[iWID-1].GetMailList(stGM_Mail.m_ReceiverCharID, &stGM_Mail1))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_MAILLIST, uiErrorID);
		return;
	}

	int iCnt = 0, iTotalCnt = 0;
	GM_MAIL arrGM_Mail[MAX_MAIL_PERPACKET];
	memset(arrGM_Mail, 0, sizeof(GM_MAIL)*MAX_MAIL_PERPACKET);
	while(pThis->m_GameDB[iWID-1].GetData())
	{
		arrGM_Mail[iCnt++] = stGM_Mail1;
		if(MAX_MAIL_PERPACKET <= iCnt)
		{
			// 성공 송신
			uiErrorID = 0;
			CPacketComposer packet(TOOL_SC_UPDATE_MAIL);
			packet << uiErrorID;
			packet << iCnt;
			for(int i=0; i<iCnt; i++)
			{
				packet.PushBack(&arrGM_Mail[i], sizeof(GM_MAIL));
			}
			SENDPACKET_PLAINTEXT(packet);
			iCnt = 0;
		}
		// 2007.07.30 dhpark 아이템과 조인시 아이템이 없어서 널인경우 값이 0으로 초기화가 안되어서 초기화를 추가합니다.
		memset(&stGM_Mail1, 0, sizeof(GM_MAIL));
	}

	// 아무것도 없어도 패킷은 보내야합니다.
	if(0 < iCnt || 0 == iTotalCnt)
	{
		// 성공 송신
		uiErrorID = 0;
		CPacketComposer packet(TOOL_SC_UPDATE_MAIL);
		packet << uiErrorID;
		packet << iCnt;
		for(int i=0; i<iCnt; i++)
		{
			packet.PushBack(&arrGM_Mail[i], sizeof(GM_MAIL));
		}
		SENDPACKET_PLAINTEXT(packet);
	}

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_MAIL]{%s}[%u] : %d, %d\n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, stGM_Mail.m_ReceiverCharID );

}
DEFINE_PACKET_END()

// 선물꾸러미리스트를 가져옵니다.
DEFINE_PACKET_PROC(TOOL_CS_GIFTLIST)
{
	int		iWID;			// 월드아이디
	TCHAR	szAccountName[MAX_LEN_ID_DB+1];

	GETVALUE(iWID);
	GETDATA(szAccountName, MAX_LEN_ID_DB+1);

	GLOBAL_STRING_ID uiErrorID = 0;

	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_GIFTLIST, uiErrorID);
		return;
	}

	// GiftList를 가져옵니다.
	GM_GIFT stGM_Gift;
	memset(&stGM_Gift, 0, sizeof(GM_GIFT));
	if(!pThis->m_AccountDB.GetGiftList(szAccountName, &stGM_Gift))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_GIFTLIST, uiErrorID);
		return;
	}

	int iCnt = 0, iTotalCnt = 0;
	GM_GIFT arrGM_Gift[MAX_GIFT_PERPACKET];
	memset(arrGM_Gift, 0, sizeof(GM_GIFT)*MAX_GIFT_PERPACKET);
	while(pThis->m_AccountDB.GetData())
	{
		arrGM_Gift[iCnt++] = stGM_Gift;
		if(MAX_GIFT_PERPACKET <= iCnt)
		{
			// 성공 송신
			uiErrorID = 0;
			CPacketComposer packet(TOOL_SC_GIFTLIST);
			packet << uiErrorID;
			packet << iCnt;
			for(int i=0; i<iCnt; i++)
			{
				packet.PushBack(&arrGM_Gift[i], sizeof(GM_GIFT));
			}
			SENDPACKET_PLAINTEXT(packet);
			iCnt = 0;
		}
	}

	// 아무것도 없어도 패킷은 보내야합니다.
	if(0 < iCnt || 0 == iTotalCnt)
	{
		// 성공 송신
		uiErrorID = 0;
		CPacketComposer packet(TOOL_SC_GIFTLIST);
		packet << uiErrorID;
		packet << iCnt;
		for(int i=0; i<iCnt; i++)
		{
			packet.PushBack(&arrGM_Gift[i], sizeof(GM_GIFT));
		}
		SENDPACKET_PLAINTEXT(packet);
	}

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_GIFTLIST]{%s}[%u] : %d, %s\n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, szAccountName);
}
DEFINE_PACKET_END()

// 이펙트리스트를 가져옵니다.
DEFINE_PACKET_PROC(TOOL_CS_EFFECTLIST)
{
	int				iWID;			// 월드아이디
	int				iCharID;		// PC의 DB키

	GETVALUE(iWID);
	GETVALUE(iCharID);

	GLOBAL_STRING_ID uiErrorID = 0;

	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_EFFECTLIST, uiErrorID);
		return;
	}

	// EffectList를 가져옵니다.
	GM_EFFECT stGM_Effect;
	memset(&stGM_Effect, 0, sizeof(GM_EFFECT));
	if(!pThis->m_GameDB[iWID-1].GetEffectList(iCharID, &stGM_Effect))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_EFFECTLIST, uiErrorID);
		return;
	}

	int iCnt = 0, iTotalCnt = 0;
	GM_EFFECT arrGM_Effect[MAX_EFFECT_PERPACKET];
	memset(arrGM_Effect, 0, sizeof(GM_EFFECT)*MAX_EFFECT_PERPACKET);
	while(pThis->m_GameDB[iWID-1].GetData())
	{
		arrGM_Effect[iCnt++] = stGM_Effect;
		if(MAX_EFFECT_PERPACKET <= iCnt)
		{
			// 성공 송신
			uiErrorID = 0;
			CPacketComposer packet(TOOL_SC_EFFECTLIST);
			packet << uiErrorID;
			packet << iCnt;
			for(int i=0; i<iCnt; i++)
			{
				packet.PushBack(&arrGM_Effect[i], sizeof(GM_EFFECT));
			}
			SENDPACKET_PLAINTEXT(packet);
			iCnt = 0;
		}
	}

	// 아무것도 없어도 패킷은 보내야합니다.
	if(0 < iCnt || 0 == iTotalCnt)
	{
		// 성공 송신
		uiErrorID = 0;
		CPacketComposer packet(TOOL_SC_EFFECTLIST);
		packet << uiErrorID;
		packet << iCnt;
		for(int i=0; i<iCnt; i++)
		{
			packet.PushBack(&arrGM_Effect[i], sizeof(GM_EFFECT));
		}
		SENDPACKET_PLAINTEXT(packet);
	}

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_EFFECTLIST]{%s}[%u] : %d, %d\n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, iCharID);
}
DEFINE_PACKET_END()

// 이펙트을 삭제합니다.
DEFINE_PACKET_PROC(TOOL_CS_DELETE_EFFECT)
{
	int iWID;
	GM_EFFECT stGM_Effect;

	GETVALUE(iWID);
	GETDATA(&stGM_Effect, sizeof(GM_EFFECT));

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_EFFECT, uiErrorID);
		return;
	}
	
	if(!pThis->m_GameDB[iWID-1].DELETE_EFFECT(&stGM_Effect))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_EFFECT, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_EFFECT, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_DELETE_EFFECT]{%s}[%u] : %d, %d, %d, %d, %d, %d \n", szIPAddress, pSessionContext->GetUserID(),
		iWID, 
		stGM_Effect.m_CharID,
		stGM_Effect.m_EffectID,
		stGM_Effect.m_RemainTime,		// 1/10초 단위 ex) 1000 ==> 100초 남았다는 뜻
		stGM_Effect.m_EffectLv,
		stGM_Effect.m_EffectValue);		// 2006.08.09 현재 사용되지 않는 필드
}
DEFINE_PACKET_END()

// 타이틀리스트를 가져옵니다.
DEFINE_PACKET_PROC(TOOL_CS_TITLELIST)
{
	int				iWID;			// 월드아이디
	int				iCharID;		// PC의 DB키

	GETVALUE(iWID);
	GETVALUE(iCharID);

	GLOBAL_STRING_ID uiErrorID = 0;

	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_TITLELIST, uiErrorID);
		return;
	}

	// TitleList를 가져옵니다.
	GM_TITLE stGM_Title;
	memset(&stGM_Title, 0, sizeof(GM_TITLE));
	if(!pThis->m_GameDB[iWID-1].GetTitleList(iCharID, &stGM_Title))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_TITLELIST, uiErrorID);
		return;
	}

	int iCnt = 0, iTotalCnt = 0;
	GM_TITLE arrGM_Title[MAX_TITLE_PERPACKET];
	memset(arrGM_Title, 0, sizeof(GM_TITLE)*MAX_TITLE_PERPACKET);
	while(pThis->m_GameDB[iWID-1].GetData())
	{
		arrGM_Title[iCnt++] = stGM_Title;
		if(MAX_TITLE_PERPACKET <= iCnt)
		{
			// 성공 송신
			uiErrorID = 0;
			CPacketComposer packet(TOOL_SC_TITLELIST);
			packet << uiErrorID;
			packet << iCnt;
			for(int i=0; i<iCnt; i++)
			{
				packet.PushBack(&arrGM_Title[i], sizeof(GM_TITLE));
			}
			SENDPACKET_PLAINTEXT(packet);
			iCnt = 0;
		}
	}

	// 아무것도 없어도 패킷은 보내야합니다.
	if(0 < iCnt || 0 == iTotalCnt)
	{
		// 성공 송신
		uiErrorID = 0;
		CPacketComposer packet(TOOL_SC_TITLELIST);
		packet << uiErrorID;
		packet << iCnt;
		for(int i=0; i<iCnt; i++)
		{
			packet.PushBack(&arrGM_Title[i], sizeof(GM_TITLE));
		}
		SENDPACKET_PLAINTEXT(packet);
	}

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_TITLELIST]{%s}[%u] : %d, %d\n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, iCharID);
}
DEFINE_PACKET_END()

// 타이틀을 생성합니다.
DEFINE_PACKET_PROC(TOOL_CS_CREATE_TITLE)
{
	int iWID;
	GM_TITLE stGM_Title;

	GETVALUE(iWID);
	GETDATA(&stGM_Title, sizeof(GM_TITLE));

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_CREATE_TITLE, uiErrorID);
		return;
	}
	
	if(!pThis->m_GameDB[iWID-1].CREATE_TITLE(&stGM_Title))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_CREATE_TITLE, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_CREATE_TITLE, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_CREATE_TITLE]{%s}[%u] : %d, %d, %d, %04d-%02d-%02d %02d:%02d:%02d \n", szIPAddress, pSessionContext->GetUserID(),
		iWID, 
		stGM_Title.m_CharID,
		stGM_Title.m_TitleID,
		stGM_Title.m_CreatedTime.year,
		stGM_Title.m_CreatedTime.month,
		stGM_Title.m_CreatedTime.day,
		stGM_Title.m_CreatedTime.hour,
		stGM_Title.m_CreatedTime.minute,
		stGM_Title.m_CreatedTime.second);
}
DEFINE_PACKET_END()

// 타이틀을 삭제합니다.
DEFINE_PACKET_PROC(TOOL_CS_DELETE_TITLE)
{
	int iWID;
	GM_TITLE stGM_Title;

	GETVALUE(iWID);
	GETDATA(&stGM_Title, sizeof(GM_TITLE));

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_TITLE, uiErrorID);
		return;
	}
	
	if(!pThis->m_GameDB[iWID-1].DELETE_TITLE(&stGM_Title))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_TITLE, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_TITLE, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_CREATE_TITLE]{%s}[%u] : %d, %d, %d, %04d-%02d-%02d %02d:%02d:%02d \n", szIPAddress, pSessionContext->GetUserID(),
		iWID, 
		stGM_Title.m_CharID,
		stGM_Title.m_TitleID,
		stGM_Title.m_CreatedTime.year,
		stGM_Title.m_CreatedTime.month,
		stGM_Title.m_CreatedTime.day,
		stGM_Title.m_CreatedTime.hour,
		stGM_Title.m_CreatedTime.minute,
		stGM_Title.m_CreatedTime.second);
}
DEFINE_PACKET_END()

// PC의 타이틀아이디를 수정합니다.
DEFINE_PACKET_PROC(TOOL_CS_UPDATE_PC_TITLEID)
{
	int iWID;
	int iCharID;
	int iTitleID;

	GETVALUE(iWID);
	GETVALUE(iCharID);
	GETVALUE(iTitleID);

	GLOBAL_STRING_ID uiErrorID = 0;
	
	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_PC_TITLEID, uiErrorID);
		return;
	}
	
	if(!pThis->m_GameDB[iWID-1].UPDATE_PC_TITLEID(iCharID, iTitleID))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_PC_TITLEID, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_PC_TITLEID, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_PC_TITLEID]{%s}[%u] : %d, %d, %d\n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, iCharID, iTitleID);
}
DEFINE_PACKET_END()

// 웨이포인트리스트를 가져옵니다.
DEFINE_PACKET_PROC(TOOL_CS_WAYPOINTLIST)
{
	int				iWID;			// 월드아이디
	int				iCharID;		// PC의 DB키

	GETVALUE(iWID);
	GETVALUE(iCharID);

	GLOBAL_STRING_ID uiErrorID = 0;

	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_WAYPOINTLIST, uiErrorID);
		return;
	}

	// WayPointList를 가져옵니다.
	GM_WAYPOINT stGM_WayPoint;
	memset(&stGM_WayPoint, 0, sizeof(GM_WAYPOINT));
	if(!pThis->m_GameDB[iWID-1].GetWayPointList(iCharID, &stGM_WayPoint))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_WAYPOINTLIST, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	CPacketComposer packet(TOOL_SC_WAYPOINTLIST);
	packet << uiErrorID;
	packet.PushBack(&stGM_WayPoint, sizeof(GM_WAYPOINT));
	SENDPACKET_PLAINTEXT(packet);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_WAYPOINTLIST]{%s}[%u] : %d, %d\n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, iCharID);
}
DEFINE_PACKET_END()


// 웨이포인트 저장 기능 업데이트합니다
DEFINE_PACKET_PROC(TOOL_CS_WAYPOINTSAVE)
{
	int				iWID;			// 월드아이디
	//int				iCharID;		// PC의 DB키
	//int				iWayPointGroup;	// WayPoint Group
	//int				iWayPointValue; //WayPoint update value
	GM_WAYPOINT		stGM_WayPoint;

	GETVALUE(iWID);
	GETDATA(&stGM_WayPoint, sizeof(GM_WAYPOINT));
	//GETVALUE(iCharID);
	//GETVALUE(iWayPointGroup);
	//GETVALUE(iWayPointValue);

	GLOBAL_STRING_ID uiErrorID = 0;

	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_WAYPOINTSAVE, uiErrorID);
		return;
	}

	if(!pThis->m_GameDB[iWID-1].UPDATE_WAYPOINT_SAVE (&stGM_WayPoint/*iCharID, iWayPointGroup, iWayPointValue*/))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_WAYPOINTSAVE, uiErrorID);
		return;
	}

	// WayPointList를 가져옵니다.
	GM_WAYPOINT stGM_WayPoint1;
	memset(&stGM_WayPoint1, 0, sizeof(GM_WAYPOINT));
	if(!pThis->m_GameDB[iWID-1].GetWayPointList(stGM_WayPoint.m_CharID, &stGM_WayPoint1))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_WAYPOINTSAVE, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	CPacketComposer packet(TOOL_SC_WAYPOINTSAVE);
	packet << uiErrorID;
	packet.PushBack(&stGM_WayPoint1, sizeof(GM_WAYPOINT));
	SENDPACKET_PLAINTEXT(packet);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_WAYPOINTSAVE]{%s}[%u] : %d, %d\n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, stGM_WayPoint.m_CharID);
}
DEFINE_PACKET_END()




// GM계정리스트를 가져옵니다.
DEFINE_PACKET_PROC(TOOL_CS_ACCOUNTLIST)
{
	GLOBAL_STRING_ID uiErrorID = 0;

	GM_ACCOUNT stGM_Account;
	memset(&stGM_Account, 0, sizeof(GM_ACCOUNT));

	if(!pThis->m_AccountDB.GetGMList(&stGM_Account))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_ACCOUNTLIST, uiErrorID);
		return;
	}

	int iCnt = 0, iTotalCnt = 0;
	GM_ACCOUNT arrGM_Account[MAX_ACCOUNT_PERPACKET];
	memset(arrGM_Account, 0, sizeof(GM_ACCOUNT)*MAX_ACCOUNT_PERPACKET);
	while(pThis->m_AccountDB.GetData())
	{
		arrGM_Account[iCnt++] = stGM_Account;
		if(MAX_ACCOUNT_PERPACKET <= iCnt)
		{
			// 성공 송신
			uiErrorID = 0;
			CPacketComposer packet(TOOL_SC_ACCOUNTLIST);
			packet << uiErrorID;
			packet << iCnt;
			for(int i=0; i<iCnt; i++)
			{
				packet.PushBack(&arrGM_Account[i], sizeof(GM_ACCOUNT));
			}
			SENDPACKET_PLAINTEXT(packet);
			iCnt = 0;
		}
	}

	// 아무것도 없어도 패킷은 보내야합니다.
	if(0 < iCnt || 0 == iTotalCnt)
	{
		// 성공 송신
		uiErrorID = 0;
		CPacketComposer packet(TOOL_SC_ACCOUNTLIST);
		packet << uiErrorID;
		packet << iCnt;
		for(int i=0; i<iCnt; i++)
		{
			packet.PushBack(&arrGM_Account[i], sizeof(GM_ACCOUNT));
		}
		SENDPACKET_PLAINTEXT(packet);
	}

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_ACCOUNTLIST]{%s}[%u] : \n", szIPAddress, pSessionContext->GetUserID());
}
DEFINE_PACKET_END()

// GM계정정보를 수정합니다.
DEFINE_PACKET_PROC(TOOL_CS_UPDATE_ACCOUNT)
{
	GM_ACCOUNT stGM_Account;

	GETDATA(&stGM_Account, sizeof(GM_ACCOUNT));

	GLOBAL_STRING_ID uiErrorID = 0;
	
	if(!pThis->m_AccountDB.UPDATE_ACCOUNT(stGM_Account.m_GMNum, &stGM_Account))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_ACCOUNT, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_ACCOUNT, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_ACCOUNT]{%s}[%u] : %d, %s, %d, %s \n", szIPAddress, pSessionContext->GetUserID(),
		stGM_Account.m_GMNum,
		stGM_Account.m_GMID,
		stGM_Account.m_GMPermit,
		stGM_Account.m_GMName);
}
DEFINE_PACKET_END()

// GM계정을 생성합니다.
DEFINE_PACKET_PROC(TOOL_CS_CREATE_ACCOUNT)
{
	GM_ACCOUNT stGM_Account;

	GETDATA(&stGM_Account, sizeof(GM_ACCOUNT));

	GLOBAL_STRING_ID uiErrorID = 0;
	
	if(!pThis->m_AccountDB.CREATE_ACCOUNT(&stGM_Account))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_CREATE_ACCOUNT, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	CPacketComposer packet(TOOL_SC_CREATE_ACCOUNT);
	packet << uiErrorID;
	packet << stGM_Account.m_GMNum;
	SENDPACKET_PLAINTEXT(packet);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_CREATE_ACCOUNT]{%s}[%u] : %d, %s, %d, %s \n", szIPAddress, pSessionContext->GetUserID(),
		stGM_Account.m_GMNum,
		stGM_Account.m_GMID,
		stGM_Account.m_GMPermit,
		stGM_Account.m_GMName);
}
DEFINE_PACKET_END()


// 로그인
DEFINE_PACKET_PROC(TOOL_CS_LOGIN2)
{
	// 2007.02.27 dhpark 사용하지 않는 패킷입니다.
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_LOGIN2]{%s}[%u] : *** Old Version !!! \n", szIPAddress, pSessionContext->GetUserID());
}
DEFINE_PACKET_END()

// 게임서버내의 캐쉬샵 기능
DEFINE_PACKET_PROC(TOOL_CS_CASHSHOP)
{
	UINT16 worldID = 0;				// 0(all)
	UINT16 serverID = 0;			// 0(all)
	UINT8 optionFlags = 0;			// 0: 캐쉬샵닫기 1: 캐쉬샵 버전 업데이트 2: 캐쉬샵열기 3:추천상품닫기 4:추천상품 버전업데이트 5:추천상품열기

	GETVALUE(worldID);
	GETVALUE(serverID);
	GETVALUE(optionFlags);

	if(g_Connector2MS.IsConnected()) // AS 서버가 살아있는지 체크
	{
		// 송신
		CPacketComposer packet(TOOL_TA_CASHSHOP);
		packet << pSessionContext->GetSessionID();
		packet << worldID;
		packet << serverID;
		packet << optionFlags;
		g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
	}
	else
	{
		UINT8 iResult = 0; //error= 0, 1:success 

		CPacketComposer packet(TOOL_SC_CASHSHOP);
		packet << worldID;
		packet << serverID;
		packet << optionFlags;
		packet << iResult; /* 미결 : 캐쉬샵 */
		SENDPACKET_PLAINTEXT(packet);
	}

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_CASHSHOP] : %d, %d, %d\n", 
		worldID, serverID,  optionFlags);
}
DEFINE_PACKET_END()


// 20071113 mijin ability
DEFINE_PACKET_PROC(TOOL_CS_MIXINFO)
{
	int iWID;
	int iCharID;
	UINT32 iMixLv = 0;
	UINT32 iMixExp = 0;

	GETVALUE(iWID);
	GETVALUE(iCharID);

	GLOBAL_STRING_ID uiErrorID = 0;

	if(!pThis->m_GameDB[iWID-1].GetMixInfo(iCharID, iMixLv, iMixExp))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_MIXINFO, uiErrorID);
		return;
	}

	CPacketComposer packet(TOOL_SC_MIXINFO);
	packet << uiErrorID;
	packet << iMixLv;
	packet << iMixExp;
	SENDPACKET_PLAINTEXT(packet);


	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_MIXINFO] : %d, %d\n", 
		iMixLv, iMixExp);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TOOL_CS_MIXINFO_UPDATE)
{
	int iWID;
	int iCharID;
	UINT32 iMixLv = 0;
	UINT32 iMixExp = 0;

	GETVALUE(iWID);
	GETVALUE(iCharID);
	GETVALUE(iMixLv);
	GETVALUE(iMixExp);

	GLOBAL_STRING_ID uiErrorID = 0;

	if(!pThis->m_GameDB[iWID-1].UPDATE_MIXINFO (iCharID, iMixLv, iMixExp))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_MIXINFO_UPDATE, uiErrorID);
		return;
	}

	CPacketComposer packet(TOOL_SC_MIXINFO_UPDATE);
	packet << uiErrorID;
	SENDPACKET_PLAINTEXT(packet);


	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_MIXINFO_UPDATE] : %d, %d\n", 
		iMixLv, iMixExp);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TOOL_CS_PVPINFO)
{
	int iWID;
	int iCharID;
	UINT32 iPVPLv = 0;
	INT64 iPVPGlory = 0;
	UINT32 iPVPPoint = 0;

	GETVALUE(iWID);
	GETVALUE(iCharID);

	GLOBAL_STRING_ID uiErrorID = 0;

	if(!pThis->m_GameDB[iWID-1].GetPVPInfo(iCharID, iPVPLv, iPVPGlory, iPVPPoint))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_PVPINFO, uiErrorID);
		return;
	}

	CPacketComposer packet(TOOL_SC_PVPINFO);
	packet << uiErrorID;
	packet << iPVPLv;
	packet << iPVPGlory;
	packet << iPVPPoint;
	SENDPACKET_PLAINTEXT(packet);


	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_PVPINFO] : %d, %d, %d\n", 
		iPVPLv, iPVPGlory, iPVPPoint);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TOOL_CS_PVPINFO_UPDATE)
{
	int iWID;
	int iCharID;
	UINT32 iPVPLv = 0;
	INT64 iPVPGlory = 0;
	UINT32 iPVPPoint = 0;

	GETVALUE(iWID);
	GETVALUE(iCharID);
	GETVALUE(iPVPLv);
	GETVALUE(iPVPGlory);
	GETVALUE(iPVPPoint);

	GLOBAL_STRING_ID uiErrorID = 0;

	if(!pThis->m_GameDB[iWID-1].UPDATE_PVPINFO (iCharID, iPVPLv, iPVPGlory, iPVPPoint))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_PVPINFO_UPDATE, uiErrorID);
		return;
	}

	CPacketComposer packet(TOOL_SC_PVPINFO_UPDATE);
	packet << uiErrorID;
	SENDPACKET_PLAINTEXT(packet);


	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_PVPINFO_UPDATE] : %d, %d\n", 
		iPVPLv, iPVPGlory, iPVPPoint);
}
DEFINE_PACKET_END()


// 20071116 mjson 강제이벤트 리스트를 가져옵니다.
DEFINE_PACKET_PROC(TOOL_CS_EVENTLIST)
{
	int				iWID;			// 월드아이디
	int				iCharID;		// PC의 DB키

	GETVALUE(iWID);
	GETVALUE(iCharID);

	GLOBAL_STRING_ID uiErrorID = 0;

	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_EVENTLIST, uiErrorID);
		return;
	}

	// 강제이벤트 리스트를 가져옵니다.
	GM_EVENT stGM_Event;
	memset(&stGM_Event, 0, sizeof(GM_EVENT));
	if(!pThis->m_GameDB[iWID-1].GetEventList(iCharID, &stGM_Event))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_EVENTLIST, uiErrorID);
		return;
	}

	Log_Tool("[TOOL_CS_EVENTLIST] : %d, %d, %d\n", stGM_Event.m_CharID, stGM_Event.m_Event1, stGM_Event.m_Event2);

	// 성공 송신
	uiErrorID = 0;
	CPacketComposer packet(TOOL_SC_EVENTLIST);
	packet << uiErrorID;
	packet.PushBack(&stGM_Event, sizeof(GM_EVENT));
	SENDPACKET_PLAINTEXT(packet);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_EVENTLIST]{%s}[%u] : %d, %d\n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, iCharID);
}
DEFINE_PACKET_END()

// 강제이벤트 체크 기능 업데이트합니다
DEFINE_PACKET_PROC(TOOL_CS_EVENTCHECK)
{
	int				iWID;			// 월드아이디
	GM_EVENT		stGM_Event;

	GETVALUE(iWID);
	GETDATA(&stGM_Event, sizeof(GM_EVENT));

	GLOBAL_STRING_ID uiErrorID = 0;

	// WID 검사 (1 ~ MAX_WORLDS)
	if(1 > iWID || MAX_WORLDS < iWID)
	{
		// 실패 송신
		uiErrorID = 8000007; // WorldID Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_EVENTCHECK, uiErrorID);
		return;
	}

	if(!pThis->m_GameDB[iWID-1].UPDATE_EVENT_CHECK (&stGM_Event/*iCharID, iEventGroup, iEventValue*/))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_EVENTCHECK, uiErrorID);
		return;
	}

	// 강제이벤트 리스트를 가져옵니다.
	GM_EVENT stGM_Event1;
	memset(&stGM_Event1, 0, sizeof(GM_EVENT));
	if(!pThis->m_GameDB[iWID-1].GetEventList(stGM_Event.m_CharID, &stGM_Event1))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_EVENTCHECK, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	CPacketComposer packet(TOOL_SC_EVENTCHECK);
	packet << uiErrorID;
	packet.PushBack(&stGM_Event1, sizeof(GM_EVENT));
	SENDPACKET_PLAINTEXT(packet);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_EVENTCHECK]{%s}[%u] : %d, %d\n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, stGM_Event.m_CharID);
}
DEFINE_PACKET_END()

