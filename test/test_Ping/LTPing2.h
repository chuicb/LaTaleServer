#pragma once

#include <winsock2.h>
#include "mmsystem.h"

struct CPingReply
{
	in_addr	 Address;	//The IP address of the replier
	unsigned long RTT;	//Round Trip time in Milliseconds
};


// IP header
#pragma pack(push, 1) //The IP_HEADER and ICMP_HEADER should be alligned on 1 byte boundaries
typedef struct tagIP_HEADER 
{
	unsigned int h_len:4;          // length of the header
	unsigned int version:4;        // Version of IP
	unsigned char tos;             // Type of service
	unsigned short total_len;      // total length of the packet
	unsigned short ident;          // unique identifier
	unsigned short frag_and_flags; // flags
	unsigned char  ttl; 
	unsigned char proto;           // protocol (TCP, UDP etc)
	unsigned short checksum;       // IP checksum
	unsigned int sourceIP;
	unsigned int destIP;
} IP_HEADER;
typedef IP_HEADER FAR* LPIP_HEADER;

// ICMP header
typedef struct tagICMP_HEADER 
{
	BYTE i_type;
	BYTE i_code; /* type sub code */
	USHORT i_cksum;
	USHORT i_id;
	USHORT i_seq;
	/* This is not the std header, but we reserve space for time */
	ULONG timestamp;
} ICMP_HEADER;
typedef ICMP_HEADER FAR* LPICMP_HEADER;
#pragma pack(pop)


class CLTPing2
{
public:
	CLTPing2(void);
	virtual ~CLTPing2(void);

	DWORD GetTickCount()
	{
		return timeGetTime();
		//return GetTickCount();
	}

	bool Init();
	void Exit();

	void Close();

	// -1(timeout), -2(system error)
	int Ping2(TCHAR* pszHostName, CPingReply& pr,DWORD dwTimeout = 5000, UCHAR nTTL = 10, UCHAR nPacketSize = 32);
	BOOL IsSocketReadible(SOCKET socket, DWORD dwTimeout, BOOL& bReadible);

	void FillIcmpData(LPICMP_HEADER pIcmp, int nData);
	BOOL DecodeResponse(char* pBuf, int nBytes, sockaddr_in* from);
	USHORT GenerateIPChecksum(USHORT* pBuffer, int nSize);

	DWORD GetLastError()
	{
		return m_dwLastError;
	}
private:

	DWORD m_dwLastError;
	SOCKET m_s;
	
	__int64 m_TimerFrequency;
	DWORD m_dwTime;
};
