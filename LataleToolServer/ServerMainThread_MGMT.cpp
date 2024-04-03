// ServerMainThread_MGMT.cpp

#include "stdafx.h"
#include "ServerMainThread.h"

//#include "../include/ZLib/zlib.h"
//#pragma comment(lib,"../lib/ZLib/Zdll.lib")

//// MS 로부터 등록할 것을 요청 받음
//DEFINE_PACKET_PROC(MG_REGISTER_SERVER_REQ)
//{
//	SERVER_INFO serverInfo = {0,};
//
//	serverInfo.worldID = g_WorldID;
//	serverInfo.serverID = g_ServerID;
//	_tcsncpy(serverInfo.localIP,g_sServerLocalIP.c_str(),LEN_IP);
//	_tcsncpy(serverInfo.publicIP,g_sServerPublicIP.c_str(),LEN_IP);
//	serverInfo.port = g_ServerPort;
//
//	_stprintf(serverInfo.name,"TS_%02d",g_ServerID);
//
//	serverInfo.maxUsers = 0;
//	serverInfo.curUsers = 0;
//	serverInfo.serverType = SERVERTYPE_TOOL;
//	serverInfo.optionFlags = 0;
//
//	CPacketComposer packet(GM_REGISTER_SERVER);
//	packet.PushBack(&serverInfo,sizeof(SERVER_INFO));
//	CIOCPThread2::SendPacket2(pSessionContext,packet.GetBuffer(),packet.GetLength());
//}
//DEFINE_PACKET_END()


DEFINE_PACKET_PROC(TOOL_CS_LDT2DB_SELECT)
{
	GLOBAL_STRING_ID	uiErrorID = 0;
	UINT32				uiTableType = 0;				// 1(MapInfo),2(GiftInfo),3(ItemInfo)

	GETVALUE(uiTableType);

	if(uiTableType < 1)
		return;

	// select
	if(!pThis->m_AccountDB.LDT2DB_Select(uiTableType))
	{
		uiErrorID = 8000003;							// DB Error!!!
	}
	else
	{
		pThis->m_AccountDB.InitBindCol();

		UINT32				uiLen = 0;
		TCHAR				szData[4096];

		int nFieldCount = 0;
		TCHAR szFields[10][MAX_PATH] = {0,};
		static const TCHAR* c_pszSEPARATOR = ";";

		if(uiTableType == 1)
		{
			//index,MapID,Name,Desc
			nFieldCount = 4;
		}
		else if(uiTableType == 2)
		{
			//Index,ItemID,Name,Desc,Price,CashPrice,IsCashItem,Type,SubType,PosID
			nFieldCount = 10;
		}
		else if(uiTableType == 3)
		{
			//GiftID,GroupID,Subject,desc,ItemID,ItemName,ItemRare,ItemCount,Ely
			nFieldCount = 9;
		}

		for(int i=0;i<nFieldCount;++i)
			pThis->m_AccountDB.BindCol(szFields[i],MAX_PATH);

		while(pThis->m_AccountDB.Fetch())
		{
			ZeroMemory(szData,sizeof(szData));

			for(int i=0;i<nFieldCount;++i)
			{
				_tcscat(szData,szFields[i]);
				_tcscat(szData,c_pszSEPARATOR);
			}
			
			{
				uiLen = _tcslen(szData) + 1;

				CPacketComposer packet(TOOL_SC_LDT2DB_SELECT);
				packet << uiErrorID << uiTableType;
				packet << uiLen;
				if(uiLen > 0)
					packet.PushBack(szData,uiLen);
				SENDPACKET_PLAINTEXT(packet);
			}

			ZeroMemory(szFields,sizeof(szFields));
		}
		pThis->m_AccountDB.ClearMoreResults(); 
	}
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(TOOL_CS_LDT2DB_DELETE)
{
	GLOBAL_STRING_ID	uiErrorID = 0;
	UINT32				uiTableType = 0;				// 1(MapInfo),2(GiftInfo),3(ItemInfo)

	GETVALUE(uiTableType);

	if(uiTableType < 1)
		return;

	// delete
	if(!pThis->m_AccountDB.LDT2DB_Delete(uiTableType))
	{
		uiErrorID = 8000003;							// DB Error!!!
	}

	CPacketComposer packet(TOOL_SC_LDT2DB_DELETE);
	packet << uiErrorID << uiTableType;
	SENDPACKET_PLAINTEXT(packet);}
DEFINE_PACKET_END()

//
//DEFINE_PACKET_PROC(TOOL_CS_LDT2DB_UPDATE)
//{
//	GLOBAL_STRING_ID	uiErrorID = 0;
//	UINT32				uiTableType = 0;				// 1(MapInfo),2(GiftInfo),3(ItemInfo)
//	UINT32				uiLen = 0;
//	TCHAR				szData[1024] = {0,};
//
//	GETVALUE(uiTableType);
//
//	if(uiTableType < 1)
//		return;
//
//	GETVALUE(uiLen);
//	if(uiLen > 0)
//		GETDATA(szData,uiLen);
//
//
//	//TCHAR szDest[1024] = {0,};
//
//	//int     nDest;
//	//nDest = 1024;
//
//	//int ret = uncompress((Bytef *)szDest,(uLongf *)&nDest,( const Bytef *)szData,uiLen);
//	//if(ret == 0)
//	//{
//	//	// Update
//	//	//if(!pThis->m_AccountDB.ItemInfo_Select())
//	//	//{
//	//	//	uiErrorID = 8000003;							// DB Error!!!
//	//	//}
//	//}
//	//else
//	//{
//	//	uiErrorID = DEFAULT_ERROR_ID;	
//	//}
//
//	CPacketComposer packet(TOOL_SC_LDT2DB_UPDATE);
//	packet << uiErrorID << uiTableType;
//	SENDPACKET_PLAINTEXT(packet);
//}
//DEFINE_PACKET_END()


DEFINE_PACKET_PROC(TOOL_CS_LDT2DB_UPDATE)
{
	GLOBAL_STRING_ID	uiErrorID = DEFAULT_ERROR_ID;
	UINT32				uiTableType = 0;				// 1(MapInfo),2(GiftInfo),3(ItemInfo)
	UINT32				uiLen = 0;
	TCHAR				szSQL[4096] = {0,};

	GETVALUE(uiTableType);

	if(uiTableType < 1)
		return;

	GETVALUE(uiLen);
	if(uiLen > 0)
	{
		GETDATA(szSQL,uiLen);

		if(!pThis->m_AccountDB.ExecuteDirect(szSQL))
		{
			uiErrorID = 8000003;							// DB Error!!!
			DebugPrint("[ERROR] TOOL_CS_LDT2DB_UPDATE : SQL=[%s]\n",szSQL);
		}
		else
			uiErrorID = 0;	
	}

	//CPacketComposer packet(TOOL_SC_LDT2DB_UPDATE);
	//packet << uiErrorID << uiTableType;
	//SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()