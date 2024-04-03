// CPacketProcManager.cpp: implementation of the CPacketProcManager class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "CPacketProcManager.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
template <class T_LPPACKET_PROC>
CPacketProcManager<T_LPPACKET_PROC>::CPacketProcManager()
{
}

template <class T_LPPACKET_PROC>
CPacketProcManager<T_LPPACKET_PROC>::~CPacketProcManager()
{
	if(!m_ProcMap.empty())
	{
		m_ProcMap.clear();
	}
}

template <class T_LPPACKET_PROC>
void CPacketProcManager<T_LPPACKET_PROC>::Register(UINT packetID, T_LPPACKET_PROC proc)
{
	std::pair<PACKET_PROC_MAP::iterator,bool> result = m_ProcMap.insert(PACKET_PROC_MAP::value_type(packetID,(T_LPPACKET_PROC)proc));
	if(result.second == false)
	{
	}
}
/*
template <class T_LPPACKET_PROC>
void CPacketProcManager<T_LPPACKET_PROC>::ExecPacketProc(const UINT packetID,const LPSOCKET_CONTEXT lpSocketContext,const TCHAR* pBuffer,const DWORD& dwLen)
{
	if(!pBuffer) return;

	PACKET_PROC_MAP::iterator itr;
	itr = m_ProcMap.find(packetID);
	if(itr != m_ProcMap.end()) 
	{
		if((*itr).second) (*itr).second(lpSocketContext,pBuffer,dwLen);
	}
}
*/

template <class T_LPPACKET_PROC>
T_LPPACKET_PROC CPacketProcManager<T_LPPACKET_PROC>::FindProc(const UINT packetID)
{
	PACKET_PROC_MAP::iterator itr;
	itr = m_ProcMap.find(packetID);
	if(itr != m_ProcMap.end()) 
	{
		return (*itr).second;
	}
	return NULL;
}



//////////////////////////////////////////////////////////////////////

template <class T_LPPACKET_PROC>
CPacketProcManager2<T_LPPACKET_PROC>::CPacketProcManager2()
{
	memset(m_ProcArray,0,sizeof(T_LPPACKET_PROC)*(MAX_PACKET_PROC+1));
}

template <class T_LPPACKET_PROC>
CPacketProcManager2<T_LPPACKET_PROC>::~CPacketProcManager2()
{

}

template <class T_LPPACKET_PROC>
void CPacketProcManager2<T_LPPACKET_PROC>::Register(UINT packetID, T_LPPACKET_PROC proc)
{
	if(VALID_PACKET_ID(packetID))
		m_ProcArray[packetID] = proc;
}

/*

template <class T_LPPACKET_PROC>
void CPacketProcManager2<T_LPPACKET_PROC>::ExecPacketProc(const UINT packetID,const LPSOCKET_CONTEXT lpSocketContext,const TCHAR* pBuffer,const DWORD& dwLen)
{
	if(!pBuffer) return;

	if(VALID_PACKET_ID(packetID) && m_ProcArray[packetID])
		m_ProcArray[packetID](lpSocketContext,pBuffer,dwLen);
}

*/

template <class T_LPPACKET_PROC>
T_LPPACKET_PROC CPacketProcManager2<T_LPPACKET_PROC>::FindProc(const UINT packetID)
{
	if(VALID_PACKET_ID(packetID))
		return m_ProcArray[packetID];
	return NULL;
}

