#pragma once
#include "afxcmn.h"


// CPage_Map 대화 상자입니다.

class CPage_Map : public CPropertyPage
{
	DECLARE_DYNAMIC(CPage_Map)

public:
	CPage_Map();
	virtual ~CPage_Map();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_PAGE_MAP };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedMapLoadLdt();
	afx_msg void OnBnClickedMapUpload();
	afx_msg void OnBnClickedMapGetDb();
	CListCtrl m_ctrlLDTContents;
	int m_iLDTCount;
	CListCtrl m_ctrlDestination;
	int m_iDBCount;
};
