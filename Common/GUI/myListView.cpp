#include "StdAfx.h"
#include ".\mylistview.h"

const TCHAR* g_pszSeparator = TEXT("\t\r\n");
const int DEFAULT_COL_WIDTH = 100;
const int DEFAULT_COL_FMT = LVCFMT_CENTER;

int SetHeader(CListCtrl& list,TCHAR* pszHeader);
int InsertString(CListCtrl& list,TCHAR* pszLine,int iAt);

CmyListView::CmyListView(void) : m_nMaxLines(0),m_nRowCounts(0)
{
}

CmyListView::~CmyListView(void)
{
}

BOOL CmyListView::PreCreateWindow(CREATESTRUCT& cs)
{
	cs.style |= /*LVS_OWNERDRAWFIXED | */LVS_REPORT;

	return CListView::PreCreateWindow(cs);
}

void CmyListView::OnInitialUpdate()
{
	CListView::OnInitialUpdate();

	CListCtrl& ctrlList = GetListCtrl();
	ctrlList.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_HEADERDRAGDROP /*| LVS_EX_LABELTIP*/);
//
//#if 0
//	static const struct
//	{
//		TCHAR* szHeader;
//		int  nFormat;
//		int  nWidth;
//	} colData[] = {	{"Col1",	LVCFMT_CENTER,  100},
//					{"Col2",	LVCFMT_CENTER, 100},
//					{"Col3",	LVCFMT_CENTER, 100},
//					{"Col4",    LVCFMT_CENTER,  100}};
//
//	const int nColCount = sizeof colData / sizeof colData[0];
//
//	for (int nColumn = 0; nColumn < nColCount; nColumn++)
//	{
//		ctrlList.InsertColumn(nColumn, colData[nColumn].szHeader, colData[nColumn].nFormat,colData[nColumn].nWidth);
//	}
//#endif
//	SetHeader("Col1\tCol2\tCol3\tCol4");
//
//	TCHAR szName[100];
//#if 0
//	// fill rows of listview control
//	for(int nIndex = 0; nIndex <= 10 ; nIndex++)
//	{
//		_stprintf(szName,"%d",nIndex);
//
//		int nItem = 0;
//		int nItemInserted = ctrlList.InsertItem(LVIF_IMAGE | LVIF_PARAM | LVIF_TEXT, nIndex, szName,
//			INDEXTOSTATEIMAGEMASK(1), LVIS_STATEIMAGEMASK, nItem+1,	NULL);
//
//		for (int nColumn = 1; nColumn < nColCount; nColumn++)
//		{
//			ctrlList.SetItem(nItemInserted, nColumn, LVIF_IMAGE | LVIF_TEXT, szName, nItem+1, 0, 0, 0);
//		}
//	}
//#else
//	for(int nIndex = 0; nIndex <= 10 ; nIndex++)
//	{
//		_stprintf(szName,"%d\t%d\t%d\t%d",nIndex,nIndex,nIndex,nIndex);
//
//		InsertString(szName,nIndex);
//	}
//#endif
}

int CmyListView::SetHeader(TCHAR* pszHeader)
{
	return ::SetHeader(GetListCtrl(),pszHeader,(TCHAR*)g_pszSeparator);
}

// line 추가
// pszLine = "col1\tcol2\tcol3\t"
int CmyListView::InsertString(TCHAR* pszLine,int iAt)
{
	return ::InsertString(GetListCtrl(),pszLine,iAt,(TCHAR*)g_pszSeparator);
}

// line 삭제
int CmyListView::DeleteString(int iIndex)
{
	CListCtrl& list = GetListCtrl();

	int iRow = list.DeleteItem(iIndex);
	--m_nRowCounts;

	return iRow;
}

int SetHeader(CListCtrl& list,TCHAR* pszHeader,TCHAR* pszSeparator)
{
	int iRow = 0;
	int iCol = 0;
	TCHAR szLine[MAX_PATH];

	_tcscpy(szLine,pszHeader);

	TCHAR* pstr = NULL;
	pstr = strtok(szLine,pszSeparator);
	if(!pstr) return -1;

	while(pstr)
	{
		list.InsertColumn(iCol++, pstr, DEFAULT_COL_FMT,DEFAULT_COL_WIDTH);
		pstr = strtok(NULL,g_pszSeparator);
	};

	return iCol;
}

// line 추가
// pszLine = "col1\tcol2\tcol3\t"
int InsertString(CListCtrl& list,TCHAR* pszLine,int iAt,TCHAR* pszSeparator)
{
	int iRow = 0;
	int iCol = 0;
	TCHAR szLine[MAX_PATH];

	_tcscpy(szLine,pszLine);

	TCHAR* pstr = NULL;
	pstr = strtok(szLine,pszSeparator);
	if(!pstr) return -1;

	iRow = list.InsertItem(iAt,pstr);
	while(1)
	{
		pstr = strtok(NULL,pszSeparator);
		if(!pstr)
			break;
		list.SetItem(iRow,++iCol,LVIF_TEXT,pstr,0,0,0,0);
	};

	return iRow;
}