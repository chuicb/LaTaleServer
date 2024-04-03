// test_DlgBoxInConsole.cpp : 콘솔 응용 프로그램에 대한 진입점을 정의합니다.
//

#include "stdafx.h"

#include "resource.h"

#define BUFSIZE		128

BOOL CALLBACK DlgProc(HWND hDlg,UINT uMsg,WPARAM wParam,LPARAM lParam);
void AddStringToListBox(HWND hDlg,TCHAR* pszFmt,...);
void DisplayText2(HWND hDlg,TCHAR* pszBuf);
void RefreshListCount(HWND hDlg);

int _tmain(int argc, _TCHAR* argv[])
{
	HMODULE hModule = GetModuleHandle(NULL);
		
	int iReturn = DialogBox(hModule,MAKEINTRESOURCE(IDD_DIALOG1),NULL,DlgProc);

	if(iReturn < 0)
	{
		DWORD dwError = GetLastError();

		dwError = 0;
	}
	return 0;
}

BOOL CALLBACK DlgProc(HWND hDlg,UINT uMsg,WPARAM wParam,LPARAM lParam)
{
	static char buf[BUFSIZE+1] = {0,};
	static HWND hEdit;

	switch(uMsg) 
	{
	case WM_INITDIALOG:
		{
			SendDlgItemMessage(hDlg, IDC_EDIT1,EM_SETLIMITTEXT,BUFSIZE,0);

			return TRUE;
		}
		break;
	case WM_COMMAND:
		switch(LOWORD(wParam) )
		{
		case IDOK:
			{
				GetDlgItemText(hDlg,IDC_EDIT1,buf,BUFSIZE+1);
				SendMessage(hEdit,EM_SETSEL,0,-1);
				
				DisplayText2(hDlg,buf);
				AddStringToListBox(hDlg,"LB=[%s]",buf);

				return TRUE;
			}
			break;
		case IDCANCEL:
			{
				EndDialog(hDlg,0);
				return TRUE;
			}
			break;
		case IDC_CLEARALL:
			{
				SendDlgItemMessage(hDlg, IDC_LIST1,LB_RESETCONTENT,0,0);
				RefreshListCount(hDlg);
			}
			break;
		default:
			break;
		}
	default:
		break;
	}

	return FALSE;
}

void AddStringToListBox(HWND hDlg,TCHAR* pszFmt,...)
{
	va_list arg;
	va_start(arg,pszFmt);
	char buf[BUFSIZE*2];
	vsprintf(buf,pszFmt,arg);
	va_end(arg);

	SendDlgItemMessage(hDlg, IDC_LIST1,LB_ADDSTRING,0,(LPARAM)buf);

	RefreshListCount(hDlg);
}


void DisplayText2(HWND hDlg,TCHAR* pszBuf)
{
	HWND hEdit2 = GetDlgItem(hDlg,IDC_EDIT2);
	if(hEdit2 == NULL)
	{
		DWORD dwError = GetLastError();
		return;
	}

	int nLen = GetWindowTextLength(hEdit2);
	SendMessage(hEdit2,EM_SETSEL,nLen,nLen);					// append to EOF
	SendMessage(hEdit2,EM_REPLACESEL,FALSE,(LPARAM)pszBuf);
}

void RefreshListCount(HWND hDlg)
{
	//HWND hListBox = GetDlgItem(hDlg,IDC_LIST1);
	//if(hListBox == NULL)
	//{
	//	return;
	//}
	//int nCount = SendMessage(hListBox,LB_GETCOUNT,0,0);
	int nCount = SendDlgItemMessage(hDlg, IDC_LIST1,LB_GETCOUNT,0,0);

	//HWND hStaticCount = GetDlgItem(hDlg,IDC_COUNT);
	//if(hStaticCount == NULL)
	//	return;

	char szTemp[10];
	sprintf(szTemp,"%d",nCount);
	//SendMessage(hStaticCount,WM_SETTEXT,0,(LPARAM)szTemp);
	SendDlgItemMessage(hDlg, IDC_COUNT,WM_SETTEXT,0,(LPARAM)szTemp);
}

