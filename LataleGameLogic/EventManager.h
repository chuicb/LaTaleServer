// EventManager.h

#pragma once


#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	// .NET2003 전용 해시맵 사용때문에.. 
#endif
#include <hash_map>
#include "DataStructure.h"
#include "CommandManager.h"
#include "../LataleGameServer/BaseEntity.h"

using namespace stdext;

class CODBC4GameDB;

//typedef struct _EventPortalInfo
//{
//	int id;
//	short stageID;
//	short mapGroupID;
//	short mapID;
//	float posX;
//	float posY;
//}DEST_SPOT;

#define MAX_EVENT_REQ 2

class CBaseEntity;
class CEvent : public CBaseEntity
{
public:
	CEvent(){ Reset();}
	virtual ~CEvent(){;}
	void Reset();
	
	bool SetInfo(MAPEVENT_INFO *pInfo, UINT32 uiIndunID);

	TCHAR	m_szName[LEN_NAME+1];
	int		m_iEventID; //MAPEVENT.LDT::ITEM_ID

	// position
	MAP_INFO m_MapInfo;
	float	m_PosX;
	float	m_PosY;

	// event rect
	float	m_fRectTop;
	float	m_fRectLeft;
	float	m_fRectRight;
	float	m_fRectBottom;

	// event type
	UINT8	m_iType;
	UINT32	m_iSubType;  // SAVEPOINT_TYPE / etc
	UINT32	m_iTypeID; //MAP_EVENT.LDT::_EventTypeID

	REQUIRE_CMD		m_ReqCmd[MAX_EVENT_REQ];
	int				m_iReqCount;

	// Potal시 소모 아이템 
	ITEMID			m_iConsumeItemID;
	UINT8			m_iConsumeItemCount;

	// 인던아이디
	UINT32			m_uiIndunID;

	// 동적생성여부
	UINT8			m_byDynamicCreate;

	// 최대사용가능수
	UINT32			m_uiMaxUseCnt;

	// 현재사용된수
	UINT32			m_uiCurUseCnt;

	void SetIndunID(UINT32 uiIndunID) { m_uiIndunID = uiIndunID; }
	UINT32 GetIndunID() { return m_uiIndunID; }

	void SetDynamicCreate(UINT8 byDynamicCreate) { m_byDynamicCreate = byDynamicCreate; }
	UINT8 GetDynamicCreate() { return m_byDynamicCreate; }

	UINT16 GetStageID(){return m_MapInfo.uiStageID;	}
	UINT16 GetMapGroupID(){return m_MapInfo.uiMapGroupID;}

	float GetPosX(){return m_PosX;}
	float GetPosY(){return m_PosY;}

	bool Copy(CEvent* pOriginEvent, UINT32 uiIndunID);

	void SetMaxUseCnt(UINT32 uiMaxUseCnt) { m_uiMaxUseCnt = uiMaxUseCnt; }
	UINT32 GetMaxUseCnt() { return m_uiMaxUseCnt; }
	void SetCurUseCnt(UINT32 uiCurUseCnt) { m_uiCurUseCnt = uiCurUseCnt; }
	UINT32 GetCurUseCnt() { return m_uiCurUseCnt; }

private:


};


class CEventManager
{
public:
	CEventManager(void);
	virtual ~CEventManager(void);

	bool Init();		

	CEvent* GetMapEventInfo(int id);	
	CEvent* GetMapEventInfoByMapEventTypeID(UINT8 iType, UINT iTypeID, UINT32 uiIndunID);
	CEvent* GetMapEventInfoByEventID(int iMapEventID, UINT32 uiIndunID);
	//DEST_SPOT* GetEventPortalInfo(int id);

	typedef hash_map<int,CEvent*> hashmapMapEventInfo;
	//typedef hash_map<int,DEST_SPOT*> hashmapEventPortalInfo;

	hashmapMapEventInfo& GetMapEventInfo(){return m_hmMapEventInfo;}
	//hashmapEventPortalInfo& GetEventPoralInfo(){return m_hmEventPortalInfo;}
	
	bool SetMapEventInfo(MAPEVENT_INFO *pEventInfo);
	bool CreateMapEvent(int iEventID, UINT32 uiIndunID, UINT32 uiMaxUseCnt = 0);
	bool DeleteMapEvent(int iEventID, UINT32 uiIndunID);
	void DeleteMapEvent(UINT32 uiIndunID);
	void ArrangeMapEvents(UINT32 uiIndunID, UINT32 uiStageID);

#ifdef _DEBUG
	void Dump();
#endif

private:

	void ArrangeMapEvents();

	hashmapMapEventInfo m_hmMapEventInfo;
	//hashmapEventPortalInfo m_hmEventPortalInfo;

	static CEventManager* m_pInstance;

	CEventManager(const CEventManager&);					// 복사본 생성 방지
	CEventManager& operator=(const CEventManager&);		// 대입에 의한 생성 방지

public:
	static CEventManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CEventManager;
		}
		return m_pInstance;
	}

};

#define GetEventManager() (CEventManager::GetInstance())
