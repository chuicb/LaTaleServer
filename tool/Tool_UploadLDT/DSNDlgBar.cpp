// DSNDlgBar.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Tool_UploadLDT.h"
#include "DSNDlgBar.h"
#include ".\dsndlgbar.h"


// CDSNDlgBar 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDSNDlgBar, CDialog)
CDSNDlgBar::CDSNDlgBar(CWnd* pParent /*=NULL*/)
	: CDialog(CDSNDlgBar::IDD, pParent)
	, m_sLDTPath(_T(""))
	, m_sDBIP(_T(""))
	, m_sDB_ID(_T(""))
	, m_sDB_PW(_T(""))
{
}

CDSNDlgBar::~CDSNDlgBar()
{
}

void CDSNDlgBar::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDSNDlgBar, CDialog)
	ON_BN_CLICKED(IDC_DSNDLG_SAVE, OnBnClickedDsndlgSave)
	ON_BN_CLICKED(IDC_DSNDLG_GETPATH, OnBnClickedDsndlgGetpath)
END_MESSAGE_MAP()


// CDSNDlgBar 메시지 처리기입니다.

void CDSNDlgBar::OnBnClickedDsndlgSave()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CDSNDlgBar::OnBnClickedDsndlgGetpath()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}
