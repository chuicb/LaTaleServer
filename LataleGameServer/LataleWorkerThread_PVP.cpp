#include "stdafx.h"

#include "LataleGameLogicThread.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"


#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// PVP 등록
//PVP_CS_REGIST = PI_CS_PVP,
// UINT8			byPVPType;							// (1:FDEATH, 2:FTIME, 3:PDEATH, 4:PTIME, 5:GDEATH, 6:GTIME)
// UINT32			uiPVPScale;							// 몇인용인지. (1:2인용, 2:4인용, 4:6인용, 8:8인용)
DEFINE_PACKET_PROC2(PVP_CS_REGIST,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT8			byPVPType;							// (1:FDEATH, 2:FTIME, 3:PDEATH, 4:PTIME, 5:GDEATH, 6:GTIME)
	UINT32			uiPVPScale;							// 몇인용인지. (1:2인용, 2:4인용, 4:6인용, 8:8인용)

	GETVALUE(byPVPType);
	GETVALUE(uiPVPScale);

	CPCMain::Proc_PVP_CS_REGIST(pPC, byPVPType, uiPVPScale);
}
DEFINE_PACKET_END()

// PVP 등록 취소
//PVP_CS_CANCEL,
DEFINE_PACKET_PROC2(PVP_CS_CANCEL,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	CPCMain::Proc_PVP_CS_CANCEL(pPC);
}
DEFINE_PACKET_END()

// PVP 퇴장요청(PVP인던에는 퇴장용 포탈이 없어서 종료후 나갈때 사용함)
//PVP_CS_OUT,
DEFINE_PACKET_PROC2(PVP_CS_OUT,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	CPCMain::Proc_PVP_CS_OUT(pPC);
}
DEFINE_PACKET_END()
