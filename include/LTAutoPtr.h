/********************************************************************
	created:	2005/1/19 17:55
	filename: 	LTAutoPtr.h
	author:		hoshim
	
	purpose:	auto_ptr 기능 수행. 해당 객체는 reference Count에 관련 지원 필요
					
*********************************************************************/

#pragma once

template <class T>
class CLTAutoPtr
{
public:
	CLTAutoPtr(void);
	CLTAutoPtr(T* pObject);
	virtual ~CLTAutoPtr(void);

	T* operator->() const {return m_pObject;};
	T& operator*() const {return *m_pObject;};
	operator T*() const	{ return m_pObject;};
	CLTAutoPtr& operator = (T* pObject)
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
CLTAutoPtr<T>::CLTAutoPtr() : m_pObject(NULL)
{
}

template <class T> inline
CLTAutoPtr<T>::CLTAutoPtr(T* pObject) : m_pObject(pObject)
{
	if(m_pObject)
		m_pObject->AddRef();
}

template <class T> inline
CLTAutoPtr<T>::~CLTAutoPtr()
{
	if(m_pObject)
	{
		m_pObject->Release();
	}
}