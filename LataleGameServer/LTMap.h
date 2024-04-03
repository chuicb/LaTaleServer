#pragma once

#include "IUpdater.h"

class CLTMap : public IUpdater
{
public:
	CLTMap(void);
	virtual ~CLTMap(void);
	TCHAR* m_pszAttrFileName;
	MAPID m_uiMapID;
	void SetMapID(MAPID mapID);
	int Init(MAPID mapID,TCHAR* pszAttrFileName);

	virtual void OnUpdate(DWORD dwDT);

private:
};
