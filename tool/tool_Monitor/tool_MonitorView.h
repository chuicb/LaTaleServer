// tool_MonitorView.h : iCtool_MonitorView 클래스의 인터페이스
//


#pragma once
#include "afxcmn.h"


#include "Connector2MS.h"


class Ctool_MonitorView : public CFormView
{
protected: // serialization에서만 만들어집니다.
	Ctool_MonitorView();
	DECLARE_DYNCREATE(Ctool_MonitorView)

public:
	enum{ IDD = IDD_TOOL_MONITOR_FORM };

// 특성
public:
	Ctool_MonitorDoc* GetDocument() const;

// 작업
public:

	CConnector2MS m_Connector;


// 재정의
	public:
virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원
	virtual void OnInitialUpdate(); // 생성 후 처음 호출되었습니다.

// 구현
public:
	virtual ~Ctool_MonitorView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 메시지 맵 함수를 생성했습니다.
protected:
	DECLARE_MESSAGE_MAP()
public:
	CString m_sServerIP;
	int m_iServerPort;
	DWORD m_dwRefreshPeriod;
	CListCtrl m_ctrlChannelList;
	afx_msg void OnBnClickedConnect();
	afx_msg void OnTimer(UINT nIDEvent);
protected:
	virtual void OnDraw(CDC* /*pDC*/);
public:
	afx_msg void OnStnClickedDrawArea();
};

#ifndef _DEBUG  // tool_MonitorView.cpp의 디버그 버전
inline Ctool_MonitorDoc* Ctool_MonitorView::GetDocument() const
   { return reinterpret_cast<Ctool_MonitorDoc*>(m_pDocument); }
#endif

