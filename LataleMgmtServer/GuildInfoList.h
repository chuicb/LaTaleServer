#pragma once
#pragma warning(disable:4996)

typedef struct _tagGUILDINFO
{
	UINT32					uiGuildID;
	UINT8					byGType;
	UINT8					byGRank;
	INT32					iMaxMemberCnt;

	_tagGUILDINFO() { memset(this, 0, sizeof(GUILDINFO)); }

} GUILDINFO, *PGUILDINFO;

#include <map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef map<UINT32, GUILDINFO*>				STL_GuildInfoList;
typedef map<UINT32, GUILDINFO*>::iterator	STL_GuildInfoList_i;
typedef map<UINT32, GUILDINFO*>::value_type	STL_GuildInfoList_vt;
typedef pair<STL_GuildInfoList_i, bool>		STL_GuildInfoList_pr;

class CGuildInfoList
{
private:
	STL_GuildInfoList	m_stlGuildInfoList;

public:
	CGuildInfoList(void);
	virtual ~CGuildInfoList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiGuildID, GUILDINFO* pGuildInfo);
	bool Delete(UINT32 uiGuildID);
	GUILDINFO* Find(UINT32 uiGuildID);
	GUILDINFO* Find(UINT8 byGType, UINT8 byGRank);
	void ViewData(GUILDINFO* pGuildInfo);
	void Dump();
	void Dump(GUILDINFO* pGuildInfo);

public:
	bool Init();
	bool LoadGuildInfoList(TCHAR* pszDescriptor);		// RES_FNAME_LDT_GUILDINFO

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CGuildInfoList*	m_pInstance;

public:
	static CGuildInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CGuildInfoList;
		}
		return m_pInstance;
	}
};

#define GetGuildInfoList()	(CGuildInfoList::GetInstance())