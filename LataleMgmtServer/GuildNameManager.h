///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.04.16 dhpark
// Note		: 길드명 관리자(예약용)
///////////////////////////////////////////////////////////////////////////////
#pragma once
#pragma warning(disable:4996)

#include "GlobalDefines_Share.h"
#include "ReserveName.h"

#include <map>
#include <string>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef map<string, CReserveName*>				STL_GuildNameList;
typedef map<string, CReserveName*>::iterator	STL_GuildNameList_i;
typedef map<string, CReserveName*>::value_type	STL_GuildNameList_vt;
typedef pair<STL_GuildNameList_i, bool>			STL_GuildNameList_pr;

class CReserveNameManager
{
private:
	STL_GuildNameList	m_stlGuildNameList;

public:
	CReserveNameManager(void);
	virtual ~CReserveNameManager(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(char* pszGName, CReserveName* pReserveName);
	bool Delete(char* pszGName);
	CReserveName* Find(char* pszGName);
	CReserveName* FindByUppercase(char* pszGName);
	void ViewData(CReserveName* pReserveName);
	void Dump();
	void Dump(CReserveName* pReserveName);
	void CheckTimeout();

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CReserveNameManager*	m_pInstance;

public:
	static CReserveNameManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CReserveNameManager;
		}
		return m_pInstance;
	}
};

#define GetGuildNameMgr()	(CReserveNameManager::GetInstance())