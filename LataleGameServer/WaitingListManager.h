// WaitingListManager.h

#include "StaticManager.h"

typedef struct _WAITINGLIST_ENTRY
{
	USERID		userID;
	PASSPORT	passport;
	DWORD		timeout;
	SERVER_ID	srcServerID;
	SERVER_ID	destServerID;

	int Compare(PASSPORT pass) {return (passport - pass);};
	bool IsTimeout(DWORD dwCurTime){return (dwCurTime > timeout)?true:false;};

}WAITINGLIST_ENTRY,*PWAITINGLIST_ENTRY;

typedef CStaticManager<WAITINGLIST_ENTRY,USERID> CWaitingListManager;

#define GetWaitingListManager() (CWaitingListManager::GetInstance())
