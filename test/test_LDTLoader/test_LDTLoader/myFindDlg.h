#pragma once


// CmyFindDlg 대화 상자입니다.

class CmyFindDlg : public CDialog
{
	DECLARE_DYNAMIC(CmyFindDlg)

public:
	CmyFindDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CmyFindDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_FIND_ITEM };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CString m_sFindString;
};
