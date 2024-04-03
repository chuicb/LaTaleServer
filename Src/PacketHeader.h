// PacketHeader.h

#pragma once

typedef struct _PACKET_HEADER
{
	unsigned short	m_usKey;
	unsigned short	m_usLen;
	int				m_iPacketID;

	void PACKET_HEADER() { m_usKey = 0,m_usLen = 0,m_iPacketID = 0;}

}PACKET_HEADER,*PPACKET_HEADER;

class CPacketHeader
{
	PACKET_HEADER	m_PacketHeader;
	int		m_nHeaderSize;
	int		m_nBodyLen;
public:

	CPacketHeader();

	bool ParsePacketHeader(BYTE* pData,int nSize);

	int	GetPacketID(){return m_PacketHeader.m_iPacketID;}
	unsigned short GetKey(){return m_PacketHeader.m_usKey;}
	unsigned short GetLen(){return m_PacketHeader.m_usLen;}
	int GetBodyLen(){return m_nBodyLen;}
	int GetHeaderSize(){return m_nHeaderSize;}

	void Dump();
};

