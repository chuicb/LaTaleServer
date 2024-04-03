#include "StdAfx.h"
#include ".\baseentity.h"

CBaseEntity::CBaseEntity(void) : 
	 m_iRefCount(0)
	,m_uiEntityID(0)
	,m_ClassID(CLASS_ID_NULL)
{
}

CBaseEntity::~CBaseEntity(void)
{
}

void CBaseEntity::SetID(UINT32 id)
{
	::InterlockedExchange(reinterpret_cast<volatile LONG*>(&m_uiEntityID),id);
}

int CBaseEntity::AddRef(void)
{
	return ::InterlockedIncrement(reinterpret_cast<volatile LONG*>(&m_iRefCount));
}

int CBaseEntity::Release(void)
{
	return ::InterlockedDecrement(reinterpret_cast<volatile LONG*>(&m_iRefCount));
}

int CBaseEntity::GetRefCount(void)
{
	return m_iRefCount;
}
