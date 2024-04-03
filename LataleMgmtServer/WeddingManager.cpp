#include "StdAfx.h"
#include "WeddingManager.h"

time_t Timestamp2Time(TIMESTAMP_STRUCT& stamp)
{
	tm tmTime = {
		stamp.second,
		stamp.minute,
		stamp.hour,
		stamp.day,
		stamp.month-1,
		stamp.year-1900,
		0,
		0
	};

	return mktime(&tmTime);
}

void Time2Timestamp(time_t& t, TIMESTAMP_STRUCT& stamp)
{
	struct tm*		p		= localtime(&t);

	stamp.second			= p->tm_sec;
	stamp.minute			= p->tm_min;
	stamp.hour				= p->tm_hour;
	stamp.day				= p->tm_mday;
	stamp.month				= p->tm_mon+1;
	stamp.year				= p->tm_year+1900;
}

////////////////////////////////////////////////////////////////////////////////
// class CWedding;
CWedding::CWedding()
{
	Clear();
}

CWedding::~CWedding()
{
	Clear();
}

void CWedding::Clear()
{
	m_uiWeddingID			= 0;
	m_uiCharID1				= 0;
	m_uiCharID2				= 0;
	m_uiCertificateCode		= 0;
	m_tMarriageTime			= 0;
	m_tWeddingTime			= 0;
}

void CWedding::SetWedding(DBWEDDING* pDBWedding)
{
	if (pDBWedding == NULL)
		return;

	m_uiWeddingID		= pDBWedding->uiWeddingID;
	m_uiCharID1			= pDBWedding->uiCharID1;
	m_uiCharID2			= pDBWedding->uiCharID2;
	m_uiCertificateCode	= 0;
	m_tMarriageTime		= Timestamp2Time(pDBWedding->tMarriageTime);
	m_tWeddingTime		= Timestamp2Time(pDBWedding->tWeddingTime);
}

UINT32 CWedding::GetWeddingID()
{
	return m_uiWeddingID;
}

////////////////////////////////////////////////////////////////////////////////
// class CWeddingManager;
CWeddingManager* CWeddingManager::m_pInstance = NULL;

CWeddingManager::CWeddingManager(void)
{
	Clear();
}

CWeddingManager::~CWeddingManager(void)
{
	Clear();
}

void CWeddingManager::Clear()
{
	for(STL_WeddingList_i it = m_stlWeddingList.begin(); it != m_stlWeddingList.end(); ++it)
	{
		if((*it).second) delete (*it).second;
	}
	m_stlWeddingList.clear();
}

bool CWeddingManager::Add(INT32 iGNum, CWedding* pWedding)
{
	if(m_stlWeddingList.end() != m_stlWeddingList.find(iGNum)) return false;
	STL_WeddingList_pr pr = m_stlWeddingList.insert(STL_WeddingList_vt(iGNum, pWedding));
	if(!pr.second) return false;

	return true;
}

bool CWeddingManager::Delete(INT32 iGNum)
{
	STL_WeddingList_i it = m_stlWeddingList.find(iGNum);
	if(it == m_stlWeddingList.end()) return false;
	if((*it).second) delete (*it).second;
	m_stlWeddingList.erase(iGNum);

	return true;
}

CWedding* CWeddingManager::Find(INT32 iGNum)
{
	STL_WeddingList_i it = m_stlWeddingList.find(iGNum);
	if(it == m_stlWeddingList.end()) return NULL;

	return (*it).second;
}

