///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.12.09 zjp
// Note		: 婚礼
///////////////////////////////////////////////////////////////////////////////
#pragma once
#pragma warning(disable:4996)

#include "GlobalDefines_Share.h"

#include <map>
using namespace stdext;

#ifdef __ADD_WEDDING

#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

class CWeddingCH;

typedef map<INT32, CWeddingCH*>				STL_WeddingCHList;
typedef map<INT32, CWeddingCH*>::iterator	STL_WeddingCHList_i;
typedef map<INT32, CWeddingCH*>::value_type	STL_WeddingCHList_vt;
typedef pair<STL_WeddingCHList_i, bool>		STL_WeddingCHList_pr;

class CWeddingCH
{
public:
	CWeddingCH();
	~CWeddingCH();
public:
	void Clear();
	void SetWeddingCH(DBWEDDING* pDBWeddingCH);
	UINT32 GetWeddingCHID();
public:
	UINT32		m_uiWeddingID;				// 结婚的MarriageID
	UINT32		m_uiCharID1;				// 结婚双方的CharID
	UINT32		m_uiCharID2;				// 结婚双方的CharID
	UINT32		m_uiCertificateCode;		// 结婚的证件号
	time_t		m_tMarriageTime;			// 结婚登记时间
	time_t		m_tWeddingTime;				// 预定婚礼时间
};

class CWeddingCHManager
{
private:
	STL_WeddingCHList	m_stlWeddingCHList;

public:
	CWeddingCHManager(void);
	virtual ~CWeddingCHManager(void);

// STL阑 荤侩窍绰 努贰胶狼 扁夯窃荐甸
public:
	void Clear();
	bool Add(INT32 iGNum, CWeddingCH* pWeddingCH);
	bool Delete(INT32 iGNum);
	CWeddingCH* Find(INT32 iGNum);
	void Process();

private:
	static CWeddingCHManager*	m_pInstance;

public:
	static CWeddingCHManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CWeddingCHManager;
		}
		return m_pInstance;
	}
private:
	// 是否从MGMT上请求过订婚的信息
	bool		m_bInitialed;
	// 是否从MGMT上取到数据
	bool		m_bGot;
};

#define GetWeddingCHMgr()	(CWeddingCHManager::GetInstance())
#endif 