#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"
#include "pcmain.h"

#include "ConnectorGS2MS.h"
extern CConnectorGS2MS g_Connector2MS;

#include "ConnectorGS2RS.h"
extern CConnectorGS2RS g_Connector2RS;

#include "../LataleGameLogic/IndunInfoList.h"
#include "../LataleGameLogic/IndunManager.h"
#include "../LataleGameLogic/ChatRoomIndun.h"
#include "../LataleGameLogic/TeamManager.h"
#include "../LataleGameLogic/IndunMissionInfoList.h"

#include "EntityFactory.h"
#include "../LataleGameLogic/DynamicObjectManager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern WORLD_ID		g_WorldID;
extern SERVER_ID	g_ServerID;
extern int			g_iServerType;


void CPCMain::SendPacket_CHATROOM_SC_CREATE(CPC* _pPC, UINT8 iAdvert, GLOBAL_STRING_ID _ErrorID, UINT32 _uiIndunID, UINT16 _wServerID, CHATROOM_INFO* _pChatRoomInfo)
{
	CPacketComposer packet(CHATROOM_SC_CREATE);
	packet.PushBack(_pPC->GetGUID());
	packet.PushBack(_pPC->GetCharID());
	packet.PushBack(iAdvert);
	packet.PushBack(_ErrorID);
	if(0 == _ErrorID) // 성공이면
	{
		//packet.PushBack(_uiIndunID);
		//packet.PushBack(_wServerID);
		if(_pChatRoomInfo)
		{
			// 보안을 위한 대화방 패스워드 임의 변경..-_-;;
			CHATROOM_INFO stChatRoomInfo;
			memcpy(&stChatRoomInfo, _pChatRoomInfo, sizeof(CHATROOM_INFO));
			int nPasswordLen = min(_tcslen(stChatRoomInfo.szPassword), MAX_CHATROOM_PASSWORD_LEN);
			if(0 < nPasswordLen)
			{
				_tcscpy(stChatRoomInfo.szPassword, "****");// 보안을 위한 대화방 패스워드 임의 변경..-_-;;
			}
			packet.PushBack(&stChatRoomInfo, sizeof(CHATROOM_INFO));
		}
		//if(_pTrashItem) packet.PushBack(_pTrashItem, sizeof(TRASH_ITEM));
	}
	SENDPACKET2(_pPC, packet);

	// 대화방 타입의 인던 입장 통보.
	if(0 == _ErrorID) // 성공
	{
		SendPacket_INDUN_SC_IN(_pPC, _ErrorID, _uiIndunID, _wServerID);
	}
}

void CPCMain::SendPacket_CHATROOM_SC_ROOMINFO_CHECK(CPC* _pPC, GLOBAL_STRING_ID _ErrorID, CHATROOM_INFO* _pChatRoomInfo)
{
	CPacketComposer packet(CHATROOM_SC_ROOMINFO_CHECK);
	packet.PushBack(_pPC->GetGUID());
	packet.PushBack(_ErrorID);
	if(0 == _ErrorID) // 성공이면
	{
		if(_pChatRoomInfo) packet.PushBack(_pChatRoomInfo, sizeof(CHATROOM_INFO));
	}
	SENDPACKET2(_pPC, packet);
}

void CPCMain::SendPacket_CHATROOM_SC_JOIN(CPC* _pPC, GLOBAL_STRING_ID _ErrorID, UINT32 _uiIndunID, UINT16 _wServerID, CHATROOM_INFO* _pChatRoomInfo)
{
	CPacketComposer packet(CHATROOM_SC_JOIN);
	packet.PushBack(_pPC->GetGUID());
	packet.PushBack(_pPC->GetCharID());
	packet.PushBack(_ErrorID);
	if(0 == _ErrorID) // 성공이면
	{
		//packet.PushBack(_uiIndunID);
		//packet.PushBack(_wServerID);
		if(_pChatRoomInfo) packet.PushBack(_pChatRoomInfo, sizeof(CHATROOM_INFO));

		// 대화방 타입의 인던 입장 통보.
		SendPacket_INDUN_SC_IN(_pPC, _ErrorID, _uiIndunID, _wServerID);
	}
	SENDPACKET2(_pPC, packet);
}

void CPCMain::SendPacket_CHATROOM_SC_MODIFY(CPC* _pPC, GLOBAL_STRING_ID _ErrorID, CHATROOM_INFO* _pChatRoomInfo)
{
	CPacketComposer packet(CHATROOM_SC_MODIFY);
	packet.PushBack(_pPC->GetGUID());
	packet.PushBack(_ErrorID);
	if(0 == _ErrorID) // 성공이면
	{
		/*packet.PushBack(_uiIndunID);
		packet.PushBack(_wServerID);*/
		if(_pChatRoomInfo) packet.PushBack(_pChatRoomInfo, sizeof(CHATROOM_INFO));
	}
	SENDPACKET2(_pPC, packet);
}

void CPCMain::SendPacket_CHATROOM_SC_OUT(CPC* _pPC, GLOBAL_STRING_ID _ErrorID)
{
	CPacketComposer packet(CHATROOM_SC_OUT);
	packet.PushBack(_pPC->GetGUID());
	packet.PushBack(_ErrorID);
	SENDPACKET2(_pPC, packet);

	if(0 == _ErrorID) // 성공이면
		SendPacket_INDUN_SC_OUT(_pPC);
}

void CPCMain::SendPacket_CHATROOM_SC_FORCEOUT(CPC* _pPC, GLOBAL_STRING_ID _ErrorID, UINT8 iFlag)
{
	CPacketComposer packet(CHATROOM_SC_FORCEOUT);
	packet.PushBack(_pPC->GetGUID());
	packet.PushBack(_ErrorID);
	if(0 == _ErrorID)
		packet.PushBack(iFlag);
	SENDPACKET2(_pPC, packet);
}

void CPCMain::SendPacket_CHATROOM_SC_CHANGEMASTER(CPC* _pPC, GLOBAL_STRING_ID _ErrorID)
{
	CPacketComposer packet(CHATROOM_SC_CHANGEMASTER);
	packet.PushBack(_pPC->GetGUID());
	packet.PushBack(_ErrorID);
	SENDPACKET2(_pPC, packet);
}

void CPCMain::SendPacket_CHATROOM_SC_BROADCAST_UNITED_MESSAGE(CChatRoomIndun *pChatRoomIndun, UINT8 iFlag, ROOM_MEMBER* pRoomMember)
{
#ifdef _DEBUG
	assert(pRoomMember);
#else
	if(!pRoomMember || !pChatRoomIndun) // 기존인던을 못찾은 경우
	{
		char szError[512] = {0,};
		sprintf(szError, "SendPacket_CHATROOM_SC_BROADCAST_UNITED_MESSAGE() -- if(!pRoomMember || !pChatRoomIndun) \n");
		SC_ERROR(szError);
		sprintf(szError, "    wServerID = %d \n", g_ServerID);
		SC_ERROR(szError);
		return;
	}
#endif

	CPacketComposer packet(CHATROOM_SC_BROADCAST_UNITED_MESSAGE);
	packet.PushBack(iFlag);
	/*packet.PushBack(pszCharName, LEN_NAME+1);
	if(CHATROOM_UNITED_MSG_CHANGEMASTER == iFlag)
	{
		packet.PushBack(uiNewMasterCharID);
	}*/
	packet.PushBack(pRoomMember, sizeof(ROOM_MEMBER));

	STL_RoomMemberList *pRoomMemberList;
	pRoomMemberList = pChatRoomIndun->GetSTLRoomMember();
	if(pRoomMemberList)
	{
		for(STL_RoomMemberList_i it = pRoomMemberList->begin(); it != pRoomMemberList->end(); ++it)
		{
			ROOM_MEMBER* pRoomMember = (*it).second;
			if(pRoomMember)
			{
				/*if(pRoomMember->uiCharID == _pPC->GetCharID())
					SENDPACKET2(_pPC, packet);
				else
				{*/
					CPC *pPC = GetPCMgr()->FindByCharID(pRoomMember->uiCharID);
					CLTAutoPtr <CPC> apPC(pPC);
					if(pPC)
						SENDPACKET2(pPC, packet);
				//}
			}
		}
	}
}

void CPCMain::SendPacket_CHATROOM_SC_GET_MYSTYLE(CPC* _pPC, PCSTATUS_STYLE* _pStyle)
{
	CPacketComposer packet(CHATROOM_SC_GET_MYSTYLE);
	packet.PushBack(_pPC->GetGUID());
	if(_pStyle) packet.PushBack(_pStyle, sizeof(PCSTATUS_STYLE));
	SENDPACKET2(_pPC, packet);
}

void CPCMain::SendPacket_CHATROOM_SC_INVITE_REQ(CPC* _pPC, GLOBAL_STRING_ID _ErrorID, TCHAR* pTargetName, TCHAR* pActorName, CHATROOM_INFO *pRoomInfo)
{
	CPacketComposer packet(CHATROOM_SC_INVITE_REQ);
	packet.PushBack(_pPC->GetGUID());
	packet.PushBack(pTargetName, LEN_NAME+1);
	packet.PushBack(_ErrorID);
	if(0 == _ErrorID)
	{
		packet.PushBack(pActorName, LEN_NAME+1);
		/*if(0 < uiRoomID)
		{
			packet << (UINT8)1;
			packet << uiRoomID;
			packet << uiRoomNo;
			if(pPassword)
			{
				packet << (UINT8)1;
				packet.PushBack(pPassword, MAX_CHATROOM_PASSWORD_LEN);
			}
		}*/
		if(0 < pRoomInfo->uiID)
			packet.PushBack((UINT8)1);
		else
			packet.PushBack((UINT8)0);
		packet.PushBack(pRoomInfo, sizeof(CHATROOM_INFO));
	}
	SENDPACKET2(_pPC, packet);
}

void CPCMain::SendPacket_CHATROOM_SC_ADVERT(CPC* _pPC, GLOBAL_STRING_ID _ErrorID)
{
	CPacketComposer packet(CHATROOM_SC_ADVERT);
	packet.PushBack(_pPC->GetGUID());
	packet.PushBack(_ErrorID);
	SENDPACKET2(_pPC, packet);
}

void CPCMain::SendPacket_CHATROOM_SC_MEMBERLIST(CPC *pPC, CChatRoomIndun *pChatRoomIndun, bool bAllinRoom)
{
	if(!pChatRoomIndun || !pPC) return;

	STL_RoomMemberList *pRoomMemberList;
	pRoomMemberList = pChatRoomIndun->GetSTLRoomMember();

	CPacketComposer packet(CHATROOM_SC_MEMBERLIST);
	packet << (UINT32)pRoomMemberList->size();
	STL_RoomMemberOrderList *pOrderList = pChatRoomIndun->GetRoomMemberOrderList();
	if(pOrderList)
	{
		for(STL_RoomMemberOrderList_i it = pOrderList->begin(); it != pOrderList->end(); it++)
		{
			ROOM_MEMBER* pRoomMember = NULL;
			pRoomMember = pChatRoomIndun->FindRoomMember(*it);
			if(pRoomMember)
				packet.PushBack(pRoomMember, sizeof(ROOM_MEMBER));
		}
	}
	
	//CPacketComposer packet(CHATROOM_SC_MEMBERLIST);
	//if(pRoomMemberList)
	if(bAllinRoom)
	{
		/*packet << (UINT32)pRoomMemberList->size();
		for(STL_RoomMemberList_i it = pRoomMemberList->begin(); it != pRoomMemberList->end(); ++it)
		{
			ROOM_MEMBER* pRoomMember = (*it).second;
			if(pRoomMember)
				packet.PushBack(pRoomMember, sizeof(ROOM_MEMBER));
		}*/

		for(STL_RoomMemberList_i it = pRoomMemberList->begin(); it != pRoomMemberList->end(); ++it)
		{
			ROOM_MEMBER* pRoomMember = (*it).second;
			if(pRoomMember)
			{
				if(pRoomMember->uiCharID == pPC->GetCharID())
					SENDPACKET2(pPC, packet);
				else
				{
					CPC *pTargetPC = GetPCMgr()->FindByCharID(pRoomMember->uiCharID);
					CLTAutoPtr <CPC> apTargetPC(pTargetPC);
					if(pTargetPC)
						SENDPACKET2(pTargetPC, packet);
				}
			}
		}
	}
	else
		SENDPACKET2(pPC, packet);
}

void CPCMain::Proc_CHATROOM_CS_CREATE(CPC *_pActPC, UINT8 iAdvert, CHATROOM_INFO *_pChatRoomInfo, TRASH_ITEM *pConsumeItem, UINT8 iAdvertLen, TCHAR *pAdvert)
{
	if(!_pActPC || !_pChatRoomInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_CREATE() -- if(!_pActPC || !_pChatRoomInfo)\n");
		SC_ERROR(szError);
		if(_pActPC) SendPacket_CHATROOM_SC_CREATE(_pActPC, iAdvert, DEFAULT_ERROR_ID);
		return;
	}

	// 상태 검사(Act)
	if(!_pActPC->CheckDoing(DOING_PLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_CREATE() -- if(!_pActPC->CheckDoing(DOING_PLAY | DOING_CUTIN))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", _pActPC->GetName(), _pActPC->GetCharID(), _pActPC->GetDoing());
		SC_ERROR(szError);

		SendPacket_CHATROOM_SC_CREATE(_pActPC, iAdvert, DEFAULT_ERROR_ID);
		return;
	}

	// 블록중인지 검사
	if(_pActPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_CREATE() -- if(_pActPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", _pActPC->GetName(), _pActPC->GetCharID(), _pActPC->IsBlock());
		SC_ERROR(szError);

		SendPacket_CHATROOM_SC_CREATE(_pActPC, iAdvert, DEFAULT_ERROR_ID);
		return;
	}

	// 죽었는지 검사
	if(_pActPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_CREATE() -- if(_pActPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", _pActPC->GetName(), _pActPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_CHATROOM_SC_CREATE(_pActPC, iAdvert, DEFAULT_ERROR_ID);
		return;
	}

	UINT64 uiCurAction = _pActPC->GetCurAction();
	if(uiCurAction != ACTION_STOP && uiCurAction != ACTION_SIT_STAND &&
		uiCurAction != ACTION_SIT_WAIT && uiCurAction != ACTION_SIT_DOWN &&
		uiCurAction != ACTION_RUN_STOP && uiCurAction != ACTION_RUN_RIGHT &&
		uiCurAction != ACTION_RUN_LEFT && uiCurAction != ACTION_MOVE_RIGHT &&
		uiCurAction != ACTION_MOVE_LEFT )
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_CREATE -- if(!(_pActPC->GetCurAction()... \n");
		SC_ERROR(szError);
		SendPacket_CHATROOM_SC_CREATE(_pActPC, iAdvert, DEFAULT_ERROR_ID);
		return;
	}

	// 전투중인지 검사(전투중에는 인던입장불가)
	if(_pActPC->IsSetCounter(MASK(BATTLE))) 
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_CREATE() -- if(_pActPC->IsSetCounter(MASK(BATTLE))) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", _pActPC->GetName(), _pActPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_CHATROOM_SC_CREATE(_pActPC, iAdvert, DEFAULT_ERROR_FAIL_BY_BATTLE);
		return;
	}

	// 인던이나 길드방, 대화방 또는 PVP 에서 요청한 것인지 검사.
	if(PEERTYPE_SERVER_IDS == g_iServerType || PEERTYPE_SERVER_PS == g_iServerType)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_CREATE() -- if(PEERTYPE_SERVER_IDS == g_iServerType) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", _pActPC->GetName(), _pActPC->GetCharID());
		SC_ERROR(szError);

		// 5008100 : 인스턴스 던전에서 방을 개설할 수 없습니다.
		SendPacket_CHATROOM_SC_CREATE(_pActPC, iAdvert, 5008100);
		return;
	}

	if(_tcslen(_pChatRoomInfo->szTitle) < MIN_LEN_ROOOMTITLE)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_CREATE() -- if(_tcslen(_pChatRoomInfo->szTitle) < 2) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", _pActPC->GetName(), _pActPC->GetCharID());
		SC_ERROR(szError);

		// 5008101 : 방제목은 한글자 이상 적어야 합니다.
		SendPacket_CHATROOM_SC_CREATE(_pActPC, iAdvert, 5008101);
		return;
	}

	if(!g_Connector2RS.IsConnected())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_CREATE() -- if(!g_Connector2RS.IsConnected()) \n");
		SC_ERROR(szError);
		SendPacket_CHATROOM_SC_CREATE(_pActPC, iAdvert, 5008150);
		return;
	}

	if(_pChatRoomInfo->iLimitNum < CHATROOM_MIN_MEMBER_IN_ROOM)			// 제한인원은 2보다 작을 수 없고 50보다 클수 없다.
		_pChatRoomInfo->iLimitNum = CHATROOM_MIN_MEMBER_IN_ROOM;

	if(_pChatRoomInfo->iLimitNum > GET_GLOBAL_VALUE(LOGIC_VALUE_CHATROOM_MAXNUM_INROOM))			// 제한인원은 2보다 작을 수 없고 50보다 클수 없다.
		_pChatRoomInfo->iLimitNum = (UINT8)min(GET_GLOBAL_VALUE(LOGIC_VALUE_CHATROOM_MAXNUM_INROOM), CHATROOM_MAX_MEMBER_IN_ROOM);

	// 데이터의 유효성 검사
	if(MAX_CHATROOM_AGE <= _pChatRoomInfo->iAge || MAX_CHATROOM_CATEGORY <= _pChatRoomInfo->iCategory || CHATROOM_MAX_MEMBER_IN_ROOM < _pChatRoomInfo->iLimitNum || MAX_CHATROOM_SEX < _pChatRoomInfo->iSex)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_CREATE() -- if(_pActPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", _pActPC->GetName(), _pActPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_CHATROOM_SC_CREATE(_pActPC, iAdvert, DEFAULT_ERROR_ID);
		return;
	}

	if(pAdvert && pConsumeItem)
	{
		if(iAdvertLen < MIN_LEN_ROOOMTITLE)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_CHATROOM_CS_CREATE() -- if(_tcslen(_pChatRoomInfo->szAdvert) < 2) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d]\n", _pActPC->GetName(), _pActPC->GetCharID());
			SC_ERROR(szError);

			// 5008102 : 광고 메시지는 한글자 이상 적어야 합니다.
			SendPacket_CHATROOM_SC_CREATE(_pActPC, iAdvert, 5008102);
			return;
		}
		else
		{
			// 광고티켓이 있는지만 확인. 소모는 방 생성 완료 후 클라이언트에 통보 직전에...
			// 소모아이템검사
			CONTAINER_ITEM stSrcItem = {CONTAINER_TYPE_INVALID,0,0,};
			_pActPC->MakeContainerItem(pConsumeItem->iContainerSlot.ContainerType, pConsumeItem->iContainerSlot.SlotIndex, &stSrcItem);

			if(pConsumeItem->iCount < 1 ||
				stSrcItem.Item.iStackCount < 1 || 
				stSrcItem.Item.iItemNo == 0 || 
				stSrcItem.Item.iItemID != (ITEMID)GET_GLOBAL_VALUE(LOGIC_VALUE_CHATROOM_ADVERT_ITEM))
			{
				// [광고 티켓]캐시아이템이 없으면
				char szError[512] = {0,};
				sprintf(szError, "Proc_CHATROOM_CS_CREATE() -- if(_tcslen(_pChatRoomInfo->szAdvert) >= 2) \n");
				SC_ERROR(szError);
				sprintf(szError, "    CharName = %s[%d]\n", _pActPC->GetName(), _pActPC->GetCharID());
				SC_ERROR(szError);

				// 5008103 : 광고를 하기 위해서는 패션 샾의 [광고 티켓]이 필요 합니다.
				SendPacket_CHATROOM_SC_CREATE(_pActPC, iAdvert, 5008103);
				return;
			}
		}
	}

	// (2008-06-02) - hoony 클라이언트에서만 검사해도 동시 생성의 경우 외엔 겹치지 않을 것으로 예상되어 삭제합니다. - Complain 시 복구될 수 있음.
	// 다른 개인상점 또는 다른 대화방과의 거리검사(거리가 너무 가까우면 에러)
	//if(!CheckOtherChatRoomObject(_pActPC))
	//{
	//	char szError[512] = {0,};
	//	sprintf(szError, "Proc_CHATROOM_CS_CREATE() -- if(!CheckOtherChatRoomObject(_pActPC, pFMInfo)) \n");
	//	SC_ERROR(szError);
	//	sprintf(szError, "    Name = %s[%d] \n", _pActPC->GetName(), _pActPC->GetCharID());
	//	SC_ERROR(szError);

	//	// 다른 개인 상점과 너무 가까운 곳에는 개설하실 수 없습니다.
	//	SendPacket_CHATROOM_SC_CREATE(_pActPC, iAdvert, 12000008);
	//	return;
	//}

	//// 인던정보검사
	//// UINT32 uiIndunLDTID = ;
	//INDUNINFO* pIndunInfo = GetIndunInfoList()->Find(uiIndunLDTID);
	//if(!pIndunInfo || pIndunInfo->byType != INDUN_TYPE_CHATROOM)
	//{
	//	char szError[512] = {0,};
	//	sprintf(szError, "Proc_CHATROOM_CS_CREATE() -- if(!pIndunInfo || pIndunInfo->byType != INDUN_TYPE_CHATROOM) \n");
	//	SC_ERROR(szError);
	//	sprintf(szError, "    CharName = %s[%d], uiLDTID = %u \n", _pActPC->GetName(), _pActPC->GetCharID(), uiIndunLDTID);
	//	SC_ERROR(szError);

	//	SendPacket_CHATROOM_SC_CREATE(_pActPC, DEFAULT_ERROR_ID);
	//	return;
	//}

	//// Indun Enter Require 검사
	//if(_pActPC->CheckRequire(pIndunInfo->arrRequire_In, pIndunInfo->iTotalCnt_Require_In) < LT_COMMAND_NO_ERR)
	//{
	//	char szError[512] = {0,};
	//	sprintf(szError, "Proc_CHATROOM_CS_CREATE() -- if(pActPC->CheckRequire() < LT_COMMAND_NO_ERR) \n");
	//	SC_ERROR(szError);
	//	sprintf(szError, "    CharName = %s[%d], uiLDTID = %u \n", _pActPC->GetName(), _pActPC->GetCharID(), uiIndunLDTID);
	//	SC_ERROR(szError);

	//	SendPacket_CHATROOM_SC_CREATE(_pActPC, DEFAULT_ERROR_ID);
	//	return;
	//}

	// 인던인정보 구성
	INDUNIN stIndunIn;
	memset(&stIndunIn, 0, sizeof(INDUNIN));
	stIndunIn.uiLDTID = _pChatRoomInfo->iCategory + CHATROOM_CATEGORY_NORMAL/*uiIndunLDTID*/;
	stIndunIn.byType = INDUN_TYPE_CHATROOM;
	stIndunIn.iGuildNum = 0; //_pActPC->GetGuild()->iGNum;
	stIndunIn.uiTeamID = _pChatRoomInfo->iCategory; //_pActPC->GetTeamID();
	stIndunIn.iCharID = _pActPC->GetCharID();

	// 인던생성 요청
	SendPacket_CHATROOM_GM_CREATE(_pActPC, g_WorldID, g_ServerID, &stIndunIn, _pChatRoomInfo, pConsumeItem, iAdvertLen, pAdvert); // MS에 송신
}

void CPCMain::Proc_CHATROOM_CS_ROOMINFO_CHECK(CPC *_pPC, UINT32 uiRoomNo)
{
	if(!_pPC)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_ROOMINFO_CHECK() -- if(!_pPC)\n");
		SC_ERROR(szError);
		return;
	}

	if(!g_Connector2RS.IsConnected())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_ROOMINFO_CHECK() -- if(!g_Connector2RS.IsConnected()) \n");
		SC_ERROR(szError);
		SendPacket_CHATROOM_SC_ROOMINFO_CHECK(_pPC, 5008150);
		return;
	}

	//// 상태 검사(Act)
	//if(!_pPC->CheckDoing(DOING_PLAY))
	//{
	//	char szError[512] = {0,};
	//	sprintf(szError, "Proc_CHATROOM_CS_ROOMINFO_CHECK() -- if(!_pActPC->CheckDoing(DOING_PLAY | DOING_CUTIN))\n");
	//	SC_ERROR(szError);
	//	sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", _pPC->GetName(), _pPC->GetCharID(), _pPC->GetDoing());
	//	SC_ERROR(szError);

	//	SendPacket_CHATROOM_SC_ROOMINFO_CHECK(_pPC, DEFAULT_ERROR_ID);
	//	return;
	//}

	//// 블록중인지 검사
	//if(_pPC->IsBlock())
	//{
	//	char szError[512] = {0,};
	//	sprintf(szError, "Proc_CHATROOM_CS_ROOMINFO_CHECK() -- if(_pActPC->IsBlock())\n");
	//	SC_ERROR(szError);
	//	sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", _pPC->GetName(), _pPC->GetCharID(), _pPC->IsBlock());
	//	SC_ERROR(szError);

	//	SendPacket_CHATROOM_SC_ROOMINFO_CHECK(_pPC, DEFAULT_ERROR_ID);
	//	return;
	//}

	//// 죽었는지 검사
	//if(_pPC->IsDead())
	//{
	//	char szError[512] = {0,};
	//	sprintf(szError, "Proc_CHATROOM_CS_ROOMINFO_CHECK() -- if(_pActPC->IsDead())\n");
	//	SC_ERROR(szError);
	//	sprintf(szError, "    CharName = %s[%d]\n", _pPC->GetName(), _pPC->GetCharID());
	//	SC_ERROR(szError);

	//	SendPacket_CHATROOM_SC_ROOMINFO_CHECK(_pPC, DEFAULT_ERROR_ID);
	//	return;
	//}

	//// 전투중인지 검사(전투중에는 인던입장불가)
	//if(_pPC->IsSetCounter(MASK(BATTLE))) 
	//{
	//	char szError[512] = {0,};
	//	sprintf(szError, "Proc_CHATROOM_CS_ROOMINFO_CHECK() -- if(_pActPC->IsSetCounter(MASK(BATTLE))) \n");
	//	SC_ERROR(szError);
	//	sprintf(szError, "    CharName = %s[%d]\n", _pPC->GetName(), _pPC->GetCharID());
	//	SC_ERROR(szError);

	//	SendPacket_CHATROOM_SC_ROOMINFO_CHECK(_pPC, DEFAULT_ERROR_FAIL_BY_BATTLE);
	//	return;
	//}

	CPCMain::SendPacket_CHATROOM_GR_ROOMINFO_CHECK(_pPC->GetID(), uiRoomNo, (UINT8)MAX_CHATROOM_CATEGORY, (UINT8)1);
}

void CPCMain::Proc_CHATROOM_CS_JOIN(CPC *_pActPC, CHATROOM_INFO *_pChatRoomInfo)
{
	if(!_pActPC || !_pChatRoomInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_JOIN() -- if(!_pActPC)\n");
		SC_ERROR(szError);
		if(_pActPC) SendPacket_CHATROOM_SC_JOIN(_pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 상태 검사(Act)
	if(!_pActPC->CheckDoing(DOING_PLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_JOIN() -- if(!_pActPC->CheckDoing(DOING_PLAY | DOING_CUTIN))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", _pActPC->GetName(), _pActPC->GetCharID(), _pActPC->GetDoing());
		SC_ERROR(szError);

		SendPacket_CHATROOM_SC_JOIN(_pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 블록중인지 검사
	if(_pActPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_JOIN() -- if(_pActPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", _pActPC->GetName(), _pActPC->GetCharID(), _pActPC->IsBlock());
		SC_ERROR(szError);

		SendPacket_CHATROOM_SC_JOIN(_pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 죽었는지 검사
	if(_pActPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_JOIN() -- if(_pActPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", _pActPC->GetName(), _pActPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_CHATROOM_SC_JOIN(_pActPC, DEFAULT_ERROR_ID);
		return;
	}

	// 전투중인지 검사(전투중에는 인던입장불가)
	if(_pActPC->IsSetCounter(MASK(BATTLE))) 
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_JOIN() -- if(_pActPC->IsSetCounter(MASK(BATTLE))) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", _pActPC->GetName(), _pActPC->GetCharID());
		SC_ERROR(szError);

		SendPacket_CHATROOM_SC_JOIN(_pActPC, DEFAULT_ERROR_FAIL_BY_BATTLE);
		return;
	}

	if(!g_Connector2RS.IsConnected())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_JOIN() -- if(!g_Connector2RS.IsConnected()) \n");
		SC_ERROR(szError);
		SendPacket_CHATROOM_SC_JOIN(_pActPC, 5008150);
		return;
	}

	if(PEERTYPE_SERVER_GS != g_iServerType)
	{
		CIndun* pIndun = GetIndunMgr()->Find(_pActPC->GetIndunID());
		if(!pIndun) // 기존인던을 못찾은 경우
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_CHATROOM_CS_JOIN() -- if(!pIndun) \n");
			SC_ERROR(szError);
			sprintf(szError, "    uiID = %u, wServerID = %d \n", _pActPC->GetIndunID(), g_ServerID);
			SC_ERROR(szError);
			SendPacket_CHATROOM_SC_JOIN(_pActPC, DEFAULT_ERROR_ID);
			return;
		}

		INDUNIN *pIndunIn = pIndun->GetIndunIn();
		if(!pIndunIn)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_CHATROOM_CS_JOIN -- if(!pIndunIn) \n");
			SC_ERROR(szError);
			sprintf(szError, "    uiID = %u, wServerID = %d \n", _pActPC->GetIndunID(), g_ServerID);
			SC_ERROR(szError);
			SendPacket_CHATROOM_SC_JOIN(_pActPC, DEFAULT_ERROR_ID);
			return;
		}

		if(_pActPC->GetIndunID() == _pChatRoomInfo->uiID)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_CHATROOM_CS_JOIN -- if(_pActPC->GetIndunID() == _pChatRoomInfo->uiID) \n");
			SC_ERROR(szError);
			sprintf(szError, "    uiID = %u, wServerID = %d \n", _pActPC->GetIndunID(), g_ServerID);
			SC_ERROR(szError);
			// Global String ID: 5008144 ? 현재 참여 중인 방 입니다.
			SendPacket_CHATROOM_SC_JOIN(_pActPC, 5008144);
			return;
		}
	}

	// 인던인정보 구성
	INDUNIN				stIndunIn;							// 인던입장정보
	stIndunIn.uiLDTID = _pChatRoomInfo->iCategory + CHATROOM_CATEGORY_NORMAL/*uiIndunLDTID*/;
	stIndunIn.byType = INDUN_TYPE_CHATROOM;
	stIndunIn.iGuildNum = 0; //_pActPC->GetGuild()->iGNum;
	stIndunIn.uiTeamID = _pChatRoomInfo->iCategory; //_pActPC->GetTeamID();
	stIndunIn.iCharID = _pActPC->GetCharID();
	stIndunIn.uiID = _pChatRoomInfo->uiID;
	// 인던입장 요청
	CPCMain::SendPacket_CHATROOM_GM_JOIN(_pActPC->GetID(), g_WorldID, g_ServerID, &stIndunIn, _pChatRoomInfo); // MS에 송신
}

void CPCMain::Proc_CHATROOM_CS_MODIFY(CPC *_pPC, CHATROOM_INFO *_pChatRoomInfo, UINT8 _iPassWord)
{
	if(!_pPC || !_pChatRoomInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_MODIFY() -- if(!_pPC)\n");
		SC_ERROR(szError);
		if(_pPC) SendPacket_CHATROOM_SC_MODIFY(_pPC, DEFAULT_ERROR_ID);
		return;
	}

	// 상태 검사(Act)
	if(!_pPC->CheckDoing(DOING_PLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_MODIFY() -- if(!_pActPC->CheckDoing(DOING_PLAY | DOING_CUTIN))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", _pPC->GetName(), _pPC->GetCharID(), _pPC->GetDoing());
		SC_ERROR(szError);

		SendPacket_CHATROOM_SC_MODIFY(_pPC, DEFAULT_ERROR_ID);
		return;
	}

	// 블록중인지 검사
	if(_pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_MODIFY() -- if(_pActPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", _pPC->GetName(), _pPC->GetCharID(), _pPC->IsBlock());
		SC_ERROR(szError);

		SendPacket_CHATROOM_SC_MODIFY(_pPC, DEFAULT_ERROR_ID);
		return;
	}

	if(!g_Connector2RS.IsConnected())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_MODIFY() -- if(!g_Connector2RS.IsConnected()) \n");
		SC_ERROR(szError);
		SendPacket_CHATROOM_SC_MODIFY(_pPC, 5008150);
		return;
	}

	// 2008.03.17 hoony0109 자신이 인던서버나 PVP서버에 있는지 검사
	if( PEERTYPE_SERVER_IDS != g_iServerType || _pChatRoomInfo->iMasterCharID != _pPC->GetCharID() ) // 방장확인
	{
		// GLOBAL_STRING_ID 
		SendPacket_CHATROOM_SC_MODIFY(_pPC, DEFAULT_ERROR_ID); // 요청자에게 송신
		return;
	}

	if(_pChatRoomInfo->iLimitNum < CHATROOM_MIN_MEMBER_IN_ROOM)			// 제한인원은 2보다 작을 수 없고 50보다 클수 없다.
		_pChatRoomInfo->iLimitNum = CHATROOM_MIN_MEMBER_IN_ROOM;

	if(_pChatRoomInfo->iLimitNum > GET_GLOBAL_VALUE(LOGIC_VALUE_CHATROOM_MAXNUM_INROOM))			// 제한인원은 2보다 작을 수 없고 50보다 클수 없다.
		_pChatRoomInfo->iLimitNum = (UINT8)min(GET_GLOBAL_VALUE(LOGIC_VALUE_CHATROOM_MAXNUM_INROOM), CHATROOM_MAX_MEMBER_IN_ROOM);

	if(0 == _iPassWord)
	{
		CIndun *pIndun = GetIndunMgr()->Find(_pChatRoomInfo->uiID);
		if( INDUN_TYPE_CHATROOM != pIndun->GetType() )
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_CHATROOM_CS_MODIFY() -- if( INDUN_TYPE_CHATROOM != pIndun->GetType() )  \n");
			SC_ERROR(szError);
			sprintf(szError, "    ActName = %s[%d], IndunID = %d \n", _pPC->GetName(), _pPC->GetCharID(), _pChatRoomInfo->uiID);
			SC_ERROR(szError);

			CPCMain::SendPacket_CHATROOM_SC_MODIFY(_pPC, DEFAULT_ERROR_ID);
			return;
		}
		CChatRoomIndun* pChatRoomIndun = NULL;
#ifdef __TEST_CASTING
		pChatRoomIndun = dynamic_cast<CChatRoomIndun*>(pIndun);
#else
		pChatRoomIndun = static_cast<CChatRoomIndun*>(pIndun);
#endif
		if(!pIndun || !pChatRoomIndun) 
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_CHATROOM_CS_MODIFY() -- if(!pIndun || !pChatRoomIndun)  \n");
			SC_ERROR(szError);
			sprintf(szError, "    ActName = %s[%d], IndunID = %d \n", _pPC->GetName(), _pPC->GetCharID(), _pChatRoomInfo->uiID);
			SC_ERROR(szError);

			CPCMain::SendPacket_CHATROOM_SC_MODIFY(_pPC, DEFAULT_ERROR_ID);
			return;
		}

		// 방정보 수정 가능 목록 만 카피하자!
		CHATROOM_INFO* pChatRoomInfo = pChatRoomIndun->GetChatRoomInfo();
		if(pChatRoomInfo)
		{
			_tcscpy(_pChatRoomInfo->szPassword, pChatRoomInfo->szPassword);
		}
	}

	// ChatRoom Sv 에 대화방 정보 수정 요청.
	SendPacket_CHATROOM_GR_MODIFY(_pPC, g_WorldID, g_ServerID, _pChatRoomInfo);
}

bool CPCMain::Proc_CHATROOM_CS_OUT(CPC *_pPC, UINT8 iOtherChatRoom/* = 0*/)
{
	if( PEERTYPE_SERVER_IDS != g_iServerType)
	{
		// GLOBAL_STRING_ID 
		SendPacket_CHATROOM_SC_OUT(_pPC, DEFAULT_ERROR_ID); // 요청자에게 송신
		return false;
	}

	// 상태 검사(Act)
	if(!_pPC->CheckDoing(DOING_PLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_OUT() -- if(!_pPC->CheckDoing(DOING_PLAY | DOING_CUTIN))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", _pPC->GetName(), _pPC->GetCharID(), _pPC->GetDoing());
		SC_ERROR(szError);
		SendPacket_CHATROOM_SC_OUT(_pPC, DEFAULT_ERROR_ID);
		return false;
	}

	// 블록중인지 검사
	if(_pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_OUT() -- if(_pActPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", _pPC->GetName(), _pPC->GetCharID(), _pPC->IsBlock());
		SC_ERROR(szError);
		SendPacket_CHATROOM_SC_OUT(_pPC, DEFAULT_ERROR_ID);
		return false;
	}

	CIndun* pIndun = GetIndunMgr()->Find(_pPC->GetIndunID());
	CHATROOM_Out_Processing(_pPC, iOtherChatRoom, pIndun);

	return true;
}

void CPCMain::CHATROOM_Out_Processing(CPC* _pPC, UINT8 iOtherChatRoom, CIndun* pIndun)
{
	//CIndun* pIndun = GetIndunMgr()->Find(_pPC->GetIndunID());
	if(!pIndun || !_pPC/* || _pPC->GetIndunID() != uiRoomID*/)
	{
		char szError[512] = {0,};
		sprintf(szError, "CHATROOM_Out_Processing() -- if(!pIndun) \n");
		SC_ERROR(szError);
		if(_pPC)
		{
			sprintf(szError, "    CharName = %s[%d], uiIndunID = %u \n", _pPC->GetName(), _pPC->GetCharID(), _pPC->GetIndunID());
			SC_ERROR(szError);
			//SendPacket_CHATROOM_SC_OUT(_pPC, DEFAULT_ERROR_ID);
		}
		return;
	}

	CChatRoomIndun *pChatRoomIndun = NULL;
	if( INDUN_TYPE_CHATROOM != pIndun->GetType() )
	{
		char szError[512] = {0,};
		sprintf(szError, "CHATROOM_Out_Processing() -- if( INDUN_TYPE_CHATROOM != pIndun->GetType() ) \n");
		SC_ERROR(szError);

		sprintf(szError, "    CharName = %s[%d], uiIndunID = %u \n", _pPC->GetName(), _pPC->GetCharID(), _pPC->GetIndunID());
		SC_ERROR(szError);

		return;
	}

#ifdef __TEST_CASTING
	pChatRoomIndun = dynamic_cast<CChatRoomIndun*>(pIndun);
#else
	pChatRoomIndun = static_cast<CChatRoomIndun*>(pIndun);
#endif
	CHATROOM_INFO* pRoomInfo = pChatRoomIndun->GetChatRoomInfo();
	ROOM_MEMBER* pRoomMember = pChatRoomIndun->FindRoomMember(_pPC->GetCharID());
	if(!pChatRoomIndun || !pRoomMember || !pRoomInfo)		// 룸 멤버가 아닌데 퇴장 요청을 보냈다.. 해킹??
	{
		char szError[512] = {0,};
		sprintf(szError, "CHATROOM_Out_Processing() -- if(!pChatRoomIndun->FindRoomMember(_pPC->GetCharID())) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], uiIndunID = %u \n", _pPC->GetName(), _pPC->GetCharID(), _pPC->GetIndunID());
		SC_ERROR(szError);
		return;
	}

	ROOM_MEMBER TempRoomMember;
	memcpy(&TempRoomMember, pRoomMember, sizeof(ROOM_MEMBER));

	if(!pChatRoomIndun->DeleteRoomMember(_pPC->GetCharID()))
	{
		char szError[512] = {0,};
		sprintf(szError, "CHATROOM_Out_Processing() -- if(!pChatRoomIndun->DeleteRoomMember(_pPC->GetCharID()))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", _pPC->GetName(), _pPC->GetCharID(), _pPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	UINT32 uiNowNum = (UINT32)pChatRoomIndun->GetMemberCount() + (UINT32)pIndun->GetReserveMemberCnt(), uiNewMaster = 0;

	if(pRoomInfo)
		pRoomInfo->iCurrentNum = (UINT8)uiNowNum;

	// 퇴장 요청자의 퇴장으로 인해 남은 참여자가 없는 경우.
	if(0 == uiNowNum)
	{
		INDUNIN *pIndunIn = pIndun->GetIndunIn();
		if(!pIndunIn)
		{
			char szError[512] = {0,};
			sprintf(szError, "CHATROOM_Out_Processing() -- if(!pIndunIn) \n");
			SC_ERROR(szError);
			sprintf(szError, "    uiID = %u, wServerID = %d \n", pIndun->GetID(), g_ServerID);
			SC_ERROR(szError);
			return;
		}
		// 대화방 오브젝트 파괴는 오브젝트가 위치한 게임서버를 룸서버가 알아서 통지한다.
		// M SV 에 대화방 인던 파괴 메세지 전송.
		CPCMain::SendPacket_INDUN_GM_DESTROY(pIndun->GetID());

		// R SV 에 대화방, 오브젝트 파괴 메세지 전송.
		if(pRoomInfo)
			CPCMain::SendPacket_CHATROOM_GR_DESTROY(pRoomInfo->uiID, pRoomInfo->iCategory);

		// 인던파괴
		GetIndunMgr()->Destroy(pIndun->GetID());
	}
	else	// 퇴장 메세지 BroadCast
	{
		CPCMain::SendPacket_CHATROOM_SC_BROADCAST_UNITED_MESSAGE(pChatRoomIndun, (UINT8)CHATROOM_UNITED_MSG_OUT, &TempRoomMember);

		STL_RoomMemberList *pRoomMemberList;
		pRoomMemberList = pChatRoomIndun->GetSTLRoomMember();

		if(pRoomInfo && pRoomInfo->iMasterCharID == _pPC->GetCharID())				// 방장이 나가려고 한다.
		{
			uiNewMaster = pChatRoomIndun->GetFirstMemberCharID();
			//for(STL_RoomMemberList_i it = pRoomMemberList->begin(); it != pRoomMemberList->end(); ++it)
			pRoomMember = pChatRoomIndun->FindRoomMember(uiNewMaster);
			{
				//STL_RoomMemberList_i it = pRoomMemberList->begin();
				//ROOM_MEMBER* pRoomMember = (*it).second;
				if(pRoomMember)
				{
					if(pChatRoomIndun->ChangeMaster(_pPC->GetCharID(), pRoomMember->uiCharID))
					{
						uiNewMaster = pRoomMember->uiCharID;

						pRoomInfo->iMasterCharID = uiNewMaster;
						_tcscpy(pRoomInfo->szMasterName, pRoomMember->szCharName);

						CPCMain::SendPacket_CHATROOM_SC_BROADCAST_UNITED_MESSAGE(pChatRoomIndun, (UINT8)CHATROOM_UNITED_MSG_CHANGEMASTER, pRoomMember);
						//break;

						CPCMain::SendPacket_CHATROOM_SC_MEMBERLIST(_pPC, pChatRoomIndun, true);
					}
				}
			}
		}

		//SendPacket_CHATROOM_SC_MEMBERLIST(_pPC, pChatRoomIndun);
		//CPacketComposer packet(CHATROOM_SC_MEMBERLIST);
		//if(pRoomMemberList)
		//{
		//	packet << (UINT32)pRoomMemberList->size();
		//	for(STL_RoomMemberList_i it = pRoomMemberList->begin(); it != pRoomMemberList->end(); ++it)
		//	{
		//		ROOM_MEMBER* pRoomMember = (*it).second;
		//		packet.PushBack(pRoomMember, sizeof(ROOM_MEMBER));
		//	}

		//	for(STL_RoomMemberList_i it = pRoomMemberList->begin(); it != pRoomMemberList->end(); ++it)
		//	{
		//		ROOM_MEMBER* pRoomMember = (*it).second;
		//		if(pRoomMember)
		//		{
		//			//if(pRoomMember->uiCharID == _pPC->GetCharID())
		//			//	SENDPACKET2(_pPC, packet);
		//			//else
		//			{
		//				CPC *pTarget = GetPCMgr()->FindByCharID(pRoomMember->uiCharID);
		//				CLTAutoPtr <CPC> apTarget(pTarget);
		//				if(pTarget)
		//					SENDPACKET2(pTarget, packet);
		//			}
		//		}
		//	}
		//}
		// R SV 에 룸 아웃 송신.
		//SendPacket_CHATROOM_GR_OUT(_pPC, pIndun->GetID(), pRoomInfo->iCategory, uiNewMaster);

		// R SV 의 방 정보 갱신.
		SendPacket_CHATROOM_GR_ROOMINFO_UPDATE(pRoomInfo);
	}

	if(_pPC && 0 == iOtherChatRoom)		// 채널로 돌아가게 될것이므로 위치 셋팅. (다른 방으로 갈 경우엔 해당 안됨.)
	{
		CPCMain::SendPacket_CHATROOM_SC_OUT(_pPC, 0);
	}
}

void CPCMain::Proc_CHATROOM_CS_FORCEOUT(CPC *_pPC, UINT32 _iTargetCharID, UINT32 uiID, UINT32 uiRoomNo)
{
	if(!_pPC)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_FORCEOUT() -- if(!_pPC)\n");
		SC_ERROR(szError);
		return;
	}

	// 2008.03.17 hoony0109 자신이 인던서버나 PVP서버에 있는지 검사
	if( PEERTYPE_SERVER_IDS != g_iServerType)
	{
		// GLOBAL_STRING_ID 
		SendPacket_CHATROOM_SC_FORCEOUT(_pPC, DEFAULT_ERROR_ID); // 요청자에게 송신
		return;
	}

	CIndun* pIndun = GetIndunMgr()->Find(uiID);
	if(!pIndun || INDUN_TYPE_CHATROOM != pIndun->GetType()) // 기존인던을 못찾은 경우
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_FORCEOUT -- if(!pIndun) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiID = %u, wServerID = %d \n", uiID, g_ServerID);
		SC_ERROR(szError);

		SendPacket_CHATROOM_SC_FORCEOUT(_pPC, DEFAULT_ERROR_ID);
		return;
	}

	//// 상태 검사(Act)
	//if(!_pPC->CheckDoing(DOING_PLAY | DOING_CUTIN))
	//{
	//	char szError[512] = {0,};
	//	sprintf(szError, "Proc_CHATROOM_CS_FORCEOUT() -- if(!_pActPC->CheckDoing(DOING_PLAY | DOING_CUTIN))\n");
	//	SC_ERROR(szError);
	//	sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", _pPC->GetName(), _pPC->GetCharID(), _pPC->GetDoing());
	//	SC_ERROR(szError);

	//	SendPacket_CHATROOM_SC_FORCEOUT(_pPC, DEFAULT_ERROR_ID);
	//	return;
	//}

	//// 블록중인지 검사
	//if(_pPC->IsBlock())
	//{
	//	char szError[512] = {0,};
	//	sprintf(szError, "Proc_CHATROOM_CS_FORCEOUT() -- if(_pActPC->IsBlock())\n");
	//	SC_ERROR(szError);
	//	sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", _pPC->GetName(), _pPC->GetCharID(), _pPC->IsBlock());
	//	SC_ERROR(szError);

	//	SendPacket_CHATROOM_SC_FORCEOUT(_pPC, DEFAULT_ERROR_ID);
	//	return;
	//}

	CChatRoomIndun *pChatRoomIndun = NULL;
#ifdef __TEST_CASTING
	pChatRoomIndun = dynamic_cast<CChatRoomIndun*>(pIndun);
#else
	pChatRoomIndun = static_cast<CChatRoomIndun*>(pIndun);
#endif
	ROOM_MEMBER *pRoomMember = NULL;
	if(pChatRoomIndun)
	{
		if(!pChatRoomIndun->FindRoomMember(_pPC->GetCharID()))		// 룸 멤버가 아님.. 해킹??
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_CHATROOM_CS_FORCEOUT() -- if(!pChatRoomIndun->FindRoomMember(_pPC->GetCharID())) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiIndunID = %u \n", _pPC->GetName(), _pPC->GetCharID(), _pPC->GetIndunID());
			SC_ERROR(szError);
			return;
		}
		pRoomMember = pChatRoomIndun->FindRoomMember(_iTargetCharID);		// 룸 멤버가 아님.. 해킹??
		if(!pRoomMember)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_CHATROOM_CS_FORCEOUT() -- if(!pChatRoomIndun->FindRoomMember(_iTargetCharID)) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiIndunID = %u \n", _pPC->GetName(), _pPC->GetCharID(), _pPC->GetIndunID());
			SC_ERROR(szError);
			return;
		}
	}

	if(!pChatRoomIndun->IsSame_MasterCharID(_pPC->GetCharID()) || _pPC->GetCharID() == _iTargetCharID)		// 방장이 맞는지, 자기자신과 비교 확인.
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_FORCEOUT -- if(!pChatRoomIndun->IsSame_MasterCharID(_pPC->GetCharID())) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiID = %u, wServerID = %d \n", uiID, g_ServerID);
		SC_ERROR(szError);

		SendPacket_CHATROOM_SC_FORCEOUT(_pPC, DEFAULT_ERROR_ID);
		return;
	}

	CPC *pTargetPC = GetPCMgr()->FindByCharID(_iTargetCharID);
	CLTAutoPtr<CPC> apTargetPC(pTargetPC);
	if(!pTargetPC)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_FORCEOUT -- if(!pTargetPC) \n");
		SC_ERROR(szError);

		SendPacket_CHATROOM_SC_FORCEOUT(_pPC, DEFAULT_ERROR_ID);
		return;
	}

	// 강퇴 대상자 상태 검사...
	if(!pTargetPC->CheckDoing(DOING_PLAY) || pTargetPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_FORCEOUT -- if(!pTargetPC->CheckDoing(DOING_PLAY)) \n");
		SC_ERROR(szError);

		SendPacket_CHATROOM_SC_FORCEOUT(_pPC, DEFAULT_ERROR_ID_TARGET);
		return;
	}

	ROOM_MEMBER TempRoomMember;
	memcpy(&TempRoomMember, pRoomMember, sizeof(ROOM_MEMBER));
	if(pChatRoomIndun->AddBanMember(_iTargetCharID))
	{
		if(pChatRoomIndun->DeleteRoomMember(_iTargetCharID))
		{
			CPacketComposer packet(CHATROOM_SC_BROADCAST_UNITED_MESSAGE);
			packet.PushBack((UINT8)CHATROOM_UNITED_MSG_FORCEOUT);
			packet.PushBack(pRoomMember, sizeof(ROOM_MEMBER));
			SENDPACKET2(pTargetPC, packet);
			SendPacket_CHATROOM_SC_BROADCAST_UNITED_MESSAGE(pChatRoomIndun, (UINT8)CHATROOM_UNITED_MSG_FORCEOUT, &TempRoomMember);

			// 성공
			SendPacket_CHATROOM_SC_FORCEOUT(_pPC, (GLOBAL_STRING_ID)0);
			SendPacket_CHATROOM_SC_FORCEOUT(pTargetPC, (GLOBAL_STRING_ID)0, 1); //강퇴시 팝업 추가로 변경. SendPacket_CHATROOM_SC_OUT(pTargetPC, 0);

			//// 멤버 목록 Refresh
			//STL_RoomMemberList *pRoomMemberList;
			//pRoomMemberList = pChatRoomIndun->GetSTLRoomMember();

			//SendPacket_CHATROOM_SC_MEMBERLIST(_pPC, pChatRoomIndun);
			//CPacketComposer packet(CHATROOM_SC_MEMBERLIST);	// 현재 멤버 리스트 전송
			//if(pRoomMemberList)
			//{
			//	packet << (UINT32)pRoomMemberList->size();
			//	for(STL_RoomMemberList_i it = pRoomMemberList->begin(); it != pRoomMemberList->end(); ++it)
			//	{
			//		ROOM_MEMBER* pRoomMember = (*it).second;
			//		if(pRoomMember)
			//			packet.PushBack(pRoomMember, sizeof(ROOM_MEMBER));
			//	}
			//	
			//	for(STL_RoomMemberList_i it = pRoomMemberList->begin(); it != pRoomMemberList->end(); ++it)
			//	{
			//		ROOM_MEMBER* pRoomMember = (*it).second;
			//		if(pRoomMember)
			//		{
			//			if(pRoomMember->uiCharID == _pPC->GetCharID())
			//				SENDPACKET2(_pPC, packet);
			//			else
			//			{
			//				CPC *pTarget = GetPCMgr()->FindByCharID(pRoomMember->uiCharID);
			//				CLTAutoPtr <CPC> apTarget(pTarget);
			//				if(pTarget)
			//					SENDPACKET2(pTarget, packet);
			//			}
			//		}
			//	}
			//}

			// 성공...ChatRoom Sv 에 강제퇴장 요청.
			//SendPacket_CHATROOM_GR_FORCEOUT(_pPC, pChatRoomIndun->GetChatRoomInfo()->iCategory, uiID, _iTargetCharID);
			CPCMain::SendPacket_CHATROOM_GR_ROOMINFO_UPDATE(pChatRoomIndun->GetChatRoomInfo());
			return;
		}
	}

	// 실패
	char szError[512] = {0,};
	sprintf(szError, "Proc_CHATROOM_CS_FORCEOUT -- if(!pChatRoomIndun->AddBanMember(_iTargetCharID)) || if(!pChatRoomIndun->DeleteRoomMember(_iTargetCharID)) \n");
	SC_ERROR(szError);
	sprintf(szError, "    uiID = %u, wServerID = %d \n", uiID, g_ServerID);
	SC_ERROR(szError);

	SendPacket_CHATROOM_SC_FORCEOUT(_pPC, DEFAULT_ERROR_ID);
}

void CPCMain::Proc_CHATROOM_CS_CHANGEMASTER(CPC *_pPC, INT32 _iTargetCharID, UINT32 uiID, UINT32 uiRoomNo)
{
	if(!_pPC)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_CHANGEMASTER() -- if(!_pPC)\n");
		SC_ERROR(szError);
		return;
	}

	// 2008.03.26 hoony0109 자신이 인던서버에 있는지 검사
	if( PEERTYPE_SERVER_IDS != g_iServerType)
	{
		// GLOBAL_STRING_ID 
		SendPacket_CHATROOM_SC_CHANGEMASTER(_pPC, DEFAULT_ERROR_ID);
		return;
	}

	CIndun* pIndun = GetIndunMgr()->Find(uiID);
	if(!pIndun || INDUN_TYPE_CHATROOM != pIndun->GetType()) // 기존인던을 못찾은 경우
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_CHANGEMASTER -- if(!pIndun) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiID = %u, wServerID = %d \n", uiID, g_ServerID);
		SC_ERROR(szError);

		SendPacket_CHATROOM_SC_CHANGEMASTER(_pPC, DEFAULT_ERROR_ID);
		return;
	}

	ROOM_MEMBER *pRoomMember = NULL;
	CChatRoomIndun *pChatRoomIndun = NULL;
#ifdef __TEST_CASTING
	pChatRoomIndun = dynamic_cast<CChatRoomIndun*>(pIndun);
#else
	pChatRoomIndun = static_cast<CChatRoomIndun*>(pIndun);
#endif
	if(pChatRoomIndun)
	{
		if(!pChatRoomIndun->FindRoomMember(_pPC->GetCharID()))		// 룸 멤버가 아님.. 해킹??
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_CHATROOM_CS_CHANGEMASTER() -- if(!pChatRoomIndun->FindRoomMember(_pPC->GetCharID())) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiIndunID = %u \n", _pPC->GetName(), _pPC->GetCharID(), _pPC->GetIndunID());
			SC_ERROR(szError);
			return;
		}
		pRoomMember = pChatRoomIndun->FindRoomMember(_iTargetCharID);		// 룸 멤버가 아님.. 해킹??
		if(!pRoomMember)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_CHATROOM_CS_CHANGEMASTER() -- if(!pChatRoomIndun->FindRoomMember(_iTargetCharID)) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiPVPIndunID = %u \n", _pPC->GetName(), _pPC->GetCharID(), _pPC->GetIndunID());
			SC_ERROR(szError);
			return;
		}
	}

	if(pChatRoomIndun->ChangeMaster(_pPC->GetCharID(), _iTargetCharID))
	{
		// BroadCast
		/*CPC *pTargetPC = GetPCMgr()->FindByCharID(_iTargetCharID);
		CLTAutoPtr<CPC> apTargetPC(pTargetPC);
		assert(pTargetPC);*/

		CHATROOM_INFO *pRoomInfo = pChatRoomIndun->GetChatRoomInfo();
		if(pRoomInfo)
		{
			pRoomInfo->iMasterCharID = pRoomMember->uiCharID/*_iTargetCharID*/;
			_tcscpy(pRoomInfo->szMasterName, pRoomMember->szCharName/*pTargetPC->GetName()*/);
		}

		// 성공
		SendPacket_CHATROOM_SC_CHANGEMASTER(_pPC, (GLOBAL_STRING_ID)0);

		SendPacket_CHATROOM_SC_BROADCAST_UNITED_MESSAGE(pChatRoomIndun, (UINT8)CHATROOM_UNITED_MSG_CHANGEMASTER, pRoomMember);

		CPCMain::SendPacket_CHATROOM_SC_MEMBERLIST(_pPC, pChatRoomIndun, true);

		//// 멤버 목록 Refresh
		//STL_RoomMemberList *pRoomMemberList;
		//pRoomMemberList = pChatRoomIndun->GetSTLRoomMember();

		//// 현재 멤버 리스트 전송 => 필요??
		//SendPacket_CHATROOM_SC_MEMBERLIST(_pPC, pChatRoomIndun);
		/*CPacketComposer packet(CHATROOM_SC_MEMBERLIST);
		if(pRoomMemberList)
		{
			packet << (UINT32)pRoomMemberList->size();
			for(STL_RoomMemberList_i it = pRoomMemberList->begin(); it != pRoomMemberList->end(); ++it)
			{
				ROOM_MEMBER* pRoomMember = (*it).second;
				if(pRoomMember)
					packet.PushBack(pRoomMember, sizeof(ROOM_MEMBER));
			}

			for(STL_RoomMemberList_i it = pRoomMemberList->begin(); it != pRoomMemberList->end(); ++it)
			{
				ROOM_MEMBER* pRoomMember = (*it).second;
				if(pRoomMember)
				{
					if(pRoomMember->uiCharID == _pPC->GetCharID())
						SENDPACKET2(_pPC, packet);
					else
					{
						CPC *pTarget = GetPCMgr()->FindByCharID(pRoomMember->uiCharID);
						CLTAutoPtr <CPC> apTarget(pTarget);
						if(pTarget)
							SENDPACKET2(pTarget, packet);
					}
				}
			}
		}*/
	}
	else
	{
		// 실패
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_CHANGEMASTER -- if(!pChatRoomIndun->ChangeMaster(_pPC->GetCharID(), _iTargetCharID)) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiID = %u, wServerID = %d \n", uiID, g_ServerID);
		SC_ERROR(szError);
		SendPacket_CHATROOM_SC_CHANGEMASTER(_pPC, DEFAULT_ERROR_ID);
		return;
	}

	// ChatRoom Sv 에 대화방 정보 중 방장 수정 요청.
	//SendPacket_CHATROOM_GR_CHANGEMASTER(uiID, _iTargetCharID, pChatRoomIndun->GetChatRoomInfo());
	CPCMain::SendPacket_CHATROOM_GR_ROOMINFO_UPDATE(pChatRoomIndun->GetChatRoomInfo());
}

void CPCMain::Proc_CHATROOM_CS_ADVERT(CPC *_pPC, UINT32 _uiRoomID, TRASH_ITEM *_pTrashItem, TCHAR *_pAdvertMessage)
{
	if(!_pPC || !_pAdvertMessage || !_pTrashItem)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_ADVERT() -- if(!_pPC || !_pAdvertMessage) \n");
		SC_ERROR(szError);
		if(_pPC) SendPacket_CHATROOM_SC_ADVERT(_pPC, DEFAULT_ERROR_ID);
		return;
	}

	// 2008.03.26 hoony0109 자신이 인던서버에 있는지 검사
	if( PEERTYPE_SERVER_IDS != g_iServerType)
	{
		// GLOBAL_STRING_ID 
		SendPacket_CHATROOM_SC_ADVERT(_pPC, DEFAULT_ERROR_ID); // 요청자에게 송신
		return;
	}

	CIndun* pIndun = GetIndunMgr()->Find(_uiRoomID);
	if(!pIndun || INDUN_TYPE_CHATROOM != pIndun->GetType()) // 기존인던을 못찾은 경우
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_ADVERT() -- if(!pIndun) \n");
		SC_ERROR(szError);
		sprintf(szError, "    uiRoomID = %u, wServerID = %d \n", _uiRoomID, g_ServerID);
		SC_ERROR(szError);

		SendPacket_CHATROOM_SC_ADVERT(_pPC, DEFAULT_ERROR_ID);
		return;
	}

	CChatRoomIndun *pChatRoomIndun = NULL;
#ifdef __TEST_CASTING
	pChatRoomIndun = dynamic_cast<CChatRoomIndun*>(pIndun);
#else
	pChatRoomIndun = static_cast<CChatRoomIndun*>(pIndun);
#endif
	if(pChatRoomIndun)
	{
		if(!pChatRoomIndun->FindRoomMember(_pPC->GetCharID()))		// 룸 멤버가 아님.. 해킹??
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_CHATROOM_CS_ADVERT() -- if(!pChatRoomIndun->FindRoomMember(_pPC->GetCharID())) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiIndunID = %u \n", _pPC->GetName(), _pPC->GetCharID(), _pPC->GetIndunID());
			SC_ERROR(szError);
			return;
		}
	}

	// 상태 검사(Act)
	if(!_pPC->CheckDoing(DOING_PLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_ADVERT() -- if(!_pActPC->CheckDoing(DOING_PLAY | DOING_CUTIN))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", _pPC->GetName(), _pPC->GetCharID(), _pPC->GetDoing());
		SC_ERROR(szError);

		SendPacket_CHATROOM_SC_ADVERT(_pPC, DEFAULT_ERROR_ID);
		return;
	}

	// 블록중인지 검사
	if(_pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_ADVERT() -- if(_pActPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", _pPC->GetName(), _pPC->GetCharID(), _pPC->IsBlock());
		SC_ERROR(szError);

		SendPacket_CHATROOM_SC_ADVERT(_pPC, DEFAULT_ERROR_ID);
		return;
	}

	if(_tcslen(_pAdvertMessage) < MIN_LEN_ROOOMTITLE)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_ADVERT() -- if(_tcslen(_pAdvertMessage) < MIN_LEN_ROOOMTITLE) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", _pPC->GetName(), _pPC->GetCharID());
		SC_ERROR(szError);

		// 5008102 : 광고 메시지는 한글자 이상 적어야 합니다.
		SendPacket_CHATROOM_SC_ADVERT(_pPC, 5008102);
		return;
	}

	//{
	//	// 광고티켓이 있는지만 확인. 소모는 방 생성 완료 후 클라이언트에 통보 직전에...
	//	// 소모아이템검사
	//	CONTAINER_ITEM stSrcItem = {CONTAINER_TYPE_INVALID,0,0,};
	//	_pPC->MakeContainerItem(_pTrashItem->iContainerSlot.ContainerType, _pTrashItem->iContainerSlot.SlotIndex, &stSrcItem);

	//	if(_pTrashItem->iCount < 1 ||
	//		stSrcItem.Item.iStackCount < 1 || 
	//		stSrcItem.Item.iItemNo == 0 || 
	//		stSrcItem.Item.iItemID != (ITEMID)GET_GLOBAL_VALUE(LOGIC_VALUE_CHATROOM_ADVERT_ITEM))
	//	{
	//		// [광고 티켓]캐시아이템이 없으면
	//		char szError[512] = {0,};
	//		sprintf(szError, "Proc_CHATROOM_CS_ADVERT() -- if(_pTrashItem->iCount < 1 || ...... ) \n");
	//		SC_ERROR(szError);
	//		sprintf(szError, "    CharName = %s[%d]\n", _pPC->GetName(), _pPC->GetCharID());
	//		SC_ERROR(szError);

	//		// 5008103 : 광고를 하기 위해서는 패션 샾의 [광고 티켓]이 필요 합니다.
	//		SendPacket_CHATROOM_SC_ADVERT(_pPC, 5008103);
	//		return;
	//	}
	//}

	// 아이템 소모 및 광고 BroadCast.
	{
		// 광고티켓이 있는지 확인. // 소모아이템검사
		CONTAINER_ITEM stSrcItem = {CONTAINER_TYPE_INVALID,0,0,};
		_pPC->MakeContainerItem(_pTrashItem->iContainerSlot.ContainerType, _pTrashItem->iContainerSlot.SlotIndex, &stSrcItem);

		if(_pTrashItem->iCount < 1 ||
			stSrcItem.Item.iStackCount < 1 || 
			stSrcItem.Item.iItemNo == 0 || 
			stSrcItem.Item.iItemID != (ITEMID)GET_GLOBAL_VALUE(LOGIC_VALUE_CHATROOM_ADVERT_ITEM))
		{
			// [광고 티켓]캐시아이템이 없으면
			char szError[512] = {0,};
			sprintf(szError, "Proc_CHATROOM_CS_ADVERT() -- if(_pTrashItem.iCount < 1 || ...... ) >= 2) \n");
			SC_ERROR(szError);
			sprintf(szError, "    ID = %u, ErrorID = 5008103 \n", _pPC->GetID());
			SC_ERROR(szError);

			// 5008103 : 광고를 하기 위해서는 패션 샾의 [광고 티켓]이 필요 합니다.
			CPCMain::SendPacket_CHATROOM_SC_ADVERT(_pPC, 5008103);
			return;
		}

		// 광고 메세지 BroadCast.
		bool Error = CPCMain::SendMsg(_pPC,SCOPE_CHATROOM_ADVERT,_pAdvertMessage,NULL,pChatRoomIndun->GetChatRoomInfo());
		//CPCMain::UseChatItem(pActPC, stChatRoomInfo.UsingItemPos, stChatRoomInfo.iUsingItemNo, SCOPE_CHATROOM_ADVERT, szMsg, &stChatRoomInfo);

		if( !Error )
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_CHATROOM_CS_ADVERT() -- ErrNoError == (Error = CPCMain::SendMsg()) \n");
			SC_ERROR(szError);
			sprintf(szError, "    ActName = %s[%d], ItemID = %d \n", _pPC->GetName(), _pPC->GetCharID(), stSrcItem.Item.iItemID);
			SC_ERROR(szError);

			CPCMain::SendPacket_CHATROOM_SC_ADVERT(_pPC, DEFAULT_ERROR_ID);
			return;
		}

		// 아이템 소비.
		DBPCItem stDBPCDelItem = {0,};
		// 삭제될 아이템 정보 추출
		if(0 >= _pPC->MakeContainerSlotItemForTrash(1, _pTrashItem, &stDBPCDelItem))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_CHATROOM_CS_ADVERT() -- if(_pPC->MakeContainerSlotItemForTrash() <= 0) \n");
			SC_ERROR(szError);
			sprintf(szError, "    ActName = %s[%d], ItemID = %d \n", _pPC->GetName(), _pPC->GetCharID(), stSrcItem.Item.iItemID);
			SC_ERROR(szError);

			CPCMain::SendPacket_CHATROOM_SC_ADVERT(_pPC, DEFAULT_ERROR_ID);
			return;
		}

		CItemInfo *pConsumeItemInfo = GetItemInfoManager()->GetInfo(stDBPCDelItem.ItemData.iItemID);
		if(!pConsumeItemInfo)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_CHATROOM_CS_ADVERT() -- if(!pConsumeItemInfo) \n");
			SC_ERROR(szError);
			sprintf(szError, "    ActName = %s[%d], ItemID = %d \n", _pPC->GetName(), _pPC->GetCharID(), stSrcItem.Item.iItemID);
			SC_ERROR(szError);

			CPCMain::SendPacket_CHATROOM_SC_ADVERT(_pPC, DEFAULT_ERROR_ID);
			return;
		}

		//if(_pPC->TrashItem(_pTrashItem->iContainerSlot.ContainerType, _pTrashItem->iContainerSlot.SlotIndex, _pTrashItem->iCount))
		// 삭제작업
		int iLogType = COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM;
		if(pConsumeItemInfo->m_bCash) iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE;
		if(CPCMain::TrashItem(_pPC, pConsumeItemInfo, _pTrashItem, iLogType, true))
		{
			//// 캐쉬아이템 파괴 가능하도록 설정 2007/01/16
			//if(pConsumeItemInfo->m_bCash) 
			//	CPCMain::Logging_CashItem(_pPC, &stDBPCDelItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE, _pTrashItem->iCount, 0,0, NULL);	
			//else if(pConsumeItemInfo->m_bLog) // 일반아이템인 경우는 로그를 기록 해야 하는 경우만 true 로 넘어옴
			//	CPCMain::Logging_Item(_pPC, &stDBPCDelItem.ItemData, COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM, _pTrashItem->iCount, NULL);
			CPCMain::SendPacket_CHATROOM_SC_ADVERT(_pPC, (GLOBAL_STRING_ID)0);
			// 삭제 아이템 리스트를 송신. ITEM_SC_TRASH 사용
			CPCMain::SendPacket_TRASH(_pPC, (UINT8)1, _pTrashItem);
		}
		else
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_CHATROOM_CS_ADVERT() -- if(!pActPC->TrashItem()) \n");
			SC_ERROR(szError);
			sprintf(szError, "    ActName = %s[%d], ItemID = %d \n", _pPC->GetName(), _pPC->GetCharID(), stSrcItem.Item.iItemID);
			SC_ERROR(szError);

			CPCMain::SendPacket_CHATROOM_SC_ADVERT(_pPC, DEFAULT_ERROR_ID);
			return;
		}
	}

//	SendPacket_CHATROOM_GM_ADVERT(_pPC, g_WorldID, g_ServerID, _pTrashItem, _pAdvertMessage); // MS에 송신
}

void CPCMain::Proc_CHATROOM_CS_INVITE_REQ(CPC *_pPC, /*UINT32 _uiRcvCharID, */TCHAR *_pRcvCharName, CHATROOM_INFO *pChatRoomInfo)
{
	if(!_pPC || !pChatRoomInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_INVITE_REQ() -- if(!_pPC || !pChatRoomInfo)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", _pPC->GetName(), _pPC->GetCharID(), _pPC->GetDoing());
		SC_ERROR(szError);
		if(_pPC) SendPacket_CHATROOM_SC_INVITE_REQ(_pPC, DEFAULT_ERROR_ID, _pRcvCharName);
		return;
	}

	// 2008.03.17 hoony0109 자신이 인던서버나 PVP서버에 있는지 검사
	if( PEERTYPE_SERVER_PS == g_iServerType )
	{
		// GLOBAL_STRING_ID 51000021 : 격투장에 있는 캐릭터들은 사용할 수 없습니다.
		SendPacket_CHATROOM_SC_INVITE_REQ(_pPC, 51000021, _pRcvCharName); // 요청자에게 송신
		return;
	}
	if( PEERTYPE_SERVER_IDS == g_iServerType && (0 >= pChatRoomInfo->uiID || 0 >= pChatRoomInfo->uiRoomNo))
	{
		// Global String ID: 5008100 - 인스턴스 던전에서는 방을 개설 할 수 없습니다.
		SendPacket_CHATROOM_SC_INVITE_REQ(_pPC, 5008100, _pRcvCharName); // 요청자에게 송신
	}

	// 상태 검사(Act)
	if(!_pPC->CheckDoing(DOING_PLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_INVITE_REQ() -- if(!_pPC->CheckDoing(DOING_PLAY))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", _pPC->GetName(), _pPC->GetCharID(), _pPC->GetDoing());
		SC_ERROR(szError);
		SendPacket_CHATROOM_SC_INVITE_REQ(_pPC, DEFAULT_ERROR_ID, _pRcvCharName);
		return;
	}

	// 블록중인지 검사
	if(_pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_INVITE_REQ() -- if(_pActPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", _pPC->GetName(), _pPC->GetCharID(), _pPC->IsBlock());
		SC_ERROR(szError);
		SendPacket_CHATROOM_SC_INVITE_REQ(_pPC, DEFAULT_ERROR_ID, _pRcvCharName);
		return;
	}

	// 요청자와 대상자가 동일인인지 검사
	if(0 == strcmp(_pPC->GetName(), _pRcvCharName)/* || _pPC->GetCharID() == _uiRcvCharID*/)
	{
		SendPacket_CHATROOM_SC_INVITE_REQ(_pPC, DEFAULT_ERROR_ID, _pRcvCharName); // 요청자에게 송신
		return;
	}

	// 요청자가 방장인 경우 멤버에 있는지 그리고 대화방 최대 인원수 검사
	if(0 < pChatRoomInfo->uiID && 0 < pChatRoomInfo->uiRoomNo)
	{
		CIndun* pIndun = GetIndunMgr()->Find(pChatRoomInfo->uiID);
		if(!pIndun || INDUN_TYPE_CHATROOM != pIndun->GetType()) // 기존인던을 못찾은 경우
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_CHATROOM_CS_INVITE_REQ() -- if(!pIndun) \n");
			SC_ERROR(szError);
			sprintf(szError, "    uiID = %u, wServerID = %d \n", pChatRoomInfo->uiID, g_ServerID);
			SC_ERROR(szError);
			SendPacket_CHATROOM_SC_INVITE_REQ(_pPC, DEFAULT_ERROR_ID, _pRcvCharName);
			return;
		}

		/*INDUNIN *pIndunIn = pIndun->GetIndunIn();
		if(!pIndunIn)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_CHATROOM_CS_INVITE_REQ -- if(!pIndunIn) \n");
			SC_ERROR(szError);
			sprintf(szError, "    uiID = %u, wServerID = %d \n", uiID, g_ServerID);
			SC_ERROR(szError);
			SendPacket_CHATROOM_SC_INVITE_REQ(_pPC, DEFAULT_ERROR_ID, _pRcvCharName);
			return;
		}*/

		CChatRoomIndun *pChatRoomIndun = NULL;
#ifdef __TEST_CASTING
		pChatRoomIndun = dynamic_cast<CChatRoomIndun*>(pIndun);
#else
		pChatRoomIndun = static_cast<CChatRoomIndun*>(pIndun);
#endif
		if(pChatRoomIndun)
		{
			if(pChatRoomIndun->FindRoomMemberByName(_pRcvCharName))		// 룸 멤버에게 초대메세지를 보냄.
			{
				char szError[512] = {0,};
				sprintf(szError, "Proc_CHATROOM_CS_INVITE_REQ() -- if(pChatRoomIndun->FindRoomMemberByName(_pRcvCharName)) \n");
				SC_ERROR(szError);
				sprintf(szError, "    CharName = %s[%d], uiIndunID = %u \n", _pPC->GetName(), _pPC->GetCharID(), _pPC->GetIndunID());
				SC_ERROR(szError);
				// Global String ID: 5008148 – 이미 해당 대화방에 참여 중인 플레이어 입니다.
				SendPacket_CHATROOM_SC_INVITE_REQ(_pPC, 5008148, _pRcvCharName);
				return;
			}

			CHATROOM_INFO *pInfo = pChatRoomIndun->GetChatRoomInfo();
			if(pInfo)
			{
				if(pChatRoomIndun->GetMemberCount() + pIndun->GetReserveMemberCnt() >= pInfo->iLimitNum)
				{
					char szError[512] = {0,};
					sprintf(szError, "Proc_CHATROOM_CS_INVITE_REQ() -- if(pInfo->iCurrentNum >= pInfo->iLimitNum) \n");
					SC_ERROR(szError);
					sprintf(szError, "    CharName = %s[%d], uiIndunID = %u \n", _pPC->GetName(), _pPC->GetCharID(), _pPC->GetIndunID());
					SC_ERROR(szError);
					// Global String ID: 5008105 - 대화방의 허용인원이 모두 찼습니다.
					SendPacket_CHATROOM_SC_INVITE_REQ(_pPC, 5008105, _pRcvCharName);
					return;
				}

				SendPacket_CHATROOM_GM_INVITE_REQ(_pPC, g_WorldID, g_ServerID, /*_uiRcvCharID, */_pRcvCharName, pInfo); // MS에 송신
			}
		}
	}
	else // 1:1 대화 초대
	{
		if(2 >= _tcslen(pChatRoomInfo->szTitle) || MAX_CHATROOM_AGE <= pChatRoomInfo->iAge || MAX_CHATROOM_CATEGORY <= pChatRoomInfo->iCategory || CHATROOM_MAX_MEMBER_IN_ROOM < pChatRoomInfo->iLimitNum || MAX_CHATROOM_SEX < pChatRoomInfo->iSex) // 데이터 유효성 검사.
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_CHATROOM_CS_INVITE_REQ() -- if(2 >= _tcslen(pChatRoomInfo->szTitle)...) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiIndunID = %u \n", _pPC->GetName(), _pPC->GetCharID(), _pPC->GetIndunID());
			SC_ERROR(szError);
			SendPacket_CHATROOM_SC_INVITE_REQ(_pPC, DEFAULT_ERROR_ID, _pRcvCharName);
			return;
		}

		// (2008-06-02) - hoony 클라이언트에서만 검사해도 동시 생성의 경우 외엔 겹치지 않을 것으로 예상되어 삭제합니다. - Complain 시 복구될 수 있음.
		//// 다른 개인상점과 다른 대화방과의 거리검사(거리가 너무 가까우면 에러)
		//if(!CPCMain::CheckOtherChatRoomObject(_pPC))
		//{
		//	char szError[512] = {0,};
		//	sprintf(szError, "Proc_CHATROOM_CS_INVITE_REQ() -- if(!CheckOtherChatRoomObject(pActPC)) \n");
		//	SC_ERROR(szError);
		//	sprintf(szError, "    Name = %s[%d] \n", _pPC->GetName(), _pPC->GetCharID());
		//	SC_ERROR(szError);

		//	// 다른 개인 상점과 너무 가까운 곳에는 개설하실 수 없습니다.
		//	SendPacket_CHATROOM_SC_INVITE_REQ(_pPC, 12000008, _pRcvCharName);
		//	return;
		//}

		SendPacket_CHATROOM_GM_INVITE_REQ(_pPC, g_WorldID, g_ServerID, /*_uiRcvCharID, */_pRcvCharName, pChatRoomInfo); // MS에 송신
	}
}

void CPCMain::Proc_CHATROOM_CS_INVITE_ANS(CPC *_pPC, TCHAR* pActorName, UINT8 iAllowed, CHATROOM_INFO* pChatRoomInfo)
{
	if(!_pPC)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_INVITE_ANS() -- if(!_pPC) \n");
		SC_ERROR(szError);
		return;
	}

	//// 상태 검사(Act)
	//if(!_pPC->CheckDoing(DOING_PLAY))
	//{
	//	char szError[512] = {0,};
	//	sprintf(szError, "Proc_CHATROOM_CS_INVITE_ANS() -- if(!_pPC->CheckDoing(DOING_PLAY))\n");
	//	SC_ERROR(szError);
	//	sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", _pPC->GetName(), _pPC->GetCharID(), _pPC->GetDoing());
	//	SC_ERROR(szError);
	//	SendPacket_CHATROOM_GM_INVITE_ANS(_pPC->GetID(), g_WorldID, g_ServerID, DEFAULT_ERROR_ID_TARGET, _pPC->GetName(), 0, pActorName, pChatRoomInfo);
	//	if(0 !=iAllowed)
	//	{
	//		CPacketComposer packet(CHATROOM_SC_INVITE_ANS);
	//		packet.PushBack(_pPC->GetGUID());
	//		packet.PushBack(pActorName, LEN_NAME+1);
	//		packet.PushBack(DEFAULT_ERROR_ID);
	//		SENDPACKET2(_pPC, packet);
	//	}
	//	return;
	//}

	// 블록중인지 검사
	if(_pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_INVITE_ANS() -- if(_pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", _pPC->GetName(), _pPC->GetCharID(), _pPC->IsBlock());
		SC_ERROR(szError);
		SendPacket_CHATROOM_GM_INVITE_ANS(_pPC->GetID(), g_WorldID, g_ServerID, DEFAULT_ERROR_ID_TARGET, _pPC->GetName(), 0, pActorName, pChatRoomInfo);

		_pPC->SetDoing(DOING_PLAY);
		if(0 !=iAllowed)
		{
			CPacketComposer packet(CHATROOM_SC_INVITE_ANS);
			packet.PushBack(_pPC->GetGUID());
			packet.PushBack(pActorName, LEN_NAME+1);
			packet.PushBack(DEFAULT_ERROR_ID);
			SENDPACKET2(_pPC, packet);
		}
		return;
	}

	// 죽었는지 검사
	if(_pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_INVITE_ANS() -- if(_pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", _pPC->GetName(), _pPC->GetCharID());
		SC_ERROR(szError);
		SendPacket_CHATROOM_GM_INVITE_ANS(_pPC->GetID(), g_WorldID, g_ServerID, DEFAULT_ERROR_ID_TARGET, _pPC->GetName(), 0, pActorName, pChatRoomInfo);

		_pPC->SetDoing(DOING_PLAY);
		if(0 !=iAllowed)
		{
			CPacketComposer packet(CHATROOM_SC_INVITE_ANS);
			packet.PushBack(_pPC->GetGUID());
			packet.PushBack(pActorName, LEN_NAME+1);
			packet.PushBack(DEFAULT_ERROR_ID);
			SENDPACKET2(_pPC, packet);
		}
		return;
	}

	// 전투중인지 검사(전투중에는 인던입장불가)
	if(_pPC->IsSetCounter(MASK(BATTLE))) 
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_INVITE_ANS() -- if(_pActPC->IsSetCounter(MASK(BATTLE))) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", _pPC->GetName(), _pPC->GetCharID());
		SC_ERROR(szError);
		SendPacket_CHATROOM_GM_INVITE_ANS(_pPC->GetID(), g_WorldID, g_ServerID, DEFAULT_ERROR_ID_TARGET, _pPC->GetName(), 0, pActorName, pChatRoomInfo);

		_pPC->SetDoing(DOING_PLAY);
		if(0 !=iAllowed)
		{
			CPacketComposer packet(CHATROOM_SC_INVITE_ANS);
			packet.PushBack(_pPC->GetGUID());
			packet.PushBack(pActorName, LEN_NAME+1);
			packet.PushBack(DEFAULT_ERROR_ID);
			SENDPACKET2(_pPC, packet);
		}
		return;
	}

	if(0 == iAllowed)
		_pPC->SetDoing(DOING_PLAY);
	SendPacket_CHATROOM_GM_INVITE_ANS(_pPC->GetID(), g_WorldID, g_ServerID, 0, _pPC->GetName(), iAllowed, pActorName, pChatRoomInfo);
}

void CPCMain::Proc_CHATROOM_CS_OTHERPC_INFO(CPC *_pPC, TCHAR *_pCharName)
{
	if(!_pPC || !_pCharName)
	{
		if(_pPC)
		{
			CPacketComposer packet(CHATROOM_SC_OTHERPC_INFO);
			packet << _pPC->GetGUID();
			packet << (GLOBAL_STRING_ID)DEFAULT_ERROR_ID;
			packet << (UINT8)0;								// 0: 정상, 1: 자신이 스타일 비공개, 2: 대상이 스타일 비공개
			SENDPACKET2(_pPC, packet);
			return;
		}
	}

	// 2008.03.17 hoony0109 자신이 PVP서버에 있는지 검사
	if( PEERTYPE_SERVER_PS == g_iServerType )
	{
		CPacketComposer packet(CHATROOM_SC_OTHERPC_INFO);
		packet << _pPC->GetGUID();
		packet << (GLOBAL_STRING_ID)51000021;			// GLOBAL_STRING_ID 51000021 : 격투장에 있는 캐릭터들은 사용할 수 없습니다.
		packet << (UINT8)0;								// 0: 정상, 1: 자신이 스타일 비공개, 2: 대상이 스타일 비공개
		SENDPACKET2(_pPC, packet);
		return;
	}

	//// 상태 검사(Act)
	//if(!_pPC->CheckDoing(DOING_PLAY))
	//{
	//	char szError[512] = {0,};
	//	sprintf(szError, "Proc_CHATROOM_CS_OTHERPC_INFO() -- if(!_pPC->CheckDoing(DOING_PLAY | DOING_CUTIN))\n");
	//	SC_ERROR(szError);
	//	sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", _pPC->GetName(), _pPC->GetCharID(), _pPC->GetDoing());
	//	SC_ERROR(szError);

	//	CPacketComposer packet(CHATROOM_SC_OTHERPC_INFO);
	//	packet << _pPC->GetGUID();
	//	packet << (GLOBAL_STRING_ID)DEFAULT_ERROR_ID;
	//	packet << (UINT8)0;								// 0: 정상, 1: 자신이 스타일 비공개, 2: 대상이 스타일 비공개
	//	SENDPACKET2(_pPC, packet);
	//	return;
	//}

	// 블록중인지 검사
	if(_pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_OTHERPC_INFO() -- if(_pActPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", _pPC->GetName(), _pPC->GetCharID(), _pPC->IsBlock());
		SC_ERROR(szError);

		CPacketComposer packet(CHATROOM_SC_OTHERPC_INFO);
		packet << _pPC->GetGUID();
		packet << (GLOBAL_STRING_ID)DEFAULT_ERROR_ID;
		packet << (UINT8)0;								// 0: 정상, 1: 자신이 스타일 비공개, 2: 대상이 스타일 비공개
		SENDPACKET2(_pPC, packet);
		return;
	}

	// 요청자와 대상자가 동일인인지 검사
	if(0 == strcmp(_pPC->GetName(), _pCharName))
	{
		CPacketComposer packet(CHATROOM_SC_OTHERPC_INFO);
		packet << _pPC->GetGUID();
		packet << (GLOBAL_STRING_ID)DEFAULT_ERROR_ID_TARGET;
		packet << (UINT8)0;								// 0: 정상, 1: 자신이 스타일 비공개, 2: 대상이 스타일 비공개
		SENDPACKET2(_pPC, packet);
		return;
	}

	// 스타일 비공개 설정 여부 확인.
	if(/*_pPC->ActionRestrict_IsAllowed(SSO_REQ_CHATROOM_UNUSED) || */!_pPC->ActionRestrict_IsAllowed(SSO_REQ_CHATROOM_STYLE_SECRET))
	{
		// GLOBAL_STRING_ID  : 상대의 정보를 보시려면 자신의 스타일을 공개해야 합니다.
		CPacketComposer packet(CHATROOM_SC_OTHERPC_INFO);
		packet << _pPC->GetGUID();
		packet << (GLOBAL_STRING_ID)0/*DEFAULT_ERROR_ID*/;
		packet << (UINT8)1;								// 0: 정상, 1: 자신이 스타일 비공개, 2: 대상이 스타일 비공개
		SENDPACKET2(_pPC, packet);
		return;
	}

	// M Sv 를 통해 해당 게임서버에 대상정보 의뢰.
	SendPacket_CHATROOM_GM_OTHERPC_INFO_REQ(_pPC->GetID(), g_WorldID, g_ServerID, _pCharName);
}

void CPCMain::Proc_CHATROOM_CS_SET_MYSTYLE(CPC *_pPC, PCSTATUS_STYLE *_pStyle)
{
	if(!_pPC || !_pStyle)
	{
		// GLOBAL_STRING_ID 
		// if(_pPC)		SendPacket_CHATROOM_CS_SET_MYSTYLE(_pPC, DEFAULT_ERROR_ID); // 요청자에게 송신
		return;
	}
#ifdef __ADD_CHATROOM
	_pPC->SetStyle(_pStyle);

	// DB 저장..
	SendPacket_CHATROOM_SD_SET_PCSTYLE(_pPC, _pStyle);

	// 채팅룸서버에 적용하기 위한 전송.
	SendPacket_CHATROOM_GR_PCINFO_MODIFY(_pPC);

	SendPacket_CHATROOM_SC_GET_MYSTYLE(_pPC, _pStyle);
#endif
}

void CPCMain::Proc_CHATROOM_CS_ROOMLIST(CPC *_pPC, UINT8 iRoomType)
{
	if(!_pPC)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_ROOMLIST() -- if(!_pPC)\n");
		SC_ERROR(szError);
		return;
	}

	//// 상태 검사(Act)
	//if(!_pPC->CheckDoing(DOING_PLAY))
	//{
	//	char szError[512] = {0,};
	//	sprintf(szError, "Proc_CHATROOM_CS_ROOMLIST() -- if(!_pPC->CheckDoing(DOING_PLAY | DOING_CUTIN))\n");
	//	SC_ERROR(szError);
	//	sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", _pPC->GetName(), _pPC->GetCharID(), _pPC->GetDoing());
	//	SC_ERROR(szError);

	//	CPacketComposer packet(CHATROOM_SC_ROOMLIST);
	//	packet << _pPC->GetGUID();
	//	packet << (GLOBAL_STRING_ID)DEFAULT_ERROR_ID;
	//	SENDPACKET2(_pPC, packet);
	//	return;
	//}

	// 블록중인지 검사
	if(_pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_ROOMLIST() -- if(_pActPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", _pPC->GetName(), _pPC->GetCharID(), _pPC->IsBlock());
		SC_ERROR(szError);

		CPacketComposer packet(CHATROOM_SC_ROOMLIST);
		packet << _pPC->GetGUID();
		packet << (GLOBAL_STRING_ID)DEFAULT_ERROR_ID;
		SENDPACKET2(_pPC, packet);
		return;
	}

	if(!g_Connector2RS.IsConnected())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_ROOMLIST() -- if(!g_Connector2RS.IsConnected()) \n");
		SC_ERROR(szError);

		CPacketComposer packet(CHATROOM_SC_ROOMLIST);
		packet << _pPC->GetGUID();
		packet << (GLOBAL_STRING_ID)5008150;
		SENDPACKET2(_pPC, packet);
		return;
	}

	SendPacket_CHATROOM_GR_ROOMLIST(_pPC, g_WorldID, g_ServerID, iRoomType);
}

void CPCMain::Proc_CHATROOM_CS_USERLIST(CPC *_pPC, UINT8 iSex, UINT16 iMinLevel, UINT16 iMaxLevel, PCSTATUS_STYLE *pStyle)
{
	if(!_pPC)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_USERLIST() -- if(!_pPC)\n");
		SC_ERROR(szError);
		return;
	}

	// 레벨 정보 검사..
	if(0 >= iMinLevel)
		iMinLevel = 1;
	if(0 >= iMaxLevel)
		iMaxLevel = 1;
	if(CHAR_LIMIT_LV < iMinLevel)
		iMinLevel = CHAR_LIMIT_LV;
	if(CHAR_LIMIT_LV < iMaxLevel)
		iMaxLevel = CHAR_LIMIT_LV;

	//// 상태 검사(Act)
	//if(!_pPC->CheckDoing(DOING_PLAY))
	//{
	//	char szError[512] = {0,};
	//	sprintf(szError, "Proc_CHATROOM_CS_USERLIST() -- if(!_pPC->CheckDoing(DOING_PLAY | DOING_CUTIN))\n");
	//	SC_ERROR(szError);
	//	sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", _pPC->GetName(), _pPC->GetCharID(), _pPC->GetDoing());
	//	SC_ERROR(szError);

	//	CPacketComposer packet(CHATROOM_SC_USERLIST);
	//	packet << _pPC->GetGUID();
	//	packet << (GLOBAL_STRING_ID)DEFAULT_ERROR_ID;
	//	SENDPACKET2(_pPC, packet);
	//	return;
	//}

	// 블록중인지 검사
	if(_pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_USERLIST() -- if(_pActPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", _pPC->GetName(), _pPC->GetCharID(), _pPC->IsBlock());
		SC_ERROR(szError);

		CPacketComposer packet(CHATROOM_SC_USERLIST);
		packet << _pPC->GetGUID();
		packet << (GLOBAL_STRING_ID)DEFAULT_ERROR_ID;
		SENDPACKET2(_pPC, packet);
		return;
	}

	if(!g_Connector2RS.IsConnected())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_CHATROOM_CS_USERLIST() -- if(!g_Connector2RS.IsConnected()) \n");
		SC_ERROR(szError);

		CPacketComposer packet(CHATROOM_SC_USERLIST);
		packet << _pPC->GetGUID();
		packet << (GLOBAL_STRING_ID)5008150;
		SENDPACKET2(_pPC, packet);
		return;
	}

	SendPacket_CHATROOM_GR_USERLIST(_pPC, g_WorldID, g_ServerID, iSex, iMinLevel, iMaxLevel, pStyle);
}


// 인던 생성 요청
//INDUN_GM_IN = PI_SS_INDUN,
// UINT16			wActPCWorldID;						// 요청자의 월드아이디
// UINT16			wActPCServerID;						// 요청자의 서버아이디
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// CHATROOMIN		stChatRoomInfo;						// 인던생성정보
void CPCMain::SendPacket_CHATROOM_GM_CREATE(CPC* pPC, UINT16 wWorldID, UINT16 wServerID, INDUNIN* pIndunIn, CHATROOM_INFO* pChatRoomInfo, TRASH_ITEM *pConsumeItem, UINT8 iAdvertLen, TCHAR *pAdvert)
{
	CPacketComposer packet(CHATROOM_GM_CREATE);
	packet.PushBack(wWorldID);
	packet.PushBack(wServerID);
	packet.PushBack(pPC->GetID());
	packet.PushBack(pIndunIn, sizeof(INDUNIN));
	packet.PushBack(pChatRoomInfo, sizeof(CHATROOM_INFO));
	if(pConsumeItem && pAdvert)
	{
		packet.PushBack((UINT8)1);
		packet.PushBack(pConsumeItem, sizeof(TRASH_ITEM));
		packet.PushBack(iAdvertLen);
		packet.PushBack(pAdvert, iAdvertLen);
	}
	else
		packet.PushBack((UINT8)0);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 인던 입장 요청
//INDUN_GM_IN = PI_SS_INDUN,
// UINT16			wActPCWorldID;						// 요청자의 월드아이디
// UINT16			wActPCServerID;						// 요청자의 서버아이디
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// CHATROOMIN	stChatRoomInfo;							// 인던입장정보
void CPCMain::SendPacket_CHATROOM_GM_JOIN(INSTANCE_ID ActPCIID, UINT16 wWorldID, UINT16 wServerID, INDUNIN* pIndunIn, CHATROOM_INFO* pChatRoomInfo)
{
	CPacketComposer packet(CHATROOM_GM_JOIN);
	packet.PushBack(wWorldID);
	packet.PushBack(wServerID);
	packet.PushBack(ActPCIID);
	packet.PushBack(pIndunIn, sizeof(INDUNIN));
	packet.PushBack(pChatRoomInfo, sizeof(CHATROOM_INFO));
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

// 인던입장자 예약 결과
//INDUN_GM_RESERVE,
// UINT16			wActPCServerID;						// 요청자의 서버아이디
// INSTANCE_ID		ActPCIID;							// 요청자의 InstanceID
// INDUNIN			stIndunIn;							// 인던입장정보
// GLOBAL_STRING_ID	ErrorID;							// 에러아이디
// CHATROOM_INFO	_pChatRoomInfo						// 대화방 정보
void CPCMain::SendPacket_CHATROOM_GM_RESERVE(UINT16 wActPCServerID, INSTANCE_ID ActPCIID, UINT8 byIsCreate, INDUNIN* pIndunIn, GLOBAL_STRING_ID ErrorID, CHATROOM_INFO* _pChatRoomInfo, TRASH_ITEM *pConsumeItem, UINT8 iAdvertLen, TCHAR *pAdvert)
{
	CPacketComposer packet(CHATROOM_GM_RESERVE);
	packet.PushBack(wActPCServerID);
	packet.PushBack(ActPCIID);
	packet.PushBack(byIsCreate);
	packet.PushBack(pIndunIn, sizeof(INDUNIN));
	packet.PushBack(ErrorID);
	packet.PushBack(_pChatRoomInfo, sizeof(CHATROOM_INFO));
	if(pConsumeItem && pAdvert)
	{
		packet.PushBack((UINT8)1);
		packet.PushBack(pConsumeItem, sizeof(TRASH_ITEM));
		packet.PushBack(iAdvertLen);
		packet.PushBack(pAdvert, iAdvertLen);
	}
	else
		packet.PushBack((UINT8)0);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

void CPCMain::SendPacket_CHATROOM_GM_INVITE_REQ(CPC* pPC, UINT16 wWorldID, UINT16 wServerID, TCHAR* pTargetCharName, CHATROOM_INFO *pRoomInfo)
{
	CPacketComposer packet(CHATROOM_GM_INVITE_REQ);
	packet.PushBack(wWorldID);
	packet.PushBack(wServerID);
	packet.PushBack(pPC->GetID());
	packet.PushBack(pPC->GetName(), LEN_NAME+1);
	packet.PushBack(pTargetCharName, LEN_NAME+1);
	/*if(0 <= uiRoomID)
	{
		packet.PushBack((UINT8)1);
		packet.PushBack(uiRoomID);
		packet.PushBack(uiRoomNo);
		if(pPassword)
		{
			packet.PushBack((UINT8)1);
			packet.PushBack(pPassword, MAX_CHATROOM_PASSWORD_LEN);
		}
	}
	else
		packet.PushBack((UINT8)0);*/
	packet.PushBack(pRoomInfo, sizeof(CHATROOM_INFO));
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

void CPCMain::SendPacket_CHATROOM_GM_INVITE_CHECK(INSTANCE_ID TargetPCIID, UINT16 wWorldID, UINT16 wServerID, GLOBAL_STRING_ID _ErrorID, /*UINT32 _uiTargetCharID, */TCHAR* pTargetCharName, TCHAR* pActorName, CHATROOM_INFO* pRoomInfo)
{
	CPacketComposer packet(CHATROOM_GM_INVITE_CHECK);
	packet.PushBack(wWorldID);
	packet.PushBack(wServerID);
	packet.PushBack(TargetPCIID);
	//packet.PushBack(_uiTargetCharID);
	packet.PushBack(pTargetCharName, LEN_NAME+1);
	packet.PushBack(pActorName, LEN_NAME+1);
	//if(1 == iAllowed)			// 1:1대화 초대이므로 방정보는 LDT 로부터 디폴트 셋팅. (방장은 ActorName)
	//{
	//	CHATROOM_INFO stChatRoomInfo = {0, };
	//	// stChatRoomInfo. ;
	//	packet.PushBack(&stChatRoomInfo, sizeof(CHATROOM_INFO));
	//}
	packet.PushBack(_ErrorID);
	if(pRoomInfo) packet.PushBack(pRoomInfo, sizeof(CHATROOM_INFO));
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

void CPCMain::SendPacket_CHATROOM_GM_INVITE_ANS(INSTANCE_ID TargetPCIID, UINT16 wWorldID, UINT16 wServerID, GLOBAL_STRING_ID _ErrorID, TCHAR* pTargetCharName, UINT8 iAllowed, TCHAR* pActorName, CHATROOM_INFO* pRoomInfo)
{
	CPacketComposer packet(CHATROOM_GM_INVITE_ANS);
	packet.PushBack(wWorldID);
	packet.PushBack(wServerID);
	packet.PushBack(TargetPCIID);
	packet.PushBack(pTargetCharName, LEN_NAME+1);
	packet.PushBack(iAllowed);
	packet.PushBack(pActorName, LEN_NAME+1);
	//if(1 == iAllowed)			// 1:1대화 초대이므로 방정보는 LDT 로부터 디폴트 셋팅. (방장은 ActorName)
	//{
	//	CHATROOM_INFO stChatRoomInfo = {0, };
	//	// stChatRoomInfo. ;
	//	packet.PushBack(&stChatRoomInfo, sizeof(CHATROOM_INFO));
	//}
	packet.PushBack(pRoomInfo, sizeof(CHATROOM_INFO));
	packet.PushBack(_ErrorID);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

void CPCMain::SendPacket_CHATROOM_GM_OTHERPC_INFO_REQ(INSTANCE_ID ActPCIID, UINT16 wWorldID, UINT16 wServerID, TCHAR* pTargetCharName)
{
	CPacketComposer packet(CHATROOM_GM_OTHERPC_INFO_REQ);
	packet.PushBack(wWorldID);
	packet.PushBack(wServerID);
	packet.PushBack(ActPCIID);
	packet.PushBack(pTargetCharName, LEN_NAME+1);
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

void CPCMain::SendPacket_CHATROOM_GM_OTHERPC_INFO_ANS(GLOBAL_STRING_ID _ErrorID, INSTANCE_ID ActPCIID, UINT16 wWorldID, UINT16 wServerID, CPC* pTargetPC)
{
	CPacketComposer packet(CHATROOM_GM_OTHERPC_INFO_ANS);

	if(0 == _ErrorID && pTargetPC)
	{
		CHARACTER_INFO2		charInfo2 = {0,};
		if(!pTargetPC->GetCharInfo2(&charInfo2))
		{
			packet.PushBack(DEFAULT_ERROR_ID);
			packet.PushBack(wWorldID);
			packet.PushBack(wServerID);
			packet.PushBack(ActPCIID);
		}
		else
		{
			packet.PushBack(_ErrorID);
			packet.PushBack(wWorldID);
			packet.PushBack(wServerID);
			packet.PushBack(ActPCIID);

			// 기본정보
			packet.PushBack(pTargetPC->GetGUID());
			packet.PushBack(&charInfo2,sizeof(CHARACTER_INFO2));

			//// Action
			//unsigned int uiSeqIndex = 0;
			//if( pPC )
			//	uiSeqIndex = (unsigned int)pPC->GetCurSeqIndex();

			//packet << pTargetPC->GetCurAction();
			//packet << uiSeqIndex;
			//packet.PushBack(&posInfo,sizeof(LT_POSITION));

			// Item
			CPCMain::MakeFigurePacket(pTargetPC, packet); //packet.PushBack(iTotalSize); packet.PushBack((LPVOID)tFigureItemList,sizeof(FIGURE_ITEM)*iTotalSize);

			//// Effect
			//CPCMain::MakeEffectPacket(pTargetPC, packet); //packet << iTotalResult; (packet.PushBack( &EffectData, sizeof(EFFECT_DATA));)
#ifdef __ADD_CHATROOM
			packet.PushBack(pTargetPC->GetStyle(), sizeof(PCSTATUS_STYLE));
#endif

			// 개인상점을 오픈한 상태이면 상점명을 송신
			//CPCMain::MakeFreeMarketPacket(pTargetPC, packet);
	#ifdef __ADD_GUILD			
			// 길드정보
			//CPCMain::MakeGuildPacket(pTargetPC, packet);
	#endif
	#ifdef __ADD_PVP
			//packet << pPC->GetPVPStat().iLv;
	#endif
		}
	}
	else
	{
		packet.PushBack(_ErrorID);
		packet.PushBack(wWorldID);
		packet.PushBack(wServerID);
		packet.PushBack(ActPCIID);
	}

	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

void CPCMain::SendPacket_CHATROOM_GR_PCINOUT(CPC *pPC, UINT16 wWorldID, UINT16 wServerID, UINT8 uiInOut)
{
	assert(pPC);

//	if(pPC->ActionRestrict_IsAllowed(SSO_REQ_CHATROOM_UNUSED) && !pPC->CheckPermission(CHEAT_CS_COMMAND))
	{
		CHARACTER_BASICINFO charBasicInfo = {0, };
		if(1 == uiInOut)
		{
			GetPCMgr()->MakePCBasicInfo(pPC, charBasicInfo);
		}

		CPacketComposer packet(CHATROOM_GR_PCINOUT);
		packet << pPC->GetCharID();
		packet << uiInOut;
		if(1 == uiInOut)
			packet.PushBack(&charBasicInfo, sizeof(CHARACTER_BASICINFO));

		g_Connector2RS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
	}
}

void CPCMain::SendPacket_CHATROOM_GR_PCINFO_MODIFY(CPC *pPC)
{
	assert(pPC);

	if(!pPC->CheckPermission(CHEAT_CS_COMMAND))
	{
		if(pPC->ActionRestrict_IsAllowed(SSO_REQ_CHATROOM_UNUSED))
		{
			CHARACTER_BASICINFO charBasicInfo;
			GetPCMgr()->MakePCBasicInfo(pPC, charBasicInfo);

			CPacketComposer packet(CHATROOM_GR_PCINFO_MODIFY);
			packet.PushBack(pPC->GetCharID());
			packet.PushBack(&charBasicInfo, sizeof(CHARACTER_BASICINFO));
			g_Connector2RS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
		}
		else
		{
			CPCMain::SendPacket_CHATROOM_GR_PCINOUT(pPC, g_WorldID, g_ServerID, 0);
		}
	}
}

void CPCMain::SendPacket_CHATROOM_GR_RESULT(CPC* pPC, UINT8 byIsCreate, INDUNIN* pIndunIn, CHATROOM_INFO* pChatRoomInfo, TRASH_ITEM *pConsumeItem, UINT8 iAdvertLen, TCHAR* pAdvert)
{
//	ROOM_MEMBER stRoomMember;
//	stRoomMember.uiCharID = pPC->GetCharID();
////	stRoomMember.UserID = pPC->GetUserID();
//	stRoomMember.eClassType = pPC->GetClass();
//	_tcscpy(stRoomMember.szCharName, pPC->GetName());

	/*if(pChatRoomInfo && 1 == byIsCreate)
	{
		if(pChatRoomInfo->iMasterCharID != pPC->GetCharID())
		{
			pChatRoomInfo->iMasterCharID = pPC->GetCharID();
			_tcscpy(pChatRoomInfo->szMasterName, pPC->GetName());
		}
	}*/

	CPacketComposer packet(CHATROOM_GR_RESULT);
	packet.PushBack(pPC->GetID());
	packet.PushBack(byIsCreate);
	//packet.PushBack(&stRoomMember, sizeof(ROOM_MEMBER));
	packet.PushBack(pIndunIn, sizeof(INDUNIN));
	packet.PushBack(pChatRoomInfo, sizeof(CHATROOM_INFO));

	if(pConsumeItem && pAdvert)
	{
		packet.PushBack((UINT8)1);
		packet.PushBack(pConsumeItem, sizeof(TRASH_ITEM));
		packet.PushBack(iAdvertLen);
		packet.PushBack(pAdvert, iAdvertLen);
	}
	else
		packet.PushBack((UINT8)0);
	g_Connector2RS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

//void CPCMain::SendPacket_CHATROOM_GR_CREATE(CPC* pPC, INDUNIN* pIndunIn, CHATROOM_INFO* pChatRoomInfo, TRASH_ITEM *pConsumeItem, TCHAR *pAdvert)
//{
//	CPacketComposer packet(CHATROOM_GR_CREATE);
//	//packet.PushBack(wWorldID);
//	//packet.PushBack(wServerID);
//	packet.PushBack(pPC->GetID());
//	packet.PushBack(pIndunIn, sizeof(INDUNIN));
//	packet.PushBack(pChatRoomInfo, sizeof(CHATROOM_INFO));
//	if(pConsumeItem && pAdvert)
//	{
//		packet.PushBack((UINT8)1);
//		packet.PushBack(pConsumeItem, sizeof(TRASH_ITEM));
//		UINT8 iAdvertLen = _tcslen(pAdvert)+1;
//		packet.PushBack(iAdvertLen);
//		packet.PushBack(pAdvert, iAdvertLen);
//	}
//	else
//		packet.PushBack((UINT8)0);
//	g_Connector2RS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
//}
//
//void CPCMain::SendPacket_CHATROOM_GR_RESERVE(CPC* pPC, UINT16 wWorldID, UINT16 wServerID, CHATROOM_INFO *_pChatRoomInfo)
//{
//	CPacketComposer packet(CHATROOM_GR_RESERVE);
//	//packet.PushBack(wWorldID);
//	//packet.PushBack(wServerID);
//	packet.PushBack(pPC->GetID());
//	//packet.PushBack(pPC->GetCharID());
//	//packet.PushBack(pPC->GetName(), (USHORT)_tcslen(pPC->GetName()));
////	packet.PushBack(_pChatRoomInfo->uiID);
////	packet.PushBack(_pChatRoomInfo->uiRoomNo);
////	if(0 < _tcslen(_pChatRoomInfo->szPassword))
////		packet.PushBack(_pChatRoomInfo->szPassword, (USHORT)_tcslen(_pChatRoomInfo->szPassword));
//	if(_pChatRoomInfo)
//		packet.PushBack(_pChatRoomInfo, sizeof(CHATROOM_INFO));
//	g_Connector2RS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
//}

void CPCMain::SendPacket_CHATROOM_GR_MODIFY(CPC* pPC, UINT16 wWorldID, UINT16 wServerID, CHATROOM_INFO *_pChatRoomInfo)
{
	CPacketComposer packet(CHATROOM_GR_MODIFY);
//	packet.PushBack(wWorldID);
//	packet.PushBack(wServerID);
	packet.PushBack(pPC->GetID());
	packet.PushBack(pPC->GetCharID());
	packet.PushBack(_pChatRoomInfo, sizeof(CHATROOM_INFO));
	g_Connector2RS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

//void CPCMain::SendPacket_CHATROOM_GR_INVITE(CPC* pPC, UINT16 wWorldID, UINT16 wServerID, TCHAR *_pRcvCharName, UINT32 uiID, UINT32 uiRoomNo, TCHAR *_pPassword)
//{
//	CPacketComposer packet(CHATROOM_GR_INVITE);
//	packet.PushBack(wWorldID);
//	packet.PushBack(wServerID);
//	packet.PushBack(pPC->GetID());
//	packet.PushBack(pPC->GetName(), (USHORT)_tcslen(pPC->GetName()));
//	if(_pRcvCharName)
//		packet.PushBack(_pRcvCharName, (USHORT)_tcslen(_pRcvCharName));
//
//	if(0 != uiID)
//	{
//		packet.PushBack(uiID);
//		packet.PushBack(uiRoomNo);
//	}
//	if(_pPassword)
//		packet.PushBack(_pPassword, (USHORT)_tcslen(_pPassword));
//
//	g_Connector2RS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
//}

// ChatRoom Sv 에 대화방 정보 수정 요청.
//void CPCMain::SendPacket_CHATROOM_GR_OUT(CPC *_pPC, UINT32 _uiIndunID, UINT32 iCategory, UINT32 uiNewMaster)
//{
//	// ChatRoom Sv 에 알림. (방장이 나가는 경우 방장 양도 포함.)
//	CPacketComposer packet(CHATROOM_GR_OUT);
//	packet << _pPC->GetCharID();
//	packet << _uiIndunID;
//	packet << iCategory;
//	packet << uiNewMaster;
//	g_Connector2RS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
//}
//
//void CPCMain::SendPacket_CHATROOM_GR_FORCEOUT(CPC *_pPC, UINT8 iCategory, UINT32 iIndunID, UINT32 _iTargetCharID)
//{
//	CPacketComposer packet(CHATROOM_GR_FORCEOUT);
//	packet << iIndunID;
//	packet << iCategory;
//	packet << _pPC->GetCharID();
//	packet << _iTargetCharID;
//	g_Connector2RS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
//}

void CPCMain::SendPacket_CHATROOM_GR_ROOMLIST(CPC *_pPC, UINT32 _WorldID, UINT32 _ServerID, UINT8 iRoomType)
{
	CPacketComposer packet(CHATROOM_GR_ROOMLIST);
	//packet << _WorldID;
	//packet << _ServerID;
	packet << _pPC->GetID();
	//packet << _pPC->GetCharID();
	packet << iRoomType;
	g_Connector2RS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

void CPCMain::SendPacket_CHATROOM_GR_USERLIST(CPC *_pPC, UINT32 _WorldID, UINT32 _ServerID, UINT8 iSex, UINT16 iMinLevel, UINT16 iMaxLevel, PCSTATUS_STYLE *pStyle)
{
	CPacketComposer packet(CHATROOM_GR_USERLIST);
//	packet << _WorldID;
//	packet << _ServerID;
	packet << _pPC->GetID();
	packet << _pPC->GetCharID();
	packet << iSex;
	packet << iMinLevel;
	packet << iMaxLevel;
	packet.PushBack(pStyle, sizeof(PCSTATUS_STYLE));
	g_Connector2RS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

void CPCMain::SendPacket_CHATROOM_GR_DESTROY(UINT32 uiID, UINT8 iCategory)
{
	CPacketComposer packet(CHATROOM_GR_DESTROY);
	packet << uiID;
	packet << iCategory;
	g_Connector2RS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

//void CPCMain::SendPacket_CHATROOM_GR_CHANGEMASTER(UINT32 uiID, UINT32 _iTargetCharID, CHATROOM_INFO *pChatRoomInfo)
//{
//	// ChatRoom Sv 에 대화방 정보 중 방장 수정 요청.
//	CPacketComposer packet(CHATROOM_GR_CHANGEMASTER);
//	packet << uiID;
//	packet << _iTargetCharID;
//	packet.PushBack(pChatRoomInfo, sizeof(CHATROOM_INFO));
//	g_Connector2RS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
//}

void CPCMain::SendPacket_CHATROOM_GR_ROOMINFO_CHECK(UINT32 uiID, UINT32 uiRoomNo, UINT8 iCategory, UINT8 iFlag)
{
	CPacketComposer packet(CHATROOM_GR_ROOMINFO_CHECK);
	packet.PushBack(uiID);
	packet.PushBack(uiRoomNo);
	packet.PushBack(iCategory);
	packet.PushBack(iFlag);
	g_Connector2RS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

void CPCMain::SendPacket_CHATROOM_GR_ROOMINFO_UPDATE(CHATROOM_INFO *pRoomInfo)
{
	CPacketComposer packet(CHATROOM_GR_ROOMINFO_UPDATE);
	packet.PushBack(pRoomInfo, sizeof(CHATROOM_INFO));
	g_Connector2RS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}


////////////////////////////////////////////////////////////////////////////////
// Create	: 2008.04.10 hoony
// Note		: 대화방생성
////////////////////////////////////////////////////////////////////////////////
CIndun* CPCMain::CreateChatRoom(INDUNIN* pIndunIn, CHATROOM_INFO *pChatRoomInfo)
{
	if(!pIndunIn || !pChatRoomInfo) return NULL;

	CIndun* pIndun = NULL;
	//UINT32 uiLDTID = pChatRoomInfo->iCategory -> LDTID;
	//INDUNINFO* pIndunInfo = GetIndunInfoList()->Find(uiLDTID);
	INDUNINFO* pIndunInfo = GetIndunInfoList()->Find(pIndunIn->uiLDTID);
	if(!pIndunInfo) return NULL;

	if(INDUN_TYPE_CHATROOM == pIndunIn->byType)
	{
		CChatRoomIndun* pChatRoomIndun = new CChatRoomIndun;
#ifdef __ADD_INDUN_DESTROY_TIME
		pChatRoomIndun->Initialize(pIndunIn, (UINT16)pIndunInfo->iStageID, pChatRoomInfo, pIndunInfo->iDestroyTime);
#else
		pChatRoomIndun->Initialize(pIndunIn, (UINT16)pIndunInfo->iStageID, pChatRoomInfo);
#endif
		pIndun = (CIndun*)pChatRoomIndun;
	}
	else
	{
		pIndun = NULL;
	}

	return pIndun;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2008.05.23 hoony
// Note		: 대화방 개설시 다른 개인상점과 다른 대화방과의 거리 검사
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckOtherChatRoomObject(CPC* pPC)
{
	if(!pPC) return false;
	int iSrcX, iSrcY, iSrcX1, iSrcY1, iSrcX2, iSrcY2;

	CPC* pTarget = NULL;
	UINT32 targetID = 0;
	UINT32 instanceID = pPC->GetID();
	UINT uiSrcStageID = pPC->GetStageID();
	UINT uiSrcMapGroupID = pPC->GetMapGroupID();
	iSrcX = my_ftol(pPC->GetPosX());
	iSrcY = my_ftol(pPC->GetPosY());
	iSrcX1 = (iSrcX + CHATROOM_LEFT_SIZE < 0) ? 0 : iSrcX + CHATROOM_LEFT_SIZE;
	iSrcY1 = (iSrcY + CHATROOM_TOP_SIZE < 0) ? 0 : iSrcY + CHATROOM_TOP_SIZE;
	iSrcX2 = (iSrcX + CHATROOM_RIGHT_SIZE < 0) ? 0 : iSrcX + CHATROOM_RIGHT_SIZE;
	iSrcY2 = (iSrcY + CHATROOM_BOTTOM_SIZE < 0) ? 0 : iSrcY + CHATROOM_BOTTOM_SIZE;

	CSynchMap* pSynchMap = NULL;
	pSynchMap = GetSynchManager()->GetSynchMap(pPC->GetStageID(),pPC->GetMapGroupID(),pPC->GetIndunID());
	if( pSynchMap == NULL )
		return false;

	UINT uiCurRegionID = pPC->GetRegionID();
	SynchRegionSet aroundRegions;
	OBJECT_LIST	vObjects = {0,};
	UINT16 pos = 0;

	pSynchMap->CalcAroundRegions(uiCurRegionID,aroundRegions,true);
	for(register int i=0;i<9;++i)
	{
		pSynchMap->GetBelongedObjects(aroundRegions.elements[i],CLASS_ID_AVATAR,vObjects);
		for(pos = vObjects.begin();pos < vObjects.end();++pos)
		{
			targetID = vObjects.uiObjectList[pos];

			if(targetID < 1 || instanceID == targetID) continue;
			pTarget = GetPCMgr()->Find(targetID);
			CLTAutoPtr<CPC> apPC2(pTarget);
			if(pTarget)
			{
				// 개인상점을 열고있는 중인지 검사
				if(!pTarget->CheckDoing(DOING_FMOPEN)) continue;

				// 개인상점 타입에 따른 개인상점 정보를 가져옵니다.
				FMINFO* pTargetFMInfo = GetFreeMarketInfoList()->Find(pTarget->GetFreeMarket()->GetType());
				if(!pTargetFMInfo) continue;

				// 거리계산
				UINT uiDstStageID = pTarget->GetStageID();
				UINT uiDstMapGroupID = pTarget->GetMapGroupID();
				if(uiSrcStageID == uiDstStageID && uiSrcMapGroupID == uiDstMapGroupID)
				{
					int iDstX = my_ftol(pTarget->GetPosX());
					int iDstY = my_ftol(pTarget->GetPosY());
					int iDstX1 = (iDstX + pTargetFMInfo->iArea_Left < 0) ? 0 : iDstX + pTargetFMInfo->iArea_Left;
					int iDstY1 = (iDstY + pTargetFMInfo->iArea_Top < 0) ? 0 : iDstY + pTargetFMInfo->iArea_Top;
					int iDstX2 = (iDstX + pTargetFMInfo->iArea_Right < 0) ? 0 : iDstX + pTargetFMInfo->iArea_Right;
					int iDstY2 = (iDstY + pTargetFMInfo->iArea_Bottom < 0) ? 0 : iDstY + pTargetFMInfo->iArea_Bottom;

					if(!(iSrcX1 >= iDstX2 || iSrcX2 <= iDstX1 || iSrcY1 >= iDstY2 || iSrcY2 <= iDstY1))
					{
						return false;
					}
				}
			}
		}
		vObjects.clear();
	}

#ifdef __ADD_CHATROOM
	for(register int i=0;i<9;++i)
	{
		pSynchMap->GetBelongedObjects(aroundRegions.elements[i],CLASS_ID_CHATROOM_OBJECT,vObjects);
		for(pos = vObjects.begin();pos < vObjects.end();++pos)
		{
			targetID = vObjects.uiObjectList[pos];

			if(targetID < 1) continue;
			CChatRoom_Object *pTarget = (CChatRoom_Object*)GetDynamicObjectManager()->Find(targetID);
			CLTAutoPtr<CChatRoom_Object> apTarget(pTarget);
			if(pTarget)
			{
				// 거리계산
				UINT uiDstStageID = pTarget->GetStageID();
				UINT uiDstMapGroupID = pTarget->GetMapGroupID();
				if(uiSrcStageID == uiDstStageID && uiSrcMapGroupID == uiDstMapGroupID)
				{
					int iDstX = (pTarget->GetPosX());
					int iDstY = (pTarget->GetPosY());
					int iDstX1 = (iDstX + pTarget->Get_Left() < 0) ? 0 : iDstX + pTarget->Get_Left();
					int iDstY1 = (iDstY + pTarget->Get_Top() < 0) ? 0 : iDstY + pTarget->Get_Top();
					int iDstX2 = (iDstX + pTarget->Get_Right() < 0) ? 0 : iDstX + pTarget->Get_Right();
					int iDstY2 = (iDstY + pTarget->Get_Bottom() < 0) ? 0 : iDstY + pTarget->Get_Bottom();

					if(!(iSrcX1 >= iDstX2 || iSrcX2 <= iDstX1 || iSrcY1 >= iDstY2 || iSrcY2 <= iDstY1))
					{
						return false;
					}
				}
			}
		}
		vObjects.clear();
	}
#endif
	return true;
}