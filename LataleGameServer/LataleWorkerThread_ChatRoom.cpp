#include "stdafx.h"

#include "LataleGameLogicThread.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// 대화방 생성 요청
// CHATROOM_INFO	stChatRoomInfo;						// 생성하려고하는 대화방의 정보
// UINT8			iAdvert;							// 광고 여부 (0 , 1)
// if(iAdvert == 1)
	// TRASH_ITEM		stConsumeItem;						// 사용할 아이템
	// UINT8			iChatRoomAdvertLen;					// 광고 메세지 길이
	// TCHAR			szAdvert[iChatRoomAdvertLen];		// 광고 메세지 (최대: MAX_CHATROOM_ADVERT_LEN)
DEFINE_PACKET_PROC2(CHATROOM_CS_CREATE,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(CHATROOM_CS_CREATE) -- if(!pPC)\n");
		SC_ERROR(szError);
		sprintf(szError, "\n");
		SC_ERROR(szError);
		return;
	}

	CHATROOM_INFO stCRInfo = {0, };
	
	UINT8	iAdvert = 0;
	TRASH_ITEM	stConsumeItem;
	UINT8	iAdvertLen = 0;
	TCHAR	szAdvert[MAX_CHATROOM_ADVERT_LEN+1] = {0, };

	GETDATA(&stCRInfo, sizeof(CHATROOM_INFO));
	GETVALUE(iAdvert);
	if(0 != iAdvert)
	{
		GETDATA(&stConsumeItem, sizeof(TRASH_ITEM));
		GETVALUE(iAdvertLen);
		iAdvertLen = min(iAdvertLen, MAX_CHATROOM_ADVERT_LEN+1);
		GETDATA(szAdvert, iAdvertLen);
		//szAdvert[iAdvertLen] = '\0';
	}

	stCRInfo.iMasterCharID = pPC->GetCharID();
	_tcscpy(stCRInfo.szMasterName, pPC->GetName());

	if(0 != iAdvert)
		CPCMain::Proc_CHATROOM_CS_CREATE(pPC, iAdvert, &stCRInfo, &stConsumeItem, iAdvertLen, szAdvert);
	else
		CPCMain::Proc_CHATROOM_CS_CREATE(pPC, iAdvert, &stCRInfo);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(CHATROOM_CS_ROOMINFO_CHECK,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	//UINT8			iPasswordLen;								// 패스워드 길이.
	UINT32			uiRoomNo;
	/*CHATROOM_INFO	stCRInfo;
	ZeroMemory(&stCRInfo, sizeof(CHATROOM_INFO));*/

	//GETVALUE(stCRInfo.uiID);									// 대화방 인스턴스 아이디 (Unique Key)
	GETVALUE(uiRoomNo);								// 입장하려고 하는 대화방의 번호.
	//GETVALUE(iPasswordLen);
	//BETWEEN(0, iPasswordLen, MAX_CHATROOM_PASSWORD_LEN);
	//if(iPasswordLen)
	//	GETDATA(stCRInfo.szPassword, iPasswordLen);				// 패스워드

	CPCMain::Proc_CHATROOM_CS_ROOMINFO_CHECK(pPC, uiRoomNo);
}
DEFINE_PACKET_END()

// 대화방 입장 요청
//
DEFINE_PACKET_PROC2(CHATROOM_CS_JOIN,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	//UINT8			iPasswordLen;								// 패스워드 길이.
	CHATROOM_INFO	stCRInfo;

	GETDATA(&stCRInfo, sizeof(CHATROOM_INFO));
//	ZeroMemory(&stCRInfo, sizeof(CHATROOM_INFO));

	//GETVALUE(stCRInfo.uiID);									// 대화방 인스턴스 아이디 (Unique Key)
	//GETVALUE(stCRInfo.uiRoomNo);								// 입장하려고 하는 대화방의 번호.
	//GETVALUE(iPasswordLen);
	//BETWEEN(0, iPasswordLen, MAX_CHATROOM_PASSWORD_LEN);
	//if(iPasswordLen)
	//	GETDATA(stCRInfo.szPassword, iPasswordLen);				// 패스워드

	CPCMain::Proc_CHATROOM_CS_JOIN(pPC, &stCRInfo);
}
DEFINE_PACKET_END()

// 대화방 재수정 요청.
//
DEFINE_PACKET_PROC2(CHATROOM_CS_MODIFY,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	CHATROOM_INFO stCRInfo;
	UINT8 iPassWord;
	//ZeroMemory(&stCRInfo, sizeof(CHATROOM_INFO));
	GETVALUE(iPassWord);
	GETDATA(&stCRInfo, sizeof(CHATROOM_INFO));

	CPCMain::Proc_CHATROOM_CS_MODIFY(pPC, &stCRInfo, iPassWord);
}
DEFINE_PACKET_END()

// 대화방 퇴장 요청.
//
DEFINE_PACKET_PROC2(CHATROOM_CS_OUT,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT32			uiID;								// 대화방 인스턴스 아이디 (Unique Key)
	UINT32			uiRoomNo;							// 퇴장하려고 하는 대화방의 번호.
	UINT8			iBanOut = 0;

	GETVALUE(uiID);
	GETVALUE(uiRoomNo);
	GETVALUE(iBanOut);

	if(0 == iBanOut)
		CPCMain::Proc_CHATROOM_CS_OUT(pPC);
	else
		CPCMain::SendPacket_CHATROOM_SC_OUT(pPC, 0);
}
DEFINE_PACKET_END()

// 방장의 강제 퇴장 요청.
//
DEFINE_PACKET_PROC2(CHATROOM_CS_FORCEOUT,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);
	
	UINT32 uiRoomID;
	UINT32 uiRoomNo;
	UINT32 uiTargetCharID;

	GETVALUE(uiRoomID);
	GETVALUE(uiRoomNo);
	GETVALUE(uiTargetCharID);

	CPCMain::Proc_CHATROOM_CS_FORCEOUT(pPC, uiTargetCharID, uiRoomID, uiRoomNo);
}
DEFINE_PACKET_END()

// 방장 양도 요청.
//
DEFINE_PACKET_PROC2(CHATROOM_CS_CHANGEMASTER,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	INT32 uiTargetCharID;
	UINT32 uiRoomID;
	UINT32 uiRoomNo;

	GETVALUE(uiTargetCharID);
	GETVALUE(uiRoomID);
	GETVALUE(uiRoomNo);

	CPCMain::Proc_CHATROOM_CS_CHANGEMASTER(pPC, uiTargetCharID, uiRoomID, uiRoomNo);
}
DEFINE_PACKET_END()

// 광고 요청.
DEFINE_PACKET_PROC2(CHATROOM_CS_ADVERT,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT32			uiRoomID;
	UINT32			uiRoomNo;
	TRASH_ITEM		stConsumeItem;								// 사용할 아이템
	UINT16			iAdvertSize;
	TCHAR			szAdvertMessage[MAX_CHATROOM_ADVERT_LEN + 1] = {0,};

	GETVALUE(uiRoomID);
	GETVALUE(uiRoomNo);
	GETDATA(&stConsumeItem, sizeof(TRASH_ITEM));
	GETVALUE(iAdvertSize);
	iAdvertSize = min(iAdvertSize, MAX_CHATROOM_ADVERT_LEN+1);
	GETDATA(szAdvertMessage, iAdvertSize);
	szAdvertMessage[iAdvertSize] = '\0';

	CPCMain::Proc_CHATROOM_CS_ADVERT(pPC, uiRoomID, &stConsumeItem, szAdvertMessage);
}
DEFINE_PACKET_END()

// 대화 상대 초대 요청 (신청자). // 1:1 대화 초대 포함 (Client A -> Sv)
//
DEFINE_PACKET_PROC2(CHATROOM_CS_INVITE_REQ,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);
	UINT32	uiRcvCharID = 0;
	TCHAR	szRcvCharName[LEN_NAME+1];							// 대상자이름
	UINT8	uiInviteInRoom = 0;									// 이미 생성된 방에서 초대하는 것인지(방장), 1:1대화 초대인지
	
	CHATROOM_INFO stChatRoomInfo = {0, };

	//GETVALUE(uiRcvCharID);
	GETDATA(szRcvCharName, LEN_NAME+1);
	szRcvCharName[LEN_NAME] = '\0';

	GETVALUE(uiInviteInRoom);
	GETDATA(&stChatRoomInfo, sizeof(CHATROOM_INFO));

	if(0 == stChatRoomInfo.uiID || 0 == stChatRoomInfo.uiRoomNo)
	{
		stChatRoomInfo.iMasterCharID = pPC->GetCharID();
		_tcscpy(stChatRoomInfo.szMasterName, pPC->GetName());

		stChatRoomInfo.iLimitNum = CHATROOM_MIN_MEMBER_IN_ROOM; // 고정..1:1대화방
	}

	CPCMain::Proc_CHATROOM_CS_INVITE_REQ(pPC, /*uiRcvCharID, */szRcvCharName, &stChatRoomInfo);
}
DEFINE_PACKET_END()

// 대화 상대 초대 응답 (신청 대상). // 1:1 대화 초대 포함 (Client B -> Sv)
//
DEFINE_PACKET_PROC2(CHATROOM_CS_INVITE_ANS,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);
	TCHAR szActorName[LEN_NAME+1];								// 초대자 이름
	UINT8 iAllowed = 0, iInviteInRoom = 0;//, iPasswordLen = 0;
	//UINT32	uiID = 0;											// 대화방 인스턴스 아이디 (Unique Key)
	//UINT32	uiRoomNo = 0;										// 입장하려고 하는 대화방의 번호.
	//TCHAR	szPassword[MAX_CHATROOM_PASSWORD_LEN + 1] = {0,};	// 패스워드
	CHATROOM_INFO stChatRoomInfo = {0, };

	GETVALUE(iAllowed);
	GETDATA(szActorName, LEN_NAME+1);
	szActorName[LEN_NAME] = '\0';

	GETVALUE(iInviteInRoom);
	//if(1 == iInviteInRoom)					// 방장이 자신의 방으로 초대하는 것임.
	//{
	//	GETVALUE(uiID);
	//	GETVALUE(uiRoomNo);
	//	GETVALUE(iPasswordLen);
	//	BETWEEN(0, iPasswordLen, MAX_CHATROOM_PASSWORD_LEN);
	//	if(1 < iPasswordLen)
	//		GETDATA(szPassword, iPasswordLen);
	//}
	//else
	//{
	//	if(1 == iAllowed)
	//		iAllowed = 2;			// 1:1 대화 초대에 수락하였음.
	//}
	GETDATA(&stChatRoomInfo, sizeof(CHATROOM_INFO));
	if(1 == iAllowed && 0 >= stChatRoomInfo.uiID)
		iAllowed = 2;										// 1:1 대화 초대에 수락하였음.

	CPCMain::Proc_CHATROOM_CS_INVITE_ANS(pPC, szActorName, iAllowed, &stChatRoomInfo);
}
DEFINE_PACKET_END()

// 대화상대 특정 PC 정보 요청.
//
DEFINE_PACKET_PROC2(CHATROOM_CS_OTHERPC_INFO,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);
	TCHAR	szCharName[LEN_NAME+1];							// 대상자이름

	GETDATA(szCharName, LEN_NAME+1);
	szCharName[LEN_NAME] = '\0';

	CPCMain::Proc_CHATROOM_CS_OTHERPC_INFO(pPC, szCharName);
}
DEFINE_PACKET_END()

// 스타일 설정 저장 요청. (별도 Tabel에 저장)
//
DEFINE_PACKET_PROC2(CHATROOM_CS_SET_MYSTYLE,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	PCSTATUS_STYLE stStyle;
	//ZeroMemory(&stStyle, sizeof(PCSTATUS_STYLE));

	GETDATA(&stStyle, sizeof(PCSTATUS_STYLE));

	CPCMain::Proc_CHATROOM_CS_SET_MYSTYLE(pPC, &stStyle);
}
DEFINE_PACKET_END()

// 대화방 목록 요청.
//
DEFINE_PACKET_PROC2(CHATROOM_CS_ROOMLIST,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT8	iRoomType = 0;
	GETVALUE(iRoomType);

	CPCMain::Proc_CHATROOM_CS_ROOMLIST(pPC, iRoomType);
}
DEFINE_PACKET_END()

// 대화 상대 목록 요청.
//
DEFINE_PACKET_PROC2(CHATROOM_CS_USERLIST,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT8			iSex;
	UINT16			iMinLevel;
	UINT16			iMaxLevel;
	PCSTATUS_STYLE	stStyle;

	GETVALUE(iSex);
	GETVALUE(iMinLevel);
	GETVALUE(iMaxLevel);
	GETDATA(&stStyle, sizeof(PCSTATUS_STYLE));

	CPCMain::Proc_CHATROOM_CS_USERLIST(pPC, iSex, iMinLevel, iMaxLevel, &stStyle);
}
DEFINE_PACKET_END()
