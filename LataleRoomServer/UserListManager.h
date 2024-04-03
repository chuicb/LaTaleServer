#pragma once

#include "GlobalDefines.h"

#include <map>
using namespace stdext;

#define MAX_MEMBER_COUNT 50

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef map<INT32, CHARACTER_BASICINFO*>				STL_MemberList;
typedef map<INT32, CHARACTER_BASICINFO*>::iterator		STL_MemberList_i;
typedef map<INT32, CHARACTER_BASICINFO*>::value_type	STL_MemberList_vt;
typedef pair<STL_MemberList_i, bool>					STL_MemberList_pr;

class CUserListManager
{
	STL_MemberList		m_mapUserList;
	UINT32				m_uiDefined_MaxMemberCount;				// 방 인원 제한.
	UINT32				m_uiDefined_MaxUserCount;				// 이상형 검색 결과 갯수.

public:
	CUserListManager(void);
	~CUserListManager(void);

	bool Init();
	void Clear();
	bool AddorModifyUserList(UINT32 uiID, CHARACTER_BASICINFO* pCharacter_BasicInfo);
	bool DeleteUserList(UINT32 uiID);
	CHARACTER_BASICINFO* FindUserList(UINT32 uiID);
	CHARACTER_BASICINFO* FindUserList(TCHAR* pCharName);
	void SetDefinedMaxMemberCount(UINT32 uiDefined_MaxMemberCount){ m_uiDefined_MaxMemberCount = uiDefined_MaxMemberCount; };
	UINT32 GetDefinedMaxMemberCount(){ return m_uiDefined_MaxMemberCount; };
	void SetDefinedMaxUserCount(UINT32 uiDefined_MaxUserCount){ m_uiDefined_MaxUserCount = uiDefined_MaxUserCount; };
	UINT32 GetDefinedMaxUserCount(){ return m_uiDefined_MaxUserCount; };
	void DeleteUserListInServer(SERVER_ID uiServerID);

	STL_MemberList* GetMemberList() { return &m_mapUserList; } // 외부에서 사용하도록 만듬.

	void Test_MakeBot(UINT32 uiCount = 0);

	// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CUserListManager*	m_pInstance;
	CUserListManager(const CUserListManager&);					// 복사본 생성 방지
	CUserListManager& operator=(const CUserListManager&);		// 대입에 의한 생성 방지

public:
	static CUserListManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CUserListManager;
		}
		return m_pInstance;
	}
};

#define GetUserListMgr()	(CUserListManager::GetInstance())

