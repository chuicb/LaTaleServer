// PacketMsgQueue.cpp

#include "stdafx.h"
#include "PacketMsgQueue.h"

bool CPacketMsgQueue::AddTail(DWORD dwSessionID,BYTE* pszData,USHORT usLen)
{
	CPacketMsg* pEntry = Alloc();
	if(pEntry)
	{
		if(0 != pEntry->Set(dwSessionID,pszData,usLen,-1))
		{
			if(!CPacketMsgQueueBase::PushBack(pEntry))
			{
				SC_ERROR("PushBack() failed.\n");
			}
			else
				return true;
		}
	}
	else
	{
		SC_ERROR("pEntry = NULL\n");
	}

	return false;
}


bool CPacketMsgQueue::AddTail_PlainText(DWORD dwSessionID,BYTE* pszData,USHORT usLen)
{
	CPacketMsg* pEntry = Alloc();
	if(pEntry)
	{
		if(0 != pEntry->Set_PlainText(dwSessionID,pszData,usLen))
		{
			if(!CPacketMsgQueueBase::PushBack(pEntry))
			{
				SC_ERROR("PushBack() failed.\n");
			}
			else
				return true;
		}
	}
	else
	{
		SC_ERROR("pEntry = NULL\n");
	}

	return false;
}
