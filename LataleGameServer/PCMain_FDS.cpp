#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"

#include "pcmain.h"

#include "PacketID.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

const int g_iTime_Threshold_Step1 = 3*60;				// 3 hours
const int g_iTime_Threshold_Step2 = 5*60;				// 5 hours

int CalcReduceRate(int iOnlineMinutes)
{
	int iReduceRate = 100;

	if(iOnlineMinutes >= g_iTime_Threshold_Step1)				// 경험치 및 드랍율 50% 적용
	{
		iReduceRate = 50;
	}
	if(iOnlineMinutes >= g_iTime_Threshold_Step2)		// 경험치 및 드랍율 0% 적용
	{
		iReduceRate = 0;
	}

	return iReduceRate;
}

void CPCMain::FDS_Notice(UINT32 uiUserID,int iOnlineMinutes,int iOfflineMinutes,UINT32 uiOption)
{
	// 경험치/아이템드랍율/Ely 획득량 조정

	// 3시간 이내 : 100% (1시간 단위로 callback됨)
	// 3시간이상 : 50% (15시간 단위로 callback됨)
	// 5시간 이상 : 0% (15분 단위로 callback됨)

	if(uiOption == 1)		// 해당 유저에게 피로도 적용 여부 결정
	{
		// 경험치/아이템 드랍율/Ely 획득량 관련 (통합) rate 변수
		int iReduceRate = CalcReduceRate(iOnlineMinutes);
	
		// 해당 유저가 피로도 관리 대상일 경우에만 클라이언트로 피로도 관련 정보를 전송한다.
		CPC* pPC = GetPCMgr()->FindByUserID(uiUserID);
		CLTAutoPtr<CPC> apPC(pPC);
		if(pPC)
		{
			// 게임내 benefit에대한 조정 : fRate_Exp,fRate_ItemDrop 사용
			//{
				pPC->SetFetigue(iReduceRate);
			//}

			UINT16		usRate_Ely = iReduceRate;			// Ely
			UINT16		usRate_Exp = iReduceRate;			// Exp
			UINT16		usRate_ItemDrop = iReduceRate;		// ItemDrop

			CPacketComposer packet(FDS_SC_NOTICE);
			packet << (UINT32)iOnlineMinutes << (UINT32)iOfflineMinutes << usRate_Ely << usRate_Exp << usRate_ItemDrop;
			SENDPACKET2(pPC,packet);
		}
	}
}

void CPCMain::FDS_QueryState(UINT32 uiUserID,int iOnlineMinutes,int iOfflineMinutes,UINT32 uiOption)
{

	if(uiOption == 1)		// 해당 유저에게 피로도 적용 여부 결정
	{
		int iReduceRate = CalcReduceRate(iOnlineMinutes);

		// 해당 유저가 피로도 관리 대상일 경우에만 클라이언트로 피로도 관련 정보를 전송한다.
		CPC* pPC = GetPCMgr()->FindByUserID(uiUserID);
		CLTAutoPtr<CPC> apPC(pPC);
		if(pPC)
		{
			// 게임내 benefit에대한 조정 : fRate_Exp,fRate_ItemDrop 사용
			//{
				pPC->SetFetigue(iReduceRate);
			//}
		}
	}
}