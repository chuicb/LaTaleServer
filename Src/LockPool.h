// LockPool.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CLockPool
// Comment     : Lock Pool. LockObject를 프로그램 실행도중에 등록해제하는 것은 절대 지양
//					Why? Lock()/Unlock() 수행 시, hash_map Iterator 유효성 보장 안되므로.
//
// Creation    : hoshim 2005-05-13 오후 01:38:00
//***************************************************************************

#pragma once


#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	// .NET2003 전용 해시맵 사용때문에.. 
#endif
#include <hash_map>
#include <string>
using namespace std;
using namespace stdext;

class CLockObject;

class CLockPool
{
public:
	CLockPool(void);
	virtual ~CLockPool(void);

	bool Init();
	bool Register(TCHAR* pszLockName);				// Create
	bool Unregister(TCHAR* pszLockName);			// Destroy

	//bool IsLocked(TCHAR* pszLockName);			// 미구현

	bool Lock(TCHAR* pszLockName);
	bool Unlock(TCHAR* pszLockName);

private:

	typedef hash_map<string,CLockObject*> hmLockList;
	hmLockList m_hmLockList;

	CLockObject m_LockObject;

	static CLockPool* m_pInstance;

	CLockPool(const CLockPool&);					// 복사본 생성 방지
	CLockPool& operator=(const CLockPool&);			// 대입에 의한 생성 방지

public:
	static CLockPool* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CLockPool;
		}
		return m_pInstance;
	}
};

#define GetLockPool()	(CLockPool::GetInstance())
