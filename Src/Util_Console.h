// Util_Console.h

#pragma once

bool Console_Write(HANDLE hConsole,int x,int y,TCHAR* pszStr);
bool Console_GetCursorPos(HANDLE hConsole, int& x, int& y);

// 전체 내용 지움
void Console_Clear(HANDLE hConsole);
// x,y 이후의 모든 내용 지움
void Console_Clear(HANDLE hConsole,int x, int y);

/*
 *	

 
int _tmain(int argc, _TCHAR* argv[])
{ 
	CHAR chBuffer[256] = ""; 
	DWORD cWritten; 

	CONSOLE_SCREEN_BUFFER_INFO csbiInfo; 

	HANDLE hStdout = GetStdHandle(STD_OUTPUT_HANDLE); 
	if(hStdout == INVALID_HANDLE_VALUE)
	{
		return -1;
	}

	while (1) 
	{ 
		sprintf(chBuffer,"Tick=[%d]\n", GetTickCount());
		if(!WriteToConsole(hStdout,10,10,chBuffer))
		{
			MessageBox(NULL, "WriteFile", "Console Error", MB_OK); 
			return 1;
		}

		Sleep(1000);

		cls(hStdout);

		Sleep(1000);

	} 

	return 0;

}

 */