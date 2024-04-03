#include "StdAfx.h"
#include "ConnectorGM2TS.h"

#include "util.h"

#include "Tool_Notice.h"
#include "Tool_NoticeDlg.h"

CConnectorGM2TS::CConnectorGM2TS(void) : m_usPort(0),m_hItem(NULL)
{
}

CConnectorGM2TS::~CConnectorGM2TS(void)
{
}



bool CConnectorGM2TS::Init()
{
	m_sIP.empty();
	m_usPort = 0;

	SetDispathFunc(CConnectorGM2TS::DispatchPacketChunk);

#ifdef USING_LATALE_CIPHER
	if(!Cipher_Init(LATALE_SECURITY_KEY))
	{
		//assert(_T("Cipher_Init() failed"));
		//MessageBox( NULL , _T("Cipher_Init() failed.") , _T("Packet Encryption Library Loading...") , MB_OK );
		return false;
	}
#endif

	return CConnector::Init();
}

bool CConnectorGM2TS::Exit()
{
#ifdef USING_LATALE_CIPHER
	Cipher_Exit();
#endif
	return CConnector::Exit();
}


void CConnectorGM2TS::SetServerInfo(TCHAR* pszIP,USHORT uiPort,HTREEITEM hItem)
{
	m_sIP = pszIP;
	m_usPort = uiPort;
	m_hItem = hItem;
}

int CConnectorGM2TS::OnConnect(DWORD Event)
{
	if(CConnector::OnConnect(Event) <0)
		return -1;

	TCHAR szIP[100],szBuf[100];
	USHORT usPort;

	SOCKET sock = GetSocketHandle();

	GetPeerInfo(sock,szIP,usPort);

	_stprintf(szBuf,"OnConnect : [%s:%d]",szIP,usPort);
	//::SendMessage(g_hListBox, LB_ADDSTRING, 0, (LPARAM)szBuf);

	CTool_NoticeDlg* pDlg = (CTool_NoticeDlg*)theApp.GetMainWnd();
	if(pDlg)
	{
		CTreeListCtrl& ctrlTree = pDlg->GetTreeCtrl();
		ctrlTree.SetItemText(m_hItem,"OK",COLUMN_STATUS);
		//ctrlTree.SetCheck(m_hItem,TRUE);
	}

	DebugPrint(szBuf);

	return 0;
}

int CConnectorGM2TS::OnClose(DWORD dwEvent)
{
	//::SendMessage(g_hListBox, LB_ADDSTRING, 0, (LPARAM)"OnClose()");

	CTool_NoticeDlg* pDlg = (CTool_NoticeDlg*)theApp.GetMainWnd();
	if(pDlg)
	{
		CTreeListCtrl& ctrlTree = pDlg->GetTreeCtrl();
		//ctrlTree.SetCheck(m_hItem,FALSE);
		ctrlTree.SetItemText(m_hItem,"X",COLUMN_STATUS);
	}
	return CConnector::OnClose(dwEvent);
}

void CConnectorGM2TS::DispatchPacketChunk(CPacketMsg* pPacketMsg,LPVOID pThis)
{
	if(!pPacketMsg)
	{
		assert(pPacketMsg);
		return;
	}

	static int s_nDynCode = 0;
	static TCHAR s_szDynCode[10000] = {0,};

	TCHAR szBuf[MAX_PATH];

	CConnectorGM2TS* pConnector = (CConnectorGM2TS*) pThis;

	switch(pPacketMsg->GetPacketID())
	{
	case SYSTEM_SC_ERROR:
		{
			GLOBAL_STRING_ID	itemID;	
			UINT16	uiPacketLen;			// 오류발생 시점의 패킷 정보
			UINT16	uiPacketKey;
			UINT32	uiPacketID;

			//GETVALUE(itemID);
			//GETVALUE(uiPacketLen);
			//GETVALUE(uiPacketKey);
			//GETVALUE(uiPacketID);
		}
		break;

	case TOOL_SC_WORLDLIST:
		{
			GLOBAL_STRING_ID	uiErrorID = 0;		// 에러코드
			int					iCnt = 0;
			GM_WORLD			stGM_World[MAX_WORLDS*2] = {0,};

			GETVALUE(uiErrorID);
			GETVALUE(iCnt);

			GETDATA(&stGM_World,sizeof(GM_WORLD)*iCnt);

			for (int i=0;i<iCnt;++i) 
			{
				_stprintf(szBuf,"TOOL_SC_WORLDLIST : wid=[%d] name=[%s][%s:%d] \n",
					stGM_World[i].m_wid,stGM_World[i].m_name,stGM_World[i].m_ip,stGM_World[i].m_port);
				DebugPrint(szBuf);
			}

			CTool_NoticeDlg* pDlg = (CTool_NoticeDlg*)theApp.GetMainWnd();
			if(pDlg)
			{
				CTreeListCtrl& ctrlTree = pDlg->GetTreeCtrl();
				_stprintf(szBuf,"World#=[%d]",iCnt);
				ctrlTree.SetItemText(pConnector->GetTreeItemHandle(),szBuf,COLUMN_STATUS);
			}
		}
		break;

	default:
		_stprintf(szBuf,">>>[%d][%d][%d] \n",pPacketMsg->GetLength(),pPacketMsg->GetKey(),pPacketMsg->GetPacketID());
		//::SendMessage(g_hListBox, LB_ADDSTRING, 0, (LPARAM)szBuf);
		DebugPrint(szBuf);
		break;
	}
}
