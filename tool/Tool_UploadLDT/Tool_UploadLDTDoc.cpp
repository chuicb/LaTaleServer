// Tool_UploadLDTDoc.cpp : implementation of the CTool_UploadLDTDoc class
//

#include "stdafx.h"
#include "Tool_UploadLDT.h"

#include "Tool_UploadLDTDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CTool_UploadLDTDoc

IMPLEMENT_DYNCREATE(CTool_UploadLDTDoc, CDocument)

BEGIN_MESSAGE_MAP(CTool_UploadLDTDoc, CDocument)
END_MESSAGE_MAP()


// CTool_UploadLDTDoc construction/destruction

CTool_UploadLDTDoc::CTool_UploadLDTDoc()
{
	// TODO: add one-time construction code here

}

CTool_UploadLDTDoc::~CTool_UploadLDTDoc()
{
}

BOOL CTool_UploadLDTDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}




// CTool_UploadLDTDoc serialization

void CTool_UploadLDTDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: add storing code here
	}
	else
	{
		// TODO: add loading code here
	}
}


// CTool_UploadLDTDoc diagnostics

#ifdef _DEBUG
void CTool_UploadLDTDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CTool_UploadLDTDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// CTool_UploadLDTDoc commands
