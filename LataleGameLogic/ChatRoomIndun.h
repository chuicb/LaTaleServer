#pragma once
#include "indun.h"
#include "GlobalDefines.h"
#include "GlobalDefines_Share.h"

typedef list<UINT32>								STL_RoomMemberOrderList;
typedef list<UINT32>::iterator						STL_RoomMemberOrderList_i;

typedef map<UINT32, ROOM_MEMBER*>					STL_RoomMemberList;
typedef map<UINT32, ROOM_MEMBER*>::iterator			STL_RoomMemberList_i;
typedef map<UINT32, ROOM_MEMBER*>::value_type		STL_RoomMemberList_vt;
typedef pair<STL_RoomMemberList_i, bool>			STL_RoomMemberList_pr;


typedef map<UINT32, BAN_MEMBER*>					STL_BanMemberList;
typedef map<UINT32, BAN_MEMBER*>::iterator			STL_BanMemberList_i;
typedef map<UINT32, BAN_MEMBER*>::value_type		STL_BanMemberList_vt;
typedef pair<STL_BanMemberList_i, bool>				STL_BanMemberList_pr;

class CChatRoomIndun :
	public CIndun
{
private:

	STL_RoomMemberOrderList		m_listMemberOrder;

	CHATROOM_INFO				m_stChatRoomInfo;
	STL_BanMemberList			m_stlBanMemberList;

	STL_RoomMemberList			m_stlRoomMemberList;
	CHATROOM_OBJECT				m_stObject;

public:
	CChatRoomIndun(void);
	virtual ~CChatRoomIndun(void);

public:
	bool Initialize(INDUNIN* pIndunIn, UINT16 wStageID, CHATROOM_INFO* pChatRoomInfo, INT32 iWithoutPCDestroyTime = INDUN_DESTROYTIME_WIHTOUTPC);
	CHATROOM_INFO* GetChatRoomInfo();
	void ModifyChatRoomInfo(CHATROOM_INFO* _pChatRoomInfo);
	void ClearBanMember();
	BAN_MEMBER* FindBanMember(UINT32 iTargetCharID);
	bool AddBanMember(UINT32 iTargetCharID);
	STL_BanMemberList* GetSTLBanMember() { return &m_stlBanMemberList; }

	bool IsSame_MasterCharID(UINT32 uiCharID);
	bool ChangeMaster(UINT32 iMasterID, UINT32 iTargetCharID);

	void ClearRoomMember();
	ROOM_MEMBER* FindRoomMember(UINT32 uiCharID);
	ROOM_MEMBER* FindRoomMemberByName(TCHAR* pszCharName);
	bool AddRoomMember(UINT32 uiCharID, CLASS_TYPE eClassType, TCHAR *pCharName);
	bool DeleteRoomMember(UINT32 uiCharID);
	STL_RoomMemberList* GetSTLRoomMember() { return &m_stlRoomMemberList; };
	size_t GetMemberCount();

	void SetObject(UINT32 uiID, UINT8 iCategory, SERVER_ID iServerID, SERVER_ID iIndunServerID, GU_ID iObjectID);
	CHATROOM_OBJECT* GetObject(){ return &m_stObject; };

	UINT32 GetFirstMemberCharID();
	STL_RoomMemberOrderList* GetRoomMemberOrderList() { return &m_listMemberOrder; };

	virtual void Process();

public:

};
