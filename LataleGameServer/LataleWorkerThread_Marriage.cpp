#include "stdafx.h"

#include "LataleGameLogicThread.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"
#include "ConnectorGS2MS.h"
extern CConnectorGS2MS g_Connector2MS;

#ifdef __ADD_WEDDING


DEFINE_PACKET_PROC2(MARRY_CS_BEG, pPC)
{
	CHARID charID = 0;
	char   szName[LEN_NAME];	
	memset(szName, 0, sizeof(szName));

	GETVALUE(charID);
	GETDATA(szName, LEN_NAME);

	if (pPC->GetMarriageInfo().IsMarried())
	{
		//	已经结婚了
		return ;
	}
	CPC *pPCBeBegged = GetPCMgr()->FindByCharID(charID);
	if (pPCBeBegged == NULL)
	{
		//	玩家不在当前的服务器，无法结婚
		return ;
	}
	if (pPCBeBegged->GetMarriageInfo().IsMarried())
	{
		//	被请求的玩家已经结婚
		return ;
	}
	// 检查玩家和被请求的玩家是否满足结婚的条件
	if (!CPCMain::CanMarry(pPC))
	{
		//	请求的玩家不符合结婚条件
		return ;
	}
	if (!CPCMain::CanMarry(pPCBeBegged))
	{
		//	被请求的玩家不符合结婚条件
		return ;
	}
	
	pPC->GetMarriageInfo().SetCharIDForBeg(pPCBeBegged->GetCharID());

	//	符合条件，那么向被强求的玩家发送结婚请求
	CPacketComposer packet(MARRY_SC_BEG_TO_PC_BE_QUESTED);
	packet << pPC->GetCharID();
	packet.PushBack(pPC->GetName(),LEN_NAME);
	SENDPACKET2(pPCBeBegged, packet);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(MARRY_CS_ANSWER_TO_BEG, pPC)
{
	CHARID  charID = 0;
	BYTE    byAccept = 2;
	
	GETVALUE(charID);
	GETVALUE(byAccept);

	CPC *pPCBegging = GetPCMgr()->FindByCharID(charID);
	if (pPCBegging == NULL)
	{
		//	玩家不在当前的GS，无法完成结婚
		return ;
	}
	if (byAccept != 0 && byAccept != 1)
	{
		//	发送的结果不对，无法结婚
		return ;
	}
	if (byAccept == 0)
	{
		//	被请求的玩家不同意结婚
		return ;
	}
	//	设置两个玩家都为结婚状态
	pPC->GetMarriageInfo().SetMarried(true);
	pPCBegging->GetMarriageInfo().SetMarried(true);
	//	被请求的玩家同意结婚，那么，向数据库发送操作
	CPCMain::Marriage_DB_Save(pPC, pPCBegging);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(MARRY_CS_DIVORCE, pPC)
{
	BYTE	byForce = 2;		//	是否强制离婚,0为非强制，1为强制
	GETVALUE(byForce);
	if (byForce != 0 && byForce != 1)
	{
		//	请求的状态不对
		return ;
	}
	if (!pPC->GetMarriageInfo().IsMarried())
	{
		//	玩家没有结婚，无法离婚
		return ;
	}

	if (byForce == 0)	//	非强制离婚，那么向结婚的对象发送离婚请求
	{
		t_Marriage_Info MarriageInfo = pPC->GetMarriageInfo().GetMarriageInfo();
		CPC *pPCQuest = GetPCMgr()->FindByCharID(MarriageInfo.charID);
		if (pPCQuest == NULL)
		{
			//	玩家不在当前的服务器，无法离婚
			return ;
		}
		CPacketComposer packet(MARRY_SC_DIVORCE_TO_PC_BE_QUESTED);
		SENDPACKET2(pPCQuest, packet);
		return ;
	}
	if (byForce == 1)
	{
		//	检查玩家是否满足强制离婚的条件
		if (!CPCMain::CheckDivorceMarriage(pPC))
		{
			//	不满足强制离婚的条件,无法离婚
			return ;
		}

		//	满足条件，那么发送数据库操作
		CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(!pMsg)
		{
			return;
		}	
		pMsg->Init(WEDDING_SD_DIVORCE);
		DBDIVORCE dbDivorce;
		memset(&dbDivorce, 0, sizeof(dbDivorce));
		dbDivorce.uiMarriageID	= pPC->GetMarriageInfo().GetMarriageInfo().uMarriageID;
		dbDivorce.uiType		= 1;
		dbDivorce.uiCharID1		= pPC->GetCharID();
		dbDivorce.uiCharID2		= pPC->GetMarriageInfo().GetMarriageInfo().charID;
		memcpy(dbDivorce.szName1, pPC->GetName(), LEN_NAME);
		memcpy(dbDivorce.szName2, pPC->GetMarriageInfo().GetMarriageInfo().szName, LEN_NAME);

		pMsg->PushBack(&dbDivorce, sizeof(dbDivorce));

		if(!GetDBJobQueueEx()->AddDBJob(pMsg)) 
		{
			GetDBJobQueueEx()->Free(pMsg);
		}		
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(MARRY_CS_ANSWER_TO_DIVORCE, pPC)
{
	BYTE byAccept = 2;
	GETVALUE(byAccept);
	if (byAccept != 0 && byAccept != 1)
	{
		return ;
	}
	if (!pPC->GetMarriageInfo().IsMarried())
	{
		//	没有结婚，无法发送本消息
		return ;
	}
	if (byAccept == 0)
	{
		//	玩家不同意离婚, 向请求的玩家发送不同意的消息
		CPacketComposer packet(MARRY_SC_DIVORCE);
		GLOBAL_STRING_ID errorID = 1;
		packet << errorID;
		//	找到请求离婚的玩家，发送拒绝离婚的信息
		CPC *pPCAnother = GetPCMgr()->FindByCharID(pPC->GetMarriageInfo().GetMarriageInfo().charID);
		if (pPCAnother == NULL)
		{
			return ;
		}
		SENDPACKET2(pPCAnother, packet);
		return ;
	}
	if (byAccept == 1)
	{
		//	同意离婚，发送数据库操作
		CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(!pMsg)
		{
			return;
		}	
		pMsg->Init(WEDDING_SD_DIVORCE);
		DBDIVORCE dbDivorce;
		memset(&dbDivorce, 0, sizeof(dbDivorce));
		dbDivorce.uiMarriageID	= pPC->GetMarriageInfo().GetMarriageInfo().uMarriageID;
		dbDivorce.uiType		= 0;
		dbDivorce.uiCharID1		= pPC->GetMarriageInfo().GetMarriageInfo().charID;
		dbDivorce.uiCharID2		= pPC->GetCharID();
		memcpy(dbDivorce.szName1, pPC->GetMarriageInfo().GetMarriageInfo().szName, LEN_NAME);
		memcpy(dbDivorce.szName2, pPC->GetName(), LEN_NAME);

		pMsg->PushBack(&dbDivorce, sizeof(dbDivorce));

		if(!GetDBJobQueueEx()->AddDBJob(pMsg)) 
		{
			GetDBJobQueueEx()->Free(pMsg);
		}		
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(WEDDING_DS_COUPLE)
{
	UINT32			dwError;
	DBMARRIAGE		stDBMarriage;

	memset(&stDBMarriage, 0, sizeof(stDBMarriage));

	GETVALUE(dwError);
	GETDATA(&stDBMarriage, sizeof(stDBMarriage));

	//	结婚
	if (dwError != 0)
	{
		//	结婚失败，向结婚当事人发送结婚失败消息
		return ;
	}
	//	结婚成功，那么向所有的服务器广播结婚成功的消息
	CPacketComposer packet(GM_MARRIAGE_BROADCAST);
	packet.PushBack(&stDBMarriage, sizeof(stDBMarriage));
	if(g_Connector2MS.IsConnected())
	{
		g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(WEDDING_DS_DIVORCE)
{
	UINT32			dwError;
	DBDIVORCE		stDBDivorce;

	memset(&stDBDivorce, 0, sizeof(stDBDivorce));

	GETVALUE(dwError);
	GETDATA(&stDBDivorce, sizeof(stDBDivorce));
	if (dwError != 0)
	{
		//	离婚失败,向请求的玩家发送离婚失败的数据包
		CPacketComposer packet(MARRY_SC_DIVORCE);
		GLOBAL_STRING_ID errorID = 1000;
		packet << errorID;
		CPC *pPC = GetPCMgr()->FindByCharID(stDBDivorce.uiCharID1);
		if (pPC != NULL)
		{
			SENDPACKET2(pPC, packet);
		}
		return ;
	}	

	//	广播到所有的服务器，玩家离婚
	CPacketComposer packet(GM_DIVORCE_BROADCAST);
	packet.PushBack(&stDBDivorce, sizeof(stDBDivorce));
	if(g_Connector2MS.IsConnected())
	{
		g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(WEDDING_DS_GET_DIVORCEINFO)
{
	UINT32				dwError		= 0;
	UINT32				iNumOfDBDivorce;	// 数量
	DBDIVORCEINFO		arrDBDivorcePack[MAX_DBDIVORCE_COUNT];	// 结婚信息

	memset(&arrDBDivorcePack, 0, sizeof(arrDBDivorcePack));

	GETVALUE(dwError);
	GETVALUE(iNumOfDBDivorce);

	if (iNumOfDBDivorce < 0)
		return;
	if (iNumOfDBDivorce >= MAX_DBDIVORCE_COUNT)		iNumOfDBDivorce	= MAX_DBDIVORCE_COUNT;

	if (iNumOfDBDivorce > 0)
	{
		GETDATA(arrDBDivorcePack, sizeof(arrDBDivorcePack[0])*iNumOfDBDivorce);
	}

	for (BYTE byIndex = 0; byIndex < iNumOfDBDivorce; ++byIndex)
	{
		//	给玩家补偿物品
		CPC *pPC = GetPCMgr()->FindByCharID(arrDBDivorcePack[byIndex].uiCharID);
		if (pPC == NULL) continue;
		CPCMain::DivorceCompensate(pPC, arrDBDivorcePack[byIndex]);
	}
}
DEFINE_PACKET_END()

#endif