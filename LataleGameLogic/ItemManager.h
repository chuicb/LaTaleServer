// ItemManager.h
#pragma once


/*
typedef CStaticManager<CItem,ITEMID> CItemManager;

#define GetItemMgr() (CItemManager::GetInstance())
*/


//////////////////////////////////////////////////////////////////////////
//
//	Global Area Data / Handler
//	용도:
//		Item에 관하여 Global 하게 처리되어야 Class 들의 Container
//		관리의 목적보다는 Global로 흩어져 잇는 팩터들을 하나로 관리하기 위함이다.
//
#include "ItemStruct.h"
#include "ItemInfo.h"
#include "Item.h"
#include "PacketID.h"

#include <hash_map>
#include <queue>
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif
using namespace stdext;
using namespace std;


// Item Factory
class CItemManager
{
public:
	CItemManager();
	~CItemManager();

	bool		Init();
	CItem*		New(ITEM_DATA& ItemData);

	void		Release(ITEMNO iItemNo) ;
	CItem*		Find(ITEMNO iItemNo);

	typedef hash_map<ITEMNO,CItem*>  ITEM_LIST;
	typedef queue<CItem*>	ITEM_DIRTY_LIST;

private:
	ITEM_LIST			m_hmItemList;
	ITEM_DIRTY_LIST		m_qDirtyList;
//-------------------------------------------------------------------
public:
	static CItemManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CItemManager;
		}
		return m_pInstance;
	}

private:
	static CItemManager* m_pInstance;

	CItemManager(const CItemManager&);					// 복사본 생성 방지
	CItemManager& operator=(const CItemManager&);		// 대입에 의한 생성 방지

};

#define GetItemManager()	(CItemManager::GetInstance())

template <class T>
class CLTAutoPtr3
{
public:
	CLTAutoPtr3(void);
	CLTAutoPtr3(T* pObject);
	virtual ~CLTAutoPtr3(void);

	T* operator->() const {return m_pObject;};
	T& operator*() const {return *m_pObject;};
	operator T*() const	{ return m_pObject;};
	CLTAutoPtr3& operator = (T* pObject)
	{
		if( m_pObject )
			m_pObject->Release();

		m_pObject = pObject;
		if( m_pObject )
			m_pObject->AddRef();

		return *this;
	}

private:
	T* m_pObject;
};

template <class T> inline
CLTAutoPtr3<T>::CLTAutoPtr3() : m_pObject(NULL)
{
}

template <class T> inline
CLTAutoPtr3<T>::CLTAutoPtr3(T* pObject) : m_pObject(pObject)
{
	if(m_pObject)
		m_pObject->AddRef();
}

template <class T> inline
CLTAutoPtr3<T>::~CLTAutoPtr3()
{
	if(m_pObject)
	{
		if(m_pObject->Release() < 1)
			SAFE_DELETE(m_pObject);
	}
}



