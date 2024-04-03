// ByteMessageQueueEx.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CByteMessageEntryEx
// Comment     : Message Entry for Byte Data + Dirty List 운용
//
// Creation    : hoshim 2005-09-16 오후 18:38:00
//***************************************************************************

#pragma once

#include <map>
#include <queue>

#include "LockObject.h"

using namespace std;

#define DEFAULT_MESSAGEQUEUEEX_BUFFER_SIZE		100

// 고정 크기 Msg Data 버퍼 사용
class CStaticSizeMsgQueueEntry
{
public:
	CStaticSizeMsgQueueEntry() : m_uiSize(0),m_uiOwnerID(0),m_dwCreateTime(0),m_uiMsgID(0)
	{
	}
	~CStaticSizeMsgQueueEntry()
	{
	}

	void Set(UINT uiOwnerID,BYTE* pData,UINT uiSize)
	{
		if(!pData)
		{
			assert(false && "pData == NULL");
			return;
		}
		m_uiSize = min(MAX_PACKET_SIZE,uiSize);
		m_uiOwnerID = uiOwnerID;
		memcpy(m_Data,pData,m_uiSize);
	}
	BYTE* Get()
	{
		return (BYTE*)&m_Data;
	}
	int Size(){return m_uiSize;}
	UINT GetOwnerID(){return m_uiOwnerID;}
	void SetMsgID(UINT uiID){m_uiMsgID = uiID;}
	UINT GetMsgID(){return m_uiMsgID;}

	void Init()
	{
		m_uiOwnerID = 0;
		m_uiSize = 0;
		m_dwCreateTime = 0;
		m_uiMsgID = 0;
	}
	void SetCreateTime(DWORD dwCreateTime){m_dwCreateTime = dwCreateTime;}

private:
	UINT	m_uiMsgID;
	DWORD	m_dwCreateTime;
	UINT	m_uiOwnerID;

	UINT	m_uiSize;
	BYTE	m_Data[MAX_PACKET_SIZE];
};

class CByteMessageQueueEx
{
public:
	CByteMessageQueueEx(void);
	virtual ~CByteMessageQueueEx(void);

	void Reset();
	bool Init(int nDefaultQueueSize = DEFAULT_MESSAGEQUEUEEX_BUFFER_SIZE);
	UINT Size(){return (UINT)m_mmapMsgQueueList.size();}

	bool PushBack(CStaticSizeMsgQueueEntry* pEntry);
	bool PopHead(CStaticSizeMsgQueueEntry** pEntry);

	CStaticSizeMsgQueueEntry* AllocMsgQueueEntry();
	void Free(CStaticSizeMsgQueueEntry* pEntry);

private:
	UINT	m_uiMsgQueueID;
	CLockObject m_LockObject;

	typedef queue<CStaticSizeMsgQueueEntry*>	qDirtyList_MsgQueueEntry;
	qDirtyList_MsgQueueEntry m_qDirtyList_MsgQueueEntry;

	typedef multimap<DWORD,CStaticSizeMsgQueueEntry*> mmapMsgQueueList;
	mmapMsgQueueList m_mmapMsgQueueList;
};

