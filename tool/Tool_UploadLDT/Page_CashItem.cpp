// Page_CashItem.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Tool_UploadLDT.h"
#include "Page_CashItem.h"
#include ".\page_cashitem.h"


// CPage_CashItem 대화 상자입니다.

IMPLEMENT_DYNAMIC(CPage_CashItem, CPropertyPage)
CPage_CashItem::CPage_CashItem()
	: CPropertyPage(CPage_CashItem::IDD)
	, m_iLDTCount(0)
	, m_iDBCount(0)
{
}

CPage_CashItem::~CPage_CashItem()
{
}

void CPage_CashItem::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MAP_LDT, m_ctrlLDTContents);
	DDX_Text(pDX, IDC_LDT_COUNT, m_iLDTCount);
	DDX_Control(pDX, IDC_MAP_DB, m_ctrlDestination);
	DDX_Text(pDX, IDC_DB_COUNT, m_iDBCount);
}


BEGIN_MESSAGE_MAP(CPage_CashItem, CPropertyPage)
	ON_BN_CLICKED(IDC_MAP_UPLOAD, OnBnClickedMapUpload)
	ON_BN_CLICKED(IDC_MAP_LOAD_LDT, OnBnClickedMapLoadLdt)
	ON_BN_CLICKED(IDC_MAP_GET_DB, OnBnClickedMapGetDb)
	ON_BN_CLICKED(IDC_MAP_DELETE_DB, OnBnClickedMapDeleteDb)
END_MESSAGE_MAP()


// CPage_CashItem 메시지 처리기입니다.

void CPage_CashItem::OnBnClickedMapUpload()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CPage_CashItem::OnBnClickedMapLoadLdt()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CPage_CashItem::OnBnClickedMapGetDb()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CPage_CashItem::OnBnClickedMapDeleteDb()
{
	m_ctrlLDTContents.DeleteAllItems();
	CHeaderCtrl* pHeaderCtrl = m_ctrlLDTContents.GetHeaderCtrl();
	int nCount = pHeaderCtrl->GetItemCount();
	for (int i=0;i < nCount;i++)
	{
		pHeaderCtrl->DeleteItem(0);
	}

	m_ctrlDestination.DeleteAllItems();
	pHeaderCtrl = m_ctrlDestination.GetHeaderCtrl();
	nCount = pHeaderCtrl->GetItemCount();
	for (i=0;i < nCount;i++)
	{
		pHeaderCtrl->DeleteItem(0);
	}

	//m_sLDTFilePath.Empty();
	//m_sDestinaion.Empty();

	m_iLDTCount= m_ctrlLDTContents.GetItemCount();
	m_iDBCount = m_ctrlDestination.GetItemCount();
	UpdateData(FALSE);
}
