// LataleWorkerThread_chat.cpp

#include "stdafx.h"
#include "LataleGameLogicThread.h"

#include "PC.h"
#include "PCManager.h"

#include "PCMain.h"

#include <string>

#include "../LataleCheatSystem/SPCommandDef.h"
#include "../LataleCheatSystem/CheatCommandManager.h"

#include "Util.h"


#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

DEFINE_PACKET_PROC2(CHAT_CS_MSG,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	enum BROADCAST_SCOPE	scope;				// 브로드캐스팅 범위
	UINT32			destination;				// 대상(CHARID,partyID,channelID,worldID)
	UINT8			len;						// 메세지 길이
	UINT8			nCharName = 0;

	DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);
	DECLARE_VAR(TCHAR,szReceiverName,MAX_LEN_NAME);

	GETVALUE(scope);
	GETVALUE(destination);
	GETVALUE(len);

	BETWEEN(0,len,MAX_CHATMSG_LEN);
	if(len <= 0) 
		return;

	GETDATA(&szMsg,len);

	Trim(szMsg);

	if(_tcslen(szMsg) < 1) 
		return;

	if(scope == SCOPE_WHISPER)
	{
		GETVALUE(nCharName);
		BETWEEN(0,nCharName,LEN_NAME);
		if(nCharName < 1)
			return;

		GETDATA(&szReceiverName,nCharName);
	}

	// 2007-2-12 : shanda 의 요구로 추가 
	// scope : 유저에 의해서는 절대 불가
	if( scope == SCOPE_CHANNEL || scope == SCOPE_BROADCAST || scope == SCOPE_WORLD ) return; 

	// chat 시간 
	if(pPC->AvailableChat())
	{
		CPCMain::SendMsg(pPC,scope,szMsg,szReceiverName);
		pPC->SetChattingTime(GetTickCount());
	}
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC2(MSG_CS_NOTICE,pPC)
{
	//CLTAutoPtr<CPC> apPC(pPC);

	//RESULTCODE		resultCode = LT_NO_ERROR;
	//UINT8			displayTime = 0;			// 0(forever), sec
	//UINT8			optionFlags = 0;			// reserved. display 효과 용도(캄박임,칼라,...)
	//											// CHAT_COLOR.LDT::ItemID
	//UINT16			len = 0;					// 메세지 길이
	//TCHAR			szMsg[MAX_CHATMSG_LEN+1];	// 메세지

	//memset(&szMsg,0,sizeof(szMsg));

	//GETVALUE(displayTime);
	//GETVALUE(optionFlags);
	//GETVALUE(len);
	//if(len > 0) 
	//	GETDATA(&szMsg,len);

	//CPacketComposer packet(MSG_SC_NOTICE);
	//if(resultCode == LT_NO_ERROR && len > 0)
	//{
	//	packet << resultCode << displayTime << optionFlags << len;
	//	packet.PushBack(szMsg,(USHORT)len);
	//	GetPCMgr()->BroadcastPacket(packet);
	//}
}
DEFINE_PACKET_END()

