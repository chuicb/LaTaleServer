// LockPool.cpp

#include "StdAfx.h"

#include "LockObject.h"
#include "GuardLock.h"

#include "LockPool.h"

CLockPool* CLockPool::m_pInstance = NULL;

#define CHECK_PARAM(X) if(X == NULL){assert(false && "##X == NULL");return false;}


CLockPool::CLockPool(void) 
{
}

CLockPool::~CLockPool(void) 
{
	hmLockList::iterator pos = m_hmLockList.begin();
	while(pos!=m_hmLockList.end())
	{
		CLockObject* pLockObject = (*pos).second;
		SAFE_DELETE(pLockObject);	
		++pos;
	}
	m_hmLockList.clear();
}

bool CLockPool::Init()
{
	return true;
}

// Pool에 새로운 LockObject 등록. (App::OnStartup()에서 실행토록 하자.)
bool CLockPool::Register(TCHAR* pszLockName)
{
	CHECK_PARAM(pszLockName);

	CGuardLock lock(&m_LockObject);

	string sKey = pszLockName;
	CLockObject* pLockObject = new CLockObject;
	if(!pLockObject) 
	{
		assert(false && "pLockObject == NULL");
		return false;
	}
	m_hmLockList.insert(hmLockList::value_type(sKey,pLockObject));
	return true;
}

// Pool에서 LockObject 등록 해제. (APP::OnCleanup()에서 실행토록 하자.)
// 프로그램 실행 도중에LockObject를 삭제하는 것은 절대 지양!!!
bool CLockPool::Unregister(TCHAR* pszLockName)
{
	CHECK_PARAM(pszLockName);
	CGuardLock lock(&m_LockObject);
	string sKey = pszLockName;
	hmLockList::iterator pos = m_hmLockList.find(sKey);
	if(pos != m_hmLockList.end())
	{
		CLockObject* pLockObject = (*pos).second;
		if(pLockObject)
		{
			SAFE_DELETE(pLockObject);
			return true;
		}
	}
	return false;
}

// 프로그램 실행도중에 LockObject가 제거되는 상황은 없다는 전제 ^^;
bool CLockPool::Lock(TCHAR* pszLockName)
{
	CHECK_PARAM(pszLockName);

	string sKey = pszLockName;
	hmLockList::iterator pos = m_hmLockList.find(sKey);
	if(pos != m_hmLockList.end())
	{
		CLockObject* pLockObject = (*pos).second;
		if(pLockObject)
		{
			pLockObject->Lock();
			return true;
		}
	}
	return false;
}

bool CLockPool::Unlock(TCHAR* pszLockName)
{
	CHECK_PARAM(pszLockName);

	string sKey = pszLockName;
	hmLockList::iterator pos = m_hmLockList.find(sKey);
	if(pos != m_hmLockList.end())
	{
		CLockObject* pLockObject = (*pos).second;
		if(pLockObject)
		{
			pLockObject->Unlock();
			return true;
		}
	}
	return false;
}
//
//bool CLockPool::IsLocked(TCHAR* pszLockName)
//{
//	CHECK_PARAM(pszLockName);
//	CGuardLock lock(&m_LockObject);
//	string sKey = pszLockName;
//	hmLockList::iterator pos = m_hmLockList.find(sKey);
//	if(pos != m_hmLockList.end())
//	{
//		CLockObject* pLockObject = (*pos).second;
//		if(pLockObject)
//		{
//			//pLockObject->IsLocked();
//			assert(false);
//			return true;
//		}
//	}
//	return false;
//}