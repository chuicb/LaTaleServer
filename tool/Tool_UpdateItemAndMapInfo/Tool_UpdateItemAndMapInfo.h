// Tool_UpdateItemAndMapInfo.h : Tool_UpdateItemAndMapInfo 응용 프로그램에 대한 주 헤더 파일
//
#pragma once

#ifndef __AFXWIN_H__
	#error PCH에서 이 파일을 포함하기 전에 'stdafx.h'를 포함하십시오.
#endif

#include "resource.h"       // 주 기호


// CTool_UpdateItemAndMapInfoApp:
// 이 클래스의 구현에 대해서는 Tool_UpdateItemAndMapInfo.cpp을 참조하십시오.
//

class CTool_UpdateItemAndMapInfoApp : public CWinApp
{
public:
	CTool_UpdateItemAndMapInfoApp();


// 재정의
public:
	virtual BOOL InitInstance();

// 구현
	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()
};

extern CTool_UpdateItemAndMapInfoApp theApp;
