// test_LDTLoaderView.h : Ctest_LDTLoaderView 클래스의 인터페이스
//


#pragma once

struct LDT_Field ;

class Ctest_LDTLoaderView : public CListView
{
protected: // serialization에서만 만들어집니다.
	Ctest_LDTLoaderView();
	DECLARE_DYNCREATE(Ctest_LDTLoaderView)

// 특성입니다.
public:
	Ctest_LDTLoaderDoc* GetDocument() const;

	int  m_iRowCount;

// 작업입니다.
public:

	void FieldData(LDT_Field& ldtField,TCHAR* szBuf);

// 재정의입니다.
public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual void OnInitialUpdate(); // 생성 후 처음 호출되었습니다.

// 구현입니다.
public:
	virtual ~Ctest_LDTLoaderView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 생성된 메시지 맵 함수
protected:
	afx_msg void OnStyleChanged(int nStyleType, LPSTYLESTRUCT lpStyleStruct);
	DECLARE_MESSAGE_MAP()
public:
//	afx_msg void OnFileOpen();
protected:
	virtual void OnUpdate(CView* /*pSender*/, LPARAM /*lHint*/, CObject* /*pHint*/);
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
public:
	afx_msg void OnDropFiles(HDROP hDropInfo);
public:
	afx_msg void OnViewFind();
public:
	afx_msg void OnFileSave();
};

#ifndef _DEBUG  // test_LDTLoaderView.cpp의 디버그 버전
inline Ctest_LDTLoaderDoc* Ctest_LDTLoaderView::GetDocument() const
   { return reinterpret_cast<Ctest_LDTLoaderDoc*>(m_pDocument); }
#endif

