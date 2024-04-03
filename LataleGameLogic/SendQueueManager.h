#pragma once

#include <map>

#include "PacketID.h"
#include "SendPacketQueue.h"

class CSendQueueManager
{
public:
	CSendQueueManager(void);
	virtual ~CSendQueueManager(void);

	void Append(CHARID sender,CHARID receiver,PACKETID packetID);
	void ClearAll();

	void Process(void (*CALLBACK_FN)(CHARID));
	
private:

	typedef map<CHARID,CSendPacketQueue*> mapSendPacketQueue;
	mapSendPacketQueue m_mapSendPacketQueue;

	static CSendQueueManager* m_pInstance;

	CSendQueueManager(const CSendQueueManager&);				// 복사본 생성 방지
	CSendQueueManager& operator=(const CSendQueueManager&);		// 대입에 의한 생성 방지

public:
	static CSendQueueManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CSendQueueManager;
		}
		return m_pInstance;
	}
};

#define GetSendQueueManager() (CSendQueueManager::GetInstance())