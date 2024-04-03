#pragma once
#pragma warning(disable:4996)

#include "CommandManager.h"

typedef struct _tagITEMADDTIMEINFO
{
	int						iItemAddTimeID;
	int						iAddTime;	// 초단위. LDT로딩시 시간단위를 초단위로 변경하여 저장함.
	int						iMeterialItemID;
	int						iMeterialItemCount;			//_Enchant_Material_Count
	int						iTotalCnt_Require;
	REQUIRE_CMD				arrRequire[ITEMADDTIME_MAX_REQUIRE];

	_tagITEMADDTIMEINFO() { memset(this, 0, sizeof(ITEMADDTIMEINFO)); }

} ITEMADDTIMEINFO, *PITEMADDTIMEINFO;

#include <hash_map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef hash_map<UINT32, ITEMADDTIMEINFO*>				STL_ItemAddTimeInfoList;
typedef hash_map<UINT32, ITEMADDTIMEINFO*>::iterator	STL_ItemAddTimeInfoList_i;
typedef hash_map<UINT32, ITEMADDTIMEINFO*>::value_type	STL_ItemAddTimeInfoList_vt;
typedef pair<STL_ItemAddTimeInfoList_i, bool>			STL_ItemAddTimeInfoList_pr;

class CItemAddTimeInfoList
{
private:
	STL_ItemAddTimeInfoList	m_stlItemAddTimeInfoList;

public:
	CItemAddTimeInfoList(void);
	virtual ~CItemAddTimeInfoList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(int iItemAddTimeID, ITEMADDTIMEINFO* pItemAddTimeInfo);
	bool Delete(int iItemAddTimeID);
	ITEMADDTIMEINFO* Find(int iItemAddTimeID);
	void ViewData(ITEMADDTIMEINFO* pItemAddTimeInfo);
	void Dump();
	void Dump(ITEMADDTIMEINFO* pItemAddTimeInfo);

public:
	bool Init();

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CItemAddTimeInfoList*	m_pInstance;

public:
	static CItemAddTimeInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CItemAddTimeInfoList;
		}
		return m_pInstance;
	}
};

#define GetItemAddTimeInfoList()	(CItemAddTimeInfoList::GetInstance())