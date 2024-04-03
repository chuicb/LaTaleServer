// tool_MonitorView.cpp : Ctool_MonitorView 클래스의 구현
//

#include "stdafx.h"
#include "tool_Monitor.h"

#include "tool_MonitorDoc.h"
#include "tool_MonitorView.h"
#include ".\tool_monitorview.h"

#include "Util.h"

#define TOOL_MONITOR_WORLD_ID	1
#define TOOL_MONITOR_SERVER_ID	1111
#define TOOL_MONITOR_PORT		0

TCHAR* STRING_INI_FILE = "configure.ini";

TCHAR g_szRootPath[MAX_PATH];
TCHAR g_szIniFilePath[MAX_PATH];

map<UINT16,SERVER_INFO*> g_mapServerInfos;

int g_nColCount = 0;

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// Ctool_MonitorView

IMPLEMENT_DYNCREATE(Ctool_MonitorView, CFormView)

BEGIN_MESSAGE_MAP(Ctool_MonitorView, CFormView)
	ON_BN_CLICKED(IDC_CONNECT, OnBnClickedConnect)
	ON_WM_TIMER()
	ON_STN_CLICKED(IDC_DRAW_AREA, OnStnClickedDrawArea)
END_MESSAGE_MAP()

// Ctool_MonitorView 생성/소멸

Ctool_MonitorView::Ctool_MonitorView()
	: CFormView(Ctool_MonitorView::IDD)
	, m_sServerIP(_T("127.0.0.1"))
	, m_iServerPort(10001)
	, m_dwRefreshPeriod(3000)		// 3 sec
{
	// TODO: 여기에 생성 코드를 추가합니다.
}

Ctool_MonitorView::~Ctool_MonitorView()
{
	m_Connector.Exit();

	SERVER_INFO* pServerInfo = NULL;
	map<UINT16,SERVER_INFO*>::iterator pos = g_mapServerInfos.begin();
	while(pos != g_mapServerInfos.end())
	{
		pServerInfo = (*pos).second;
		if(pServerInfo)
		{
			delete pServerInfo;
		}
		++pos;
	}

}

void Ctool_MonitorView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_SERVER_IP, m_sServerIP);
	DDX_Text(pDX, IDC_SERVER_PORT, m_iServerPort);
	DDX_Text(pDX, IDC_REFRESH_PERIOD, m_dwRefreshPeriod);
	DDX_Control(pDX, IDC_CHANNEL_LIST, m_ctrlChannelList);
}

BOOL Ctool_MonitorView::PreCreateWindow(CREATESTRUCT& cs)
{
	return CFormView::PreCreateWindow(cs);
}

void Ctool_MonitorView::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	GetParentFrame()->RecalcLayout();
	ResizeParentToFit();

	m_Connector.Init();


	GetCurrentDir(g_szRootPath);
	_tcscpy(g_szIniFilePath,g_szRootPath);
	_tcscat(g_szIniFilePath,STRING_INI_FILE);

	DebugInit();


	// MServer에 대한 설정
	//{	
		TCHAR* pszMSSection = "MS";
		TCHAR szTemp[100];

		GetPrivateProfileString(pszMSSection,"IP","",szTemp,100,g_szIniFilePath);
		m_sServerIP = szTemp;
		m_iServerPort = GetPrivateProfileInt(pszMSSection,"Port",0,g_szIniFilePath);

	//}

	DECLARE_VAR(TCHAR,szLocalIP,LEN_IP);
	DECLARE_VAR(TCHAR,szPublicIP,LEN_IP);

	GetIPs(szLocalIP,szPublicIP);

	m_Connector.SetServerInfo(TOOL_MONITOR_WORLD_ID,TOOL_MONITOR_SERVER_ID,szLocalIP,(szPublicIP[0] == 0)?szLocalIP:szPublicIP,TOOL_MONITOR_PORT,PEERTYPE_SERVER_TS);


	m_ctrlChannelList.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_HEADERDRAGDROP);


	CString    str;

	static const struct
	{
		TCHAR* szHeader;
		int  nFormat;
		int  nWidth;
	} colData[] = {
		{"CH#",	LVCFMT_CENTER,  50},
		{"WID",	LVCFMT_CENTER, 50},
		{"SID",	LVCFMT_CENTER, 50},
		{"Name",LVCFMT_CENTER, 100},
		{"curUsers"	,LVCFMT_CENTER,  100},
		{"maxUsers"	,LVCFMT_CENTER,  100},
		{"IP"	,LVCFMT_CENTER,  100},
		{"Port"	,LVCFMT_CENTER, 50}
	};

	g_nColCount = sizeof colData / sizeof colData[0];

	for (int nColumn = 0; nColumn < g_nColCount; nColumn++)
	{
		m_ctrlChannelList.InsertColumn(nColumn, colData[nColumn].szHeader, colData[nColumn].nFormat,colData[nColumn].nWidth);
	}
}

// Ctool_MonitorView 진단

#ifdef _DEBUG
void Ctool_MonitorView::AssertValid() const
{
	CFormView::AssertValid();
}

void Ctool_MonitorView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}

Ctool_MonitorDoc* Ctool_MonitorView::GetDocument() const // 디버그되지 않은 버전은 인라인으로 지정됩니다.
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(Ctool_MonitorDoc)));
	return (Ctool_MonitorDoc*)m_pDocument;
}
#endif //_DEBUG

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Ctool_MonitorView 메시지 처리기

void Ctool_MonitorView::OnBnClickedConnect()
{
	UpdateData(TRUE);

	m_ctrlChannelList.DeleteAllItems();

	if(!m_Connector.Connect(m_sServerIP.GetBuffer(),(USHORT)m_iServerPort))
	{
		MessageBox("ERROR : Can't connect to MS...");
		return;
	}

	SetTimer(1,10,NULL);
	SetTimer(2,m_dwRefreshPeriod,NULL);

}

void Ctool_MonitorView::OnTimer(UINT nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	if(nIDEvent == 1)
	{
		m_Connector.CheckEvent(1);
		
		m_Connector.SendFromQueue();
	}
	else if(nIDEvent == 2)
	{
		for(int i=1;i<=MAX_WORLDS;++i) 
		{
			CPacketComposer packet(MGMT_GM_GETSERVERINFOS);
			packet << (WORLD_ID)i<< (SERVER_ID)0;

			m_Connector.SendBufferEx(packet.GetBuffer(),packet.GetLength());
		}

		m_ctrlChannelList.DeleteAllItems();

		TCHAR szBuf[MAX_PATH];
		int index = 0;

		SERVER_INFO* pServerInfo = NULL;
		map<UINT16,SERVER_INFO*>::iterator pos = g_mapServerInfos.begin();
		while(pos != g_mapServerInfos.end())
		{
			pServerInfo = (*pos).second;
			if(pServerInfo)
			{
				_stprintf(szBuf,"%d",++index);

				int nItemInserted = m_ctrlChannelList.InsertItem(index, szBuf);
				int nColumn = 1;

				// WID,SID,Name,curUsers,maxUsers,ip,port
				_stprintf(szBuf,"%d",pServerInfo->worldID);
				m_ctrlChannelList.SetItem(nItemInserted, nColumn++, LVIF_TEXT, szBuf, 0, 0, 0, 0);
				_stprintf(szBuf,"%d",pServerInfo->serverID);
				m_ctrlChannelList.SetItem(nItemInserted, nColumn++, LVIF_TEXT, szBuf, 0, 0, 0, 0);
				m_ctrlChannelList.SetItem(nItemInserted, nColumn++, LVIF_TEXT, pServerInfo->name, 0, 0, 0, 0);

				_stprintf(szBuf,"%d",pServerInfo->curUsers);
				m_ctrlChannelList.SetItem(nItemInserted, nColumn++, LVIF_TEXT, szBuf, 0, 0, 0, 0);
				_stprintf(szBuf,"%d",pServerInfo->maxUsers);
				m_ctrlChannelList.SetItem(nItemInserted, nColumn++, LVIF_TEXT, szBuf, 0, 0, 0, 0);

				m_ctrlChannelList.SetItem(nItemInserted, nColumn++, LVIF_TEXT, pServerInfo->localIP, 0, 0, 0, 0);

				_stprintf(szBuf,"%d",pServerInfo->port);					
				m_ctrlChannelList.SetItem(nItemInserted, nColumn++, LVIF_TEXT, szBuf, 0, 0, 0, 0);
			}			
			++pos;
		}
	}

	CFormView::OnTimer(nIDEvent);
}

void Ctool_MonitorView::OnDraw(CDC* pDC)
{
	CDC memDC;

	BOOL bOK = memDC.CreateCompatibleDC(pDC);
	if(!bOK)
	{
		return;
	}

	RECT rect;
	CStatic* pWnd = (CStatic*)GetDlgItem(IDC_DRAW_AREA);
	if(!pWnd)
	{
		ASSERT(pWnd);
		return;
	}
	pWnd->GetClientRect(&rect);

	CBitmap tempBitmap;
	tempBitmap.CreateCompatibleBitmap(pDC,rect.right,rect.bottom);

	memDC.SelectObject(&tempBitmap);

	memDC.FillRect(&rect,memDC.GetCurrentBrush());
	//{
		srand((unsigned)time(NULL));

		for(int i=0;i<10;++i)
		{
			int x0 = rand() % rect.right;
			int y0 = rand() % rect.bottom;

			memDC.MoveTo(x0,y0);

			int x1 = rand() % rect.right;
			int y1 = rand() % rect.bottom;

			memDC.LineTo(x1,y1);
		}

	//}

	pWnd->ClientToScreen(&rect);

	pWnd->GetWindowRect(&rect);

	bOK = pDC->BitBlt(rect.left,rect.top,rect.right-rect.left,rect.bottom-rect.top,&memDC,0,0,SRCCOPY);
	if(!bOK)
	{
		MessageBox("BitBlt() failed.");
	}

	tempBitmap.DeleteObject();
	memDC.DeleteDC();

}

void Ctool_MonitorView::OnStnClickedDrawArea()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}
