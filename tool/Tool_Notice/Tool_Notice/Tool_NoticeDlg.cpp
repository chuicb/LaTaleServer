// Tool_NoticeDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Tool_Notice.h"
#include "Tool_NoticeDlg.h"

#include "resource.h"

#include "XMLReader.h"

//#include "Thread_SendNotice.h"
//CThread_SendNotice g_Thread[IDCINFO_MAX_IDC];
//

#include "ConnectorGM2TS.h"
CConnectorGM2TS g_Connector[IDCINFO_MAX_IDC];


//char	   *pItems1[]	    = {"IDC_1" ,"IDC_2"  ,"IDC_3"};
//char	   *pItems2[]		= {"World_1","World_2","World_1","World_2","World_1","World_2"};
//char	   *pItems3[]		= {"Channel_1" ,"Channel_2"   ,"Channel_1","Channel_2","Channel_1","Channel_2","Channel_1","Channel_2","Channel_1","Channel_2","Channel_1","Channel_2"};


CString g_strNoticeType[6] = 
{
	_T("Chatting"),
	_T("Notice Red"),
	_T("Notice Orange"),
	_T("Notice Yellow"),
	_T("Notice White"),
	NULL
};



#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	enum { IDD = IDD_ABOUTBOX };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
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


// CTool_NoticeDlg dialog




CTool_NoticeDlg::CTool_NoticeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CTool_NoticeDlg::IDD, pParent)
	, m_sMsg(_T(""))
	, m_iTime_T1(1)			// reservation Time (Minutes)
	, m_iTime_T2(5)			// Display Time		(Seconds)
	, m_iTime_T3(1)			// Repeat Period Time (Minutes)
	, m_iRepeatTimes(0)
	, m_iReservationType(FALSE)
	, m_dwExpireTimeForT1(0)
	, m_dwExpireTimeForT3(0)
	, m_bNoticeStarted(false)
	, m_iReservationCounting(0)
	, m_iCurrentIndex_Sending(0)
	, m_iRepeatTimes_Remained(0)
	, m_iRepeatWaitCounting(0)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	m_hRoot = NULL;
}

void CTool_NoticeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MSG_LIST1, m_ctrlMsgList);
	DDX_Text(pDX, IDC_MESSAGE, m_sMsg);
	DDX_Text(pDX, IDC_TIME_T1, m_iTime_T1);
	DDX_Text(pDX, IDC_TIME_T2, m_iTime_T2);
	DDX_Text(pDX, IDC_TIME_T3, m_iTime_T3);
	DDX_Text(pDX, IDC_REPEAT_TIMES, m_iRepeatTimes);
	DDX_Control(pDX, IDC_MSG_OPTION, m_ctrlOption);
	DDX_Radio(pDX, IDC_RESERVATION_IMMEDIATELY, m_iReservationType);
	DDX_Text(pDX, IDC_RESERVATION_COUNTING, m_iReservationCounting);
	DDX_Text(pDX, IDC_REPEATWAIT_COUNTING, m_iRepeatWaitCounting);
	DDX_Control(pDX, IDC_PROGRESS_RESERVED, m_ctrlProgress_ReservedTime);
	DDX_Control(pDX, IDC_PROGRESS_REPEAT_PERIOD, m_ctrlProgress_RepeatPeriod);
	DDX_Control(pDX, IDC_MSG_LIST2, m_ctrlSendLog);
}

BEGIN_MESSAGE_MAP(CTool_NoticeDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_IDC_LIST_EDIT, &CTool_NoticeDlg::OnBnClickedIdcListEdit)

	ON_NOTIFY(NM_RETURN,		 IDC_TREELIST, OnReturn)
	ON_NOTIFY(TVN_SELCHANGED,    IDC_TREELIST, OnSelChanged)
	ON_NOTIFY(TVN_COMUMNCLICK,   IDC_TREELIST, OnColumnClick)
	ON_NOTIFY(TVN_ITEMEXPANDED,  IDC_TREELIST, OnItemExpanded)
	ON_NOTIFY(TVN_ENDLABELEDIT,  IDC_TREELIST, OnEndLabelEdit)
	ON_NOTIFY(TVN_BEGINLABELEDIT,IDC_TREELIST, OnBeginLabelEdit)

	ON_BN_CLICKED(IDC_UNSELECT_ALL, &CTool_NoticeDlg::OnBnClickedUnselectAll)
	ON_BN_CLICKED(IDC_SELECT_ALL, &CTool_NoticeDlg::OnBnClickedSelectAll)
	ON_BN_CLICKED(IDC_RESERVATION_IMMEDIATELY, &CTool_NoticeDlg::OnBnClickedReservationImmediately)
	ON_BN_CLICKED(IDC_RESERVATION_RESERVED, &CTool_NoticeDlg::OnBnClickedReservationReserved)
	ON_BN_CLICKED(IDC_MSG_DOWN, &CTool_NoticeDlg::OnBnClickedMsgDown)
	ON_BN_CLICKED(IDC_MSG_DELETE, &CTool_NoticeDlg::OnBnClickedMsgDelete)
	ON_BN_CLICKED(IDC_MSG_UP, &CTool_NoticeDlg::OnBnClickedMsgUp)
	ON_BN_CLICKED(IDC_MSG_ADD, &CTool_NoticeDlg::OnBnClickedMsgAdd)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_NOTICE_STOP, &CTool_NoticeDlg::OnBnClickedNoticeStop)
	ON_BN_CLICKED(IDC_NOTICE_START, &CTool_NoticeDlg::OnBnClickedNoticeStart)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_CONNECT_TO_SELECTED_IDC, &CTool_NoticeDlg::OnBnClickedConnectToSelectedIdc)
	ON_BN_CLICKED(IDC_DISCONNECT_FROM_SELECTED_IDC, &CTool_NoticeDlg::OnBnClickedDisconnectFromSelectedIdc)
	ON_BN_CLICKED(IDC_GET_WORLDLIST, &CTool_NoticeDlg::OnBnClickedGetWorldlist)
	ON_EN_CHANGE(IDC_REPEATWAIT_COUNTING, &CTool_NoticeDlg::OnEnChangeRepeatwaitCounting)
END_MESSAGE_MAP()


// CTool_NoticeDlg message handlers

BOOL CTool_NoticeDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	char szName[25];	// 이름
	ZeroMemory(szName, 25);
	wsprintf(szName, "Tool Notice Ver %s", TOOL_NOTICE_VER);

	theApp.GetMainWnd()->SetWindowTextA(szName);

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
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

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon



	TCHAR szRootPath[MAX_PATH] = "";
	GetCurrentDir(szRootPath);
	TCHAR szIDCInfoFile[MAX_PATH] = "";
	_stprintf(szIDCInfoFile,"%s%s",szRootPath,"IDCInfo.ini");
	if(!m_IDCInfo.LoadIniFile(szIDCInfoFile))
		return FALSE;

	///////////////////////////////////////////////////////////////////////////////////////////////
	//{
		CRect		sRect;
		CPoint		sPoint(0,0);
		//HTREEITEM	hItem1[3];
		//HTREEITEM	hItem2[3*2];
		//HTREEITEM	hItem3[3*2*2];
		unsigned	uStyle;
		unsigned	uExStyle;
		//int			i,j;

		GetDlgItem(IDC_FRAME)->GetWindowRect(&sRect);
		ClientToScreen(&sPoint);

		sRect.left	 -= sPoint.x;
		sRect.right	 -= sPoint.x;
		sRect.top	 -= sPoint.y;
		sRect.bottom -= sPoint.y;

		uStyle		= TVS_HASBUTTONS|TVS_HASBUTTONS|TVS_HASLINES|TVS_LINESATROOT|TVS_FULLROWSELECT;
		uExStyle	= TVS_EX_ITEMLINES|TVS_EX_ITEMLINES|TVS_EX_ALTERNATECOLOR|TVS_EX_SUBSELECT;
		m_hSelect	= NULL;
		m_iSelCol	= 0;
		
		
		//m_cImages  .Create(IDB_FLAGS,16,8,RGB(0,255,255));
		m_cImages  .Create(IDB_I_W_C,16,8,RGB(255,255,255));
		m_cTreeList.Create(uStyle|WS_CHILD|WS_VISIBLE|WS_BORDER,sRect,this,IDC_TREELIST);

		m_cTreeList.SetImageList(&m_cImages,TVSIL_NORMAL);
		m_cTreeList.InsertColumn(0,"IDC Name",0,100);
		m_cTreeList.InsertColumn(1,"IP");
		m_cTreeList.InsertColumn(2,"Port");
		m_cTreeList.InsertColumn(3,"Status");
		m_cTreeList.SetExtendedStyle(uExStyle);
		m_cTreeList.SetUserDataSize(USER_DATA_SIZE);

		
		// 수정 방법
		uStyle = GetWindowLong(m_cTreeList.m_hWnd,GWL_STYLE);
		uStyle|= TVS_HASBUTTONS | TVS_LINESATROOT | TVS_HASLINES | TVS_SHOWSELALWAYS | TVS_CHECKBOXES | TVS_FULLROWSELECT | TVS_EDITLABELS;
		//uStyle&=~TVS_EDITLABELS;	
		uStyle&=~TVS_LINESATROOT;	

		SetWindowLong(m_cTreeList.m_hWnd,GWL_STYLE,uStyle);

		m_cTreeList.SetExtendedStyle(TVS_EX_MULTISELECT,TVS_EX_MULTISELECT);
		//m_cTreeList.SetExtendedStyle(0,TVS_EX_ALTERNATECOLOR);


		//for(i=0;i<3;i++)
		//{
		//	hItem1[i]=m_cTreeList.InsertItem(pItems1[i],i,i,TVI_ROOT);
		//	m_cTreeList.Expand(hItem1[i],TVE_EXPAND);
		//}

		//for(i=0;i<3*2;i++)
		//{
		//	hItem2[i]=m_cTreeList.InsertItem(pItems2[i],i+3,i+3,hItem1[i/2]);
		//	if(i==0)m_cTreeList.Expand(hItem2[i],TVE_EXPAND);
		//	m_cTreeList.SetItem(hItem2[i],1+(i&1),TVIF_IMAGE|TVIF_TEXT,"Text",i+3,i+3,0,0,0);
		//}

		//for(i=0;i<3*2*2;i++)
		//{
		//	hItem3[i]=m_cTreeList.InsertItem(pItems3[i],TV_NOIMAGE,TV_NOIMAGE,hItem2[i/2]);
		//	m_cTreeList.SetItem(hItem3[i],1+(i&1),TVIF_TEXT,"Text",0,0,0,0,0);
		//}

		m_IDCInfo.Iterate(&m_cTreeList);
	//}
	///////////////////////////////////////////////////////////////////////////////////////////////

	//// for testing
	//{
	//	CXMLReader pp;

	//	pp.Init(&m_cTreeList);

	//	//m_hRoot = m_cTreeList.InsertItem("#document",0,0,TVI_ROOT,TVI_LAST);		

	//	pp.Load("IDCList.xml",m_hRoot);
	//	pp.Exit();
	//}


	int iIndex = -1;
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_MSG_OPTION);
	for(int i = 0; g_strNoticeType[i][0] ; i++) {
		iIndex = pCombo->AddString(g_strNoticeType[i]);
		if(iIndex != CB_ERR)
		{
			pCombo->SetItemData(iIndex,i);
		}
	}
	pCombo->SetCurSel(0);


	// Reservation Information
	//{
		CEdit* pEdit = (CEdit*)GetDlgItem(IDC_TIME_T1);
		pEdit->EnableWindow(FALSE);
	//}

	for(int i=0;i<g_nIDCCount;++i)
	{
		//if(!g_Thread[i].Create(ThreadProc_SendNotice,&g_Thread[i]))
		//	return FALSE;

		//g_Thread[i].SetIDCInfo(&g_infoIDC[i]);
		//g_Thread[i].Run();

		if(!g_Connector[i].Init())
			return FALSE;
	}

	CButton* pButton = (CButton*)GetDlgItem(IDC_NOTICE_STOP);
	pButton->EnableWindow(FALSE);
	pButton = (CButton*)GetDlgItem(IDC_NOTICE_START);
	pButton->EnableWindow(TRUE);

	SetTimer(TIMER_T0,100,NULL);

	return TRUE;  // return TRUE  unless you set the focus to a control
}


void CTool_NoticeDlg::OnDestroy()
{
	CDialog::OnDestroy();

	for(int i=0;i<g_nIDCCount;++i)
	{
		//g_Thread[i].Stop();
		//g_Thread[i].WaitForStop(10000);
		g_Connector[i].Exit();
	}

	KillTimer(TIMER_T0);
	KillTimer(TIMER_T1);
	KillTimer(TIMER_T3);
	KillTimer(TIMER_T1_STEP);
	KillTimer(TIMER_T3_STEP);
}

void CTool_NoticeDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CTool_NoticeDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CTool_NoticeDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CTool_NoticeDlg::OnBnClickedIdcListEdit()
{
	if(!m_hSelect)return;

	m_cTreeList.EditLabel(m_hSelect,m_iSelCol,0);
}



//*****************************************************************************
//*
//*		OnSelChanged
//*
//*****************************************************************************
void CTool_NoticeDlg::OnSelChanged(NMHDR *pNmHdr,LRESULT *pResult)
{
	NM_TREEVIEW *pNmTreeView = (NM_TREEVIEW*)pNmHdr;
	TV_ITEM		 sItem;
	char		 cUserData[256];
	char		 cText[256]="";	
	COLORREF	 uColor;	
	CString		 sCol;
	//int			 i;


	//if(pNmTreeView->itemOld.hItem)						// Update User-Data
	//{
	//	i=GetDlgItemText(IDC_EDIT4,cUserData,sizeof(cUserData))+1;
	//	if(i>USER_DATA_SIZE)i=USER_DATA_SIZE;
	//	cUserData[sizeof(cUserData)-1]=0;
	//	memcpy(m_cTreeList.GetUserData(m_hSelect),cUserData,i);	
	//}


	if(!pNmTreeView->itemNew.hItem)
	{
		m_hSelect	 = NULL;
		m_iSelCol	 = 0;
		m_uSelState	 = 0;
		m_uSelState	 = 0;
		cUserData[0] = 0;   
		sCol		 = "";
	}
	else
	{
		m_hSelect	= pNmTreeView->itemNew.hItem;
		m_iSelCol	= pNmTreeView->itemNew.cChildren;
		m_uSelState	= pNmTreeView->itemNew.state;

		sCol.Format("%i",m_iSelCol);

		sItem.mask		 = TVIF_TEXT|TVIF_HANDLE|TVIF_SUBITEM;
		sItem.pszText	 = cText;
		sItem.cchTextMax = sizeof(cText);
		sItem.hItem		 = m_hSelect;
		sItem.cChildren	 = m_iSelCol;

		m_cTreeList.GetItem(&sItem);


		uColor = m_cTreeList.GetItemBkColor(m_hSelect,m_iSelCol);

		memcpy(cUserData,m_cTreeList.GetUserData(m_hSelect),USER_DATA_SIZE);
		cUserData[sizeof(cUserData)-1]=0;
	}	

	*pResult = 0;
}

//*****************************************************************************
//*
//*		OnItemExpanded
//*
//*****************************************************************************
void CTool_NoticeDlg::OnItemExpanded(NMHDR *pNmHdr,LRESULT *pResult)
{
	NM_TREEVIEW *pNmTreeView = (NM_TREEVIEW*)pNmHdr;

	*pResult = 0;
}

//*****************************************************************************
//*
//*		OnColumnClick
//*
//*****************************************************************************
void CTool_NoticeDlg::OnColumnClick(NMHDR *pNmHdr,LRESULT *pResult)
{
	NMHEADER *pNMHeader = (NMHEADER*)pNmHdr;

	*pResult = 0;
}


//*****************************************************************************
//*
//*		OnBeginLabelEdit
//*
//*****************************************************************************
void CTool_NoticeDlg::OnBeginLabelEdit(NMHDR *pNmHdr,LRESULT *pResult)
{
	NMTVDISPINFO *pHeader = (NMTVDISPINFO*)pNmHdr;


	*pResult = 0;
}

//*****************************************************************************
//*
//*		OnEndLabelEdit
//*
//*****************************************************************************
void CTool_NoticeDlg::OnEndLabelEdit(NMHDR *pNmHdr,LRESULT *pResult)
{
	NMTVDISPINFO   *pHeader = (NMTVDISPINFO*)pNmHdr;

	//if(pHeader->item.mask&TVIF_TEXT)
	//	if(pHeader->item.pszText)
	//	{
	//		SetDlgItemText(IDC_EDIT2,pHeader->item.pszText);
	//	}

	*pResult = 0;

}


//*****************************************************************************
//*
//*		OnReturn
//*
//*****************************************************************************
void CTool_NoticeDlg::OnReturn(NMHDR* pNMHDR, LRESULT* pResult)
{
	m_cTreeList.EditLabel(m_hSelect,m_iSelCol,1);

	*pResult = 0;
}



bool CTool_NoticeDlg::TSList_Load(TCHAR* pszListFile)
{
	if(!pszListFile)
		return false;

	TCHAR* pszSection = "TS_LIST";
	TCHAR szBuf[MAX_PATH];
	TCHAR szEntry[MAX_PATH];

	int nCount = GetPrivateProfileInt(pszSection,"Count",0,pszListFile);
	for(int i=1;i<=nCount;++i)
	{
		_stprintf(szEntry,"%d",i);
		GetPrivateProfileString(pszSection,szEntry,"",szBuf,MAX_PATH,pszListFile);

	}



	return true;
}

bool CTool_NoticeDlg::TSList_Save(TCHAR* pszListFile)
{
	if(!pszListFile)
		return false;

	return true;
}

void CTool_NoticeDlg::OnBnClickedUnselectAll()
{
	m_IDCInfo.CheckAll(&m_cTreeList,FALSE);
}

void CTool_NoticeDlg::OnBnClickedSelectAll()
{
	m_IDCInfo.CheckAll(&m_cTreeList,TRUE);
}

void CTool_NoticeDlg::OnBnClickedReservationImmediately()
{
	UpdateData();
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_TIME_T1);
	pEdit->EnableWindow(FALSE);
}

void CTool_NoticeDlg::OnBnClickedReservationReserved()
{
	UpdateData();
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_TIME_T1);
	pEdit->EnableWindow(TRUE);
}

void CTool_NoticeDlg::OnBnClickedMsgDelete()
{
	int iIndex = m_ctrlMsgList.GetCurSel();
	if(iIndex != LB_ERR)
	{
		m_ctrlMsgList.DeleteString(iIndex);
		if(LB_ERR == m_ctrlMsgList.SetCurSel(iIndex))
		{
			m_ctrlMsgList.SetCurSel(m_ctrlMsgList.GetCount()-1);
		}
	}
}

void CTool_NoticeDlg::OnBnClickedMsgUp()
{
	int iIndex = m_ctrlMsgList.GetCurSel();
	if(iIndex > 0)
	{
		CString str;
		m_ctrlMsgList.GetText(iIndex,str);
		m_ctrlMsgList.DeleteString(iIndex);
		iIndex = m_ctrlMsgList.InsertString(iIndex - 1,str);
		m_ctrlMsgList.SetCurSel(iIndex);
	}
}

void CTool_NoticeDlg::OnBnClickedMsgDown()
{
	int iIndex = m_ctrlMsgList.GetCurSel();
	if(iIndex < m_ctrlMsgList.GetCount() - 1)
	{
		CString str;
		m_ctrlMsgList.GetText(iIndex,str);
		m_ctrlMsgList.DeleteString(iIndex);
		iIndex = m_ctrlMsgList.InsertString(iIndex + 1,str);
		m_ctrlMsgList.SetCurSel(iIndex);
	}
}

void CTool_NoticeDlg::OnBnClickedMsgAdd()
{
	UpdateData();
	m_ctrlMsgList.AddString(m_sMsg);
	m_sMsg.Empty();
	UpdateData(FALSE);
}

void CTool_NoticeDlg::EnableWindow_ReservationType(BOOL bStarted/* = TRUE*/)
{
	CWnd* pWnd = NULL;

 	// Started
	if(bStarted)
	{
		pWnd = GetDlgItem(IDC_NOTICE_STOP);
		pWnd->EnableWindow(TRUE);
		pWnd = GetDlgItem(IDC_NOTICE_START);
		pWnd->EnableWindow(FALSE);
		pWnd = GetDlgItem(IDC_MSG_ADD);
		pWnd->EnableWindow(FALSE);
		pWnd = GetDlgItem(IDC_RESERVATION_IMMEDIATELY);
		pWnd->EnableWindow(FALSE);
		pWnd = GetDlgItem(IDC_RESERVATION_RESERVED);
		pWnd->EnableWindow(FALSE);
		pWnd = GetDlgItem(IDC_TIME_T1);
		pWnd->EnableWindow(FALSE);
	}	
	else
	{
		pWnd = GetDlgItem(IDC_NOTICE_STOP);
		pWnd->EnableWindow(FALSE);
		pWnd = GetDlgItem(IDC_NOTICE_START);
		pWnd->EnableWindow(TRUE);
		pWnd = GetDlgItem(IDC_MSG_ADD);
		pWnd->EnableWindow(TRUE);
		pWnd = GetDlgItem(IDC_RESERVATION_IMMEDIATELY);
		pWnd->EnableWindow(TRUE);
		pWnd = GetDlgItem(IDC_RESERVATION_RESERVED);
		pWnd->EnableWindow(TRUE);
		pWnd = GetDlgItem(IDC_TIME_T1);
		pWnd->EnableWindow(TRUE);
	}
}


//////////////////////////////////////////////////////////////////////////


void CTool_NoticeDlg::OnBnClickedConnectToSelectedIdc()			// CONNECT
{
	HTREEITEM hItem = NULL;
	TCHAR* pszIP;
	//TCHAR* pszPort;
	int iPort = 0;

	int nCount = m_cTreeList.GetCount();

	for(int i=0;i<nCount;++i)
	{
		hItem = g_infoIDC[i].hTreePos;
		if(m_cTreeList.GetCheck(hItem))
		{
			pszIP = g_infoIDC[i].szIP;
			iPort = g_infoIDC[i].iPort;

			if(iPort > 0 && pszIP)
			{
				//g_Thread[i].Connect();
				g_Connector[i].SetServerInfo(pszIP,iPort,hItem);
				g_Connector[i].Connect(pszIP,iPort);
			}
		}
	}
}

void CTool_NoticeDlg::OnBnClickedDisconnectFromSelectedIdc()		//DISCONNECT
{
	HTREEITEM hItem = NULL;

	for(int i=0;i<g_nIDCCount;++i)
	{
		hItem = g_infoIDC[i].hTreePos;
		if(m_cTreeList.GetCheck(hItem))
		{
			m_cTreeList.SetItemText(hItem,"",COLUMN_STATUS);

			//g_Thread[i].Disconnect();
			g_Connector[i].Close();
		}
	}
}

void CTool_NoticeDlg::OnBnClickedGetWorldlist()
{
	HTREEITEM hItem = NULL;

	CPacketComposer packet(TOOL_CS_WORLDLIST);

	for(int i=0;i<g_nIDCCount;++i)
	{
		hItem = g_infoIDC[i].hTreePos;
		if(m_cTreeList.GetCheck(hItem))
		{
			//g_Thread[i].Test_GetWorldList();
			g_Connector[i].SendBufferEx(packet.GetBuffer(),packet.GetLength());
		}
	}
}


void CTool_NoticeDlg::OnEnChangeRepeatwaitCounting()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정하고  마스크에 OR 연산하여 설정된
	// ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출해야만
	// 해당 알림 메시지를 보냅니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
}
