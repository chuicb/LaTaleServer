// CMServerMsgQ.h

#pragma once

#include "CPacketComposer.h"
#include "ByteMessageQueueEx.h"

class CCMServerMsgQ
{
public:

	CCMServerMsgQ(void)
	{
	}

	virtual ~CCMServerMsgQ(void)
	{
	}

	bool Init()
	{
		return m_MsgQueue.Init();
	}

	bool PushBack(UINT uiOwnerID,BYTE* pData,int nSize)
	{
		CStaticSizeMsgQueueEntry* pEntry = m_MsgQueue.AllocMsgQueueEntry();
		if(!pEntry) return false;
		pEntry->Set(uiOwnerID,(BYTE*)pData,nSize);
		return m_MsgQueue.PushBack(pEntry);
	}
	bool PushBack(CPacketComposer& packet,UINT uiOwnerID = 0)
	{
		return PushBack(uiOwnerID,(BYTE*)packet.GetBuffer(),packet.GetLength());
	}

	bool PopHead(UINT& uiOwnerID,BYTE* pData,int& nSize,int nMaxSize)
	{
		CStaticSizeMsgQueueEntry* pEntry = NULL;
		if(m_MsgQueue.PopHead(&pEntry) && pEntry)
		{
			uiOwnerID = pEntry->GetOwnerID();
			nSize = min(pEntry->Size(),nMaxSize);
			if(nSize > 0)
			{
				memcpy(pData,pEntry->Get(),nSize);
			}
			m_MsgQueue.Free(pEntry);
			return true;
		}
		return false;		
	}
	int Size(){return m_MsgQueue.Size();}

	static CCMServerMsgQ* m_pInstance;

	CCMServerMsgQ(const CCMServerMsgQ&);					// 복사본 생성 방지
	CCMServerMsgQ& operator=(const CCMServerMsgQ&);		// 대입에 의한 생성 방지

public:
	static CCMServerMsgQ* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CCMServerMsgQ;
		}
		return m_pInstance;
	}

private:
	CByteMessageQueueEx m_MsgQueue;
};

#define GetMsgQueue() (CCMServerMsgQ::GetInstance())

