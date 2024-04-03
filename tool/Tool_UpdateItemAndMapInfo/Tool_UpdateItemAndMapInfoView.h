// Tool_UpdateItemAndMapInfoView.h : iCTool_UpdateItemAndMapInfoView 클래스의 인터페이스
//


#pragma once

#include "CODBCQuery.h"
#include "afxcmn.h"

class CTool_UpdateItemAndMapInfoView : public CFormView
{
protected: // serialization에서만 만들어집니다.
	CTool_UpdateItemAndMapInfoView();
	DECLARE_DYNCREATE(CTool_UpdateItemAndMapInfoView)

public:
	enum{ IDD = IDD_TOOL_UPDATEITEMANDMAPINFO_FORM };

// 특성
public:
	CTool_UpdateItemAndMapInfoDoc* GetDocument() const;

// 작업
public:


private:
	
	enum {QUERY_NONE,QUERY_ITEMINFO,QUERY_MAPINFO};

	int m_iQueryType;

	// Origin
	CString m_sLDTFilePath;
	CString m_sDestinaion;

	CString m_sLDTFolder;

	int m_iLDTCount;
	int m_iDBCount;

// 재정의
public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원
	virtual void OnInitialUpdate(); // 생성 후 처음 호출되었습니다.

// 구현
public:
	virtual ~CTool_UpdateItemAndMapInfoView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	void modifyString(CString &strOri);

protected:

// 메시지 맵 함수를 생성했습니다.
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedLdtGetMapinfo();
	CListCtrl m_ctrlLDTContents;
	CListCtrl m_ctrlDestination;
	afx_msg void OnBnClickedLdtGetIteminfo();
	afx_msg void OnBnClickedDbClearall();
	afx_msg void OnBnClickedGetDbIteminfo();
	afx_msg void OnBnClickedGetDbMapinfo();
	afx_msg void OnBnClickedUpdateLdt2Db();
	afx_msg void OnBnClickedMapinfoDeleteall();
	afx_msg void OnBnClickedIteminfoDeleteall();

	BOOL m_IsTargetMapInfo;
	CString m_sDBServerInfo;
	afx_msg void OnStnClickedDbserverInfo();
	afx_msg void OnBnClickedLdtGetGiftinfo();
	afx_msg void OnBnClickedGetDbGiftinfo();
	afx_msg void OnBnClickedGiftinfoDeleteall();
	afx_msg void OnBnClickedTargetItem();
};

#ifndef _DEBUG  // Tool_UpdateItemAndMapInfoView.cpp의 디버그 버전
inline CTool_UpdateItemAndMapInfoDoc* CTool_UpdateItemAndMapInfoView::GetDocument() const
   { return reinterpret_cast<CTool_UpdateItemAndMapInfoDoc*>(m_pDocument); }
#endif

