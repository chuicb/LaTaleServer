#pragma once

#include "GlobalDefines_Share.h"

#include "BaseEntity.h"
#include "../LataleGameLogic/DynamicObjectManager.h"


//////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.11 hoony0109
//	글로벌 하게 관리되는 object  
//

class CPC;
class CPacketComposer;


////////////////////////////////////////////////////////////////////////////////////////////////////
class CChatRoom_Object : public CBaseEntity
{
public:
	CChatRoom_Object() : m_dwExpireTime(0)
	{
		iArea_Left = CHATROOM_LEFT_SIZE;
		iArea_Top = CHATROOM_TOP_SIZE;
		iArea_Right = CHATROOM_RIGHT_SIZE;
		iArea_Bottom = CHATROOM_BOTTOM_SIZE;
	}

	virtual ~CChatRoom_Object()
	{

	}
	
private:

	DWORD	m_dwExpireTime;

	UINT					m_iStageID;
	UINT					m_iMapGroupID;
	UINT32					m_iIndunID;
	UINT					m_PosX;
	UINT					m_PosY;
	UINT32					m_uiRegionID;
	CHATROOM_OBJECT_INFO	m_stObject_Info;

	int						m_iLayer;

	int						iArea_Left;
	int						iArea_Top;
	int						iArea_Right;
	int						iArea_Bottom;

public:
	void SetNowNum(UINT8 _iNowPCNum);
	void SetInfo(CHATROOM_INFO *_pChatRoom_Info, UINT8 _iNowPCNum);

	UINT GetPosX(){ return m_PosX; };
	UINT GetPosY(){ return m_PosY; };

	UINT GetStageID(){ return m_iStageID; };
	UINT GetMapGroupID(){ return m_iMapGroupID; };

	int Get_Left(){ return iArea_Left; };
	int Get_Top(){ return iArea_Top; };
	int Get_Right(){ return iArea_Right; };
	int Get_Bottom(){ return iArea_Bottom; };

	void SetExpireTime(DWORD dwtime)
	{
		m_dwExpireTime = dwtime;
	}

	bool Initialize(CHATROOM_INFO *_pChatRoom_Info, int Layer);
	virtual void Process(const float& fElapsedTime);			// unit = second
	virtual void SendSynchPacket(CSessionContext* pSessionContext,const PACKETID& packetID);

	bool MakePacket(PACKETID packetID,CPacketComposer& packet);

	void ShowOnMap(bool bFirst = false);

	void EnterMap(CPC *_pPC);
	void LeaveMap();
};