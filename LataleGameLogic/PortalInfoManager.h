#pragma once


#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	// .NET2003 전용 해시맵 사용때문에.. 
#endif
#include <hash_map>
#include "CommandManager.h"

using namespace stdext;

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.07.31
// Note		: 포탈이벤트나 npc portal 등에 의해서포탈을 탈때 대상이 되는 위치에 대한 자료구조
//			  초기버전에는 CEventManager 에 EventPortalInfo라느 이름으로 존재하였으나 이름및 위치변경
///////////////////////////////////////////////////////////////////////////////

typedef struct _DEST_SPOT
{
	int id;
	short stageID;
	short mapGroupID;
	short mapID;
	float posX;
	float posY;
}DEST_SPOT;

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.07.31
// Note		: 포탈이벤트나 npc portal 등에 의해서포탈을 탈때 포탈 정보
/////////////////////////////////////////////////////////////////////////////////
#define MAX_PORTAL_REQ 2

typedef struct _PORTAL_INFO
{
	int				iPortalID;
	int				iDestSpotID;
	REQUIRE_CMD		stReqCmd[MAX_PORTAL_REQ];
	int				iReqCount;

	// Potal시 소모 아이템 
	ITEMID			iConsumeItemID;
	int				iConsumeEly;
}PORTAL_INFO;

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.07.31
// Note		: 포탈과 같은 대상 지점 관리 
//			  포탈 관리
///////////////////////////////////////////////////////////////////////////////
class CPortalInfoManager
{
public:
	CPortalInfoManager(void);
	virtual ~CPortalInfoManager(void);

	bool Init();		

	bool LoadDestSpotLDT(TCHAR* pszDescriptor);
	bool LoadPortalInfoLDT(TCHAR* pszDescriptor);

	PORTAL_INFO* GetPortalInfo(int iPortalID);
	DEST_SPOT* GetSpotInfo(int id);

	typedef hash_map<int, DEST_SPOT*   > hashmapPortalDestList;
	typedef hash_map<int, PORTAL_INFO* > hashmapPortalInfoList;

	
#ifdef _DEBUG
	void Dump();
#endif

private:

	hashmapPortalDestList m_hmDestSpotList;
	hashmapPortalInfoList m_hmPortalInfoList;

	static CPortalInfoManager* m_pInstance;

	CPortalInfoManager(const CPortalInfoManager&);					// 복사본 생성 방지
	CPortalInfoManager& operator=(const CPortalInfoManager&);		// 대입에 의한 생성 방지

public:
	static CPortalInfoManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CPortalInfoManager;
		}
		return m_pInstance;
	}

};

#define GetPortalInfoManager() (CPortalInfoManager::GetInstance())