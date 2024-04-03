// Tool_UploadLDTView.h : interface of the CTool_UploadLDTView class
//


#pragma once

#include "BaseSheet.h"

#include "Page_CashItem.h"
#include "Page_Item.h"
#include "Page_Map.h"
#include "Page_GiftInfo.h"

class CTool_UploadLDTView : public CView
{
protected: // create from serialization only
	CTool_UploadLDTView();
	DECLARE_DYNCREATE(CTool_UploadLDTView)

// Attributes
public:
	CTool_UploadLDTDoc* GetDocument() const;

	CBaseSheet* m_pSheet;

	CPage_Item* m_pPage_Item;
	CPage_CashItem* m_pPage_CashItem;
	CPage_Map* m_pPage_Map;
	CPage_GiftInfo* m_pPage_GiftInfo;


// Operations
public:

	CBaseSheet*		GetBaseSheet()		{ return m_pSheet;}

// Overrides
	public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:

// Implementation
public:
	virtual ~CTool_UploadLDTView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext = NULL);
	virtual void OnInitialUpdate();
	afx_msg void OnOptionSet();
};

#ifndef _DEBUG  // debug version in Tool_UploadLDTView.cpp
inline CTool_UploadLDTDoc* CTool_UploadLDTView::GetDocument() const
   { return reinterpret_cast<CTool_UploadLDTDoc*>(m_pDocument); }
#endif

