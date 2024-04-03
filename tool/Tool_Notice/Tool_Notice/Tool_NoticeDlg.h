// Tool_NoticeDlg.h : header file
//

#pragma once

#include	"../../../Common/GUI/TreeListCtrl.h"
#include "afxwin.h"
#include "afxcmn.h"


// CTool_NoticeDlg dialog
class CTool_NoticeDlg : public CDialog
{
// Construction
public:
	CTool_NoticeDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	enum { IDD = IDD_TOOL_NOTICE_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


protected:
	HICON			m_hIcon;
	HTREEITEM		m_hRoot;
	HTREEITEM		m_hSelect;
	int				m_iSelCol;
	CImageList		m_cImages;
	CString			m_sUserData;
	unsigned		m_uSelState;

	CTreeListCtrl	m_cTreeList;
	CIDCInfo		m_IDCInfo;


//////////////////////////////////////////////////////////////////////////
	DWORD			m_dwExpireTimeForT1;
	DWORD			m_dwExpireTimeForT3;

	bool			m_bNoticeStarted;
	int				m_iCurrentIndex_Sending;
	int				m_iRepeatTimes_Remained;
//////////////////////////////////////////////////////////////////////////



// Implementation
protected:

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnBnClickedIdcListEdit();
	afx_msg void OnBnClickedUnselectAll();
	afx_msg void OnBnClickedSelectAll();
	afx_msg void OnBnClickedReservationImmediately();
	afx_msg void OnBnClickedReservationReserved();
	afx_msg void OnBnClickedMsgDown();
	afx_msg void OnBnClickedMsgDelete();
	afx_msg void OnBnClickedMsgUp();
	afx_msg void OnBnClickedMsgAdd();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBnClickedNoticeStop();
	afx_msg void OnBnClickedNoticeStart();
	afx_msg void OnDestroy();
	afx_msg void OnBnClickedConnectToSelectedIdc();
	afx_msg void OnBnClickedDisconnectFromSelectedIdc();
	afx_msg void OnBnClickedGetWorldlist();

public:
	CTreeListCtrl& GetTreeCtrl(){return m_cTreeList;}

	void OnCheck(int iID);
	void OnReturn        (NMHDR* pNMHDR, LRESULT* pResult);
	void OnSelChanged    (NMHDR* pNMHDR, LRESULT* pResult);
	void OnColumnClick   (NMHDR* pNMHDR, LRESULT* pResult);
	void OnItemExpanded  (NMHDR* pNMHDR, LRESULT* pResult);
	void OnEndLabelEdit	 (NMHDR* pNMHDR, LRESULT* pResult);
	void OnBeginLabelEdit(NMHDR* pNMHDR, LRESULT* pResult);


	bool TSList_Load(TCHAR* pszListFile = "TS_List.ini");
	bool TSList_Save(TCHAR* pszListFile = "TS_List.ini");


	void Notice_Step1();					// Step_1 entering...
	void Notice_Step2();					// Step_2 entering...
	bool Notice_Step2_SendNextMsg();		// Step_2 sending...
	void Notice_Step3();				

	bool Notice_Stop();

	//bool Notice_Start();

	void EnableWindow_ReservationType(BOOL bValue = TRUE);

public:
	CListBox m_ctrlMsgList;
	CString m_sMsg;
	int m_iTime_T1;
	int m_iTime_T2;
	int	m_iTime_T3;
	int m_iRepeatTimes;
	CComboBox m_ctrlOption;
	BOOL m_iReservationType;
	int m_iReservationCounting;
	CProgressCtrl m_ctrlProgress_ReservedTime;
	CProgressCtrl m_ctrlProgress_RepeatPeriod;

public:
	CListBox m_ctrlSendLog;
public:
	int m_iRepeatWaitCounting;
public:
	afx_msg void OnEnChangeRepeatwaitCounting();
};
