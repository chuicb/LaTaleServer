#pragma once
#include "afxcmn.h"


// CPage_Item 대화 상자입니다.

class CPage_Item : public CPropertyPage
{
	DECLARE_DYNAMIC(CPage_Item)

public:
	CPage_Item();
	virtual ~CPage_Item();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_PAGE_ITEM };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedItemcashUpload();
	afx_msg void OnBnClickedItemcashLoadLdt();
	afx_msg void OnBnClickedItemcashGetDb();
	afx_msg void OnBnClickedItemcashDeleteDb();
	CListCtrl m_ctrlLDTContents;
	int m_iLDTCount;
	CListCtrl m_ctrlDestination;
	int m_iDBCount;
};
