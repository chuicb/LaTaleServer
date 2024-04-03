#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"
#include "pcmain.h"

#include "ConnectorGS2MS.h"
extern CConnectorGS2MS g_Connector2MS;
extern int g_iServerType;

#include "../LataleGameLogic/GuildInfoList.h"
#include "../LataleGameLogic/GuildAuthorityInfoList.h"
#include "../LataleGameLogic/IndunManager.h"
#include "../LataleGameLogic/BoosterInfoList.h"
#include "../LataleGameLogic/GuildMarkInfoList.h"
#include ".\marriageinfo.h"
#include "../LataleGameLogic/Wedding.h"
#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

//#include "../LataleGameLogic/QuestInfoList.h"
//#include "NPCManager.h"
//
//#include "../LataleGameLogic/TeamManager.h"
//#include "../LataleGameLogic/MobLvFactorList.h"
//#include "../LataleGameLogic/TeamFactorList.h"
//#include "../LataleGameLogic/TeamLvFactorList.h"



// PC로그인시 서버가 보내주는 PC가 소속된 길드정보
//GUILD_SC_PCGUILD,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// PCGUILD			stPCGuild;							// 캐릭터 길드정보
void CPCMain::SendPacket_GUILD_SC_PCGUILD(CPC* pPC)
{
	CPacketComposer packet(GUILD_SC_PCGUILD);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(pPC->GetGuild(), sizeof(PCGUILD));
	SENDPACKET2(pPC, packet);
}

// 일반 길드정보
//GUILD_GM_GUILD_COMMON,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// INT32			iGNum;								// 길드DBNum
void CPCMain::SendPacket_GUILD_GM_GUILD_COMMON(CPC* pPC, INT32 iGNum)
{
	CPacketComposer packet(GUILD_GM_GUILD_COMMON);
	packet.PushBack(pPC->GetID());
	packet.PushBack(iGNum);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 일반 길드정보
//GUILD_SC_GUILD_COMMON,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디
// GUILD_COMMON		stGuildCommon;						// 일반 길드정보
void CPCMain::SendPacket_GUILD_SC_GUILD_COMMON(CPC* pPC, GLOBAL_STRING_ID ErrorID, GUILD_COMMON* pGuildCommon)
{
	CPacketComposer packet(GUILD_SC_GUILD_COMMON);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	if(0 == ErrorID) // 성공이면
	{
		packet.PushBack(pGuildCommon, sizeof(GUILD_COMMON));
	}
	SENDPACKET2(pPC, packet);
}

// 길드 멤버 리스트
//GUILD_GM_MEMBERLIST,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// INT32			iGNum;								// 길드DBNum
void CPCMain::SendPacket_GUILD_GM_MEMBERLIST(CPC* pPC, INT32 iGNum)
{
	CPacketComposer packet(GUILD_GM_MEMBERLIST);
	packet.PushBack(pPC->GetID());
	packet.PushBack(iGNum);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 길드 멤버 리스트
//GUILD_SC_MEMBERLIST,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디
// INT32			iMemberCnt;							// 길드 멤버수
// GUILD_MEMBER		stGuildMember;						// 길드 멤버정보
// ...
void CPCMain::SendPacket_GUILD_SC_MEMBERLIST(CPC* pPC, GLOBAL_STRING_ID ErrorID, INT32 iMemberCnt, GUILD_MEMBER* pGuildMember)
{
	CPacketComposer packet(GUILD_SC_MEMBERLIST);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	if(0 == ErrorID) // 성공이면
	{
		packet.PushBack(iMemberCnt);
		for(int i=0; i<iMemberCnt; i++)
		{
			packet.PushBack(&pGuildMember[i], sizeof(GUILD_MEMBER));
		}
	}
	SENDPACKET2(pPC, packet);
}

// 길드 생성을 위한 길드명 예약(동일한 길드명이 있는지 검사)
//GUILD_GM_RESERVENAME,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// GUILD			stGuild;							// 클라이언트가 보낸 길드정보
void CPCMain::SendPacket_GUILD_GM_RESERVENAME(CPC* pPC, GUILD* pGuild)
{
	CPacketComposer packet(GUILD_GM_RESERVENAME);
	packet.PushBack(pPC->GetID());
	packet.PushBack(pGuild, sizeof(GUILD));
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 길드 생성(To DB)
//GUILD_SD_CREATE,
// INSTANCE_ID		InstanceID;							// PC의 키
// CHARID			CharID;								// PC의 DB키
// UINT8			byGrade;							// 직책
// GUILD			stGuild;							// 길드정보
// INT64			iRemainEly;							// 수정된 돈
// int				iDBPCDelItemCnt;					// 삭제용 DB아이템 정보 개수
// DBPCItem			stDBPCDelItem;						// 삭제용 DB아이템 정보
// ...													// 삭제용 DB아이템 정보 개수만큼
void CPCMain::SendPacket_GUILD_SD_CREATE(CPC* pPC, UINT8 byGrade, GUILD* pGuild, INT64 iRemainEly, int iDBPCDelItemCnt, DBPCItem* pDBPCDelItem)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(GUILD_SD_CREATE);
	pMsg->PushBack(pPC->GetID());
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(byGrade);
	pMsg->PushBack(pGuild, sizeof(GUILD));
	pMsg->PushBack(iRemainEly);
	pMsg->PushBack(iDBPCDelItemCnt);
	for(int i=0; i<iDBPCDelItemCnt; i++)
	{
		pMsg->PushBack(&pDBPCDelItem[i], sizeof(DBPCItem));
	}
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// 길드 생성(From DB)
//GUILD_DS_CREATE,
// INSTANCE_ID		InstanceID;							// PC의 키
// UINT8			byResult;							// 성공/실패
// UINT8			byGrade;							// 직책
// GUILD			stGuild;							// 길드정보(iGNum을 채워서 보냄)
// INT64			iRemainEly;							// 수정된 돈
// int				iDBPCDelItemCnt;					// 삭제용 DB아이템 정보 개수
// DBPCItem			stDBPCDelItem;						// 삭제용 DB아이템 정보
// ...													// 삭제용 DB아이템 정보 개수만큼
void CPCMain::SendPacket_GUILD_DS_CREATE(INSTANCE_ID InstanceID, UINT8 uiResult, UINT8 byGrade, GUILD* pGuild, INT64 iRemainEly, int iDBPCDelItemCnt, DBPCItem* pDBPCDelItem)
{
	CPacketComposer packet(GUILD_DS_CREATE);
	packet.PushBack(InstanceID);
	packet.PushBack(uiResult);
	packet.PushBack(byGrade);
	packet.PushBack(pGuild, sizeof(GUILD));
	packet.PushBack(iRemainEly);
	packet.PushBack(iDBPCDelItemCnt);
	for(int i=0; i<iDBPCDelItemCnt; i++)
	{
		packet.PushBack(&pDBPCDelItem[i], sizeof(DBPCItem));
	}
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

// 길드 생성결과(DB에 길드생성이 성공/실패 하였으므로 예약한 길드명에 데이터를 채우던가 예약을 취소하라고 보냅니다.)
//GUILD_GM_CREATE,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// GUILD			stGuild;							// 길드정보
// UINT8			byResult;							// 성공/실패
// GUILD_MEMBER		stGuildMember;						// 길드마스터의 멤버정보
void CPCMain::SendPacket_GUILD_GM_CREATE(CPC* pPC, GUILD* pGuild, UINT8 byResult, GUILD_MEMBER* pGuildMember)
{
	CPacketComposer packet(GUILD_GM_CREATE);
	packet.PushBack(pPC->GetID());
	packet.PushBack(pGuild, sizeof(GUILD));
	packet.PushBack(byResult);
	if(0 < byResult) // 성공이면
	{
		packet.PushBack(pGuildMember, sizeof(GUILD_MEMBER));
	}
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 길드 생성(성공시 브로드캐스트되어야함)
//GUILD_SC_CREATE,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디
// PCGUILD			stPCGuild;							// 캐릭터 길드정보
void CPCMain::SendPacket_GUILD_SC_CREATE(CPC* pPC, GLOBAL_STRING_ID ErrorID, PCGUILD* pPCGuild)
{
	CPacketComposer packet(GUILD_SC_CREATE);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	if(0 == ErrorID) // 성공이면
	{
		packet.PushBack(pPCGuild, sizeof(PCGUILD));
		BroadCastPacket(pPC, packet);
	}
	else
	{
		SENDPACKET2(pPC, packet);
	}
}

// 길드 파괴
//GUILD_GM_DESTROY,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// INT32			iGNum;								// 길드DBNum
void CPCMain::SendPacket_GUILD_GM_DESTROY(CPC* pPC, INT32 iGNum)
{
	CPacketComposer packet(GUILD_GM_DESTROY);
	packet.PushBack(pPC->GetID());
	packet.PushBack(iGNum);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 길드 파괴(성공시 브로드캐스트되어야함(주변사람들이 길드가 사라졌다는것을 알아야함). 길드원은 이미 길마만 남은 상황이므로 고려하지 않음)
//GUILD_SC_DESTROY,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디
void CPCMain::SendPacket_GUILD_SC_DESTROY(CPC* pPC, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer packet(GUILD_SC_DESTROY);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	if(0 == ErrorID) // 성공이면
	{
		BroadCastPacket(pPC, packet);
	}
	else
	{
		SENDPACKET2(pPC, packet);
	}
}

// 길드 슬로건 수정
//GUILD_GM_UPDATE_SLOGAN,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// INT32			iGNum;								// 길드DBNum
// char				szGSlogan[GUILD_MAX_SLOGAN+1];		// 길드슬로건
void CPCMain::SendPacket_GUILD_GM_UPDATE_SLOGAN(CPC* pPC, INT32 iGNum, char* pszGSlogan)
{
	CPacketComposer packet(GUILD_GM_UPDATE_SLOGAN);
	packet.PushBack(pPC->GetID());
	packet.PushBack(iGNum);
	packet.PushBack(pszGSlogan, GUILD_MAX_SLOGAN+1);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 길드 슬로건 수정
//GUILD_SC_UPDATE_SLOGAN,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디
void CPCMain::SendPacket_GUILD_SC_UPDATE_SLOGAN(CPC* pPC, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer packet(GUILD_SC_UPDATE_SLOGAN);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	SENDPACKET2(pPC, packet);
}

// 멤버정보변경 메세지
//GUILD_SC_MSG_MEMBER,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// UINT8			byMemberMsgType;					// 멤버메세지타입(0:가입, 1:탈퇴, 2:강퇴, 3:직위변동, 4:로그인, 5:로그아웃)
// GUILD_MEMBER		stGuildMember;						// 멤버정보
void CPCMain::SendPacket_GUILD_SC_MSG_MEMBER(CPC* pPC, UINT8 byMemberMsgType, GUILD_MEMBER* pGuildMember)
{
	CPacketComposer packet(GUILD_SC_MSG_MEMBER);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(byMemberMsgType);
	packet.PushBack(pGuildMember, sizeof(GUILD_MEMBER));
	SENDPACKET2(pPC, packet);
}

// 길드정보변경 메세지
//GUILD_SC_MSG_GUILD,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// UINT8			byGuildMsgType;						// 길드메세지타입(0:슬로건변경, 1:랭크변경)
// GUILD_COMMON		stGuildCommon;						// 일반적인 길드정보
void CPCMain::SendPacket_GUILD_SC_MSG_GUILD(CPC* pPC, UINT8 byGuildMsgType, GUILD_COMMON* pGuildCommon)
{
	CPacketComposer packet(GUILD_SC_MSG_GUILD);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(byGuildMsgType);
	packet.PushBack(pGuildCommon, sizeof(GUILD_COMMON));
	SENDPACKET2(pPC, packet);
}

// 길드초대
//GUILD_GM_REQUEST,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// INT32			iGNum;								// 길드DBNum
// char				szRcvCharName[LEN_NAME+1];			// 대상자이름
void CPCMain::SendPacket_GUILD_GM_REQUEST(CPC* pPC, INT32 iGNum, char* pszRcvCharName)
{
	CPacketComposer packet(GUILD_GM_REQUEST);
	packet.PushBack(pPC->GetID());
	packet.PushBack(iGNum);
	packet.PushBack(pszRcvCharName, LEN_NAME+1);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 길드초대 결과. 에러인경우는 요청자에게만 송신, 성공인경우는 대상자에게만 송신. szCharName(에러인경우는 대상자명, 성공인경우는 요청자명)
//GUILD_SC_REQUEST,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// char				szGName[GUILD_MAX_NAME+1];			// 길드명
// char				szCharName[LEN_NAME+1];				// 성공인 경우는 요청자명, 실패인 경우는 대상자명
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디(0이면 에러없음)
void CPCMain::SendPacket_GUILD_SC_REQUEST(CPC* pPC, char* pszGName, char* pszCharName, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer packet(GUILD_SC_REQUEST);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(pszGName, GUILD_MAX_NAME+1);
	packet.PushBack(pszCharName, LEN_NAME+1);
	packet.PushBack(ErrorID);
	SENDPACKET2(pPC, packet);
}

// 길드참여
//GUILD_GM_JOIN,
// INSTANCE_ID		RcvPCIID;							// 응답자의 InstanceID
// INT32			iGNum;								// 길드DBNum
// GUILD_MEMBER		stGuildMember;						// 응답자의 멤버정보
void CPCMain::SendPacket_GUILD_GM_JOIN(CPC* pPC, INT32 iGNum, GUILD_MEMBER* pGuildMember)
{
	CPacketComposer packet(GUILD_GM_JOIN);
	packet.PushBack(pPC->GetID());
	packet.PushBack(iGNum);
	packet.PushBack(pGuildMember, sizeof(GUILD_MEMBER));
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 길드참여응답
//GUILD_SC_JOIN,		// 실패면 대상자에게 송신, 성공이면 주변에 브로드캐스팅
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디(0이면 에러없음)
// PCGUILD			stPCGuild;							// 캐릭터 길드정보
void CPCMain::SendPacket_GUILD_SC_JOIN(CPC* pPC, GLOBAL_STRING_ID ErrorID, PCGUILD* pPCGuild)
{
	CPacketComposer packet(GUILD_SC_JOIN);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	if(0 == ErrorID) // 성공이면
	{
		packet.PushBack(pPCGuild, sizeof(PCGUILD));
		BroadCastPacket(pPC, packet);
	}
	else
	{
		SENDPACKET2(pPC, packet);
	}
}

// 길드탈퇴
//GUILD_GM_SECEDE,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// INT32			iGNum;								// 길드DBNum
// INT32			iActCharID;							// 요청자의 DBNum
void CPCMain::SendPacket_GUILD_GM_SECEDE(CPC* pPC, INT32 iGNum, INT32 iActCharID)
{
	CPacketComposer packet(GUILD_GM_SECEDE);
	packet.PushBack(pPC->GetID());
	packet.PushBack(iGNum);
	packet.PushBack(iActCharID);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 길드탈퇴 결과.
//GUILD_SC_SECEDE,	// 성공시 주위에 브로드캐스팅되어야함. 
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디(0이면 에러없음)
void CPCMain::SendPacket_GUILD_SC_SECEDE(CPC* pPC, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer packet(GUILD_SC_SECEDE);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	if(0 == ErrorID) // 성공이면
	{
		BroadCastPacket(pPC, packet);
	}
	else
	{
		SENDPACKET2(pPC, packet);
	}
}

// 길드강퇴
//GUILD_GM_EXPEL,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// INT32			iGNum;								// 길드DBNum
// INT32			iActCharID;							// 강퇴요청자의 DBNum(권한검사필요함)
// INT32			iRcvCharID;							// 강퇴대상자의 DBNum
void CPCMain::SendPacket_GUILD_GM_EXPEL(CPC* pPC, INT32 iGNum, INT32 iActCharID, INT32 iRcvCharID)
{
	CPacketComposer packet(GUILD_GM_EXPEL);
	packet.PushBack(pPC->GetID());
	packet.PushBack(iGNum);
	packet.PushBack(iActCharID);
	packet.PushBack(iRcvCharID);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 길드강퇴결과
//GUILD_SC_EXPEL,		// 요청자에게 보내는 요청에 대한 결과
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디(0이면 에러없음)
void CPCMain::SendPacket_GUILD_SC_EXPEL(CPC* pPC, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer packet(GUILD_SC_EXPEL);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	SENDPACKET2(pPC, packet);
}

// 길드강퇴결과
//GUILD_SC_EXPEL_ME,	// 강퇴대상자 주위에게 송신(강퇴대상자의 길드가 사라져야하므로).
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
void CPCMain::SendPacket_GUILD_SC_EXPEL_ME(CPC* pPC)
{
	CPacketComposer packet(GUILD_SC_EXPEL_ME);
	packet.PushBack(pPC->GetGUID());
	BroadCastPacket(pPC, packet);
}

// 직책변경
//GUILD_GM_CHANGEGRADE,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// INT32			iGNum;								// 길드DBNum
// INT32			iActCharID;							// 직책변경요청자의 DBNum(권한검사필요함)
// INT32			iRcvCharID;							// 직책변경대상자의 DBNum
// UINT8			byGrade;							// 변경 직책
void CPCMain::SendPacket_GUILD_GM_CHANGEGRADE(CPC* pPC, INT32 iGNum, INT32 iActCharID, INT32 iRcvCharID, UINT8 byGrade)
{
	CPacketComposer packet(GUILD_GM_CHANGEGRADE);
	packet.PushBack(pPC->GetID());
	packet.PushBack(iGNum);
	packet.PushBack(iActCharID);
	packet.PushBack(iRcvCharID);
	packet.PushBack(byGrade);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 직책변경
//GUILD_SC_CHANGEGRADE, // 요청자에게 보내는 요청에 대한 결과
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디(0이면 에러없음)
void CPCMain::SendPacket_GUILD_SC_CHANGEGRADE(CPC* pPC, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer packet(GUILD_SC_CHANGEGRADE);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	SENDPACKET2(pPC, packet);
}

// 직책변경
//GUILD_SC_CHANGEGRADE_ME, // 대상자에게 보내는 통보패킷. 직책은 보여지는 정보가 아니므로 브로드캐스팅하지 않음
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// UINT8			byGrade;							// 변경 직책
void CPCMain::SendPacket_GUILD_SC_CHANGEGRADE_ME(CPC* pPC, UINT8 byGrade)
{
	CPacketComposer packet(GUILD_SC_CHANGEGRADE_ME);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(byGrade);
	SENDPACKET2(pPC, packet);
}

// 길드권한위임
//GUILD_GM_CHANGEMASTER,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// INT32			iGNum;								// 길드DBNum
// INT32			iActCharID;							// 길드마스터캐릭터DB키
// INT32			iRcvCharID;							// 대상자캐릭터DB키
void CPCMain::SendPacket_GUILD_GM_CHANGEMASTER(CPC* pPC, INT32 iGNum, INT32 iActCharID, INT32 iRcvCharID)
{
	CPacketComposer packet(GUILD_GM_CHANGEMASTER);
	packet.PushBack(pPC->GetID());
	packet.PushBack(iGNum);
	packet.PushBack(iActCharID);
	packet.PushBack(iRcvCharID);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 요청자에게 보내는 길드권한위임 결과. 에러인경우는 요청자에게만 송신, 성공인경우는 요청자주변에 브로드캐스팅(예전길마의 길드탈퇴를 주변사람들에게 알리는 목적)
//GUILD_SC_CHANGEMASTER,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디(0이면 에러없음)
void CPCMain::SendPacket_GUILD_SC_CHANGEMASTER(CPC* pPC, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer packet(GUILD_SC_CHANGEMASTER);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	if(0 == ErrorID) // 성공이면
	{
		BroadCastPacket(pPC, packet);
	}
	else
	{
		SENDPACKET2(pPC, packet);
	}
}

// 대상자에게 보내는 길드권한위임 결과. 길마직급으로 변경이 필요하게되면 여기서 처리해야합니다. 현재는 길드정보창에만 길마직급액션이 몰려있어서 필요없음.
//GUILD_SC_CHANGEMASTER_ME,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
void CPCMain::SendPacket_GUILD_SC_CHANGEMASTER_ME(CPC* pPC)
{
	CPacketComposer packet(GUILD_SC_CHANGEMASTER_ME);
	packet.PushBack(pPC->GetGUID());
	SENDPACKET2(pPC, packet);
}

// 묘목심기. 묘목심기가 가능한지 MS에 문의합니다.
//GUILD_GM_CHECKPLANT,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// UINT32			uiActIndunID;						// 요청자의 인던아이디(인던액션블록을 해제하기 위해서 필요함)
// INT32			iGNum;								// 길드DBNum
// UINT32			uiCropID;							// 묘목아이디
void CPCMain::SendPacket_GUILD_GM_CHECKPLANT(CPC* pPC, UINT32 uiIndunID, INT32 iGNum, UINT32 uiCropID, TRASH_ITEM* pConsumeItem)
{
	CPacketComposer packet(GUILD_GM_CHECKPLANT);
	packet.PushBack(pPC->GetID());
	packet.PushBack(uiIndunID);
	packet.PushBack(iGNum);
	packet.PushBack(uiCropID);
	packet.PushBack(pConsumeItem, sizeof(TRASH_ITEM));
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 묘목심기(To DB)
//GUILD_SD_PLANT,
// CHARID			CharID;								// PC의 DB키
// INT32			iGNum;								// 길드DBNum
// UINT32			uiCropID;							// 묘목아이디
// INT32			iRemainTime;						// 남은시간
// DBPCItem			stDBPCDelItem;						// 삭제용 DB아이템 정보
void CPCMain::SendPacket_GUILD_SD_PLANT(CPC* pPC, INT32 iGNum, UINT32 uiCropID, INT32 iRemainTime, DBPCItem* pDBPCDelItem)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(GUILD_SD_PLANT);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(iGNum);
	pMsg->PushBack(uiCropID);
	pMsg->PushBack(iRemainTime);
	pMsg->PushBack(pDBPCDelItem, sizeof(DBPCItem));
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// 묘목심기. 게임서버에서 디비처리하고 통보합니다. 길드메세지를 길드원들에게 브로드캐스트합니다.
//GUILD_GM_PLANT,
// INT32			iGNum;								// 길드DBNum
// UINT32			uiCropID;							// 묘목아이디
// INT32			iRemainTime;						// 남은 시간
void CPCMain::SendPacket_GUILD_GM_PLANT(CPC* pPC, INT32 iGNum, UINT32 uiCropID, INT32 iRemainTime)
{
	CPacketComposer packet(GUILD_GM_PLANT);
	packet.PushBack(iGNum);
	packet.PushBack(uiCropID);
	packet.PushBack(iRemainTime);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 묘목심기 결과. 주변에 브로드캐스트합니다.(단, 길드방에서만 가능한 액션이고 길드방은 전체가 브로드캐스트영역으로 설정한다고 약속됨.)
//GUILD_SC_PLANT,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디(0이면 에러없음)
// UINT32			uiCropID;							// 묘목아이디
void CPCMain::SendPacket_GUILD_SC_PLANT(CPC* pPC, GLOBAL_STRING_ID ErrorID, UINT32 uiCropID)
{
	CPacketComposer packet(GUILD_SC_PLANT);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	if(0 == ErrorID) // 성공이면
	{
		packet.PushBack(uiCropID);
		BroadCastPacket(pPC, packet);
	}
	else
	{
		SENDPACKET2(pPC, packet);
	}
}

// 묘목뽑기. DB에서 묘목정보를 초기화합니다.
//GUILD_GM_GRUB,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// UINT32			uiActIndunID;						// 요청자의 인던아이디(인던액션블록을 해제하기 위해서 필요함)
// INT32			iGNum;								// 길드DBNum
void CPCMain::SendPacket_GUILD_GM_GRUB(CPC* pPC, UINT32 uiIndunID, INT32 iGNum)
{
	CPacketComposer packet(GUILD_GM_GRUB);
	packet.PushBack(pPC->GetID());
	packet.PushBack(uiIndunID);
	packet.PushBack(iGNum);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 묘목뽑기 결과. 주변에 브로드캐스트합니다.(단, 길드방에서만 가능한 액션이고 길드방은 전체가 브로드캐스트영역으로 설정한다고 약속됨.)
//GUILD_SC_GRUB,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디(0이면 에러없음)
void CPCMain::SendPacket_GUILD_SC_GRUB(CPC* pPC, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer packet(GUILD_SC_GRUB);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	if(0 == ErrorID) // 성공이면
	{
		BroadCastPacket(pPC, packet);
	}
	else
	{
		SENDPACKET2(pPC, packet);
	}
}

// 비료/촉진제 주기. 비료/촉진제 주기가 가능한지 MS에 문의합니다.
//GUILD_GM_CHECKNOURISH,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// UINT32			uiActIndunID;						// 요청자의 인던아이디(인던액션블록을 해제하기 위해서 필요함)
// INT32			iGNum;								// 길드DBNum
// UINT32			uiBoosterID;						// 비료/촉진제아이디
// UINT8			byBoosterType;						// 비료/촉진제 타입(1:비료, 2:촉진제)
// UINT32			uiBoosterTime;						// 적용시간
void CPCMain::SendPacket_GUILD_GM_CHECKNOURISH(CPC* pPC, UINT32 uiIndunID, INT32 iGNum, UINT32 uiBoosterID, UINT8 byBoosterType, UINT32 uiBoosterTime, TRASH_ITEM* pConsumeItem)
{
	CPacketComposer packet(GUILD_GM_CHECKNOURISH);
	packet.PushBack(pPC->GetID());
	packet.PushBack(uiIndunID);
	packet.PushBack(iGNum);
	packet.PushBack(uiBoosterID);
	packet.PushBack(byBoosterType);
	packet.PushBack(uiBoosterTime);
	packet.PushBack(pConsumeItem, sizeof(TRASH_ITEM));
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 비료/촉진제 주기(To DB). 인던서버에서는 캐릭터의 아이템정보만 삭제합니다.
//GUILD_SD_NOURISH,
// CHARID			CharID;								// PC의 DB키
// DBPCItem			stDBPCDelItem;						// 삭제용 DB아이템 정보
void CPCMain::SendPacket_GUILD_SD_NOURISH(CPC* pPC, DBPCItem* pDBPCDelItem)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(GUILD_SD_NOURISH);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(pDBPCDelItem, sizeof(DBPCItem));
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// 비료/촉진제 주기. 묘목의 시간정보를 DB에 저장하고 메모리를 수정합니다.
//GUILD_GM_NOURISH,
// INT32			iGNum;								// 길드DBNum
// UINT8			byBoosterType;						// 비료/촉진제 타입(1:비료, 2:촉진제)
// UINT32			uiBoosterTime;						// 적용시간
void CPCMain::SendPacket_GUILD_GM_NOURISH(CPC* pPC, INT32 iGNum, UINT8 byBoosterType, UINT32 uiBoosterTime)
{
	CPacketComposer packet(GUILD_GM_NOURISH);
	packet.PushBack(iGNum);
	packet.PushBack(byBoosterType);
	packet.PushBack(uiBoosterTime);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 비료/촉진제 주기 결과. 주변에 브로드캐스트합니다.(단, 길드방에서만 가능한 액션이고 길드방은 전체가 브로드캐스트영역으로 설정한다고 약속됨.)
//GUILD_SC_NOURISH,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디(0이면 에러없음)
// UINT32			uiRemainTime;						// 현재시간과 비교하여 계산된 성장완료까지 남은시간(초단위)
// UINT32			uiNourishTime;						// 현재시간과 비교하여 계산된 비료를 먹을 시간(초단위)
// UINT32			uiHastenSumTime;					// 촉진제 누적시간
void CPCMain::SendPacket_GUILD_SC_NOURISH(CPC* pPC, GLOBAL_STRING_ID ErrorID, UINT32 uiRemainTime, UINT32 uiNourishTime, UINT32 uiHastenSumTime)
{
	CPacketComposer packet(GUILD_SC_NOURISH);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	if(0 == ErrorID) // 성공이면
	{
		packet.PushBack(uiRemainTime);
		packet.PushBack(uiNourishTime);
		packet.PushBack(uiHastenSumTime);
		BroadCastPacket(pPC, packet);
	}
	else
	{
		SENDPACKET2(pPC, packet);
	}
}


// 묘목성장완료. 길드방내의 모든 PC에게 브로드캐스트합니다.
//GUILD_SC_GROWTHCROP,
void CPCMain::SendPacket_GUILD_SC_GROWTHCROP(UINT32 uiIndunID)
{
	CIndun* pIndun = GetIndunMgr()->Find(uiIndunID);
	if(!pIndun) return;

	UINT32 uiSendPCIID = 0;
	for(STL_IndunMemberList_i it=pIndun->GetIndunMemberList()->begin(); it!=pIndun->GetIndunMemberList()->end(); ++it)
	{
		uiSendPCIID = (*it).second;
		if(0 < uiSendPCIID)
		{
			CPC* pPC = GetPCMgr()->Find(uiSendPCIID);
			CLTAutoPtr<CPC> apPC(pPC);
			if(pPC)
			{
				// 인던아이디를 검사(노파심)
				if(pPC->GetIndunID() != uiIndunID) continue;

				CPacketComposer packet(GUILD_SC_GROWTHCROP);
				SENDPACKET2(pPC,packet);
			}
		}
	}
}

// 랭크업. 랭크업이 가능한지 MS에 문의합니다.
//GUILD_GM_CHECKRANKUP,
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// UINT32			uiActIndunID;						// 요청자의 인던아이디(인던액션블록을 해제하기 위해서 필요함)
// INT32			iGNum;								// 길드DBNum
// INT32			iRankUpPoint;						// 길드랭크업을 위한 길드포인트
// UINT8			byNewGRank;							// New길드랭크
// TRASH_ITEM		stConsumeItem;						// 소모아이템위치
void CPCMain::SendPacket_GUILD_GM_CHECKRANKUP(CPC* pPC, UINT32 uiIndunID, INT32 iGNum, INT32 iRankUpPoint, UINT8 byNewGRank, TRASH_ITEM* pConsumeItem)
{
	CPacketComposer packet(GUILD_GM_CHECKRANKUP);
	packet.PushBack(pPC->GetID());
	packet.PushBack(uiIndunID);
	packet.PushBack(iGNum);
	packet.PushBack(iRankUpPoint);
	packet.PushBack(byNewGRank);
	packet.PushBack(pConsumeItem, sizeof(TRASH_ITEM));
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 랭크업(To DB)
//GUILD_SD_RANKUP,
// CHARID			CharID;								// PC의 DB키
// INT32			iGNum;								// 길드DBNum
// UINT8			byGRank;							// New길드랭크
// INT64			iRemainEly;							// 수정된 돈
// DBPCItem			stDBPCDelItem;						// 삭제용 DB아이템 정보
void CPCMain::SendPacket_GUILD_SD_RANKUP(CPC* pPC, INT32 iGNum, UINT8 byGRank, INT64 iRemainEly, DBPCItem* pDBPCDelItem)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(GUILD_SD_RANKUP);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(iGNum);
	pMsg->PushBack(byGRank);
	pMsg->PushBack(iRemainEly);
	pMsg->PushBack(pDBPCDelItem, sizeof(DBPCItem));
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// 랭크업. 게임서버에서 디비처리하고 통보합니다.
//GUILD_GM_RANKUP,
// INT32			iGNum;								// 길드DBNum
// UINT8			byNewGRank;							// New길드랭크
void CPCMain::SendPacket_GUILD_GM_RANKUP(CPC* pPC, INT32 iGNum, UINT8 byNewGRank)
{
	CPacketComposer packet(GUILD_GM_RANKUP);
	packet.PushBack(iGNum);
	packet.PushBack(byNewGRank);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 랭크업. 길드원주변에 브로드캐스팅하지 않습니다.(2007.08.13 dhpark 유명상팀장이 결정)
//GUILD_SC_RANKUP,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디(0이면 에러없음)
// INT32			iGNum;								// 길드DBNum
// UINT8			byNewGRank;							// New길드랭크
void CPCMain::SendPacket_GUILD_SC_RANKUP(CPC* pPC, GLOBAL_STRING_ID ErrorID, INT32 iGNum, UINT8 byNewGRank)
{
	CPacketComposer packet(GUILD_SC_RANKUP);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	if(0 == ErrorID) // 성공이면
	{
		packet.PushBack(iGNum);
		packet.PushBack(byNewGRank);
	}
	SENDPACKET2(pPC, packet);
}

// 길드포인트 갱신(To DB)
//GUILD_SD_GPOINT,
// CHARID			CharID;								// PC의 DB키
// INT32			iGNum;								// 길드DBNum
// INT32			iGPoint;							// 길드포인트
void CPCMain::SendPacket_GUILD_SD_GPOINT(CPC* pPC, INT32 iGNum, INT32 iGPoint)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(GUILD_SD_GPOINT);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(iGNum);
	pMsg->PushBack(iGPoint);
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// 길드포인트 갱신요청
//GUILD_GM_GPOINT,
// INT32			iGNum;								// 길드DBNum
// INT32			iCharID;							// 캐릭터DBNum
// INT32			iGPoint;							// 길드포인트
void CPCMain::SendPacket_GUILD_GM_GPOINT(CPC* pPC, INT32 iGNum, INT32 iGPoint)
{
	CPacketComposer packet(GUILD_GM_GPOINT);
	packet.PushBack(iGNum);
	packet.PushBack(pPC->GetCharID());
	packet.PushBack(iGPoint);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 길드마크변경(To DB)
//GUILD_SD_CHANGEMARK,
// CHARID			CharID;								// PC의 DB키
// INT32			iGNum;								// 길드DBNum
// UINT8			arrGMark[3];						// 길드마크
// INT64			iRemainEly;							// 수정된 돈
// DBPCItem			stDBPCDelItem;						// 삭제용 DB아이템 정보
void CPCMain::SendPacket_GUILD_SD_CHANGEMARK(CPC* pPC, INT32 iGNum, UINT8* pGMark, INT64 iRemainEly, DBPCItem* pDBPCDelItem)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(GUILD_SD_CHANGEMARK);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(iGNum);
	pMsg->PushBack(pGMark, sizeof(UINT8)*3);
	pMsg->PushBack(iRemainEly);
	pMsg->PushBack(pDBPCDelItem, sizeof(DBPCItem));
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// 길드마크변경. 게임서버에서 디비처리하고 통보합니다.
//GUILD_GM_CHANGEMARK,
// INT32			iGNum;								// 길드DBNum
// UINT8			arrGMark[3];						// 길드마크
void CPCMain::SendPacket_GUILD_GM_CHANGEMARK(CPC* pPC, INT32 iGNum, UINT8* pGMark)
{
	CPacketComposer packet(GUILD_GM_CHANGEMARK);
	packet.PushBack(iGNum);
	packet.PushBack(pGMark, sizeof(UINT8)*3);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 길드마크변경. 길드원주변에 브로드캐스팅하지 않습니다.(2007.08.13 dhpark 유명상팀장이 결정)
//GUILD_SC_CHANGEMARK,
// GU_ID			ObjectGUID;							// 게임오브젝트아이디
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디(0이면 에러없음)
// INT32			iGNum;								// 길드DBNum
// UINT8			arrGMark[3];						// 길드마크
void CPCMain::SendPacket_GUILD_SC_CHANGEMARK(CPC* pPC, GLOBAL_STRING_ID ErrorID, INT32 iGNum, UINT8* pGMark)
{
	CPacketComposer packet(GUILD_SC_CHANGEMARK);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	if(0 == ErrorID) // 성공이면
	{
		packet.PushBack(iGNum);
		packet.PushBack(pGMark, sizeof(UINT8)*3);
	}
	SENDPACKET2(pPC, packet);
}






////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.04.15 dhpark
// Note		: 일반 길드정보 요청(길드정보창을 열때)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_GUILD_CS_GUILD_COMMON(CPC* pActPC)
{
	// 상태 검사(Act)
	if(!pActPC->CheckDoing(DOING_PLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_GUILD_COMMON() -- if(!pActPC->CheckDoing(DOING_PLAY)) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID DEFAULT_ERROR_ID : 지금은 그일을 할수없습니다.
		SendPacket_GUILD_SC_GUILD_COMMON(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 길드에 가입되어 있는지 검사
	if(0 == pActPC->GetGuild()->iGNum)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_GUILD_COMMON() -- if(0 == pActPC->GetGuild()->iGNum) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] \n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID DEFAULT_ERROR_ID : 지금은 그일을 할수없습니다.
		SendPacket_GUILD_SC_GUILD_COMMON(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	SendPacket_GUILD_GM_GUILD_COMMON(pActPC, pActPC->GetGuild()->iGNum); // MS에 송신
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.04.16 dhpark
// Note		: 길드 멤버 리스트 요청(길드정보창을 열때)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_GUILD_CS_MEMBERLIST(CPC* pActPC)
{
	// 상태 검사(Act)
	if(!pActPC->CheckDoing(DOING_PLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_MEMBERLIST() -- if(!pActPC->CheckDoing(DOING_PLAY))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID DEFAULT_ERROR_ID : 지금은 그일을 할수없습니다.
		SendPacket_GUILD_SC_MEMBERLIST(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 길드에 가입되어 있는지 검사
	if(0 == pActPC->GetGuild()->iGNum)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_MEMBERLIST() -- if(0 == pActPC->GetGuild()->iGNum) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] \n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID DEFAULT_ERROR_ID : 지금은 그일을 할수없습니다.
		SendPacket_GUILD_SC_MEMBERLIST(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	SendPacket_GUILD_GM_MEMBERLIST(pActPC, pActPC->GetGuild()->iGNum); // MS에 송신
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.04.16 dhpark
// Note		: 길드 생성
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_GUILD_CS_CREATE(CPC *pActPC, char* pszGName, UINT8 byGType, UINT8* pGMark, UINT8 byGRank)
{
	// 상태 검사(Act)
	if(!pActPC->CheckDoing(DOING_CUTIN))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CREATE() -- if(!pActPC->CheckDoing(DOING_CUTIN))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);

		SendPacket_GUILD_SC_CREATE(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 블록중인지 검사
	if(pActPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CREATE() -- if(pActPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->IsBlock());
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_CREATE(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 죽었는지 검사
	if(pActPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CREATE() -- if(pActPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_CREATE(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 길드에 가입되어 있는지 검사
	if(0 != pActPC->GetGuild()->iGNum)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CREATE() -- if(0 != pActPC->GetGuild()->iGNum) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] \n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_GUILD_SC_CREATE(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 길드정보검사
	GUILDINFO* pGuildInfo = GetGuildInfoList()->Find(byGType, byGRank);
	if(!pGuildInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CREATE() -- if(!pGuildInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], byGType = %d, byGRank = %d \n", pActPC->GetName(), pActPC->GetCharID(), byGType, byGRank);
		SC_ERROR(szError);

		SendPacket_GUILD_SC_CREATE(pActPC, DEFAULT_ERROR_ID);
		return;
	}
	
	// Guild Create Require 검사
	if(pActPC->CheckRequire(pGuildInfo->arrRequire_Create, pGuildInfo->iTotalCnt_Require_Create) < LT_COMMAND_NO_ERR)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CREATE() -- if(pActPC->CheckRequire() < LT_COMMAND_NO_ERR) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], byGType = %d, byGRank = %d \n", pActPC->GetName(), pActPC->GetCharID(), byGType, byGRank);
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_CREATE(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 소모 엘리 검사 --- 2008.01.31 Hoony0109
	INT64 iRemainEly = pActPC->GetMoney() - pGuildInfo->iCreateEly;
#ifdef __USE_SAFE_ELY
	if(UNSAFE_ELY(iRemainEly))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CREATE() -- if(UNSAFE_ELY(iRemainEly)) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], byGType = %d, iRemainEly = %d \n", pActPC->GetName(), pActPC->GetCharID(), iRemainEly);
		SC_ERROR(szError);

		SendPacket_GUILD_SC_CREATE(pActPC, DEFAULT_ERROR_ID);
		return;
	}
#endif

	// 블록상태를 설정합니다.
	pActPC->SetBlock();

	// 길드구조체에 클라이언트에서 받은 정보 저장
	GUILD stGuild;
	memset(&stGuild, 0, sizeof(GUILD));
	strcpy(stGuild.szGName, pszGName);
	stGuild.byGType = byGType;
#ifdef __ADD_GUILD_MARK
	stGuild.arrGMark[0] = (UINT8)GUILD_DEFAULT_MARK1;
	stGuild.arrGMark[1] = (UINT8)GUILD_DEFAULT_MARK2;
	stGuild.arrGMark[2] = (UINT8)GUILD_DEFAULT_MARK3;
#else
	stGuild.arrGMark[0] = pGMark[0];
	stGuild.arrGMark[1] = pGMark[1];
#endif
	stGuild.byGRank = byGRank;

	// 길드명 검사 / 예약
	SendPacket_GUILD_GM_RESERVENAME(pActPC, &stGuild); // MS에 송신
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.04.17 dhpark
// Note		: 길드 생성
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_GUILD_SD_CREATE(INSTANCE_ID InstanceID, CHARID iCharID, UINT8 byGrade, GUILD* pGuild, INT64 iRemainEly, int iDBPCDelItemCnt, DBPCItem* pDBPCDelItem)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_SD_CREATE() -- if(!pGameDB)\n");
		SC_ERROR(szError);
		assert(pGameDB);
		return;
	}

	UINT8 uiResult = pGameDB->Ex_Guild_Create(iCharID, byGrade, pGuild, iRemainEly, pDBPCDelItem);
	if(!uiResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_SD_CREATE() -- if(!uiResult)\n");
		SC_ERROR(szError);
		sprintf(szError, "    InstanceID = %d, iCharID = %d, byGrade = %d, iRemainEly = %I64d, iDBPCDelItemCnt = %d \n", InstanceID, iCharID, byGrade, iRemainEly, iDBPCDelItemCnt);
		SC_ERROR(szError);
	}

	SendPacket_GUILD_DS_CREATE(InstanceID, uiResult, byGrade, pGuild, iRemainEly, iDBPCDelItemCnt, pDBPCDelItem);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.04.17 dhpark
// Note		: 길드 생성
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_GUILD_DS_CREATE(CPC* pPC, UINT8 uiResult, UINT8 byGrade, GUILD* pGuild, INT64 iRemainEly, int iDBPCDelItemCnt, DBPCItem* pDBPCDelItem)
{
	// 블록상태를 해제합니다.
	pPC->UnsetBlock();

	if(!uiResult) // 실패
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_DS_CREATE() -- if(!uiResult) *** Fatal Error ***\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iGNum = %d, szGName = %s \n", pPC->GetName(), pPC->GetCharID(), pGuild->iGNum, pGuild->szGName);
		SC_ERROR(szError);

		// 예약된 길드명 제거
		SendPacket_GUILD_GM_CREATE(pPC, pGuild, uiResult);
		// 실패 송신
		SendPacket_GUILD_SC_CREATE(pPC, DEFAULT_ERROR_ID);
		return;
	}

	// 남은돈, 삭제아이템을 메모리에 적용합니다.
	pPC->SetMoney(iRemainEly);

	// Ely 동기화
	STATUS_CHANGE_EX tStatPack = {STATUS_EX_ELY,pPC->GetMoney()};
	SendUpdateStatEx(pPC,1,&tStatPack);

	if(0 < iDBPCDelItemCnt)
	{
		// 삭제될 아이템을 TRASH_ITEM형으로 변환하여 저장(패킷송신을 위해서)
		TRASH_ITEM arrTrashItem[GUILD_MAX_CONSUMPTION_ITEM_CREATE];
		ZeroMemory(arrTrashItem, sizeof(TRASH_ITEM)*GUILD_MAX_CONSUMPTION_ITEM_CREATE);
		if(!MakeTrashItemForQuest(pPC, iDBPCDelItemCnt, pDBPCDelItem, arrTrashItem))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_GUILD_DS_CREATE() -- if(!MakeTrashItemForQuest()) *** Fatal Error ***\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iGNum = %d, szGName = %s \n", pPC->GetName(), pPC->GetCharID(), pGuild->iGNum, pGuild->szGName);
			SC_ERROR(szError);
		
			// *** 주위 : 실패해도 나머지를 진행시켜야만 아이템이 겹치거나 아이템복사가 일어나는것을 방지합니다.
			//SendPacket_GUILD_SC_CREATE(pPC, DEFAULT_ERROR_ID, NULL);
			//return;
		}
		// 삭제 아이템 처리. 삭제는 TRASH_ITEM형을 사용합니다.
		for(int i=0; i<iDBPCDelItemCnt; i++)
		{
			if(0 >= pPC->TrashItem(arrTrashItem[i].iContainerSlot.ContainerType, arrTrashItem[i].iContainerSlot.SlotIndex, arrTrashItem[i].iCount))
			{
				char szError[512] = {0,};
				sprintf(szError, "Proc_GUILD_DS_CREATE() -- if(0 >= pPC->TrashItem()) *** Fatal Error ***\n");
				SC_ERROR(szError);
				sprintf(szError, "    CharName = %s[%d], iGNum = %d, szGName = %s \n", pPC->GetName(), pPC->GetCharID(), pGuild->iGNum, pGuild->szGName);
				SC_ERROR(szError);
		
				// *** 주위 : 실패해도 나머지를 진행시켜야만 아이템이 겹치거나 아이템복사가 일어나는것을 방지합니다.
				//SendPacket_GUILD_SC_CREATE(pPC, DEFAULT_ERROR_ID, NULL);
				//return;
			}
		}
		// 삭제 아이템 리스트를 송신. ITEM_SC_TRASH 사용
		SendPacket_TRASH(pPC, (UINT8)iDBPCDelItemCnt, arrTrashItem);
	}

	// MS에 길드를 생성하도록 명령합니다. 예약한것 삭제도
	GUILD_MEMBER stGuildMember;
	memset(&stGuildMember, 0, sizeof(GUILD_MEMBER));
	
	stGuildMember.iCharID = (INT32)pPC->GetCharID();
	stGuildMember.iUserID = (INT32)pPC->GetUserID();
	strcpy(stGuildMember.szName, pPC->GetName());
	stGuildMember.byClass = (UINT8)pPC->GetClass();
	stGuildMember.wLevel = pPC->GetLevel();
	stGuildMember.wServerID = g_ServerID;
	stGuildMember.byGrade = byGrade;

	SendPacket_GUILD_GM_CREATE(pPC, pGuild, uiResult, &stGuildMember);

	// 송신시는 PCGUILD형으로 송신합니다.
	PCGUILD stPCGuild;
	memset(&stPCGuild, 0, sizeof(PCGUILD));

	stPCGuild.iGNum = pGuild->iGNum;
	strcpy(stPCGuild.szGName, pGuild->szGName);
	stPCGuild.arrGMark[0] = pGuild->arrGMark[0];
	stPCGuild.arrGMark[1] = pGuild->arrGMark[1];
#ifdef __ADD_GUILD_MARK
	stPCGuild.arrGMark[2] = pGuild->arrGMark[2];
#endif
	stPCGuild.byGType = pGuild->byGType;
	stPCGuild.byGRank = pGuild->byGRank;
	stPCGuild.byGrade = byGrade;

	pPC->SetGuild(&stPCGuild);
	
	SendPacket_GUILD_SC_CREATE(pPC, 0, &stPCGuild);

	// 로그
	CPCMain::Log_Char_Etc(pPC,COSPPacket4Log::LOG_CHAR_ETC::GUILD_CREATE,NULL,stPCGuild.iGNum);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.04.18 dhpark
// Note		: 길드 파괴
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_GUILD_CS_DESTROY(CPC* pActPC)
{
	// 상태 검사(Act)
	if(!pActPC->CheckDoing(DOING_CUTIN))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_DESTROY() -- if(!pActPC->CheckDoing(DOING_CUTIN))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);
		return;

		// GLOBAL_STRING_ID DEFAULT_ERROR_ID : 지금은 그일을 할수없습니다.
		SendPacket_GUILD_SC_DESTROY(pActPC, DEFAULT_ERROR_ID);
	}

	// 길드에 가입되어 있는지 검사
	if(0 == pActPC->GetGuild()->iGNum)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_DESTROY() -- if(0 == pActPC->GetGuild()->iGNum) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] \n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID DEFAULT_ERROR_ID
		SendPacket_GUILD_SC_DESTROY(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 길드마스터 등급검사
	if(GUILD_GRADE_MASTER != pActPC->GetGuild()->byGrade)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_DESTROY() -- if(GUILD_GRADE_MASTER != pActPC->GetGuild()->byGrade)) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iGNum = %d, szGName = %s, byGrade = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->iGNum, pActPC->GetGuild()->szGName, pActPC->GetGuild()->byGrade);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID 27000006 : 권한이 없습니다.
		SendPacket_GUILD_SC_DESTROY(pActPC, 27000006);
		return;
	}

	SendPacket_GUILD_GM_DESTROY(pActPC, pActPC->GetGuild()->iGNum); // MS에 송신
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.04.18 dhpark
// Note		: 길드 슬로건 수정
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_GUILD_CS_UPDATE_SLOGAN(CPC* pActPC, char* pszGSlogan)
{
	// 상태 검사(Act)
	if(!pActPC->CheckDoing(DOING_PLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_UPDATE_SLOGAN() -- if(!pActPC->CheckDoing(DOING_PLAY))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID DEFAULT_ERROR_ID : 지금은 그일을 할수없습니다.
		SendPacket_GUILD_SC_UPDATE_SLOGAN(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 길드에 가입되어 있는지 검사
	if(0 == pActPC->GetGuild()->iGNum)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_UPDATE_SLOGAN() -- if(0 == pActPC->GetGuild()->iGNum) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] \n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID DEFAULT_ERROR_ID
		SendPacket_GUILD_SC_UPDATE_SLOGAN(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 권한검사
	if(!GetGuildAuthorityInfoList()->IsAuthority(pActPC->GetGuild()->byGrade, (UINT8)GUILD_AUTHORITY_SLOGAN))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_UPDATE_SLOGAN() -- if(!GetGuildAuthorityInfoList()->IsAuthority()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iGNum = %d, szGName = %s, byGrade = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->iGNum, pActPC->GetGuild()->szGName, pActPC->GetGuild()->byGrade);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID 27000006 : 권한이 없습니다.
		SendPacket_GUILD_SC_UPDATE_SLOGAN(pActPC, 27000006);
		return;
	}

	SendPacket_GUILD_GM_UPDATE_SLOGAN(pActPC, pActPC->GetGuild()->iGNum, pszGSlogan); // MS에 송신
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.04.18 dhpark
// Note		: 길드 초대
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_GUILD_CS_REQUEST(CPC* pActPC, char* pszRcvCharName)
{
	CPC* pRcvPC = GetPCMgr()->Find(pszRcvCharName);
	CLTAutoPtr<CPC> apRcvPC(pRcvPC);
	if(!pRcvPC) // 대상자 상태검사 : 로그아웃
	{
		// 27000033	길드 가입에 실패 했습니다. 채널이 같지 않거나 접속하지 않은 캐릭터입니다. 
		SendPacket_GUILD_SC_REQUEST(pActPC, "", pszRcvCharName, 27000033); // 요청자에게 송신
		return;
	}

	// 2007.12.11 dhpark 자신이 PVP서버에 있는지 검사
	// 같은 채널만 길드요청이 되므로 받는쪽도 같은 채널이므로 검사 패스함. 다른채널도 길드요청 가능해지면 대상에 대한 검사 추가요망
	if(PEERTYPE_SERVER_PS == g_iServerType)
	{
		// GLOBAL_STRING_ID 51000021 : 격투장에 있는 캐릭터들은 사용할 수 없습니다.
		SendPacket_GUILD_SC_REQUEST(pActPC, "", pszRcvCharName, 51000021); // 요청자에게 송신
		return;
	}

	// 상태 검사(Act)
	if(!pActPC->CheckDoing(DOING_PLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_REQUEST() -- if(!pActPC->CheckDoing(DOING_PLAY))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID : 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_REQUEST(pActPC, "", pRcvPC->GetName(), DEFAULT_ERROR_ID); // 요청자에게 송신
		return;
	}

	// 상태 검사(Rcv)
	if(!pRcvPC->CheckDoing(DOING_PLAY))
	{
		//char szError[512] = {0,};
		//sprintf(szError, "Proc_GUILD_CS_REQUEST() -- if(!pRcvPC->CheckDoing(DOING_PLAY | DOING_TRADE))\n");
		//SC_ERROR(szError);
		//sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetDoing());
		//SC_ERROR(szError);

		// GLOBAL_STRING_ID 4000003 : 상대방은 현재 그 일을 할 수 없습니다.
		SendPacket_GUILD_SC_REQUEST(pActPC, "", pRcvPC->GetName(), DEFAULT_ERROR_ID_TARGET); // 요청자에게 송신
		return;
	}

	// 2006.03.09 dhpark 요청자와 대상자가 동일인인지 검사
	if(pActPC->GetCharID() == pRcvPC->GetCharID())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_REQUEST() -- if(pActPC->GetCharID() == pRcvPC->GetCharID()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID 4000003 : 상대방은 현재 그 일을 할 수 없습니다.
		SendPacket_GUILD_SC_REQUEST(pActPC, "", pRcvPC->GetName(), DEFAULT_ERROR_ID_TARGET); // 요청자에게 송신
		return;
	}

	// 요청자가 길드에 가입되어 있지 않은지 검사
	if(0 == pActPC->GetGuild()->iGNum)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_REQUEST() -- if(0 == pActPC->GetGuild()->iGNum) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iGNum = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->iGNum);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID : 요청자가 길드에 가입되어 있지 않습니다.
		SendPacket_GUILD_SC_REQUEST(pActPC, "", pRcvPC->GetName(), DEFAULT_ERROR_ID); // 요청자에게 송신
		return;
	}

	// 요청자가 길드초대 권한이 있는지 검사
	if(!GetGuildAuthorityInfoList()->IsAuthority(pActPC->GetGuild()->byGrade, (UINT8)GUILD_AUTHORITY_REQUEST))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_REQUEST() -- if(!GetGuildAuthorityInfoList()->IsAuthority()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], byGrade = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->byGrade);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID 27000006 : 권한이 없습니다.
		SendPacket_GUILD_SC_REQUEST(pActPC, "", pRcvPC->GetName(), 27000006); // 요청자에게 송신
		return;
	}

	// 대상자가 이미 길드에 가입되어 있는지 검사
	if(0 != pRcvPC->GetGuild()->iGNum)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_REQUEST() -- if(0 != pRcvPC->GetGuild()->iGNum) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iGNum = %d\n", pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetGuild()->iGNum);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID 27000002 : 이미 길드에 가입되어 있습니다. 
		SendPacket_GUILD_SC_REQUEST(pActPC, "", pRcvPC->GetName(), 27000002); // 요청자에게 송신
		return;
	}

	SendPacket_GUILD_GM_REQUEST(pActPC, pActPC->GetGuild()->iGNum, pszRcvCharName); // MS에 송신
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.04.19 dhpark
// Note		: 길드참여응답
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_GUILD_CS_JOIN(CPC* pRcvPC, char* pszActCharName)
{
	CPC* pActPC = GetPCMgr()->Find(pszActCharName);
	CLTAutoPtr<CPC> apActPC(pActPC);
	if(!pActPC) // 요청자 상태검사 : 로그아웃
	{
		// 2007.10.18 dhpark 에러메세지 변경. 중요도 낮음.
		// 27000118 : 조건이 맞지 않아 길드에 가입할 수 없습니다. 
		SendPacket_GUILD_SC_JOIN(pRcvPC, 27000118); // 대상자에게 송신
		return;
	}

	// 상태 검사(Rcv)
	if(!pRcvPC->CheckDoing(DOING_PLAY | DOING_TRADE))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_JOIN() -- if(0 != pRcvPC->GetGuild()->iGNum) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetDoing());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_JOIN(pRcvPC, DEFAULT_ERROR_ID); // 대상자에게 송신
		return;
	}

	// 대상자가 길드에 가입되어 있는지 검사
	if(0 != pRcvPC->GetGuild()->iGNum)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_JOIN() -- if(0 != pRcvPC->GetGuild()->iGNum) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], iGNum = %d \n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetGuild()->iGNum);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_JOIN(pRcvPC, DEFAULT_ERROR_ID); // 대상자에게 송신
		return;
	}

	// 요청자가 길드에 가입되어 있지 않은지 검사
	if(0 == pActPC->GetGuild()->iGNum)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_JOIN() -- if(0 == pActPC->GetGuild()->iGNum) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], iGNum = %d \n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->GetGuild()->iGNum);
		SC_ERROR(szError);

		// 27000028	 길드를 초대한분의 권한이 사라졌습니다. 길드에 가입 할 수 없습니다.
		SendPacket_GUILD_SC_JOIN(pRcvPC, 27000028); // 대상자에게 송신
		return;
	}

	// 요청자의 직책권한 검사
	if(!GetGuildAuthorityInfoList()->IsAuthority(pActPC->GetGuild()->byGrade, (UINT8)GUILD_AUTHORITY_REQUEST))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_JOIN() -- if(!GetGuildAuthorityInfoList()->IsAuthority()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], byGrade = %d \n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->GetGuild()->byGrade);
		SC_ERROR(szError);

		// 27000028	 길드를 초대한분의 권한이 사라졌습니다. 길드에 가입 할 수 없습니다.
		SendPacket_GUILD_SC_JOIN(pRcvPC, 27000028); // 대상자에게 송신
		return;
	}
	
	GUILD_MEMBER stGuildMember;
	memset(&stGuildMember, 0, sizeof(GUILD_MEMBER));
	
	stGuildMember.iCharID = (INT32)pRcvPC->GetCharID();
	stGuildMember.iUserID = (INT32)pRcvPC->GetUserID();
	strcpy(stGuildMember.szName, pRcvPC->GetName());
	stGuildMember.byClass = (UINT8)pRcvPC->GetClass();
	stGuildMember.wLevel = pRcvPC->GetLevel();
	stGuildMember.wServerID = g_ServerID;
	stGuildMember.byGrade = (UINT8)GUILD_GRADE_NO6;

	SendPacket_GUILD_GM_JOIN(pRcvPC, pActPC->GetGuild()->iGNum, &stGuildMember); // MS에 송신
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.04.22 dhpark
// Note		: 길드탈퇴
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_GUILD_CS_SECEDE(CPC* pActPC)
{
	// 상태 검사(Act)
	if(!pActPC->CheckDoing(DOING_PLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_SECEDE() -- if(!pActPC->CheckDoing(DOING_PLAY))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_SECEDE(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 요청자가 길드에 가입되어 있지 않은지 검사
	if(0 == pActPC->GetGuild()->iGNum)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_SECEDE() -- if(0 == pActPC->GetGuild()->iGNum) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], iGNum = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->iGNum);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_SECEDE(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 요청자의 직책권한 검사. 길마는 탈퇴불가
	if(GUILD_GRADE_MASTER == pActPC->GetGuild()->byGrade)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_SECEDE() -- if(GUILD_GRADE_MASTER == pActPC->GetGuild()->byGrade) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], byGrade = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->byGrade);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 27000010	길드 마스터는 탈퇴가 불가능합니다. 권한을 위임하시기 바랍니다. 
		SendPacket_GUILD_SC_SECEDE(pActPC, 27000010);
		return;
	}

	SendPacket_GUILD_GM_SECEDE(pActPC, pActPC->GetGuild()->iGNum, (INT32)pActPC->GetCharID()); // MS에 송신
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.04.22 dhpark
// Note		: 길드강퇴
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_GUILD_CS_EXPEL(CPC* pActPC, INT32 iRcvCharID)
{
	// 상태 검사(Act)
	if(!pActPC->CheckDoing(DOING_PLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_EXPEL() -- if(!pActPC->CheckDoing(DOING_PLAY))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_EXPEL(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 요청자가 길드에 가입되어 있지 않은지 검사
	if(0 == pActPC->GetGuild()->iGNum)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_EXPEL() -- if(0 == pActPC->GetGuild()->iGNum) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], iGNum = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->iGNum);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_EXPEL(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 요청자의 직책권한 검사. 
	if(!GetGuildAuthorityInfoList()->IsAuthority(pActPC->GetGuild()->byGrade, (UINT8)GUILD_AUTHORITY_EXPEL))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_EXPEL() -- if(!GetGuildAuthorityInfoList()->IsAuthority()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], byGrade = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->byGrade);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 27000006	권한이 없습니다. 
		SendPacket_GUILD_SC_EXPEL(pActPC, 27000006);
		return;
	}

	SendPacket_GUILD_GM_EXPEL(pActPC, pActPC->GetGuild()->iGNum, (INT32)pActPC->GetCharID(), iRcvCharID); // MS에 송신
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.04.22 dhpark
// Note		: 직책변경
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_GUILD_CS_CHANGEGRADE(CPC* pActPC, INT32 iRcvCharID, UINT8 byGrade)
{
	// 상태 검사(Act)
	if(!pActPC->CheckDoing(DOING_PLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CHANGEGRADE() -- if(!pActPC->CheckDoing(DOING_PLAY))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_CHANGEGRADE(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 요청자가 길드에 가입되어 있지 않은지 검사
	if(0 == pActPC->GetGuild()->iGNum)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CHANGEGRADE() -- if(0 == pActPC->GetGuild()->iGNum) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], iGNum = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->iGNum);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_CHANGEGRADE(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 요청자의 직책권한 검사. 
	if(!GetGuildAuthorityInfoList()->IsAuthority(pActPC->GetGuild()->byGrade, (UINT8)GUILD_AUTHORITY_GRADE))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CHANGEGRADE() -- if(!GetGuildAuthorityInfoList()->IsAuthority()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], byGrade = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->byGrade);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 27000006	권한이 없습니다. 
		SendPacket_GUILD_SC_CHANGEGRADE(pActPC, 27000006);
		return;
	}

	// 변경할 직책과 요청자의 직책검사. 자신의 하위직책까지만 변경가능
	if(byGrade <= pActPC->GetGuild()->byGrade)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CHANGEGRADE() -- if(byGrade <= pActPC->GetGuild()->byGrade) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], byActGrade = %d, byGrade = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->byGrade, byGrade);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 27000006	권한이 없습니다. 
		SendPacket_GUILD_SC_CHANGEGRADE(pActPC, 27000006);
		return;
	}

	SendPacket_GUILD_GM_CHANGEGRADE(pActPC, pActPC->GetGuild()->iGNum, (INT32)pActPC->GetCharID(), iRcvCharID, byGrade); // MS에 송신
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.08 dhpark
// Note		: 권한위임
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_GUILD_CS_CHANGEMASTER(CPC* pActPC, INT32 iRcvCharID)
{
	CPC* pRcvPC = GetPCMgr()->FindByCharID(iRcvCharID);
	CLTAutoPtr<CPC> apRcvPC(pRcvPC);
	if(!pRcvPC) // 대상자 상태검사 : 로그아웃
	{
		// 27000072	채널이 같지 않거나 접속하지 않은 캐릭터입니다. 
		SendPacket_GUILD_SC_CHANGEMASTER(pActPC, 27000072);
		return;
	}

	// 상태 검사(Act)
	if(!pActPC->CheckDoing(DOING_PLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CHANGEMASTER() -- if(!pActPC->CheckDoing(DOING_PLAY))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_CHANGEMASTER(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 상태 검사(Rcv)
	if(!pRcvPC->CheckDoing(DOING_PLAY))
	{
		//char szError[512] = {0,};
		//sprintf(szError, "Proc_GUILD_CS_CHANGEMASTER() -- if(!pRcvPC->CheckDoing(DOING_PLAY))\n");
		//SC_ERROR(szError);
		//sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetDoing());
		//SC_ERROR(szError);

		// GLOBAL_STRING_ID 4000003 : 상대방은 현재 그 일을 할 수 없습니다.
		SendPacket_GUILD_SC_CHANGEMASTER(pActPC, DEFAULT_ERROR_ID_TARGET);
		return;
	}

	// 요청자와 대상자가 동일인인지 검사
	if(pActPC->GetCharID() == pRcvPC->GetCharID())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_REQUEST() -- if(pActPC->GetCharID() == pRcvPC->GetCharID()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID 4000003 : 상대방은 현재 그 일을 할 수 없습니다.
		SendPacket_GUILD_SC_REQUEST(pActPC, "", pRcvPC->GetName(), DEFAULT_ERROR_ID_TARGET); // 요청자에게 송신
		return;
	}

	// 요청자가 길드에 가입되어 있지 않은지 검사
	if(0 == pActPC->GetGuild()->iGNum)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CHANGEMASTER() -- if(0 == pActPC->GetGuild()->iGNum) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], iGNum = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->iGNum);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_CHANGEMASTER(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 요청자의 직책권한 검사. 
	if(GUILD_GRADE_MASTER != pActPC->GetGuild()->byGrade)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CHANGEMASTER() -- if(GUILD_GRADE_MASTER != pActPC->GetGuild()->byGrade) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], byGrade = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->byGrade);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 27000006	권한이 없습니다. 
		SendPacket_GUILD_SC_CHANGEMASTER(pActPC, 27000006);
		return;
	}

	// 요청자의 길드와 대상자가 길드가 같은지 검사
	if(pActPC->GetGuild()->iGNum != pRcvPC->GetGuild()->iGNum)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CHANGEMASTER() -- if(pActPC->GetGuild()->iGNum != pRcvPC->GetGuild()->iGNum) \n");
		SC_ERROR(szError);
		sprintf(szError, "    RcvName = %s[%d], iActGNum = %d, iRcvGNum = %d \n", pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->GetGuild()->iGNum, pRcvPC->GetGuild()->iGNum);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_CHANGEMASTER(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 대상자의 직책권한 검사. 권한위임의 대상자는 부길마여야함.
	if(GUILD_GRADE_NO2 != pRcvPC->GetGuild()->byGrade)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CHANGEMASTER() -- if(GUILD_GRADE_NO2 != pRcvPC->GetGuild()->byGrade) \n");
		SC_ERROR(szError);
		sprintf(szError, "    RcvName = %s[%d], byGrade = %d \n", pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetGuild()->byGrade);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 27000006	권한이 없습니다. 
		SendPacket_GUILD_SC_CHANGEMASTER(pActPC, 27000006);
		return;
	}

	SendPacket_GUILD_GM_CHANGEMASTER(pActPC, pActPC->GetGuild()->iGNum, (INT32)pActPC->GetCharID(), iRcvCharID); // MS에 송신
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.08 dhpark
// Note		: 묘목심기. 권한LDT에서 설정가능. 단, 길드방에서만 가능
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_GUILD_CS_PLANT(CPC* pActPC, UINT32 uiCropID, TRASH_ITEM* pConsumeItem)
{
	// 상태 검사(Act)
	if(!pActPC->CheckDoing(DOING_PLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_PLANT() -- if(!pActPC->CheckDoing(DOING_PLAY))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_PLANT(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 블록중인지 검사
	if(pActPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_PLANT() -- if(pActPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->IsBlock());
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_PLANT(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 죽었는지 검사
	if(pActPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_PLANT() -- if(pActPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_PLANT(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 요청자가 길드에 가입되어 있지 않은지 검사
	if(0 == pActPC->GetGuild()->iGNum)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_PLANT() -- if(0 == pActPC->GetGuild()->iGNum) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], iGNum = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->iGNum);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_PLANT(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 요청자의 직책권한 검사. 권한LDT에서 가져옴
	if(!GetGuildAuthorityInfoList()->IsAuthority(pActPC->GetGuild()->byGrade, GUILD_AUTHORITY_CROP))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_PLANT() -- if(!GetGuildAuthorityInfoList()->IsAuthority()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], byGrade = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->byGrade);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 27000006	권한이 없습니다. 
		SendPacket_GUILD_SC_PLANT(pActPC, 27000006);
		return;
	}

	// 길드방인지 검사(묘목심기는 길드방에서만 가능함)
	if(!IsInGuildRoom(pActPC->GetIndunID()))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_PLANT() -- if(!IsInGuildRoom()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiIndunID = %u \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetIndunID());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_PLANT(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 인던액션블록 검사
	if(CheckIndunActionBlock(pActPC->GetIndunID()))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_PLANT() -- if(CheckIndunActionBlock(pActPC->GetIndunID())) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiIndunID = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetIndunID());
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_PLANT(pActPC, 27000075);
		return;
	}
	
	// 묘목이 이미 있는지 검사
	if(0 != pActPC->GetGuild()->uiCropID)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_PLANT() -- if(0 != pActPC->GetGuild()->uiCropID) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiOldCropID = %u, uiNewCropID = %u \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->uiCropID, uiCropID);
		SC_ERROR(szError);

		SendPacket_GUILD_SC_PLANT(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 묘목정보검사
	CROPINFO* pCropInfo = GetCropInfoList()->Find(uiCropID);
	if(!pCropInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_PLANT() -- if(!pCropInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiCropID = %d \n", pActPC->GetName(), pActPC->GetCharID(), uiCropID);
		SC_ERROR(szError);

		SendPacket_GUILD_SC_PLANT(pActPC, DEFAULT_ERROR_ID);
		return;
	}
	
	// Crop Create Require 검사
	if(pActPC->CheckRequire(pCropInfo->arrRequire_Create, pCropInfo->iTotalCnt_Require_Create) < LT_COMMAND_NO_ERR)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_PLANT() -- if(pActPC->CheckRequire() < LT_COMMAND_NO_ERR) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiCropID = %d \n", pActPC->GetName(), pActPC->GetCharID(), uiCropID);
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_PLANT(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 소모아이템검사
	if(!CheckConsumeItem4CreateCrop(pActPC, pConsumeItem, pCropInfo))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_PLANT() -- if(!CheckConsumeItem4CreateCrop()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiCropID = %d \n", pActPC->GetName(), pActPC->GetCharID(), uiCropID);
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_PLANT(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// PC블록
	pActPC->SetBlock();

	// 인던액션블록
	SetIndunActionBlock(pActPC->GetIndunID());

	// MS에 패킷송신
	SendPacket_GUILD_GM_CHECKPLANT(pActPC, pActPC->GetIndunID(), pActPC->GetGuild()->iGNum, uiCropID, pConsumeItem);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.08 dhpark
// Note		: 묘목심기
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_GUILD_SD_PLANT(CHARID iCharID, INT32 iGNum, UINT32 uiCropID, INT32 iRemainTime, DBPCItem* pDBPCDelItem)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_SD_PLANT() -- if(!pGameDB)\n");
		SC_ERROR(szError);
		assert(pGameDB);
		return;
	}

	UINT8 uiResult = pGameDB->Ex_Guild_Update_Plant(iCharID, iGNum, uiCropID, iRemainTime, pDBPCDelItem);
	if(!uiResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_SD_PLANT() -- if(!uiResult)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iCharID = %d, iGNum = %d, uiCropID = %u, iRemainTime = %d \n", iCharID, iGNum, uiCropID, iRemainTime);
		SC_ERROR(szError);
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.09 dhpark
// Note		: 묘목뽑기. 권한LDT에서 설정가능. 단, 길드방에서만 가능
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_GUILD_CS_GRUB(CPC* pActPC)
{
	// 상태 검사(Act)
	if(!pActPC->CheckDoing(DOING_CUTIN))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_GRUB() -- if(!pActPC->CheckDoing(DOING_CUTIN))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_GRUB(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 죽었는지 검사
	if(pActPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_GRUB() -- if(pActPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_GRUB(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 요청자가 길드에 가입되어 있지 않은지 검사
	if(0 == pActPC->GetGuild()->iGNum)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_GRUB() -- if(0 == pActPC->GetGuild()->iGNum) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], iGNum = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->iGNum);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_GRUB(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 요청자의 직책권한 검사. 권한LDT에서 가져옴
	if(!GetGuildAuthorityInfoList()->IsAuthority(pActPC->GetGuild()->byGrade, GUILD_AUTHORITY_CROP))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_GRUB() -- if(!GetGuildAuthorityInfoList()->IsAuthority()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], byGrade = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->byGrade);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 27000006	권한이 없습니다. 
		SendPacket_GUILD_SC_GRUB(pActPC, 27000006);
		return;
	}

	// 길드방인지 검사(묘목뽑기는 길드방에서만 가능함)
	if(!IsInGuildRoom(pActPC->GetIndunID()))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_GRUB() -- if(!IsInGuildRoom()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiIndunID = %u \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetIndunID());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_GRUB(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 인던액션블록 검사
	if(CheckIndunActionBlock(pActPC->GetIndunID()))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_GRUB() -- ifif(CheckIndunActionBlock(pActPC->GetIndunID())) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiIndunID = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetIndunID());
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_GRUB(pActPC, 27000075);
		return;
	}
	
	// 묘목이 있는지 검사
	if(0 == pActPC->GetGuild()->uiCropID)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_GRUB() -- if(0 == pActPC->GetGuild()->uiCropID) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] \n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_GUILD_SC_GRUB(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 인던액션블록
	SetIndunActionBlock(pActPC->GetIndunID());

	// MS에 패킷송신
	SendPacket_GUILD_GM_GRUB(pActPC, pActPC->GetIndunID(), pActPC->GetGuild()->iGNum);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.11 dhpark
// Note		: 비료/촉진제 주기. 단, 길드방에서만 가능
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_GUILD_CS_NOURISH(CPC* pActPC, UINT32 uiBoosterID, TRASH_ITEM* pConsumeItem)
{
	// 상태 검사(Act)
	if(!pActPC->CheckDoing(DOING_CUTIN))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_NOURISH() -- if(!pActPC->CheckDoing(DOING_CUTIN))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_NOURISH(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 블록중인지 검사
	if(pActPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_NOURISH() -- if(pActPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->IsBlock());
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_NOURISH(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 죽었는지 검사
	if(pActPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_NOURISH() -- if(pActPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_NOURISH(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 요청자가 길드에 가입되어 있지 않은지 검사
	if(0 == pActPC->GetGuild()->iGNum)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_NOURISH() -- if(0 == pActPC->GetGuild()->iGNum) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], iGNum = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->iGNum);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_NOURISH(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 길드방인지 검사(비료/촉진제 주기는 길드방에서만 가능함)
	if(!IsInGuildRoom(pActPC->GetIndunID()))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_NOURISH() -- if(!IsInGuildRoom()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiIndunID = %u \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetIndunID());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_NOURISH(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 인던액션블록 검사
	if(CheckIndunActionBlock(pActPC->GetIndunID()))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_NOURISH() -- ifif(CheckIndunActionBlock(pActPC->GetIndunID())) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiIndunID = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetIndunID());
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_NOURISH(pActPC, 27000075);
		return;
	}
	
	// 묘목이 있는지 검사
	if(0 == pActPC->GetGuild()->uiCropID)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_NOURISH() -- if(0 == pActPC->GetGuild()->uiCropID) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] \n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_GUILD_SC_NOURISH(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 비료정보검사
	BOOSTERINFO* pBoosterInfo = GetBoosterInfoList()->Find(uiBoosterID);
	if(!pBoosterInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_NOURISH() -- if(!pBoosterInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiBoosterID = %u \n", pActPC->GetName(), pActPC->GetCharID(), uiBoosterID);
		SC_ERROR(szError);

		SendPacket_GUILD_SC_NOURISH(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 소모아이템검사
	if(!CheckConsumeItem4Nourish(pActPC, pConsumeItem, pBoosterInfo))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_NOURISH() -- if(!CheckConsumeItem4Nourish()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiBoosterID = %u \n", pActPC->GetName(), pActPC->GetCharID(), uiBoosterID);
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_PLANT(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// PC블록
	pActPC->SetBlock();

	// 인던액션블록
	SetIndunActionBlock(pActPC->GetIndunID());

	// MS에 패킷송신
	SendPacket_GUILD_GM_CHECKNOURISH(pActPC, pActPC->GetIndunID(), pActPC->GetGuild()->iGNum, uiBoosterID, pBoosterInfo->byType, pBoosterInfo->iTime, pConsumeItem);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.11 dhpark
// Note		: 비료/촉진제 주기
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_GUILD_SD_NOURISH(CHARID iCharID, DBPCItem* pDBPCDelItem)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_SD_NOURISH() -- if(!pGameDB)\n");
		SC_ERROR(szError);
		assert(pGameDB);
		return;
	}

	UINT8 uiResult = pGameDB->Ex_Guild_Update_NourishItem(iCharID, pDBPCDelItem);
	if(!uiResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_SD_NOURISH() -- if(!uiResult)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iCharID = %d \n", iCharID);
		SC_ERROR(szError);
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.08.17 dhpark
// Note		: 랭크업. 권한LDT에서 설정가능. 단, 길드방에서만 가능
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_GUILD_CS_RANKUP(CPC* pActPC, UINT8 byNewGRank, TRASH_ITEM* pConsumeItem)
{
	// 상태 검사(Act)
	if(!pActPC->CheckDoing(DOING_CUTIN))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_RANKUP() -- if(!pActPC->CheckDoing(DOING_CUTIN))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_RANKUP(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 블록중인지 검사
	if(pActPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_RANKUP() -- if(pActPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->IsBlock());
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_RANKUP(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 죽었는지 검사
	if(pActPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_RANKUP() -- if(pActPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_RANKUP(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 요청자가 길드에 가입되어 있지 않은지 검사
	if(0 == pActPC->GetGuild()->iGNum)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_RANKUP() -- if(0 == pActPC->GetGuild()->iGNum) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], iGNum = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->iGNum);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_RANKUP(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 요청자의 직책권한 검사. 권한LDT에서 가져옴
	if(!GetGuildAuthorityInfoList()->IsAuthority(pActPC->GetGuild()->byGrade, GUILD_AUTHORITY_CROP))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_RANKUP() -- if(!GetGuildAuthorityInfoList()->IsAuthority()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], byGrade = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->byGrade);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 27000006	권한이 없습니다. 
		SendPacket_GUILD_SC_RANKUP(pActPC, 27000006);
		return;
	}

	// 길드방인지 검사(랭크업은 길드방에서만 가능함)
	if(!IsInGuildRoom(pActPC->GetIndunID()))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_RANKUP() -- if(!IsInGuildRoom()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], uiIndunID = %u \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetIndunID());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_RANKUP(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 인던액션블록 검사
	if(CheckIndunActionBlock(pActPC->GetIndunID()))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_RANKUP() -- ifif(CheckIndunActionBlock(pActPC->GetIndunID())) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiIndunID = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetIndunID());
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_RANKUP(pActPC, 27000075);
		return;
	}
	
	// 현재 랭크보다 작거나 같은지 검사
	if(byNewGRank <= pActPC->GetGuild()->byGRank)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_RANKUP() -- if(byNewGRank <= pActPC->GetGuild()->byGRank) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], byGRank = %d, byNewGRank = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->byGRank, byNewGRank);
		SC_ERROR(szError);

		SendPacket_GUILD_SC_RANKUP(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 길드정보검사
	GUILDINFO* pGuildInfo = GetGuildInfoList()->Find(pActPC->GetGuild()->byGType, byNewGRank);
	if(!pGuildInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_RANKUP() -- if(!pGuildInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], byGType = %d, byNewGRank = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->byGType, byNewGRank);
		SC_ERROR(szError);

		SendPacket_GUILD_SC_RANKUP(pActPC, DEFAULT_ERROR_ID);
		return;
	}
	
	// Guild Create Require 검사
	if(pActPC->CheckRequire(pGuildInfo->arrRequire_Create, pGuildInfo->iTotalCnt_Require_Create) < LT_COMMAND_NO_ERR)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_RANKUP() -- if(pActPC->CheckRequire() < LT_COMMAND_NO_ERR) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], byGType = %d, byNewGRank = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->byGType, byNewGRank);
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_RANKUP(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 소모아이템검사
	// 2007.08.17 dhpark 소모아이템은 1가지 종류입니다. *** 미결 : 길드생성시 디비관련처리 소스정리요망. 1개짜리를 배열로 만들다니 ㅠㅠ
	if(!CheckConsumeItem(pActPC, pGuildInfo->arrConsumption_Item_Create[0].ItemID, pConsumeItem, pGuildInfo->arrConsumption_Item_Create[0].uiCount))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_RANKUP() -- if(!CheckConsumeItem()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], ItemID = %d \n", pActPC->GetName(), pActPC->GetCharID(), pGuildInfo->arrConsumption_Item_Create[0].ItemID);
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_RANKUP(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 소모엘리검사
	if(pGuildInfo->iCreateEly < 0 || pGuildInfo->iCreateEly > pActPC->GetMoney())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_RANKUP() -- if(pGuildInfo->iCreateEly < 0 || pGuildInfo->iCreateEly > pActPC->GetMoney()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iCreateEly = %I64d \n", pActPC->GetName(), pActPC->GetCharID(), pGuildInfo->iCreateEly);
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_RANKUP(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// PC블록
	pActPC->SetBlock();

	// 인던액션블록
	SetIndunActionBlock(pActPC->GetIndunID());

	// MS에 패킷송신
	SendPacket_GUILD_GM_CHECKRANKUP(pActPC, pActPC->GetIndunID(), pActPC->GetGuild()->iGNum, pGuildInfo->iGPoint, byNewGRank, pConsumeItem);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.08 dhpark
// Note		: 랭크업
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_GUILD_SD_RANKUP(CHARID iCharID, INT32 iGNum, UINT8 byGRank, INT64 iRemainEly, DBPCItem* pDBPCDelItem)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_SD_RANKUP() -- if(!pGameDB)\n");
		SC_ERROR(szError);
		assert(pGameDB);
		return;
	}

	UINT8 uiResult = pGameDB->Ex_Guild_Update_Rank(iCharID, iGNum, byGRank, iRemainEly, pDBPCDelItem);
	if(!uiResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_SD_RANKUP() -- if(!uiResult)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iCharID = %d, iGNum = %d, byGRank = %d, iRemainEly = %I64d \n", iCharID, iGNum, byGRank, iRemainEly);
		SC_ERROR(szError);
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.09.03 dhpark
// Note		: 길드포인트 변경
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_GUILD_SD_GPOINT(CHARID iCharID, INT32 iGNum, INT32 iGPoint)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_SD_GPOINT() -- if(!pGameDB)\n");
		SC_ERROR(szError);
		assert(pGameDB);
		return;
	}

	UINT8 uiResult = pGameDB->Ex_GuildMember_Update_Point(iCharID, iGNum, iGPoint);
	if(!uiResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_SD_GPOINT() -- if(!uiResult)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iCharID = %d, iGNum = %d, iGPoint = %d \n", iCharID, iGNum, iGPoint);
		SC_ERROR(szError);
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.09.10 dhpark
// Note		: 길드마크변경. 길마만 가능
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_GUILD_CS_CHANGEMARK(CPC* pActPC, UINT32 uiGMarkID, TRASH_ITEM* pConsumeItem)
{
#ifdef __ADD_GUILD_MARK
	// 상태 검사(Act)
	if(!pActPC->CheckDoing(DOING_CUTIN))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CHANGEMARK() -- if(!pActPC->CheckDoing(DOING_CUTIN))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_CHANGEMARK(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 블록중인지 검사
	if(pActPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CHANGEMARK() -- if(pActPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pActPC->GetName(), pActPC->GetCharID(), pActPC->IsBlock());
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_CHANGEMARK(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 죽었는지 검사
	if(pActPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CHANGEMARK() -- if(pActPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_CHANGEMARK(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 요청자가 길드에 가입되어 있지 않은지 검사
	if(0 == pActPC->GetGuild()->iGNum)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CHANGEMARK() -- if(0 == pActPC->GetGuild()->iGNum) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], iGNum = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->iGNum);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 지금은 그 일을 할수없습니다.
		SendPacket_GUILD_SC_CHANGEMARK(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 요청자의 직책권한 검사.
	if(GUILD_GRADE_MASTER != pActPC->GetGuild()->byGrade)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CHANGEMARK() -- if(GUILD_GRADE_MASTER != pActPC->GetGuild()->byGrade) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], byGrade = %d \n", pActPC->GetName(), pActPC->GetCharID(), pActPC->GetGuild()->byGrade);
		SC_ERROR(szError);

		// GLOBAL_STRING_ID: 27000006	권한이 없습니다. 
		SendPacket_GUILD_SC_CHANGEMARK(pActPC, 27000006);
		return;
	}

	// 길드마크정보검사
	GUILDMARKINFO* pGuildMarkInfo = GetGuildMarkInfoList()->Find(uiGMarkID);
	if(!pGuildMarkInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CHANGEMARK() -- if(!pGuildMarkInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiGMarkID = %d \n", pActPC->GetName(), pActPC->GetCharID(), uiGMarkID);
		SC_ERROR(szError);

		SendPacket_GUILD_SC_CHANGEMARK(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 길드마크타입검사
	if(GMARK_TYPE_ICON > pGuildMarkInfo->byType || GMARK_TYPE_EFFECT < pGuildMarkInfo->byType)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CHANGEMARK() -- if(GUILDMARK_TYPE_ICON > pGuildMarkInfo->byType || GUILDMARK_TYPE_EFFECT < pGuildMarkInfo->byType) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], byType = %d \n", pActPC->GetName(), pActPC->GetCharID(), pGuildMarkInfo->byType);
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_CHANGEMARK(pActPC, DEFAULT_ERROR_ID);
		return;
	}
	
	// 기존마크와 같은지 검사
	if(pActPC->GetGuild()->arrGMark[pGuildMarkInfo->byType-1] == pGuildMarkInfo->byIndex)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CHANGEMARK() -- if(pActPC->GetGuild()->arrGMark[pGuildMarkInfo->byType-1] == pGuildMarkInfo->byIndex) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], byType = %d, byIndex = %d \n", pActPC->GetName(), pActPC->GetCharID(), pGuildMarkInfo->byType, pGuildMarkInfo->byIndex);
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_CHANGEMARK(pActPC, DEFAULT_ERROR_ID);
		return;
	}
	
	// 길드마크변경 Require 검사
	if(pActPC->CheckRequire(pGuildMarkInfo->arrRequire, pGuildMarkInfo->iTotalCnt_Require) < LT_COMMAND_NO_ERR)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CHANGEMARK() -- if(pActPC->CheckRequire() < LT_COMMAND_NO_ERR) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiGMarkID = %d \n", pActPC->GetName(), pActPC->GetCharID(), uiGMarkID);
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_CHANGEMARK(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 소모아이템검사
	if(!CheckConsumeItem(pActPC, pGuildMarkInfo->uiConsumptionItemID, pConsumeItem, pGuildMarkInfo->byConsumptionItemCount))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CHANGEMARK() -- if(!CheckConsumeItem()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], ItemID = %d \n", pActPC->GetName(), pActPC->GetCharID(), pGuildMarkInfo->uiConsumptionItemID);
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_CHANGEMARK(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 소모엘리검사
	if(pGuildMarkInfo->iEly < 0 || pGuildMarkInfo->iEly > pActPC->GetMoney())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_CS_CHANGEMARK() -- if(pGuildMarkInfo->iEly < 0 || pGuildMarkInfo->iEly > pActPC->GetMoney()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iEly = %I64d \n", pActPC->GetName(), pActPC->GetCharID(), pGuildMarkInfo->iEly);
		SC_ERROR(szError);
		
		SendPacket_GUILD_SC_CHANGEMARK(pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 소모아이템이 있는 경우만 처리
	DBPCItem stDBPCDelItem = {0,};
	if(0 != pGuildMarkInfo->uiConsumptionItemID)
	{
		// 삭제될 아이템 정보 추출
		if(0 >= pActPC->MakeContainerSlotItemForTrash(1, pConsumeItem, &stDBPCDelItem))
		{
			char szError[512] = {0,};
			sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKCHANGEMARK) -- if(pActPC->MakeContainerSlotItemForTrash() <= 0) \n");
			SC_ERROR(szError);
			sprintf(szError, "    ActName = %s[%d], ItemID = %d \n", pActPC->GetName(), pActPC->GetCharID(), pGuildMarkInfo->uiConsumptionItemID);
			SC_ERROR(szError);

			SendPacket_GUILD_SC_CHANGEMARK(pActPC, DEFAULT_ERROR_ID);
			return;
		}

		CItemInfo *pConsumeItemInfo = GetItemInfoManager()->GetInfo(stDBPCDelItem.ItemData.iItemID);
		if(!pConsumeItemInfo)
		{
			char szError[512] = {0,};
			sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKCHANGEMARK) -- if(!pConsumeItemInfo) \n");
			SC_ERROR(szError);
			sprintf(szError, "    ActName = %s[%d], ItemID = %d \n", pActPC->GetName(), pActPC->GetCharID(), pGuildMarkInfo->uiConsumptionItemID);
			SC_ERROR(szError);

			SendPacket_GUILD_SC_CHANGEMARK(pActPC, DEFAULT_ERROR_ID);
			return;
		}

		if(pActPC->TrashItem(pConsumeItem->iContainerSlot.ContainerType, pConsumeItem->iContainerSlot.SlotIndex, pConsumeItem->iCount))
		{
			// 캐쉬아이템 파괴 가능하도록 설정 2007/01/16
			if(pConsumeItemInfo->m_bCash) 
				Logging_CashItem(pActPC, &stDBPCDelItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE, pConsumeItem->iCount, 0,0, NULL);	
			else if(pConsumeItemInfo->m_bLog) // 일반아이템인 경우는 로그를 기록 해야 하는 경우만 true 로 넘어옴
				Logging_Item(pActPC, &stDBPCDelItem.ItemData, COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM, pConsumeItem->iCount, NULL);
		}
		else
		{
			char szError[512] = {0,};
			sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKCHANGEMARK) -- if(!pActPC->TrashItem()) \n");
			SC_ERROR(szError);
			sprintf(szError, "    ActName = %s[%d], ItemID = %d \n", pActPC->GetName(), pActPC->GetCharID(), pGuildMarkInfo->uiConsumptionItemID);
			SC_ERROR(szError);

			SendPacket_GUILD_SC_CHANGEMARK(pActPC, DEFAULT_ERROR_ID);
			return;
		}

		// 삭제 아이템 리스트를 송신. ITEM_SC_TRASH 사용
		SendPacket_TRASH(pActPC, (UINT8)1, pConsumeItem);
	}

	// 엘리소모처리
	INT64 iRemainEly = pActPC->GetMoney() - pGuildMarkInfo->iEly;
#ifdef __USE_SAFE_ELY
	if(UNSAFE_ELY(iRemainEly))			// 2008/01/25 by Hoony0109 - 엘리 검증.
	{
		char szError[512] = {0,};
		sprintf(szError, "DispatchPacketChunk(GUILD_MG_CHECKCHANGEMARK) -- if(UNSAFE_ELY(iRemainEly)) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], byGType = %d, iRemainEly = %d \n", pActPC->GetName(), pActPC->GetCharID(), iRemainEly);
		SC_ERROR(szError);

		SendPacket_GUILD_SC_CHANGEMARK(pActPC, DEFAULT_ERROR_ID);
		return;
	}
#endif
	pActPC->SetMoney(iRemainEly);

	// Ely 동기화
	STATUS_CHANGE_EX tStatPack = {STATUS_EX_ELY,pActPC->GetMoney()};
	SendUpdateStatEx(pActPC,1,&tStatPack);

	// 새마크 생성
	UINT8 arrGMark[3] = {0,};
	memcpy(arrGMark, pActPC->GetGuild()->arrGMark, sizeof(UINT8)*3);
	arrGMark[pGuildMarkInfo->byType-1] = pGuildMarkInfo->byIndex;

	// DB에 저장
	SendPacket_GUILD_SD_CHANGEMARK(pActPC, pActPC->GetGuild()->iGNum, arrGMark, iRemainEly, &stDBPCDelItem);

	// MS에 통보합니다. MS에서 GUILD_SC_CHANGEMARK이 모든 길드원에게 송신되도록 처리합니다.
	SendPacket_GUILD_GM_CHANGEMARK(pActPC, pActPC->GetGuild()->iGNum, arrGMark);
#endif
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.09.10 dhpark
// Note		: 길드마크변경
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_GUILD_SD_CHANGEMARK(CHARID iCharID, INT32 iGNum, UINT8* pGMark, INT64 iRemainEly, DBPCItem* pDBPCDelItem)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_SD_CHANGEMARK() -- if(!pGameDB)\n");
		SC_ERROR(szError);
		assert(pGameDB);
		return;
	}

	UINT8 uiResult = pGameDB->Ex_Guild_Update_Mark(iCharID, iGNum, pGMark, iRemainEly, pDBPCDelItem);
	if(!uiResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GUILD_SD_CHANGEMARK() -- if(!uiResult)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iCharID = %d, iGNum = %d, arrGMark[0] = %d, arrGMark[1] = %d, arrGMark[2] = %d, iRemainEly = %I64d \n", iCharID, iGNum, pGMark[0], pGMark[1], pGMark[2], iRemainEly);
		SC_ERROR(szError);
	}
}






////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.04.19 dhpark
// Note		: 삭제아이템의 DB정보를 세팅합니다. 아이템검사, 슬롯검사
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::MakeConsumptionItemForCreateGuild(CPC* pPC, GUILDINFO* pGuildInfo, int* pItemCnt, DBPCItem* pDBPCItem)
{
	int iItemCnt = 0;
	ITEM arrItem[GUILD_MAX_CONSUMPTION_ITEM_CREATE];
	ZeroMemory(arrItem, sizeof(ITEM)*GUILD_MAX_CONSUMPTION_ITEM_CREATE);

	for(int i=0; i<GUILD_MAX_CONSUMPTION_ITEM_CREATE; i++)
	{
		if(0 >= pGuildInfo->arrConsumption_Item_Create[i].ItemID) continue;
		arrItem[iItemCnt].iItemID = pGuildInfo->arrConsumption_Item_Create[i].ItemID;
		arrItem[iItemCnt].iStackCount = pGuildInfo->arrConsumption_Item_Create[i].uiCount;
		iItemCnt++;
	}

	// DB데이터 생성. 아이템이 있는 경우만
	if(0 < iItemCnt)
	{
		int iTotalTrashItemCnt = 0;
		CItemInfo* pItemInfo = NULL;
		TRASH_ITEM arrTrashItem[GUILD_MAX_CONSUMPTION_ITEM_CREATE];
		ZeroMemory(arrTrashItem, sizeof(TRASH_ITEM)*GUILD_MAX_CONSUMPTION_ITEM_CREATE);
		for(int i=0; i<iItemCnt; i++)
		{
			int iTrashItemCnt = 0;
			pItemInfo = GetItemInfoManager()->GetInfo(arrItem[i].iItemID);
			if(!pItemInfo)
			{
				char szError[512] = {0,};
				sprintf(szError, "MakeConsumptionItemForCreateGuild() -- if(!pItemInfo)\n");
				SC_ERROR(szError);
				sprintf(szError, "    CharName = %s[%d], uiGuildID = %d, iItemID = %d\n", pPC->GetName(), pPC->GetCharID(), pGuildInfo->uiGuildID, arrItem[i].iItemID);
				SC_ERROR(szError);
				return false;
			}
			if(!pPC->MakeHaveItem2TrashItem((UINT8)pItemInfo->m_InventoryType, arrItem[i].iItemID, arrItem[i].iStackCount, &iTrashItemCnt, &arrTrashItem[iTotalTrashItemCnt], 1)) return false;
			iTotalTrashItemCnt += iTrashItemCnt;
		}

		(*pItemCnt) = pPC->MakeContainerSlotItemForTrash(iTotalTrashItemCnt, arrTrashItem, pDBPCItem);
		if(0 >= (*pItemCnt)) return false;
	}

	return true;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.04.26 dhpark
// Note		: 브로드캐스트용 길드정보를 패킷에 추가합니다.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::MakeGuildPacket(CCharacter *pChar, CPacketComposer &packet)
{
	CPC* pPC = (CPC*)pChar;
	if(!pPC) return;
	
	GUILD_BROADCAST stGuildBroadCast;
	memset(&stGuildBroadCast, 0, sizeof(GUILD_BROADCAST));

	stGuildBroadCast.iGNum = pPC->GetGuild()->iGNum;
	strcpy(stGuildBroadCast.szGName, pPC->GetGuild()->szGName);
	stGuildBroadCast.byGType = pPC->GetGuild()->byGType;
	stGuildBroadCast.arrGMark[0] = pPC->GetGuild()->arrGMark[0];
	stGuildBroadCast.arrGMark[1] = pPC->GetGuild()->arrGMark[1];
#ifdef __ADD_GUILD_MARK
	stGuildBroadCast.arrGMark[2] = pPC->GetGuild()->arrGMark[2];
#endif
	stGuildBroadCast.byGRank = pPC->GetGuild()->byGRank;

	packet.PushBack(&stGuildBroadCast, sizeof(GUILD_BROADCAST));
}

void CPCMain::MakePetPacket(CCharacter *pChar, CPacketComposer &packet)
{
	CPC* pPC = (CPC*)pChar;
	if(!pPC)
	{
		return;
	}
	size_t sPetCount = pPC->GetPetManager().GetPetCount();
	UINT8 uPetCount = (UINT8)sPetCount;
	packet << uPetCount;

	t_PetAttr_Info petAttr;
	memset(&petAttr, 0, sizeof(petAttr));
	ITEMNO itemNo = 0;
	bool bIsHavePet = pPC->GetPetManager().GetPetAttr(1, petAttr, itemNo);
	if (bIsHavePet)
	{
		UINT8 uSlotIndex = 1;
		packet << uSlotIndex;
		packet << itemNo;
		packet.PushBack(&petAttr, sizeof(petAttr));
	}
	bIsHavePet = pPC->GetPetManager().GetPetAttr(2, petAttr, itemNo);
	if (bIsHavePet)
	{
		UINT8 uSlotIndex = 2;
		packet << uSlotIndex;
		packet << itemNo;
		packet.PushBack(&petAttr, sizeof(petAttr));
	}
	bIsHavePet = pPC->GetPetManager().GetPetAttr(3, petAttr, itemNo);
	if (bIsHavePet)
	{
		UINT8 uSlotIndex = 3;
		packet << uSlotIndex;
		packet << itemNo;
		packet.PushBack(&petAttr, sizeof(petAttr));
	}
}
#ifdef __ADD_WEDDING
void CPCMain::MakeMarriageInfo(CCharacter *pChar, CPacketComposer &packet)
{
	CPC* pPC = (CPC*)pChar;
	if(!pPC)
	{
		return;
	}
	t_Marriage_Info MarriageInfo = pPC->GetMarriageInfo().GetMarriageInfo();
	t_Marriage_Info_For_Com marriageInfoForClient;
	memset(&marriageInfoForClient, 0, sizeof(marriageInfoForClient));
	marriageInfoForClient.charID2				= MarriageInfo.charID;
	marriageInfoForClient.classID2				= MarriageInfo.classID;
	marriageInfoForClient.iConsanguinityPoint	= MarriageInfo.iConsanguinityPoint;
	marriageInfoForClient.nLevel2				= MarriageInfo.nLevel;
	memcpy(marriageInfoForClient.szName2, MarriageInfo.szName, LEN_NAME);
	marriageInfoForClient.timeMarriage			= MarriageInfo.timeMarriage;
	marriageInfoForClient.uMarriageNo			= MarriageInfo.uMarriageNo;
	packet.PushBack(&marriageInfoForClient, sizeof(marriageInfoForClient));
}
#endif

#ifdef _ADD_WEDDING
void CPCMain::MakeWeddingInfo(CCharacter *pChar, CPacketComposer &packet)
{
	CPC* pPC = (CPC*)pChar;
	if(!pPC)
	{
		return;
	}
	CWedding *pWedding = pPC->GetWedding();
	if (pWedding == NULL)
	{
		return ;
	}
	UINT8 uLevel = 0;
	UINT8 uStatus = pWedding->GetStatus();
	if (uStatus != 0)
	{
		uLevel = pWedding->GetLv();
	}	 
	packet << uLevel;
}
#endif
////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.08 dhpark
// Note		: 인던이 길드방인지 검사
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::IsInGuildRoom(UINT32 uiIndunID)
{
	if(0 == uiIndunID) return false;

	CIndun* pIndun = GetIndunMgr()->Find(uiIndunID);
	if(!pIndun) return false;

	if(INDUN_TYPE_GUILD == pIndun->GetType()) return true;

	return false;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.08 dhpark
// Note		: 인던액션블록중인지 검사
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckIndunActionBlock(UINT32 uiIndunID)
{
	if(0 == uiIndunID) return false;

	CIndun* pIndun = GetIndunMgr()->Find(uiIndunID);
	if(!pIndun) return false;

	if(0 != pIndun->GetActionBlock()) return true;

	return false;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.08 dhpark
// Note		: 인던액션블록 설정
////////////////////////////////////////////////////////////////////////////////
void CPCMain::SetIndunActionBlock(UINT32 uiIndunID)
{
	if(0 == uiIndunID) return;

	CIndun* pIndun = GetIndunMgr()->Find(uiIndunID);
	if(!pIndun) return;
	
	pIndun->SetActionBlock();
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.08 dhpark
// Note		: 인던액션블록 해제
////////////////////////////////////////////////////////////////////////////////
void CPCMain::UnsetIndunActionBlock(UINT32 uiIndunID)
{
	if(0 == uiIndunID) return;

	CIndun* pIndun = GetIndunMgr()->Find(uiIndunID);
	if(!pIndun) return;
	
	pIndun->UnsetActionBlock();
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.13 dhpark
// Note		: 길드 랭크 검사
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckGuildRank(CPC *pPC, UINT8 byGRank)
{
	if(!pPC) return false;
	
	return (pPC->GetGuild()->byGRank == byGRank);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.13 dhpark
// Note		: 길드 타입 검사
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckGuildType(CPC *pPC, UINT8 byGType)
{
	if(!pPC) return false;

	if(GUILD_TYPE_NA == byGType)
	{
		return (pPC->GetGuild()->byGType == GUILD_TYPE_NEUTRALITY) || (pPC->GetGuild()->byGType == GUILD_TYPE_ANGEL);
	}
	else if(GUILD_TYPE_ND == byGType)
	{
		return (pPC->GetGuild()->byGType == GUILD_TYPE_NEUTRALITY) || (pPC->GetGuild()->byGType == GUILD_TYPE_DEVIL);
	}
	else if(GUILD_TYPE_AD == byGType)
	{
		return (pPC->GetGuild()->byGType == GUILD_TYPE_ANGEL) || (pPC->GetGuild()->byGType == GUILD_TYPE_DEVIL);
	}
	else if(GUILD_TYPE_NAD == byGType)
	{
		return (pPC->GetGuild()->byGType == GUILD_TYPE_NEUTRALITY) || (pPC->GetGuild()->byGType == GUILD_TYPE_ANGEL) || (pPC->GetGuild()->byGType == GUILD_TYPE_DEVIL);
	}
	
	return (pPC->GetGuild()->byGType == byGType);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.15 dhpark
// Note		: 묘목심기시 소모아이템 검사
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckConsumeItem4CreateCrop(CPC *pPC, TRASH_ITEM* pConsumeItem, CROPINFO* pCropInfo)
{
	if(!pPC || !pConsumeItem || !pCropInfo) return false;

	CONTAINER_ITEM stSrcItem = {CONTAINER_TYPE_INVALID,0,0,};
	if(!pPC->MakeContainerItem(pConsumeItem->iContainerSlot.ContainerType, pConsumeItem->iContainerSlot.SlotIndex, &stSrcItem)) return false;
	if(stSrcItem.Item.iStackCount<=0 || stSrcItem.Item.iItemNo == 0) return false;
	
	if(pConsumeItem->iCount != pCropInfo->arrConsumption_Item_Create[0].uiCount) return false;
	if(stSrcItem.Item.iStackCount < pCropInfo->arrConsumption_Item_Create[0].uiCount) return false;
	if(stSrcItem.Item.iItemID != pCropInfo->arrConsumption_Item_Create[0].ItemID) return false;

	return true;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.15 dhpark
// Note		: 비료주기시 소모아이템 검사
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckConsumeItem4Nourish(CPC *pPC, TRASH_ITEM* pConsumeItem, BOOSTERINFO* pBoosterInfo)
{
	if(!pPC || !pConsumeItem || !pBoosterInfo) return false;

	CONTAINER_ITEM stSrcItem = {CONTAINER_TYPE_INVALID,0,0,};
	if(!pPC->MakeContainerItem(pConsumeItem->iContainerSlot.ContainerType, pConsumeItem->iContainerSlot.SlotIndex, &stSrcItem)) return false;
	if(stSrcItem.Item.iStackCount<=0 || stSrcItem.Item.iItemNo == 0) return false;
	
	if(pConsumeItem->iCount != 1) return false;
	if(stSrcItem.Item.iStackCount < 1) return false;
	if(stSrcItem.Item.iItemID != pBoosterInfo->uiItemID) return false;

	return true;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.08.17 dhpark
// Note		: 소모아이템 검사
//			: uiConsumeItemID는 LDT에 정의된 소모아이템아이디입니다.
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckConsumeItem(CPC *pPC, ITEMID uiConsumeItemID, TRASH_ITEM* pConsumeItem, UINT8 byConsumeItemCnt)
{
	if(0 == uiConsumeItemID) return true; // 소모아이템이 없을경우 true

	if(!pPC || !pConsumeItem) return false;
	if(pConsumeItem->iCount != byConsumeItemCnt) return false;

	CONTAINER_ITEM stSrcItem = {CONTAINER_TYPE_INVALID,0,0,};
	if(!pPC->MakeContainerItem(pConsumeItem->iContainerSlot.ContainerType, pConsumeItem->iContainerSlot.SlotIndex, &stSrcItem)) return false;
	if(stSrcItem.Item.iStackCount <= 0 || stSrcItem.Item.iItemNo == 0) return false;
	
	if(stSrcItem.Item.iStackCount < byConsumeItemCnt) return false;
	if(stSrcItem.Item.iItemID != uiConsumeItemID) return false;

	return true;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.08.22 dhpark
// Note		: 효과를 적용합니다.
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::SetStatusByGuild(CPC *pPC)
{
	if(!pPC) return false;

	if(0 == pPC->GetGuild()->iGNum) return false;

	// 길드정보
	GUILDINFO* pGuildInfo = GetGuildInfoList()->Find(pPC->GetGuild()->byGType, pPC->GetGuild()->byGRank);
	if(!pGuildInfo) return false;

	// 소스데이터를 변경시키지 못하도록 임시변수를 만듭니다.
	STATUS_CMD arrStatus[GUILD_MAX_STATUS] = {0,};

	// 값설정
	memcpy(arrStatus, pGuildInfo->arrStatus, sizeof(STATUS_CMD)*pGuildInfo->iTotalCnt_Status);

	// 상태효과 적용
	pPC->EffectStatus(arrStatus, pGuildInfo->iTotalCnt_Status);
	
	return true;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.08.22 dhpark
// Note		: 효과를 제거합니다.
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::UnsetStatusByGuild(CPC *pPC)
{
	if(!pPC) return false;

	if(0 == pPC->GetGuild()->iGNum) return false;

	// 길드정보
	GUILDINFO* pGuildInfo = GetGuildInfoList()->Find(pPC->GetGuild()->byGType, pPC->GetGuild()->byGRank);
	if(!pGuildInfo) return false;

	// 소스데이터를 변경시키지 못하도록 임시변수를 만듭니다.
	STATUS_CMD arrStatus[GUILD_MAX_STATUS] = {0,};
	
	// 값설정
	memcpy(arrStatus, pGuildInfo->arrStatus, sizeof(STATUS_CMD)*pGuildInfo->iTotalCnt_Status);
	for(int i=0; i<pGuildInfo->iTotalCnt_Status; i++)
	{
		arrStatus[i].Param.iValue[0] = -arrStatus[i].Param.iValue[0];
		arrStatus[i].Param.iValue[1] = -arrStatus[i].Param.iValue[1];
	}

	// 상태효과 적용(-값으로)
	pPC->EffectStatus(arrStatus, pGuildInfo->iTotalCnt_Status);

	return true;
}
