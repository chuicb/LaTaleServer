#include "StdAfx.h"
#include ".\marriageinfo.h"

CMarriageInfo::CMarriageInfo(void)
{
	Reset();
}

CMarriageInfo::~CMarriageInfo(void)
{
}

CPC* CMarriageInfo::GetParent()
{
	return m_pParent;
}
void CMarriageInfo::SetParent(CPC* pPC)
{
	m_pParent = pPC;
}

void CMarriageInfo::Clear()
{
	m_byIsMarried = false;
	memset(&m_MarriageInfo, 0, sizeof(m_MarriageInfo));
	m_charIDForBeg = 0;
}
//	结婚信息初始化
void  CMarriageInfo::Reset()
{
	m_byIsMarried = false;
	memset(&m_MarriageInfo, 0, sizeof(m_MarriageInfo));
	m_charIDForBeg = 0;
	m_pParent = NULL;
}

//	结婚状态查询相关
bool CMarriageInfo::IsMarried()
{
	return m_byIsMarried;
}
void CMarriageInfo::SetMarried(bool bIsMarried)
{
	m_byIsMarried = bIsMarried;
}

//	结婚信息相关	
void CMarriageInfo::SetMarriageInfo(t_Marriage_Info& info)
{
	memcpy(&m_MarriageInfo, &info, sizeof(m_MarriageInfo));
}
t_Marriage_Info& CMarriageInfo::GetMarriageInfo()
{
	return m_MarriageInfo;
}	

//	求婚相关
CHARID  CMarriageInfo::GetCharIDForBeg()
{
	return m_charIDForBeg;
}
void CMarriageInfo::SetCharIDForBeg(CHARID charID)
{
	m_charIDForBeg = charID;
}
