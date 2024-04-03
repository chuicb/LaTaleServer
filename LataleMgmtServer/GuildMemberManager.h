///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.04.11 dhpark
// Note		: 길드멤버 관리자
///////////////////////////////////////////////////////////////////////////////
#pragma once
#pragma warning(disable:4996)

#include "GlobalDefines_Share.h"

#include <map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef map<INT32, GUILD_MEMBER*>				STL_GuildMemberList;
typedef map<INT32, GUILD_MEMBER*>::iterator		STL_GuildMemberList_i;
typedef map<INT32, GUILD_MEMBER*>::value_type	STL_GuildMemberList_vt;
typedef pair<STL_GuildMemberList_i, bool>		STL_GuildMemberList_pr;

class CGuildMemberManager
{
private:
	STL_GuildMemberList	m_stlGuildMemberList;

public:
	CGuildMemberManager(void);
	virtual ~CGuildMemberManager(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(INT32 iCharID, GUILD_MEMBER* pGuildMember);
	bool Delete(INT32 iCharID);
	GUILD_MEMBER* Find(INT32 iCharID);
	GUILD_MEMBER* Find(char* pszName);
	void ViewData(GUILD_MEMBER* pGuildMember);
	void Dump();
	void Dump(GUILD_MEMBER* pGuildMember);
	STL_GuildMemberList* GetGuildMemberList() { return &m_stlGuildMemberList; } // 외부에서 사용하도록 만듬.
	INT32 Size() { return (INT32)m_stlGuildMemberList.size(); }
	void DisconnectServer(UINT16 wServerID);
};
