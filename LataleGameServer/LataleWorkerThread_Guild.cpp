#include "stdafx.h"

#include "LataleGameLogicThread.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// 일반 길드정보
//GUILD_CS_GUILD_COMMON,
DEFINE_PACKET_PROC2(GUILD_CS_GUILD_COMMON,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	CPCMain::Proc_GUILD_CS_GUILD_COMMON(pPC);
}
DEFINE_PACKET_END()

// 길드 멤버 리스트
//GUILD_CS_MEMBERLIST,
DEFINE_PACKET_PROC2(GUILD_CS_MEMBERLIST,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	CPCMain::Proc_GUILD_CS_MEMBERLIST(pPC);
}
DEFINE_PACKET_END()

// 길드 생성
//GUILD_CS_CREATE,
// char				szGName[GUILD_MAX_NAME+1];			// 길드명
// UINT8			byGType;							// 길드타입(1:일반, 2:천사, 3:악마)
// UINT8			arrGMark[2];						// 길드마크
// UINT8			byGRank;							// 길드랭크(타입과 랭크를 묶어서 LDT키로 사용합니다.)
DEFINE_PACKET_PROC2(GUILD_CS_CREATE,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	char			szGName[GUILD_MAX_NAME+1];			// 길드명
	UINT8			byGType;							// 길드타입(1:일반, 2:천사, 3:악마)
	UINT8			arrGMark[2];						// 길드마크
	UINT8			byGRank;							// 길드랭크(타입과 랭크를 묶어서 LDT키로 사용합니다.)

	GETDATA(szGName, GUILD_MAX_NAME+1);
	szGName[GUILD_MAX_NAME] = '\0';
	GETVALUE(byGType);
	GETDATA(arrGMark, sizeof(UINT8)*2);					// 2007.09.11 dhpark 길드마크변경기능이 추가되면서 클라이언트에서 보낸값을 사용하지 않고 서버에서 1,1,1로 설정합니다.
	GETVALUE(byGRank);

	CPCMain::Proc_GUILD_CS_CREATE(pPC, szGName, byGType, arrGMark, byGRank);
}
DEFINE_PACKET_END()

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
DEFINE_PACKET_PROC(GUILD_DS_CREATE)
{
	INSTANCE_ID		InstanceID = 0;
	UINT8			uiResult;
	UINT8			byGrade;							// 직책
	GUILD			stGuild;							// 길드정보(iGNum을 채워서 보냄)
	INT64			iRemainEly;							// 수정된 돈
	int				iDBPCDelItemCnt;
	DBPCItem		arrDBPCDelItem[GUILD_MAX_CONSUMPTION_ITEM_CREATE];

	ZeroMemory(arrDBPCDelItem, sizeof(DBPCItem)*GUILD_MAX_CONSUMPTION_ITEM_CREATE);

	GETVALUE(InstanceID);
	GETVALUE(uiResult);
	GETVALUE(byGrade);
	GETDATA(&stGuild, sizeof(GUILD));
	GETVALUE(iRemainEly);
	GETVALUE(iDBPCDelItemCnt);
	for(int i=0; i<iDBPCDelItemCnt; i++)
	{
		GETDATA(&arrDBPCDelItem[i], sizeof(DBPCItem));
	}

	CPC *pPC = GetPCMgr()->Find(InstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(GUILD_DS_CREATE) -- if(!pPC)\n");
		SC_ERROR(szError);
		sprintf(szError, "    InstanceID = %d, uiResult = %d, iGNum = %d, szGName = %s\n", InstanceID, uiResult, stGuild.iGNum, stGuild.szGName);
		SC_ERROR(szError);
		return;
	}

	CPCMain::Proc_GUILD_DS_CREATE(pPC, uiResult, byGrade, &stGuild, iRemainEly, iDBPCDelItemCnt, arrDBPCDelItem);

}
DEFINE_PACKET_END()

// 길드 파괴
//GUILD_CS_DESTROY,
DEFINE_PACKET_PROC2(GUILD_CS_DESTROY,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	CPCMain::Proc_GUILD_CS_DESTROY(pPC);
}
DEFINE_PACKET_END()

// 길드 슬로건 수정
//GUILD_CS_UPDATE_SLOGAN,
// char				szGSlogan[GUILD_MAX_SLOGAN+1];		// 길드슬로건
DEFINE_PACKET_PROC2(GUILD_CS_UPDATE_SLOGAN,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	char				szGSlogan[GUILD_MAX_SLOGAN+1];		// 길드슬로건

	GETDATA(szGSlogan, GUILD_MAX_SLOGAN+1);
	szGSlogan[GUILD_MAX_SLOGAN] = '\0';

	CPCMain::Proc_GUILD_CS_UPDATE_SLOGAN(pPC, szGSlogan);
}
DEFINE_PACKET_END()

// 길드초대
//GUILD_CS_REQUEST,
// char				szRcvCharName[LEN_NAME+1];			// 대상자이름
DEFINE_PACKET_PROC2(GUILD_CS_REQUEST,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	char			szRcvCharName[LEN_NAME+1];	// 대상자이름

	GETDATA(szRcvCharName, LEN_NAME+1);
	szRcvCharName[LEN_NAME] = '\0';

	CPCMain::Proc_GUILD_CS_REQUEST(pPC, szRcvCharName);
}
DEFINE_PACKET_END()

// 길드참여응답
//GUILD_CS_JOIN,
// char				szActCharName[LEN_NAME+1];			// 요청자이름
DEFINE_PACKET_PROC2(GUILD_CS_JOIN,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	char			szActCharName[LEN_NAME+1];	// 요청자이름

	GETDATA(szActCharName, LEN_NAME+1);
	szActCharName[LEN_NAME] = '\0';

	CPCMain::Proc_GUILD_CS_JOIN(pPC, szActCharName);
}
DEFINE_PACKET_END()

// 길드탈퇴
// GUILD_CS_SECEDE,
DEFINE_PACKET_PROC2(GUILD_CS_SECEDE,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	CPCMain::Proc_GUILD_CS_SECEDE(pPC);
}
DEFINE_PACKET_END()

// 길드강퇴
//GUILD_CS_EXPEL,
// INT32			iRcvCharID;							// 강퇴대상자의 DBNum
DEFINE_PACKET_PROC2(GUILD_CS_EXPEL,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	INT32			iRcvCharID;							// 강퇴대상자의 DBNum

	GETVALUE(iRcvCharID);

	CPCMain::Proc_GUILD_CS_EXPEL(pPC, iRcvCharID);
}
DEFINE_PACKET_END()

// 직책변경
//GUILD_CS_CHANGEGRADE,
// INT32			iRcvCharID;							// 직책변경대상자의 DBNum
// UINT8			byGrade;							// 변경 직책
DEFINE_PACKET_PROC2(GUILD_CS_CHANGEGRADE,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	INT32			iRcvCharID;							// 강퇴대상자의 DBNum
	UINT8			byGrade;							// 변경 직책

	GETVALUE(iRcvCharID);
	GETVALUE(byGrade);

	CPCMain::Proc_GUILD_CS_CHANGEGRADE(pPC, iRcvCharID, byGrade);
}
DEFINE_PACKET_END()

// 길드권한위임
//GUILD_CS_CHANGEMASTER,
// INT32			iRcvCharID;							// 대상자캐릭터DB키
DEFINE_PACKET_PROC2(GUILD_CS_CHANGEMASTER,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	INT32			iRcvCharID;							// 대상자캐릭터DB키

	GETVALUE(iRcvCharID);

	CPCMain::Proc_GUILD_CS_CHANGEMASTER(pPC, iRcvCharID);
}
DEFINE_PACKET_END()

// 묘목심기
//GUILD_CS_PLANT,
// UINT32			uiCropID;							// 묘목아이디
// TRASH_ITEM		stConsumeItem;						// 소모되는아이템
DEFINE_PACKET_PROC2(GUILD_CS_PLANT,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT32			uiCropID;							// 묘목아이디
	TRASH_ITEM		stConsumeItem;						// 소모되는아이템

	GETVALUE(uiCropID);
	GETDATA(&stConsumeItem, sizeof(TRASH_ITEM));

	CPCMain::Proc_GUILD_CS_PLANT(pPC, uiCropID, &stConsumeItem);
}
DEFINE_PACKET_END()

// 묘목뽑기
//GUILD_CS_GRUB,
DEFINE_PACKET_PROC2(GUILD_CS_GRUB,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	CPCMain::Proc_GUILD_CS_GRUB(pPC);
}
DEFINE_PACKET_END()

// 비료/촉진제 주기
//GUILD_CS_NOURISH,
// UINT32			uiBoosterID;						// 비료/촉진제아이디
DEFINE_PACKET_PROC2(GUILD_CS_NOURISH,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT32			uiBoosterID;						// 비료/촉진제아이디
	TRASH_ITEM		stConsumeItem;						// 소모되는아이템

	GETVALUE(uiBoosterID);
	GETDATA(&stConsumeItem, sizeof(TRASH_ITEM));

	CPCMain::Proc_GUILD_CS_NOURISH(pPC, uiBoosterID, &stConsumeItem);
}
DEFINE_PACKET_END()

// 랭크업
//GUILD_CS_RANKUP,
// UINT8			byNewGRank;							// New길드랭크
// TRASH_ITEM		stConsumeItem;						// 소모되는아이템
DEFINE_PACKET_PROC2(GUILD_CS_RANKUP,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT8			byNewGRank;							// New길드랭크
	TRASH_ITEM		stConsumeItem;						// 소모되는아이템

	GETVALUE(byNewGRank);
	GETDATA(&stConsumeItem, sizeof(TRASH_ITEM));

	CPCMain::Proc_GUILD_CS_RANKUP(pPC, byNewGRank, &stConsumeItem);
}
DEFINE_PACKET_END()

// 길드마크변경
//GUILD_CS_CHANGEMARK,
// UINT32			uiGMarkID;							// 길드마크LDT아이디
// TRASH_ITEM		stConsumeItem;						// 소모되는아이템
DEFINE_PACKET_PROC2(GUILD_CS_CHANGEMARK,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT32			uiGMarkID;							// 길드마크LDT아이디
	TRASH_ITEM		stConsumeItem;						// 소모되는아이템

	GETVALUE(uiGMarkID);
	GETDATA(&stConsumeItem, sizeof(TRASH_ITEM));

	CPCMain::Proc_GUILD_CS_CHANGEMARK(pPC, uiGMarkID, &stConsumeItem);
}
DEFINE_PACKET_END()


