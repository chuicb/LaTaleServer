// Tool_Notice.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "Tool_Notice.h"
#include "Tool_NoticeDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CTool_NoticeApp

BEGIN_MESSAGE_MAP(CTool_NoticeApp, CWinApp)
	ON_COMMAND(ID_HELP, &CWinApp::OnHelp)
END_MESSAGE_MAP()


// CTool_NoticeApp construction

CTool_NoticeApp::CTool_NoticeApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}


// The one and only CTool_NoticeApp object

CTool_NoticeApp theApp;


// CTool_NoticeApp initialization

BOOL CTool_NoticeApp::InitInstance()
{
	CWinApp::InitInstance();

	AfxEnableControlContainer();

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	// of your final executable, you should remove from the following
	// the specific initialization routines you do not need
	// Change the registry key under which our settings are stored
	// TODO: You should modify this string to be something appropriate
	// such as the name of your company or organization
	SetRegistryKey(_T("Local AppWizard-Generated Applications"));

	CTool_NoticeDlg dlg;
	m_pMainWnd = &dlg;
	INT_PTR nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with Cancel
	}

	// Since the dialog has been closed, return FALSE so that we exit the
	//  application, rather than start the application's message pump.
	return FALSE;
}
