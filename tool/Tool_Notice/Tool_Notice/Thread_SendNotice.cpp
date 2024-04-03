#include "StdAfx.h"
#include "Thread_SendNotice.h"

#include "Tool_Notice.h"
#include "Tool_NoticeDlg.h"


CThread_SendNotice::CThread_SendNotice(void) : m_pIDCInfo(NULL),m_iCurrentIndex(0),m_iTotalMessages(0),m_bNoticeSending(false),m_dwNextSendTime(0)
{
}

CThread_SendNotice::~CThread_SendNotice(void)
{
}

bool CThread_SendNotice::OnStartup()
{
	//Log_WriteToFile(CLogManager2::LOG_START,"CThread_SendNotice::OnStartup(%d)\n",GetThreadID());

	time_t tms;
	time(&tms);
	srand((unsigned int)tms);

	if(!m_Connector.Init())
		return false;

	m_bNoticeSending = false;
	m_dwNextSendTime = 0;

	return true;
}

bool CThread_SendNotice::OnCleanup()
{
	//Log_WriteToFile(CLogManager2::LOG_START,"CThread_SendNotice::OnCleanup(%d)\n",GetThreadID());

	m_Connector.Exit();

	return true;
}

DWORD WINAPI ThreadProc_SendNotice(LPVOID lpData)
{
	CThread_SendNotice* pThis = (CThread_SendNotice*)lpData;
	return pThis->ThreadProc(lpData);
}

#pragma warning (disable : 4127)

DWORD WINAPI CThread_SendNotice::ThreadProc(LPVOID lpData)
{
	TCHAR szBuf[MAX_PATH];

	if(OnStartup())
	{
		Sleep(500);

		while(true)
		{
			if(WAIT_OBJECT_0 == ::WaitForSingleObject(m_hStopEvent,1)) break;

			m_Connector.CheckEvent(10);
			if(m_Connector.IsConnected())
			{
				m_Connector.SendFromQueue();
			}
			else
			{
				CTool_NoticeDlg* pDlg = (CTool_NoticeDlg*)theApp.GetMainWnd();
				if(pDlg)
				{
					CTreeListCtrl& ctrlTree = pDlg->GetTreeCtrl();
					_stprintf(szBuf,"X");
					ctrlTree.SetItemText(m_Connector.GetTreeItemHandle(),szBuf,COLUMN_STATUS);
				}
			}

			if(m_bNoticeSending)
			{
				if(m_dwNextSendTime <= GetTickCount())
				{
					UINT16 uiLen = 0;
					TCHAR* pszMsg = m_arrayMsg[m_iCurrentIndex];
					if(pszMsg || _tcslen(pszMsg) > 0)
					{
						CPacketComposer packet(TOOL_CS_NOTICE);
						DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);

						uiLen = (UINT16)_tcslen(pszMsg);
						uiLen = min(uiLen,MAX_CHATMSG_LEN-1) + 1;		// include NULL

						packet.Init(TOOL_CS_NOTICE);
						packet << m_NoticeOption.worldID<< m_NoticeOption.serverID << m_NoticeOption.displayTime << m_NoticeOption.optionFlags << uiLen;
						packet.PushBack(pszMsg,uiLen);

						m_Connector.SendBufferEx(packet.GetBuffer(),packet.GetLength());

					}

					++m_iCurrentIndex;
					if(m_iCurrentIndex >= m_iTotalMessages)
					{
						m_iCurrentIndex = 0;
						m_dwNextSendTime = 0;
						m_bNoticeSending = false;
					}

					m_dwNextSendTime = GetTickCount() + m_NoticeOption.displayTime * 1000;
				}
			}
		}
	}

	OnCleanup();

	return 0L;
}


bool CThread_SendNotice::Connect() 
{
	m_Connector.SetServerInfo(m_pIDCInfo->szIP,m_pIDCInfo->iPort,m_pIDCInfo->hTreePos);

	if(!m_Connector.IsConnected())
	{
		return m_Connector.Connect(m_pIDCInfo->szIP,m_pIDCInfo->iPort);
	}

	m_bNoticeSending = false;
	m_dwNextSendTime = 0;

	return true;
}

void CThread_SendNotice::Disconnect()
{
	m_bNoticeSending = false;
	m_dwNextSendTime = 0;

	m_Connector.Close();
}

void CThread_SendNotice::Test_GetWorldList()
{
	CPacketComposer packet(TOOL_CS_WORLDLIST);
	m_Connector.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

void CThread_SendNotice::CMD_SendNotice(SEND_NOTICE_OPTION* pOption,TCHAR arrMsg[][MAX_CHATMSG_LEN+4],int nCount)
{
	if(nCount < 1 || !pOption)
		return;

	m_dwNextSendTime = 0;
	m_iCurrentIndex = 0;
	m_iTotalMessages = nCount;
	CopyMemory(&m_NoticeOption,pOption,sizeof(SEND_NOTICE_OPTION));
	CopyMemory(m_arrayMsg,*arrMsg,sizeof(TCHAR)*(MAX_CHATMSG_LEN+4)*(MAX_RESERVED_NOTICE_MSG));

	m_bNoticeSending = true;
}
