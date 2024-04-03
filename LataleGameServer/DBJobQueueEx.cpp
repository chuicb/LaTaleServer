// DBJobQueueEx.cpp

#include "StdAfx.h"

#include "Timer.h"
#include "DBJobMsg.h"
#include "DBJobQueueEx.h"

#include "DBJobQueueThread.h"

/*
// 2005.12.20 dhpark 데이터베이스 재연결을 위한 코드
#include "../Common/MakeDSNString.h"
extern TCHAR g_szRootPath[MAX_PATH];
*/

CDBJobQueueEx* CDBJobQueueEx::m_pInstance = NULL;

CDBJobQueueEx::CDBJobQueueEx(void) : m_uiMsgID(0)
{
}

CDBJobQueueEx::~CDBJobQueueEx(void)
{
	CDBJobMsg* pMsg = NULL;
	if(!m_qDirtyList_Msg.empty())
	{
		pMsg = m_qDirtyList_Msg.front();

		while(!m_qDirtyList_Msg.empty())
		{
			SAFE_DELETE(pMsg);
			m_qDirtyList_Msg.pop();
			pMsg = m_qDirtyList_Msg.front();
		}
	}
	if(!m_qDBJobList.empty())
	{
		pMsg = m_qDBJobList.front();

		while(!m_qDBJobList.empty())
		{
			SAFE_DELETE(pMsg);
			m_qDBJobList.pop();
			pMsg = m_qDBJobList.front();
		}
	}
}

bool CDBJobQueueEx::Init(int nDefaultQueueSize)
{
	CGuardLock lock(&m_LockObject);
	CDBJobMsg* pMsg = NULL;
	for(int i=0;i<nDefaultQueueSize;++i)
	{
		pMsg = new CDBJobMsg;
		m_qDirtyList_Msg.push(pMsg);
	}

	assert(nDefaultQueueSize == (int)m_qDirtyList_Msg.size());

	m_uiMsgID = 1;

	return true;
}

// 현재 시각 이전에 처리되어야 할 모든 DBJob 처리
void CDBJobQueueEx::Process()
{
	if(m_qDBJobList.empty())
		return;

/*
	// 2005.12.20 dhpark 데이터베이스 접속이 끊어졌는지 검사하여 재연결시도합니다.
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB) return;
	if(!pGameDB->IsConnected())
	{
		CMakeDSNString sDSN;
		sDSN.LoadConfigure(g_szRootPath);
		bool bOK = pGameDB->DriverConnect(sDSN.GetGameDSN());
		if(!bOK) return;
	}
*/

	CDBJobMsg* pMsg = NULL;

	while(true)
	{
		{
			CGuardLock guardLock(&m_LockObject);
			pMsg = m_qDBJobList.front();
			m_qDBJobList.pop();
		}

		if(pMsg)
		{
			CDBJobQueueThread::OnReceived(pMsg->GetClientSocket(),pMsg->GetBuffer(),pMsg->GetLength());

			Free(pMsg);
		}

		if(m_qDBJobList.empty()) break;

		Sleep(0);
	}
}

// 모든 잔여 DBJob 처리
void CDBJobQueueEx::ProcessAll()
{
	CGuardLock guardLock(&m_LockObject);

	if(m_qDBJobList.empty()) return;

	CDBJobMsg* pMsg = NULL;

	while(true)
	{
		pMsg = m_qDBJobList.front();
		m_qDBJobList.pop();

		if(pMsg)
		{
			CDBJobQueueThread::OnReceived(pMsg->GetClientSocket(),pMsg->GetBuffer(),pMsg->GetLength());
			m_qDirtyList_Msg.push(pMsg);
		}

		if(m_qDBJobList.empty()) break;
	}
}

bool CDBJobQueueEx::AddDBJob(CDBJobMsg* pMsg)
{
	CGuardLock lock(&m_LockObject);

	if(pMsg)
	{
		++m_uiMsgID;
		pMsg->SetMsgID(m_uiMsgID);

		DWORD dwCreateTime = latale::GetTickCount();
		pMsg->SetCreateTime(dwCreateTime);

		m_qDBJobList.push(pMsg);
	}
	else return false;

	return true;
}

CDBJobMsg* CDBJobQueueEx::AllocDBJobMsg()
{
	CGuardLock lock(&m_LockObject);

	CDBJobMsg* pMsg = NULL;

	if(m_qDirtyList_Msg.size() > 0)
	{
		pMsg = m_qDirtyList_Msg.front();
		m_qDirtyList_Msg.pop();

		if(!pMsg)
		{
			SC_ERROR("CDBJobQueueEx::Alloc() : FAILED\n");
			return NULL;
		}
	}
	else
	{
		pMsg = new CDBJobMsg;
		if(!pMsg)
		{
			SC_ERROR("CDBJobQueueEx::Alloc() : pMsg == NULL\n");
			return NULL;
		}
	}

	return pMsg;
}

void CDBJobQueueEx::Free(CDBJobMsg* pMsg)
{
	CGuardLock lock(&m_LockObject);

	m_qDirtyList_Msg.push(pMsg);
}
