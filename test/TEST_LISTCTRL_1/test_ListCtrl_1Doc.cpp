// test_ListCtrl_1Doc.cpp : Ctest_ListCtrl_1Doc 클래스의 구현
//

#include "stdafx.h"
#include "test_ListCtrl_1.h"

#include "test_ListCtrl_1Doc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// Ctest_ListCtrl_1Doc

IMPLEMENT_DYNCREATE(Ctest_ListCtrl_1Doc, CDocument)

BEGIN_MESSAGE_MAP(Ctest_ListCtrl_1Doc, CDocument)
END_MESSAGE_MAP()


// Ctest_ListCtrl_1Doc 생성/소멸

Ctest_ListCtrl_1Doc::Ctest_ListCtrl_1Doc()
{
	// TODO: 여기에 일회성 생성 코드를 추가합니다.

}

Ctest_ListCtrl_1Doc::~Ctest_ListCtrl_1Doc()
{
}

BOOL Ctest_ListCtrl_1Doc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: 여기에 다시 초기화 코드를 추가합니다.
	// SDI 문서는 이 문서를 다시 사용합니다.

	return TRUE;
}




// Ctest_ListCtrl_1Doc serialization

void Ctest_ListCtrl_1Doc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: 여기에 저장 코드를 추가합니다.
	}
	else
	{
		// TODO: 여기에 로딩 코드를 추가합니다.
	}
}


// Ctest_ListCtrl_1Doc 진단

#ifdef _DEBUG
void Ctest_ListCtrl_1Doc::AssertValid() const
{
	CDocument::AssertValid();
}

void Ctest_ListCtrl_1Doc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// Ctest_ListCtrl_1Doc 명령
