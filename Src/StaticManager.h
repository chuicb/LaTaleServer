#pragma once

#include "LockObject.h"
#include "GuardLock.h"

template <class T,class KEYTYPE>
class CStaticManager
{
public:

	CStaticManager(void) : m_nMaxItems(MAX_ITEMS_FOR_STATICMANAGER)
	{
	}

	virtual ~CStaticManager(void)
	{
		RemoveAll();
	}

	static CStaticManager* GetInstance();

	virtual bool Init();
	virtual void Exit();

	virtual void Process(const float& fElapsedTime);

	T* New();
	void Delete(KEYTYPE key);
	T* Find(KEYTYPE key);

	bool Add(KEYTYPE key,T* pObject);

	int GetLength() {return (int)m_mapList.size();}

	void RemoveAll();

protected:
	
	CLockObject	m_LockObject;

	int m_nMaxItems;

	std::map<KEYTYPE,T*> m_mapList;

private:
	static CStaticManager* m_pInstance;

	CStaticManager(const CStaticManager&);				// 복사본 생성 방지
	CStaticManager& operator=(const CStaticManager&);	// 대입에 의한 생성 방지

};

template <class T,class KEYTYPE>
inline CStaticManager<T,KEYTYPE>* CStaticManager<T,KEYTYPE>::GetInstance()
{
	if(!m_pInstance)
	{
		//CGuardLock guard(this);
		if(!m_pInstance)
			m_pInstance = new CStaticManager;
	}
	return m_pInstance;
}

template <class T,class KEYTYPE>
inline bool CStaticManager<T,KEYTYPE>::Init()
{
	return true;
}

template <class T,class KEYTYPE>
inline void CStaticManager<T,KEYTYPE>::Exit()
{
	RemoveAll();
}


template <class T,class KEYTYPE>
inline void CStaticManager<T,KEYTYPE>::Process(const float& /*fElapsedTime*/)
{
}


template <class T,class KEYTYPE>
inline T* CStaticManager<T,KEYTYPE>::New()
{
	CGuardLock guard(&m_LockObject);

	if(m_nMaxItems <= (int)m_mapList.size())
	{
		SC_ERROR("CStaticmanager::New()::MAX_ITEMS_FOR_STATICMANAGER excess");
		return NULL;
	}

	T* pNew = new T;
	if(pNew == NULL)
	{
		SC_ERROR("CStaticmanager::New() failed\n");
		return NULL;
	}

	return pNew;
}

template <class T,class KEYTYPE>
inline void CStaticManager<T,KEYTYPE>::Delete(KEYTYPE key)
{
	CGuardLock guard(&m_LockObject);

	T* pTemp = m_mapList[key];
	m_mapList.erase(key);
	SAFE_DELETE(pTemp);
}

template <class T,class KEYTYPE>
inline T* CStaticManager<T,KEYTYPE>::Find(KEYTYPE key)
{
	CGuardLock guard(&m_LockObject);

	return m_mapList[key];
}

template <class T,class KEYTYPE>
inline bool CStaticManager<T,KEYTYPE>::Add(KEYTYPE key,T* pObject)
{
	CGuardLock guard(&m_LockObject);

	if(pObject == NULL) return FALSE;
	
	if(m_nMaxItems <= (int)m_mapList.size())
	{
		SC_ERROR("CStaticmanager::Add()::MAX_ITEMS_FOR_STATICMANAGER excess");
		return false;
	}

	std::map<KEYTYPE,T*>::iterator pos = m_mapList.find(key);
	if(pos != m_mapList.end())
	{
		return false;
	}

	m_mapList[key] = pObject;
	return true;
}

template <class T,class KEYTYPE>
inline void CStaticManager<T,KEYTYPE>::RemoveAll()
{
	CGuardLock guard(&m_LockObject);

	std::map<KEYTYPE,T*>::iterator itr = m_mapList.begin();
	while(itr != m_mapList.end())
	{
		SAFE_DELETE((*itr).second);
		++itr;
	}
}