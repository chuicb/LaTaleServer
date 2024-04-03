// DBJobQueueThread_Title.cpp

#include "StdAfx.h"

#include "pcmain.h"
#include "DBJobQueueThread.h"


#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// 타이틀 추가(DB)
// TITLE_SD_INSERT,
// CHARID			CharID;			// PC의 DB키
// UINT32			uiTitleID;		// 타이틀아이디
DEFINE_DBJOB_PROC(TITLE_SD_INSERT)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID			CharID;
	UINT32			uiTitleID;

	GETVALUE2(CharID);
	GETVALUE2(uiTitleID);

	CPCMain::Proc_TITLE_SD_INSERT(CharID, uiTitleID);
}
