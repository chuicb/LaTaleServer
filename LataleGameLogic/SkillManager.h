#pragma once

#include "DataStructure.h"
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	// .NET2003 전용 해시맵 사용때문에.. 
#endif
#include <hash_map>

using namespace stdext;

#include "Skill.h"

class CSkillManager
{
public:
	typedef hash_map<int, CSkillInfo*> SKILL_INFOS;
	SKILL_INFOS &GetSkillInfoList()		{ return m_SkillList;}

	CSkillInfo*	GetSkillInfo(int);
	bool SetSkillInfo(CSkillInfo *pSkill);

	bool LoadLearnSkillLDT(TCHAR* pszDescriptor);

	bool Init();

	CSkillManager();
	virtual ~CSkillManager();
private:
	SKILL_INFOS m_SkillList;
	
//------------------------------------------------------------------------
//
//	Singleton 
//
//------------------------------------------------------------------------

public:
	static CSkillManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CSkillManager;
		}
		return m_pInstance;
	}

private:
	static CSkillManager* m_pInstance;

	CSkillManager(const CSkillManager&);					// 복사본 생성 방지
	CSkillManager& operator=(const CSkillManager&);		// 대입에 의한 생성 방지

};

#define GetSkillMgr()	(CSkillManager::GetInstance())