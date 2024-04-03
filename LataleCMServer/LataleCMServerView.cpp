// LataleCMServerView.cpp : CLataleCMServerView 클래스의 구현
//

#include "stdafx.h"
#include "LataleCMServer.h"

#include "LataleCMServerDoc.h"
#include "LataleCMServerView.h"
#include ".\latalecmserverview.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CLataleCMServerView

IMPLEMENT_DYNCREATE(CLataleCMServerView, CFormView)

BEGIN_MESSAGE_MAP(CLataleCMServerView, CFormView)
	ON_BN_CLICKED(IDC_START, OnBnClickedStart)
	ON_BN_CLICKED(IDC_STOP, OnBnClickedStop)
END_MESSAGE_MAP()

// CLataleCMServerView 생성/소멸

CLataleCMServerView::CLataleCMServerView()
	: CFormView(CLataleCMServerView::IDD)
{
	// TODO: 여기에 생성 코드를 추가합니다.

}

CLataleCMServerView::~CLataleCMServerView()
{
}

void CLataleCMServerView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
}

BOOL CLataleCMServerView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: CREATESTRUCT cs를 수정하여 여기에서
	// Window 클래스 또는 스타일을 수정합니다.

	return CFormView::PreCreateWindow(cs);
}

void CLataleCMServerView::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	GetParentFrame()->RecalcLayout();
	ResizeParentToFit();
}


// CLataleCMServerView 진단

#ifdef _DEBUG
void CLataleCMServerView::AssertValid() const
{
	CFormView::AssertValid();
}

void CLataleCMServerView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}

CLataleCMServerDoc* CLataleCMServerView::GetDocument() const // 디버그되지 않은 버전은 인라인으로 지정됩니다.
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CLataleCMServerDoc)));
	return (CLataleCMServerDoc*)m_pDocument;
}
#endif //_DEBUG


// CLataleCMServerView 메시지 처리기

#include "CMServerApp.h"
extern CCMServerApp g_app;

void CLataleCMServerView::OnBnClickedStart()
{
	g_app.Init();

	{
		g_app.RunServer();
	}

}

void CLataleCMServerView::OnBnClickedStop()
{
	g_app.Exit();
}
