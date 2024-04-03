// test_LDTLoaderDoc.cpp : Ctest_LDTLoaderDoc 클래스의 구현
//

#include "stdafx.h"
#include "test_LDTLoader.h"

#include "test_LDTLoaderDoc.h"
#include "test_LDTLoaderView.h"

#include "SPLDTFile_2.h"


#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// Ctest_LDTLoaderDoc

IMPLEMENT_DYNCREATE(Ctest_LDTLoaderDoc, CDocument)

BEGIN_MESSAGE_MAP(Ctest_LDTLoaderDoc, CDocument)
	ON_COMMAND(ID_FILE_OPEN, &Ctest_LDTLoaderDoc::OnFileOpen)
	ON_COMMAND(ID_FILE_PAGE_SETUP, &Ctest_LDTLoaderDoc::OnFilePageSetup)
END_MESSAGE_MAP()


// Ctest_LDTLoaderDoc 생성/소멸

Ctest_LDTLoaderDoc::Ctest_LDTLoaderDoc() 
{
	m_pLDTFile = NULL;

}

Ctest_LDTLoaderDoc::~Ctest_LDTLoaderDoc()
{
	if(m_pLDTFile)
		delete m_pLDTFile;
}

BOOL Ctest_LDTLoaderDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: 여기에 재초기화 코드를 추가합니다.
	// SDI 문서는 이 문서를 다시 사용합니다.

	return TRUE;
}




// Ctest_LDTLoaderDoc serialization

void Ctest_LDTLoaderDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		SaveToExcelFile(ar.m_strFileName);
	}
	else
	{
		OnFileOpen();
	}
}


// Ctest_LDTLoaderDoc 진단

#ifdef _DEBUG
void Ctest_LDTLoaderDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void Ctest_LDTLoaderDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// Ctest_LDTLoaderDoc 명령

void Ctest_LDTLoaderDoc::OnFilePageSetup()
{
	OnFileOpen();
}

void Ctest_LDTLoaderDoc::OnFileOpen()
{
	CFileDialog dlg(TRUE,"*.ldt","\\\\belos\\Resource\\Client\\Data\\LDT\\*.ldt",0,"*.ldt");

	if(IDOK != dlg.DoModal())
	{
		return;
	}

	CWaitCursor wait;

	CString sLDTFile = dlg.GetPathName();

	LoadLDTFile(sLDTFile);
}


bool Ctest_LDTLoaderDoc::LoadLDTFile(CString& sLDTFile)
{
	SetTitle(sLDTFile);

	((CMainFrame*)AfxGetMainWnd())->SetLDTFileName(sLDTFile);

	if(!m_pLDTFile)
	{
		m_pLDTFile = new SPLDTFile;
	}


	if(m_pLDTFile)
	{
		SPStream* pStream;	
		pStream = new SPFileStream(sLDTFile);

		if(m_pLDTFile->LoadLDTFile(pStream))
		{
			UpdateAllViews(NULL,1);
		}

		pStream->Release();
	}

	return true;
}


void Ctest_LDTLoaderDoc::SaveToExcelFile(const CString& sExcelFile)
{
	MessageBox(NULL,sExcelFile,"",MB_OK);

	Ctest_LDTLoaderView* pView = (Ctest_LDTLoaderView*)(((CMainFrame*)AfxGetMainWnd())->GetRightPane()); 

	CListCtrl& list = pView->GetListCtrl();

	CHeaderCtrl* pHeaderCtrl = list.GetHeaderCtrl();
	int nColumnCount = pHeaderCtrl->GetItemCount();

	HDITEM hdi;
	TCHAR  lpBuffer[MAX_PATH];

	hdi.mask = HDI_TEXT;
	hdi.pszText = lpBuffer;
	hdi.cchTextMax = MAX_PATH;

	CStringList m_List1;

	for (int i=0;i < nColumnCount;i++)
	{
		pHeaderCtrl->GetItem(i,&hdi);

		TRACE("Column_%d=[%s]\n",i,hdi.pszText);

		m_List1.AddTail(hdi.pszText);
	}


	TCHAR szText[MAX_PATH];
	int nRow = list.GetItemCount();

	string sDriver = "MICROSOFT EXCEL DRIVER (*.XLS)"; // exactly the same name as in the ODBC-Manager

	CString sSql;


	try
	{
		TCHAR szBuf[1000];
		sprintf(szBuf,"DRIVER={%s};DSN='';FIRSTROWHASNAMES=1;READONLY=FALSE;CREATE_DB=\"%s\";DBQ=%s",
			sDriver.c_str(), sExcelFile, sExcelFile);

		//if(m_db.DriverConnect(szBuf))
		{
			// Create table structure
			sSql = "CREATE TABLE demo (";

			int a = 0;
			POSITION pos = m_List1.GetHeadPosition();
			while(pos != NULL )
			{
				if(a != 0)
					sSql += " , ";

				sSql += m_List1.GetNext(pos);
				sSql += " TEXT";

				++a;
			}
			
			sSql += ")";


			//bool bOK = m_db.ExecuteDirect((LPSTR)(LPCTSTR)sSql);


			//if(bOK)
			{

				for (int i=0;i < nRow;i++)
				{
					for (int j=0;j < nColumnCount;j++)
					{
						list.GetItemText(i,j,szText,MAX_PATH);
						TRACE("Row_%d_%d=[%s]\n",i,j,szText);
					}
				}
			}

			//// Insert data
			//sSql = "INSERT INTO demo (Name,Age) VALUES ('Bruno Brutalinsky',45)";
			//m_db.ExecuteDirect((char*)sSql.c_str());

			//sSql = "INSERT INTO demo (Name,Age) VALUES ('Fritz Pappenheimer',30)";
			//m_db.ExecuteDirect((char*)sSql.c_str());

			//sSql = "INSERT INTO demo (Name,Age) VALUES ('Hella Wahnsinn',28)";
			//m_db.ExecuteDirect((char*)sSql.c_str());

			//m_db.Disconnect();
		}
	}
	catch(...)
	{
		//printf("Driver not installed: %s",sDriver);
	}

}