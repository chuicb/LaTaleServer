#include "StdAfx.h"
#include ".\pet.h"

CPet::CPet(void)
{
	memset(&m_petAttr, 0, sizeof(m_petAttr));
	//	宠物主人
	m_userID = 0;
	m_charID = 0;

	//	宠物技能管理
	m_vecSkillHandle.clear();	
}

CPet::~CPet(void)
{
}


void CPet::SetPetAttr(t_Pet_Attr& petAttr)
{
	m_petAttr = petAttr;
}
t_Pet_Attr CPet::GetPetAttr()
{
	return m_petAttr;
}
void CPet::UpdatePetAttr(t_Pet_Attr& petAttr)
{
	m_petAttr = petAttr;
}

size_t CPet::GetSkillCount()
{
	return m_vecSkillHandle.size();
}


void CPet::SetUserID(USERID uID)
{
	m_userID = uID;
}
void CPet::SetCharID(CHARID charID)
{
	m_charID = charID;
}
USERID CPet::GetUserID()
{
	return m_userID;
}
CHARID CPet::GetCharID()
{
	return m_charID;
}


bool CPet::AddSkill(t_Pet_Skill Skill)
{	
	bool bFinded = false;
	for (size_t sIndex = 0; sIndex < m_vecSkillHandle.size(); ++sIndex)
	{
		t_Pet_Skill petSkill = m_vecSkillHandle.at(sIndex);
		if (Skill.nSkillID == petSkill.nSkillID && Skill.nSkillLevel == petSkill.nSkillLevel)
		{
			bFinded = true;
		}		
	}
	if (!bFinded)
	{
		m_vecSkillHandle.push_back(Skill);
	}
	return true;
}
bool CPet::IsLearnedSkill(t_Pet_Skill Skill)
{
	for (size_t sIndex = 0; sIndex < m_vecSkillHandle.size(); ++sIndex)
	{
		t_Pet_Skill petSkill = m_vecSkillHandle.at(sIndex);
		if (Skill.nSkillID == petSkill.nSkillID && Skill.nSkillLevel == petSkill.nSkillLevel)
		{			
			return true;
		}
	}
	return false;
}
bool CPet::LearnSkill(t_Pet_Skill Skill)
{
	for (size_t sIndex = 0; sIndex < m_vecSkillHandle.size(); ++sIndex)
	{
		t_Pet_Skill petSkill = m_vecSkillHandle.at(sIndex);
		if (Skill.nSkillID != petSkill.nSkillID || Skill.nSkillLevel != petSkill.nSkillLevel)
		{
			m_vecSkillHandle.push_back(Skill);
			return true;
		}
	}
	return false;
}
bool CPet::DiscardSkill(t_Pet_Skill Skill)
{
	for (vector<t_Pet_Skill>::iterator _ito = m_vecSkillHandle.begin(); _ito != m_vecSkillHandle.end(); ++_ito)
	{
		if (_ito->nSkillID == Skill.nSkillID && _ito->nSkillLevel == Skill.nSkillLevel)
		{
			m_vecSkillHandle.erase(_ito);
			return true;
		}
	}
	return false;
}
bool CPet::GetSkill(size_t sIndex, t_Pet_Skill& skill)
{
	if (sIndex > m_vecSkillHandle.size())
	{
		return false;
	}
	skill = m_vecSkillHandle.at(sIndex);
	return true;
}