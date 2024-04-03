/*
 *	
	CPacketComposer의 메오리 복사 경감 버전 : IO_CONTEXT를 미리 할당 받아 패킷 내용을 직접 write 한다.

 */

#pragma once

#include "SessionContext.h"

class CPacketComposer2
{
	unsigned short	m_usLen;
	unsigned short	m_usKey;
	unsigned long	m_ulPacketID;

	IO_CONTEXT2*	m_pIOContext;

	BYTE*	m_pDataBuffer;
	BYTE*	m_pWritePos;

	int		m_iBufSize;

	bool PrepareBuffer();

	int				GetBufSize(){return m_iBufSize;}
	unsigned short	GetLength(){return m_usLen;}
	unsigned short	GetKey(){return m_usKey;}
	unsigned long	GetPacketID(){return m_ulPacketID;}

public:
	CPacketComposer2(void);
	virtual ~CPacketComposer2(void);

	bool Init(unsigned long packetID);

	IO_CONTEXT2* GetIOContext();
	BYTE* GetBuffer();

	// handling data
	void PushBack(BYTE* pData,size_t iLen);

	void PushBack(TCHAR* pData,size_t iLen){PushBack((BYTE*)pData,iLen);}

	void PushBack(const TCHAR& value);
	void PushBack(const short& value);
	void PushBack(const int& value);
	void PushBack(const long& value);
	void PushBack(const float& value);
	void PushBack(const double& value);
	void PushBack(const unsigned char& value);
	void PushBack(const unsigned short& value);
	void PushBack(const unsigned int& value);
	void PushBack(const unsigned long& value);
	void PushBack(const SYSTEMTIME& timeData);
	void PushBack(const INT64& value);
	void PushBack(const UINT64& value);

	CPacketComposer2& operator<<(const TCHAR& value);
	CPacketComposer2& operator<<(const short& value);
	CPacketComposer2& operator<<(const int& value);
	CPacketComposer2& operator<<(const long& value);
	CPacketComposer2& operator<<(const float& value);
	CPacketComposer2& operator<<(const double& value);
	CPacketComposer2& operator<<(const unsigned char& value);
	CPacketComposer2& operator<<(const unsigned short& value);
	CPacketComposer2& operator<<(const unsigned int& value);
	CPacketComposer2& operator<<(const unsigned long& value);
	CPacketComposer2& operator<<(const SYSTEMTIME& timeData);
	CPacketComposer2& operator<<(const INT64& value);
	CPacketComposer2& operator<<(const UINT64& value);

};

/*
 *	
usage:

	CPacketComposer2 packet;
	packet.Init(packetID,pBuffer,iBufSize);
	packet << 1;
	packet.PushBack(szName,LEN_NAME);


 */