#pragma once

#include "GlobalDefines_Share.h"
#include "MemoryPoolEx.h"

#include "BaseEntity.h"
#include "../LataleGameLogic/DynamicObjectManager.h"


//////////////////////////////////////////////////////////////////////////
// Create	: 2008.9.1 chenhao
//

class CPC;
class CPacketComposer;

typedef struct STMsgBoardInfo 
{
	UINT	iType;
	ITEMID  uItemID;		//道具ID
	UINT32	uLastTime;		//持续时间(sec)
	ITEMID  uDestoryID;		//销毁道具ID
}STMSGBOARDINFO, *PSTMSGBOARDINFO;

typedef hash_map<UINT8, STMSGBOARDINFO> STL_MsgBoard_HMAP;


////////////////////////////////////////////////////////////////////////////////////////////////////
class CMsgBoardObject : public CBaseEntity
{
public:
	CMsgBoardObject();
	virtual ~CMsgBoardObject();

	void ReSet();

public:
	bool Init(CPC *pPC, PSTMSGBOARDINFO pstboardInfo, int iPosX, int iPosY, char * szMsg);

	UINT GetPosX(){ return m_PosX; };
	UINT GetPosY(){ return m_PosY; };

	UINT GetStageID(){ return m_iStageID; };
	UINT GetMapGroupID(){ return m_iMapGroupID; };

	virtual void Process(const float& fElapsedTime);
	virtual void SendSynchPacket(CSessionContext* pSessionContext,const PACKETID& packetID);

	bool MakePacket(PACKETID packetID,CPacketComposer& packet);

	bool EnterMap();
	void LeaveMap();

	bool CheckDel(time_t tNow);

	bool CheckDelID(ITEMID id);


private:
	STMsgBoardInfo			m_stInfo;
	UINT					m_iStageID;
	UINT					m_iMapGroupID;
	UINT32					m_iIndunID;
	INT						m_PosX;
	INT						m_PosY;
	UINT32					m_uiRegionID;

	char					m_szPCName[LEN_NAME+1];
	char					m_szMsg[256];		//公告版消息
	time_t					m_tTime;			//发布时间
};

//////////////////////////////////////////////////////////////////////////

class CMsgBoardMgr
{
public:
	CMsgBoardMgr();
	virtual ~CMsgBoardMgr();

	bool LoadMsgBoardInfoLDT(TCHAR* pszDescriptor, bool bSleep = false);

	bool AddMsgBoard(CPC * pPC, ITEMID id, UINT8 uiType, int iPosX, int iPosY, char * szMsg);
	bool DelMsgBoard(CPC * pPC, ITEMID id, GU_ID guid);
	
	void Process();

private:
	static CMsgBoardMgr* m_pInstance;

	CMsgBoardMgr(const CMsgBoardMgr&);
	CMsgBoardMgr& operator=(const CMsgBoardMgr&);


	STL_MsgBoard_HMAP m_hmapMsgBoardInfo;
	stdext::hash_map<GU_ID, CMsgBoardObject* > m_mapMsgBoard;

public:
	static CMsgBoardMgr* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CMsgBoardMgr;
		}
		return m_pInstance;
	}

};

#define GetMsgBoardManager() (CMsgBoardMgr::GetInstance())
