// StaticManager.cpp
#include "stdafx.h"

//#include "ItemManager.h"
//CItemManager* CItemManager::m_pInstance = NULL;

#include "MOBManager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

CMOBManager_T* CMOBManager_T::m_pInstance = NULL;


#include "WaitingListManager.h"
CWaitingListManager* CWaitingListManager::m_pInstance = NULL;