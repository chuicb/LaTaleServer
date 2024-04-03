// PCMain_OnTimer.cpp

#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"

#include "PCMain.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

//
// 최대한 신속하게 리턴해야 한다. 오래 걸리는 작업 처리 금지. 오랜 실행 시간이 예상되는 작업은 별도의 Timer로 처리
// 되도록 간단한 스탯 변경 정도의 용도로 사용한다.
// 
bool CPCMain::OnTimer4LightJob(LPVOID lpObject,UINT64 uiTimerID,LPVOID lpExtraData)	// Timer callback function
{
	UNREFERENCED_PARAMETER(lpObject);

	PTIMER_ENTRY pTimer = (PTIMER_ENTRY)lpExtraData;
	if(!pTimer)
		return false;

	CPC* pPC = GetPCMgr()->FindByCharID(pTimer->charID);
	CLTAutoPtr<CPC> apPC2(pPC);
	if(pPC)
	{
		switch(uiTimerID)
		{
			// 주기적으로 호출되어 PC의 스탯 변경값을 DB에 저장하게 된다
			case (UINT64)-CDBJobQueueEx::DBJOB_TYPE::SAVE_ALL:	
				assert(false);
				//GetDBJobQueueEx()->AddDBJob(CDBJobQueueEx::DBJOB_TYPE::SAVE_ALL,pPC->GetID(),pPC->GetCharID(),0,NULL,CPCMain::OnDBJobProc);
				break;
			case (UINT64)-CDBJobQueueEx::DBJOB_TYPE::SAVE_STATUS_ONLY:	
				assert(false);
				//GetDBJobQueueEx()->AddDBJob(CDBJobQueueEx::DBJOB_TYPE::SAVE_STATUS_ONLY,pPC->GetID(),pPC->GetCharID(),0,NULL,CPCMain::OnDBJobProc);
				break;

			//case 1:
			//	DebugPrint("timerID = [%I64u] [%d]=>[%d][%d] charName=[%s]\n",uiTimerID,pTimer->dwCreateTime,GetTickCount(),pTimer->dwExpireTime,pChar->GetName());
			//	break;
			//case 2:
			//	break;
			default:
				break;
		}
	}
	else
	{
		return false;		// 만약 해당 timer가 반복형일 경우, 해당 timer가 소멸됨
	}

#ifdef _DEBUG
	DebugPrint("timerID = [%I64u] CreatedTime=[%I64u] \n",uiTimerID,pTimer->dwCreateTime);
#endif

	return true;
}


// PC 접속후 일정 시간 이후에 초기화될 작업을 위한 타이머 콜백 함수
bool CPCMain::OnTimer4PCLogin(LPVOID lpObject,UINT64 uiTimerID,LPVOID lpExtraData)
{
	UNREFERENCED_PARAMETER(lpObject);

	PTIMER_ENTRY pTimer = (PTIMER_ENTRY)lpExtraData;
	if(!pTimer)
		return false;

	CPC* pPC = GetPCMgr()->FindByCharID(pTimer->charID);
	CLTAutoPtr<CPC> apPC2(pPC);
	if(pPC)
	{
		switch(uiTimerID)
		{
			case 1:			// 10초 이후 초기화 될 작업용
				{
#ifdef _DEBUG
					DebugPrint("OnTimer4PCLogin() : timerID = [%I64u] [%I64u]+[%d]=[%d] charName=[%s]\n",
						uiTimerID,pTimer->dwCreateTime,pTimer->dwElapseTime,GetTickCount(),pPC->GetName());
#endif
						
					CDBJobMsg* pMsg = NULL;


					// WORLD_CS_ENTER수신시 다른 PC 정보와 같이 DBLoad가 완료된다.
					//{
						//// Load FriendList from DB
						//CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
						//if(pMsg)
						//{	
						//	pMsg->Init(FRIEND_SD_GETLIST);
						//	*pMsg << pPC->GetCharID();
						//	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
						//	{
						//		GetDBJobQueueEx()->Free(pMsg);
						//	}
						//}
						//else
						//{
						//	SC_ERROR("pMsg == NULL\n");
						//}

						//// Load BlockList from DB
						//pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
						//if(pMsg)
						//{	
						//	pMsg->Init(BLOCK_SD_GETLIST);
						//	*pMsg << pPC->GetCharID();
						//	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
						//	{
						//		GetDBJobQueueEx()->Free(pMsg);
						//	}
						//}
						//else
						//{
						//	SC_ERROR("pMsg == NULL\n");
						//}
					//}

					// Mail List 
					DECLARE_VAR(TCHAR,szCharName,MAX_LEN_NAME);			// null included
					_tcscpy(szCharName,pPC->GetName());

					// DB Job
					pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
					if(pMsg)
					{
						pMsg->Init(MAILBOX_SD_GETLIST);
						*pMsg << pPC->GetCharID();
						pMsg->PushBack(&szCharName,LEN_NAME+1);

						if(!GetDBJobQueueEx()->AddDBJob(pMsg))
						{
							GetDBJobQueueEx()->Free(pMsg);
						}
					}
					else
					{
						SC_ERROR("pMsg == NULL\n");
					}

				}
				break;
		default:
			break;
		}
	}
	else
	{
		return false;		// 만약 해당 timer가 반복형일 경우, 해당 timer가 소멸됨
	}

	return true;
}
