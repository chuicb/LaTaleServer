// CPacketProcManager.inl: implementation of the CPacketProcManager class.
//
//////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
template <class T_LPPACKET_PROC>
inline CPacketProcManager<T_LPPACKET_PROC>::CPacketProcManager()
{
}

template <class T_LPPACKET_PROC>
inline CPacketProcManager<T_LPPACKET_PROC>::~CPacketProcManager()
{
	if(!m_ProcMap.empty())
	{
		m_ProcMap.clear();
	}
}

template <class T_LPPACKET_PROC>
inline void CPacketProcManager<T_LPPACKET_PROC>::Register(const UINT packetID,const T_LPPACKET_PROC proc)
{
	std::pair<PACKET_PROC_MAP::iterator,bool> result = m_ProcMap.insert(PACKET_PROC_MAP::value_type(packetID,(T_LPPACKET_PROC)proc));
	if(result.second == false)
	{
	}
}

template <class T_LPPACKET_PROC>
inline const T_LPPACKET_PROC CPacketProcManager<T_LPPACKET_PROC>::FindProc(const UINT packetID)
{
	CGuardLock guard(&m_Lock);

	PACKET_PROC_MAP::iterator itr;
	itr = m_ProcMap.find(packetID);
	if(itr != m_ProcMap.end()) 
	{
		return (*itr).second;
	}
	return NULL;
}

//
//#if 0
//
////////////////////////////////////////////////////////////////////////
//
//template <class T_LPPACKET_PROC>
//inline CPacketProcManager2<T_LPPACKET_PROC>::CPacketProcManager2()
//{
//	memset(m_ProcArray,0,sizeof(T_LPPACKET_PROC)*(MAX_PACKET_PROC+1));
//}
//
//template <class T_LPPACKET_PROC>
//inline CPacketProcManager2<T_LPPACKET_PROC>::~CPacketProcManager2()
//{
//
//}
//
//template <class T_LPPACKET_PROC>
//inline void CPacketProcManager2<T_LPPACKET_PROC>::Register(const UINT packetID,const T_LPPACKET_PROC proc)
//{
//	if(VALID_PACKETID(packetID))
//		m_ProcArray[packetID] = proc;
//}
//
//template <class T_LPPACKET_PROC>
//inline const T_LPPACKET_PROC CPacketProcManager2<T_LPPACKET_PROC>::FindProc(const UINT packetID) const
//{
//	if(VALID_PACKETID(packetID))
//		return m_ProcArray[packetID];
//	return NULL;
//}
//
//#endif
