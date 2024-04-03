#pragma once
#pragma warning(disable:4996)

#include "GlobalDefines_Share.h"
#include "CommandManager.h"

typedef struct _tagCROP_ITEM_CONSUMPTION
{
	ITEMID	ItemID;
	UINT8	uiCount;

} CROP_ITEM_CONSUMPTION, *PCROP_ITEM_CONSUMPTION;

typedef struct _tagCROPINFO
{
	UINT32					uiCropID;
	INT32					iTotalCnt_Require_Create;
	REQUIRE_CMD				arrRequire_Create[CROP_MAX_REQUIRE_CREATE];
	INT32					iTotalCnt_Consumption_Item_Create;
	CROP_ITEM_CONSUMPTION	arrConsumption_Item_Create[CROP_MAX_CONSUMPTION_ITEM_CREATE];
	INT32					iTotalCnt_EventID_Create;
	INT32					arrEventID_Create[CROP_MAX_EVENTID_CREATE];
	INT32					iRemainTime;
	INT32					iRemainTimeLv2;
	INT32					iRemainTimeLv3;
	INT32					iHastenSumTime;
	UINT32					uiRecallID;

	_tagCROPINFO() { memset(this, 0, sizeof(CROPINFO)); }

} CROPINFO, *PCROPINFO;

#include <map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef map<UINT32, CROPINFO*>					STL_CropInfoList;
typedef map<UINT32, CROPINFO*>::iterator		STL_CropInfoList_i;
typedef map<UINT32, CROPINFO*>::value_type		STL_CropInfoList_vt;
typedef pair<STL_CropInfoList_i, bool>			STL_CropInfoList_pr;

class CCropInfoList
{
private:
	STL_CropInfoList	m_stlCropInfoList;

public:
	CCropInfoList(void);
	virtual ~CCropInfoList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiCropID, CROPINFO* pCropInfo);
	bool Delete(UINT32 uiCropID);
	CROPINFO* Find(UINT32 uiCropID);
	void ViewData(CROPINFO* pCropInfo);
	void Dump();
	void Dump(CROPINFO* pCropInfo);

public:
	bool Init();

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CCropInfoList*	m_pInstance;

public:
	static CCropInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CCropInfoList;
		}
		return m_pInstance;
	}
};

#define GetCropInfoList()	(CCropInfoList::GetInstance())