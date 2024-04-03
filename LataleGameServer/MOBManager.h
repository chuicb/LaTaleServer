// MOBManager.h

#include "StaticManager.h"

#include "Monster.h"

typedef CStaticManager<CMonster,CHARID> CMOBManager_T;

class CMOBManager : public CMOBManager_T
{
public:
	CMOBManager(void);
	virtual ~CMOBManager(void);

	virtual bool Init();
	virtual void Exit();

	virtual void Process(const float& fElapsedTime);
};

extern CMOBManager g_MOBManager;

#define GetMOBMgr()			(&g_MOBManager)

#define GetMOBStaticMgr()	(CMOBManager::GetInstance())
