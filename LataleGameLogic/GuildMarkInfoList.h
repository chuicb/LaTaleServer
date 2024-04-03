#pragma once
#pragma warning(disable:4996)

#include "GlobalDefines_Share.h"
#include "CommandManager.h"

typedef struct _tagGUILDMARKINFO
{
	UINT32					uiGuildMarkID;
	UINT8					byType;
	INT32					iTotalCnt_Require;
	REQUIRE_CMD				arrRequire[GUILDMARK_MAX_REQUIRE];
	INT32					iEly;
	ITEMID					uiConsumptionItemID;
	UINT8					byConsumptionItemCount;
	UINT8					byIndex;

	_tagGUILDMARKINFO() { memset(this, 0, sizeof(GUILDMARKINFO)); }

} GUILDMARKINFO, *PGUILDMARKINFO;

#include <map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef map<UINT32, GUILDMARKINFO*>				STL_GuildMarkInfoList;
typedef map<UINT32, GUILDMARKINFO*>::iterator		STL_GuildMarkInfoList_i;
typedef map<UINT32, GUILDMARKINFO*>::value_type	STL_GuildMarkInfoList_vt;
typedef pair<STL_GuildMarkInfoList_i, bool>			STL_GuildMarkInfoList_pr;

class CGuildMarkInfoList
{
private:
	STL_GuildMarkInfoList	m_stlGuildMarkInfoList;

public:
	CGuildMarkInfoList(void);
	virtual ~CGuildMarkInfoList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiGuildMarkID, GUILDMARKINFO* pGuildMarkInfo);
	bool Delete(UINT32 uiGuildMarkID);
	GUILDMARKINFO* Find(UINT32 uiGuildMarkID);
	void ViewData(GUILDMARKINFO* pGuildMarkInfo);
	void Dump();
	void Dump(GUILDMARKINFO* pGuildMarkInfo);

public:
	bool Init();

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CGuildMarkInfoList*	m_pInstance;

public:
	static CGuildMarkInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CGuildMarkInfoList;
		}
		return m_pInstance;
	}
};

#define GetGuildMarkInfoList()	(CGuildMarkInfoList::GetInstance())