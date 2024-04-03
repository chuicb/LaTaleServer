#pragma once

#include "DataStructure.h"
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	// .NET2003 전용 해시맵 사용때문에.. 
#endif
#include <hash_map>

using namespace stdext;

#include "Motion.h"

class CMotionManager
{
public:
	typedef hash_map<int, CMotionInfo*> MOTION_INFOS;
	MOTION_INFOS &GetMotionInfoList()		{ return m_MotionList;}

	CMotionInfo*	GetMotionInfo(int iMotionID);				
	bool SetMotionInfo(CMotionInfo *pMotion);

	CMotionInfo* GetMOBMotionInfo(int iMotionID);
	bool SetMOBMotionInfo(CMotionInfo* pMotion);

	CMotionManager();
	virtual ~CMotionManager();

	bool Init();
private:
	MOTION_INFOS m_MotionList;
	MOTION_INFOS m_MOBMotionList;



	//------------------------------------------------------------------------
	//
	//	Singleton 
	//
	//------------------------------------------------------------------------

public:
	static CMotionManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CMotionManager;
		}
		return m_pInstance;
	}

private:
	static CMotionManager* m_pInstance;

	CMotionManager(const CMotionManager&);					// 복사본 생성 방지
	CMotionManager& operator=(const CMotionManager&);		// 대입에 의한 생성 방지

};

#define GetMotionMgr()	(CMotionManager::GetInstance())