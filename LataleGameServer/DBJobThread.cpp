#include "StdAfx.h"
#include <time.h>
#include <stdlib.h>

#include "Util.h"
#include "LockObject.h"
#include "GuardLock.h"

#include "LTAutoPtr.h"

#include ".\lataleworkerthread.h"

#include "CPacketProcManager.h"
#include "CSessionManager.h"

#include "PC.h"
#include "PCManager.h"
#include "PCMain.h"
#include "DBJobThread.h"
// dbjob

CPacketProcManager<LPDBPACKET_PROC> g_DBProcMgr;
void CreateDBPacketProc()
{

	REGISTER_DB_PACKET_PROC(WORLD_SD_ENTER)

}
//////////////////////////////////////////////////////////////////////////
//
// Extern Section
//

EXTERN_DB_PACKET_PROC(WORLD_SD_ENTER)





//////////////////////////////////////////////////////////////////////////
//
// Define Section 
//

DEFINE_DB_PACKET_PROC(WORLD_SD_ENTER)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	//RESULTCODE resultCode = LT_ERROR_FAILED;
	//CHAR	CharName[CHAR_NAME_LEN];

	//GETVALUE(charID);



//
//	if(pPC->LoadDB(pPC->GetName(),GetDBJobQueue()->GetGameDB()) ) /** 미결 : 추가적으로 Valid Check 요구됨 */
//	{
//
//#if 0 // 2005. 07. 26 손정이 테스트용으로 임시 주석
//		pPC->OnLogin();
//#endif
//
//
//		resultCode = LT_NO_ERROR;
//
//		// OPS Logging
//		//{
//		CPCMain pcMain;
//		pcMain.Log_Connect(pPC,COSPPacket4Log::LOGTYPE_CONNECT::LOGIN);
//		//}
//
//	}
//	else
//		resultCode = LT_ERROR_FAILED;
//
//	
//	
//	
//	
//	CPacketComposer packet(CHAR_SC_SELECT);
//					packet.PushBack(resultCode);
//					if(resultCode == LT_NO_ERROR)
//					{
//						LT_POSITION		posInfo = {0,};
//						STATUS_INFO		statInfo = {0,};
//						CHARACTER_INFO2 charInfo2={0,};
//						MAP_INFO		mapInfo = {0,};
//
//						pPC->GetCharInfo2(&charInfo2);
//						pPC->GetCharStatInfo(&statInfo);
//						pPC->GetPosInfo(&posInfo);
//
//						// MapInfo
//						mapInfo.uiStageID = (UINT16)pPC->GetStageID();
//						mapInfo.uiMapGroupID = (UINT16)pPC->GetMapGroupID();
//						mapInfo.uiMapID = 0;
//
//						packet.PushBack(&charInfo2,sizeof(charInfo2));
//						packet.PushBack(&posInfo,sizeof(posInfo));
//						packet.PushBack(&statInfo,sizeof(statInfo));
//						packet.PushBack(&mapInfo,sizeof(mapInfo));
//						CIOCPThread::SendPacket2(pPC->GetSocketHandle(),packet.GetBuffer(),packet.GetLength());
//						pPC->EnterMap(pPC->GetStageID(),pPC->GetMapGroupID(),(UINT)posInfo.fPosX,(UINT)posInfo.fPosY);
//					}
//					else
//						CIOCPThread::SendPacket2(pPC->GetSocketHandle(),packet.GetBuffer(),packet.GetLength());
//
//			}
//			break;
//
//
//
//
//
//
//
















	//MAP_INFO	mapInfo;
	//LT_POSITION posInfo;
	//ZEROVAR(&mapInfo,sizeof(MAP_INFO));
	//ZEROVAR(&posInfo,sizeof(LT_POSITION));

	////GetPCManager->GetPositionInfo(charID);

	//CPacketComposer packet(CHAR_SC_POSINFO);
	//packet.PushBack(resultCode);
	//packet.PushBack(&mapInfo,sizeof(mapInfo));
	//packet.PushBack(&posInfo,sizeof(posInfo));
	//SENDPACKET2(pPC,packet);




}
