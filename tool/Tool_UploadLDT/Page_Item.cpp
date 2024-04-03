// Page_Item.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Tool_UploadLDT.h"
#include "Page_Item.h"

// CPage_Item 대화 상자입니다.

IMPLEMENT_DYNAMIC(CPage_Item, CPropertyPage)
CPage_Item::CPage_Item()
	: CPropertyPage(CPage_Item::IDD)
	, m_iLDTCount(0)
	, m_iDBCount(0)
{
}

CPage_Item::~CPage_Item()
{
}

void CPage_Item::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ITEMCASH_LDT, m_ctrlLDTContents);
	DDX_Text(pDX, IDC_LDT_COUNT, m_iLDTCount);
	DDX_Control(pDX, IDC_ITEMCASH_DB, m_ctrlDestination);
	DDX_Text(pDX, IDC_DB_COUNT, m_iDBCount);
}


BEGIN_MESSAGE_MAP(CPage_Item, CPropertyPage)
	ON_BN_CLICKED(IDC_ITEMCASH_UPLOAD, OnBnClickedItemcashUpload)
	ON_BN_CLICKED(IDC_ITEMCASH_LOAD_LDT, OnBnClickedItemcashLoadLdt)
	ON_BN_CLICKED(IDC_ITEMCASH_GET_DB, OnBnClickedItemcashGetDb)
	ON_BN_CLICKED(IDC_ITEMCASH_DELETE_DB, OnBnClickedItemcashDeleteDb)
END_MESSAGE_MAP()


// CPage_Item 메시지 처리기입니다.

void CPage_Item::OnBnClickedItemcashUpload()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CPage_Item::OnBnClickedItemcashLoadLdt()
{
	CBaseSheet* pParent = (CBaseSheet*)GetParent();

	if(pParent)
	{
		CString strLDT = pParent->GetLDTPath();

		strLDT += _T("ITEM*.xls");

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
			//bOK = dbOrigin.ExecuteDirect("select [Item ID#],[이름],[설명],[게임 가격],[캐쉬 가격],[캐쉬냐, 아니냐],[타입],[서브 타입],[카테고리 구분] from [DBCopy$]");
			bOK = dbOrigin.ExecuteDirect("select [Item ID#],[_Name],[_Description],[_GamePrice],[_CashPrice],[_CashCheck],[_Type],[_SubType],[_Category] from [DBCopy$]");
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
			int itemID;
			TCHAR Name[51],Desc[101],Type[21],SubType[21];
			int iPrice,iCashPrice;
			TCHAR szIsCashItem[10];
			int iCategory;


			m_ctrlLDTContents.InsertColumn(iColumn++,"#",LVCFMT_LEFT,50);
			m_ctrlLDTContents.InsertColumn(iColumn++,"ItemID",LVCFMT_LEFT,100);
			m_ctrlLDTContents.InsertColumn(iColumn++,"Name",LVCFMT_LEFT,100);
			m_ctrlLDTContents.InsertColumn(iColumn++,"Desc",LVCFMT_LEFT,100);
			m_ctrlLDTContents.InsertColumn(iColumn++,"Price",LVCFMT_LEFT,100);
			m_ctrlLDTContents.InsertColumn(iColumn++,"CashPrice",LVCFMT_LEFT,100);
			m_ctrlLDTContents.InsertColumn(iColumn++,"IsCashItem",LVCFMT_LEFT,50);
			m_ctrlLDTContents.InsertColumn(iColumn++,"Type",LVCFMT_LEFT,50);
			m_ctrlLDTContents.InsertColumn(iColumn++,"SubType",LVCFMT_LEFT,50);
			m_ctrlLDTContents.InsertColumn(iColumn++,"Category",LVCFMT_LEFT,50);

			iColumn = 2;

			dbOrigin.InitBindCol();
			dbOrigin.BindCol(itemID);						// ItemID
			dbOrigin.BindCol(Name,50);						// 이름				2
			dbOrigin.BindCol(Desc,100);						// 설명				3
			dbOrigin.BindCol(iPrice);						// 게임 가격		
			dbOrigin.BindCol(iCashPrice);					// 캐쉬 가격		
			dbOrigin.BindCol(szIsCashItem,10);				// 캐쉬 아이템 여부	
			dbOrigin.BindCol(Type,20);						// 타입				4
			dbOrigin.BindCol(SubType,20);					// 서브 타입		5
			dbOrigin.BindCol(iCategory);					// 카테고리 구분	

			int ii = 0;

			itemID = iPrice = iCashPrice = iCategory = 0;
			ZeroMemory(Name,sizeof(Name));
			ZeroMemory(Desc,sizeof(Desc));
			ZeroMemory(Type,sizeof(Type));
			ZeroMemory(SubType,sizeof(SubType));

			while(dbOrigin.Fetch())
			{
				itoa(++ii,szBuf,10);
				nIntex= m_ctrlLDTContents.InsertItem(ii,szBuf,0);

				iColumn = 1;

				// ItemID, ItemName, Desc, Price, CashPrice
				itoa(itemID,szBuf,10);
				m_ctrlLDTContents.SetItemText(nIntex,iColumn++,szBuf);
				m_ctrlLDTContents.SetItemText(nIntex,iColumn++,Name);
				m_ctrlLDTContents.SetItemText(nIntex,iColumn++,Desc);
				itoa(iPrice,szBuf,10);
				m_ctrlLDTContents.SetItemText(nIntex,iColumn++,szBuf);
				itoa(iCashPrice,szBuf,10);
				m_ctrlLDTContents.SetItemText(nIntex,iColumn++,szBuf);

				m_ctrlLDTContents.SetItemText(nIntex,iColumn++,szIsCashItem);

				m_ctrlLDTContents.SetItemText(nIntex,iColumn++,Type);
				m_ctrlLDTContents.SetItemText(nIntex,iColumn++,SubType);
				itoa(iCategory,szBuf,10);
				m_ctrlLDTContents.SetItemText(nIntex,iColumn++,szBuf);

				itemID = iPrice = iCashPrice = iCategory = 0;

				ZeroMemory(Name,sizeof(Name));
				ZeroMemory(Desc,sizeof(Desc));
				ZeroMemory(Type,sizeof(Type));
				ZeroMemory(SubType,sizeof(SubType));


				++nIntex;
			}

			dbOrigin.CloseCursor(); 
		}

		m_iLDTCount = m_ctrlLDTContents.GetItemCount();
		UpdateData(FALSE);

	}
}

void CPage_Item::OnBnClickedItemcashGetDb()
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

		CString sDestinaion = _T("SELECT * FROM ItemInfo");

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
			m_ctrlDestination.InsertColumn(iColumn++,"Name",LVCFMT_LEFT,100);
			m_ctrlDestination.InsertColumn(iColumn++,"Desc",LVCFMT_LEFT,200);
			m_ctrlDestination.InsertColumn(iColumn++,"Price",LVCFMT_LEFT,100);
			m_ctrlDestination.InsertColumn(iColumn++,"CashPrice",LVCFMT_LEFT,100);
			m_ctrlDestination.InsertColumn(iColumn++,"IsCashItem",LVCFMT_LEFT,50);
			m_ctrlDestination.InsertColumn(iColumn++,"Type",LVCFMT_LEFT,50);
			m_ctrlDestination.InsertColumn(iColumn++,"SubType",LVCFMT_LEFT,50);
			m_ctrlDestination.InsertColumn(iColumn++,"Category",LVCFMT_LEFT,50);

			int itemID;
			TCHAR Name[51],Desc[101],Type[21],SubType[21];
			int iPrice,iCashPrice,iCategory;
			int iIsCashItem = 0;

			dbDestination.InitBindCol();
			dbDestination.BindCol(itemID);
			dbDestination.BindCol(Name,50);
			dbDestination.BindCol(Desc,100);
			dbDestination.BindCol(iPrice);
			dbDestination.BindCol(iCashPrice);
			dbDestination.BindCol(iIsCashItem);
			dbDestination.BindCol(Type,20);
			dbDestination.BindCol(SubType,20);
			dbDestination.BindCol(iCategory);

			int ii = 0;

			itemID = iPrice = iCashPrice = iIsCashItem = iCategory = 0;

			ZeroMemory(Name,sizeof(Name));
			ZeroMemory(Desc,sizeof(Desc));
			ZeroMemory(Type,sizeof(Type));
			ZeroMemory(SubType,sizeof(SubType));

			while(dbDestination.Fetch())
			{
				iColumn = 1;

				itoa(++ii,szBuf,10);
				nIntex= m_ctrlDestination.InsertItem(ii,szBuf,0);
				itoa(itemID,szBuf,10);
				m_ctrlDestination.SetItemText(nIntex,iColumn++,szBuf);
				m_ctrlDestination.SetItemText(nIntex,iColumn++,Name);
				m_ctrlDestination.SetItemText(nIntex,iColumn++,Desc);
				itoa(iPrice,szBuf,10);
				m_ctrlDestination.SetItemText(nIntex,iColumn++,szBuf);
				itoa(iCashPrice,szBuf,10);
				m_ctrlDestination.SetItemText(nIntex,iColumn++,szBuf);
				itoa(iIsCashItem,szBuf,10);
				m_ctrlDestination.SetItemText(nIntex,iColumn++,szBuf);

				m_ctrlDestination.SetItemText(nIntex,iColumn++,Type);
				m_ctrlDestination.SetItemText(nIntex,iColumn++,SubType);
				itoa(iCategory,szBuf,10);
				m_ctrlDestination.SetItemText(nIntex,iColumn++,szBuf);

				itemID = iPrice = iCashPrice = iIsCashItem = iCategory = 0;

				ZeroMemory(Name,sizeof(Name));
				ZeroMemory(Desc,sizeof(Desc));
				ZeroMemory(Type,sizeof(Type));
				ZeroMemory(SubType,sizeof(SubType));

				++nIntex;
			}

			dbDestination.CloseCursor(); 

			dbDestination.Disconnect();
		}
	}

	m_iDBCount = m_ctrlDestination.GetItemCount();
	UpdateData(FALSE);
}

void CPage_Item::OnBnClickedItemcashDeleteDb()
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
