// FriendList.h

#pragma once

#include <hash_map>
#include <string>

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

using namespace std;
using namespace stdext;

class CLockObject;
class CPacketComposer;

class CFriendList
{
public:
	CFriendList(void);
	virtual ~CFriendList(void);

	void SetLockObject(CLockObject* pLockObject){m_pLockObject = pLockObject;}

	void Clear();

	void Lock(){
		if(m_pLockObject) m_pLockObject->Lock();
		else
		{
			assert(false && "CFriendList::m_pLockObject == NULL");
		}
	}
	void Unlock(){
		if(m_pLockObject) m_pLockObject->Unlock();
		else
		{
			assert(false && "CFriendList::m_pLockObject == NULL");
		}
	}

	int Add(const string& sCharName,PFRIEND_INFO pFriendInfo);
	int Delete(const string& sCharName);
	PFRIEND_INFO GetFrindInfo(TCHAR* pszCharName);

	int GetCount(){return (int)m_hmFriendList.size();}

	void Dump();

	void MakePacketForGetList(CPacketComposer* pPacket);

	bool IsDBLoaded(){return m_bDBLoaded;}
	void CheckDBLoaded(){m_bDBLoaded = true;}

	UINT8 GetRefreshStatusPeriodSec(){return m_uiRefreshPeriodSec;}
	void SetRefreshStatusPeriodSec(UINT8 uiSec){m_uiRefreshPeriodSec = uiSec;}

	void GetList_CharID(vector<CHARID>& vFriendList);

private:
	
	bool	m_bDBLoaded;
	UINT8	m_uiRefreshPeriodSec;								// 0(disable). 클라이언트측에서 친구 상태 갱신 요청 주기 제한값

	typedef hash_map<string,PFRIEND_INFO> hmFriendList;
	hmFriendList m_hmFriendList;

	CLockObject* m_pLockObject;
};