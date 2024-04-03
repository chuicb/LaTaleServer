#pragma once

#include "GlobalDefines_Share.h"

#include <map>
using namespace stdext;


// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

//typedef map<UINT32, ROOM_MEMBER*>					STL_RoomMemberList;
//typedef map<UINT32, ROOM_MEMBER*>::iterator			STL_RoomMemberList_i;
//typedef map<UINT32, ROOM_MEMBER*>::value_type		STL_RoomMemberList_vt;
//typedef pair<STL_RoomMemberList_i, bool>			STL_RoomMemberList_pr;
//
//
//typedef map<UINT32, BAN_MEMBER*>					STL_BanMemberList;
//typedef map<UINT32, BAN_MEMBER*>::iterator			STL_BanMemberList_i;
//typedef map<UINT32, BAN_MEMBER*>::value_type		STL_BanMemberList_vt;
//typedef pair<STL_BanMemberList_i, bool>				STL_BanMemberList_pr;

class CChatRoom
{
	CHATROOM_INFO			m_stChatRoomInfo;
	/*STL_RoomMemberList		m_mapMemberList;
	STL_RoomMemberList		m_mapReservedMemberList;
	STL_BanMemberList		m_mapBanMemberList;*/

	CHATROOM_OBJECT			m_stObject;
	SERVER_ID				m_ServerID;

public:
	CChatRoom(CHATROOM_INFO* pChatRoomInfo);
	~CChatRoom(void);

	void ClearAll();
	/*bool AddMember(UINT32 uiCharID, ROOM_MEMBER* pCharacter_BasicInfo);
	bool DeleteMember(UINT32 uiCharID);
	ROOM_MEMBER* FindMember(UINT32 uiCharID);

	bool AddReservedMember(UINT32 uiCharID, ROOM_MEMBER* pCharacter_BasicInfo);
	bool DeleteReservedMember(UINT32 uiCharID);
	ROOM_MEMBER* FindReservedMember(UINT32 uiCharID);

	void ClearBanMember();
	bool AddBanMember(UINT32 uiCharID, BAN_MEMBER* _pBanMember);
	BAN_MEMBER* FindBanMember(UINT32 uiCharID);*/

	size_t GetMemberCount();
	//UINT32 ChangeMaster(UINT32 uiOldMaster);

	//STL_RoomMemberList* GetMemberList() { return &m_mapMemberList; } // 외부에서 사용하도록 만듬.
	//STL_RoomMemberList* GetReserveMemberList() { return &m_mapReservedMemberList; } // 외부에서 사용하도록 만듬.
	CHATROOM_INFO* GetChatRoomInfo() { return &m_stChatRoomInfo; } // 외부에서 사용하도록 만듬.
	bool ModifyChatRoomInfo(CHATROOM_INFO* pChatRoomInfo);

	CHATROOM_OBJECT* GetObject() { return &m_stObject; };
	SERVER_ID GetServerID() { return m_ServerID; };
	void SetServerID(UINT16 ServerID){ m_ServerID = (SERVER_ID)ServerID; };
};
