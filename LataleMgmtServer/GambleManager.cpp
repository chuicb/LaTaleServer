#include "StdAfx.h"
#include ".\gamblemanager.h"
#include "CPacketComposer.h"
#include "ServerManager.h"

//	百宝箱，2008－9－2，温胜名
CGambleManager* CGambleManager::m_pInstance = NULL;

CGambleManager::CGambleManager(void)
{
	memset(m_gambleAll, 0, sizeof(m_gambleAll));
	memset(m_GambleName, 0, sizeof(m_GambleName));

	m_uBuyedCount = 0;
	m_uSequenceID = 1;
	//	设置最后一次的购买时间
	m_timeLastBuy = time(NULL);
	m_timeUpdate  = 0;

	int n = GET_GLOBAL_VALUE(LOGIC_VALUE_GAMBLE_SERVER_POINT);
	if (n == 0)
	{
		GAMBLE_SERVER_POINT_NUM  = 20;
	}
	else
	{
		GAMBLE_SERVER_POINT_NUM = GET_GLOBAL_VALUE(LOGIC_VALUE_GAMBLE_SERVER_POINT);
	}
}

CGambleManager::~CGambleManager(void)
{
}

bool CGambleManager::InitialGamble()
{
	memset(m_gambleAll, 0, sizeof(m_gambleAll));
	memset(m_GambleName, 0, sizeof(m_GambleName));

	m_uBuyedCount = 0;
	m_uSequenceID = 1;
	//	设置最后一次的购买时间
	m_timeLastBuy = time(NULL);
	m_timeUpdate  = 0;
	return true;
}
bool CGambleManager::RefreshGamble()
{
	memset(m_gambleAll, 0, sizeof(m_gambleAll));
	memset(m_GambleName, 0, sizeof(m_GambleName));

	m_uBuyedCount = 0;
	//	设置最后一次的购买时间
	m_timeLastBuy = time(NULL);
	m_uSequenceID++;

	return true;
}
	
//	购买的索引号
int CGambleManager::BuyItem(UINT uIndex, UINT64 uGambleVersion, bool& bIsServerBuyFlag)
{
	if (uIndex >= GAMBLE_MAX)
	{
		return 1;
	}
	if (m_gambleAll[uIndex].nBuyStep > 0)
	{
		return 2;
	}
	if (uGambleVersion != m_uSequenceID)
	{
		return 3;
	}
	m_gambleAll[uIndex].nBuyStep = 1;
	
	//	购买次数加1
	m_uBuyedCount++;
	//	设置最后一次的购买时间
	m_timeLastBuy = time(NULL);

	//	发送被购买消息
	if ((m_uSequenceID % GAMBLE_SERVER_POINT_NUM) == 0  && m_uSequenceID != 0)	// 服务器节点奖励
	{
		bIsServerBuyFlag = true;
	}	
	return 0;
}
//	获取对应Index的GambleStatus
bool CGambleManager::GetGambleStatus(UINT uIndex, t_Gamble_Struct& status)
{
	if (uIndex >= GAMBLE_MAX)
	{
		return false;
	}
	status.nBuyStep = m_gambleAll[uIndex].nBuyStep;
	status.itemID	= m_gambleAll[uIndex].itemID;
	status.SetID	= m_gambleAll[uIndex].SetID;
	return true;
}

UINT CGambleManager::GetGambleCount()
{
	return (UINT)GAMBLE_MAX;
}
//	获取当前百宝箱的序列号
UINT64 CGambleManager::GetGambleVersion()
{
	return m_uSequenceID;
}
//	购买后更新对应的物品
int CGambleManager::UpdateBuyItem(UINT uIndex, ITEMID itemID, UINT32 uSetID)
{
	if (uIndex >= GAMBLE_MAX)
	{
		return 1;
	}
	if (m_gambleAll[uIndex].nBuyStep < 1)
	{
		return 2;
	}
	m_gambleAll[uIndex].nBuyStep = 2;
	m_gambleAll[uIndex].itemID	 = itemID;
	m_gambleAll[uIndex].SetID	 = uSetID;
	return 0;
}
//	更新获得物品的玩家的名字
int CGambleManager::UpdateBuyName(UINT uIndex, char szName[LEN_NAME + 1])
{
	if (uIndex >= GAMBLE_MAX)
	{
		return 1;
	}
	if (m_gambleAll[uIndex].nBuyStep < 1)
	{
		return 2;
	}
	memcpy(m_GambleName[uIndex].szName, szName, LEN_NAME);
	return 0;
}
//	更新购买的状态, 玩家取消购买百宝箱
int CGambleManager::ResetBuyStep(UINT uIndex)
{
	if (uIndex >= GAMBLE_MAX)
	{
		return 1;
	}
	if (m_gambleAll[uIndex].nBuyStep <= 1)
	{
		return 2;
	}

	m_gambleAll[uIndex].nBuyStep = 0;
	return 0;
}
bool CGambleManager::NeedRefresh()
{
	float fPersent = (float)m_uBuyedCount / (float)GAMBLE_MAX;
	//	大于等于80％时，需要更新
	if (fPersent >= 0.8f)
	{
		return true;
	}

	//	离最后一次购买1小时，需要更新
	time_t timeNow = time(NULL);
	if (timeNow - m_timeLastBuy > 4 * 60 * 60 * 1000 && fPersent > 0.2f)
	{
		return true;
	}
	
	//	每天18点时，需要更新
	tm *ptm = localtime(&timeNow);
	int nDay	= ptm->tm_mday;
	int nMonth	= ptm->tm_mon;
	int nHour	= ptm->tm_hour;
	int nYear	= ptm->tm_year;

	ptm = localtime(&m_timeUpdate);
	int nUpdateDay		= ptm->tm_mday;
	int nUpdateMonth	= ptm->tm_mon;
	int nUpdateYear		= ptm->tm_year;

	if (nHour >= 18 && (nDay != nUpdateDay || nMonth != nUpdateMonth || nYear != nUpdateYear))
	{
		m_timeUpdate = time(NULL);
		return true;
	}
	return false;
}
void CGambleManager::Process()
{
	if (!NeedRefresh())
	{
		return ;
	}

	RefreshGamble();
	
	CPacketComposer packet(MG_GAMBLE_INITIAL);
	UINT64 uSequenceID = GetGambleVersion();
	packet << uSequenceID;
	unsigned short uServerPoint = 0;
	if ((m_uSequenceID % GAMBLE_SERVER_POINT_NUM) == 0 && m_uSequenceID != 0)
	{
		uServerPoint = 1;
	}
	packet << uServerPoint;
	//	发送给GS Gamble刷新的信息
	GetServerManager()->SendBufferToServerType(packet.GetBuffer(), packet.GetLength(), PEERTYPE_SERVER_GS);
	GetServerManager()->SendBufferToServerType(packet.GetBuffer(), packet.GetLength(), PEERTYPE_SERVER_IDS);
	GetServerManager()->SendBufferToServerType(packet.GetBuffer(), packet.GetLength(), PEERTYPE_SERVER_PS);
}
