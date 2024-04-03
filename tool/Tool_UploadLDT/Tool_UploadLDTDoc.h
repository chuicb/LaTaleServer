// Tool_UploadLDTDoc.h : interface of the CTool_UploadLDTDoc class
//


#pragma once

class CTool_UploadLDTDoc : public CDocument
{
protected: // create from serialization only
	CTool_UploadLDTDoc();
	DECLARE_DYNCREATE(CTool_UploadLDTDoc)

// Attributes
public:

// Operations
public:

// Overrides
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);

// Implementation
public:
	virtual ~CTool_UploadLDTDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
};


