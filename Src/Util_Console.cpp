// Util_Console.cpp

#include "StdAfx.h"
#include "Util_Console.h"

HANDLE g_hStdout = INVALID_HANDLE_VALUE; 

bool Console_Write(HANDLE hConsole,int x,int y,TCHAR* pszStr)
{
	if(hConsole == INVALID_HANDLE_VALUE)
	{
		return false;
	}

	CONSOLE_SCREEN_BUFFER_INFO csbiInfo; 
	if(!GetConsoleScreenBufferInfo(hConsole, &csbiInfo)) 
	{
		return false;
	}

	csbiInfo.dwCursorPosition.X = x; 
	csbiInfo.dwCursorPosition.Y = y; 

	if(!SetConsoleCursorPosition(hConsole,csbiInfo.dwCursorPosition)) 
	{
		return false;
	}

	DWORD cWritten = 0; 

	if(!WriteFile(hConsole,pszStr,lstrlen(pszStr),&cWritten,NULL))
	{
		return false;
	}

	if(lstrlen(pszStr) != cWritten)
		return false;

	return true;
}

// 전체 내용 지움
void Console_Clear(HANDLE hConsole)
{
	COORD coordScreen = { 0, 0 };    // home for the cursor 
	DWORD cCharsWritten;
	CONSOLE_SCREEN_BUFFER_INFO csbiInfo; 
	DWORD dwConSize;

	// Get the number of character cells in the current buffer. 
	if( !GetConsoleScreenBufferInfo( hConsole, &csbiInfo ))
		return;

	dwConSize = csbiInfo.dwSize.X * csbiInfo.dwSize.Y;

	// Fill the entire screen with blanks.
	if( !FillConsoleOutputCharacter( hConsole, (TCHAR) ' ',dwConSize, coordScreen, &cCharsWritten ))
		return;

	// Get the current text attribute.
	if( !GetConsoleScreenBufferInfo( hConsole, &csbiInfo ))
		return;

	// Set the buffer's attributes accordingly.
	if( !FillConsoleOutputAttribute( hConsole, csbiInfo.wAttributes,dwConSize, coordScreen, &cCharsWritten ))
		return;

	// Put the cursor at its home coordinates.
	SetConsoleCursorPosition( hConsole, coordScreen );
}

// x,y 이후의 모든 내용 지움
void Console_Clear(HANDLE hConsole,int x, int y)
{
	COORD coordScreen = { x, y };    // home for the cursor 
	DWORD cCharsWritten;
	CONSOLE_SCREEN_BUFFER_INFO csbiInfo; 
	DWORD dwConSize;

	// Get the number of character cells in the current buffer. 
	if( !GetConsoleScreenBufferInfo( hConsole, &csbiInfo ))
		return;

	dwConSize = csbiInfo.dwSize.X * csbiInfo.dwSize.Y - (x + y*csbiInfo.dwSize.X);

	// Fill the entire screen with blanks.
	if( !FillConsoleOutputCharacter( hConsole, (TCHAR) ' ',dwConSize, coordScreen, &cCharsWritten ))
		return;

	// Get the current text attribute.
	if( !GetConsoleScreenBufferInfo( hConsole, &csbiInfo ))
		return;

	// Set the buffer's attributes accordingly.
	if( !FillConsoleOutputAttribute( hConsole, csbiInfo.wAttributes,dwConSize, coordScreen, &cCharsWritten ))
		return;

	// Put the cursor at its home coordinates.
	SetConsoleCursorPosition( hConsole, coordScreen );
}

bool Console_GetCursorPos(HANDLE hConsole, int& x, int& y)
{
	CONSOLE_SCREEN_BUFFER_INFO csbiInfo; 

	if( !GetConsoleScreenBufferInfo( hConsole, &csbiInfo ))
		return false;

	x = csbiInfo.dwCursorPosition.X;
	y = csbiInfo.dwCursorPosition.Y;

	return true;
}
