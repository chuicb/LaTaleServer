
#include "StdAfx.h"
#include "PC.h"
#include "PCManager.h"
#include "PCMain.h"

#include "WeddingManager.h"


#include "../LataleGameLogic/WeddingMotion.h"


CWeddingManager* CWeddingManager::m_pInstance = NULL;

CWeddingManager::CWeddingManager(void)
{
}

CWeddingManager::~CWeddingManager(void)
{
}

bool CWeddingManager::Init()
{
	m_bWedding = false;
	m_iWeddingStep = WEDDING_STEP_CHAT;
	SetWeddingStep(m_iWeddingStep);

	m_pPC1 = NULL;
	m_pPC2 = NULL;

	return true;
}

void CWeddingManager::SetWedding(bool bWedding)
{
	m_bWedding = bWedding;
	m_iWeddingStep = WEDDING_STEP_CHAT;
	SetWeddingStep(m_iWeddingStep);
}

void CWeddingManager::SetWeddingStep(UINT8 iWeddingStep)
{
	if(GetWeddingMotion()->GetWedMaxStep() < iWeddingStep)
		return;

	if(iWeddingStep == WEDDING_STEP_CHAT)
		SetWeddingNextStep(GetTickCount() + ((GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_WEDDING_CHAT_COOLTIME) + 5) * 1000)); //sys보다 5초를 더한시간으로 셋팅
	else
		SetWeddingNextStep(GetTickCount() + (GetWeddingMotion()->GetWedDuringTime(iWeddingStep) * 1000));

	m_iWeddingStep = iWeddingStep;
}


bool CWeddingManager::Process()
{
	if(!m_bWedding) return false;
	if(m_iWeddingStep < WEDDING_STEP_CHAT) return false;

	if(!m_pPC1 || !m_pPC2) 
	{
		//한명이라도 로그오프되어있으면
		//결혼식 취소
		SetWedding(false);

		return false;
	}


	DWORD dwCurTick = GetTickCount();

	if(m_dwNextStepTick <= dwCurTick)
	{
		if(GetWeddingStep() >= GetWeddingMotion()->GetWedMaxStep()) //마지막 단계 끝 
		{
			m_pPC1->SetDoing(DOING_PLAY);
			m_pPC2->SetDoing(DOING_PLAY);

			Init();//결혼 초기화
		}
		else
		{
			SetWeddingStep(GetWeddingStep() + 1);

			if(GetWeddingStep() >= GetWeddingMotion()->GetWedMaxStep())
			{//결혼식end
 				CPCMain::SendPacket_WEDDING_SC_MOTION_STARTEND(m_pPC1, 2);
				CPCMain::SendPacket_WEDDING_SC_MOTION_STARTEND(m_pPC2, 2);

				m_pPC1->GetWedding()->InitInfo(WEDDING_TYPE_WEDDING);
				m_pPC2->GetWedding()->InitInfo(WEDDING_TYPE_WEDDING);

				CPCMain::SendPacket_WEDDING_SD_RESPONSE(WEDDING_TYPE_WEDDING, m_pPC1->GetWedding()->GetID(), m_pPC1, m_pPC2->GetCharID(), m_pPC2->GetName());

				//WEDDING_STATUS_WEDDING로 status 동기화
				STATUS_CHANGE tStat[2] = {
					{STATUS_LOVE_STATE,			m_pPC1->GetWedding()->GetStatus()},
					{STATUS_LOVE_DAY,			m_pPC1->GetWedding()->GetDay()},
				};
				CPCMain::SendUpdateStat (m_pPC1, 2, tStat);

				STATUS_CHANGE tStat1[2] = {
					{STATUS_LOVE_STATE,			m_pPC2->GetWedding()->GetStatus()},
					{STATUS_LOVE_DAY,			m_pPC2->GetWedding()->GetDay()},
				};
				CPCMain::SendUpdateStat (m_pPC2, 2, tStat1);
			}
			//else if(GetWeddingStep() == 1) //외치기 시간이 경과되었을때 이쪽으로온다
			//{
			//	//결혼식 진행되면 셋팅
			//	if(m_pPC1 && m_pPC2) 
			//	{
			//		m_pPC1->GetWedding()->InitInfo(WEDDING_TYPE_WEDDING);
			//		m_pPC2->GetWedding()->InitInfo(WEDDING_TYPE_WEDDING);

			//		CPCMain::SendPacket_WEDDING_SD_RESPONSE(WEDDING_TYPE_WEDDING, m_pPC1->GetWedding()->GetID(), m_pPC1, m_pPC2->GetCharID(), m_pPC2->GetName());

			//		//WEDDING_STATUS_WEDDING로 status 동기화
			//		STATUS_CHANGE tStat[2] = {
			//			{STATUS_LOVE_STATE,			m_pPC1->GetWedding()->GetStatus()},
			//			{STATUS_LOVE_DAY,			m_pPC1->GetWedding()->GetDay()},
			//		};
			//		CPCMain::SendUpdateStat (m_pPC1, 2, tStat);

			//		STATUS_CHANGE tStat1[2] = {
			//			{STATUS_LOVE_STATE,			m_pPC2->GetWedding()->GetStatus()},
			//			{STATUS_LOVE_DAY,			m_pPC2->GetWedding()->GetDay()},
			//		};
			//		CPCMain::SendUpdateStat (m_pPC2, 2, tStat1);
			//	}
			//	else
			//	{
			//		//한명이라도 로그오프되어있으면
			//		//결혼식 취소
			//		SetWedding(false);

			//		if(m_pPC1) 
			//		{
			//			CPCMain::Proc_WEDDING_SC_WEDDING_CANCEL(m_pPC1); 
			//			CPCMain::SendPacket_WEDDING_SC_WEDDING_CANCEL(m_pPC1);
			//		}
			//		if(m_pPC2)
			//		{
			//			CPCMain::Proc_WEDDING_SC_WEDDING_CANCEL(m_pPC2); 
			//			CPCMain::SendPacket_WEDDING_SC_WEDDING_CANCEL(m_pPC2);
			//		}
			//		
			//		return false;
			//	}

			//}
			//else if(GetWeddingStep() == 2) //모션1단계 결혼외치기 후 결혼식 start
			//{
			//	//결혼식 start
			//	if(m_pPC1) CPCMain::SendPacket_WEDDING_SC_MOTION_STARTEND(m_pPC1, 0);
			//	if(m_pPC2) CPCMain::SendPacket_WEDDING_SC_MOTION_STARTEND(m_pPC2, 0);
			//}

			LT_POSITION	posInfo = {0,};

			if(m_pPC1)
			{		
				posInfo.fPosX		= GetWeddingMotion()->GetWedPosX(GetWeddingStep(), m_pPC1->GetGender());
				posInfo.fPosY		= GetWeddingMotion()->GetWedPosY(GetWeddingStep(), m_pPC1->GetGender());				
				posInfo.fVelocityX	= 0.f;				
				posInfo.fVelocityY = 0.f;				
				posInfo.fAccelX		= 0.f;				
				posInfo.fAccelY		= 0.f;				
				posInfo.eFacing		= GetWeddingMotion()->GetWedFace(GetWeddingStep(), m_pPC1->GetGender());
				posInfo.bgStandLayer	= BG_ID_LAYER_NULL;	

				posInfo.bKnockBack = false;
				posInfo.fKnockTime = 0.0f;
				posInfo.fKnockVelocityX = 0.0f;
				posInfo.fKnockVelocityY = 0.0f;

				m_pPC1->SetPosInfo(posInfo);

				CPCMain::UseWeddingSkill(m_pPC1, GetWeddingMotion()->GetWedSkillID(GetWeddingStep(), m_pPC1->GetGender()), GetWeddingMotion()->GetWedFace(GetWeddingStep(), m_pPC1->GetGender()));
			}

			if(m_pPC2)
			{
				posInfo.fPosX		= GetWeddingMotion()->GetWedPosX(GetWeddingStep(), m_pPC2->GetGender());
				posInfo.fPosY		= GetWeddingMotion()->GetWedPosY(GetWeddingStep(), m_pPC2->GetGender());				
				posInfo.fVelocityX	= 0.f;				
				posInfo.fVelocityY = 0.f;				
				posInfo.fAccelX		= 0.f;				
				posInfo.fAccelY		= 0.f;				
				posInfo.eFacing		= GetWeddingMotion()->GetWedFace(GetWeddingStep(), m_pPC2->GetGender());
				posInfo.bgStandLayer	= BG_ID_LAYER_NULL;	

				posInfo.bKnockBack = false;
				posInfo.fKnockTime = 0.0f;
				posInfo.fKnockVelocityX = 0.0f;
				posInfo.fKnockVelocityY = 0.0f;

				m_pPC2->SetPosInfo(posInfo);

				CPCMain::UseWeddingSkill(m_pPC2, GetWeddingMotion()->GetWedSkillID(GetWeddingStep(), m_pPC2->GetGender()), GetWeddingMotion()->GetWedFace(GetWeddingStep(), m_pPC2->GetGender()));

			}
		}
	}


	
	return true;
}