#include "stdafx.h"

#include "LataleGameLogicThread.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// 인던 입장 요청
//INDUN_CS_IN = PI_CS_INDUN,
// UINT32			uiIndunLDTID;						// 입장하려고하는 인던의 LDTID
DEFINE_PACKET_PROC2(INDUN_CS_IN,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT32			uiIndunLDTID;						// 입장하려고하는 인던의 LDTID

	GETVALUE(uiIndunLDTID);

	CPCMain::Proc_INDUN_CS_IN(pPC, uiIndunLDTID);
}
DEFINE_PACKET_END()

// 인던 초기화 요청
//INDUN_CS_INIT,
DEFINE_PACKET_PROC2(INDUN_CS_INIT,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	CPCMain::Proc_INDUN_CS_INIT(pPC);
}
DEFINE_PACKET_END()
