#pragma once

#include "thread.h"
#include "ConnectorGM2TS.h"

class CThread_SendNotice : public CThread
{
public:
	CThread_SendNotice(void);
	virtual ~CThread_SendNotice(void);


	virtual bool OnStartup();
	virtual bool OnCleanup(); 


	DWORD WINAPI ThreadProc(LPVOID lpData);

	bool Connect();
	void Disconnect();

	void Test_GetWorldList();

	void SetIDCInfo(INFO_IDC* pIDCInfo)
	{
		if(pIDCInfo)
		{
			m_pIDCInfo = pIDCInfo;
		}
	}

	void CMD_SendNotice(SEND_NOTICE_OPTION* pOption,TCHAR arrMsg[][MAX_CHATMSG_LEN+4],int nCount);

private:

	CConnectorGM2TS		m_Connector;
	INFO_IDC*			m_pIDCInfo;

	SEND_NOTICE_OPTION	m_NoticeOption;
	TCHAR				m_arrayMsg[MAX_RESERVED_NOTICE_MSG][MAX_CHATMSG_LEN+4];
	int					m_iCurrentIndex;
	int					m_iTotalMessages;

	bool				m_bNoticeSending;
	DWORD				m_dwNextSendTime;
};


extern DWORD WINAPI ThreadProc_SendNotice(LPVOID lpData);
