// ServerControlPanel.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "test_ListCtrl_1.h"
#include "ServerControlPanel.h"


// CServerControlPanel

IMPLEMENT_DYNCREATE(CServerControlPanel, CFormView)

CServerControlPanel::CServerControlPanel()
	: CFormView(CServerControlPanel::IDD)
{
}

CServerControlPanel::~CServerControlPanel()
{
}

void CServerControlPanel::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CServerControlPanel, CFormView)
END_MESSAGE_MAP()


// CServerControlPanel 진단입니다.

#ifdef _DEBUG
void CServerControlPanel::AssertValid() const
{
	CFormView::AssertValid();
}

void CServerControlPanel::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif //_DEBUG


// CServerControlPanel 메시지 처리기입니다.
