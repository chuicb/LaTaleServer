// BlockList.h

/*
 *	
	차단 목록 관리

	LockObject는 외부에서 제공

 */

#pragma once


#include <set>
#include <string>

using namespace std;
using namespace stdext;

class CLockObject;
class CPacketComposer;

class CBlockList
{
public:
	CBlockList(void);
	virtual ~CBlockList(void);

	void SetLockObject(CLockObject* pLockObject){m_pLockObject = pLockObject;}

	void Clear();

	void Lock(){
		if(m_pLockObject) m_pLockObject->Lock();
		else
		{
			assert(false && "CBlockList::m_pLockObject == NULL");
		}
	}
	void Unlock(){
		if(m_pLockObject) m_pLockObject->Unlock();
		else
		{
			assert(false && "CBlockList::m_pLockObject == NULL");
		}
	}

	int Add(const string& sCharName);
	int Delete(const string& sCharName);
	bool IsBlocked(TCHAR* pszCharName);

	int GetCount(){return (int)m_setBlockList.size();}

	void Dump();
	void MakePacketForGetList(CPacketComposer* pPacket);

	bool IsDBLoaded(){return m_bDBLoaded;}
	void CheckDBLoaded(){m_bDBLoaded = true;}

private:

	bool m_bDBLoaded;

	typedef set<string> setBlockList;
	setBlockList m_setBlockList;

	CLockObject* m_pLockObject;
};
