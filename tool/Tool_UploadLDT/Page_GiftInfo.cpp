// Page_GiftInfo.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Tool_UploadLDT.h"
#include "Page_GiftInfo.h"
#include ".\page_giftinfo.h"


// CPage_GiftInfo 대화 상자입니다.

IMPLEMENT_DYNAMIC(CPage_GiftInfo, CPropertyPage)
CPage_GiftInfo::CPage_GiftInfo()
	: CPropertyPage(CPage_GiftInfo::IDD)
	, m_iLDTCount(0)
	, m_iDBCount(0)
{
}

CPage_GiftInfo::~CPage_GiftInfo()
{
}

void CPage_GiftInfo::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_GIFTINFO_LDT, m_ctrlLDTContents);
	DDX_Text(pDX, IDC_LDT_COUNT, m_iLDTCount);
	DDX_Control(pDX, IDC_GIFTINFO_DB, m_ctrlDestination);
	DDX_Text(pDX, IDC_DB_COUNT, m_iDBCount);
}


BEGIN_MESSAGE_MAP(CPage_GiftInfo, CPropertyPage)
	ON_BN_CLICKED(IDC_GIFTINFO_LOAD_LDT, OnBnClickedGiftinfoLoadLdt)
	ON_BN_CLICKED(IDC_GIFTINFO_UPLOAD, OnBnClickedGiftinfoUpload)
	ON_BN_CLICKED(IDC_GIFTINFO_GET_DB, OnBnClickedGiftinfoGetDb)
	ON_BN_CLICKED(IDC_GIFTINFO_DELETE_DB, OnBnClickedGiftinfoDeleteDb)
END_MESSAGE_MAP()


// CPage_GiftInfo 메시지 처리기입니다.

void CPage_GiftInfo::OnBnClickedGiftinfoLoadLdt()
{
	CBaseSheet* pParent = (CBaseSheet*)GetParent();

	if(pParent)
	{
		CString strLDT = pParent->GetLDTPath();

		strLDT += _T("GIFT_IN*.xls");

		TCHAR szBuf[MAX_PATH];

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
			m_ctrlLDTContents.InsertColumn(iColumn++,"GiftID",LVCFMT_LEFT,100);
			m_ctrlLDTContents.InsertColumn(iColumn++,"GroupID",LVCFMT_LEFT,50);
			m_ctrlLDTContents.InsertColumn(iColumn++,"Subject",LVCFMT_LEFT,100);
			m_ctrlLDTContents.InsertColumn(iColumn++,"Desc",LVCFMT_LEFT,200);
			m_ctrlLDTContents.InsertColumn(iColumn++,"ItemID",LVCFMT_LEFT,100);
			m_ctrlLDTContents.InsertColumn(iColumn++,"ItemName",LVCFMT_LEFT,100);
			m_ctrlLDTContents.InsertColumn(iColumn++,"ItemRare",LVCFMT_LEFT,100);
			m_ctrlLDTContents.InsertColumn(iColumn++,"ItemCount",LVCFMT_LEFT,100);
			m_ctrlLDTContents.InsertColumn(iColumn++,"Ely",LVCFMT_LEFT,100);

			int iGiftID = 0;
			int iGroupID = 0;
			int iEly = 0;
			int iItemID = 0;
			int iItemRare = 0;
			int iItemCount = 0;

			TCHAR szSubject[100];
			TCHAR szDesc[256];
			TCHAR szItemName[100];


			dbOrigin.InitBindCol();
			dbOrigin.BindCol(iGiftID);
			dbOrigin.BindCol(iGroupID);
			dbOrigin.BindCol(szSubject,100);
			dbOrigin.BindCol(szDesc,256);
			dbOrigin.BindCol(iItemID);
			dbOrigin.BindCol(szItemName,100);
			dbOrigin.BindCol(iItemRare);
			dbOrigin.BindCol(iItemCount);
			dbOrigin.BindCol(iEly);

			int nIndex = 0;

			while(dbOrigin.Fetch())
			{
				iColumn = 1;

				itoa(iGiftID,szBuf,10);
				nIndex= m_ctrlLDTContents.InsertItem(nIndex,szBuf,0);
				if(nIndex != -1)
				{
					itoa(iGroupID,szBuf,10);
					m_ctrlLDTContents.SetItemText(nIndex,iColumn++,szBuf);
					m_ctrlLDTContents.SetItemText(nIndex,iColumn++,szSubject);
					m_ctrlLDTContents.SetItemText(nIndex,iColumn++,szDesc);

					itoa(iItemID,szBuf,10);
					m_ctrlLDTContents.SetItemText(nIndex,iColumn++,szBuf);
					m_ctrlLDTContents.SetItemText(nIndex,iColumn++,szItemName);
					itoa(iItemRare,szBuf,10);
					m_ctrlLDTContents.SetItemText(nIndex,iColumn++,szBuf);
					itoa(iItemCount,szBuf,10);
					m_ctrlLDTContents.SetItemText(nIndex,iColumn++,szBuf);
					itoa(iEly,szBuf,10);
					m_ctrlLDTContents.SetItemText(nIndex,iColumn++,szBuf);

					++nIndex;
				}

				iGroupID = iItemID = iItemRare = iItemCount = iEly = 0;
			}

			dbOrigin.CloseCursor(); 

			dbOrigin.Disconnect();
		}

		m_iLDTCount = m_ctrlLDTContents.GetItemCount();
		UpdateData(FALSE);
	}
}

void CPage_GiftInfo::OnBnClickedGiftinfoUpload()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CPage_GiftInfo::OnBnClickedGiftinfoGetDb()
{
	TCHAR szBuf[MAX_PATH];

	CWaitCursor wait;

	//
	{
		CODBCQuery dbDestination;

		CMakeDSNString sDSN;
		TCHAR szRootPath[MAX_PATH];

		::GetCurrentDir(szRootPath);
		sDSN.LoadConfigure(szRootPath);

		CString sDestinaion = _T("SELECT * FROM GiftInfo");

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
			m_ctrlDestination.InsertColumn(iColumn++,"GiftID",LVCFMT_LEFT,100);
			m_ctrlDestination.InsertColumn(iColumn++,"GroupID",LVCFMT_LEFT,50);
			m_ctrlDestination.InsertColumn(iColumn++,"Subject",LVCFMT_LEFT,100);
			m_ctrlDestination.InsertColumn(iColumn++,"Desc",LVCFMT_LEFT,200);
			m_ctrlDestination.InsertColumn(iColumn++,"ItemID",LVCFMT_LEFT,100);
			m_ctrlDestination.InsertColumn(iColumn++,"ItemName",LVCFMT_LEFT,100);
			m_ctrlDestination.InsertColumn(iColumn++,"ItemRare",LVCFMT_LEFT,100);
			m_ctrlDestination.InsertColumn(iColumn++,"ItemCount",LVCFMT_LEFT,100);
			m_ctrlDestination.InsertColumn(iColumn++,"Ely",LVCFMT_LEFT,100);

			int iGiftID = 0;
			int iGroupID = 0;
			int iEly = 0;
			int iItemID = 0;
			int iItemRare = 0;
			int iItemCount = 0;

			TCHAR szSubject[100];
			TCHAR szDesc[256];
			TCHAR szItemName[100];


			dbDestination.InitBindCol();
			dbDestination.BindCol(iGiftID);
			dbDestination.BindCol(iGroupID);
			dbDestination.BindCol(szSubject,100);
			dbDestination.BindCol(szDesc,256);
			dbDestination.BindCol(iItemID);
			dbDestination.BindCol(szItemName,100);
			dbDestination.BindCol(iItemRare);
			dbDestination.BindCol(iItemCount);
			dbDestination.BindCol(iEly);

			int nIndex = 0;

			while(dbDestination.Fetch())
			{
				iColumn = 1;

				itoa(iGiftID,szBuf,10);
				nIndex= m_ctrlDestination.InsertItem(nIndex,szBuf,0);
				if(nIndex != -1)
				{
					itoa(iGroupID,szBuf,10);
					m_ctrlDestination.SetItemText(nIndex,iColumn++,szBuf);
					m_ctrlDestination.SetItemText(nIndex,iColumn++,szSubject);
					m_ctrlDestination.SetItemText(nIndex,iColumn++,szDesc);

					itoa(iItemID,szBuf,10);
					m_ctrlDestination.SetItemText(nIndex,iColumn++,szBuf);
					m_ctrlDestination.SetItemText(nIndex,iColumn++,szItemName);
					itoa(iItemRare,szBuf,10);
					m_ctrlDestination.SetItemText(nIndex,iColumn++,szBuf);
					itoa(iItemCount,szBuf,10);
					m_ctrlDestination.SetItemText(nIndex,iColumn++,szBuf);
					itoa(iEly,szBuf,10);
					m_ctrlDestination.SetItemText(nIndex,iColumn++,szBuf);

					++nIndex;
				}

				iGroupID = iItemID = iItemRare = iItemCount = iEly = 0;
			}
			dbDestination.CloseCursor(); 

			dbDestination.Disconnect();
		}
	}

	m_iDBCount = m_ctrlDestination.GetItemCount();
	UpdateData(FALSE);
}

void CPage_GiftInfo::OnBnClickedGiftinfoDeleteDb()
{
	m_ctrlLDTContents.DeleteAllItems();
	CHeaderCtrl* pHeaderCtrl = m_ctrlLDTContents.GetHeaderCtrl();
	int nCount = pHeaderCtrl->GetItemCount();
	for (int i=0;i < nCount;i++)
	{
		pHeaderCtrl->DeleteItem(0);
	}

	m_ctrlDestination.DeleteAllItems();
	pHeaderCtrl = m_ctrlDestination.GetHeaderCtrl();
	nCount = pHeaderCtrl->GetItemCount();
	for (i=0;i < nCount;i++)
	{
		pHeaderCtrl->DeleteItem(0);
	}

	//m_sLDTFilePath.Empty();
	//sDestinaion.Empty();

	m_iLDTCount= m_ctrlLDTContents.GetItemCount();
	m_iDBCount = m_ctrlDestination.GetItemCount();
	UpdateData(FALSE);
}
