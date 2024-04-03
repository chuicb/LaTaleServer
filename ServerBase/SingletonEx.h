#pragma once

template<class T>
class CSingletonEx
{
public:

	virtual ~CSingletonEx(void)
	{
	}

	static T* GetInstance();

private:
	static T* m_pInstance;

	CSingletonEx(void){}							// 货肺款 CSingleton 积己 规瘤
	
	CSingletonEx(const CSingletonEx&);				// 汗荤夯 积己 规瘤
	CSingletonEx& operator=(const CSingletonEx&);	// 措涝俊 狼茄 积己 规瘤

};

template<class T>
T* CSingleton<T>::GetInstance()
{
	if(!m_pInstance)
	{
		m_pInstance = new T;
	}

	return m_pInstance;
}

#define INIT_SINGLETON_INSTANCE(X)	(X::m_pInstance = NULL)