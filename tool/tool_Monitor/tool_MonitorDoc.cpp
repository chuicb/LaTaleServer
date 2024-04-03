// tool_MonitorDoc.cpp : Ctool_MonitorDoc 클래스의 구현
//

#include "stdafx.h"
#include "tool_Monitor.h"

#include "tool_MonitorDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// Ctool_MonitorDoc

IMPLEMENT_DYNCREATE(Ctool_MonitorDoc, CDocument)

BEGIN_MESSAGE_MAP(Ctool_MonitorDoc, CDocument)
END_MESSAGE_MAP()


// Ctool_MonitorDoc 생성/소멸

Ctool_MonitorDoc::Ctool_MonitorDoc()
{
	// TODO: 여기에 일회성 생성 코드를 추가합니다.

}

Ctool_MonitorDoc::~Ctool_MonitorDoc()
{
}

BOOL Ctool_MonitorDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: 여기에 다시 초기화 코드를 추가합니다.
	// SDI 문서는 이 문서를 다시 사용합니다.

	return TRUE;
}




// Ctool_MonitorDoc serialization

void Ctool_MonitorDoc::Serialize(CArchive& ar)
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


// Ctool_MonitorDoc 진단

#ifdef _DEBUG
void Ctool_MonitorDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void Ctool_MonitorDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// Ctool_MonitorDoc 명령
