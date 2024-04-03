// test_LDTLoaderDoc.h : Ctest_LDTLoaderDoc 클래스의 인터페이스
//


#pragma once

#include "CODBCQuery.h"

class SPLDTFile;

class Ctest_LDTLoaderDoc : public CDocument
{
protected: // serialization에서만 만들어집니다.
	Ctest_LDTLoaderDoc();
	DECLARE_DYNCREATE(Ctest_LDTLoaderDoc)

// 특성입니다.
public:

	SPLDTFile* m_pLDTFile;

	CODBCQuery m_db;


// 작업입니다.
public:

	SPLDTFile* GetLDTFile(){return m_pLDTFile;}
	void CloseLDTFile()
	{
		if(m_pLDTFile)
		{
			delete m_pLDTFile;
		}
		m_pLDTFile = NULL;
	}

	bool LoadLDTFile(CString& sLDTFile);

	void SaveToExcelFile(const CString& sExcelFile);

// 재정의입니다.
public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);

// 구현입니다.
public:
	virtual ~Ctest_LDTLoaderDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 생성된 메시지 맵 함수
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnFileOpen();
public:
	afx_msg void OnFilePageSetup();
};


