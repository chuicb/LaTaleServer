// MOBManager.cpp

#include "stdafx.h"

#include "MOBManager.h"

#define MAX_MOB	5000

CMOBManager g_MOBManager;

CMOBManager::CMOBManager(void) : 
	CMOBManager_T()
{
	GetMOBStaticMgr()->Init();
}

CMOBManager::~CMOBManager(void)
{
	GetMOBStaticMgr()->Exit();
}

bool CMOBManager::Init()
{
	CMonster* pMOB = NULL;
	char buf[100];

	for(int i = 1;i<=MAX_MOB;++i)
	{
		pMOB = New();
		if(pMOB)
		{
			_stprintf(buf,TEXT("MOB_%d\0"),i);
			pMOB->SetName(buf,(int)_tcslen(buf)+1);
			Add(i,pMOB);
		}
	}

	return true;
}

void CMOBManager::Exit()
{
	//CMonster* pMOB = NULL;

	for(int i = 1;i<=MAX_MOB;++i)
	{
		Delete(i);
	}
}


void CMOBManager::Process(const float& fElapsedTime)
{
	//DebugPrint("CMOBManager::OnUpdate(%0.2f)\n",fElapsedTime);

	CGuardLock guard(&m_LockObject);

	std::map<CHARID,CMonster*>::iterator itr = m_mapList.begin();
	while(itr != m_mapList.end())
	{
		((CMonster*)((*itr).second))->Process(fElapsedTime);
		++itr;
	}
}
