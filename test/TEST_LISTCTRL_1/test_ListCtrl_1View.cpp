// test_ListCtrl_1View.cpp : Ctest_ListCtrl_1View 클래스의 구현
//

#include "stdafx.h"
#include "test_ListCtrl_1.h"

#include "test_ListCtrl_1Doc.h"
#include "test_ListCtrl_1View.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// Ctest_ListCtrl_1View

IMPLEMENT_DYNCREATE(Ctest_ListCtrl_1View, CmyListView)

BEGIN_MESSAGE_MAP(Ctest_ListCtrl_1View, CmyListView)
END_MESSAGE_MAP()

// Ctest_ListCtrl_1View 생성/소멸

Ctest_ListCtrl_1View::Ctest_ListCtrl_1View()
{
	// TODO: 여기에 생성 코드를 추가합니다.

}

Ctest_ListCtrl_1View::~Ctest_ListCtrl_1View()
{
}

BOOL Ctest_ListCtrl_1View::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: CREATESTRUCT cs를 수정하여 여기에서
	// Window 클래스 또는 스타일을 수정합니다.

	return CmyListView::PreCreateWindow(cs);
}

// Ctest_ListCtrl_1View 그리기

void Ctest_ListCtrl_1View::OnDraw(CDC* /*pDC*/)
{
	Ctest_ListCtrl_1Doc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: 여기에 원시 데이터에 대한 그리기 코드를 추가합니다.
}


// Ctest_ListCtrl_1View 진단

#ifdef _DEBUG
void Ctest_ListCtrl_1View::AssertValid() const
{
	CmyListView::AssertValid();
}

void Ctest_ListCtrl_1View::Dump(CDumpContext& dc) const
{
	CmyListView::Dump(dc);
}

Ctest_ListCtrl_1Doc* Ctest_ListCtrl_1View::GetDocument() const // 디버그되지 않은 버전은 인라인으로 지정됩니다.
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(Ctest_ListCtrl_1Doc)));
	return (Ctest_ListCtrl_1Doc*)m_pDocument;
}
#endif //_DEBUG


// Ctest_ListCtrl_1View 메시지 처리기
