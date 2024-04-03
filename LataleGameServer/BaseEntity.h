#pragma once

#include "SPGameObjectDEF.h"

class CBaseEntity
{
public:
	CBaseEntity(void);
	virtual ~CBaseEntity(void);

private:

	volatile UINT32 m_uiEntityID;
	volatile int	m_iRefCount;

	CLASS_ID m_ClassID;

public:
	
	bool IsPC(){return (GetClassID()==CLASS_ID_AVATAR)?true:false;}

	void SetID(UINT32 id);
	UINT32 GetID() {return m_uiEntityID;};

	int ResetRef(int iValue = 0)
	{
		return ::InterlockedExchange(reinterpret_cast<volatile LONG*>(&m_iRefCount),(LONG)iValue);
	}
	int AddRef(void);
	int Release(void);
	int GetRefCount();

	GU_ID GetGUID(){return GetGlobalID(m_ClassID,m_uiEntityID);}

	CLASS_ID GetClassID(){return m_ClassID;}
	void SetClassID(CLASS_ID classID){m_ClassID = classID;}

	virtual void Process(const float& fElapsedTime)	// unit = second
	{
		UNREFERENCED_PARAMETER(fElapsedTime);
	}
};

