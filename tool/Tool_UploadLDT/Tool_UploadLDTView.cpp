// Tool_UploadLDTView.cpp : implementation of the CTool_UploadLDTView class
//

#include "stdafx.h"
#include "Tool_UploadLDT.h"

#include "Tool_UploadLDTDoc.h"
#include "Tool_UploadLDTView.h"
#include ".\tool_uploadldtview.h"

#include "DSNDlgBar.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CTool_UploadLDTView

IMPLEMENT_DYNCREATE(CTool_UploadLDTView, CView)

BEGIN_MESSAGE_MAP(CTool_UploadLDTView, CView)
	ON_COMMAND(ID_OPTION_SET, OnOptionSet)
END_MESSAGE_MAP()

// CTool_UploadLDTView construction/destruction

CTool_UploadLDTView::CTool_UploadLDTView() : m_pSheet(NULL)
{
	// TODO: add construction code here

	m_pPage_Item = NULL;
	m_pPage_CashItem = NULL;
	m_pPage_Map = NULL;
	m_pPage_GiftInfo = NULL;
}

CTool_UploadLDTView::~CTool_UploadLDTView()
{
	if(m_pPage_Item)
		delete m_pPage_Item;
	if(m_pPage_CashItem)
		delete m_pPage_CashItem;
	if(m_pPage_Map)
		delete m_pPage_Map;
	if(m_pPage_GiftInfo)
		delete m_pPage_GiftInfo;

	if(m_pSheet)
		delete m_pSheet;
}

BOOL CTool_UploadLDTView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// CTool_UploadLDTView drawing

void CTool_UploadLDTView::OnDraw(CDC* /*pDC*/)
{
	CTool_UploadLDTDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: add draw code for native data here
}


// CTool_UploadLDTView diagnostics

#ifdef _DEBUG
void CTool_UploadLDTView::AssertValid() const
{
	CView::AssertValid();
}

void CTool_UploadLDTView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CTool_UploadLDTDoc* CTool_UploadLDTView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CTool_UploadLDTDoc)));
	return (CTool_UploadLDTDoc*)m_pDocument;
}
#endif //_DEBUG


// CTool_UploadLDTView message handlers

BOOL CTool_UploadLDTView::Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext)
{
	BOOL bOK = CView::Create(lpszClassName, lpszWindowName, dwStyle, rect, pParentWnd, nID, pContext);


	m_pSheet = new CBaseSheet("Test", this);
	m_pPage_Item = new CPage_Item;
	m_pSheet->AddPage(m_pPage_Item);
	m_pPage_CashItem = new CPage_CashItem;
	m_pSheet->AddPage(m_pPage_CashItem);
	m_pPage_Map = new CPage_Map;
	m_pSheet->AddPage(m_pPage_Map);
	m_pPage_GiftInfo = new CPage_GiftInfo;
	m_pSheet->AddPage(m_pPage_GiftInfo);


	return bOK;
}

void CTool_UploadLDTView::OnInitialUpdate()
{
	CView::OnInitialUpdate();

	m_pSheet->Create(this, WS_CHILD | WS_VISIBLE, 0);	

	//역으로 돌면서 각 페이지의 InitDialog를 실행하도록 유도한다	
	m_pSheet->SetActivePage(3);
	m_pSheet->SetActivePage(2);
	m_pSheet->SetActivePage(1);
	m_pSheet->SetActivePage(0);
}

void CTool_UploadLDTView::OnOptionSet()
{
	//CDSNDlgBar   dlg;
	//if(dlg.DoModal() == IDOK)
	//{

	//}
}
