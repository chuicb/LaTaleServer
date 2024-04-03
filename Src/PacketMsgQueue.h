// PacketMsgQueue.h

#pragma once

#include "PacketMsg.h"
#include "PacketMsgQueueBase.h"

class CPacketMsgQueue : public CPacketMsgQueueBase
{
public:

	CPacketMsgQueue(void)
	{
	}

	virtual ~CPacketMsgQueue(void)
	{
	}

	CPacketMsgQueue(const CPacketMsgQueue&);					// 복사본 생성 방지
	CPacketMsgQueue& operator=(const CPacketMsgQueue&);		// 대입에 의한 생성 방지

	bool AddTail(DWORD dwSessionID,BYTE* pszData,USHORT usLen);
	bool AddTail_PlainText(DWORD dwSessionID,BYTE* pszData,USHORT usLen);

public:
	static CPacketMsgQueue* GetInstance()
	{
		static CPacketMsgQueue m_PacketMsgQueue;
		return &m_PacketMsgQueue;
	}
};

#define GetPacketMsgQueue() (CPacketMsgQueue::GetInstance())
