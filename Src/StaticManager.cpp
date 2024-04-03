// StaticManager.cpp
#include "stdafx.h"
#include "StaticManager.h"


#include "MAPManager.h"
CMapManager* CMapManager::m_pInstance = NULL;

/*
#include "ItemManager.h"
CItemManager* CItemManager::m_pInstance = NULL;

#include "NPCManager.h"
CNPCManager* CNPCManager::m_pInstance = NULL;
*/

#include "WaitingListManager.h"
CWaitingListManager* CWaitingListManager::m_pInstance = NULL;