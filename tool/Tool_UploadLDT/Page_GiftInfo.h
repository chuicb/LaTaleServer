#pragma once
#include "afxcmn.h"


// CPage_GiftInfo 대화 상자입니다.

class CPage_GiftInfo : public CPropertyPage
{
	DECLARE_DYNAMIC(CPage_GiftInfo)

public:
	CPage_GiftInfo();
	virtual ~CPage_GiftInfo();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_PAGE_GIFTINFO };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedGiftinfoLoadLdt();
	afx_msg void OnBnClickedGiftinfoUpload();
	afx_msg void OnBnClickedGiftinfoGetDb();
	afx_msg void OnBnClickedGiftinfoDeleteDb();
	CListCtrl m_ctrlLDTContents;
	int m_iLDTCount;
	CListCtrl m_ctrlDestination;
	int m_iDBCount;
};
