#pragma once
//========================================================================
// Minidump.h : This is a crash trapper - similar to a UNIX style core dump
//
// Part of the GameCode Application
//
// GameCode is the sample application that encapsulates much of the source code
// discussed in "Game Coding Complete" by Mike McShaffry, published by
// Paraglyph Press. 
//
// If this source code has found it's way to you, and you think it has helped you
// in any way, do the author a favor and buy a new copy of the book - there are 
// detailed explanations in it that compliment this code well. Buy a copy at Amazon.com
// by clicking here: http://www.amazon.com/exec/obidos/ASIN/1932111751/gamecodecompl-20/
//
// There's also a companion web site at http://www.mcshaffry.com/GameCode/portal.php
//
// (c) Copyright 2003 Michael L. McShaffry
//
// This work is licensed under the Creative Commons Attribution-ShareAlike License. 
// To view a copy of this license, visit http://creativecommons.org/licenses/by-sa/1.0/ 
// or send a letter to:
//      Creative Commons
//      559 Nathan Abbott Way
//      Stanford, California 94305, USA.
//
//========================================================================

#include <Tlhelp32.h>
#include "dbghelp.h"

#include <list>

class MiniDumper
{
protected:
	static MiniDumper *gpDumper;
	static LONG WINAPI Handler( struct _EXCEPTION_POINTERS *pExceptionInfo );

	_EXCEPTION_POINTERS *m_pExceptionInfo;
	time_t m_lTime;

	TCHAR m_szDumpPath[MAX_PATH];
	TCHAR m_szAppPath[MAX_PATH];
	TCHAR m_szAppBaseName[MAX_PATH];
	LONG WriteMiniDump(_EXCEPTION_POINTERS *pExceptionInfo );
	BOOL m_bHeadless;

	virtual void VSetDumpFileName(void);
	virtual MINIDUMP_USER_STREAM_INFORMATION *VGetUserStreamArray() { return NULL; }
	virtual const TCHAR *VGetUserMessage() { return NULL; }

public:
	MiniDumper(bool headless);
};

class ModuleEntry
{
protected:
	MODULEENTRY32 m_me32;
	TCHAR *m_pFileVersionInfo;
	TCHAR *m_pProductVersion;

	void ReadFileVersionInfo(void);
	void FindProductVersion(void);

public:
	ModuleEntry(const MODULEENTRY32 &me);
	const MODULEENTRY32 *Get() const { return &m_me32; }
	const TCHAR *GetProductVersion() const { return m_pProductVersion; }
	~ModuleEntry();
};

#define USER_DATA_BUFFER_SIZE (4096)


#ifdef UNICODE
	#define _tcssprintf wsprintf
	#define tcsplitpath _wsplitpath
#else
	#define _tcssprintf sprintf
	#define tcsplitpath _splitpath
#endif


/*
 *	
	MiniDump 활용 

		해당 실행 파일을 실행하면 오류가 발생한다.
		오류 상황을 Dump 파일로 저장한다.
		해당 dump 파일을 VS.NET에서 연다.
		F5 클릭하고, sln 파일로 dump 파일 옆에 저장한다. ==> 디버그 가능

	오류 유발 코드(테스트)

		#include "MiniDump.h"

		MiniDumper g_MiniDumper(true);

		int _tmain(int argc, _TCHAR* argv[])
		{
			*(int*)0 = 12;
			return 0;
		}

	Debug 버전 설정 

		기본값 사용

	Release 버전 설정

		디버깅 정보 형식 - 프로그램 데이터베이스(/Zi)
		최적화 - 사용하지 않음(/Od)						// 정확한 오류위치를 찾기 위함. 최적화시 위치 부정확해짐.


	관련 정보 

		디버깅 : ms-help://MS.VSCC.2003/MS.MSDNQTR.2003FEB.1042/vsdebug/html/vc_Debugging_Your_Application_home_page.htm
 */