// test_ListCtrl_1.h : test_ListCtrl_1 응용 프로그램에 대한 주 헤더 파일
//
#pragma once

#ifndef __AFXWIN_H__
	#error PCH에서 이 파일을 포함하기 전에 'stdafx.h'를 포함하십시오.
#endif

#include "resource.h"       // 주 기호


// Ctest_ListCtrl_1App:
// 이 클래스의 구현에 대해서는 test_ListCtrl_1.cpp을 참조하십시오.
//

class Ctest_ListCtrl_1App : public CWinApp
{
public:
	Ctest_ListCtrl_1App();


// 재정의
public:
	virtual BOOL InitInstance();

// 구현
	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()
};

extern Ctest_ListCtrl_1App theApp;
