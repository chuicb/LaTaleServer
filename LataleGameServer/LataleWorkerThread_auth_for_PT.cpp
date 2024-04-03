// lataleWorkerThread_auth_for_PT.cpp

#include "stdafx.h"
#include "LaTaleWorkerThread.h"
#include "LT_Error.h"
#include "pc.h"
#include "PCManager.h"

#include "LTAutoPtr.h"



// for PT
//{
DEFINE_PACKET_PROC(AUTH_CS_LOGIN)
{
	int resultCode		= LT_NO_ERROR;

	TCHAR		id[LEN_ID];
	TCHAR		pw[LEN_PW];
	USERID		uiUserID = 0;
	PASSPORT	passport = 0;

	GETDATA(&id,LEN_ID);
	GETDATA(&pw,LEN_PW);

	CPacketComposer packet(AUTH_SC_LOGIN);
	packet << resultCode << uiUserID << passport;
	SENDPACKET(packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()
//}