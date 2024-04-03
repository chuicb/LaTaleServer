#pragma once

#include "../LataleMapLoader/SPLDTManager.h"

class CLDPLoader
{
public:
	CLDPLoader(void);
	virtual ~CLDPLoader(void);

	bool Init();
	// 2007.06.07 dhpark Init() 이후에 써야함.
	SPLDTManager* GetLDTManager() { return m_pLDTManager; }

private:
	SPLDTManager* m_pLDTManager;
};
