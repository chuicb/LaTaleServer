#pragma once



// CServerControlPanel 폼 뷰입니다.

class CServerControlPanel : public CFormView
{
	DECLARE_DYNCREATE(CServerControlPanel)

protected:
	CServerControlPanel();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CServerControlPanel();

public:
	enum { IDD = IDD_SERVERCONTROLPANEL };
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
};


