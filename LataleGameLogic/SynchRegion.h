#pragma once

#include "LockObject.h"
#include "GuardLock.h"

#include <vector>
#include <list>

#include <signal.h>

#define INVALID_REGIONID		0

using namespace std;

#define MAX_OBJECT_LIST	4096

typedef struct _OBJECT_LIST
{
	UINT16	uiTotalCount;		
	UINT32	uiObjectList[MAX_OBJECT_LIST];
//#ifdef __ADD_CHATROOM
//	UINT32	uiClassIDArr[MAX_OBJECT_LIST];
//	inline void push_back(UINT32 uiInstanceID, UINT32 uiClassID)
//	{
//		if(uiTotalCount >= MAX_OBJECT_LIST)
//		{
//			assert(false && "uiTotalCount >= MAX_OBJECT_LIST");
//			raise(SIGABRT);
//			return;
//		}
//		uiObjectList[uiTotalCount] = uiInstanceID;
//		uiClassIDArr[uiTotalCount] = uiClassID;
//		++uiTotalCount;
//	}
//#else
	inline void push_back(UINT32 uiInstanceID)
	{
		if(uiTotalCount >= MAX_OBJECT_LIST)
		{
			assert(false && "uiTotalCount >= MAX_OBJECT_LIST");
			raise(SIGABRT);
			return;
		}
		uiObjectList[uiTotalCount] = uiInstanceID;
		++uiTotalCount;
	}
//#endif
	inline UINT16 begin(){return 0;}
	inline UINT16 end(){return uiTotalCount;}
	inline bool empty(){return (uiTotalCount==0)?true:false;}
	inline void clear(){uiTotalCount = 0;}

}OBJECT_LIST;

class CSynchRegion
{
public:
	CSynchRegion(void);
	virtual ~CSynchRegion(void);

private:
	typedef list<UINT32> listGameObjects;

	listGameObjects m_listGameObjects_PC;
	listGameObjects m_listGameObjects_MOB;
	listGameObjects m_listGameObjects_MAPEVENT;			// mapEvent,Portal
	listGameObjects m_listGameObjects_DYNAMIC_OBJ;		// LootinBag,...
#ifdef __ADD_CHATROOM
	listGameObjects m_listGameObjects_CHATROOM_OBJ;		// Chat Room Object,...
#endif
	listGameObjects m_listGameObjects_MSGBOARD_OBJ;
	listGameObjects m_listGameObjects_PET_OBJ;			//	³èÎïÉÌµê	ÎÂÊ¤Ãû 2008£­11£­4

	listGameObjects m_listGameObjects_ETC;

public:


#ifdef _DEBUG
	void Dump();
#endif

	void Add(GU_ID guid,SOCKET sock);
	void Delete(GU_ID guid);

	// classID¿Í ÀÏÄ¡ÇÏ´Â Å¸ÀÔÀÇ °´Ã¼ ¸ñ·Ï ¾ò±â
	void GetBelongedObjects(CLASS_ID classID,OBJECT_LIST& vObjects);
	// 2008.06.26 dhpark GUID°¡ Á¸ÀçÇÏ´ÂÁö °Ë»çÇÕ´Ï´Ù.
	bool CheckObject(GU_ID guid);
	UINT32 GetPCCount();
};
