// myFindDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "test_LDTLoader.h"
#include "myFindDlg.h"


// CmyFindDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CmyFindDlg, CDialog)

CmyFindDlg::CmyFindDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CmyFindDlg::IDD, pParent)
	, m_sFindString(_T(""))
{

}

CmyFindDlg::~CmyFindDlg()
{
}

void CmyFindDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_FIND_STRING, m_sFindString);
}


BEGIN_MESSAGE_MAP(CmyFindDlg, CDialog)
END_MESSAGE_MAP()


// CmyFindDlg 메시지 처리기입니다.
