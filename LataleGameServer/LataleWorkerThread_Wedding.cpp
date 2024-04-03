#include "stdafx.h"

#include "LataleGameLogicThread.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"

//신청
DEFINE_PACKET_PROC2(WEDDING_CS_REQUEST,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT8				iWeddingType;				// 신청 종류
	//char				szRcvCharName[LEN_NAME+1];	// 대상자이름
	TCHAR				szRcvCharName[LEN_NAME+1];	// 대상자이름
	int					iEly;
	CONTAINER_SLOT		tItemSlot;	


	GETVALUE(iWeddingType);
	GETDATA(szRcvCharName, LEN_NAME+1);
	Trim(szRcvCharName);
	//int len = min(strlen(szRcvCharName), LEN_NAME);
	int len = min(_tcslen(szRcvCharName), LEN_NAME);
	szRcvCharName[len] = '\0';

	if(iWeddingType != WEDDING_TYPE_WEDDING)
	{
		GETVALUE(iEly);
		GETDATA(&tItemSlot, sizeof(CONTAINER_SLOT));

		CPCMain::Proc_WEDDING_CS_REQUEST(pPC, iWeddingType, szRcvCharName, iEly, &tItemSlot);
	}
	else
		CPCMain::Proc_WEDDING_CS_REQUEST(pPC, iWeddingType, szRcvCharName);

}
DEFINE_PACKET_END()

//신청응답
DEFINE_PACKET_PROC2(WEDDING_CS_RESPONSE,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT8			iWeddingType;				// 신청 종류
	char			szActCharName[LEN_NAME+1];	// 요청자이름
	UINT8			iAccept;

	GETVALUE(iWeddingType);
	GETDATA(szActCharName, LEN_NAME+1);
	Trim(szActCharName);
	int len = min(strlen(szActCharName), LEN_NAME);

	szActCharName[len] = '\0';
	GETVALUE(iAccept);

	CPCMain::Proc_WEDDING_CS_RESPONSE(pPC, iWeddingType, szActCharName, iAccept);

}
DEFINE_PACKET_END()



//결혼 외치기
DEFINE_PACKET_PROC2(WEDDING_CS_CHAT,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT8			len;						// 메세지 길이
	
	DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);

	GETVALUE(len);
	if(len <= 0) 
		return;

	GETDATA(&szMsg,len);

	if(pPC->GetWedding()->GetStatus() == WEDDING_STATUS_PROPOSE)
	{
		CPCMain::SendMsg(pPC, SCOPE_WEDDING, szMsg);
		CPCMain::Proc_WEDDING_CS_CHAT(pPC);
	}
}
DEFINE_PACKET_END()


//이별패킷
DEFINE_PACKET_PROC2(WEDDING_CS_PARTING,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	int			iEly;				// 소비엘리

	GETVALUE(iEly);

	CPCMain::Proc_WEDDING_CS_PARTING(pPC, iEly);

}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(WEDDING_CS_UPDATEMEMBER,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	CPCMain::Proc_WEDDING_CS_UPDATEMEMBER(pPC);
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC2(WEDDING_CS_SUMMON_RESPONSE,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT8 byAccept;
	GETVALUE(byAccept);

	CPCMain::Proc_WEDDING_CS_SUMMON_RESPONSE(pPC, byAccept);
}
DEFINE_PACKET_END()




//DB -> GS
DEFINE_PACKET_PROC(WEDDING_DS_RESPONSE)
{
	UINT8				iWeddingType;
	UINT64				iWeddingID;
	UINT32				ActCharID;
	UINT32				RcvCharID;
	char				szActCharName[LEN_NAME+1];	// 요청자이름
	char				szRcvCharName[LEN_NAME+1];	// 대상자이름
	int					iTrashItemCnt;
	TRASH_ITEM			TrashItem[1];

	GETVALUE(iWeddingType);
	GETVALUE(iWeddingID);
	GETVALUE(ActCharID);
	GETVALUE(RcvCharID);
	GETDATA(szActCharName, LEN_NAME+1);

	Trim(szActCharName);
	int len = min(strlen(szActCharName), LEN_NAME);
	szActCharName[len] = '\0';

	GETDATA(szRcvCharName, LEN_NAME+1);

	Trim(szRcvCharName);
	len = min(strlen(szRcvCharName), LEN_NAME);
	szRcvCharName[len] = '\0';

	GETVALUE(iTrashItemCnt);

	if(iTrashItemCnt == 1)
		GETDATA(&TrashItem[0], sizeof(TRASH_ITEM));

	CPCMain::Proc_WEDDING_DS_RESPONSE(iWeddingType, iWeddingID, ActCharID, RcvCharID, szActCharName, szRcvCharName, iTrashItemCnt, TrashItem);

}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(WEDDING_DS_PARTING)
{
	UINT64			iWeddingID;
	TIMESTAMP_STRUCT partingTime;
	CHARID			ActCharID;
	CHARID			PartCharID;

	GETVALUE(iWeddingID);
	GETDATA(&partingTime, sizeof(TIMESTAMP_STRUCT));
	GETVALUE(ActCharID);
	GETVALUE(PartCharID);

	CPCMain::Proc_WEDDING_DS_PARTING(iWeddingID, partingTime, ActCharID, PartCharID);

}
DEFINE_PACKET_END()