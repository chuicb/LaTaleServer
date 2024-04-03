#pragma once



// CBaseSheet

class CBaseSheet : public CPropertySheet
{
	DECLARE_DYNAMIC(CBaseSheet)

public:
	CBaseSheet(UINT nIDCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	CBaseSheet(LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	virtual ~CBaseSheet();

	void Resize();


	CString GetLDTPath() { return m_sLDTPath;}


protected:
	DECLARE_MESSAGE_MAP()


	CRect m_rectPage;

public:
	virtual BOOL OnInitDialog();
protected:
	CString m_sLDTPath;
};


