// Page_Map.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Tool_UploadLDT.h"
#include "Page_Map.h"


// CPage_Map 대화 상자입니다.

IMPLEMENT_DYNAMIC(CPage_Map, CPropertyPage)
CPage_Map::CPage_Map()
	: CPropertyPage(CPage_Map::IDD)
	, m_iLDTCount(0)
	, m_iDBCount(0)
{
}

CPage_Map::~CPage_Map()
{
}

void CPage_Map::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MAP_LDT, m_ctrlLDTContents);
	DDX_Text(pDX, IDC_LDT_COUNT, m_iLDTCount);
	DDX_Control(pDX, IDC_MAP_DB, m_ctrlDestination);
	DDX_Text(pDX, IDC_DB_COUNT, m_iDBCount);
}


BEGIN_MESSAGE_MAP(CPage_Map, CPropertyPage)
	ON_BN_CLICKED(IDC_MAP_LOAD_LDT, OnBnClickedMapLoadLdt)
	ON_BN_CLICKED(IDC_MAP_UPLOAD, OnBnClickedMapUpload)
	ON_BN_CLICKED(IDC_MAP_GET_DB, OnBnClickedMapGetDb)
END_MESSAGE_MAP()


// CPage_Map 메시지 처리기입니다.

void CPage_Map::OnBnClickedMapLoadLdt()
{
	CBaseSheet* pParent = (CBaseSheet*)GetParent();

	if(pParent)
	{
		CString strLDT = pParent->GetLDTPath();

		strLDT += _T("Map*.xls");

		TCHAR szBuf[MAX_PATH];
		int nIntex = 0;

		CFileDialog dlg(TRUE,"*.xls",strLDT,0,"*.xls");

		if(IDOK != dlg.DoModal())
		{
			return;
		}

		CWaitCursor wait;

		CString sLDTFile = dlg.GetPathName();

		TCHAR szDSN[MAX_PATH];
		_stprintf(szDSN,"DRIVER={Microsoft Excel Driver (*.xls)};DBQ=%s",sLDTFile.GetBuffer());

		//m_sLDTFilePath = sLDTFile;

		CODBCQuery dbOrigin;

		bool bOK = dbOrigin.DriverConnect(szDSN);
		if(bOK)
		{
			bOK = dbOrigin.ExecuteDirect("select * from [DBCopy$]");
			if(!bOK) return ;

			m_ctrlLDTContents.DeleteAllItems();

			// Clear all header's column
			CHeaderCtrl* pHeaderCtrl = m_ctrlLDTContents.GetHeaderCtrl();
			int nCount = pHeaderCtrl->GetItemCount();
			for (int i=0;i < nCount;i++)
			{
				pHeaderCtrl->DeleteItem(0);
			}

			int iColumn = 0;
			m_ctrlLDTContents.InsertColumn(iColumn++,"#",LVCFMT_LEFT,50);
			m_ctrlLDTContents.InsertColumn(iColumn++,"ItemID",LVCFMT_LEFT,100);
			m_ctrlLDTContents.InsertColumn(iColumn++,"MapID",LVCFMT_LEFT,100);
			m_ctrlLDTContents.InsertColumn(iColumn++,"Name",LVCFMT_LEFT,200);

			int itemID;
			TCHAR szMapID[100];
			TCHAR name[100];

			dbOrigin.InitBindCol();
			dbOrigin.BindCol(itemID);
			dbOrigin.BindCol(szMapID,100);
			dbOrigin.BindCol(name,100);

			int ii = 0;

			while(dbOrigin.Fetch())
			{
				itoa(++ii,szBuf,10);
				nIntex= m_ctrlLDTContents.InsertItem(ii,szBuf,0);
				itoa(itemID,szBuf,10);
				m_ctrlLDTContents.SetItemText(nIntex,1,szBuf);
				m_ctrlLDTContents.SetItemText(nIntex,2,szMapID);
				m_ctrlLDTContents.SetItemText(nIntex,3,name);

				++nIntex;
			}

			dbOrigin.CloseCursor(); 

			dbOrigin.Disconnect();
		}

		m_iLDTCount = m_ctrlLDTContents.GetItemCount();
		UpdateData(FALSE);
	}
}

void CPage_Map::OnBnClickedMapUpload()
{
}

void CPage_Map::OnBnClickedMapGetDb()
{
	TCHAR szBuf[MAX_PATH];
	int nIntex = 0;

	CWaitCursor wait;

	//
	{
		CODBCQuery dbDestination;

		CMakeDSNString sDSN;
		TCHAR szRootPath[MAX_PATH];

		::GetCurrentDir(szRootPath);
		sDSN.LoadConfigure(szRootPath);

		CString sDestinaion = _T("SELECT * FROM MapInfo");

		bool bOK = dbDestination.DriverConnect(sDSN.GetAccountDSN());
		if(bOK)
		{
			bOK = dbDestination.ExecuteDirect(sDestinaion.GetBuffer());
			if(!bOK) return ;

			m_ctrlDestination.DeleteAllItems();

			// Clear all header's column
			CHeaderCtrl* pHeaderCtrl = m_ctrlDestination.GetHeaderCtrl();
			int nCount = pHeaderCtrl->GetItemCount();
			for (int i=0;i < nCount;i++)
			{
				pHeaderCtrl->DeleteItem(0);
			}

			int iColumn = 0;
			m_ctrlDestination.InsertColumn(iColumn++,"#",LVCFMT_LEFT,50);
			m_ctrlDestination.InsertColumn(iColumn++,"ItemID",LVCFMT_LEFT,100);
			m_ctrlDestination.InsertColumn(iColumn++,"MapID",LVCFMT_LEFT,100);
			m_ctrlDestination.InsertColumn(iColumn++,"Name",LVCFMT_LEFT,200);
			m_ctrlDestination.InsertColumn(iColumn++,"Desc",LVCFMT_LEFT,200);

			int itemID;
			TCHAR szMapID[100];
			TCHAR name[100];
			TCHAR Desc[100];

			dbDestination.InitBindCol();
			dbDestination.BindCol(itemID);
			dbDestination.BindCol(szMapID,100);
			dbDestination.BindCol(name,100);
			dbDestination.BindCol(Desc,100);

			int ii = 0;

			while(dbDestination.Fetch())
			{
				itoa(++ii,szBuf,10);
				nIntex= m_ctrlDestination.InsertItem(ii,szBuf,0);
				itoa(itemID,szBuf,10);
				m_ctrlDestination.SetItemText(nIntex,1,szBuf);
				m_ctrlDestination.SetItemText(nIntex,2,szMapID);
				m_ctrlDestination.SetItemText(nIntex,3,name);
				m_ctrlDestination.SetItemText(nIntex,4,Desc);

				++nIntex;
			}

			dbDestination.CloseCursor(); 

			dbDestination.Disconnect();
		}
	}

	m_iDBCount = m_ctrlDestination.GetItemCount();
	UpdateData(FALSE);
}
