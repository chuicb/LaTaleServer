// CPacketProcManager.h: interface for the CPacketProcManager class.
//
//////////////////////////////////////////////////////////////////////

#pragma once

#pragma warning(disable: 4786)
#include <map>

template <class T_LPPACKET_PROC>
class CPacketProcManager
{
public:

	const T_LPPACKET_PROC FindProc(const UINT packetID);

	void Register(const UINT packetID,const T_LPPACKET_PROC proc);

	CPacketProcManager();
	virtual ~CPacketProcManager();

private:

	typedef std::map<UINT,T_LPPACKET_PROC> PACKET_PROC_MAP;	
	PACKET_PROC_MAP m_ProcMap;
	CLockObject m_Lock;
};

/*
 *	


template <class T_LPPACKET_PROC>
class CPacketProcManager
{
public:

	const T_LPPACKET_PROC FindProc(const UINT packetID);

	void Register(const UINT packetID,const T_LPPACKET_PROC proc);

	CPacketProcManager();
	virtual ~CPacketProcManager();

	static CPacketProcManager<T_LPPACKET_PROC>* GetInstance()
	{
		static CPacketProcManager<T_LPPACKET_PROC> s_PacketProcMgr;
		return &s_PacketProcMgr;
	}

private:

	typedef std::map<UINT,T_LPPACKET_PROC> PACKET_PROC_MAP;	
	PACKET_PROC_MAP m_ProcMap;
	CLockObject m_Lock;
};

#define GetPacketProcManager(T_LPPACKET_PROC) CPacketProcManager<T_LPPACKET_PROC>::GetInstance()


 */


//
//#if 0
//
//template <class T_LPPACKET_PROC>
//class CPacketProcManager2
//{
//public:
//
//	const T_LPPACKET_PROC FindProc(const UINT packetID) const;
//
//	void Register(const UINT packetID,const T_LPPACKET_PROC proc);
//
//	CPacketProcManager2();
//	virtual ~CPacketProcManager2();
//
//private:
//
//	T_LPPACKET_PROC m_ProcArray[MAX_PACKET_PROC+1];
//};
//
//#define VALID_PACKETID(id) (id > 0 && id <= MAX_PACKET_PROC)
//#endif

#include "CPacketProcManager.inl"


/*
using:
	
	class CmyWorkerThread;
	typedef void (*LPPACKET_PROC)(CmyWorkerThread* pThis,const LPSOCKET_CONTEXT lpSocketContext,const TCHAR* pBuffer,const DWORD& dwLen);
	//...

	CPacketProcManager<LPPACKET_PROC> g_ProcMgr;

	LPPACKET_PROC pPacketProc = g_ProcMgr.FindProc(packetID);
	if(pPacketProc)
		pPacketProc(this,lpSocketContext,szData,len-6);
*/
