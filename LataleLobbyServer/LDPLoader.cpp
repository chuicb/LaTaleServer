#include "stdafx.h"

//#include "PacketID.h"
#include "LDPLoader.h"

extern TCHAR g_szRescourceDir[MAX_PATH];

CLDPLoader::CLDPLoader(void) : m_pLDTManager(NULL)
{
}

CLDPLoader::~CLDPLoader(void)
{
	if(m_pLDTManager)
		m_pLDTManager->Release();
}

bool CLDPLoader::Init()
{
	m_pLDTManager = SPLDTManager::Create();
	if(!m_pLDTManager)
		return false;

	m_pLDTManager->SetResourceDir(g_szRescourceDir);

	return true;
}
