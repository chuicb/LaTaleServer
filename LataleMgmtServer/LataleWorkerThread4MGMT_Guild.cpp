// // LataleWorkerThread4MGMT_proc.cpp

#include "stdafx.h"
#include "ServerMainThread.h"
#include "FunctionDebugger.h"
#include "ServerManager.h"

#include "CPacketComposer.h"
#include "SessionManager2.h"

#ifdef _AS_SUPPORTED
	#include "ConnectorMS2AS.h"	
	extern CConnectorMS2AS g_ConnectorMS2AS;
#endif

#include "GuildManager.h"
#include "GuildNameManager.h"
#include "GuildInfoList.h"

DEFINE_PACKET_PROC(GUILD_GM_GUILD_COMMON)
{
	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
	INT32				iGNum = 0;							// 길드DBNum

	GETVALUE(ActPCIID);
	GETVALUE(iGNum);

	GLOBAL_STRING_ID	ErrorID = 0;

	CGuild* pGuild = GetGuildMgr()->Find(iGNum);
	if(!pGuild)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_GUILD_COMMON -- if(!pGuild) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID; // *** 미결 : 에러아이디필요함. 길드가 없습니다 
		CPacketComposer packet(GUILD_MG_GUILD_COMMON);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 정보 저장
	GUILD_COMMON stGuildCommon;
	memset(&stGuildCommon, 0, sizeof(GUILD_COMMON));
	
	pGuild->CalcRemainTime(); // 남은 시간을 계산하여 저장합니다.
	pGuild->GetGuildCommon(&stGuildCommon);
	
	// 성공 송신
	ErrorID = 0; // 성공
	CPacketComposer packet(GUILD_MG_GUILD_COMMON);
	packet << ActPCIID;
	packet << ErrorID;
	packet.PushBack(&stGuildCommon, sizeof(GUILD_COMMON));
	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(GUILD_GM_MEMBERLIST)
{
	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
	INT32				iGNum = 0;							// 길드DBNum

	GETVALUE(ActPCIID);
	GETVALUE(iGNum);

	GLOBAL_STRING_ID	ErrorID = 0;

	CGuild* pGuild = GetGuildMgr()->Find(iGNum);
	if(!pGuild)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_MEMBERLIST -- if(!pGuild) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID; // *** 미결 : 에러아이디필요함. 길드가 없습니다 
		CPacketComposer packet(GUILD_MG_MEMBERLIST);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 정보 저장
	INT32 iMemberCnt = 0;
	GUILD_MEMBER* pGuildMember = NULL;
	GUILD_MEMBER arrGuildMember[GUILD_MAX_MEMBERLIST_PERPACKET];
	memset(arrGuildMember, 0, sizeof(GUILD_MEMBER)*GUILD_MAX_MEMBERLIST_PERPACKET);
	
	// 성공 송신
	ErrorID = 0; // 성공

	for(STL_GuildMemberList_i it = pGuild->GetGuildMemberList()->begin(); it != pGuild->GetGuildMemberList()->end(); ++it)
	{
		pGuildMember = (*it).second;
		if(pGuildMember)
		{
			memcpy(&arrGuildMember[iMemberCnt++], pGuildMember, sizeof(GUILD_MEMBER));
			if(GUILD_MAX_MEMBERLIST_PERPACKET <= iMemberCnt)
			{
				CPacketComposer packet(GUILD_MG_MEMBERLIST);
				packet << ActPCIID;
				packet << ErrorID;
				packet << iMemberCnt;
				for(int i=0; i<iMemberCnt; i++)
				{
					packet.PushBack(&arrGuildMember[i], sizeof(GUILD_MEMBER));
				}
				SENDPACKET_PLAINTEXT(packet);
				iMemberCnt = 0;
			}
		}
	}

	if(0 < iMemberCnt)
	{
		CPacketComposer packet(GUILD_MG_MEMBERLIST);
		packet << ActPCIID;
		packet << ErrorID;
		packet << iMemberCnt;
		for(int i=0; i<iMemberCnt; i++)
		{
			packet.PushBack(&arrGuildMember[i], sizeof(GUILD_MEMBER));
		}
		SENDPACKET_PLAINTEXT(packet);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(GUILD_GM_RESERVENAME)
{
	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
	GUILD				stGuild;							// 클라이언트가 보낸 길드정보
	memset(&stGuild, 0, sizeof(GUILD));

	GETVALUE(ActPCIID);
	GETDATA(&stGuild, sizeof(GUILD));

	GLOBAL_STRING_ID	ErrorID = 0;

	// 예약된 길드명 검사. 2008.03.11 대소문자구분없이 검사하도록 수정합니다. FindByUppercase()사용
	CReserveName* pReserveName = GetGuildNameMgr()->FindByUppercase(stGuild.szGName);
	if(pReserveName)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_RESERVENAME -- if(pReserveName) \n");
		SC_ERROR(szError);
		sprintf(szError, "    szGName = %s \n", stGuild.szGName);
		SC_ERROR(szError);

		// 27000015	이미 사용중인 길드 이름입니다. . 
		ErrorID = 27000015;
		CPacketComposer packet(GUILD_MG_RESERVENAME);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 길드관리자에서 길드명 검사
	CGuild* pGuild = GetGuildMgr()->Find(stGuild.szGName);
	if(pGuild)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_RESERVENAME -- if(pGuild) \n");
		SC_ERROR(szError);
		sprintf(szError, "    szGName = %s \n", stGuild.szGName);
		SC_ERROR(szError);

		// 27000015	이미 사용중인 길드 이름입니다. . 
		ErrorID = 27000015;
		CPacketComposer packet(GUILD_MG_RESERVENAME);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 길드명 예약
	pReserveName = NULL;
	pReserveName = new CReserveName;
	pReserveName->SetName(stGuild.szGName);
	if(!GetGuildNameMgr()->Add((char*)pReserveName->GetName().c_str(), pReserveName))
	{
		delete pReserveName;
		pReserveName = NULL;

		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_RESERVENAME -- if(!GetGuildNameMgr()->Add()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    szGName = %s \n", stGuild.szGName);
		SC_ERROR(szError);

		// 27000015	이미 사용중인 길드 이름입니다. . 
		ErrorID = 27000015;
		CPacketComposer packet(GUILD_MG_RESERVENAME);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}
	
	// 성공 송신
	ErrorID = 0; // 성공
	CPacketComposer packet(GUILD_MG_RESERVENAME);
	packet << ActPCIID;
	packet << ErrorID;
	packet.PushBack(&stGuild, sizeof(GUILD));
	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(GUILD_GM_CREATE)
{
	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
	GUILD				stGuild;							// 길드정보
	memset(&stGuild, 0, sizeof(GUILD));
	UINT8				byResult = 0;						// 성공/실패
	GUILD_MEMBER		stGuildMember;						// 길드마스터의 멤버정보
	memset(&stGuildMember, 0, sizeof(GUILD_MEMBER));

	GETVALUE(ActPCIID);
	GETDATA(&stGuild, sizeof(GUILD));
	GETVALUE(byResult);
	if(0 < byResult)
	{
		GETDATA(&stGuildMember, sizeof(GUILD_MEMBER));
	}

	// 예약된 길드명 삭제
	CReserveName* pReserveName = GetGuildNameMgr()->Find(stGuild.szGName);
	if(!pReserveName)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_CREATE -- if(!pReserveName) \n");
		SC_ERROR(szError);
		sprintf(szError, "    szGName = %s \n", stGuild.szGName);
		SC_ERROR(szError);
	}
	else
	{
		GetGuildNameMgr()->Delete(stGuild.szGName);
	}

	// 길드관리자에서 길드명 검사
	CGuild* pGuild = GetGuildMgr()->Find(stGuild.szGName);
	if(pGuild)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_CREATE -- if(pGuild) \n");
		SC_ERROR(szError);
		sprintf(szError, "    szGName = %s \n", stGuild.szGName);
		SC_ERROR(szError);
		return;
	}
	
	pGuild = new CGuild;

	// GUILD --> DGGUILD로 만듭니다.
	DBGUILD stDBGuild;
	memset(&stDBGuild, 0, sizeof(DBGUILD));

	stDBGuild.iGNum = stGuild.iGNum;
	strcpy(stDBGuild.szGName, stGuild.szGName);
	stDBGuild.arrGMark[0] = stGuild.arrGMark[0];
	stDBGuild.arrGMark[1] = stGuild.arrGMark[1];
#ifdef __ADD_GUILD_MARK
	stDBGuild.arrGMark[2] = stGuild.arrGMark[2];
#endif
	stDBGuild.byGType = stGuild.byGType;
	stDBGuild.byGRank = stGuild.byGRank;

	// 길드정보 저장
	pGuild->SetDBGuild(&stDBGuild);
	// 길드멤버 추가(길마)
	GUILD_MEMBER* pGuildMember = NULL;
	pGuildMember = new GUILD_MEMBER;
	memcpy(pGuildMember, &stGuildMember, sizeof(GUILD_MEMBER));
	pGuild->GetGuildMemberMgr()->Add(pGuildMember->iCharID, pGuildMember);
	// 길드 추가
	GetGuildMgr()->Add(pGuild->GetGNum(), pGuild);
	// 가입된 길드원의 유저정보에 길드번호적용
	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(pGuildMember->iUserID);
	if(pUser)
	{
		pUser->SetGNum(pGuild->GetGNum());
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(GUILD_GM_DESTROY)
{
	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
	INT32				iGNum = 0;							// 길드DBNum

	GETVALUE(ActPCIID);
	GETVALUE(iGNum);

	GLOBAL_STRING_ID	ErrorID = 0;

	// 길드관리자에서 길드 검사
	CGuild* pGuild = GetGuildMgr()->Find(iGNum);
	if(!pGuild)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_DESTROY -- if(!pGuild) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_DESTROY);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 길드관리자에서 길드멤버수 검사
	if(GUILD_MIN_MEMBERCNT <  pGuild->GetGuildMemberMgr()->Size())
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_DESTROY -- if(GUILD_MIN_MEMBERCNT <  pGuild->GetGuildMemberMgr()->Size()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, iMemberCnt = %d \n", iGNum, pGuild->GetGuildMemberMgr()->Size());
		SC_ERROR(szError);

		// 27000009	길드원을 전부 탈퇴 시켜주시기 바랍니다. 
		ErrorID = 27000009;
		CPacketComposer packet(GUILD_MG_DESTROY);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// DB에서 삭제(즉시삭제)
	if(!pThis->m_GameDB.Guild_Delete(iGNum))
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_DESTROY -- if(!pThis->m_GameDB.Guild_Delete(iGNum)) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_DESTROY);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 남아있는 길드원(길마일거임)의 정보를 가져옵니다..
	for(STL_GuildMemberList_i it = pGuild->GetGuildMemberList()->begin(); it != pGuild->GetGuildMemberList()->end(); ++it)
	{
		GUILD_MEMBER* pGuildMember = (*it).second;
		if(pGuildMember)
		{
			// 탈퇴된 길드원의 유저정보에 길드번호초기화
			COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(pGuildMember->iUserID);
			if(pUser)
			{
				pUser->SetGNum(0);
			}
		}
	}

	// 메모리에서 삭제
	GetGuildMgr()->Delete(iGNum);

	// 성공 송신
	ErrorID = 0; // 성공
	CPacketComposer packet(GUILD_MG_DESTROY);
	packet << ActPCIID;
	packet << ErrorID;
	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()

// 길드 슬로건 수정
//GUILD_GM_UPDATE_SLOGAN,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// INT32			iGNum;								// 길드DBNum
// char				szGSlogan[GUILD_MAX_SLOGAN+1];		// 길드슬로건
DEFINE_PACKET_PROC(GUILD_GM_UPDATE_SLOGAN)
{
	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
	INT32				iGNum = 0;
	char				szGSlogan[GUILD_MAX_SLOGAN+1];		// 길드슬로건

	GETVALUE(ActPCIID);
	GETVALUE(iGNum);
	GETDATA(szGSlogan, GUILD_MAX_SLOGAN+1);

	GLOBAL_STRING_ID	ErrorID = 0;

	// 길드관리자에서 길드 검사
	CGuild* pGuild = GetGuildMgr()->Find(iGNum);
	if(!pGuild)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_UPDATE_SLOGAN -- if(!pGuild) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_UPDATE_SLOGAN);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// DB적용
	if(!pThis->m_GameDB.Guild_Update_Slogan(iGNum, szGSlogan))
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_UPDATE_SLOGAN -- if(!pThis->m_GameDB.Guild_Update_Slogan(iGNum, szGSlogan)) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_UPDATE_SLOGAN);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 메모리에 적용
	pGuild->SetGSlogan(szGSlogan);

	// 길드원들에게 길드정보변경메세지송신
	GUILD_COMMON stGuildCommon;
	pGuild->CalcRemainTime(); // 남은 시간을 계산하여 저장합니다.
	pGuild->GetGuildCommon(&stGuildCommon);
	pThis->BroadCast4GuildMsg(pGuild, (UINT8)GUILD_MSG_GUILD_SLOGAN, &stGuildCommon);

	// 성공 송신
	ErrorID = 0; // 성공
	CPacketComposer packet(GUILD_MG_UPDATE_SLOGAN);
	packet << ActPCIID;
	packet << ErrorID;
	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()

// 길드초대
//GUILD_GM_REQUEST,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// INT32			iGNum;								// 길드DBNum
// char				szRcvCharName[LEN_NAME+1];			// 대상자이름
DEFINE_PACKET_PROC(GUILD_GM_REQUEST)
{
	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
	INT32				iGNum = 0;							// 길드DBNum
	char				szRcvCharName[LEN_NAME+1];			// 대상자이름

	GETVALUE(ActPCIID);
	GETVALUE(iGNum);
	GETDATA(szRcvCharName, LEN_NAME+1);

	GLOBAL_STRING_ID	ErrorID = 0;

	// 길드관리자에서 길드 검사
	CGuild* pGuild = GetGuildMgr()->Find(iGNum);
	if(!pGuild)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_REQUEST -- if(!pGuild) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_REQUEST);
		packet << ActPCIID;
		packet.PushBack(szRcvCharName, LEN_NAME+1);
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 길드인포 검사
	GUILDINFO* pGuildInfo = GetGuildInfoList()->Find(pGuild->GetGType(), pGuild->GetGRank());
	if(!pGuildInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_REQUEST -- if(!pGuildInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, GType = %d, GRank = %d \n", iGNum, pGuild->GetGType(), pGuild->GetGRank());
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_REQUEST);
		packet << ActPCIID;
		packet.PushBack(szRcvCharName, LEN_NAME+1);
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 인원수 검사
	if(pGuildInfo->iMaxMemberCnt <= pGuild->GetGuildMemberMgr()->Size())
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_REQUEST -- if(pGuildInfo->iMaxMemberCnt <= pGuild->GetGuildMemberMgr()->Size()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, iMaxMemberCnt = %d \n", iGNum, pGuildInfo->iMaxMemberCnt);
		SC_ERROR(szError);

		// 27000004	더 이상 길드원을 받아 들일 수 없습니다. 
		ErrorID = 27000004;
		CPacketComposer packet(GUILD_MG_REQUEST);
		packet << ActPCIID;
		packet.PushBack(szRcvCharName, LEN_NAME+1);
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 성공 송신
	ErrorID = 0; // 성공
	CPacketComposer packet(GUILD_MG_REQUEST);
	packet << ActPCIID;
	packet.PushBack(szRcvCharName, LEN_NAME+1);
	packet << ErrorID;
	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()

// 길드참여응답
//GUILD_GM_JOIN,
// INSTANCE_ID		RcvPCIID;							// 응답자의 InstanceID
// INT32			iGNum;								// 길드DBNum
// GUILD_MEMBER		stGuildMember;						// 응답자의 멤버정보
DEFINE_PACKET_PROC(GUILD_GM_JOIN)
{
	INSTANCE_ID		RcvPCIID;							// 응답자의 InstanceID
	INT32			iGNum;								// 길드DBNum
	GUILD_MEMBER	stGuildMember;						// 응답자의 멤버정보

	GETVALUE(RcvPCIID);
	GETVALUE(iGNum);
	GETDATA(&stGuildMember, sizeof(GUILD_MEMBER));

	GLOBAL_STRING_ID	ErrorID = 0;

	// 길드관리자에서 길드 검사
	CGuild* pGuild = GetGuildMgr()->Find(iGNum);
	if(!pGuild)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_JOIN -- if(!pGuild) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);

		// 27000028	 길드를 초대한분의 권한이 사라졌습니다. 길드에 가입 할 수 없습니다.
		ErrorID = 27000028;
		CPacketComposer packet(GUILD_MG_JOIN);
		packet << RcvPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 길드인포 검사
	GUILDINFO* pGuildInfo = GetGuildInfoList()->Find(pGuild->GetGType(), pGuild->GetGRank());
	if(!pGuildInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_JOIN -- if(!pGuildInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, GType = %d, GRank = %d \n", iGNum, pGuild->GetGType(), pGuild->GetGRank());
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_JOIN);
		packet << RcvPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 인원수 검사
	if(pGuildInfo->iMaxMemberCnt <= pGuild->GetGuildMemberMgr()->Size())
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_JOIN -- if(pGuildInfo->iMaxMemberCnt <= pGuild->GetGuildMemberMgr()->Size()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, iMaxMemberCnt = %d \n", iGNum, pGuildInfo->iMaxMemberCnt);
		SC_ERROR(szError);

		// 27000004	더 이상 길드원을 받아 들일 수 없습니다. 
		ErrorID = 27000004;
		CPacketComposer packet(GUILD_MG_JOIN);
		packet << RcvPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 멤버검사
	GUILD_MEMBER* pGuildMember = pGuild->GetGuildMemberMgr()->Find(stGuildMember.iCharID);
	if(pGuildMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_JOIN -- if(pGuildMember) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, iCharID = %d \n", iGNum, stGuildMember.iCharID);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_JOIN);
		packet << RcvPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// DB에 적용
	if(!pThis->m_GameDB.GuildMember_Add(iGNum, stGuildMember.iCharID, stGuildMember.byGrade))
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_JOIN -- if(!pThis->m_GameDB.GuildMember_Add()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_JOIN);
		packet << RcvPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 멤버추가
	pGuildMember = new GUILD_MEMBER;
	*pGuildMember = stGuildMember;
	pGuild->GetGuildMemberMgr()->Add(pGuildMember->iCharID, pGuildMember);

	// 가입된 길드원의 유저정보에 길드번호설정
	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(pGuildMember->iUserID);
	if(pUser)
	{
		pUser->SetGNum(iGNum);
	}

	// 길드원들에게 멤버정보변경메세지송신
	pThis->BroadCast4MemberMsg(pGuild, (UINT8)GUILD_MSG_MEMBER_JOIN, pGuildMember);

	// 캐릭터길드정보 생성
	PCGUILD stPCGuild;
	memset(&stPCGuild, 0, sizeof(PCGUILD));

	pGuild->CalcRemainTime(); // 남은 시간을 계산하여 저장합니다.
	stPCGuild.iGNum = pGuild->GetGNum();
	strcpy(stPCGuild.szGName, pGuild->GetGName());
	stPCGuild.arrGMark[0] = pGuild->GetGMark1();
	stPCGuild.arrGMark[1] = pGuild->GetGMark2();
#ifdef __ADD_GUILD_MARK
	stPCGuild.arrGMark[2] = pGuild->GetGMark3();
#endif
	stPCGuild.byGType = pGuild->GetGType();
	stPCGuild.byGRank = pGuild->GetGRank();
	stPCGuild.byGrade = pGuildMember->byGrade;
	strcpy(stPCGuild.szGSlogan, pGuild->GetGSlogan());
	stPCGuild.uiCropID = pGuild->GetCropID();
	stPCGuild.uiRemainTime = pGuild->GetRemainTime();
	stPCGuild.uiNourishTime = pGuild->GetNourishTime();
	stPCGuild.uiHastenSumTime = pGuild->GetHastenSumTime();
#ifdef __ADD_GUILD_RANKUP
	stPCGuild.iPoint = pGuildMember->iPoint;
#endif

	// 성공 송신
	ErrorID = 0; // 성공
	CPacketComposer packet(GUILD_MG_JOIN);
	packet << RcvPCIID;
	packet << ErrorID;
	packet.PushBack(&stPCGuild, sizeof(PCGUILD));
	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()

// 길드탈퇴
//GUILD_GM_SECEDE,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// INT32			iGNum;								// 길드DBNum
// INT32			iActCharID;							// 요청자의 DBNum
DEFINE_PACKET_PROC(GUILD_GM_SECEDE)
{
	INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
	INT32			iGNum;								// 길드DBNum
	INT32			iActCharID;							// 요청자의 DBNum

	GETVALUE(ActPCIID);
	GETVALUE(iGNum);
	GETVALUE(iActCharID);

	GLOBAL_STRING_ID	ErrorID = 0;

	// 길드관리자에서 길드 검사
	CGuild* pGuild = GetGuildMgr()->Find(iGNum);
	if(!pGuild)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_SECEDE -- if(!pGuild) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_SECEDE);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 멤버검사
	GUILD_MEMBER* pGuildMember = pGuild->GetGuildMemberMgr()->Find(iActCharID);
	if(!pGuildMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_SECEDE -- if(!pGuildMember) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, iActCharID = %d \n", iGNum, iActCharID);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_SECEDE);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 탈퇴된 길드원의 유저정보에 길드번호초기화
	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(pGuildMember->iUserID);
	if(pUser)
	{
		pUser->SetGNum(0);
	}

	// DB에 적용
	if(!pThis->m_GameDB.GuildMember_Delete(iGNum, iActCharID))
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_SECEDE -- if(!pThis->m_GameDB.GuildMember_Delete()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, iActCharID = %d \n", iGNum, iActCharID);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_SECEDE);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 길드원들에게 멤버정보변경메세지송신
	pThis->BroadCast4MemberMsg(pGuild, (UINT8)GUILD_MSG_MEMBER_SECEDE, pGuildMember);

	// 멤버삭제
	pGuild->GetGuildMemberMgr()->Delete(iActCharID);

	// 성공 송신
	ErrorID = 0; // 성공
	CPacketComposer packet(GUILD_MG_SECEDE);
	packet << ActPCIID;
	packet << ErrorID;
	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()

// 길드강퇴
//GUILD_GM_EXPEL,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// INT32			iGNum;								// 길드DBNum
// INT32			iActCharID;							// 강퇴요청자의 DBNum(권한검사필요함)
// INT32			iRcvCharID;							// 강퇴대상자의 DBNum
DEFINE_PACKET_PROC(GUILD_GM_EXPEL)
{
	INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
	INT32			iGNum;								// 길드DBNum
	INT32			iActCharID;							// 강퇴요청자의 DBNum(권한검사필요함)
	INT32			iRcvCharID;							// 강퇴대상자의 DBNum

	GETVALUE(ActPCIID);
	GETVALUE(iGNum);
	GETVALUE(iActCharID);
	GETVALUE(iRcvCharID);

	GLOBAL_STRING_ID	ErrorID = 0;

	// 길드관리자에서 길드 검사
	CGuild* pGuild = GetGuildMgr()->Find(iGNum);
	if(!pGuild)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_EXPEL -- if(!pGuild) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_EXPEL);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 강퇴요청자 멤버검사
	GUILD_MEMBER* pActGuildMember = pGuild->GetGuildMemberMgr()->Find(iActCharID);
	if(!pActGuildMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_EXPEL -- if(!pActGuildMember) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, iActCharID = %d \n", iGNum, iActCharID);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_EXPEL);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 강퇴대상자 멤버검사
	GUILD_MEMBER* pRcvGuildMember = pGuild->GetGuildMemberMgr()->Find(iRcvCharID);
	if(!pRcvGuildMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_EXPEL -- if(!pRcvGuildMember) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, iRcvCharID = %d \n", iGNum, iRcvCharID);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_EXPEL);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 강퇴요청자의 권한검사(강퇴요청자의 권한보다 낮아야함. 낮은사람이 숫자는 더 큼)
	if(pRcvGuildMember->byGrade <= pActGuildMember->byGrade)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_EXPEL -- if(pRcvGuildMember->byGrade <= pActGuildMember->byGrade) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, iRcvCharID = %d, byRcvGrade = %d, iActCharID = %d, byActGrade = %d \n", iGNum, iRcvCharID, pRcvGuildMember->byGrade, iActCharID, pActGuildMember->byGrade);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_EXPEL);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 탈퇴된 길드원의 유저정보에 길드번호초기화
	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(pRcvGuildMember->iUserID);
	if(pUser)
	{
		pUser->SetGNum(0);
	}

	// DB에 적용
	if(!pThis->m_GameDB.GuildMember_Delete(iGNum, iRcvCharID))
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_EXPEL -- if(!pThis->m_GameDB.GuildMember_Delete()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, iActCharID = %d, iRcvCharID = %d \n", iGNum, iActCharID, iRcvCharID);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_EXPEL);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 길드원들에게 멤버정보변경메세지송신
	pThis->BroadCast4MemberMsg(pGuild, (UINT8)GUILD_MSG_MEMBER_EXPEL, pRcvGuildMember);

	// 강퇴대상자에게도 송신(주변에 브로드캐스팅해야함)
	// 강퇴대상자의 채널로 송신해야함.
	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pRcvGuildMember->wServerID);
	if(pServerInfo)
	{
		CPacketComposer packet(GUILD_MG_EXPEL_ME);
		packet << iRcvCharID;
		CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	}

	// 멤버삭제
	pGuild->GetGuildMemberMgr()->Delete(iRcvCharID);
	pRcvGuildMember = NULL; // 삭제하였으므로 초기화함. 아래에서 사용금지

	// 성공 송신
	ErrorID = 0; // 성공
	CPacketComposer packet(GUILD_MG_EXPEL);
	packet << ActPCIID;
	packet << ErrorID;
	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()

// 직책변경
//GUILD_GM_CHANGEGRADE,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// INT32			iGNum;								// 길드DBNum
// INT32			iActCharID;							// 직책변경요청자의 DBNum(권한검사필요함)
// INT32			iRcvCharID;							// 직책변경대상자의 DBNum
// UINT8			byGrade;							// 변경 직책
DEFINE_PACKET_PROC(GUILD_GM_CHANGEGRADE)
{
	INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
	INT32			iGNum;								// 길드DBNum
	INT32			iActCharID;							// 강퇴요청자의 DBNum(권한검사필요함)
	INT32			iRcvCharID;							// 강퇴대상자의 DBNum
	UINT8			byGrade;							// 변경 직책

	GETVALUE(ActPCIID);
	GETVALUE(iGNum);
	GETVALUE(iActCharID);
	GETVALUE(iRcvCharID);
	GETVALUE(byGrade);

	GLOBAL_STRING_ID	ErrorID = 0;

	// 길드관리자에서 길드 검사
	CGuild* pGuild = GetGuildMgr()->Find(iGNum);
	if(!pGuild)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_CHANGEGRADE -- if(!pGuild) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_CHANGEGRADE);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 직책변경요청자 멤버검사
	GUILD_MEMBER* pActGuildMember = pGuild->GetGuildMemberMgr()->Find(iActCharID);
	if(!pActGuildMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_CHANGEGRADE -- if(!pActGuildMember) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, iActCharID = %d \n", iGNum, iActCharID);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_CHANGEGRADE);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 직책변경대상자 멤버검사
	GUILD_MEMBER* pRcvGuildMember = pGuild->GetGuildMemberMgr()->Find(iRcvCharID);
	if(!pRcvGuildMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_CHANGEGRADE -- if(!pRcvGuildMember) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, iRcvCharID = %d \n", iGNum, iRcvCharID);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_CHANGEGRADE);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 직책변경요청자의 권한검사(직책변경요청자의 권한보다 낮아야함. 낮은사람이 숫자는 더 큼)
	if(pRcvGuildMember->byGrade <= pActGuildMember->byGrade)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_CHANGEGRADE -- if(pRcvGuildMember->byGrade <= pActGuildMember->byGrade) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, iRcvCharID = %d, byRcvGrade = %d, iActCharID = %d, byActGrade = %d \n", iGNum, iRcvCharID, pRcvGuildMember->byGrade, iActCharID, pActGuildMember->byGrade);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_CHANGEGRADE);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 변경할 직책과 직책변경요청자의 직책권한검사. 자신의 직책보다 하위단계까지만 변경할수있음.
	if(byGrade <= pActGuildMember->byGrade)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_CHANGEGRADE -- if(byGrade <= pActGuildMember->byGrade) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, iActCharID = %d, byActGrade = %d, byGrade = %d \n", iGNum, iActCharID, pActGuildMember->byGrade, byGrade);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_CHANGEGRADE);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 변경할 직책과 직책변경대상자의 직책이 같은지 검사
	if(byGrade == pRcvGuildMember->byGrade)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_CHANGEGRADE -- if(byGrade == pRcvGuildMember->byGrade) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, iRcvCharID = %d, byRcvGrade = %d, byGrade = %d \n", iGNum, iRcvCharID, pRcvGuildMember->byGrade, byGrade);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_CHANGEGRADE);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// DB에 적용
	if(!pThis->m_GameDB.GuildMember_Update_Grade(iGNum, iRcvCharID, byGrade))
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_CHANGEGRADE -- if(!pThis->m_GameDB.GuildMember_Update_Grade()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, iActCharID = %d, iRcvCharID = %d, byGrade = %d \n", iGNum, iActCharID, iRcvCharID, byGrade);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_CHANGEGRADE);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 변경된 직책 적용
	pRcvGuildMember->byGrade = byGrade;

	// 길드원들에게 멤버정보변경메세지송신
	pThis->BroadCast4MemberMsg(pGuild, (UINT8)GUILD_MSG_MEMBER_GRADE, pRcvGuildMember);

	// 성공 송신
	ErrorID = 0; // 성공
	CPacketComposer packet(GUILD_MG_CHANGEGRADE);
	packet << ActPCIID;
	packet << ErrorID;
	SENDPACKET_PLAINTEXT(packet);

	// 직책변경대상자에게도 송신
	// 직책변경대상자의 채널로 송신해야함.
	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pRcvGuildMember->wServerID);
	if(pServerInfo)
	{
		packet.Init(GUILD_MG_CHANGEGRADE_ME);
		packet << iRcvCharID;
		packet << byGrade;
		CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	}
}
DEFINE_PACKET_END()

// 길드권한위임
//GUILD_GM_CHANGEMASTER,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// INT32			iGNum;								// 길드DBNum
// INT32			iActCharID;							// 길드마스터캐릭터DB키
// INT32			iRcvCharID;							// 대상자캐릭터DB키
DEFINE_PACKET_PROC(GUILD_GM_CHANGEMASTER)
{
	INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
	INT32			iGNum;								// 길드DBNum
	INT32			iActCharID;							// 길드마스터캐릭터DB키
	INT32			iRcvCharID;							// 대상자캐릭터DB키

	GETVALUE(ActPCIID);
	GETVALUE(iGNum);
	GETVALUE(iActCharID);
	GETVALUE(iRcvCharID);

	GLOBAL_STRING_ID	ErrorID = 0;

	// 길드관리자에서 길드 검사
	CGuild* pGuild = GetGuildMgr()->Find(iGNum);
	if(!pGuild)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_CHANGEMASTER -- if(!pGuild) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_CHANGEMASTER);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 직책변경요청자 멤버검사
	GUILD_MEMBER* pActGuildMember = pGuild->GetGuildMemberMgr()->Find(iActCharID);
	if(!pActGuildMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_CHANGEMASTER -- if(!pActGuildMember) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, iActCharID = %d \n", iGNum, iActCharID);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_CHANGEMASTER);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 권한위임요청자의 권한검사
	if(GUILD_GRADE_MASTER != pActGuildMember->byGrade)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_CHANGEMASTER -- if(GUILD_GRADE_MASTER != pActGuildMember->byGrade) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, iActCharID = %d, byGrade = %d \n", iGNum, iActCharID, pActGuildMember->byGrade);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_CHANGEMASTER);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 권한위임대상자 멤버검사
	GUILD_MEMBER* pRcvGuildMember = pGuild->GetGuildMemberMgr()->Find(iRcvCharID);
	if(!pRcvGuildMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_CHANGEMASTER -- if(!pRcvGuildMember) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, iRcvCharID = %d \n", iGNum, iRcvCharID);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_CHANGEMASTER);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 권한위임대상자의 권한검사
	if(GUILD_GRADE_NO2 != pRcvGuildMember->byGrade)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_CHANGEMASTER -- if(GUILD_GRADE_NO2 != pRcvGuildMember->byGrade) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, iRcvCharID = %d, byGrade = %d \n", iGNum, iRcvCharID, pRcvGuildMember->byGrade);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_CHANGEMASTER);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 탈퇴된 길드원의 유저정보에 길드번호초기화
	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(pRcvGuildMember->iUserID);
	if(pUser)
	{
		pUser->SetGNum(0);
	}

	// DB에 적용
	if(!pThis->m_GameDB.GuildMember_Update_ChangeMaster(iGNum, iActCharID, iRcvCharID, (UINT8)GUILD_GRADE_MASTER))
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_CHANGEMASTER -- if(!pThis->m_GameDB.GuildMember_Update_ChangeMaster()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, iActCharID = %d, iRcvCharID = %d \n", iGNum, iActCharID, iRcvCharID);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_CHANGEMASTER);
		packet << ActPCIID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 변경된 직책 적용
	pRcvGuildMember->byGrade = (BYTE)GUILD_GRADE_MASTER;

	// 길드원들에게 멤버정보변경메세지송신
	pThis->BroadCast4MemberMsg(pGuild, (UINT8)GUILD_MSG_MEMBER_SECEDE, pActGuildMember); // Old 길마 탈퇴
	pThis->BroadCast4MemberMsg(pGuild, (UINT8)GUILD_MSG_MEMBER_CHANGEMASTER, pRcvGuildMember); // New 길마 위임받음

	// 멤버삭제
	pGuild->GetGuildMemberMgr()->Delete(iActCharID);

	// 성공 송신
	ErrorID = 0; // 성공
	CPacketComposer packet(GUILD_MG_CHANGEMASTER);
	packet << ActPCIID;
	packet << ErrorID;
	packet << iRcvCharID;
	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()

// 묘목심기. 묘목심기가 가능한지 MS에 문의합니다.
//GUILD_GM_CHECKPLANT,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// UINT32			uiActIndunID;						// 요청자의 인던아이디(인던액션블록을 해제하기 위해서 필요함)
// INT32			iGNum;								// 길드DBNum
// UINT32			uiCropID;							// 묘목아이디
// TRASH_ITEM		stConsumeItem;						// 소모되는아이템
DEFINE_PACKET_PROC(GUILD_GM_CHECKPLANT)
{
	INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
	UINT32			uiActIndunID;						// 요청자의 인던아이디(인던액션블록을 해제하기 위해서 필요함)
	INT32			iGNum;								// 길드DBNum
	UINT32			uiCropID;							// 묘목아이디
	TRASH_ITEM		stConsumeItem;						// 소모되는아이템

	GETVALUE(ActPCIID);
	GETVALUE(uiActIndunID);
	GETVALUE(iGNum);
	GETVALUE(uiCropID);
	GETDATA(&stConsumeItem, sizeof(TRASH_ITEM));

	GLOBAL_STRING_ID	ErrorID = 0;

	// 길드관리자에서 길드 검사
	CGuild* pGuild = GetGuildMgr()->Find(iGNum);
	if(!pGuild)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_CHECKPLANT -- if(!pGuild) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_CHECKPLANT);
		packet << ActPCIID;
		packet << uiActIndunID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 묘목이 심어져 있는지 검사
	if(0 != pGuild->GetCropID())
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_CHECKPLANT -- if(0 != pGuild->GetCropID()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, uiOldCropID = %u, uiNewCropID = %u \n", iGNum, pGuild->GetCropID(), uiCropID);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_CHECKPLANT);
		packet << ActPCIID;
		packet << uiActIndunID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 성공 송신
	ErrorID = 0; // 성공
	CPacketComposer packet(GUILD_MG_CHECKPLANT);
	packet << ActPCIID;
	packet << uiActIndunID;
	packet << ErrorID;
	packet << uiCropID;
	packet.PushBack(&stConsumeItem, sizeof(TRASH_ITEM));
	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()

// 묘목심기. 게임서버에서 디비처리하고 통보합니다. 길드메세지를 길드원들에게 브로드캐스트합니다.
//GUILD_GM_PLANT,
// INT32			iGNum;								// 길드DBNum
// UINT32			uiCropID;							// 묘목아이디
// INT32			iRemainTime;						// 남은 시간
DEFINE_PACKET_PROC(GUILD_GM_PLANT)
{
	INT32			iGNum;								// 길드DBNum
	UINT32			uiCropID;							// 묘목아이디
	INT32			iRemainTime;						// 남은 시간

	GETVALUE(iGNum);
	GETVALUE(uiCropID);
	GETVALUE(iRemainTime);

	// 길드관리자에서 길드 검사
	CGuild* pGuild = GetGuildMgr()->Find(iGNum);
	if(!pGuild)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_PLANT -- if(!pGuild) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);
		return;
	}

	// 묘목이 심어져 있는지 검사
	if(0 != pGuild->GetCropID())
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_PLANT -- if(0 != pGuild->GetCropID()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, uiOldCropID = %u, uiNewCropID = %u \n", iGNum, pGuild->GetCropID(), uiCropID);
		SC_ERROR(szError);
		return;
	}

	// 묘목심기처리
	pGuild->Plant(uiCropID, iRemainTime);

	// 길드원들에게 길드정보변경메세지송신
	GUILD_COMMON stGuildCommon;
	pGuild->CalcRemainTime(); // 남은 시간을 계산하여 저장합니다.
	pGuild->GetGuildCommon(&stGuildCommon);
	pThis->BroadCast4GuildMsg(pGuild, (UINT8)GUILD_MSG_GUILD_PLANT, &stGuildCommon);
}
DEFINE_PACKET_END()

// 묘목뽑기. DB에서 묘목정보를 초기화합니다.
//GUILD_GM_GRUB,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// UINT32			uiActIndunID;						// 요청자의 인던아이디(인던액션블록을 해제하기 위해서 필요함)
// INT32			iGNum;								// 길드DBNum
DEFINE_PACKET_PROC(GUILD_GM_GRUB)
{
	INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
	UINT32			uiActIndunID;						// 요청자의 인던아이디(인던액션블록을 해제하기 위해서 필요함)
	INT32			iGNum;								// 길드DBNum

	GETVALUE(ActPCIID);
	GETVALUE(uiActIndunID);
	GETVALUE(iGNum);

	GLOBAL_STRING_ID	ErrorID = 0;

	// 길드관리자에서 길드 검사
	CGuild* pGuild = GetGuildMgr()->Find(iGNum);
	if(!pGuild)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_GRUB -- if(!pGuild) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_GRUB);
		packet << ActPCIID;
		packet << uiActIndunID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 이벤트 삭제를 위해서 기존정보를 저장
	UINT32 uiCropID = pGuild->GetCropID();
	INT32 iEventID = pGuild->GetEventID();
	// 묘목이 있는지 검사
	if(0 == uiCropID)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_GRUB -- if(0 == uiCropID) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_GRUB);
		packet << ActPCIID;
		packet << uiActIndunID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}
	
	// DB에 적용
	if(!pThis->m_GameDB.Guild_Update_Grub(iGNum))
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_GRUB -- if(!pThis->m_GameDB.Guild_Update_Grub(iGNum)) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_GRUB);
		packet << ActPCIID;
		packet << uiActIndunID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 2007.09.03 dhpark 다 자란 묘목을 뽑았을때 몹소환을 위해서 다자랐는지 여부를 송신하기위해서 저장합니다.
	UINT8 byFullGrown = pGuild->GetFullGrown();
	
	// 길드정보 변경
	pGuild->Grub();

	// 길드원들에게 길드정보변경메세지송신
	GUILD_COMMON stGuildCommon;
	pGuild->CalcRemainTime(); // 남은 시간을 계산하여 저장합니다.
	pGuild->GetGuildCommon(&stGuildCommon);
	pThis->BroadCast4GuildMsg(pGuild, (UINT8)GUILD_MSG_GUILD_GRUB, &stGuildCommon);

	// 성공 송신
	ErrorID = 0; // 성공
	CPacketComposer packet(GUILD_MG_GRUB);
	packet << ActPCIID;
	packet << uiActIndunID;
	packet << ErrorID;
	packet << uiCropID;
	packet << iEventID;
	packet << byFullGrown;
	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()

// 비료/촉진제 주기. 비료/촉진제 주기가 가능한지 MS에 문의합니다.
//GUILD_GM_CHECKNOURISH,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// UINT32			uiActIndunID;						// 요청자의 인던아이디(인던액션블록을 해제하기 위해서 필요함)
// INT32			iGNum;								// 길드DBNum
// UINT32			uiBoosterID;						// 비료/촉진제아이디
// UINT8			byBoosterType;						// 비료/촉진제 타입(1:비료, 2:촉진제)
// UINT32			uiBoosterTime;						// 적용시간
// TRASH_ITEM		stConsumeItem;						// 소모되는아이템
DEFINE_PACKET_PROC(GUILD_GM_CHECKNOURISH)
{
	INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
	UINT32			uiActIndunID;						// 요청자의 인던아이디(인던액션블록을 해제하기 위해서 필요함)
	INT32			iGNum;								// 길드DBNum
	UINT32			uiBoosterID;						// 비료/촉진제아이디
	UINT8			byBoosterType;						// 비료/촉진제 타입(1:비료, 2:촉진제)
	UINT32			uiBoosterTime;						// 적용시간
	TRASH_ITEM		stConsumeItem;						// 소모되는아이템

	GETVALUE(ActPCIID);
	GETVALUE(uiActIndunID);
	GETVALUE(iGNum);
	GETVALUE(uiBoosterID);
	GETVALUE(byBoosterType);
	GETVALUE(uiBoosterTime);
	GETDATA(&stConsumeItem, sizeof(TRASH_ITEM));

	GLOBAL_STRING_ID	ErrorID = 0;

	// 길드관리자에서 길드 검사
	CGuild* pGuild = GetGuildMgr()->Find(iGNum);
	if(!pGuild)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_CHECKNOURISH -- if(!pGuild) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_CHECKNOURISH);
		packet << ActPCIID;
		packet << uiActIndunID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 묘목이 심어져 있는지 검사
	if(0 == pGuild->GetCropID())
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_CHECKNOURISH -- if(0 == pGuild->GetCropID()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_CHECKNOURISH);
		packet << ActPCIID;
		packet << uiActIndunID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 시간 재계산
	pGuild->CalcRemainTime();

	// 성공 송신
	ErrorID = 0; // 성공
	CPacketComposer packet(GUILD_MG_CHECKNOURISH);
	packet << ActPCIID;
	packet << uiActIndunID;
	packet << ErrorID;
	packet << uiBoosterID;
	packet << pGuild->GetRemainTime();
	packet << pGuild->GetNourishTime();
	packet << pGuild->GetHastenSumTime();
	packet.PushBack(&stConsumeItem, sizeof(TRASH_ITEM));
	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()

// 비료/촉진제 주기. 묘목의 시간정보를 DB에 저장하고 메모리를 수정합니다.
//GUILD_GM_NOURISH,
// INT32			iGNum;								// 길드DBNum
// UINT8			byBoosterType;						// 비료/촉진제 타입(1:비료, 2:촉진제)
// UINT32			uiBoosterTime;						// 적용시간
DEFINE_PACKET_PROC(GUILD_GM_NOURISH)
{
	INT32			iGNum;								// 길드DBNum
	UINT8			byBoosterType;						// 비료/촉진제 타입(1:비료, 2:촉진제)
	UINT32			uiBoosterTime;						// 적용시간

	GETVALUE(iGNum);
	GETVALUE(byBoosterType);
	GETVALUE(uiBoosterTime);

	// 길드관리자에서 길드 검사
	CGuild* pGuild = GetGuildMgr()->Find(iGNum);
	if(!pGuild)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_NOURISH -- if(!pGuild) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);
		return;
	}

	// 묘목이 심어져 있는지 검사
	if(0 == pGuild->GetCropID())
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_NOURISH -- if(0 == pGuild->GetCropID()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);
		return;
	}

	// 시간 재계산
	pGuild->CalcRemainTime();

	// 남은시간이 있는지 검사
	if(0 >= pGuild->GetRemainTime())
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_NOURISH -- if(0 >= pGuild->GetRemainTime()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);
		return;
	}

	// 시간 설정
	UINT8 byDBReturnType = 0; // (0:stNourishStartTime, tmMemLoadTime, stDBLoadTime 갱신하지 않음, 1:stNourishStartTime, tmMemLoadTime, stDBLoadTime 갱신해야함)
	INT32 iOriginRemainTime = pGuild->GetOriginRemainTime();
	INT32 iOriginNourishTime = pGuild->GetOriginNourishTime();
	INT32 iHastenSumTime = (INT32)pGuild->GetHastenSumTime();
	if(BOOSTER_TYPE_MANURE == byBoosterType) // 비료인경우
	{
		// 남은시간보다 비료시간이 크면 에러
		if(pGuild->GetRemainTime() < pGuild->GetNourishTime() + uiBoosterTime) 
		{
			char szError[512] = {0,};
			sprintf(szError, "GUILD_GM_NOURISH -- if(pGuild->GetNourishTime() < pGuild->GetNourishTime() + uiBoosterTime) \n");
			SC_ERROR(szError);
			sprintf(szError, "    iGNum = %d \n", iGNum);
			SC_ERROR(szError);
			return;
		}

		if(0 < pGuild->GetNourishTime()) // 비료시간이 진행중이면
		{
			iOriginNourishTime = pGuild->GetOriginNourishTime() + uiBoosterTime;
		}
		else // 비료시간이 없는 상태면
		{
			if(0 < pGuild->GetOriginRemainTime() && 0 < pGuild->GetOriginNourishTime() && pGuild->GetOriginRemainTime() >= pGuild->GetOriginNourishTime())
			{
				iOriginRemainTime = pGuild->GetOriginRemainTime() - pGuild->GetOriginNourishTime();
				if(0 > iOriginRemainTime) iOriginRemainTime = 0; // 혹시 계산이 잘못되면 보정함.
			}

			iOriginNourishTime = (INT32)uiBoosterTime;
			// stNourishStartTime, tmMemLoadTime, stDBLoadTime 갱신필요
			byDBReturnType = 1; // DB의 현재시간을 NourishStartTime에 저장하고 반환받아서 stNourishStartTime, tmMemLoadTime, stDBLoadTime 갱신필요
		}
	}
	else if(BOOSTER_TYPE_HASTEN == byBoosterType) // 촉진제인경우
	{
		if(0 < pGuild->GetNourishTime()) // 비료시간이 진행중이면
		{
			// 촉진제사용제한값은 인던서버에서 이미 했습니다. 믿고사는사회구현!!!
			iHastenSumTime = pGuild->GetHastenSumTime() + uiBoosterTime;

			if(pGuild->GetNourishTime() > uiBoosterTime)
			{
				// 남은시간 설정
				iOriginRemainTime = pGuild->GetOriginRemainTime() - uiBoosterTime;
				// 비료시간 설정
				iOriginNourishTime = pGuild->GetOriginNourishTime() - uiBoosterTime;
			}
			else
			{
				// 남은시간 설정
				iOriginRemainTime = pGuild->GetOriginRemainTime() - pGuild->GetOriginNourishTime();
				// 비료시간 설정
				iOriginNourishTime = 0;
			}
		}
		else // 비료시간이 없는 상태면
		{
			char szError[512] = {0,};
			sprintf(szError, "GUILD_GM_NOURISH -- if(0 >= pGuild->GetNourishTime()) *** Warning!!! \n");
			SC_ERROR(szError);
			sprintf(szError, "    iGNum = %d \n", iGNum);
			SC_ERROR(szError);
		}
	}
	else
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_NOURISH -- byBoosterType is invalid... *** Warning!!! \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, byBoosterType = %d \n", iGNum, byBoosterType);
		SC_ERROR(szError);
		return;
	}
	
	// DB에 적용
	TIMESTAMP_STRUCT stNewDBTime;
	memset(&stNewDBTime, 0, sizeof(TIMESTAMP_STRUCT));
	if(!pThis->m_GameDB.Guild_Update_Nourish(iGNum, byDBReturnType, iOriginRemainTime, iOriginNourishTime, iHastenSumTime, &stNewDBTime))
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_MG_GRUB -- if(!pThis->m_GameDB.Guild_Update_Nourish()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, byDBReturnType = %d \n", iGNum, byDBReturnType);
		SC_ERROR(szError);
		sprintf(szError, "    byBoosterType = %d, uiBoosterTime = %d \n", byBoosterType, uiBoosterTime);
		SC_ERROR(szError);
		sprintf(szError, "    iOriginRemainTime = %d, iOriginNourishTime = %d, iHastenSumTime = %d \n", iOriginRemainTime, iOriginNourishTime, iHastenSumTime);
		SC_ERROR(szError);
		return;
	}

	// 메모리정보 갱신
	pGuild->SetOriginRemainTime(iOriginRemainTime);
	pGuild->SetOriginNourishTime(iOriginNourishTime);
	pGuild->SetHastenSumTime(iHastenSumTime);

	// 멈춰있던 시간을 작동시켜야하므로 stNourishStartTime, tmMemLoadTime, stDBLoadTime 갱신
	if(1 == byDBReturnType)
	{
		pGuild->SetMemLoadTime(time(NULL));
		pGuild->SetDBLoadTime(&stNewDBTime);
		pGuild->SetNourishStartTime(&stNewDBTime);
	}
}
DEFINE_PACKET_END()

// 랭크업. 랭크업이 가능한지 MS에 문의합니다.
//GUILD_GM_CHECKRANKUP,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// UINT32			uiActIndunID;						// 요청자의 인던아이디(인던액션블록을 해제하기 위해서 필요함)
// INT32			iGNum;								// 길드DBNum
// INT32			iRankUpPoint;						// 길드랭크업을 위한 길드포인트
// UINT8			byNewGRank;							// New길드랭크
// TRASH_ITEM		stConsumeItem;						// 소모아이템위치
DEFINE_PACKET_PROC(GUILD_GM_CHECKRANKUP)
{
	INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
	UINT32			uiActIndunID;						// 요청자의 인던아이디(인던액션블록을 해제하기 위해서 필요함)
	INT32			iGNum;								// 길드DBNum
	INT32			iRankUpPoint;						// 길드랭크업을 위한 길드포인트
	UINT8			byNewGRank;							// New길드랭크
	TRASH_ITEM		stConsumeItem;						// 소모아이템위치

	GETVALUE(ActPCIID);
	GETVALUE(uiActIndunID);
	GETVALUE(iGNum);
	GETVALUE(iRankUpPoint);
	GETVALUE(byNewGRank);
	GETDATA(&stConsumeItem, sizeof(TRASH_ITEM));

	GLOBAL_STRING_ID	ErrorID = 0;

	// 길드관리자에서 길드 검사
	CGuild* pGuild = GetGuildMgr()->Find(iGNum);
	if(!pGuild)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_CHECKRANKUP -- if(!pGuild) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_CHECKRANKUP);
		packet << ActPCIID;
		packet << uiActIndunID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}
	
	// 랭크검사
	if(pGuild->GetGRank() >= byNewGRank)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_CHECKRANKUP -- if(pGuild->GetGRank() >= byNewGRank) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, byCurGRank = %d, byNewGRank = %d \n", iGNum, pGuild->GetGRank(), byNewGRank);
		SC_ERROR(szError);

		ErrorID = DEFAULT_ERROR_ID;
		CPacketComposer packet(GUILD_MG_CHECKRANKUP);
		packet << ActPCIID;
		packet << uiActIndunID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 길드포인트와 비교
	if(iRankUpPoint > pGuild->GetTotalPoint())
	{
		// 길드포인트가 랭크업하기에는 적다는 에러메세지
		ErrorID = 27000081;
		CPacketComposer packet(GUILD_MG_CHECKRANKUP);
		packet << ActPCIID;
		packet << uiActIndunID;
		packet << ErrorID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	// 성공 송신
	ErrorID = 0; // 성공
	CPacketComposer packet(GUILD_MG_CHECKRANKUP);
	packet << ActPCIID;
	packet << uiActIndunID;
	packet << ErrorID;
	packet << byNewGRank;
	packet.PushBack(&stConsumeItem, sizeof(TRASH_ITEM));
	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()

// 랭크업. 게임서버에서 디비처리하고 통보합니다.
//GUILD_GM_RANKUP,
// INT32			iGNum;								// 길드DBNum
// UINT8			byNewGRank;							// New길드랭크
DEFINE_PACKET_PROC(GUILD_GM_RANKUP)
{
	INT32			iGNum;								// 길드DBNum
	UINT8			byNewGRank;							// New길드랭크

	GETVALUE(iGNum);
	GETVALUE(byNewGRank);

	// 길드관리자에서 길드 검사
	CGuild* pGuild = GetGuildMgr()->Find(iGNum);
	if(!pGuild)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_RANKUP -- if(!pGuild) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);
		return;
	}

	// 랭크검사
	if(pGuild->GetGRank() >= byNewGRank)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_RANKUP -- if(pGuild->GetGRank() >= byNewGRank) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, byCurGRank = %d, byNewGRank = %d \n", iGNum, pGuild->GetGRank(), byNewGRank);
		SC_ERROR(szError);
		return;
	}

	// 랭크업처리
	pGuild->SetGRank(byNewGRank);

	// 길드원들에게 랭크업변경 패킷송신(랭크업, 길드마크는 중요정보이므로 길드메세지로 처리하지 않습니다.)
	GUILD_MEMBER* pGuildMember4Send = NULL;
	for(STL_GuildMemberList_i it = pGuild->GetGuildMemberList()->begin(); it != pGuild->GetGuildMemberList()->end(); ++it)
	{
		pGuildMember4Send = (*it).second;
		if(pGuildMember4Send)
		{
			// 오프라인인 멤버검사
			if(0 >= pGuildMember4Send->wServerID) continue;

			CPacketComposer packet(GUILD_MG_RANKUP);
			packet << pGuildMember4Send->iCharID;
			packet << iGNum;
			packet << byNewGRank;
			
			CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pGuildMember4Send->wServerID);
			if(pServerInfo)
			{
				CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
			}
		}
	}
}
DEFINE_PACKET_END()

// 길드포인트 갱신요청
//GUILD_GM_GPOINT,
// INT32			iGNum;								// 길드DBNum
// INT32			iCharID;							// 캐릭터DBNum
// INT32			iGPoint;							// 길드포인트
DEFINE_PACKET_PROC(GUILD_GM_GPOINT)
{
	INT32			iGNum;								// 길드DBNum
	INT32			iCharID;							// 캐릭터DBNum
	INT32			iGPoint;							// 길드포인트

	GETVALUE(iGNum);
	GETVALUE(iCharID);
	GETVALUE(iGPoint);

	// 길드관리자에서 길드 검사
	CGuild* pGuild = GetGuildMgr()->Find(iGNum);
	if(!pGuild)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_GPOINT -- if(!pGuild) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);
		return;
	}
	
	// 길드포인트검사
	if(0 > iGPoint || GUILD_MAX_POINT < iGPoint)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_GPOINT -- if(0 > iGPoint || GUILD_MAX_POINT < iGPoint) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, iCharID = %d, iGPoint = %d \n", iGNum, iCharID, iGPoint);
		SC_ERROR(szError);
		return;
	}

	// 멤버검사
	GUILD_MEMBER* pGuildMember = pGuild->GetGuildMemberMgr()->Find(iCharID);
	if(!pGuildMember)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_GPOINT -- if(!pGuildMember) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, iCharID = %d \n", iGNum, iCharID);
		SC_ERROR(szError);
		return;
	}

#ifdef __ADD_GUILD_RANKUP
	// 포인트 적용
	pGuildMember->iPoint = iGPoint;
#endif
}
DEFINE_PACKET_END()

// 길드마크변경. 게임서버에서 디비처리하고 통보합니다.
//GUILD_GM_CHANGEMARK,
// INT32			iGNum;								// 길드DBNum
// UINT8			arrGMark[3];						// 길드마크
DEFINE_PACKET_PROC(GUILD_GM_CHANGEMARK)
{
#ifdef __ADD_GUILD_MARK
	INT32			iGNum;								// 길드DBNum
	UINT8			arrGMark[3];						// 길드마크

	GETVALUE(iGNum);
	GETDATA(arrGMark, sizeof(UINT8)*3);

	// 길드관리자에서 길드 검사
	CGuild* pGuild = GetGuildMgr()->Find(iGNum);
	if(!pGuild)
	{
		char szError[512] = {0,};
		sprintf(szError, "GUILD_GM_CHANGEMARK -- if(!pGuild) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d \n", iGNum);
		SC_ERROR(szError);
		return;
	}

	// 길드마크변경처리
	pGuild->SetGMark1(arrGMark[0]);
	pGuild->SetGMark2(arrGMark[1]);
	pGuild->SetGMark3(arrGMark[2]);

	// 길드원들에게 길드마크변경 패킷송신(랭크업, 길드마크는 중요정보이므로 길드메세지로 처리하지 않습니다.)
	GUILD_MEMBER* pGuildMember4Send = NULL;
	for(STL_GuildMemberList_i it = pGuild->GetGuildMemberList()->begin(); it != pGuild->GetGuildMemberList()->end(); ++it)
	{
		pGuildMember4Send = (*it).second;
		if(pGuildMember4Send)
		{
			// 오프라인인 멤버검사
			if(0 >= pGuildMember4Send->wServerID) continue;

			CPacketComposer packet(GUILD_MG_CHANGEMARK);
			packet << pGuildMember4Send->iCharID;
			packet << iGNum;
			packet.PushBack(arrGMark, sizeof(UINT8)*3);
			
			CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pGuildMember4Send->wServerID);
			if(pServerInfo)
			{
				CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
			}
		}
	}
#endif
}
DEFINE_PACKET_END()
