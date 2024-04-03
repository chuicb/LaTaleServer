// CStaticManager.h: interface for the CStaticManager class.
//
//////////////////////////////////////////////////////////////////////

#pragma once

#include "basetypes.h"
#include "CSingleton.h"

template<class T,UINT32 MaxSize>
class CStaticManager : public CSingleton  
{
public:
	CStaticManager();
	virtual ~CStaticManager();
private:
	T* m_pData;
	
};

//////////////////////////////////////////////////////////////////////

//typedef CStaticManager<CNPC,MAX_CLIENT_SESSION> CPCManager;
//typedef CStaticManager<CPC,MAX_NPC> CNPCManager;
//typedef CStaticManager<CItem,MAX_ITEM> CItemManager;

typedef CStaticManager<UINT16,1000> CTestManager;

//////////////////////////////////////////////////////////////////////
