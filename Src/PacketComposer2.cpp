// PacketComposer2.cpp

#include "StdAfx.h"

#include "SessionContext.h"
#include "SessionManager2.h"

#include "PacketComposer2.h"
#include "LataleCipherDefines.h"

// <PacketChunk> ::= <len:2><key:2><packetID:4><data:len-8>
//
//			<len:2> ::= sizeof(<PacketChunk>)
//

extern bool g_bUseEncryption;

CPacketComposer2::CPacketComposer2() : 
	m_usLen(0)
	,m_usKey(DEFAULT_SECURITY_KEY)
	,m_ulPacketID(0)
	,m_pDataBuffer(NULL)
	,m_pWritePos(NULL)
	,m_iBufSize(0)
	,m_pIOContext(NULL)
{
#ifdef USING_LATALE_CIPHER
	if(g_bUseEncryption)
		m_usKey = LATALE_SECURITY_KEY;
#endif
}

CPacketComposer2::~CPacketComposer2(void)
{
	m_pIOContext = NULL;

	// Delete IOContext는 CIOCPThread2::SendPacketChunk()에서 전담
	//if(m_pIOContext)
	//{
	//	GetSessionMgr2()->DeleteIOContext(m_pIOContext);
	//	m_pIOContext = NULL;
	//}
}

bool CPacketComposer2::Init(unsigned long packetID)
{
	m_usLen = 8;	// 기본 사이즈 : len(2) + key(2) + packetid(4)

	m_ulPacketID = packetID;

	return PrepareBuffer();
}

BYTE* CPacketComposer2::GetBuffer()
{
	if(!m_pDataBuffer)
	{
		assert(false && "m_pDataBuffer == NULL");
		return NULL;
	}

	memcpy(m_pDataBuffer,&m_usLen,sizeof(unsigned short));
	memcpy(m_pDataBuffer+2,&m_usKey,sizeof(unsigned short));
	memcpy(m_pDataBuffer+4,&m_ulPacketID,sizeof(unsigned long));

	return m_pDataBuffer;
}

bool CPacketComposer2::PrepareBuffer()
{
	m_pIOContext = GetSessionMgr2()->NewIOContext(IO_WRITE);
	if(!m_pIOContext) 
	{
		SC_ERROR("NewIOContext() failed.\n");
		return false;
	}

	m_pDataBuffer = m_pIOContext->buffer;
	m_pWritePos = m_pDataBuffer + 2+2+4;
	m_iBufSize = MAX_PACKET_SIZE;

	return true;
}

IO_CONTEXT2* CPacketComposer2::GetIOContext()
{
	GetBuffer();		// Header 정보 갱신 목적

	if(m_pIOContext)
	{
		m_pIOContext->nSentBytes = 0;
		m_pIOContext->nTotalBytes = (int)m_usLen;
	}
	else
	{
		SC_ASSERT(m_pIOContext == NULL);
	}
	return m_pIOContext;
}

////////////////////////////////////////////////////////////////////////////////////////////////////
// Handling data

void CPacketComposer2::PushBack(BYTE* pData,size_t iLen)
{
	if(m_iBufSize < (int)(m_usLen+iLen) )
	{
		SC_ERROR(">>>>>>>>>>m_iBufSize < m_usLen+iLen\n");
		assert(false && "m_iBufSize < m_usLen+iLen");
		return;
	}

	memcpy(m_pWritePos,pData,iLen);  m_pWritePos += iLen;
	m_usLen += iLen;
}

void CPacketComposer2::PushBack(const TCHAR& value)
{
	PushBack((BYTE*)&value,sizeof(value));
}

void CPacketComposer2::PushBack(const short& value)
{
	PushBack((BYTE*)&value,sizeof(value));
}

void CPacketComposer2::PushBack(const int& value)
{
	PushBack((BYTE*)&value,sizeof(value));
}

void CPacketComposer2::PushBack(const long& value)
{
	PushBack((BYTE*)&value,sizeof(value));
}

void CPacketComposer2::PushBack(const float& value)
{
	PushBack((BYTE*)&value,sizeof(value));
}

void CPacketComposer2::PushBack(const double& value)
{
	PushBack((BYTE*)&value,sizeof(value));
}

void CPacketComposer2::PushBack(const unsigned char& value)
{
	PushBack((BYTE*)&value,sizeof(value));
}

void CPacketComposer2::PushBack(const unsigned short& value)
{
	PushBack((BYTE*)&value,sizeof(value));
}

void CPacketComposer2::PushBack(const unsigned int& value)
{
	PushBack((BYTE*)&value,sizeof(value));
}

void CPacketComposer2::PushBack(const unsigned long& value)
{
	PushBack((BYTE*)&value,sizeof(value));
}

void CPacketComposer2::PushBack(const INT64& value)
{
	PushBack((BYTE*)&value,sizeof(value));
}

void CPacketComposer2::PushBack(const UINT64& value)
{
	PushBack((BYTE*)&value,sizeof(value));
}

void CPacketComposer2::PushBack(const SYSTEMTIME& value)
{
	PushBack((BYTE*)&value,sizeof(value));
}

CPacketComposer2& CPacketComposer2::operator<<(const TCHAR& value)
{
	PushBack(value);
	return *this;
}

CPacketComposer2& CPacketComposer2::operator<<(const short& value)
{
	PushBack(value);
	return *this;
}

CPacketComposer2& CPacketComposer2::operator<<(const int& value)
{
	PushBack(value);
	return *this;
}

CPacketComposer2& CPacketComposer2::operator<<(const long& value)
{
	PushBack(value);
	return *this;
}

CPacketComposer2& CPacketComposer2::operator<<(const float& value)
{
	PushBack(value);
	return *this;
}

CPacketComposer2& CPacketComposer2::operator<<(const double& value)
{
	PushBack(value);
	return *this;
}

CPacketComposer2& CPacketComposer2::operator<<(const unsigned char& value)
{
	PushBack(value);
	return *this;
}

CPacketComposer2& CPacketComposer2::operator<<(const unsigned short& value)
{
	PushBack(value);
	return *this;
}

CPacketComposer2& CPacketComposer2::operator<<(const unsigned int& value)
{
	PushBack(value);
	return *this;
}
CPacketComposer2& CPacketComposer2::operator<<(const unsigned long& value)
{
	PushBack(value);
	return *this;
}

CPacketComposer2& CPacketComposer2::operator<<(const SYSTEMTIME& value)
{
	PushBack(value);
	return *this;
}

CPacketComposer2& CPacketComposer2::operator<<(const INT64& value)
{
	PushBack(value);
	return *this;
}

CPacketComposer2& CPacketComposer2::operator<<(const UINT64& value)
{
	PushBack(value);
	return *this;
}