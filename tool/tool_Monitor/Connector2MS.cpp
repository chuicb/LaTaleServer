// Connector2MS.cpp

#include "StdAfx.h"
#include "Connector2MS.h"

extern SERVER_ID g_ServerID;

extern map<UINT16,SERVER_INFO*> g_mapServerInfos;


CConnector2MS::CConnector2MS(void) : m_usServerID(0)
{
	m_usWorldID = 0;
	memset(&m_szLocalIP,0,sizeof(m_szLocalIP));
	memset(&m_szPublicIP,0,sizeof(m_szPublicIP));
	m_usPort = 0;
	m_iServerType = 0;
}

CConnector2MS::~CConnector2MS(void)
{
}

bool CConnector2MS::Init()
{
	m_usWorldID = 0;
	m_usServerID = 0;
	memset(&m_szLocalIP,0,sizeof(m_szLocalIP));
	memset(&m_szPublicIP,0,sizeof(m_szPublicIP));
	m_usPort = 0;
	m_iServerType = PEERTYPE_SERVER_TS;

	SetCallbackFunc(OnReceivedPacketEx);
	return CmyAsynchSocket4Client::Init();
}

bool CConnector2MS::Exit()
{
	CmyAsynchSocket4Client::Exit();
	return true;
}

void CConnector2MS::SetServerInfo(USHORT wid,USHORT sid,TCHAR* pszLocalIP,TCHAR* pszPublicIP,USHORT uiPort,int iServerType)
{
	m_usWorldID = wid;
	m_usServerID = sid;
	_tcsncpy(m_szLocalIP,pszLocalIP,LEN_IP);
	_tcsncpy(m_szPublicIP,pszPublicIP,LEN_IP);
	m_usPort = uiPort;
	m_iServerType = iServerType;
}

int CConnector2MS::OnConnect(DWORD Event)
{
	if(CmyAsynchSocket4Client::OnConnect(Event) <0)
		return -1;


	SERVER_INFO serverInfo = {0,};

	serverInfo.worldID = m_usWorldID;
	serverInfo.serverID = m_usServerID;
	_tcsncpy(serverInfo.localIP,m_szLocalIP,LEN_IP);
	_tcsncpy(serverInfo.publicIP,m_szPublicIP,LEN_IP);
	serverInfo.port = m_usPort;

	switch(m_iServerType) 
	{
	case PEERTYPE_SERVER_LS:
		_stprintf(serverInfo.name,"LS_%02d",m_usServerID);
		break;
	case PEERTYPE_SERVER_LBS:
		_stprintf(serverInfo.name,"LBS_%02d",m_usServerID);
		break;
	case PEERTYPE_SERVER_GS:
		_stprintf(serverInfo.name,"CH_%02d",m_usServerID % 100);
		break;
	default:
		_stprintf(serverInfo.name,"XX_%02d",m_usServerID % 100);
		break;
	}

	serverInfo.maxUsers = 0;
	serverInfo.curUsers = 0;
	serverInfo.serverType = m_iServerType;
	serverInfo.optionFlags = 0;

	CPacketComposer packet(GM_REGISTER_SERVER);
	packet.PushBack(&serverInfo,sizeof(SERVER_INFO));

	if(!SendBufferEx(packet.GetBuffer(),packet.GetLength(),true))
	{
		return -1;
	}

	return 0;
}

int CConnector2MS::OnClose(DWORD dwEvent)
{
	return CmyAsynchSocket4Client::OnClose(dwEvent);
}

// return : 처리된 총 bytes 수
int CConnector2MS::OnReceivedPacketEx(TCHAR* pszBuf,int nReceived,LPVOID pThis)
{
	//DebugPrint("CConnector2MS::OnReceivedPacketEx() = [%s]\n",pszBuf);

	if(nReceived < 8)
	{
		return 0;
	}

	TCHAR* pBuffer = pszBuf;

	unsigned short len = 0;
	GETVALUE(len);

	int nRemainedLen = nReceived;
	len = min(len,(UINT16)nRemainedLen);

	int nProcessed = 0;
	while(len >= 8 && nRemainedLen >= len)
	{
		nProcessed = DispatchPacketChunk(pBuffer,len,pThis);

		pBuffer += nProcessed-sizeof(len);
		nRemainedLen -= nProcessed;
		if(nRemainedLen <= 0) 
			break;

		// for the next PacketChunk
		GETVALUE(len);
		len = min(len,(UINT16)nRemainedLen);
	}

	return nReceived - nRemainedLen;
}

int CConnector2MS::DispatchPacketChunk(TCHAR* pszBuf,int nReceived,LPVOID /*pThis*/)
{
	TCHAR* pBuffer = pszBuf;

	short len = 0,key = 0;
	int packetID = 0;

	len = (short)nReceived;
	GETVALUE(key);

	GETVALUE(packetID);

	switch(packetID)
	{
		case MG_REGISTER_SERVER:		// GM_REGISTER_SERVER의 응답 패킷
			{
				RESULTCODE resultCode = LT_NO_ERROR;
				GETVALUE(resultCode);

				if(resultCode == LT_NO_ERROR)
				{
					DebugPrint(">>> MG_CONNECT(%d) : ConnectLBS2MS() success!!!\n",resultCode);
				}
				else
				{
					DebugPrint(">>> MG_CONNECT(%d) : ConnectLBS2MS() failed!!!\n",resultCode);
				}
			}
			break;
		case MGMT_MG_GETSERVERINFOS:
			{
				UINT16 uiWorldID = 0;
				UINT16 nServers = 0;
				GETVALUE(uiWorldID);
				GETVALUE(nServers);
				if(nServers > 0)
				{
					SERVER_INFO serverInfos[MAX_CHANNELS] = {0,};
					int nSize = min(sizeof(SERVER_INFO)*nServers,sizeof(SERVER_INFO)*MAX_CHANNELS);
					GETDATA(&serverInfos,nSize);

					SERVER_INFO* pServerInfo = NULL;
					map<UINT16,SERVER_INFO*>::iterator pos;
					for(int i=0;i<nServers;++i)
					{
						pos = g_mapServerInfos.find(serverInfos[i].serverID);
						if(pos == g_mapServerInfos.end())
						{
							SERVER_INFO* pNewServerInfo = (SERVER_INFO*) new SERVER_INFO;
							memcpy(pNewServerInfo,&serverInfos[i],sizeof(SERVER_INFO));
							g_mapServerInfos.insert(map<UINT16,SERVER_INFO*>::value_type(serverInfos[i].serverID,pNewServerInfo));
						}
						else
						{
							pServerInfo = (*pos).second;
							if(pServerInfo)
							{
								memcpy(pServerInfo,&serverInfos[i],sizeof(SERVER_INFO));
							}
						}
					}

				}
			}
			break;
		default:
			DebugPrint(">>>[%d][%d][%d] \n",len,key,packetID);
			break;
	}
	return nReceived;
}
