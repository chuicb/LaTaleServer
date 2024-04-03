// MainFrm.h : CMainFrame 클래스의 인터페이스
//


#pragma once

class Ctest_LDTLoaderView;

class CMainFrame : public CFrameWnd
{
	
protected: // serialization에서만 만들어집니다.
	CMainFrame();
	DECLARE_DYNCREATE(CMainFrame)

// 특성입니다.
protected:
	CSplitterWnd m_wndSplitter;
public:

	CString m_sLDTFileName;
	int m_nRowCount;

// 작업입니다.
public:

	void SetRowCount(int nCount)
	{
		m_nRowCount = nCount;
	}

	void SetLDTFileName(CString sFile)
	{
		m_sLDTFileName = sFile;
		CWnd* pWnd = m_wndDlgBar.GetDlgItem(IDC_LDT_FILENAME);
		pWnd->SetWindowText(m_sLDTFileName);
	}

// 재정의입니다.
public:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

// 구현입니다.
public:
	virtual ~CMainFrame();
	Ctest_LDTLoaderView* GetRightPane();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:  // 컨트롤 모음이 포함된 멤버입니다.
	CStatusBar  m_wndStatusBar;
	CToolBar    m_wndToolBar;
	CReBar      m_wndReBar;
	CDialogBar      m_wndDlgBar;

// 생성된 메시지 맵 함수
protected:
	afx_msg void OnUpdateIndicator_RowCount(CCmdUI *pCmdUI);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnUpdateViewStyles(CCmdUI* pCmdUI);
	afx_msg void OnViewStyle(UINT nCommandID);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnViewFind();
};


