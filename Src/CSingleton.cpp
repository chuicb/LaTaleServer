// CSingleton.cpp: implementation of the CSingleton class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"

#include "CSingleton.h"
#include "CAutoLock.h"


CSingleton* CSingleton::m_pInstance = NULL;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSingleton::CSingleton() 
{
}

CSingleton::~CSingleton()
{
	m_pInstance = 0;
}

CSingleton* CSingleton::GetInstance()
{
	if(!m_pInstance)
	{
		CAutoLock guard;
		if(!m_pInstance)
			m_pInstance = new CSingleton;
	}
	return m_pInstance;
}

// 생성 시점 컨트롤을 위한 명시적인 생성 지원
void CSingleton::Create()
{
	if(!m_pInstance)
	{
		CAutoLock guard;
		if(!m_pInstance)
			m_pInstance = new CSingleton;
	}
}

void CSingleton::Release()
{
	SAFE_DELETE(m_pInstance);
}