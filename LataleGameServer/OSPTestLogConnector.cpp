// OSPTestLogConnector.cpp
#include "StdAfx.h"
#include "OSPTestLogConnector.h"
#include "../OSPAPI/OSPPacket.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

int g_iTestLogConnector = 1;
int g_iTestLogTime = 100;
int g_iTestLogCount = 10;

extern WORLD_ID g_WorldID;
extern SERVER_ID g_ServerID;
extern string g_sOSPLogServerIP;
extern SERVER_PORT g_OSPLogServerPort;
//---------------------------------------------------------------------
COSPTestLogConnector* COSPTestLogConnector::m_pInstance = NULL;

COSPTestLogConnector::COSPTestLogConnector(void) 
{
}

COSPTestLogConnector::~COSPTestLogConnector(void)
{
}

bool COSPTestLogConnector::Init(TCHAR* pszIPAddress,u_short usPort,int iLoggingMode)
{
	for(int i = 0; i<MAX_LOG_CONNECTOR ; i++)
	{
		m_Connector[i].SetCallbackFunc(COSPTestLogConnector::OnReceivedPacket);
		m_Connector[i].Init(pszIPAddress, usPort,iLoggingMode);
	}
	return true;
}

void COSPTestLogConnector::Process()
{
	for(int i = 0; i<g_iTestLogConnector ; i++)
	{
		COSPLogConnector* pConnector = &m_Connector[i];

		if(pConnector->GetLoggingMode() & COSPLogConnector::LOGGING_MODE::TO_OSP)
		{
			pConnector->CheckEvent(0);
			if(!pConnector->IsConnected() )
			{
				if(!pConnector->Connect((TCHAR*)g_sOSPLogServerIP.c_str(),g_OSPLogServerPort))
				{
					SC_WSAERROR("Connect() failed.\n");
				}
			}		
		}
	}

	static DWORD dwSendTimeForGameLog1= GetTickCount();
	static DWORD dwCount = 1000;
	static DWORD dwLoopCount	= 0;

	DWORD dwCurrentTime2 = GetTickCount();
	if(g_iTestLogTime < (dwCurrentTime2 - dwSendTimeForGameLog1) && dwCount > 0)			// 10분마다 전송.  UINT_MAX 언저리에서 unsigned 의 특성을 살려 계산됨.
	{

		COSPPacket4Log log;

		log.SetCommand((OSPCommandID4Log)LOG_ITEM_CASHSHOP);
		log.PushBack((UINT)9);
		log.PushBack((UINT)999);
		log.PushBack((UINT)100);
		log.PushBack((UINT64)11111111111);
		log.PushBack((UINT)COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE_QUEST);

		TCHAR szBuf[MAX_PATH] = {0,};

		log.PushBack("rowidy");
		log.PushBack("마법녀");
		log.PushBack("0.0.0.0");

		_stprintf(szBuf,"%02d-%02d",0,0);				// "99-99" (StageID-MapGroupID)
		log.PushBack(szBuf);				
		_stprintf(szBuf,"%03d-%06d-%06d",0,0,0);		// "999-999999-999999" (MapID-X-Y)
		log.PushBack(szBuf);

		log.PushBack("-");					// with_char_name

		log.PushBack((UINT)0);
		log.PushBack((UINT)0);
		TCHAR szBuf2[MAX_PATH] = {0,};
		_stprintf(szBuf2,"Count=[%d] Ely=[%I64u]",1,111);

		log.PushBack(szBuf2);
		log.Finalize();

		for(int i = 0; i < g_iTestLogConnector ; i++)
		{
			int go = GetRandom(2);
			if(go>0) continue;
			//int k = GetRandom(g_iTestLogCount)+1;
			int k = g_iTestLogCount;
			for(int j=0; j<k; j++)
			{
				SendBuffer(i,log.GetBuffer(),log.GetLength());
			}
		}

		dwSendTimeForGameLog1 = GetTickCount();
		dwCount--;

		if(dwCount == 0)
		{
			dwCount = 1000;
			dwLoopCount ++;

			SC_ERROR("-------------------------------------------------------------------------\n");
			for(int i = 0; i < g_iTestLogConnector ; i++)
			{
				TCHAR szError[1000] = {0,};
				sprintf(szError, "Connector[%d] Loop(%d) Send Req(%d) Sent(%d) Fail(%d)\n",
					i, dwLoopCount, m_Connector[i].m_iSendReq, 	m_Connector[i].m_iSent, m_Connector[i].m_iSendReqFail);
				SC_ERROR(szError);
			}
		
		}
	}

}

 bool COSPTestLogConnector::SendBuffer(int i, const TCHAR* pszBuffer,DWORD dwLen)
{
	COSPLogConnector* pConnector = &m_Connector[i];

	if(!pConnector->SendBuffer2OSP(pszBuffer, dwLen))
	{
		return false;
	}

	return true;
}

int COSPTestLogConnector::OnReceivedPacket(BYTE* pszBuf,int nReceived,LPVOID /*pThis*/)
{
	TCHAR szBuf[LEN_COMMAND+1] = {0,};
	memcpy(&szBuf,pszBuf,nReceived);

	DebugPrint("OSPEventLog return = [%s]\n",szBuf);

	return nReceived;
}