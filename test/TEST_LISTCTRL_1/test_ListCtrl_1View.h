// test_ListCtrl_1View.h : iCtest_ListCtrl_1View 클래스의 인터페이스
//


#pragma once

#include "GUI/myListView.h"

class Ctest_ListCtrl_1View : public CmyListView
{
protected: // serialization에서만 만들어집니다.
	Ctest_ListCtrl_1View();
	DECLARE_DYNCREATE(Ctest_ListCtrl_1View)

// 특성
public:
	Ctest_ListCtrl_1Doc* GetDocument() const;

// 작업
public:

// 재정의
	public:
	virtual void OnDraw(CDC* pDC);  // 이 뷰를 그리기 위해 재정의되었습니다.
virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:

// 구현
public:
	virtual ~Ctest_ListCtrl_1View();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 메시지 맵 함수를 생성했습니다.
protected:
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // test_ListCtrl_1View.cpp의 디버그 버전
inline Ctest_ListCtrl_1Doc* Ctest_ListCtrl_1View::GetDocument() const
   { return reinterpret_cast<Ctest_ListCtrl_1Doc*>(m_pDocument); }
#endif

