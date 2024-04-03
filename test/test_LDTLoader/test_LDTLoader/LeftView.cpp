// LeftView.cpp : CLeftView 클래스의 구현
//

#include "stdafx.h"
#include "test_LDTLoader.h"

#include "test_LDTLoaderDoc.h"
#include "LeftView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CLeftView

IMPLEMENT_DYNCREATE(CLeftView, CTreeView)

BEGIN_MESSAGE_MAP(CLeftView, CTreeView)
END_MESSAGE_MAP()


// CLeftView 생성/소멸

CLeftView::CLeftView()
{
	// TODO: 여기에 생성 코드를 추가합니다.
}

CLeftView::~CLeftView()
{
}

BOOL CLeftView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: CREATESTRUCT cs를 수정하여 여기에서 Window 클래스 또는 스타일을 수정합니다.

	return CTreeView::PreCreateWindow(cs);
}

void CLeftView::OnInitialUpdate()
{
	CTreeView::OnInitialUpdate();

	// TODO: TreeView를 항목으로 채우려면
	//  GetTreeCtrl()을 호출하여 해당 tree 컨트롤을 직접 액세스하십시오.


	CStringArray driveNames;
	GetDriveNames(&driveNames);
	
	InitFolders(&driveNames);
}


// CLeftView 진단

#ifdef _DEBUG
void CLeftView::AssertValid() const
{
	CTreeView::AssertValid();
}

void CLeftView::Dump(CDumpContext& dc) const
{
	CTreeView::Dump(dc);
}

Ctest_LDTLoaderDoc* CLeftView::GetDocument() // 디버그되지 않은 버전은 인라인으로 지정됩니다.
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(Ctest_LDTLoaderDoc)));
	return (Ctest_LDTLoaderDoc*)m_pDocument;
}
#endif //_DEBUG


// CLeftView 메시지 처리기


void CLeftView::GetDriveNames(CStringArray* driveArray)
{
	TCHAR drvNames[MAX_PATH] = {0,};

	::GetLogicalDriveStrings(MAX_PATH,drvNames);

	int i = 0;
	bool bBreak = true;

	int nTemp = 0;
	TCHAR szTemp[MAX_PATH] = {0,};

	while (drvNames[i]  || bBreak)
	{
		if(drvNames[i])
		{
			if( (drvNames[i] != '\\') && (drvNames[i] != '/') )
			{
				szTemp[nTemp++] = drvNames[i];
			}
			bBreak = true;
		}
		else
		{
			szTemp[nTemp] = '\0';
			driveArray->Add(szTemp);
			bBreak = false;
			nTemp = 0;
		}
		++i;
	}
}

void CLeftView::InitFolders(CStringArray* driveArray)
{
	//int nType;
	//HTREEITEM hItem;
	//CString strDriveName;
	//CTreeCtrl& ctrlTree = GetTreeCtrl();

	//for(int i=0;i<driveArray->GetSize();++i)
	//{
	//	strDriveName = driveArray->GetAt(i);
	//	nType = ::GetDriveType(strDriveName);
	//	switch(nType)
	//	{
	//	case DRIVE_REMOVABLE:
	//		hItem = DisplayDrive(strDriveName,4);
	//		InsertFolder('0',hItem);
	//		break;

	//	case DRIVE_FIXED:
	//		hItem = DisplayDrive(strDriveName,5);
	//		InsertFolder('0',hItem);
	//		break;

	//	case DRIVE_REMOTE:
	//		hItem = DisplayDrive(strDriveName,6);
	//		InsertFolder('0',hItem);
	//		break;
	//	}
	//}
}

