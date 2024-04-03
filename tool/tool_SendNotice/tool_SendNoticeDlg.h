// tool_SendNoticeDlg.h : 헤더 파일
//

#pragma once


#include "Connect2MS.h"

// Ctool_SendNoticeDlg 대화 상자
class Ctool_SendNoticeDlg : public CDialog
{
// 생성
public:
	Ctool_SendNoticeDlg(CWnd* pParent = NULL);	// 표준 생성자

// 대화 상자 데이터
	enum { IDD = IDD_TOOL_SENDNOTICE_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원


// 구현
protected:
	HICON m_hIcon;

	// 메시지 맵 함수를 생성했습니다.
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	short m_usPort;
	CString m_sMsg;
	afx_msg void OnBnClickedSend();
	afx_msg void OnBnClickedClear();
	CString m_sIP;
	afx_msg void OnBnClickedCancel();
	short m_iWorldID;
	short m_iServerID;
	int m_iDisplaySecond;
	int m_iOptions;

	CConnect2MS m_Connector;

	afx_msg void OnBnClickedConnect();
	afx_msg void OnBnClickedDisconnect();
	afx_msg void OnTimer(UINT nIDEvent);
};
