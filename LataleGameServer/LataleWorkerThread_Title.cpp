#include "stdafx.h"

#include "LataleGameLogicThread.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"


#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// 타이틀 변경
//TITLE_CS_CHANGE,
// UINT32			uiTitleID;		// 장착할 타이틀아이디
DEFINE_PACKET_PROC2(TITLE_CS_CHANGE,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT32			uiTitleID;		// 장착할 타이틀아이디

	GETVALUE(uiTitleID);

	CPCMain::Proc_TITLE_CS_CHANGE(pPC, uiTitleID);
}
DEFINE_PACKET_END()
