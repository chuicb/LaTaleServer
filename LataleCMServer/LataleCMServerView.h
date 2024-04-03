// LataleCMServerView.h : iCLataleCMServerView 클래스의 인터페이스
//


#pragma once


class CLataleCMServerView : public CFormView
{
protected: // serialization에서만 만들어집니다.
	CLataleCMServerView();
	DECLARE_DYNCREATE(CLataleCMServerView)

public:
	enum{ IDD = IDD_LATALECMSERVER_FORM };

// 특성
public:
	CLataleCMServerDoc* GetDocument() const;

// 작업
public:

// 재정의
	public:
virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원
	virtual void OnInitialUpdate(); // 생성 후 처음 호출되었습니다.

// 구현
public:
	virtual ~CLataleCMServerView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 메시지 맵 함수를 생성했습니다.
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedStart();
	afx_msg void OnBnClickedStop();
};

#ifndef _DEBUG  // LataleCMServerView.cpp의 디버그 버전
inline CLataleCMServerDoc* CLataleCMServerView::GetDocument() const
   { return reinterpret_cast<CLataleCMServerDoc*>(m_pDocument); }
#endif

