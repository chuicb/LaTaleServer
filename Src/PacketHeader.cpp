// PacketHeader.cpp

#include "StdAfx.h"
#include "PacketHeader.h"

CPacketHeader::CPacketHeader(void) : m_nHeaderSize(0),m_nBodyLen(0)
{
}

bool CPacketHeader::ParsePacketHeader(BYTE* pBuffer,int nSize)
{
	// pBuffer = <len:2><key:2><PacketID:4><PacketData>

	if(nSize < 8)
	{
		SC_ERROR("Invalid Param : nSize < 8\n");
		return false;
	}

	UINT16 offset = 0;

	memcpy(&m_PacketHeader.m_usLen,pBuffer,sizeof(m_PacketHeader.m_usLen));					offset = sizeof(m_PacketHeader.m_usLen);
	memcpy(&m_PacketHeader.m_usKey,pBuffer+offset,sizeof(m_PacketHeader.m_usKey));			offset += sizeof(m_PacketHeader.m_usKey);
	memcpy(&m_PacketHeader.m_iPacketID,pBuffer+offset,sizeof(m_PacketHeader.m_iPacketID));	offset +=sizeof(m_PacketHeader.m_iPacketID);

	m_nHeaderSize = offset;
	m_nBodyLen = m_PacketHeader.m_usLen - m_nHeaderSize;

	return true;
}

void CPacketHeader::Dump()
{
	TCHAR szBuf[1024];

	// Dump Header
	_stprintf(szBuf,"[%d][%d][%d] : \n",m_PacketHeader.m_usLen,m_PacketHeader.m_usKey,m_PacketHeader.m_iPacketID);
	OutputDebugString(szBuf);
}