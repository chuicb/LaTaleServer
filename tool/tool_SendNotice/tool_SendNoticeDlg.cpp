// tool_SendNoticeDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "tool_SendNotice.h"
#include "tool_SendNoticeDlg.h"
#include ".\tool_sendnoticedlg.h"

#include "../../Common/UDPSocket2MServer.h"
#include "CPacketComposer.h"

#include "../../include/packetID4GM.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// 대화 상자 데이터
	enum { IDD = IDD_ABOUTBOX };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원

// 구현
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
END_MESSAGE_MAP()


// Ctool_SendNoticeDlg 대화 상자



Ctool_SendNoticeDlg::Ctool_SendNoticeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(Ctool_SendNoticeDlg::IDD, pParent)
	, m_sMsg(_T("공지메세지를 입력하세요..."))
	, m_usPort(10010)
	, m_sIP(_T("127.0.0.1"))
	, m_iWorldID(0)
	, m_iServerID(0)
	, m_iDisplaySecond(0)
	, m_iOptions(1)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void Ctool_SendNoticeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_PORT, m_usPort);
	DDX_Text(pDX, IDC_MSG, m_sMsg);
	DDX_Text(pDX, IDC_IP, m_sIP);
	DDX_Text(pDX, IDC_WID, m_iWorldID);
	DDX_Text(pDX, IDC_SID, m_iServerID);
	DDX_Text(pDX, IDC_DISPLAYTIME, m_iDisplaySecond);
	DDX_Text(pDX, IDC_OPTIONS, m_iOptions);
}

BEGIN_MESSAGE_MAP(Ctool_SendNoticeDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_SEND, OnBnClickedSend)
	ON_BN_CLICKED(IDC_CLEAR, OnBnClickedClear)
	ON_BN_CLICKED(IDCANCEL, OnBnClickedCancel)
	ON_BN_CLICKED(IDC_CONNECT, OnBnClickedConnect)
	ON_BN_CLICKED(IDC_DISCONNECT, OnBnClickedDisconnect)
	ON_WM_TIMER()
END_MESSAGE_MAP()


// Ctool_SendNoticeDlg 메시지 처리기

BOOL Ctool_SendNoticeDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		CString strAboutMenu;
		strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다. 응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	// 프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_MSG);
	if(pEdit)
	{
		pEdit->SetSel(0,-1);
	}

	SetTimer(1,500,NULL);

	m_Connector.Init();

	CButton* pButton = (CButton*)GetDlgItem(IDC_SEND);
	pButton->EnableWindow(FALSE);

	return TRUE;  // 컨트롤에 대한 포커스를 설정하지 않을 경우 TRUE를 반환합니다.
}

void Ctool_SendNoticeDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면 
// 아래 코드가 필요합니다. 문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
// 프레임워크에서 이 작업을 자동으로 수행합니다.

void Ctool_SendNoticeDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}

}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다. 
HCURSOR Ctool_SendNoticeDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void Ctool_SendNoticeDlg::OnBnClickedClear()
{
	m_sMsg.Empty();

	UpdateData(FALSE);
}


void Ctool_SendNoticeDlg::OnBnClickedSend()
{
	UpdateData();

	TCHAR szBuf[MAX_PATH] = {0,};
	
	_stprintf(szBuf,"msg=[%s] m_sIP=[%s:%d]",m_sMsg,m_sIP,m_usPort);

	CPacketComposer packet(GM_NOTICE);

	UINT16 worldID = (UINT16)m_iWorldID;			// 0(all)
	UINT16 serverID = (UINT16)m_iServerID;			// 0(all)
	UINT8 displayTime = (UINT8)m_iDisplaySecond;	// 0(forever), sec
	UINT8 optionFlags = (UINT8)m_iOptions;			// reserved. display 효과 용도(캄박임,칼라,...)
	UINT16 uiLen = (UINT16) m_sMsg.GetLength();

	uiLen = BETWEEN(0,uiLen,MAX_CHATMSG_LEN);

	packet << worldID << serverID;
	packet << displayTime << optionFlags;
	packet << uiLen;
	if(uiLen > 0)
	{
		packet.PushBack(m_sMsg.GetBuffer(),uiLen);
	}

#if 0
	CUDPSocket2MServer toMserver;

	if(toMserver.CreateWithoutBind())
	{
		toMserver.SetPeerInfo(m_sIP.GetBuffer(),m_usPort);

		//CPacketComposer packet(GM_NOTICE);

		//UINT16 worldID = (UINT16)m_iWorldID;			// 0(all)
		//UINT16 serverID = (UINT16)m_iServerID;			// 0(all)
		//UINT8 displayTime = (UINT8)m_iDisplaySecond;	// 0(forever), sec
		//UINT8 optionFlags = (UINT8)m_iOptions;			// reserved. display 효과 용도(캄박임,칼라,...)
		//UINT16 uiLen = (UINT16) m_sMsg.GetLength();

		//uiLen = BETWEEN(0,uiLen,MAX_CHATMSG_LEN);

		//packet << worldID << serverID;
		//packet << displayTime << optionFlags;
		//packet << uiLen;
		//if(uiLen > 0)
		//{
		//	packet.PushBack(m_sMsg.GetBuffer(),uiLen);
		//}
		
		if(toMserver.SendData((TCHAR*)packet.GetBuffer(),packet.GetLength()) > 0)
		{
			MessageBox(szBuf);
		}
		else
		{
			MessageBox("SendNotice() failed.");
		}
	}
#else
	//if(m_Connector.IsConnected())
	{
		if(m_Connector.SendBuffer(packet.GetBuffer(),packet.GetLength()))
		{
			MessageBox(szBuf);
		}
		else
		{
			MessageBox("SendNotice() failed.");
		}
	}
	//else
	//{
	//	MessageBox("First, Please connect to MServer.");
	//}
#endif

}
void Ctool_SendNoticeDlg::OnBnClickedCancel()
{
	UpdateData(FALSE);

	m_Connector.Exit();

	OnCancel();

	KillTimer(1);
}

void Ctool_SendNoticeDlg::OnBnClickedConnect()
{
	if(m_Connector.Connect(m_sIP.GetBuffer(),m_usPort))
	{
		CButton* pButton = (CButton*)GetDlgItem(IDC_SEND);
		pButton->EnableWindow(TRUE);
	}
}

void Ctool_SendNoticeDlg::OnBnClickedDisconnect()
{
	m_Connector.Close();

	CButton* pButton = (CButton*)GetDlgItem(IDC_SEND);
	pButton->EnableWindow(FALSE);

}

void Ctool_SendNoticeDlg::OnTimer(UINT nIDEvent)
{
	if(m_Connector.IsConnected())
	{
		m_Connector.RecvData();
	}
	m_Connector.CheckEventEx(0);

	CDialog::OnTimer(nIDEvent);
}
