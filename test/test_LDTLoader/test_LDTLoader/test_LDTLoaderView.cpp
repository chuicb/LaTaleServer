// test_LDTLoaderView.cpp : Ctest_LDTLoaderView 클래스의 구현
//

#include "stdafx.h"
#include "test_LDTLoader.h"

#include "test_LDTLoaderDoc.h"
#include "test_LDTLoaderView.h"

#include "SPLDTFile_2.h"

#include "MainFrm.h"

#include "myFindDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// Ctest_LDTLoaderView

IMPLEMENT_DYNCREATE(Ctest_LDTLoaderView, CListView)

BEGIN_MESSAGE_MAP(Ctest_LDTLoaderView, CListView)
	ON_WM_STYLECHANGED()
//	ON_COMMAND(ID_FILE_OPEN, &Ctest_LDTLoaderView::OnFileOpen)
ON_WM_CREATE()
ON_WM_DROPFILES()
ON_COMMAND(ID_VIEW_FIND, &Ctest_LDTLoaderView::OnViewFind)
ON_COMMAND(ID_FILE_SAVE, &Ctest_LDTLoaderView::OnFileSave)
END_MESSAGE_MAP()

// Ctest_LDTLoaderView 생성/소멸

//BOOL g_bMustUninitOLE = FALSE;

Ctest_LDTLoaderView::Ctest_LDTLoaderView()
{
	m_iRowCount = 0;

	//HRESULT hr = ::OleInitialize(NULL);
	//if (FAILED(hr))
	//{
	//	// Or something of your choosing...
	//	AfxMessageBox(_T("OLE initialization failed.\n\nMake sure that the OLE libraries are the correct version."));
	//}
	//else
	//	g_bMustUninitOLE = TRUE;

}

Ctest_LDTLoaderView::~Ctest_LDTLoaderView()
{
	//if(g_bMustUninitOLE)
	//{
	//	::OleUninitialize();
	//}
}

BOOL Ctest_LDTLoaderView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: CREATESTRUCT cs를 수정하여 여기에서
	//  Window 클래스 또는 스타일을 수정합니다.

	cs.style &= ~LVS_TYPEMASK;
	cs.style |= LVS_REPORT;

	return CListView::PreCreateWindow(cs);
}

void Ctest_LDTLoaderView::OnInitialUpdate()
{
	CListView::OnInitialUpdate();

	GetListCtrl().SetExtendedStyle(GetListCtrl().GetExtendedStyle()|LVS_EX_HEADERDRAGDROP|LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES);
}


// Ctest_LDTLoaderView 진단

#ifdef _DEBUG
void Ctest_LDTLoaderView::AssertValid() const
{
	CListView::AssertValid();
}

void Ctest_LDTLoaderView::Dump(CDumpContext& dc) const
{
	CListView::Dump(dc);
}

Ctest_LDTLoaderDoc* Ctest_LDTLoaderView::GetDocument() const // 디버그되지 않은 버전은 인라인으로 지정됩니다.
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(Ctest_LDTLoaderDoc)));
	return (Ctest_LDTLoaderDoc*)m_pDocument;
}
#endif //_DEBUG


// Ctest_LDTLoaderView 메시지 처리기
void Ctest_LDTLoaderView::OnStyleChanged(int nStyleType, LPSTYLESTRUCT lpStyleStruct)
{
	//TODO: 사용자가 창의 뷰 스타일을 변경했을 때 반응하는 코드를 추가합니다.	
	CListView::OnStyleChanged(nStyleType,lpStyleStruct);	
}


void Ctest_LDTLoaderView::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint)
{

	TRACE("OnUpdate\n");

	
	if(lHint == 1)			// from CDocument
	{
		CListCtrl& list = GetListCtrl();

		list.DeleteAllItems();

		//list.SetRedraw(FALSE);

		// Clear all header's column
		CHeaderCtrl* pHeaderCtrl = list.GetHeaderCtrl();
		int nCount = pHeaderCtrl->GetItemCount();
		for (int i=0;i < nCount;i++)
		{
			list.DeleteColumn(0);
		}

		// insert headers

		SPLDTFile* pLDTFile = GetDocument()->GetLDTFile();
		if(!pLDTFile)
		{
			TRACE("pLDTFile == NULL\n");
			return;
		}

		int nFieldCount = pLDTFile->GetFieldCount();

		list.InsertColumn(0,"#(ItemID)",LVCFMT_LEFT,100);

		for(int iColumn=1;iColumn<=nFieldCount;++iColumn)
		{
			list.InsertColumn(iColumn,pLDTFile->GetFieldLabel(iColumn-1),LVCFMT_LEFT,100);
		}

		TCHAR szBuf[10000];
		int nIndex = 0;
		LDT_Field ldtField;
		int iItemID;

		int nRowCount = pLDTFile->GetItemCount();

		int ii = 0;

		for(int iRow = 0;iRow < nRowCount;++iRow)
		{
			iItemID = pLDTFile->GetPrimaryKey( iRow );

			// #
			_stprintf(szBuf,"%u(%u)",iRow,iItemID);
			nIndex = list.InsertItem(iRow,szBuf);

			for(ii=1;ii<=nFieldCount;++ii)
			{
				// Field Index = 0~
				if(!pLDTFile->GetField(iItemID,ii-1,ldtField))
				{
					TRACE("GetField() failed\n");
					ASSERT("GetField");
					continue;
				}

				FieldData(ldtField,szBuf);
				list.SetItemText(nIndex,ii,szBuf);
			}
		}

		//list.SetRedraw(TRUE);
		//list.Invalidate();

		m_iRowCount = list.GetItemCount();

		((CMainFrame*)AfxGetMainWnd())->SetRowCount(m_iRowCount);

		pLDTFile->Clean();
		GetDocument()->CloseLDTFile();
	}
}

void Ctest_LDTLoaderView::FieldData(LDT_Field& ldtField,TCHAR* szBuf)
{
	switch(ldtField.nFldTyp)
	{
		case fldNA: 	
			_tcscpy(szBuf,"<None>");
			break;
		case fldString: 	
			_tcscpy(szBuf,ldtField.uData.pValue);
			break;
		case fldTF: 	
			_stprintf(szBuf,"%u",ldtField.uData.lValue);
			break;
		case fldNum: 	
			_stprintf(szBuf,"%u",ldtField.uData.lValue);
			break;
		case fldPer: 	
			_stprintf(szBuf,"%f",ldtField.uData.fValue);
			break;
		case fldFID: 	
			_stprintf(szBuf,"%u",ldtField.uData.lValue);
			break;
		case fldAlias: 
			_tcscpy(szBuf,ldtField.uData.pValue);
			break;
		case fldNum64: 
			_stprintf(szBuf,"%I64u",ldtField.uData.pValue64);
			break;
		default:
			_tcscpy(szBuf,"<Unknown>");
			break;
	}
}

int Ctest_LDTLoaderView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CListView::OnCreate(lpCreateStruct) == -1)
		return -1;

	DragAcceptFiles(TRUE);

	return 0;
}

void Ctest_LDTLoaderView::OnDropFiles(HDROP hDropInfo)
{
	UINT nNumFilesDropped = DragQueryFile(hDropInfo, 0xFFFFFFFF, NULL, 0);

	TCHAR szFilename[MAX_PATH + 1];
	for (UINT nFile = 0 ; nFile < nNumFilesDropped; nFile++)
	{
		DragQueryFile(hDropInfo, nFile, szFilename, MAX_PATH + 1);

		GetDocument()->LoadLDTFile(CString(szFilename));
		break;
	}

	DragFinish(hDropInfo);

	//CListView::OnDropFiles(hDropInfo);
}

void Ctest_LDTLoaderView::OnViewFind()
{
	CmyFindDlg dlg;

	if(dlg.DoModal() == IDOK)
	{
		CWaitCursor wait;
	
		int nIndex;
		LVFINDINFO info;
		CString strFindTarget = dlg.m_sFindString;

		CListCtrl& list = GetListCtrl();

		info.flags = LVFI_PARTIAL|LVFI_STRING;
		info.psz = strFindTarget;

		//while ((nIndex=list.FindItem(&info)) != -1)
		//{
		//	//		list.GetItemText(i,j,szBuf,MAX_PATH);

		//}

		TCHAR szBuf[MAX_PATH] = "";
		int nTotalCount = list.GetItemCount();

		CHeaderCtrl* pHeaderCtrl = list.GetHeaderCtrl();
		int nColumnCount = pHeaderCtrl->GetItemCount();

		CString str;

		for(int i=0;i<nTotalCount;++i)
		{
			for(int j=0;j<nColumnCount;++j)
			{
				list.GetItemText(i,j,szBuf,MAX_PATH);

				str = szBuf;

				int iPos = str.Find(strFindTarget);
				if(iPos >= 0)
				{
					list.SetSelectionMark(i);
					//list.SetItemText(i,j,str+CString("<******>"));
					str.Format("[%s] is found at [%d]",szBuf,i);
					AfxMessageBox(str);
					return;
				}

			}
		}
	}
}

void Ctest_LDTLoaderView::OnFileSave()
{
	CWaitCursor wait;

	CListCtrl& list = GetListCtrl();

	LVFINDINFO info;
	int nIndex;

	int iReturn = EOF;
	FILE* pStream = NULL;
	TCHAR szLine[4096] = "";
	TCHAR szBuf[1024] = "";
	int nTotalCount = list.GetItemCount();

	CHeaderCtrl* pHeaderCtrl = list.GetHeaderCtrl();
	int nColumnCount = pHeaderCtrl->GetItemCount();

	CString sFileName = "./Test.txt";

	pStream = _tfopen(sFileName,"w");
	if(pStream == NULL) 
	{
		CString str;
		str.Format("[%s] was failed to be created",sFileName);
		AfxMessageBox(str);
		return;
	}

	ZeroMemory(szLine,sizeof(szLine));

	HDITEM hdr;
	for(int i=0;i<nColumnCount;++i)
	{
		if(pHeaderCtrl->GetItem(i,&hdr))
		{
			_tcscat(szLine,hdr.pszText);
			_tcscat(szLine,",");
		}
	}
	_tcscat(szLine,"\n");
	iReturn = _fputts(szLine,pStream);





	//fseek(pStream,0,SEEK_END);

	//for(int i=0;i<nTotalCount;++i)
	//{
	//	for(int j=0;j<nColumnCount;++j)
	//	{
	//		list.GetItemText(i,j,szBuf,MAX_PATH);

	//	}
	//}
	//iReturn = fflush(pStream);

	fclose(pStream);

}
