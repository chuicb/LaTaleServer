#pragma once

#include "ChatRoom.h"

#include <map>
using namespace stdext;

#define MAX_ROOM_COUNT 999//400

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef map<INT32, INT32>					STL_ChatRoomList_ByNo;		// <RoomNo, IndunID>
typedef map<INT32, INT32>::iterator			STL_ChatRoomList_ByNo_i;	// <IndunID, ..
typedef map<INT32, INT32>::value_type		STL_ChatRoomList_ByNo_vt;
typedef pair<STL_ChatRoomList_ByNo_i, bool>		STL_ChatRoomList_ByNo_pr;


typedef map<INT32, CChatRoom*>				STL_ChatRoomList;			// <IndunID, ..
typedef map<INT32, CChatRoom*>::iterator	STL_ChatRoomList_i;
typedef map<INT32, CChatRoom*>::value_type	STL_ChatRoomList_vt;
typedef pair<STL_ChatRoomList_i, bool>		STL_ChatRoomList_pr;


class CChatRoomListManager
{
	//STL_ChatRoomList		m_listChatRoom;							// Key 값으로 RoomID 가 아닌 RoomNO 사용...
	//STL_ChatRoomList		m_listChatRoom_Type1;
	//STL_ChatRoomList		m_listChatRoom_Type2;
	//STL_ChatRoomList		m_listChatRoom_Type3;
	//STL_ChatRoomList		m_listChatRoom_Type4;
	STL_ChatRoomList_ByNo	m_listChatRoom_ByNo;
	STL_ChatRoomList		m_listChatRoom[MAX_CHATROOM_CATEGORY];

	//UINT32					m_uiDefined_MaxRoomCount;
	UINT32					m_uiNextRoomNumber;

public:
	CChatRoomListManager(void);
	~CChatRoomListManager(void);

	bool Init();
	void ClearAll();
	bool AddRoom(UINT32 uiID, CChatRoom* pChatRoom, UINT8 iCategory = 0);
	bool DeleteRoom(UINT32 uiID, UINT8 iCategory = 0);
	//bool ModifyRoom(UINT32 uiID, CHATROOM_INFO* pChatRoomInfo, UINT8 iCategory = 0);
	CChatRoom* FindRoom(UINT32 uiID, int iCategory);
	CChatRoom* FindRoomByNumber(UINT32 uiRoomNO);
	UINT32 GetRoomCountAll();
	UINT32 GetRoomCount(UINT8 iCategory);
	//void SetDefinedMaxRoomCount(UINT32 uiDefined_MaxRoomCount){ m_uiDefined_MaxRoomCount = uiDefined_MaxRoomCount; };
	UINT32 GetAssignRoomNumber();
	void DestroyAllRoomInServer(UINT16 uiServerID);

	STL_ChatRoomList* GetChatRoomList(UINT8 uiCategory);

	void Test_MakeBot(UINT32 uiCount = 0);

	// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CChatRoomListManager*	m_pInstance;
	CChatRoomListManager(const CChatRoomListManager&);					// 복사본 생성 방지
	CChatRoomListManager& operator=(const CChatRoomListManager&);		// 대입에 의한 생성 방지

public:
	static CChatRoomListManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CChatRoomListManager;
		}
		return m_pInstance;
	}
};

#define GetChatRoomListMgr()	(CChatRoomListManager::GetInstance())
