// Tool_UpdateItemAndMapInfoView.cpp : CTool_UpdateItemAndMapInfoView 클래스의 구현
//

#include "stdafx.h"
#include "Tool_UpdateItemAndMapInfo.h"

#include "Tool_UpdateItemAndMapInfoDoc.h"
#include "Tool_UpdateItemAndMapInfoView.h"

#include "Util.h"
#include "../Common/MakeDSNString.h"


// type_name,type_id
CMapStringToPtr  g_Type(20);
// subType_name,(type,subtype)
CMapStringToPtr  g_SubType(20);
// posID_name,(type,posID)
CMapStringToPtr  g_PosID(20);

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CTool_UpdateItemAndMapInfoView

IMPLEMENT_DYNCREATE(CTool_UpdateItemAndMapInfoView, CFormView)

BEGIN_MESSAGE_MAP(CTool_UpdateItemAndMapInfoView, CFormView)
	ON_BN_CLICKED(IDC_LDT_GET_MAPINFO, OnBnClickedLdtGetMapinfo)
	ON_BN_CLICKED(IDC_LDT_GET_ITEMINFO, OnBnClickedLdtGetIteminfo)
	ON_BN_CLICKED(IDC_DB_CLEARALL, OnBnClickedDbClearall)
	ON_BN_CLICKED(IDC_GET_DB_ITEMINFO, OnBnClickedGetDbIteminfo)
	ON_BN_CLICKED(IDC_GET_DB_MAPINFO, OnBnClickedGetDbMapinfo)
	ON_BN_CLICKED(IDC_UPDATE_LDT_2_DB, OnBnClickedUpdateLdt2Db)
	ON_BN_CLICKED(IDC_MAPINFO_DELETEALL, OnBnClickedMapinfoDeleteall)
	ON_BN_CLICKED(IDC_ITEMINFO_DELETEALL, OnBnClickedIteminfoDeleteall)
	ON_STN_CLICKED(IDC_DBSERVER_INFO, OnStnClickedDbserverInfo)
	ON_BN_CLICKED(IDC_LDT_GET_GIFTINFO, OnBnClickedLdtGetGiftinfo)
	ON_BN_CLICKED(IDC_GET_DB_GIFTINFO, OnBnClickedGetDbGiftinfo)
	ON_BN_CLICKED(IDC_GIFTINFO_DELETEALL, OnBnClickedGiftinfoDeleteall)
	ON_BN_CLICKED(IDC_TARGET_ITEM, OnBnClickedTargetItem)
END_MESSAGE_MAP()

// CTool_UpdateItemAndMapInfoView 생성/소멸

CTool_UpdateItemAndMapInfoView::CTool_UpdateItemAndMapInfoView()
	: CFormView(CTool_UpdateItemAndMapInfoView::IDD)
	, m_sLDTFilePath(_T(""))
	, m_sDestinaion(_T(""))
	, m_iLDTCount(0)
	, m_iDBCount(0)
	, m_IsTargetMapInfo(FALSE)
	, m_sDBServerInfo(_T(""))
{
	m_sLDTFolder = _T("\\\\belos\\FileServerShare\\998_LDT\\");
	m_iQueryType = QUERY_NONE;
}

CTool_UpdateItemAndMapInfoView::~CTool_UpdateItemAndMapInfoView()
{
}

void CTool_UpdateItemAndMapInfoView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_LDT_FILEPATH, m_sLDTFilePath);
	DDX_Text(pDX, IDC_DB_DSN, m_sDestinaion);
	DDX_Control(pDX, IDC_LDT_CONTENTS, m_ctrlLDTContents);
	DDX_Control(pDX, IDC_DB_CONTENTS, m_ctrlDestination);
	DDX_Text(pDX, IDC_LDT_COUNT, m_iLDTCount);
	DDX_Text(pDX, IDC_DB_COUNT, m_iDBCount);
	DDX_Radio(pDX, IDC_TARGET_ITEM, m_IsTargetMapInfo);
	DDX_Text(pDX, IDC_DBSERVER_INFO, m_sDBServerInfo);
}

BOOL CTool_UpdateItemAndMapInfoView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: CREATESTRUCT cs를 수정하여 여기에서
	// Window 클래스 또는 스타일을 수정합니다.

	return CFormView::PreCreateWindow(cs);
}

#include "CODBCQuery.h"
#include ".\tool_updateitemandmapinfoview.h"

void CTool_UpdateItemAndMapInfoView::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	GetParentFrame()->RecalcLayout();
	ResizeParentToFit();

	m_sLDTFilePath = m_sLDTFolder;

	m_iLDTCount = m_iDBCount = 0;

	//CButton* pButton = (CButton*)GetDlgItem(IDC_UPDATE_LDT_2_DB);
	//if(pButton) pButton->EnableWindow(FALSE);

	//pButton = (CButton*)GetDlgItem(IDC_GET_DB_ITEMINFO);
	//if(pButton) pButton->EnableWindow(FALSE);

	// Type,SubType,PosID
	//{
		g_Type.SetAt("NULL",(LPVOID)0);
		g_Type.SetAt("장비",(LPVOID)1);
		g_Type.SetAt("소비",(LPVOID)2);
		g_Type.SetAt("기타",(LPVOID)3);
		g_Type.SetAt("이벤트",(LPVOID)4);
		g_Type.SetAt("펫",(LPVOID)5);
		g_Type.SetAt("하우징",(LPVOID)6);


		//int iValue = -1;
		//if(g_Type.Lookup("5",(void*&)iValue))
		//{
		//	DebugPrint("%d\n",iValue);
		//}
		//if(g_Type.Lookup("1",(void*&)iValue))
		//{
		//	DebugPrint("%d\n",iValue);
		//}

		// subType_name,(type,subtype)  :  
		g_SubType.SetAt("null",(LPVOID)MAKELONG(0,0));		//MAKELONG(LOW,HIGH)
		g_SubType.SetAt("전투",(LPVOID)MAKELONG(1,1)); 
		g_SubType.SetAt("패션",(LPVOID)MAKELONG(1,2)); 
		g_SubType.SetAt("일반",(LPVOID)MAKELONG(2,1)); 
		g_SubType.SetAt("외치기",(LPVOID)MAKELONG(2,2)); 
		g_SubType.SetAt("디폴트",(LPVOID)MAKELONG(2,3)); 
		g_SubType.SetAt("인챈트",(LPVOID)MAKELONG(3,1)); 
		g_SubType.SetAt("퀘스트",(LPVOID)MAKELONG(4,1)); 
		g_SubType.SetAt("갬블",(LPVOID)MAKELONG(4,2)); 
		g_SubType.SetAt("펫장비",(LPVOID)MAKELONG(5,1)); 
		g_SubType.SetAt("펫소비",(LPVOID)MAKELONG(5,2)); 


		// posID_name,(type,posID)
		g_PosID.SetAt("null",(LPVOID)MAKELONG(0,0));

		g_PosID.SetAt("머리장식",(LPVOID)MAKELONG(1,1));
		g_PosID.SetAt("안경",(LPVOID)MAKELONG(1,2));
		g_PosID.SetAt("귀걸이",(LPVOID)MAKELONG(1,3));
		g_PosID.SetAt("상의",(LPVOID)MAKELONG(1,4));
		g_PosID.SetAt("하의",(LPVOID)MAKELONG(1,5));
		g_PosID.SetAt("망토",(LPVOID)MAKELONG(1,6));
		g_PosID.SetAt("장갑",(LPVOID)MAKELONG(1,7));
		g_PosID.SetAt("신발",(LPVOID)MAKELONG(1,8));
		g_PosID.SetAt("스타킹",(LPVOID)MAKELONG(1,9));
		g_PosID.SetAt("얼굴장식",(LPVOID)MAKELONG(1,10));
		g_PosID.SetAt("정령석",(LPVOID)MAKELONG(1,11));
		g_PosID.SetAt("반지",(LPVOID)MAKELONG(1,12));
		g_PosID.SetAt("한손무기",(LPVOID)MAKELONG(1,13));
		g_PosID.SetAt("양손무기",(LPVOID)MAKELONG(1,13));
		g_PosID.SetAt("방패",(LPVOID)MAKELONG(1,14));

		g_PosID.SetAt("한벌옷",(LPVOID)MAKELONG(1,4));

		g_PosID.SetAt("속옷상의",(LPVOID)MAKELONG(2,1));
		g_PosID.SetAt("속옷하의",(LPVOID)MAKELONG(2,2));
		g_PosID.SetAt("머리카락",(LPVOID)MAKELONG(2,3));
		g_PosID.SetAt("얼굴표정",(LPVOID)MAKELONG(2,4));
		g_PosID.SetAt("피부색",(LPVOID)MAKELONG(2,5));
		g_PosID.SetAt("펫",(LPVOID)MAKELONG(5,1));
	//}

}


// CTool_UpdateItemAndMapInfoView 진단

#ifdef _DEBUG
void CTool_UpdateItemAndMapInfoView::AssertValid() const
{
	CFormView::AssertValid();
}

void CTool_UpdateItemAndMapInfoView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}

CTool_UpdateItemAndMapInfoDoc* CTool_UpdateItemAndMapInfoView::GetDocument() const // 디버그되지 않은 버전은 인라인으로 지정됩니다.
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CTool_UpdateItemAndMapInfoDoc)));
	return (CTool_UpdateItemAndMapInfoDoc*)m_pDocument;
}
#endif //_DEBUG


// CTool_UpdateItemAndMapInfoView 메시지 처리기

void CTool_UpdateItemAndMapInfoView::OnBnClickedLdtGetMapinfo()
{
	TCHAR szBuf[MAX_PATH];
	int nIntex = 0;

	CFileDialog dlg(TRUE,"*.xls","\\\\belos\\FileServerShare\\998_LDT\\Map*.xls",0,"*.xls");

	if(IDOK != dlg.DoModal())
	{
		return;
	}

	CWaitCursor wait;

	CString sLDTFile = dlg.GetPathName();

	TCHAR szDSN[MAX_PATH];
	_stprintf(szDSN,"DRIVER={Microsoft Excel Driver (*.xls)};DBQ=%s",sLDTFile.GetBuffer());

	m_sLDTFilePath = sLDTFile;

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
			m_ctrlLDTContents.DeleteColumn(0);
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
			if(_tcslen(szMapID) < 1)
				continue;

			itoa(++ii,szBuf,10);
			
			nIntex= m_ctrlLDTContents.InsertItem(ii,szBuf,0);
			itoa(itemID,szBuf,10);
			m_ctrlLDTContents.SetItemText(nIntex,1,szBuf);
			m_ctrlLDTContents.SetItemText(nIntex,2,szMapID);
			m_ctrlLDTContents.SetItemText(nIntex,3,name);

			++nIntex;

			ZeroMemory(szMapID,sizeof(szMapID));
			ZeroMemory(name,sizeof(name));
		}

		dbOrigin.CloseCursor(); 

		dbOrigin.Disconnect();
	}

	m_iLDTCount = m_ctrlLDTContents.GetItemCount();
	m_IsTargetMapInfo = 1;

	UpdateData(FALSE);
}

void CTool_UpdateItemAndMapInfoView::OnBnClickedLdtGetIteminfo()
{
	TCHAR szBuf[MAX_PATH];
	int nIntex = 0;

	m_iQueryType = QUERY_ITEMINFO;

	CFileDialog dlg(TRUE,"*.xls","\\\\belos\\FileServerShare\\998_LDT\\ITEM*.xls",0,"*.xls");

	if(IDOK != dlg.DoModal())
	{
		return;
	}

	CWaitCursor wait;

	CString sLDTFile = dlg.GetPathName();
	TCHAR szDSN[MAX_PATH];
	_stprintf(szDSN,"DRIVER={Microsoft Excel Driver (*.xls)};DBQ=%s",sLDTFile.GetBuffer());

	m_sLDTFilePath = sLDTFile;

	CODBCQuery dbOrigin;

	bool bOK = dbOrigin.DriverConnect(szDSN);
	if(bOK)
	{
		//bOK = dbOrigin.ExecuteDirect("select [Item ID#],[이름],[설명],[게임 가격],[캐쉬 가격],[캐쉬냐, 아니냐],[타입],[서브 타입],[장착위치1] from [DBCopy$]");
		bOK = dbOrigin.ExecuteDirect("select [Item ID#],[_Name],[_Description],[_GamePrice],[_CashPrice],[_CashCheck],[_Type],[_SubType],[_PosID1] from [DBCopy$]");
		if(!bOK) return ;

		m_ctrlLDTContents.DeleteAllItems();

		// Clear all header's column
		CHeaderCtrl* pHeaderCtrl = m_ctrlLDTContents.GetHeaderCtrl();
		int nCount = pHeaderCtrl->GetItemCount();
		for (int i=0;i < nCount;i++)
		{
			m_ctrlLDTContents.DeleteColumn(0);
		}

		int iColumn = 0;
		int itemID;
		TCHAR Name[51],Desc[101],Type[21],SubType[21];
		int iPrice,iCashPrice;
		TCHAR szIsCashItem[10];
		TCHAR szPosID[50];


		m_ctrlLDTContents.InsertColumn(iColumn++,"#",LVCFMT_LEFT,50);
		m_ctrlLDTContents.InsertColumn(iColumn++,"ItemID",LVCFMT_LEFT,100);
		m_ctrlLDTContents.InsertColumn(iColumn++,"Name",LVCFMT_LEFT,100);
		m_ctrlLDTContents.InsertColumn(iColumn++,"Desc",LVCFMT_LEFT,100);
		m_ctrlLDTContents.InsertColumn(iColumn++,"Price",LVCFMT_LEFT,100);
		m_ctrlLDTContents.InsertColumn(iColumn++,"CashPrice",LVCFMT_LEFT,100);
		m_ctrlLDTContents.InsertColumn(iColumn++,"IsCashItem",LVCFMT_LEFT,50);
		m_ctrlLDTContents.InsertColumn(iColumn++,"Type",LVCFMT_LEFT,50);
		m_ctrlLDTContents.InsertColumn(iColumn++,"SubType",LVCFMT_LEFT,50);
		m_ctrlLDTContents.InsertColumn(iColumn++,"PosID",LVCFMT_LEFT,50);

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
		dbOrigin.BindCol(szPosID,50);					// 장착 위치1

		int ii = 0;

		itemID = iPrice = iCashPrice = 0;
		ZeroMemory(Name,sizeof(Name));
		ZeroMemory(Desc,sizeof(Desc));
		ZeroMemory(Type,sizeof(Type));
		ZeroMemory(SubType,sizeof(SubType));
		ZeroMemory(szPosID,sizeof(szPosID));

		int iValue = -1;
		int iType = -1;
		int iSubType = -1;
		int iPosID = -1;

		while(dbOrigin.Fetch())
		{
			if(_tcslen(Name) < 1)
				continue;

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

			iType = -1;
			if(g_Type.Lookup(Type,(void*&)iType))
			{
				itoa(iType,Type,10);
			}
			else
			{
				_stprintf(szBuf,"[%s] Type(%d) : Invalid Type\n",Name,iType);
				DebugPrint(szBuf);
			}
			m_ctrlLDTContents.SetItemText(nIntex,iColumn++,Type);

			iValue = 0;
			if(g_SubType.Lookup(SubType,(void*&)iValue))
			{
				if(strcmp(szPosID,"null") != 0)
				{
					if(iType != LOWORD(iValue))							//MAKELONG(LOW,HIGH) : g_SubType(Type,SubType)
					{
						_stprintf(szBuf,"[%s] SubType : iType(%d) != HIWORD(iValue)(%d)\n",Name,iType,LOWORD(iValue));
						DebugPrint(szBuf);
					}
				}
				iSubType = HIWORD(iValue);
				itoa(iSubType,SubType,10);
			}
			else
			{
				DebugPrint("SubType.Lookup() failed : %s,%s\n",Name,SubType);
			}
			m_ctrlLDTContents.SetItemText(nIntex,iColumn++,SubType);

			iValue = 0;
			if(g_PosID.Lookup(szPosID,(void*&)iValue))
			{
				if(strcmp(szPosID,"null") != 0)
				{
					if(iType != LOWORD(iValue))
					{
						_stprintf(szBuf,"[%s] PosID : iType(%d) != HIWORD(iValue)(%d)\n",Name,iType,LOWORD(iValue));
						DebugPrint(szBuf);
					}
				}
				iPosID = HIWORD(iValue);
				itoa(iPosID,szPosID,10);
			}
			else
			{
				DebugPrint("PosID.Lookup() failed : %s,%s\n",Name,szPosID);
			}
			m_ctrlLDTContents.SetItemText(nIntex,iColumn++,szPosID);

			itemID = iPrice = iCashPrice = 0;

			ZeroMemory(Name,sizeof(Name));
			ZeroMemory(Desc,sizeof(Desc));
			ZeroMemory(Type,sizeof(Type));
			ZeroMemory(SubType,sizeof(SubType));
			ZeroMemory(szPosID,sizeof(szPosID));

			++nIntex;
		}

		dbOrigin.CloseCursor(); 
	}

	m_iLDTCount = m_ctrlLDTContents.GetItemCount();
	m_iLDTCount = m_ctrlLDTContents.GetItemCount();
	m_IsTargetMapInfo = 0;

	UpdateData(FALSE);
}


void CTool_UpdateItemAndMapInfoView::OnBnClickedLdtGetGiftinfo()
{
	TCHAR szBuf[MAX_PATH];

	CFileDialog dlg(TRUE,"*.xls","\\\\belos\\FileServerShare\\998_LDT\\GIFT_IN*.xls",0,"*.xls");

	if(IDOK != dlg.DoModal())
	{
		return;
	}

	CWaitCursor wait;

	CString sLDTFile = dlg.GetPathName();

	TCHAR szDSN[MAX_PATH];
	_stprintf(szDSN,"DRIVER={Microsoft Excel Driver (*.xls)};DBQ=%s",sLDTFile.GetBuffer());

	m_sLDTFilePath = sLDTFile;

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
			m_ctrlLDTContents.DeleteColumn(0);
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
			if(iGiftID < 1)
				continue;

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

			ZeroMemory(szSubject,sizeof(szSubject));
			ZeroMemory(szDesc,sizeof(szDesc));
			ZeroMemory(szItemName,sizeof(szItemName));
		}

		dbOrigin.CloseCursor(); 

		dbOrigin.Disconnect();
	}

	m_iLDTCount = m_ctrlLDTContents.GetItemCount();
	m_IsTargetMapInfo = 2;

	UpdateData(FALSE);
}


void CTool_UpdateItemAndMapInfoView::OnBnClickedDbClearall()
{
	m_iQueryType = QUERY_NONE;

	m_ctrlLDTContents.DeleteAllItems();
	CHeaderCtrl* pHeaderCtrl = m_ctrlLDTContents.GetHeaderCtrl();
	int nCount = pHeaderCtrl->GetItemCount();
	for (int i=0;i < nCount;i++)
	{
		m_ctrlLDTContents.DeleteColumn(0);
	}

	m_ctrlDestination.DeleteAllItems();
	pHeaderCtrl = m_ctrlDestination.GetHeaderCtrl();
	nCount = pHeaderCtrl->GetItemCount();
	for (i=0;i < nCount;i++)
	{
		m_ctrlDestination.DeleteColumn(0);
	}

	m_sLDTFilePath.Empty();
	m_sDestinaion.Empty();

	m_iLDTCount= m_ctrlLDTContents.GetItemCount();
	m_iDBCount = m_ctrlDestination.GetItemCount();
	UpdateData(FALSE);
}

// SELECT * FROM ItemInfo
void CTool_UpdateItemAndMapInfoView::OnBnClickedGetDbIteminfo()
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

		m_sDestinaion = _T("SELECT * FROM ItemInfo");

		bool bOK = dbDestination.DriverConnect(sDSN.GetAccountDSN());
		if(bOK)
		{
			bOK = dbDestination.ExecuteDirect(m_sDestinaion.GetBuffer());
			if(!bOK) return ;

			m_ctrlDestination.DeleteAllItems();

			// Clear all header's column
			CHeaderCtrl* pHeaderCtrl = m_ctrlDestination.GetHeaderCtrl();
			int nCount = pHeaderCtrl->GetItemCount();
			for (int i=0;i < nCount;i++)
			{
				m_ctrlDestination.DeleteColumn(0);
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
			m_ctrlDestination.InsertColumn(iColumn++,"PosID",LVCFMT_LEFT,50);

			int itemID;
			TCHAR Name[51],Desc[101],Type[21],SubType[21],szPosID[50];
			int iPrice,iCashPrice;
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
			dbDestination.BindCol(szPosID,50);

			int ii = 0;

			itemID = iPrice = iCashPrice = iIsCashItem = 0;

			ZeroMemory(Name,sizeof(Name));
			ZeroMemory(Desc,sizeof(Desc));
			ZeroMemory(Type,sizeof(Type));
			ZeroMemory(SubType,sizeof(SubType));
			ZeroMemory(szPosID,sizeof(szPosID));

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
				m_ctrlDestination.SetItemText(nIntex,iColumn++,szPosID);

				itemID = iPrice = iCashPrice = iIsCashItem = 0;

				ZeroMemory(Name,sizeof(Name));
				ZeroMemory(Desc,sizeof(Desc));
				ZeroMemory(Type,sizeof(Type));
				ZeroMemory(SubType,sizeof(SubType));
				ZeroMemory(szPosID,sizeof(szPosID));

				++nIntex;
			}

			dbDestination.CloseCursor(); 

			dbDestination.Disconnect();
		}
	}

	m_iDBCount = m_ctrlDestination.GetItemCount();
	UpdateData(FALSE);
}

// SELECT * FROM MapInfo
void CTool_UpdateItemAndMapInfoView::OnBnClickedGetDbMapinfo()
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

		m_sDestinaion = _T("SELECT * FROM MapInfo");

		bool bOK = dbDestination.DriverConnect(sDSN.GetAccountDSN());
		if(bOK)
		{
			bOK = dbDestination.ExecuteDirect(m_sDestinaion.GetBuffer());
			if(!bOK) return ;

			m_ctrlDestination.DeleteAllItems();

			// Clear all header's column
			CHeaderCtrl* pHeaderCtrl = m_ctrlDestination.GetHeaderCtrl();
			int nCount = pHeaderCtrl->GetItemCount();
			for (int i=0;i < nCount;i++)
			{
				m_ctrlDestination.DeleteColumn(0);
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

// SELECT * FROM GiftInfo
void CTool_UpdateItemAndMapInfoView::OnBnClickedGetDbGiftinfo()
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

		m_sDestinaion = _T("SELECT * FROM GiftInfo");

		bool bOK = dbDestination.DriverConnect(sDSN.GetAccountDSN());
		if(bOK)
		{
			bOK = dbDestination.ExecuteDirect(m_sDestinaion.GetBuffer());
			if(!bOK) return ;

			m_ctrlDestination.DeleteAllItems();

			// Clear all header's column
			CHeaderCtrl* pHeaderCtrl = m_ctrlDestination.GetHeaderCtrl();
			int nCount = pHeaderCtrl->GetItemCount();
			for (int i=0;i < nCount;i++)
			{
				m_ctrlDestination.DeleteColumn(0);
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



// DELETE FROM MapInfo
void CTool_UpdateItemAndMapInfoView::OnBnClickedMapinfoDeleteall()
{
	if(IDNO == MessageBox("Do you want to DELETE ALL?","DELETE ALL",MB_YESNO| MB_ICONWARNING))
		return;

	CODBCQuery dbDestination;
	CMakeDSNString sDSN;
	TCHAR szRootPath[MAX_PATH];

	::GetCurrentDir(szRootPath);
	sDSN.LoadConfigure(szRootPath);

	//if(m_iQueryType == QUERY_ITEMINFO)
	{
		bool bOK = dbDestination.DriverConnect(sDSN.GetAccountDSN());
		if(bOK)
		{
			CString strQuery = _T("DELETE FROM MapInfo");

			bOK = dbDestination.ExecuteDirect(strQuery.GetBuffer());
			if(!bOK) return ;

			m_ctrlDestination.DeleteAllItems();

			// Clear all header's column
			CHeaderCtrl* pHeaderCtrl = m_ctrlDestination.GetHeaderCtrl();
			int nCount = pHeaderCtrl->GetItemCount();
			for (int i=0;i < nCount;i++)
			{
				m_ctrlDestination.DeleteColumn(0);
			}
		}
	}
}

// DELETE FROM ItemInfo
void CTool_UpdateItemAndMapInfoView::OnBnClickedIteminfoDeleteall()
{
	if(IDNO == MessageBox("Do you want to DELETE ALL?","DELETE ALL",MB_YESNO| MB_ICONWARNING))
		return;

	CODBCQuery dbDestination;
	CMakeDSNString sDSN;
	TCHAR szRootPath[MAX_PATH];

	::GetCurrentDir(szRootPath);
	sDSN.LoadConfigure(szRootPath);

	//if(m_iQueryType == QUERY_ITEMINFO)
	{
		bool bOK = dbDestination.DriverConnect(sDSN.GetAccountDSN());
		if(bOK)
		{
			CString strQuery = _T("DELETE FROM ItemInfo");

			bOK = dbDestination.ExecuteDirect(strQuery.GetBuffer());
			if(!bOK) return ;

			m_ctrlDestination.DeleteAllItems();

			// Clear all header's column
			CHeaderCtrl* pHeaderCtrl = m_ctrlDestination.GetHeaderCtrl();
			int nCount = pHeaderCtrl->GetItemCount();
			for (int i=0;i < nCount;i++)
			{
				m_ctrlDestination.DeleteColumn(0);
			}
		}
	}

	m_iDBCount = m_ctrlDestination.GetItemCount();
	UpdateData(FALSE);
}

// DELETE FROM GiftInfo
void CTool_UpdateItemAndMapInfoView::OnBnClickedGiftinfoDeleteall()
{
	if(IDNO == MessageBox("Do you want to DELETE ALL?","DELETE ALL",MB_YESNO| MB_ICONWARNING))
		return;

	CODBCQuery dbDestination;
	CMakeDSNString sDSN;
	TCHAR szRootPath[MAX_PATH];

	::GetCurrentDir(szRootPath);
	sDSN.LoadConfigure(szRootPath);

	//if(m_iQueryType == QUERY_ITEMINFO)
	{
		bool bOK = dbDestination.DriverConnect(sDSN.GetAccountDSN());
		if(bOK)
		{
			CString strQuery = _T("DELETE FROM GiftInfo");

			bOK = dbDestination.ExecuteDirect(strQuery.GetBuffer());
			if(!bOK) return ;

			m_ctrlDestination.DeleteAllItems();

			// Clear all header's column
			CHeaderCtrl* pHeaderCtrl = m_ctrlDestination.GetHeaderCtrl();
			int nCount = pHeaderCtrl->GetItemCount();
			for (int i=0;i < nCount;i++)
			{
				m_ctrlDestination.DeleteColumn(0);
			}
		}
	}

	m_iDBCount = m_ctrlDestination.GetItemCount();
	UpdateData(FALSE);
}



void CTool_UpdateItemAndMapInfoView::modifyString(CString &strOri)
{
	int pos = strOri.Find("'");

	if(pos != -1)
	{
		CString strTmp="";
		CString strTmp1=strOri;
		bool bEnd = true;

		while(bEnd) //'가 들어간 string
		{					
			strTmp += strTmp1.Left(pos);
			strTmp += "''";
			strTmp1 = strTmp1.Mid(pos+1);

			pos = strTmp1.Find("'");

			if(pos == -1)
			{
				bEnd = false;
				strTmp += strTmp1;
			}
		}

		strOri = strTmp;
	}
}

void CTool_UpdateItemAndMapInfoView::OnBnClickedUpdateLdt2Db()
{
	CODBCQuery dbDestination;
	CMakeDSNString sDSN;
	TCHAR szRootPath[MAX_PATH];

	::GetCurrentDir(szRootPath);
	sDSN.LoadConfigure(szRootPath);

	//CButton* pButton = NULL;

	int iTotalCount = m_ctrlLDTContents.GetItemCount();
	if(iTotalCount < 1)
	{
		//pButton = (CButton*)GetDlgItem(IDC_UPDATE_LDT_2_DB);
		//if(pButton) pButton->EnableWindow(FALSE);
		return;
	}
	else
	{
		//pButton = (CButton*)GetDlgItem(IDC_UPDATE_LDT_2_DB);
		//if(pButton) pButton->EnableWindow(TRUE);
	}

	UpdateData(TRUE);
 
	CWaitCursor wait; 
 
	if(m_IsTargetMapInfo == 1)			// MapInfo
	{
		bool bOK = dbDestination.DriverConnect(sDSN.GetAccountDSN());
		if(bOK)
		{
			CString strQuery;
			CString strItemID,strMapId,strMapName;

			for(int i=0;i<iTotalCount;++i)
			{
				strItemID = m_ctrlLDTContents.GetItemText(i,1);
				strMapId = m_ctrlLDTContents.GetItemText(i,2);
				strMapName = m_ctrlLDTContents.GetItemText(i,3);

				modifyString(strMapName);

				strQuery.Format("INSERT INTO MapInfo ([Index],MapID,MapName,[Desc]) VALUES(%s,'%s','%s','%s')",strItemID,strMapId,strMapName,strMapName);

				bOK = dbDestination.ExecuteDirect(strQuery.GetBuffer());
				if(!bOK) 
					break;
			}

			dbDestination.Disconnect();
		}
	}
	else if(m_IsTargetMapInfo == 0)			// ItemInfo
	{
		bool bOK = dbDestination.DriverConnect(sDSN.GetAccountDSN());
		if(bOK)
		{
			CString strQuery;
			CString strItemID,strName,strDesc,strPrice,strCashPrice;
			CString strIsCashItem;
			CString strType,strSubType,strPosID;

			for(int i=0;i<iTotalCount;++i)
			{
				strItemID.Empty();
				strName.Empty();
				strDesc.Empty();
				strPrice.Empty();
				strCashPrice.Empty();
				strIsCashItem.Empty();
				strType.Empty();
				strSubType.Empty();
				strPosID.Empty();

				strItemID = m_ctrlLDTContents.GetItemText(i,1);
				strName = m_ctrlLDTContents.GetItemText(i,2);
				strDesc = m_ctrlLDTContents.GetItemText(i,3);
				strPrice = m_ctrlLDTContents.GetItemText(i,4);
				strCashPrice = m_ctrlLDTContents.GetItemText(i,5);
				strIsCashItem = m_ctrlLDTContents.GetItemText(i,6);
				strType = m_ctrlLDTContents.GetItemText(i,7);
				strSubType = m_ctrlLDTContents.GetItemText(i,8);
				strPosID = m_ctrlLDTContents.GetItemText(i,9);


				if(strPosID.CompareNoCase("null") == 0 ) strPosID.Empty();
				if(strSubType.CompareNoCase("null") == 0 ) strSubType.Empty();
				if(strType.CompareNoCase("null") == 0 ) strType.Empty();

				modifyString(strName);
				modifyString(strDesc);

				strQuery.Format("INSERT INTO ItemInfo (ItemID,ItemName,[Desc],Price,cashPrice,IsCashItem,Type,SubType,PosID) VALUES(%s,'%s','%s',%s,%s,%d,'%s','%s','%s')",
					strItemID,strName,strDesc,strPrice,strCashPrice,(strIsCashItem.CompareNoCase("Y")==0)?1:0,
					strType,strSubType,strPosID);

				bOK = dbDestination.ExecuteDirect(strQuery.GetBuffer());
				if(!bOK) 
					break;
			}

			dbDestination.Disconnect();
		}	
	}
	else if(m_IsTargetMapInfo == 2)			// GiftInfo
	{
		bool bOK = dbDestination.DriverConnect(sDSN.GetAccountDSN());
		if(bOK)
		{
			CString strQuery;
			CString strGiftID,strGroupID,strSubject,strDesc,strItemID,strItemName,strItemRare,strItemCount,strEly;
			int iColumn = 0;

			for(int i=0;i<iTotalCount;++i)
			{
				iColumn = 0;

				strGiftID = m_ctrlLDTContents.GetItemText(i,iColumn++);
				strGroupID = m_ctrlLDTContents.GetItemText(i,iColumn++);
				strSubject = m_ctrlLDTContents.GetItemText(i,iColumn++);
				strDesc = m_ctrlLDTContents.GetItemText(i,iColumn++);
				strItemID = m_ctrlLDTContents.GetItemText(i,iColumn++);
				strItemName = m_ctrlLDTContents.GetItemText(i,iColumn++);
				strItemRare = m_ctrlLDTContents.GetItemText(i,iColumn++);
				strItemCount= m_ctrlLDTContents.GetItemText(i,iColumn++);
				strEly = m_ctrlLDTContents.GetItemText(i,iColumn++);

				modifyString(strSubject);
				modifyString(strDesc);
				modifyString(strItemName);

				strQuery.Format("INSERT INTO GiftInfo (GiftID,GroupID,Subject,Description,ItemID,ItemName,ItemRare,ItemCount,Ely) VALUES(%s,%s,'%s','%s',%s,'%s',%s,%s,%s)",
					strGiftID,strGroupID,strSubject,strDesc,strItemID,strItemName,strItemRare,strItemCount,strEly);

				bOK = dbDestination.ExecuteDirect(strQuery.GetBuffer());
				if(!bOK) 
					break;
			}

			dbDestination.Disconnect();
		}	
	}
}

void CTool_UpdateItemAndMapInfoView::OnStnClickedDbserverInfo()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}
	
void CTool_UpdateItemAndMapInfoView::OnBnClickedTargetItem()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

