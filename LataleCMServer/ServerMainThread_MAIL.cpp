// ServerMainThread_Char.cpp

#include "stdafx.h"
#include "ServerMainThread.h"

#include "LT_Error.h"

#include "ODBC4AccountDB.h"
#include "ODBC4GameDB.h"

#include "Util.h"
#include "PacketID.h"
#include "packetID4GM.h"

#include <list>
using namespace std;

DEFINE_PACKET_PROC(MAILBOX_CS_GETLIST)
{
	UNREFERENCED_PARAMETER(pSessionContext);
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	//char szID[LEN_ID+1];
	//char szPW[LEN_PW+1];
	//int iVersion;
	//UINT16 major = 0;
	//UINT16 minor = 0;
	//UINT32 option = 0;

	//GETDATA(szID, LEN_ID+1);
	//GETDATA(szPW, LEN_PW+1);
	//GETVALUE(iVersion);
	//GETVALUE(major);
	//GETVALUE(minor);
	//GETVALUE(option);

	//GLOBAL_STRING_ID uiErrorID = 0;
	

}
DEFINE_PACKET_END()
