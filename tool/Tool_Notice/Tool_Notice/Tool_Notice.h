// Tool_Notice.h : main header file for the PROJECT_NAME application
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols


// CTool_NoticeApp:
// See Tool_Notice.cpp for the implementation of this class
//

class CTool_NoticeApp : public CWinApp
{
public:
	CTool_NoticeApp();

// Overrides
	public:
	virtual BOOL InitInstance();

// Implementation

	DECLARE_MESSAGE_MAP()
};

extern CTool_NoticeApp theApp;