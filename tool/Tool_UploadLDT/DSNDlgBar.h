#pragma once


// CDSNDlgBar 대화 상자입니다.

class CDSNDlgBar : public CDialog
{
	DECLARE_DYNAMIC(CDSNDlgBar)

public:
	CDSNDlgBar(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDSNDlgBar();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOGBAR };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CString m_sLDTPath;
	CString m_sDBIP;
	CString m_sDB_ID;
	CString m_sDB_PW;
	afx_msg void OnBnClickedDsndlgSave();
	afx_msg void OnBnClickedDsndlgGetpath();
};
