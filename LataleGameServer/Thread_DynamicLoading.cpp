CThread_DynamicLoading

#include "StdAfx.h"
#include "Thread_DynamicLoading.h"
#include "PCMain.h"

#include "../LataleGameLogic/CashShopInfo.h"
#include "../LataleGameLogic/CashShopInfoManager.h"
#include "../LataleGameLogic/LotteryManager.h"
#include "../LataleGameLogic/GlobalSys.h"
#include "../LataleGameLogic/Localize.h"

#include "../LataleMapLoader/SPLDTFile.h"
#include "../LataleMapLoader/SPLDTManager.h"
#include "../LataleMapLoader/SPResourceDEF.h"
#include "Thread_DynamicLoading.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

CDynamicLoadingJobMsg::CDynamicLoadingJobMsg(void) : CPacketComposer(0)
{
}

CDynamicLoadingJobMsg::~CDynamicLoadingJobMsg(void)
{
}

void CDynamicLoadingJobMsg::Init(const unsigned int& packetID)
{
	CPacketComposer::Init(packetID);
}

//------------------------------------------------------------------------------------------------------
CThread_DynamicLoading::CThread_DynamicLoading(void)
{
}

CThread_DynamicLoading::~CThread_DynamicLoading(void)
{
}

bool CThread_DynamicLoading::OnStartup()
{
	SetThreadName(-1,"DL_T");

	Log_WriteToFile(CLogManager2::LOG_START,"CThread_DynamicLoading::OnStartup(%d)\n",GetThreadID());

	srand(GetTickCount()+g_ServerID);
	unsigned int iSeed = rand();
	srand(iSeed);
	//printf(" Dynamic Thread Init Random Seed %u\n", iSeed);
	return true;
}

bool CThread_DynamicLoading::OnCleanup()
{
	// 로그 출력
	Log_WriteToFile(CLogManager2::LOG_START,"CThread_DynamicLoading::OnCleanup(%d)\n",GetThreadID());

	return true;
}

DWORD WINAPI DynamicLoadingThreadProc_(LPVOID lpData)
{
	CThread_DynamicLoading* pThis = (CThread_DynamicLoading*)lpData;
	return pThis->ThreadProc(lpData);
}

DWORD WINAPI CThread_DynamicLoading::ThreadProc(LPVOID /*lpData*/)
{
	TCHAR szBuf[MAX_PATH] = "";

	if(OnStartup())
	{
		////while(true)
		//{
		//	//if(WAIT_OBJECT_0 == ::WaitForSingleObject(m_hStopEvent,1)) break;
		//}
		CDynamicLoadingJobMsg* pMsg = GetJobMsg();
		const TCHAR* pBuffer = pMsg->GetBuffer();

		UINT16 len,key;
		int		msgID;
		int offset = 0;

		memcpy(&len,pBuffer,sizeof(len));					offset = sizeof(len);
		memcpy(&key,pBuffer+offset,sizeof(key));			offset += sizeof(key);
		memcpy(&msgID,pBuffer+offset,sizeof(msgID));		offset +=sizeof(msgID);

		ProcJob(msgID, pBuffer+offset,len-offset);
	}

	//OnCleanup();  // 로그기록을 여기서 하면 안됨. 이미 소멸 되었을 수도 있음.

	return 0L;
}

bool CThread_DynamicLoading::ProcJob(int iMsgID, const TCHAR* pBuffer,const DWORD& dwLen)
{
	switch (iMsgID) 
	{
		case 1:
			{
				UINT32				uiSessionIDForTS = 0;
				UINT32				uiSessionID = 0;	// 세션아이디(툴클라이언트의 세션아이디)
				UINT16				worldID = 0;				// 0(all)
				UINT16				serverID = g_ServerID;			// 0(all)
				UINT8				optionFlags = 0;			// 0: 캐쉬샵닫기 1: 캐쉬샵 버전 업데이트 2: 캐쉬샵열기 3: 추천상품 닫기 4: 추천상품 버전 업데이트 5: 추천상품 열기 

				GETVALUE2(uiSessionIDForTS); 
				GETVALUE2(uiSessionID);
				GETVALUE2(worldID);
				GETVALUE2(serverID);
				GETVALUE2(optionFlags);

				GLOBAL_STRING_ID iErrorID = 0;

				if(!CPCMain::ProcReLoadCashShop(RES_FNAME_LDT_GLOBAL_SYS))
				{
					SC_ERROR("ProcReLoadCashShop Fail \n");	
					iErrorID = DEFAULT_ERROR_ID;
				}

				CPacketComposer packet(CASHSHOP_SS_RELOAD);
				packet << uiSessionIDForTS;
				packet << uiSessionID;
				packet << worldID;
				packet << serverID;
				packet << optionFlags;
				packet << iErrorID;
				GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
			}
			break;
		case 2:
			{
				GetLotteryManager()->MakeLotteryBorad();		
				CPacketComposer packet(LOTTERY_SS_MAKING);
				packet << (GLOBAL_STRING_ID) 0;
				GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
			}
			break;
		case 3: // 20080416 mijin 추천상품 리로딩
			{
				UINT32				uiSessionIDForTS = 0;
				UINT32				uiSessionID = 0;	// 세션아이디(툴클라이언트의 세션아이디)
				UINT16				worldID = 0;				// 0(all)
				UINT16				serverID = g_ServerID;			// 0(all)
				UINT8				optionFlags = 0;			// 0: 캐쉬샵닫기 1: 캐쉬샵 버전 업데이트 2: 캐쉬샵열기 3: 추천상품 닫기 4: 추천상품 버전 업데이트 5: 추천상품 열기 

				GETVALUE2(uiSessionIDForTS); 
				GETVALUE2(uiSessionID);
				GETVALUE2(worldID);
				GETVALUE2(serverID);
				GETVALUE2(optionFlags);

				GLOBAL_STRING_ID iErrorID = 0;

				if(!CPCMain::ProcReLoadHotCashShop(RES_FNAME_LDT_GLOBAL_SYS))
				{
					SC_ERROR("ProcReLoadHotCashShop Fail \n");	
					iErrorID = DEFAULT_ERROR_ID;
				}

				CPacketComposer packet(CASHSHOP_SS_RELOAD);
				packet << uiSessionIDForTS;
				packet << uiSessionID;
				packet << worldID;
				packet << serverID;
				packet << optionFlags;
				packet << iErrorID;
				GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
			}
			break;
		default:
			{
			}
	}

	return true;
}
