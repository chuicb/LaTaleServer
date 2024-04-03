#include "StdAfx.h"
#include ".\pvpwaitmanager.h"

#include "PCMain.h"
#include "PVPMatchInfoList.h"

CPVPWaitManager* CPVPWaitManager::m_pInstance = NULL;

CPVPWaitManager::CPVPWaitManager(void)
{
	Clear();

	time(&m_tmMatch_LastTime_FTIME_2);
	time(&m_tmMatch_LastTime_FTIME_4);
	time(&m_tmMatch_LastTime_FTIME_6);
	time(&m_tmMatch_LastTime_FTIME_8);
}

CPVPWaitManager::~CPVPWaitManager(void)
{
}

void CPVPWaitManager::Clear()
{
	m_stlPVPRegistList.clear();

	m_stlPVPWait_FTIME_2_List.clear();
	m_stlPVPWait_FTIME_4_List.clear();
	m_stlPVPWait_FTIME_6_List.clear();
	m_stlPVPWait_FTIME_8_List.clear();
}

// 한스케일씩 추가합니다.
bool CPVPWaitManager::Add(UINT8 byPVPType, UINT32 uiPVPScale, PVPWAIT* pPVPWait)
{
	if(Find(byPVPType, uiPVPScale, pPVPWait->iCharID)) return false;
	
	if(PVP_TYPE_FDEATH == byPVPType)
	{
	}
	else if(PVP_TYPE_FTIME == byPVPType)
	{
		if(PVP_SCALE_2 == uiPVPScale)
		{
			m_stlPVPWait_FTIME_2_List.push_back(*pPVPWait);
		}
		else if(PVP_SCALE_4 == uiPVPScale)
		{
			m_stlPVPWait_FTIME_4_List.push_back(*pPVPWait);
		}
		else if(PVP_SCALE_6 == uiPVPScale)
		{
			m_stlPVPWait_FTIME_6_List.push_back(*pPVPWait);
		}
		else if(PVP_SCALE_8 == uiPVPScale)
		{
			m_stlPVPWait_FTIME_8_List.push_back(*pPVPWait);
		}
	}
	else if(PVP_TYPE_PDEATH == byPVPType)
	{
	}
	else if(PVP_TYPE_PTIME == byPVPType)
	{
	}
	else if(PVP_TYPE_GDEATH == byPVPType)
	{
	}
	else if(PVP_TYPE_GTIME == byPVPType)
	{
	}

	return true;
}

// 한꺼번에 추가합니다.
bool CPVPWaitManager::AddAll(UINT8 byPVPType, UINT32 uiPVPScale, PVPWAIT* pPVPWait)
{
	if(PVP_TYPE_FDEATH == byPVPType)
	{
	}
	else if(PVP_TYPE_FTIME == byPVPType)
	{
		if(PVP_SCALE_2 & uiPVPScale)
		{
			m_stlPVPWait_FTIME_2_List.push_back(*pPVPWait);
		}
		if(PVP_SCALE_4 & uiPVPScale)
		{
			m_stlPVPWait_FTIME_4_List.push_back(*pPVPWait);
		}
		if(PVP_SCALE_6 & uiPVPScale)
		{
			m_stlPVPWait_FTIME_6_List.push_back(*pPVPWait);
		}
		if(PVP_SCALE_8 & uiPVPScale)
		{
			m_stlPVPWait_FTIME_8_List.push_back(*pPVPWait);
		}
	}
	else if(PVP_TYPE_PDEATH == byPVPType)
	{
	}
	else if(PVP_TYPE_PTIME == byPVPType)
	{
	}
	else if(PVP_TYPE_GDEATH == byPVPType)
	{
	}
	else if(PVP_TYPE_GTIME == byPVPType)
	{
	}

	return true;
}

// 한스케일씩 삭제합니다.
bool CPVPWaitManager::Delete(UINT8 byPVPType, UINT32 uiPVPScale, INT32 iCharID)
{
	if(!Find(byPVPType, uiPVPScale, iCharID)) return false;
	
	if(PVP_TYPE_FDEATH == byPVPType)
	{
	}
	else if(PVP_TYPE_FTIME == byPVPType)
	{
		if(PVP_SCALE_2 == uiPVPScale)
		{
			for(STL_PVPWaitList_i it = m_stlPVPWait_FTIME_2_List.begin(); it != m_stlPVPWait_FTIME_2_List.end(); ++it)
			{
				if(iCharID == (*it).iCharID)
				{
					m_stlPVPWait_FTIME_2_List.erase(it);
					return true;
				}
			}
		}
		else if(PVP_SCALE_4 == uiPVPScale)
		{
			for(STL_PVPWaitList_i it = m_stlPVPWait_FTIME_4_List.begin(); it != m_stlPVPWait_FTIME_4_List.end(); ++it)
			{
				if(iCharID == (*it).iCharID)
				{
					m_stlPVPWait_FTIME_4_List.erase(it);
					return true;
				}
			}
		}
		else if(PVP_SCALE_6 == uiPVPScale)
		{
			for(STL_PVPWaitList_i it = m_stlPVPWait_FTIME_6_List.begin(); it != m_stlPVPWait_FTIME_6_List.end(); ++it)
			{
				if(iCharID == (*it).iCharID)
				{
					m_stlPVPWait_FTIME_6_List.erase(it);
					return true;
				}
			}
		}
		else if(PVP_SCALE_8 == uiPVPScale)
		{
			for(STL_PVPWaitList_i it = m_stlPVPWait_FTIME_8_List.begin(); it != m_stlPVPWait_FTIME_8_List.end(); ++it)
			{
				if(iCharID == (*it).iCharID)
				{
					m_stlPVPWait_FTIME_8_List.erase(it);
					return true;
				}
			}
		}
	}
	else if(PVP_TYPE_PDEATH == byPVPType)
	{
	}
	else if(PVP_TYPE_PTIME == byPVPType)
	{
	}
	else if(PVP_TYPE_GDEATH == byPVPType)
	{
	}
	else if(PVP_TYPE_GTIME == byPVPType)
	{
	}

	return false;
}

// 한꺼번에 삭제합니다.
bool CPVPWaitManager::DeleteAll(UINT8 byPVPType, UINT32 uiPVPScale, INT32 iCharID)
{
	if(PVP_TYPE_FDEATH == byPVPType)
	{
	}
	else if(PVP_TYPE_FTIME == byPVPType)
	{
		if(PVP_SCALE_2 & uiPVPScale)
		{
			for(STL_PVPWaitList_i it = m_stlPVPWait_FTIME_2_List.begin(); it != m_stlPVPWait_FTIME_2_List.end(); ++it)
			{
				if(iCharID == (*it).iCharID)
				{
					m_stlPVPWait_FTIME_2_List.erase(it);
					break;
				}
			}
		}
		if(PVP_SCALE_4 & uiPVPScale)
		{
			for(STL_PVPWaitList_i it = m_stlPVPWait_FTIME_4_List.begin(); it != m_stlPVPWait_FTIME_4_List.end(); ++it)
			{
				if(iCharID == (*it).iCharID)
				{
					m_stlPVPWait_FTIME_4_List.erase(it);
					break;
				}
			}
		}
		if(PVP_SCALE_6 & uiPVPScale)
		{
			for(STL_PVPWaitList_i it = m_stlPVPWait_FTIME_6_List.begin(); it != m_stlPVPWait_FTIME_6_List.end(); ++it)
			{
				if(iCharID == (*it).iCharID)
				{
					m_stlPVPWait_FTIME_6_List.erase(it);
					break;
				}
			}
		}
		if(PVP_SCALE_8 & uiPVPScale)
		{
			for(STL_PVPWaitList_i it = m_stlPVPWait_FTIME_8_List.begin(); it != m_stlPVPWait_FTIME_8_List.end(); ++it)
			{
				if(iCharID == (*it).iCharID)
				{
					m_stlPVPWait_FTIME_8_List.erase(it);
					break;
				}
			}
		}
	}
	else if(PVP_TYPE_PDEATH == byPVPType)
	{
	}
	else if(PVP_TYPE_PTIME == byPVPType)
	{
	}
	else if(PVP_TYPE_GDEATH == byPVPType)
	{
	}
	else if(PVP_TYPE_GTIME == byPVPType)
	{
	}

	return true;
}

// 모든 대기자리스트에서 한꺼번에 삭제합니다.
bool CPVPWaitManager::DeleteAll(INT32 iCharID)
{
	for(STL_PVPWaitList_i it = m_stlPVPWait_FTIME_2_List.begin(); it != m_stlPVPWait_FTIME_2_List.end(); ++it)
	{
		if(iCharID == (*it).iCharID)
		{
			m_stlPVPWait_FTIME_2_List.erase(it);
			break;
		}
	}

	for(STL_PVPWaitList_i it = m_stlPVPWait_FTIME_4_List.begin(); it != m_stlPVPWait_FTIME_4_List.end(); ++it)
	{
		if(iCharID == (*it).iCharID)
		{
			m_stlPVPWait_FTIME_4_List.erase(it);
			break;
		}
	}

	for(STL_PVPWaitList_i it = m_stlPVPWait_FTIME_6_List.begin(); it != m_stlPVPWait_FTIME_6_List.end(); ++it)
	{
		if(iCharID == (*it).iCharID)
		{
			m_stlPVPWait_FTIME_6_List.erase(it);
			break;
		}
	}

	for(STL_PVPWaitList_i it = m_stlPVPWait_FTIME_8_List.begin(); it != m_stlPVPWait_FTIME_8_List.end(); ++it)
	{
		if(iCharID == (*it).iCharID)
		{
			m_stlPVPWait_FTIME_8_List.erase(it);
			break;
		}
	}

	return true;
}

// 개별검사합니다.
bool CPVPWaitManager::Find(UINT8 byPVPType, UINT32 uiPVPScale, INT32 iCharID)
{
	if(PVP_TYPE_FDEATH == byPVPType)
	{
	}
	else if(PVP_TYPE_FTIME == byPVPType)
	{
		if(PVP_SCALE_2 == uiPVPScale)
		{
			for(STL_PVPWaitList_i it = m_stlPVPWait_FTIME_2_List.begin(); it != m_stlPVPWait_FTIME_2_List.end(); ++it)
			{
				if(iCharID == (*it).iCharID) return true;
			}
		}
		else if(PVP_SCALE_4 == uiPVPScale)
		{
			for(STL_PVPWaitList_i it = m_stlPVPWait_FTIME_4_List.begin(); it != m_stlPVPWait_FTIME_4_List.end(); ++it)
			{
				if(iCharID == (*it).iCharID) return true;
			}
		}
		else if(PVP_SCALE_6 == uiPVPScale)
		{
			for(STL_PVPWaitList_i it = m_stlPVPWait_FTIME_6_List.begin(); it != m_stlPVPWait_FTIME_6_List.end(); ++it)
			{
				if(iCharID == (*it).iCharID) return true;
			}
		}
		else if(PVP_SCALE_8 == uiPVPScale)
		{
			for(STL_PVPWaitList_i it = m_stlPVPWait_FTIME_8_List.begin(); it != m_stlPVPWait_FTIME_8_List.end(); ++it)
			{
				if(iCharID == (*it).iCharID) return true;
			}
		}
	}
	else if(PVP_TYPE_PDEATH == byPVPType)
	{
	}
	else if(PVP_TYPE_PTIME == byPVPType)
	{
	}
	else if(PVP_TYPE_GDEATH == byPVPType)
	{
	}
	else if(PVP_TYPE_GTIME == byPVPType)
	{
	}

	return false;
}

// 한꺼번에 검사합니다. 한개라도 있으면 true
bool CPVPWaitManager::FindAll(UINT8 byPVPType, UINT32 uiPVPScale, INT32 iCharID)
{
	if(PVP_TYPE_FDEATH == byPVPType)
	{
	}
	
	if(PVP_TYPE_FTIME == byPVPType)
	{
		if(PVP_SCALE_2 & uiPVPScale)
		{
			for(STL_PVPWaitList_i it = m_stlPVPWait_FTIME_2_List.begin(); it != m_stlPVPWait_FTIME_2_List.end(); ++it)
			{
				if(iCharID == (*it).iCharID) return true;
			}
		}
		if(PVP_SCALE_4 & uiPVPScale)
		{
			for(STL_PVPWaitList_i it = m_stlPVPWait_FTIME_4_List.begin(); it != m_stlPVPWait_FTIME_4_List.end(); ++it)
			{
				if(iCharID == (*it).iCharID) return true;
			}
		}
		if(PVP_SCALE_6 & uiPVPScale)
		{
			for(STL_PVPWaitList_i it = m_stlPVPWait_FTIME_6_List.begin(); it != m_stlPVPWait_FTIME_6_List.end(); ++it)
			{
				if(iCharID == (*it).iCharID) return true;
			}
		}
		if(PVP_SCALE_8 & uiPVPScale)
		{
			for(STL_PVPWaitList_i it = m_stlPVPWait_FTIME_8_List.begin(); it != m_stlPVPWait_FTIME_8_List.end(); ++it)
			{
				if(iCharID == (*it).iCharID) return true;
			}
		}
	}
	
	if(PVP_TYPE_PDEATH == byPVPType)
	{
	}
	
	if(PVP_TYPE_PTIME == byPVPType)
	{
	}
	
	if(PVP_TYPE_GDEATH == byPVPType)
	{
	}
	
	if(PVP_TYPE_GTIME == byPVPType)
	{
	}

	return false;
}


// 신청자리스트에 추가. 대기자리스트에도 추가합니다.
bool CPVPWaitManager::AddRegist(INT32 iUserID, PVPREGIST stPVPRegist)
{
	if(m_stlPVPRegistList.end() != m_stlPVPRegistList.find(iUserID)) return false;
	STL_PVPRegistList_pr pr = m_stlPVPRegistList.insert(STL_PVPRegistList_vt(iUserID, stPVPRegist));
	if(!pr.second) return false;

	AddAll(stPVPRegist.byType, stPVPRegist.uiScale, &stPVPRegist.stPVPWait);

	return true;
}

// 신청자리스트에서 삭제. 대기자리스트에서도 삭제합니다.
bool CPVPWaitManager::DeleteRegist(INT32 iUserID)
{
	STL_PVPRegistList_i it = m_stlPVPRegistList.find(iUserID);
	if(it == m_stlPVPRegistList.end()) return false;

	DeleteAll(((*it).second).byType, ((*it).second).uiScale, ((*it).second).stPVPWait.iCharID);

	m_stlPVPRegistList.erase(iUserID);

	return true;
}

// 신청자리스트에 있는지 검사
bool CPVPWaitManager::FindRegist(INT32 iUserID)
{
	STL_PVPRegistList_i it = m_stlPVPRegistList.find(iUserID);
	if(it == m_stlPVPRegistList.end()) return false;

	return true;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.16 dhpark
// Note		: 채널이 죽었을때 해당 채널에 생성된 PVP대기자를 PVP대기자관리자에서 제거합니다.
///////////////////////////////////////////////////////////////////////////////
void CPVPWaitManager::DisconnectServer(UINT16 wServerID)
{
	STL_PVPRegistList_i itR = m_stlPVPRegistList.begin();
	while(itR != m_stlPVPRegistList.end())
	{
		if(((*itR).second).stPVPWait.wServerID == wServerID)
		{
			itR = m_stlPVPRegistList.erase(itR);
			continue;
		}
		++itR;
	}

	// byPVPType에 대한 기능추가시마다 추가해야함.
	STL_PVPWaitList_i it = m_stlPVPWait_FTIME_2_List.begin();
	while(it != m_stlPVPWait_FTIME_2_List.end())
	{
		if((*it).wServerID == wServerID)
		{
			it = m_stlPVPWait_FTIME_2_List.erase(it);
			continue;
		}
		++it;
	}

	it = m_stlPVPWait_FTIME_4_List.begin();
	while(it != m_stlPVPWait_FTIME_4_List.end())
	{
		if((*it).wServerID == wServerID)
		{
			it = m_stlPVPWait_FTIME_4_List.erase(it);
			continue;
		}
		++it;
	}

	it = m_stlPVPWait_FTIME_6_List.begin();
	while(it != m_stlPVPWait_FTIME_6_List.end())
	{
		if((*it).wServerID == wServerID)
		{
			it = m_stlPVPWait_FTIME_6_List.erase(it);
			continue;
		}
		++it;
	}

	it = m_stlPVPWait_FTIME_8_List.begin();
	while(it != m_stlPVPWait_FTIME_8_List.end())
	{
		if((*it).wServerID == wServerID)
		{
			it = m_stlPVPWait_FTIME_8_List.erase(it);
			continue;
		}
		++it;
	}
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.16 dhpark
// Note		: Process()
///////////////////////////////////////////////////////////////////////////////
void CPVPWaitManager::Process()
{
	static DWORD s_dwLastTime = GetTickCount();
	if(1*1000 > GetTickCount() - s_dwLastTime) return; // 현재는 1초간격으로 설정
	s_dwLastTime = GetTickCount();

	time_t tmCurrentTime;
	time(&tmCurrentTime);
	
	GLOBAL_STRING_ID ErrorID = 0;

	INT32 iMemberCnt = 0;
	INT32 iTime = 0;

	// PVP_TYPE_FTIME, PVP_SCALE_2
	if(PVP_MIN_MEMBERCNT_FTIME_2 <= m_stlPVPWait_FTIME_2_List.size())
	{
		iMemberCnt = GetPVPMatchInfoList()->GetMemberCnt((UINT8)PVP_TYPE_FTIME, (UINT8)PVP_SCALETYPE_2);
		iTime = GetPVPMatchInfoList()->GetTime((UINT8)PVP_TYPE_FTIME, (UINT8)PVP_SCALETYPE_2);

		if(iMemberCnt <= m_stlPVPWait_FTIME_2_List.size() || iTime <= tmCurrentTime - GetMatch_LastTime_FTIME_2())
		{
			SetMatch_LastTime_FTIME_2(tmCurrentTime);

			// 대기자리스트에서 참여자를 뽑습니다.
			STL_PVPWaitList stlPVPMemberList;
			if(!PVPMatch(PVP_MIN_MEMBERCNT_FTIME_2, &m_stlPVPWait_FTIME_2_List, &stlPVPMemberList))
			{
				char szError[512] = {0,};
				sprintf(szError, "CPVPWaitManager::Process() -- if(!PVPMatch()) \n");
				SC_ERROR(szError);
				sprintf(szError, "    iMemberCnt = %d, WaitSize = %d, MemberSize = %d \n", PVP_MIN_MEMBERCNT_FTIME_2, m_stlPVPWait_FTIME_2_List.size(), stlPVPMemberList.size());
				SC_ERROR(szError);

				// 51000020: 더 이상 격투장을 생성 할 수 없습니다. 잠시 후 다시 시도해 주시기 바랍니다.
				ErrorID = 51000020;
				CPCMain::SendPacket_PVP_MG_IN(&stlPVPMemberList, ErrorID);
				return;
			}

			// 뽑힌멤버들로 인던생성을 요청합니다.
			CPCMain::RequestPVPIndun((UINT8)PVP_TYPE_FTIME, (UINT32)PVP_SCALE_2, &stlPVPMemberList);
		}
	}

	// PVP_TYPE_FTIME, PVP_SCALE_4
	if(PVP_MIN_MEMBERCNT_FTIME_4 <= m_stlPVPWait_FTIME_4_List.size())
	{
		iMemberCnt = GetPVPMatchInfoList()->GetMemberCnt((UINT8)PVP_TYPE_FTIME, (UINT8)PVP_SCALETYPE_4);
		iTime = GetPVPMatchInfoList()->GetTime((UINT8)PVP_TYPE_FTIME, (UINT8)PVP_SCALETYPE_4);

		if(iMemberCnt <= m_stlPVPWait_FTIME_4_List.size() || iTime <= tmCurrentTime - GetMatch_LastTime_FTIME_4())
		{
			SetMatch_LastTime_FTIME_4(tmCurrentTime);

			// 대기자리스트에서 참여자를 뽑습니다.
			STL_PVPWaitList stlPVPMemberList;
			if(!PVPMatch(PVP_MIN_MEMBERCNT_FTIME_4, &m_stlPVPWait_FTIME_4_List, &stlPVPMemberList))
			{
				char szError[512] = {0,};
				sprintf(szError, "CPVPWaitManager::Process() -- if(!PVPMatch()) \n");
				SC_ERROR(szError);
				sprintf(szError, "    iMemberCnt = %d, WaitSize = %d, MemberSize = %d \n", PVP_MIN_MEMBERCNT_FTIME_4, m_stlPVPWait_FTIME_4_List.size(), stlPVPMemberList.size());
				SC_ERROR(szError);

				// 51000020: 더 이상 격투장을 생성 할 수 없습니다. 잠시 후 다시 시도해 주시기 바랍니다.
				ErrorID = 51000020;
				CPCMain::SendPacket_PVP_MG_IN(&stlPVPMemberList, ErrorID);
				return;
			}

			// 뽑힌멤버들로 인던생성을 요청합니다.
			CPCMain::RequestPVPIndun((UINT8)PVP_TYPE_FTIME, (UINT32)PVP_SCALE_4, &stlPVPMemberList);
		}
	}

	// PVP_TYPE_FTIME, PVP_SCALE_6
	if(PVP_MIN_MEMBERCNT_FTIME_6 <= m_stlPVPWait_FTIME_6_List.size())
	{
		iMemberCnt = GetPVPMatchInfoList()->GetMemberCnt((UINT8)PVP_TYPE_FTIME, (UINT8)PVP_SCALETYPE_6);
		iTime = GetPVPMatchInfoList()->GetTime((UINT8)PVP_TYPE_FTIME, (UINT8)PVP_SCALETYPE_6);

		if(iMemberCnt <= m_stlPVPWait_FTIME_6_List.size() || iTime <= tmCurrentTime - GetMatch_LastTime_FTIME_6())
		{
			SetMatch_LastTime_FTIME_6(tmCurrentTime);

			// 대기자리스트에서 참여자를 뽑습니다.
			STL_PVPWaitList stlPVPMemberList;
			if(!PVPMatch(PVP_MIN_MEMBERCNT_FTIME_6, &m_stlPVPWait_FTIME_6_List, &stlPVPMemberList))
			{
				char szError[512] = {0,};
				sprintf(szError, "CPVPWaitManager::Process() -- if(!PVPMatch()) \n");
				SC_ERROR(szError);
				sprintf(szError, "    iMemberCnt = %d, WaitSize = %d, MemberSize = %d \n", PVP_MIN_MEMBERCNT_FTIME_6, m_stlPVPWait_FTIME_6_List.size(), stlPVPMemberList.size());
				SC_ERROR(szError);

				// 51000020: 더 이상 격투장을 생성 할 수 없습니다. 잠시 후 다시 시도해 주시기 바랍니다.
				ErrorID = 51000020;
				CPCMain::SendPacket_PVP_MG_IN(&stlPVPMemberList, ErrorID);
				return;
			}

			// 뽑힌멤버들로 인던생성을 요청합니다.
			CPCMain::RequestPVPIndun((UINT8)PVP_TYPE_FTIME, (UINT32)PVP_SCALE_6, &stlPVPMemberList);
		}
	}

	// PVP_TYPE_FTIME, PVP_SCALE_8
	if(PVP_MIN_MEMBERCNT_FTIME_8 <= m_stlPVPWait_FTIME_8_List.size())
	{
		iMemberCnt = GetPVPMatchInfoList()->GetMemberCnt((UINT8)PVP_TYPE_FTIME, (UINT8)PVP_SCALETYPE_8);
		iTime = GetPVPMatchInfoList()->GetTime((UINT8)PVP_TYPE_FTIME, (UINT8)PVP_SCALETYPE_8);

		if(iMemberCnt <= m_stlPVPWait_FTIME_8_List.size() || iTime <= tmCurrentTime - GetMatch_LastTime_FTIME_8())
		{
			SetMatch_LastTime_FTIME_8(tmCurrentTime);

			// 대기자리스트에서 참여자를 뽑습니다.
			STL_PVPWaitList stlPVPMemberList;
			if(!PVPMatch(PVP_MIN_MEMBERCNT_FTIME_8, &m_stlPVPWait_FTIME_8_List, &stlPVPMemberList))
			{
				char szError[512] = {0,};
				sprintf(szError, "CPVPWaitManager::Process() -- if(!PVPMatch()) \n");
				SC_ERROR(szError);
				sprintf(szError, "    iMemberCnt = %d, WaitSize = %d, MemberSize = %d \n", PVP_MIN_MEMBERCNT_FTIME_8, m_stlPVPWait_FTIME_8_List.size(), stlPVPMemberList.size());
				SC_ERROR(szError);

				// 51000020: 더 이상 격투장을 생성 할 수 없습니다. 잠시 후 다시 시도해 주시기 바랍니다.
				ErrorID = 51000020;
				CPCMain::SendPacket_PVP_MG_IN(&stlPVPMemberList, ErrorID);
				return;
			}

			// 뽑힌멤버들로 인던생성을 요청합니다.
			CPCMain::RequestPVPIndun((UINT8)PVP_TYPE_FTIME, (UINT32)PVP_SCALE_8, &stlPVPMemberList);
		}
	}
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.19 dhpark
// Note		: 대기자들을 매치시키고 매치된 멤버들을 반환
///////////////////////////////////////////////////////////////////////////////
bool CPVPWaitManager::PVPMatch(INT32 iMemberCnt, STL_PVPWaitList* pPVPWaitList, STL_PVPWaitList* pPVPMemberList)
{
	// 대기자수가 최소인원과 동일하면 바로 매치멤버로 등록
	if(iMemberCnt == pPVPWaitList->size())
	{
		for(int i=0; i<iMemberCnt; i++)
		{
			pPVPMemberList->push_back(pPVPWaitList->front());
			pPVPWaitList->pop_front();
		}
	}
	else if(PVP_MIN_MEMBERCNT_FTIME_2 < pPVPWaitList->size())
	{
		UINT16 wBaseLvStep = 0;
		INT32 iFindMemberCnt = 0;

		// 1순위대기자를 일단 멤버로 추가합니다.
		wBaseLvStep = pPVPWaitList->front().wLv / 10;
		pPVPMemberList->push_back(pPVPWaitList->front());
		pPVPWaitList->pop_front();
		iFindMemberCnt = 1;

		// 같은 레벨대의 유저를 먼저 찾습니다.
		for(STL_PVPWaitList_i it = pPVPWaitList->begin(); it != pPVPWaitList->end();)
		{
			UINT16 wLvStep = (*it).wLv / 10;
			if(wLvStep == wBaseLvStep)
			{
				pPVPMemberList->push_back(*it);
				it = pPVPWaitList->erase(it);
				if((++iFindMemberCnt) >= iMemberCnt) break;
				continue;
			}
			++it;
		}

		// 나머지 멤버를 대기자중에서 랜덤으로 뽑습니다.
		for(int i=0; i<iMemberCnt-iFindMemberCnt; i++)
		{
			int iRandom = rand() % pPVPWaitList->size();

			int iIndex = 0;
			for(STL_PVPWaitList_i it = pPVPWaitList->begin(); it != pPVPWaitList->end(); ++it)
			{
				if(iRandom == iIndex)
				{
					pPVPMemberList->push_back(*it);
					pPVPWaitList->erase(it);
					break;
				}
				++iIndex;
			}
		}
	}

	// 뽑힌 멤버들을 다른 대기자리스트에서도 삭제
	for(STL_PVPWaitList_i it = pPVPMemberList->begin(); it != pPVPMemberList->end(); ++it)
	{
		// 신청자리스트와 대기자리스트에서 제거
		DeleteRegist((*it).iUserID);
	}

	// 뽑힌 멤버수 검사
	if(pPVPMemberList->size() == iMemberCnt)
	{
		return true;
	}

	return false;
}