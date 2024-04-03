// Tool_UploadLDT.h : main header file for the Tool_UploadLDT application
//
#pragma once

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols


// CTool_UploadLDTApp:
// See Tool_UploadLDT.cpp for the implementation of this class
//

class CTool_UploadLDTApp : public CWinApp
{
public:
	CTool_UploadLDTApp();


// Overrides
public:
	virtual BOOL InitInstance();

// Implementation
	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()
};

extern CTool_UploadLDTApp theApp;