// BaseSheet.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Tool_UploadLDT.h"
#include "BaseSheet.h"
#include ".\basesheet.h"


// CBaseSheet

IMPLEMENT_DYNAMIC(CBaseSheet, CPropertySheet)
CBaseSheet::CBaseSheet(UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(nIDCaption, pParentWnd, iSelectPage)
	, m_sLDTPath(_T(""))
{
}

CBaseSheet::CBaseSheet(LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
	m_sLDTPath = _T("\\\\belos\\FileServerShare\\998_LDT\\");
}

CBaseSheet::~CBaseSheet()
{
}



void CBaseSheet::Resize()
{
	// Find parent
	CWnd* pParent;
	CRect rectParent;

	pParent = GetParent();
	if (pParent == NULL)
	{
		AfxMessageBox("Cannot resize property sheet. Sheet has no parent", MB_ICONEXCLAMATION | MB_OK | MB_APPLMODAL);
		return;
	}

	// Get parents client area
	pParent->GetClientRect(&rectParent);

	// Resize the sheet
	// First find relative change
	CSize sizeRelChange;
	CRect rectWindow;

	//int iSheetWidth = 1000;
	//int iSheetHeihgt = 900;
	GetWindowRect(&rectWindow);
	ScreenToClient(&rectWindow);
	sizeRelChange.cx = rectWindow.Width() - rectParent.Width();
	sizeRelChange.cy = rectWindow.Height() - rectParent.Height();

	rectWindow.right -= sizeRelChange.cx;
	rectWindow.bottom -= sizeRelChange.cy;
	//rectWindow.right = iSheetWidth;
	//rectWindow.bottom = iSheetHeihgt;
	
	// Then resize the sheet
	MoveWindow(&rectWindow);

	// Resize the CTabCtrl
	CTabCtrl* pTab = GetTabControl();
	ASSERT(pTab);
	if(!pTab)
		return;

	pTab->GetWindowRect(&rectWindow);
	ScreenToClient(&rectWindow);
	rectWindow.right -= sizeRelChange.cx;
	rectWindow.bottom -= sizeRelChange.cy;
	//rectWindow.right = iSheetWidth;
	//rectWindow.bottom = iSheetHeihgt;
	pTab->MoveWindow(&rectWindow);

	// Resize the active page
	CPropertyPage* pPage = GetActivePage();
	ASSERT(pPage);
	if(!pPage)
		return;

	// Store page size in m_rectPage
	pPage->GetWindowRect(&m_rectPage);
	ScreenToClient(&m_rectPage);
	m_rectPage.right -= sizeRelChange.cx;
	m_rectPage.bottom -= sizeRelChange.cy;
	//m_rectPage.right = iSheetWidth;
	//m_rectPage.bottom = iSheetHeihgt;
	pPage->MoveWindow(&m_rectPage);
}


BEGIN_MESSAGE_MAP(CBaseSheet, CPropertySheet)
//	ON_WM_CREATE()
END_MESSAGE_MAP()


// CBaseSheet 메시지 처리기입니다.

BOOL CBaseSheet::OnInitDialog()
{
	BOOL bResult = CPropertySheet::OnInitDialog();

	// TODO:  여기에 특수화된 코드를 추가합니다.

	Resize();

	return bResult;
}
