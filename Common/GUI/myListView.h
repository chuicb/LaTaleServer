#pragma once
#include "afxcview.h"

class CmyListView :
	public CListView
{
public:
	CmyListView(void);
	virtual ~CmyListView(void);
protected:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
public:
	virtual void OnInitialUpdate();

	int SetHeader(TCHAR* pszHeader);
	int InsertString(TCHAR* pszLine,int iAt = 0);
	int DeleteString(int iIndex = 0);

	// MaxLines에 다다르면 가장 오래된 Row 삭제 또는 모든 Row 삭제
	void SetMaxLines(int nLines = 0){m_nMaxLines = nLines;}
	int GetMaxLines(){return m_nMaxLines;}

	int GetRowCount(){return m_nRowCounts;}

private:
	int m_nMaxLines;
	int m_nRowCounts;
};


extern int SetHeader(CListCtrl& list,TCHAR* pszHeader,TCHAR* pszSeparator = ",\t");
extern int InsertString(CListCtrl& list,TCHAR* pszLine,int iAt,TCHAR* pszSeparator = ",\t");
