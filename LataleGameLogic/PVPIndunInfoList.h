#pragma once
#pragma warning(disable:4996)

#include "GlobalDefines_Share.h"

typedef struct _tagPVPINDUN_POS
{
	int						iStageID;
	int						iMapGroupID;
	float					fPosX;
	float					fPosY;

} PVPINDUN_POS, *PPVPINDUN_POS;

typedef struct _tagPVPINDUNINFO
{
	UINT32					uiPVPIndunID;
	UINT8					byType;
	int						iStageID;
	PVPINDUN_POS			arrInPos[PVP_MAX_STARTPOS];
	PVPINDUN_POS			stOutPos;
	INT32					iValueForWin;
	INT32					iAlarmTime;
	INT32					iDestroyTime;

	_tagPVPINDUNINFO() { memset(this, 0, sizeof(PVPINDUNINFO)); }

} PVPINDUNINFO, *PPVPINDUNINFO;

#include <hash_map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef hash_map<UINT32, PVPINDUNINFO*>				STL_PVPIndunInfoList;
typedef hash_map<UINT32, PVPINDUNINFO*>::iterator	STL_PVPIndunInfoList_i;
typedef hash_map<UINT32, PVPINDUNINFO*>::value_type	STL_PVPIndunInfoList_vt;
typedef pair<STL_PVPIndunInfoList_i, bool>			STL_PVPIndunInfoList_pr;

class CPVPIndunInfoList
{
private:
	STL_PVPIndunInfoList	m_stlPVPIndunInfoList;

public:
	CPVPIndunInfoList(void);
	virtual ~CPVPIndunInfoList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiPVPIndunID, PVPINDUNINFO* pPVPIndunInfo);
	bool Delete(UINT32 uiPVPIndunID);
	PVPINDUNINFO* Find(UINT32 uiPVPIndunID);

public:
	bool Init();

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CPVPIndunInfoList*	m_pInstance;

public:
	static CPVPIndunInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CPVPIndunInfoList;
		}
		return m_pInstance;
	}
};

#define GetPVPIndunInfoList()	(CPVPIndunInfoList::GetInstance())