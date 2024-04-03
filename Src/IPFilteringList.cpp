// IPFiltering.cpp

#include "StdAfx.h"
#include "IPFilteringList.h"
#include <assert.h>

#define SECTION_ALLOWED		"allowed"
#define SECTION_DENY		"deny"
#define SECTION_CHEAT_ALLOWED	"cheat_allowed"

CIPFilteringList::CIPFilteringList(void)
{
}

CIPFilteringList::~CIPFilteringList(void)
{
	m_sDeny.clear();
	m_sAllowed.clear();
	m_sCheatAllowed.clear();
}

bool CIPFilteringList::Init(TCHAR* pszFilteringFileFullPath)
{
	if(!pszFilteringFileFullPath)
	{
		assert(false && "pszFilteringFileFullPath == NULL");
		return false;
	}

	TCHAR szBuf[MAX_PATH] = {0,};

	DWORD dwLen = GetPrivateProfileSection(SECTION_ALLOWED,szBuf,MAX_PATH,pszFilteringFileFullPath);
	ParseString(szBuf,dwLen,m_sAllowed);

	dwLen = GetPrivateProfileSection(SECTION_DENY,szBuf,MAX_PATH,pszFilteringFileFullPath);
	ParseString(szBuf,dwLen,m_sDeny);

	dwLen = GetPrivateProfileSection(SECTION_CHEAT_ALLOWED,szBuf,MAX_PATH,pszFilteringFileFullPath);
	ParseString(szBuf,dwLen,m_sCheatAllowed);

#ifdef _DEBUG
	Dump();
#endif

	return true;
}

// NULL terminated 문자열들을 파싱하여 vector에 추가한다.
void CIPFilteringList::ParseString(TCHAR* pszString,int nLen,std::vector<std::string>& sList)
{
	TCHAR* pstr = pszString;

	sList.clear();

	if(nLen < 1)
		return;

	TCHAR* pstr2;
	TCHAR* pstr3;
	TCHAR szBuf[MAX_PATH];
	int nTemp = 0;
	int nTotal = 0;

	while(true)
	{
		_tcscpy(szBuf,pstr);
		nTemp = (int)_tcslen(szBuf);
		if(nTemp < 1) break;
		nTemp += 1;		// len + '\0'

		// LTrim
		pstr2 = szBuf;
		while(isspace(*pstr2))
			++pstr2;

		// '*' 제거
		pstr3 = pstr2;
		while(*pstr3)
		{
			if(*pstr3 == '*')
			{
				*pstr3 = '\0';
			}
			++pstr3;
		}

		sList.push_back(pstr2);

		pstr += nTemp;
		nTotal += nTemp;
		if(nTotal >= nLen) break;
	}
}

void CIPFilteringList::Dump()
{
	DebugPrint("IPFiltering [allowed] : \n");
	for(int i=0;i<(int)m_sAllowed.size();++i)
	{
		DebugPrint("\t%s\n",m_sAllowed[i].c_str());
	}

	DebugPrint("IPFiltering [deny] : \n");
	for(int i=0;i<(int)m_sDeny.size();++i)
	{
		DebugPrint("\t%s\n",m_sDeny[i].c_str());
	}

	DebugPrint("IPFiltering [cheat_allowed] : \n");
	for(int i=0;i<(int)m_sCheatAllowed.size();++i)
	{
		DebugPrint("\t%s\n",m_sCheatAllowed[i].c_str());
	}
 }

// Filtering IP 목록에서 해당 IP가 allowed 인지 확인한다.
bool CIPFilteringList::IsAllowed(TCHAR* pszString)
{
	bool bAllowed = true;		// 기본적으로 모든 연결을 허용되고, deny 섹션에 등록된 IP 들만 접속 불허됨

	//1. [deny]
	for(int i=0;i<(int)m_sDeny.size();++i)
	{
		if(_tcsnicmp(m_sDeny[i].c_str(),pszString,m_sDeny[i].length()) == 0)
		{
			bAllowed = false;
			break;
		}
	}

	//2. [allowed]
	for(int i=0;i<(int)m_sAllowed.size();++i)
	{
		if(_tcsnicmp(m_sAllowed[i].c_str(),pszString,m_sAllowed[i].length()) == 0)
		{
			bAllowed = true;
			break;
		}
	}

	return bAllowed;
}

bool CIPFilteringList::IsCheatAllowed(TCHAR* pszString)
{
	bool bAllowed = false;		// 기본적으로 모두 Cheat 사용 불허. 목록에 있는 IP에서만 허용

	for(int i=0;i<(int)m_sCheatAllowed.size();++i)
	{
		if(_tcsnicmp(m_sCheatAllowed[i].c_str(),pszString,m_sCheatAllowed[i].length()) == 0)
		{
			bAllowed = true;
			break;
		}
	}

	return bAllowed;
}