#include "StdAfx.h"
#include ".\ltmap.h"
#include "FunctionDebugger.h"
#include "LT_Error.h"

CLTMap::CLTMap(void)
: m_pszAttrFileName(NULL),
	m_uiMapID(0)
{
}

CLTMap::~CLTMap(void)
{
	SAFE_DELETE_ARRAY(m_pszAttrFileName);
}

inline void CLTMap::SetMapID(MAPID mapID)
{
	::InterlockedExchange(reinterpret_cast<LPLONG>(&m_uiMapID),mapID);
}

void CLTMap::OnUpdate(DWORD dwDT)
{
#ifdef _DEBUG
	char szBuf[100];
	_stprintf(szBuf,TEXT("CLTMap::OnUpdate(%ld)"),dwDT);
	CFunctionDebugger funcLogger(szBuf);
#endif

	if(dwDT < 1) return;

//	m_PCManager.OnUpdate();
//	m_NPCManager.OnUpdate();
//	m_ItemManager.OnUpdate();
}


int CLTMap::Init(MAPID mapID,TCHAR* pszAttrFileName)
{
	CHECK_ERROR2(pszAttrFileName,NULL,LT_ERROR_INVALID_FILENAME);

	SetMapID(mapID);
	TCHAR* pszFileName = new TCHAR[_tcslen(pszAttrFileName)+1];
	if(NULL == pszFileName) return LT_ERROR_NEW;

	strcpy(pszFileName,pszAttrFileName);

	// 2005.11.24 dhpark new & delete 검사에 의해서 추가합니다.
	delete [] pszFileName;

	// File Loader
	assert(false && "Attribute File Loader");

	return LT_NO_ERROR;
}