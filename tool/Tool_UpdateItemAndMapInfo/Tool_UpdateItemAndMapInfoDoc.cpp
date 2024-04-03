// Tool_UpdateItemAndMapInfoDoc.cpp : CTool_UpdateItemAndMapInfoDoc 클래스의 구현
//

#include "stdafx.h"
#include "Tool_UpdateItemAndMapInfo.h"

#include "Tool_UpdateItemAndMapInfoDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CTool_UpdateItemAndMapInfoDoc

IMPLEMENT_DYNCREATE(CTool_UpdateItemAndMapInfoDoc, CDocument)

BEGIN_MESSAGE_MAP(CTool_UpdateItemAndMapInfoDoc, CDocument)
END_MESSAGE_MAP()


// CTool_UpdateItemAndMapInfoDoc 생성/소멸

CTool_UpdateItemAndMapInfoDoc::CTool_UpdateItemAndMapInfoDoc()
{
	// TODO: 여기에 일회성 생성 코드를 추가합니다.

}

CTool_UpdateItemAndMapInfoDoc::~CTool_UpdateItemAndMapInfoDoc()
{
}

BOOL CTool_UpdateItemAndMapInfoDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: 여기에 다시 초기화 코드를 추가합니다.
	// SDI 문서는 이 문서를 다시 사용합니다.

	return TRUE;
}




// CTool_UpdateItemAndMapInfoDoc serialization

void CTool_UpdateItemAndMapInfoDoc::Serialize(CArchive& ar)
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


// CTool_UpdateItemAndMapInfoDoc 진단

#ifdef _DEBUG
void CTool_UpdateItemAndMapInfoDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CTool_UpdateItemAndMapInfoDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// CTool_UpdateItemAndMapInfoDoc 명령
