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


#define ISVALID_WORLDID(WID,PACKETID)	if(1 > WID || MAX_WORLDS < WID){SendPacket_S2C_Result(pSessionContext, PACKETID, 8000007); return;}


// 길드정보를 가져옵니다.
DEFINE_PACKET_PROC(TOOL_CS_GUILD)
{
	GLOBAL_STRING_ID uiErrorID = 0;

	UINT32		iWID = 0;			// 월드아이디
	TCHAR		szCharName[MAX_LEN_NAME_DB+1];	// 캐릭터명

	GETVALUE(iWID);
	GETDATA(szCharName, MAX_LEN_NAME_DB+1);
	szCharName[MAX_LEN_NAME_DB] = 0;

	ISVALID_WORLDID(iWID,TOOL_CS_GUILD);

	// Guild를 가져옵니다.
	GM_GUILD stGM_Guild = {0,};

	if(!pThis->m_GameDB[iWID-1].GetGuild(szCharName, &stGM_Guild))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_GUILD, uiErrorID);
		return;
	}

	CPacketComposer packet(TOOL_SC_GUILD);
	packet << uiErrorID;
	packet.PushBack(&stGM_Guild, sizeof(GM_GUILD));
	SENDPACKET_PLAINTEXT(packet);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_GUILD]{%s}[%u] : %d, %s \n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, szCharName);
}
DEFINE_PACKET_END()

// 길드를 삭제합니다.
DEFINE_PACKET_PROC(TOOL_CS_DELETE_GUILD)
{
	UINT32 iWID;
	UINT32	iGNum;

	GETVALUE(iWID);
	GETVALUE(iGNum);

	GLOBAL_STRING_ID uiErrorID = 0;

	ISVALID_WORLDID(iWID,TOOL_SC_DELETE_GUILD);

	if(!pThis->m_GameDB[iWID-1].DELETE_GUILD(iGNum))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_GUILD, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_GUILD, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_CREATE_GUILD]{%s}[%u] : %d, %d, %d, %04d-%02d-%02d %02d:%02d:%02d \n", szIPAddress, pSessionContext->GetUserID(),
		iWID, iGNum);
}
DEFINE_PACKET_END()

// 길드정보중 길드명을 수정합니다.
DEFINE_PACKET_PROC(TOOL_CS_UPDATE_GUILD_GNAME)
{
	UINT32 iWID = 0;
	UINT32 iGNum = 0;
	DECLARE_VAR(TCHAR,szGName,GUILD_MAX_NAME);

	GETVALUE(iWID);
	GETVALUE(iGNum);
	GETDATA(szGName, GUILD_MAX_NAME+1);
	szGName[GUILD_MAX_NAME] = 0;

	GLOBAL_STRING_ID uiErrorID = 0;

	ISVALID_WORLDID(iWID,TOOL_SC_UPDATE_GUILD_GNAME);

	if(!pThis->m_GameDB[iWID-1].UPDATE_GUILD_GNAME(iGNum, szGName))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_GUILD_GNAME, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_GUILD_GNAME, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_GUILD_GNAME]{%s}[%u] : %d, %d, %s \n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, iGNum, szGName);
}
DEFINE_PACKET_END()

// 길드정보중 길드슬로건을 수정합니다.
DEFINE_PACKET_PROC(TOOL_CS_UPDATE_GUILD_GSLOGAN)
{
	UINT32 iWID = 0;
	UINT32 iGNum = 0;
	DECLARE_VAR(TCHAR,szGSlogan,GUILD_MAX_SLOGAN);

	GETVALUE(iWID);
	GETVALUE(iGNum);
	GETDATA(szGSlogan, GUILD_MAX_SLOGAN+1);
	szGSlogan[GUILD_MAX_SLOGAN] = 0;

	GLOBAL_STRING_ID uiErrorID = 0;

	ISVALID_WORLDID(iWID,TOOL_SC_UPDATE_GUILD_GSLOGAN);

	if(!pThis->m_GameDB[iWID-1].UPDATE_GUILD_GSLOGAN(iGNum, szGSlogan))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_GUILD_GSLOGAN, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_GUILD_GSLOGAN, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_GUILD_GSLOGAN]{%s}[%u] : %d, %d, %s \n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, iGNum, szGSlogan);
}
DEFINE_PACKET_END()

// 길드정보중 묘목아이디를 수정합니다.
DEFINE_PACKET_PROC(TOOL_CS_UPDATE_GUILD_CROPID)
{
	UINT32 iWID;
	UINT32 iGNum;
	UINT32 iCropID;

	GETVALUE(iWID);
	GETVALUE(iGNum);
	GETVALUE(iCropID);

	GLOBAL_STRING_ID uiErrorID = 0;

	ISVALID_WORLDID(iWID,TOOL_SC_UPDATE_GUILD_CROPID);

	if(!pThis->m_GameDB[iWID-1].UPDATE_GUILD_CROPID(iGNum, iCropID))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_GUILD_CROPID, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_GUILD_CROPID, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_GUILD_CROPID]{%s}[%u] : %d, %d, %d \n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, iGNum, iCropID);
}
DEFINE_PACKET_END()

// 길드정보중 묘목성장완료까지 남은시간을 수정합니다.
DEFINE_PACKET_PROC(TOOL_CS_UPDATE_GUILD_REMAINTIME)
{
	UINT32 iWID;
	UINT32 iGNum;
	UINT32 iRemainTime;

	GETVALUE(iWID);
	GETVALUE(iGNum);
	GETVALUE(iRemainTime);

	GLOBAL_STRING_ID uiErrorID = 0;

	ISVALID_WORLDID(iWID,TOOL_SC_UPDATE_GUILD_REMAINTIME);

	if(!pThis->m_GameDB[iWID-1].UPDATE_GUILD_REMAINTIME(iGNum, iRemainTime))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_GUILD_REMAINTIME, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_GUILD_REMAINTIME, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_GUILD_REMAINTIME]{%s}[%u] : %d, %d, %d \n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, iGNum, iRemainTime);
}
DEFINE_PACKET_END()

// 길드정보중 투여된 비료시간을 수정합니다.
DEFINE_PACKET_PROC(TOOL_CS_UPDATE_GUILD_NOURISHTIME)
{
	UINT32 iWID;
	UINT32 iGNum;
	UINT32 iNourishTime;

	GETVALUE(iWID);
	GETVALUE(iGNum);
	GETVALUE(iNourishTime);

	GLOBAL_STRING_ID uiErrorID = 0;

	ISVALID_WORLDID(iWID,TOOL_SC_UPDATE_GUILD_NOURISHTIME);

	if(!pThis->m_GameDB[iWID-1].UPDATE_GUILD_NOURISHTIME(iGNum, iNourishTime))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_GUILD_NOURISHTIME, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_GUILD_NOURISHTIME, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_GUILD_NOURISHTIME]{%s}[%u] : %d, %d, %d \n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, iGNum, iNourishTime);
}
DEFINE_PACKET_END()

// 길드정보중 비료투여된 시작시간을 수정합니다.
DEFINE_PACKET_PROC(TOOL_CS_UPDATE_GUILD_NOURISHSTARTTIME)
{
	UINT32 iWID;
	UINT32 iGNum;
	TIMESTAMP_STRUCT stNourishStartTime;

	GETVALUE(iWID);
	GETVALUE(iGNum);
	GETDATA(&stNourishStartTime, sizeof(TIMESTAMP_STRUCT));

	GLOBAL_STRING_ID uiErrorID = 0;

	ISVALID_WORLDID(iWID,TOOL_SC_UPDATE_GUILD_NOURISHSTARTTIME);

	if(!pThis->m_GameDB[iWID-1].UPDATE_GUILD_NOURISHSTARTTIME(iGNum, stNourishStartTime))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_GUILD_NOURISHSTARTTIME, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_GUILD_NOURISHSTARTTIME, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_GUILD_NOURISHSTARTTIME]{%s}[%u] : %d, %d, %04d-%02d-%02d %02d:%02d:%02d \n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, iGNum,
		stNourishStartTime.year,
		stNourishStartTime.month,
		stNourishStartTime.day,
		stNourishStartTime.hour,
		stNourishStartTime.minute,
		stNourishStartTime.second);
}
DEFINE_PACKET_END()

// 길드정보중 투여된 촉진제시간을 수정합니다.
DEFINE_PACKET_PROC(TOOL_CS_UPDATE_GUILD_HASTENSUMTIME)
{
	UINT32 iWID;
	UINT32 iGNum;
	UINT32 iHastenSumTime;

	GETVALUE(iWID);
	GETVALUE(iGNum);
	GETVALUE(iHastenSumTime);

	GLOBAL_STRING_ID uiErrorID = 0;

	ISVALID_WORLDID(iWID,TOOL_SC_UPDATE_GUILD_HASTENSUMTIME);

	if(!pThis->m_GameDB[iWID-1].UPDATE_GUILD_HASTENSUMTIME(iGNum, iHastenSumTime))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_GUILD_HASTENSUMTIME, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_GUILD_HASTENSUMTIME, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_GUILD_HASTENSUMTIME]{%s}[%u] : %d, %d, %d \n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, iGNum, iHastenSumTime);
}
DEFINE_PACKET_END()

// 길드정보중 인던입장용 맵이벤트아이디를 수정합니다.
DEFINE_PACKET_PROC(TOOL_CS_UPDATE_GUILD_INDUNEVENTID)
{
	UINT32 iWID;
	UINT32 iGNum;
	UINT32 iIndunEventID;

	GETVALUE(iWID);
	GETVALUE(iGNum);
	GETVALUE(iIndunEventID);

	GLOBAL_STRING_ID uiErrorID = 0;

	ISVALID_WORLDID(iWID,TOOL_SC_UPDATE_GUILD_INDUNEVENTID);

	if(!pThis->m_GameDB[iWID-1].UPDATE_GUILD_INDUNEVENTID(iGNum, iIndunEventID))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_GUILD_INDUNEVENTID, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_GUILD_INDUNEVENTID, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_GUILD_INDUNEVENTID]{%s}[%u] : %d, %d, %d \n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, iGNum, iIndunEventID);
}
DEFINE_PACKET_END()


// 길드멤버리스트를 가져옵니다.
DEFINE_PACKET_PROC(TOOL_CS_GUILDMEMBERLIST)
{
	UINT32				iWID;			// 월드아이디
	UINT32				iGNum;			// 길드의 DB키

	GETVALUE(iWID);
	GETVALUE(iGNum);

	GLOBAL_STRING_ID uiErrorID = 0;

	ISVALID_WORLDID(iWID,TOOL_SC_GUILDMEMBERLIST);

	// GuildMemberList를 가져옵니다.
	GM_GUILDMEMBER stGM_GuildMember;
	memset(&stGM_GuildMember, 0, sizeof(GM_GUILDMEMBER));
	if(!pThis->m_GameDB[iWID-1].GetGuildMemberList(iGNum, &stGM_GuildMember))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_GUILDMEMBERLIST, uiErrorID);
		return;
	}

	int iCnt = 0, iTotalCnt = 0;
	GM_GUILDMEMBER arrGM_GuildMember[MAX_GUILDMEMBER_PERPACKET];
	memset(arrGM_GuildMember, 0, sizeof(GM_GUILDMEMBER)*MAX_GUILDMEMBER_PERPACKET);
	while(pThis->m_GameDB[iWID-1].GetData())
	{
		arrGM_GuildMember[iCnt++] = stGM_GuildMember;

		if(MAX_GUILDMEMBER_PERPACKET <= iCnt)
		{
			// 성공 송신
			uiErrorID = 0;
			CPacketComposer packet(TOOL_SC_GUILDMEMBERLIST);
			packet << uiErrorID;
			packet << iCnt;
			for(int i=0; i<iCnt; i++)
			{
				packet.PushBack(&arrGM_GuildMember[i], sizeof(GM_GUILDMEMBER));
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
		CPacketComposer packet(TOOL_SC_GUILDMEMBERLIST);
		packet << uiErrorID;
		packet << iCnt;
		for(int i=0; i<iCnt; i++)
		{
			packet.PushBack(&arrGM_GuildMember[i], sizeof(GM_GUILDMEMBER));
		}
		SENDPACKET_PLAINTEXT(packet);
	}

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_GUILDMEMBERLIST]{%s}[%u] : %d, %d\n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, iGNum);
}
DEFINE_PACKET_END()

// 길드멤버을 삭제합니다.
DEFINE_PACKET_PROC(TOOL_CS_DELETE_GUILDMEMBER)
{
	UINT32 iWID;
	UINT32	iCharID;

	GETVALUE(iWID);
	GETVALUE(iCharID);

	GLOBAL_STRING_ID uiErrorID = 0;

	ISVALID_WORLDID(iWID,TOOL_SC_DELETE_GUILDMEMBER);

	if(!pThis->m_GameDB[iWID-1].DELETE_GUILDMEMBER(iCharID))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_GUILDMEMBER, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_DELETE_GUILDMEMBER, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_CREATE_GUILDMEMBER]{%s}[%u] : %d, %d, %d, %04d-%02d-%02d %02d:%02d:%02d \n", szIPAddress, pSessionContext->GetUserID(),
		iWID, iCharID);
}
DEFINE_PACKET_END()

// PC의 길드멤버직위를 수정합니다.
DEFINE_PACKET_PROC(TOOL_CS_UPDATE_GUILDMEMBER_GRADE)
{
	UINT32 iWID;
	UINT32 iCharID;
	UINT8 byGrade;

	GETVALUE(iWID);
	GETVALUE(iCharID);
	GETVALUE(byGrade);

	GLOBAL_STRING_ID uiErrorID = 0;

	ISVALID_WORLDID(iWID,TOOL_SC_UPDATE_GUILDMEMBER_GRADE);

	if(!pThis->m_GameDB[iWID-1].UPDATE_GUILDMEMBER_GRADE(iCharID, byGrade))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_GUILDMEMBER_GRADE, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_GUILDMEMBER_GRADE, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_GUILDMEMBER_GRADE]{%s}[%u] : %d, %d, %d\n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, iCharID, byGrade);
}
DEFINE_PACKET_END()



// 길드정보중 길드타입을 수정합니다.
DEFINE_PACKET_PROC(TOOL_CS_UPDATE_GUILD_GTYPE)
{
	UINT32	iWID = 0;
	UINT32	iGNum = 0;
	int		iNewGType = 0; 

	GETVALUE(iWID);
	GETVALUE(iGNum);
	GETVALUE(iNewGType);

	GLOBAL_STRING_ID uiErrorID = 0;

	ISVALID_WORLDID(iWID,TOOL_SC_UPDATE_GUILD_GTYPE);

	if(!pThis->m_GameDB[iWID-1].UPDATE_GUILD_GTYPE(iGNum, iNewGType))
	{
		// 실패 송신
		uiErrorID = 8000003; // DB Error!!!
		SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_GUILD_GTYPE, uiErrorID);
		return;
	}

	// 성공 송신
	uiErrorID = 0;
	SendPacket_S2C_Result(pSessionContext, TOOL_SC_UPDATE_GUILD_GTYPE, uiErrorID);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_UPDATE_GUILD_GTYPE]{%s}[%u] : %d, %d \n", szIPAddress, pSessionContext->GetUserID(), 
		iWID, iGNum);
}
DEFINE_PACKET_END()