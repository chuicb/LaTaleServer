#include "StdAfx.h"
#include "IDCInfo.h"


int			g_nIDCCount = 0;
INFO_IDC	g_infoIDC[IDCINFO_MAX_IDC];

CIDCInfo::CIDCInfo(void)
{
}

CIDCInfo::~CIDCInfo(void)
{
}

bool CIDCInfo::Init()
{
	return true;
}

void CIDCInfo::Exit()
{

}

bool CIDCInfo::Load(TCHAR* pszInfoFile)
{
	if(!pszInfoFile)
		return false;



	return true;
}

bool CIDCInfo::LoadIniFile(TCHAR* pszInfoFile)
{
	if(!pszInfoFile)
		return false;


	ZeroMemory(&g_infoIDC,sizeof(g_infoIDC));

	TCHAR	szSection[MAX_PATH];
	TCHAR*	pszEntry_Name = "NAME";
	TCHAR*	pszEntry_IP= "IP";
	TCHAR*	pszEntry_PORT= "PORT";

	TCHAR	szNAME[IDCINFO_MAX_LEN_NAME],szIP[IDCINFO_MAX_LEN_IP];
	int		iPort;

	g_nIDCCount = GetPrivateProfileInt("Global","IDCCount",0,pszInfoFile);
	g_nIDCCount = min(g_nIDCCount,IDCINFO_MAX_IDC);

	for (int i=1;i<=g_nIDCCount;++i)
	{
		_stprintf(szSection,"IDC_%d",i);

		GetPrivateProfileString(szSection,pszEntry_Name,"",szNAME,IDCINFO_MAX_LEN_NAME,pszInfoFile);
		GetPrivateProfileString(szSection,pszEntry_IP,"",szIP,IDCINFO_MAX_LEN_IP,pszInfoFile);
		iPort = GetPrivateProfileInt(szSection,pszEntry_PORT,0,pszInfoFile);

		if(iPort > 0 && szIP[0] != NULL)
		{
			g_infoIDC[i-1].iIDC_ID = i;
			_tcsncpy(g_infoIDC[i-1].szIDCName,szNAME,IDCINFO_MAX_LEN_NAME);
			_tcsncpy(g_infoIDC[i-1].szIP,szIP,IDCINFO_MAX_LEN_IP);
			g_infoIDC[i-1].iPort = iPort;
		}
	}

/*

	[Global]
	IDCCount = 3

	[IDC_1]
	name = test1
	IP=127.0.0.1
	PORT=9001

	[IDC_2]
	name = test2
	IP=127.0.0.1
	PORT=9001

	[IDC_3]
	name = test3
	IP=127.0.0.1
	PORT=9001
*/
	return true;
}

bool CIDCInfo::Iterate(CTreeListCtrl* pTreeCtrl)
{
	if(!pTreeCtrl)
		return false;


	TCHAR szPort[10];

	for (int i=0;i<g_nIDCCount;++i)
	{
		if(g_infoIDC[i].iIDC_ID > 0)
		{
			g_infoIDC[i].hTreePos = pTreeCtrl->InsertItem(g_infoIDC[i].szIDCName,0,0,TVI_ROOT);
			pTreeCtrl->Expand(g_infoIDC[i].hTreePos,TVE_EXPAND);

			pTreeCtrl->SetItem(g_infoIDC[i].hTreePos,1,TVIF_TEXT,g_infoIDC[i].szIP,0,0,0,0,0);

			_itoa(g_infoIDC[i].iPort,szPort,10);
			pTreeCtrl->SetItem(g_infoIDC[i].hTreePos,2,TVIF_TEXT,szPort,0,0,0,0,0);

			pTreeCtrl->SetCheck(g_infoIDC[i].hTreePos);
		}
	}

	return true;
}

// 모든 상태를 체크함
void CIDCInfo::CheckAll(CTreeListCtrl* pTreeCtrl,BOOL bValue)
{
	if(!pTreeCtrl) return; 

	//UINT i, uCount = pTreeCtrl->GetVisibleCount();
	//HTREEITEM hItem = pTreeCtrl->GetFirstVisibleItem();
	//for (i=0;i < uCount;i++)
	//{
	//	ASSERT(hItem != NULL);
	//	pTreeCtrl->SetCheck(hItem,bValue);
	//	hItem = pTreeCtrl->GetNextVisibleItem(hItem);
	//}

	for (int i=0;i<g_nIDCCount;++i)
	{
		if(g_infoIDC[i].hTreePos)
		{
			pTreeCtrl->SetCheck(g_infoIDC[i].hTreePos,bValue);
		}
	}
}

// 현재 체크 상태를 모두 반전시킴
void CIDCInfo::InverseAllCheckState(CTreeListCtrl* pTreeCtrl)
{
	if(!pTreeCtrl) return; 
	//UINT i, uCount = pTreeCtrl->GetVisibleCount();
	//HTREEITEM hItem = pTreeCtrl->GetFirstVisibleItem();
	//for (i=0;i < uCount;i++)
	//{
	//	ASSERT(hItem != NULL);
	//	pTreeCtrl->SetCheck(hItem,!pTreeCtrl->GetCheck(hItem));
	//	hItem = pTreeCtrl->GetNextVisibleItem(hItem);
	//}
	for (int i=0;i<g_nIDCCount;++i)
	{
		if(!g_infoIDC[i].hTreePos)
		{
			pTreeCtrl->SetCheck(g_infoIDC[i].hTreePos,!pTreeCtrl->GetCheck(g_infoIDC[i].hTreePos));
		}
	}
}
