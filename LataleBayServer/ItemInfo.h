#pragma once

#include <hash_map>
#include "PacketID.h"


///////////////////////////////////////////////////////////////////////////////
//
//  아이템 정의
//

#define MAX_SET_ITEM_COUNT 12
#define MIN_SET_ITEM_COUNT 2
#define ITEM_SET_ARRAY_COUNT 11 
#define MAX_ITEM_STACK_LIMIT 99		



// 아이템 개별정보
class CItemInfo
{
public:
	CItemInfo();
	~CItemInfo(){;}

	ITEMID			m_iItemID;			// 번호
	char			m_strItemName[MAX_ITEM_NAME+1];

	UINT8			m_iRare;
	UINT8			m_iStackCount;	// 스텍커블 .
	short			m_iItemLv;
	int				m_iAuctionCategory;
	UINT8			m_iQuality;
	bool			m_bCash;

};


typedef hash_map<ITEMID, CItemInfo*> ITEM_INFO_LIST;
typedef ITEM_INFO_LIST::iterator ITEM_INFO_ITR;

class CItemInfoManager
{
public:
	CItemInfoManager(){;}
	~CItemInfoManager();

	void Clear(){;}
	bool Init();
	void Debug();
	void Reset();

	// Item Info Section
	CItemInfo*	GetInfo(ITEMID iItemID);
	bool		IsValidItem(ITEMID iItemID);
	bool		SetData(CItemInfo *pItemInfo);
	bool		LoadItemInfo(TCHAR* pszDescriptor);

public:
	// 기본 아이템 풀정보리스트
	ITEM_INFO_LIST			m_ItemInfoList;

public:
	static CItemInfoManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CItemInfoManager;
		}
		return m_pInstance;
	}

private:
	static CItemInfoManager* m_pInstance;

	CItemInfoManager(const CItemInfoManager&);					// 복사본 생성 방지
	CItemInfoManager& operator=(const CItemInfoManager&);		// 대입에 의한 생성 방지

};


#define GetItemInfoManager()	(CItemInfoManager::GetInstance())



