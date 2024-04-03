///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.12.09 zjp
// Note		: 婚礼
///////////////////////////////////////////////////////////////////////////////
#pragma once
#pragma warning(disable:4996)

#include "GlobalDefines_Share.h"

#include <map>
using namespace stdext;

#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

class CWedding;

typedef map<INT32, CWedding*>				STL_WeddingList;
typedef map<INT32, CWedding*>::iterator	STL_WeddingList_i;
typedef map<INT32, CWedding*>::value_type	STL_WeddingList_vt;
typedef pair<STL_WeddingList_i, bool>		STL_WeddingList_pr;

class CWedding
{
public:
	CWedding();
	~CWedding();
public:
	void Clear();
	void SetWedding(DBWEDDING* pDBWedding);
	UINT32 GetWeddingID();
public:
	UINT32		m_uiWeddingID;				// 结婚的MarriageID
	UINT32		m_uiCharID1;				// 结婚双方的CharID
	UINT32		m_uiCharID2;				// 结婚双方的CharID
	UINT32		m_uiCertificateCode;		// 结婚的证件号
	time_t		m_tMarriageTime;			// 结婚登记时间
	time_t		m_tWeddingTime;				// 预定婚礼时间
};

class CWeddingManager
{
private:
	STL_WeddingList	m_stlWeddingList;

public:
	CWeddingManager(void);
	virtual ~CWeddingManager(void);

// STL阑 荤侩窍绰 努贰胶狼 扁夯窃荐甸
public:
	void Clear();
	bool Add(INT32 iGNum, CWedding* pWedding);
	bool Delete(INT32 iGNum);
	CWedding* Find(INT32 iGNum);

	STL_WeddingList& GetList()
	{
		return m_stlWeddingList;
	}
	
private:
	static CWeddingManager*	m_pInstance;

public:
	static CWeddingManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CWeddingManager;
		}
		return m_pInstance;
	}
};

#define GetWeddingMgr()	(CWeddingManager::GetInstance())