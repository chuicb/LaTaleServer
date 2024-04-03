#pragma once
#pragma warning(disable:4996)

#include "GlobalDefines_Share.h"

#include <hash_map>
using namespace stdext;

#define MAX_SERVERNOTICE_MSG		80

typedef struct _tagServerNotice
{
	ITEMID					uiItemID;
	UINT8					uiBroadcastType;
	UINT8					uiDelayTime;
	UINT8					uiOptionFlags;
	TCHAR					szMessage[MAX_SERVERNOTICE_MSG];

	_tagServerNotice() { memset(this, 0, sizeof(SERVERNOTICE)); }

} SERVERNOTICE, *PSERVERNOTICE;

typedef hash_map<UINT32, SERVERNOTICE*>				STL_ServerNoticeList;
typedef hash_map<UINT32, SERVERNOTICE*>::iterator		STL_ServerNoticeList_i;
typedef hash_map<UINT32, SERVERNOTICE*>::value_type	STL_ServerNoticeList_vt;
typedef pair<STL_ServerNoticeList_i, bool>				STL_ServerNoticeList_pr;

class CServerNoticeList
{
public:
	CServerNoticeList(void);
	virtual ~CServerNoticeList(void);
public:
	void Clear();
	bool Add(ITEMID uiItemID, SERVERNOTICE* pServerNotice);
	bool Delete(ITEMID uiItemID);
	SERVERNOTICE* Find(ITEMID uiItemID);
	bool Check(SERVERNOTICE* pServerNotice);

public:
	bool Init();

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CServerNoticeList*	m_pInstance;

public:
	static CServerNoticeList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CServerNoticeList;
		}
		return m_pInstance;
	}
private:
	STL_ServerNoticeList		m_stlServerNoticeList;
};

#define GetServerNoticeList()	(CServerNoticeList::GetInstance())

