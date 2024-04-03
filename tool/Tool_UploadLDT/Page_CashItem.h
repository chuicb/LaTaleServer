#pragma once
#include "afxcmn.h"


// CPage_CashItem 대화 상자입니다.

class CPage_CashItem : public CPropertyPage
{
	DECLARE_DYNAMIC(CPage_CashItem)

public:
	CPage_CashItem();
	virtual ~CPage_CashItem();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_PAGE_ITEM_CASH };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedMapUpload();
	afx_msg void OnBnClickedMapLoadLdt();
	afx_msg void OnBnClickedMapGetDb();
	afx_msg void OnBnClickedMapDeleteDb();
	CListCtrl m_ctrlLDTContents;
	int m_iLDTCount;
	CListCtrl m_ctrlDestination;
	int m_iDBCount;
};
