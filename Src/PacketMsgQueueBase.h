// PacketMsgQueueBase.h

#pragma once


#include <map>
#include <queue>

#include "LockObject.h"
struct CPacketMsg;

using namespace std;

class CPacketMsgQueueBase
{

#define DEFAULT_PACKETMSGQUEUE_SIZE		1024

public:

	CPacketMsgQueueBase(void) : m_uiNextMsgQueueID(0)
	{
	}

	virtual ~CPacketMsgQueueBase(void)
	{
		Reset();
	}
	bool Init(int nDefaultQueueSize = DEFAULT_PACKETMSGQUEUE_SIZE);

	CPacketMsg* Alloc();
	void Free(CPacketMsg* pEntry);

	UINT Size(){return (UINT)m_mmapMsgQueueList.size();}

	bool PushBack(CPacketMsg* pEntry);
	bool PopHead(CPacketMsg** pEntry);

	void Reset();

	CPacketMsgQueueBase(const CPacketMsgQueueBase&);					// 복사본 생성 방지
	CPacketMsgQueueBase& operator=(const CPacketMsgQueueBase&);		// 대입에 의한 생성 방지

private:
	typedef queue<CPacketMsg*>	qDirtyList_MsgQueueEntry;
	qDirtyList_MsgQueueEntry m_qDirtyList_MsgQueueEntry;

	typedef multimap<DWORD,CPacketMsg*> mmapMsgQueueList;
	mmapMsgQueueList m_mmapMsgQueueList;

	CLockObject m_LockObject;
	DWORD m_uiNextMsgQueueID;
};

