#include "StdAfx.h"
#include ".\guild.h"

#include "DivisionInfoList.h"
#include "IndunInManager.h"
#include "CPacketComposer.h"

CGuild::CGuild(void)
{
	memset(&m_stDBGuild, 0, sizeof(DBGUILD));
	m_objGuildMemberMgr.Clear();
	m_byFullGrown = 0; // 성장완료 아닌상태로 초기화. 데이터로딩후 꼭 재설정필요
}

CGuild::~CGuild(void)
{
}

// 2007.06.05 dhpark DB에서 가져온 길드정보를 저장하면서 시간을 계산하여 설정합니다.
// *** 주의 -- DB에서 값을 가져와서 처음 설정할때만 사용가능
void CGuild::SetDBGuild(DBGUILD* pDBGuild)
{
	if(!pDBGuild) return;

	memcpy(&m_stDBGuild, pDBGuild, sizeof(DBGUILD));
	
	// 메모리에 로드된 시간을 설정합니다.
	m_stDBGuild.tmMemLoadTime = time(NULL);

	// 2007.09.03 dhpark 묘목성장완료여부설정
	if(0 != m_stDBGuild.uiCropID && 0 == m_stDBGuild.iOriginRemainTime)
	{
		m_byFullGrown = 1;
	}
}

DBGUILD* CGuild::GetDBGuild()
{
	return &m_stDBGuild;
}

CGuildMemberManager* CGuild::GetGuildMemberMgr()
{
	return &m_objGuildMemberMgr;
}

void CGuild::GetGuildBroadCast(GUILD_BROADCAST* pGuildBroadCast)
{
	if(!pGuildBroadCast) return;

	pGuildBroadCast->iGNum			= GetGNum();
	strcpy(pGuildBroadCast->szGName	, GetGName());
	pGuildBroadCast->arrGMark[0]	= GetGMark1();
	pGuildBroadCast->arrGMark[1]	= GetGMark2();
#ifdef __ADD_GUILD_MARK
	pGuildBroadCast->arrGMark[2]	= GetGMark3();
#endif
	pGuildBroadCast->byGType		= GetGType();
	pGuildBroadCast->byGRank		= GetGRank();
}

// 남은 시간 재계산을 외부에서 호출해야 정확한 시간이 계산됩니다.
void CGuild::GetGuildCommon(GUILD_COMMON* pGuildCommon)
{
	if(!pGuildCommon) return;

	strcpy(pGuildCommon->szGSlogan, GetGSlogan());
	pGuildCommon->uiCropID = GetCropID();
	pGuildCommon->uiRemainTime = GetRemainTime();
	pGuildCommon->uiNourishTime = GetNourishTime();
	pGuildCommon->uiHastenSumTime = GetHastenSumTime();
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.05 dhpark
// Note		: 남은 시간 계산하는 함수
///////////////////////////////////////////////////////////////////////////////
void CGuild::CalcRemainTime()
{
	if(0 < m_stDBGuild.uiCropID && 0 < m_stDBGuild.iOriginRemainTime && 0 < m_stDBGuild.iOriginNourishTime)
	{
		tm tmStartTime = {
			m_stDBGuild.stNourishStartTime.second,
			m_stDBGuild.stNourishStartTime.minute,
			m_stDBGuild.stNourishStartTime.hour,
			m_stDBGuild.stNourishStartTime.day,
			m_stDBGuild.stNourishStartTime.month-1,
			m_stDBGuild.stNourishStartTime.year-1900,0,0
		};

		tm tmDBLoadTime = {
			m_stDBGuild.stDBLoadTime.second,
			m_stDBGuild.stDBLoadTime.minute,
			m_stDBGuild.stDBLoadTime.hour,
			m_stDBGuild.stDBLoadTime.day,
			m_stDBGuild.stDBLoadTime.month-1 ,
			m_stDBGuild.stDBLoadTime.year-1900,0,0
		};

		time_t tStartTime = mktime(&tmStartTime);
		time_t tEndTime = tStartTime + m_stDBGuild.iOriginNourishTime;
		time_t tDBLoadTime = mktime(&tmDBLoadTime);

		// 로드된 이후부터 현재까지의 시간텀을 tDBLoadTime에 포함시킵니다.
		if(0 != m_stDBGuild.tmMemLoadTime)
		{
			tDBLoadTime = tDBLoadTime + (time(NULL) - m_stDBGuild.tmMemLoadTime);
		}

		if(tDBLoadTime < tEndTime)
		{
			m_stDBGuild.uiNourishTime = tEndTime - tDBLoadTime;
			m_stDBGuild.uiRemainTime = m_stDBGuild.iOriginRemainTime - (m_stDBGuild.iOriginNourishTime - m_stDBGuild.uiNourishTime);
		}
		else 
		{
			m_stDBGuild.uiNourishTime = 0;
			m_stDBGuild.uiRemainTime = (UINT32)(m_stDBGuild.iOriginRemainTime - m_stDBGuild.iOriginNourishTime);
		}
	}
	else if(0 < m_stDBGuild.uiCropID && 0 < m_stDBGuild.iOriginRemainTime)
	{
		m_stDBGuild.uiNourishTime = 0;
		m_stDBGuild.uiRemainTime = m_stDBGuild.iOriginRemainTime;
	}
	else
	{
		m_stDBGuild.uiNourishTime = 0;
		m_stDBGuild.uiRemainTime = 0;
	}
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.05 dhpark
// Note		: 길드 프로세스. 현재는 묘목성장기능만 포함됨
//			: 길드매니저의 프로세스에서 1초마다 발생시킴
///////////////////////////////////////////////////////////////////////////////
void CGuild::Process(CServerMainThread* pServerMainThread)
{

	// 인던이벤트가 0이면서 남은 시간이 0이면 이제 막 다 자란것임.
	if(0 < m_stDBGuild.uiCropID)
	{
		GrowthCrop(pServerMainThread);
	}
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.05 dhpark
// Note		: 묘목성장 처리
///////////////////////////////////////////////////////////////////////////////
void CGuild::GrowthCrop(CServerMainThread* pServerMainThread)
{
	if(!pServerMainThread) return;

	CalcRemainTime(); // 시간재계산

	// 이미 다 성장한 묘목
	if(0 == m_stDBGuild.uiRemainTime && 1 == GetFullGrown()) return;

	// 비료시간이 종료되어 성장이 멈춘상태
	if(0 < m_stDBGuild.uiRemainTime && 0 == m_stDBGuild.uiNourishTime && 0 == m_stDBGuild.iOriginNourishTime) return;

	if(0 == m_stDBGuild.uiRemainTime && 0 == GetFullGrown()) // 이제 막 다 자란경우
	{
		// 성장완료처리
		// 묘목아이디로 디비젼 LDT에서 인던으로 가는 포탈이벤트를 선택합니다.
		// 2008.06.03 dhpark 포탈아이디가 없는 묘목도 존재할수있게 처리합니다. 묘목기획변경
		INT32 iEventID = GetDivisionInfoList()->GetRandomEventID(GetCropID());

		// DB에 저장
		if(!pServerMainThread->m_GameDB.Guild_Update_GrowthCrop(GetGNum(), iEventID))
		{
			char szError[512] = {0,};
			sprintf(szError, "GrowthCrop() -- if(!pServerMainThread->m_GameDB.Guild_Update_GrowthComplete()) \n");
			SC_ERROR(szError);
			sprintf(szError, "    iGNum = %d, iEventID = %d \n", GetGNum(), iEventID);
			SC_ERROR(szError);
			return;
		}

		// 메모리에 저장
		m_stDBGuild.iOriginRemainTime = 0;
		m_stDBGuild.iOriginNourishTime = 0;
		m_stDBGuild.iEventID = iEventID;

		// 2007.09.03 dhpark 다자란묘목으로 설정
		SetFullGrown(1);

		// 길드방에 묘목이 다 자랐다는것을 알림
		CIndunIn* pIndunIn = GetIndunInMgr()->Find((UINT8)INDUN_TYPE_GUILD, GetGNum());
		if(pIndunIn)
		{
			CPacketComposer packet(GUILD_MG_GROWTHCROP);
			packet << pIndunIn->GetID();
			packet << iEventID;
			pServerMainThread->SendPacket2Server(pIndunIn->GetData()->wServerID, packet);
		}

		// 길드원들에게 길드정보변경메세지송신
		GUILD_COMMON stGuildCommon;
		CalcRemainTime(); // 남은 시간을 계산하여 저장합니다.
		GetGuildCommon(&stGuildCommon);
		pServerMainThread->BroadCast4GuildMsg(this, (UINT8)GUILD_MSG_GUILD_GROWTHCROP, &stGuildCommon);
	}
	else if(0 < m_stDBGuild.uiRemainTime && 0 == m_stDBGuild.uiNourishTime && 0 < m_stDBGuild.iOriginNourishTime) // 비료시간이 막 끝난 경우
	{
		// 비료시간완료처리
		// 시간계산
		INT32 iOriginRemainTime = m_stDBGuild.iOriginRemainTime - m_stDBGuild.iOriginNourishTime;
		if(0 > iOriginRemainTime) iOriginRemainTime = 0;

		// DB에 저장
		if(!pServerMainThread->m_GameDB.Guild_Update_Growth(GetGNum(), iOriginRemainTime))
		{
			char szError[512] = {0,};
			sprintf(szError, "GrowthCrop() -- if(!pThis->m_GameDB.Guild_Update_Growth()) \n");
			SC_ERROR(szError);
			sprintf(szError, "    iGNum = %d, iOriginRemainTime = %d \n", GetGNum(), iOriginRemainTime);
			SC_ERROR(szError);
			return;
		}

		// 메모리에 저장
		m_stDBGuild.iOriginRemainTime = iOriginRemainTime;
		m_stDBGuild.iOriginNourishTime = 0;
	}
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.09 dhpark
// Note		: 묘목심기
///////////////////////////////////////////////////////////////////////////////
void CGuild::Plant(UINT32 uiCropID, INT32 iRemainTime)
{
	m_stDBGuild.uiCropID = uiCropID;
	m_stDBGuild.iOriginRemainTime = iRemainTime;
	m_stDBGuild.iOriginNourishTime = 0;
	m_stDBGuild.uiHastenSumTime = 0;
	m_stDBGuild.iEventID = 0;
	m_stDBGuild.byIndunFinish = 0;

	// 2007.09.03 dhpark 다자란묘목설정해제
	SetFullGrown(0);
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.09 dhpark
// Note		: 묘목뽑기
///////////////////////////////////////////////////////////////////////////////
void CGuild::Grub()
{
	m_stDBGuild.uiCropID = 0;
	m_stDBGuild.iOriginRemainTime = 0;
	m_stDBGuild.iOriginNourishTime = 0;
	m_stDBGuild.uiHastenSumTime = 0;
	m_stDBGuild.iEventID = 0;
	m_stDBGuild.byIndunFinish = 0;

	// 2007.09.03 dhpark 다자란묘목설정해제
	SetFullGrown(0);
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.08.20 dhpark
// Note		: 전체 길드포인트를 계산합니다.
///////////////////////////////////////////////////////////////////////////////
INT32 CGuild::GetTotalPoint()
{
	INT32 iTotalPoint = 0;
#ifdef __ADD_GUILD_RANKUP
	GUILD_MEMBER* pGuildMember = NULL;
	for(STL_GuildMemberList_i it = GetGuildMemberList()->begin(); it != GetGuildMemberList()->end(); ++it)
	{
		pGuildMember = (*it).second;
		if(pGuildMember)
		{
			// 포인트 검증
			if(0 > pGuildMember->iPoint || GUILD_MAX_POINT < pGuildMember->iPoint) continue;
			// 값계산
			iTotalPoint += pGuildMember->iPoint;
			// 보정
			if(0 > iTotalPoint || GUILD_MAX_POINT < iTotalPoint)
			{
				iTotalPoint = GUILD_MAX_POINT;
			}
		}
	}
#endif
	return iTotalPoint;
}
