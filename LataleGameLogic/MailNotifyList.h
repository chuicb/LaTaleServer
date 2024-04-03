#pragma once
#pragma warning(disable:4996)

#include "GlobalDefines_Share.h"

#include <hash_map>
using namespace stdext;

#define MAX_MAILNOTIFY_MSG		80

typedef struct _tagMailNotify
{
	ITEMID					uiItemID;
	UINT8					uiBroadcastType;
	UINT8					uiDelayTime;
	UINT8					uiOptionFlags;
	TCHAR					szMessage[MAX_MAILNOTIFY_MSG];

	_tagMailNotify() { memset(this, 0, sizeof(MAILNOTIFY)); }

} MAILNOTIFY, *PMAILNOTIFY;

typedef hash_map<UINT32, MAILNOTIFY*>				STL_MailNotifyList;
typedef hash_map<UINT32, MAILNOTIFY*>::iterator		STL_MailNotifyList_i;
typedef hash_map<UINT32, MAILNOTIFY*>::value_type	STL_MailNotifyList_vt;
typedef pair<STL_MailNotifyList_i, bool>				STL_MailNotifyList_pr;

class CMailNotifyList
{
public:
	CMailNotifyList(void);
	virtual ~CMailNotifyList(void);
public:
	void Clear();
	bool Add(ITEMID uiItemID, MAILNOTIFY* pMailNotify);
	bool Delete(ITEMID uiItemID);
	MAILNOTIFY* Find(ITEMID uiItemID);
	bool Check(MAILNOTIFY* pMailNotify);

public:
	bool Init();

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CMailNotifyList*	m_pInstance;

public:
	static CMailNotifyList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CMailNotifyList;
		}
		return m_pInstance;
	}
private:
	STL_MailNotifyList		m_stlMailNotifyList;
};

#define GetMailNotifyList()	(CMailNotifyList::GetInstance())

