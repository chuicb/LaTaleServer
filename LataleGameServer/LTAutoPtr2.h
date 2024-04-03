/********************************************************************
created:	2005/05/24 10:14
filename: 	LTAutoPtr2.h
author:		hoshim

purpose:	auto_ptr 기능 수행. 해당 객체는 reference Count에 관련 지원 필요
			Release시 자체 delete 작업 수행
*********************************************************************/

#pragma once

template <class T>
class CLTAutoPtr2
{
public:
	CLTAutoPtr2(void);
	CLTAutoPtr2(T* pObject);
	virtual ~CLTAutoPtr2(void);

	T* operator->() const {return m_pObject;};
	T& operator*() const {return *m_pObject;};
	operator T*() const	{ return m_pObject;};
	CLTAutoPtr2& operator = (T* pObject)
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
CLTAutoPtr2<T>::CLTAutoPtr2() : m_pObject(NULL)
{
}

template <class T> inline
CLTAutoPtr2<T>::CLTAutoPtr2(T* pObject) : m_pObject(pObject)
{
	if(m_pObject)
		m_pObject->AddRef();
}

template <class T> inline
CLTAutoPtr2<T>::~CLTAutoPtr2()
{
	if(m_pObject)
	{
		if(m_pObject->Release() < 1)
			delete m_pObject;
	}
}