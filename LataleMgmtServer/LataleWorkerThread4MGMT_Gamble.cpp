#include "stdafx.h"
#include "ServerMainThread.h"
#include "FunctionDebugger.h"
#include "ServerManager.h"

#include "CPacketComposer.h"
#include "SessionManager2.h"
#include "gamblemanager.h"
//	2008－9－3 百宝箱系统，温胜名

DEFINE_PACKET_PROC(GM_GAMBLE_STATUS)
{
	SERVER_ID serverID = 0;
	SERVER_ID channelID = 0;
	GETVALUE(serverID);
	GETVALUE(channelID);

	CGambleManager *pGambleManager = CGambleManager::Instance();
	UINT uGambleCount = pGambleManager->GetGambleCount();

	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(channelID);
	if (!pServerInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "** DEFINE_PACKET_PROC(GM_GAMBLE_STATUS) -- if(!pSenderInfo)\n Server: %d; ", channelID);
		SC_ERROR(szError);
		return ;
	}
	UINT64	GambleVersion = pGambleManager->GetGambleVersion();

	char cGambleData[2 * 1024];
	memset(cGambleData, 0, sizeof(cGambleData));

	unsigned short uFinished	= 0;
	GLOBAL_STRING_ID stringID	= 0;
	UINT uCount					= 0;
	char *pData					= cGambleData;

	//	向所取的服务器发送数据
	for (UINT uIndex = 0; uIndex < uGambleCount; uIndex++)
	{
		t_Gamble_Struct status;
		t_Gamble_Status Info;
		memset(&Info, 0, sizeof(Info));
		memset(&status, 0, sizeof(status));
		pGambleManager->GetGambleStatus(uIndex, status);

		Info.itemID			= status.itemID;
		Info.nBuyStep		= status.nBuyStep;
		Info.uGambleIndex	= uIndex;
		Info.uSetID			= status.SetID;

		memcpy(pData + uCount * sizeof(t_Gamble_Status), &Info, sizeof(t_Gamble_Status));
		uCount++;
		//	达到发送的字节数，就向服务器发送数据
		if (uCount * sizeof(t_Gamble_Status) > 2 * 1024 - sizeof(t_Gamble_Status) - 1)
		{
			CPacketComposer packet(MG_GAMBLE_STATUS);
			packet << stringID;	
			if (uIndex + 1 == uGambleCount)
			{
				uFinished = 1;
			}
			packet << uFinished;
			packet << GambleVersion;
			unsigned short usServerPoint = GambleVersion % GAMBLE_SERVER_POINT_NUM;
			if (usServerPoint == 0)
			{
				usServerPoint = 1;
			}
			else
			{
				usServerPoint = 0;
			}
			packet << usServerPoint;
			packet << uCount;
			packet.PushBack(cGambleData, uCount * sizeof(t_Gamble_Status));
			CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
			uCount = 0;
			memset(cGambleData, 0, sizeof(cGambleData));
		}
	}
	if (uCount > 0)
	{
		uFinished = 1;
		CPacketComposer packet(MG_GAMBLE_STATUS);
		packet << stringID;	
		packet << uFinished;
		packet << GambleVersion;
		unsigned short usServerPoint = GambleVersion % GAMBLE_SERVER_POINT_NUM;
		if (usServerPoint == 0)
		{
			usServerPoint = 1;
		}
		else
		{
			usServerPoint = 0;
		}
		packet << usServerPoint;

		packet << uCount;
		packet.PushBack(cGambleData, uCount * sizeof(t_Gamble_Status));
		CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	}

	//	发送玩家名字
	char szData[1024 *2];
	memset(szData, 0, sizeof(szData));

	uCount = 0;
	UINT uDataSize = 0;
	char *pDataStart = szData;
	for (UINT uNameIndex = 0; uNameIndex < GAMBLE_MAX; ++uNameIndex)
	{
		t_Gamble_Name_Com gnc;
		memset(&gnc, 0, sizeof(gnc));
		gnc.uGambleIndex = uNameIndex;
		memcpy(gnc.szName, pGambleManager->m_GambleName[uNameIndex].szName, LEN_NAME);
		memcpy(pDataStart + uCount * sizeof(t_Gamble_Name_Com), &gnc, sizeof(gnc));
		uCount++;

		if (uCount * sizeof(t_Gamble_Name_Com) > 2 * 1024 - sizeof(t_Gamble_Name_Com) - 1)
		{
			CPacketComposer packet(MG_GAMBLE_NAME);
			packet << uCount;
			packet.PushBack(szData, uCount * sizeof(t_Gamble_Name_Com));
			CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
			uCount = 0;
			memset(szData, 0, sizeof(szData));
		}			
	}
	if (uCount > 0)
	{
		CPacketComposer packet(MG_GAMBLE_NAME);
		packet << uCount;
		packet.PushBack(szData, uCount * sizeof(t_Gamble_Name_Com));
		CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	}
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(GM_GAMBLE_BUY)
{
	SERVER_ID		worldID		= 0;
	SERVER_ID		channelID	= 0;
	//UINT64			uSequenceID = 0;
	UINT			uIndex		= GAMBLE_MAX + 1;
	UINT32			charID		= 0;
	UINT64			uGambleVersion = 0;
	CONTAINER_SLOT	containerSlot;
	memset(&containerSlot, 0, sizeof(containerSlot));
	ITEMNO			itemNo	= 0;

	GETVALUE(worldID);
	GETVALUE(channelID);
	GETVALUE(uGambleVersion);
	GETVALUE(charID);
	//GETVALUE(uSequenceID);
	GETVALUE(uIndex);
	GETDATA(&containerSlot, sizeof(containerSlot));
	GETVALUE(itemNo);

	CGambleManager *pGambleManager = CGambleManager::Instance();

	UINT64 GambleVersion = pGambleManager->GetGambleVersion();

	bool bIsServerBuyFlag = false;
	int nRes = pGambleManager->BuyItem(uIndex, uGambleVersion, bIsServerBuyFlag);
	
	if (nRes == 0)
	{
		//	购买成功,发送消息给所有的服务器，说明购买成功
		GLOBAL_STRING_ID stringID	= 0;
		unsigned short usResult		= 0;
		t_Gamble_Struct statusstruct;
		memset(&statusstruct, 0, sizeof(statusstruct));

		t_Gamble_Status status;
		memset(&status, 0, sizeof(status));

		pGambleManager->GetGambleStatus(uIndex, statusstruct);
		status.nBuyStep			= statusstruct.nBuyStep;
		status.itemID			= statusstruct.itemID;
		status.uGambleIndex		= uIndex;
		status.uSetID			= statusstruct.SetID;

		if (bIsServerBuyFlag)
		{	
			usResult = 1;
		}
		CPacketComposer packet(MG_GAMBLE_BUY);
		packet << stringID;
		packet << worldID;
		packet << channelID;
		packet << charID;
		packet << GambleVersion;	
		packet << usResult;
		//packet << uSequenceID;
		packet.PushBack(&status, sizeof(status));
		packet.PushBack(&containerSlot, sizeof(containerSlot));
		packet << itemNo;

		//	向本World的所有的GS发送消息
		int nServers = 0;
		SERVER_INFO serverInfos[MAX_GAMESERVERS];
		memset(serverInfos, 0, sizeof(serverInfos));

		GetServerManager()->GetGameServerInfos(worldID,serverInfos,nServers);

		for(int i = 0; i < nServers; ++i)
		{
			CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(serverInfos[i].serverID);
			if(pServerInfo)
			{
				CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
			}
		}
	}
	else
	{
		GLOBAL_STRING_ID stringID	= 0;
		unsigned short usResult		= 0;
		if (nRes == 1)
		{
			usResult = 1;
		}
		else if (nRes == 2)
		{
			usResult = 2;
		}
		else if (nRes == 3)
		{
			usResult = 3;
		}
		else
		{
			usResult = 4;
		}
		t_Gamble_Struct statusstruct;
		memset(&statusstruct, 0, sizeof(statusstruct));

		t_Gamble_Status status;
		memset(&status, 0, sizeof(status));
		pGambleManager->GetGambleStatus(uIndex, statusstruct);
		status.nBuyStep = statusstruct.nBuyStep;
		status.itemID	= statusstruct.itemID;
		status.uSetID	= statusstruct.SetID;
		status.uGambleIndex = uIndex;

		stringID = usResult;
		CPacketComposer packet(MG_GAMBLE_BUY);
		packet << stringID;
		packet << worldID;
		packet << channelID;
		packet << charID;
		packet << GambleVersion;	
		packet << usResult;
		packet.PushBack(&status, sizeof(status));
		packet.PushBack(&containerSlot, sizeof(containerSlot));
		packet << itemNo;

		//	向发送购买消息的服务器发送
		CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(channelID);
		if (!pServerInfo)
		{
			char szError[512] = {0,};
			sprintf(szError, "** DEFINE_PACKET_PROC(GM_GAMBLE_BUY) -- if(!pSenderInfo)\n Server: %d; ", channelID);
			SC_ERROR(szError);
			return ;
		}
		CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	}
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(GM_GAMBLE_STATUS_UPDATE)
{
	SERVER_ID		worldID			= 0;
	SERVER_ID		channelID		= 0;
	UINT64			GambleVersion	= 0;
	UINT			uIndex			= GAMBLE_MAX + 1;
	ITEMID			itemID			= 0;
	char			szName[LEN_NAME+1];
	memset(szName, 0, sizeof(szName));
	UINT32			uSetID			= 0;

	GETVALUE(worldID);
	GETVALUE(channelID);
	GETVALUE(GambleVersion);
	GETVALUE(uIndex);
	GETVALUE(itemID);
	GETVALUE(uSetID);
	GETDATA(szName, LEN_NAME);

	CGambleManager *pGambleManager = CGambleManager::Instance();
	if (pGambleManager->GetGambleVersion() != GambleVersion)
	{
		return ;
	}
	int nRes = pGambleManager->UpdateBuyItem(uIndex, itemID, uSetID);
	pGambleManager->UpdateBuyName(uIndex, szName);

	if (nRes == 0)
	{		
		CPacketComposer packet(MG_GAMBLE_STATUS_UPDATE);
		packet << GambleVersion;
		packet << uIndex;
		packet << itemID;
		packet << uSetID;
		packet.PushBack(szName, LEN_NAME);
	
		// 向所有的服务器发送更新的消息	
		int nServers = 0;
		SERVER_INFO serverInfos[MAX_GAMESERVERS];
		memset(serverInfos, 0, sizeof(serverInfos));

		GetServerManager()->GetGameServerInfos(worldID,serverInfos,nServers);

		for(int i = 0; i < nServers; ++i)
		{
			CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(serverInfos[i].serverID);
			if(pServerInfo)
			{
				CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(), packet.GetBuffer(), packet.GetLength());
			}
		}
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(GM_GAMBLE_UN_BUY)
{
	SERVER_ID		worldID			= 0;
	SERVER_ID		channelID		= 0;
	UINT64			GambleVersion	= 0;
	UINT			uIndex			= GAMBLE_MAX + 1;

	GETVALUE(worldID);
	GETVALUE(channelID);
	GETVALUE(GambleVersion);
	GETVALUE(uIndex);

	CGambleManager *pGambleManager = CGambleManager::Instance();
	if (pGambleManager->GetGambleVersion() != GambleVersion)
	{
		return ;
	}
	int nRes = pGambleManager->ResetBuyStep(uIndex);
	if (nRes == 0)
	{
		CPacketComposer packet(MG_GAMBLE_UN_BUY);
		packet << GambleVersion;
		packet << uIndex;
	
		// 向所有的服务器发送更新的消息	
		int nServers = 0;
		SERVER_INFO serverInfos[MAX_GAMESERVERS];
		memset(serverInfos, 0, sizeof(serverInfos));

		GetServerManager()->GetGameServerInfos(worldID,serverInfos,nServers);

		for(int i = 0; i < nServers; ++i)
		{
			CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(serverInfos[i].serverID);
			if(pServerInfo)
			{
				CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(), packet.GetBuffer(), packet.GetLength());
			}
		}
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(GM_GAMBLE_BROADCAST_GETTED_ITEM)
{
	char szName[LEN_NAME + 1];
	memset(szName, 0, sizeof(szName));
	t_Gamble_Getted_Item gambleGItem;
	memset(&gambleGItem, 0, sizeof(gambleGItem));

	GETDATA(szName, LEN_NAME + 1);
	GETDATA(&gambleGItem, sizeof(gambleGItem));

	CPacketComposer packet(MG_GAMBLE_BROADCAST_GETTED_ITEM);
	packet.PushBack(szName, sizeof(szName));
	packet.PushBack(&gambleGItem, sizeof(gambleGItem));

	GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_GS);
	GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_IDS);
	GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_PS);	
}
DEFINE_PACKET_END()