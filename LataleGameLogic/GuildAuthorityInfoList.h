#pragma once
#pragma warning(disable:4996)

#include "GlobalDefines_Share.h"

typedef struct _tagGUILDAUTHORITYINFO
{
	UINT8					byGrade;
	UINT8					arrAuthority[GUILD_MAX_AUTHORITY];

	_tagGUILDAUTHORITYINFO() { memset(this, 0, sizeof(GUILDAUTHORITYINFO)); }

} GUILDAUTHORITYINFO, *PGUILDAUTHORITYINFO;

#include <map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef map<UINT8, GUILDAUTHORITYINFO*>					STL_GuildAuthorityInfoList;
typedef map<UINT8, GUILDAUTHORITYINFO*>::iterator		STL_GuildAuthorityInfoList_i;
typedef map<UINT8, GUILDAUTHORITYINFO*>::value_type		STL_GuildAuthorityInfoList_vt;
typedef pair<STL_GuildAuthorityInfoList_i, bool>		STL_GuildAuthorityInfoList_pr;

class CGuildAuthorityInfoList
{
private:
	STL_GuildAuthorityInfoList	m_stlGuildAuthorityInfoList;

public:
	CGuildAuthorityInfoList(void);
	virtual ~CGuildAuthorityInfoList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT8 byGrade, GUILDAUTHORITYINFO* pGuildAuthorityInfo);
	bool Delete(UINT8 byGrade);
	GUILDAUTHORITYINFO* Find(UINT8 byGrade);
	void ViewData(GUILDAUTHORITYINFO* pGuildAuthorityInfo);
	void Dump();
	void Dump(GUILDAUTHORITYINFO* pGuildAuthorityInfo);

public:
	bool Init();
	bool IsAuthority(UINT8 byGrade, UINT8 byAuthority);

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CGuildAuthorityInfoList*	m_pInstance;

public:
	static CGuildAuthorityInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CGuildAuthorityInfoList;
		}
		return m_pInstance;
	}
};

#define GetGuildAuthorityInfoList()	(CGuildAuthorityInfoList::GetInstance())