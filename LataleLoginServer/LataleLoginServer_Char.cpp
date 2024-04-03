// LataleWorkerThread_Char.cpp

#include "stdafx.h"

#include <list>
//using namespace std;


//#ifndef _USE_WORKERTHREAD_WITH_MQ
//	#include "LaTaleWorkerThread_Login.h"
//#else
	#include "ServerMainThread.h"
//#endif

#include "LT_Error.h"

#define ISVALID_USERID(X) (X>0)
#define CHECK_USERID(X)		if(!ISVALID_USERID(X)) return

#include "../LataleGameLogic/ItemStruct.h"


#if 0

DEFINE_PACKET_PROC(CHAR_CS_GETLIST)
{
	pBuffer; dwLen;

	USERID	userID = 0;
	GETVALUE(userID);
	CHECK_USERID(userID);

	RESULTCODE resultCode = LT_NO_ERROR;

	UINT8			numOfChars = 0;
	CHARACTER_INFO2	charInfos[MAX_CHAR_NUM] = {0,};
	
	// 아이템
	CONTAINER_ITEM_LIST tFigureList;
	tFigureList.clear();

	CPacketComposer packet(CHAR_SC_GETLIST);
	if(!m_AccountDB.GetCharList(userID,numOfChars,charInfos,MAX_CHAR_NUM))
	{
		resultCode = LT_ERROR_FAILED;
		packet << resultCode;
	}
	else
	{
		packet << resultCode;

		// Name,Type,Lv + BaseEquip + BaseFashion

		packet << numOfChars;

		for(int i=0;i<numOfChars;++i)
		{
			
			packet.PushBack(&charInfos[i],sizeof(charInfos[i]));


			//////////////////////////////////////////////////////////////////////////
			//
			// Item Section Start
			//

			// for item test
			{
				// 아이템
				DBPCItem tDBPCItem = {0,};
				CONTAINER_ITEM tContainerItem ;

				////memset(&tDBPCItem, 0, sizeof(tDBPCItem));
				////memset(&tContainerItme, 0, sizeof(tContainerItem));

				if(!m_AccountDB.GetCharFigureInfo(charInfos[i].BaseInfo.uiGlobalID < 0xFFFFFFFF , tDBPCItem))
				{
					tContainerItem.SlotInfo.ContainerType = (CONTAINER_TYPE)tDBPCItem.ContainerInfo.ContainerType;
					tContainerItem.SlotInfo.SlotIndex = tDBPCItem.ContainerInfo.SlotIndex;

					memcpy(&tContainerItem.Item, &tDBPCItem.ItemData, sizeof(ITEM));
				}
				
				//std::list<int> aa;
				//std::vector<int> abc;

				//int iA = 1;

				//aa.push_back(iA);
				//abc.push_back(iA);
				
				//tFigureList.insert(tFigureList.end(), tContainerItem);

			}

		}

		// 아이템
		if(tFigureList.size() > 0)
		{
#if 0
			packet.PushBack((UINT16)tFigureList.size());

			CONTAINER_ITEM_ITOR itrCurr = tFigureList.begin();

			while(itrCurr != tFigureList.end())
			{
				packet.PushBack((LPVOID)&itrCurr,sizeof(CONTAINER_ITEM));

				++itrCurr;
			}

#endif
		}


		// Item Section End

	}

	SENDPACKET(packet.GetBuffer(),packet.GetLength());

	//if(numOfChars>0)
	//{
	//	for(int i=0;i<numOfChars;++i)
	//	{

	//		// Send base Equip + ...
	//		//packet.Init(...);
	//		//charInfos[i].uiCharID;

	//		//if(!m_AccountDB.GetCharFigureInfo(charInfos[i].uiCharID,...))
	//		//{
	//		//	SENDPACKET(...);
	//		//}
	//		
	//	}
	//}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHAR_CS_CREATE)
{
	pBuffer; dwLen;

	RESULTCODE resultCode = LT_ERROR_FAILED;

	CHARACTER_INFO2	charInfo = {0,};
	CHAR_FIGURE charFigure = {0,};

	GETDATA(&charInfo,sizeof(CHARACTER_INFO2));
	GETDATA(&charFigure,sizeof(CHAR_FIGURE));

	CHECK_USERID(charInfo.uiUserID);

	CHARID	uiCharID = 0;

	// uiCharID 설정 (......)
	// for testing
	//{
		//uiCharID = 20;
		//charInfo.uiCharID = uiCharID;
	//}

	if(!m_AccountDB.CreateChar(charInfo,charFigure,uiCharID))
	{
		resultCode = LT_ERROR_FAILED;
	}

	CPacketComposer packet(CHAR_SC_CREATE);
	packet.PushBack(resultCode);
	packet.PushBack(uiCharID);

	SENDPACKET(packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(CHAR_CS_CHECK_CHARNAME)
{
	pBuffer; dwLen;

	RESULTCODE resultCode = LT_ERROR_FAILED;
	DECLARE_VAR(TCHAR,szNewCharName,LEN_NAME);
	GETDATA(szNewCharName,LEN_NAME);

	m_AccountDB.IsUsed(szNewCharName,resultCode);

	CPacketComposer packet(CHAR_SC_CHECK_CHARNAME);
	packet.PushBack(resultCode);						// LT_NO_ERROR(사용가능), LT_ERROR_FAILED(캐릭터명 중복)
	SENDPACKET(packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHAR_CS_DELETE)
{
	pBuffer; dwLen;

	RESULTCODE resultCode = LT_ERROR_FAILED;
	USERID	userID = 0;
	CHARID	charID = 0;
	DECLARE_VAR(TCHAR,szSN,LEN_SN);

	GETVALUE(userID);
	GETVALUE(charID);
	GETDATA(szSN,LEN_SN);

	CHECK_USERID(userID);

	if(!m_AccountDB.DeleteChar(userID,charID,szSN,resultCode))
	{
		resultCode = LT_ERROR_DBERROR;
	}

	CPacketComposer packet(CHAR_SC_DELETE);
	packet.PushBack(resultCode);
	SENDPACKET(packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(CHAR_CS_SELECT)
{
	pBuffer; dwLen;

	RESULTCODE resultCode = LT_ERROR_FAILED;
	USERID	userID = 0;
	CHARID	charID = 0;
	CHANNELID channelID = 0;		// 접속할 채널
	
	GETVALUE(userID);
	GETVALUE(charID);
	GETVALUE(channelID);

	CHECK_USERID(userID);

	// SendBookingInfoToGameServer(worldID,channelID,uid,charID,passport);
	// if(OK)
	//{
		//MAP_INFO mapInfo = {0,};

		// GetMapInfo(charID,mapInfo);

		resultCode = LT_NO_ERROR;

		CPacketComposer packet(CHAR_SC_SELECT);
		packet.PushBack(resultCode);
		// charInfo2
		// posInfo;
		// statusInfo;
		//packet.PushBack(&mapInfo,sizeof(mapInfo));

		SENDPACKET(packet.GetBuffer(),packet.GetLength());
	//}
}
DEFINE_PACKET_END()

#endif