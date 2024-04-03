// myAutoPtr.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CmyAutoPtr
// Comment     : auto_ptr 기능 수행. 해당 객체는 reference Count에 관련 지원 필요
//
// Creation    : hoshim 2005-04-22 오후 21:34:00
//***************************************************************************

#pragma once

template <class T>
class CmyAutoPtr
{
public:
	CmyAutoPtr(void);
	CmyAutoPtr(T* pObject);
	virtual ~CmyAutoPtr(void);

	T* operator->() const {return m_pObject;};
	T& operator*() const {return *m_pObject;};

private:
	T* m_pObject;
};

template <class T> inline
CmyAutoPtr<T>::CmyAutoPtr() : m_pObject(NULL)
{
}

template <class T> inline
CmyAutoPtr<T>::CmyAutoPtr(T* pObject) : m_pObject(pObject)
{
	if(m_pObject)
		m_pObject->AddRef();
}

template <class T> inline
CmyAutoPtr<T>::~CmyAutoPtr()
{
	if(m_pObject)
		m_pObject->Release();
}
