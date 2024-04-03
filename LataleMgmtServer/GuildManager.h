///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.04.11 dhpark
// Note		: 길드 관리자
///////////////////////////////////////////////////////////////////////////////
#pragma once
#pragma warning(disable:4996)

#include "GlobalDefines_Share.h"
#include "Guild.h"

#include <map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef map<INT32, CGuild*>				STL_GuildList;
typedef map<INT32, CGuild*>::iterator	STL_GuildList_i;
typedef map<INT32, CGuild*>::value_type	STL_GuildList_vt;
typedef pair<STL_GuildList_i, bool>		STL_GuildList_pr;

class CGuildManager
{
private:
	STL_GuildList	m_stlGuildList;

public:
	CGuildManager(void);
	virtual ~CGuildManager(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(INT32 iGNum, CGuild* pGuild);
	bool Delete(INT32 iGNum);
	CGuild* Find(INT32 iGNum);
	CGuild* Find(char* pszGName);
	void ViewData(CGuild* pGuild);
	void Dump();
	void Dump(CGuild* pGuild);
	STL_GuildList* GetGuildList() { return &m_stlGuildList; } // 외부에서 사용하도록 만듬.
	void DisconnectServer(UINT16 wServerID);
	void Process(CServerMainThread* pServerMainThread);

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CGuildManager*	m_pInstance;

public:
	static CGuildManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CGuildManager;
		}
		return m_pInstance;
	}
};

#define GetGuildMgr()	(CGuildManager::GetInstance())