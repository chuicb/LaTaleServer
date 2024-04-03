// PCMain_Chatting.cpp

#include "StdAfx.h"

#include "PC.h"
#include "PCMain.h"

#include "PC.h"
#include "PCManager.h"

#include "../LataleGameLogic/TeamManager.h"

#include "ConnectorGS2MS.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern WORLD_ID g_WorldID;
extern CConnectorGS2MS g_Connector2MS;



/*
 *	
	채팅 메세지 와 차단 목록 : 2006/8/2

		Server-Side Filtering : 귓속말/친구 채팅 : 차단 관련 오류메세지 Reply
		Client-side Filtering : 전체(브로드캐스팅 영역) : 차단 관련 오류메세지 Reply 없음

		* 팀 채팅 : 차단 목록과는 무관하게 모두 허용

	2007.02.26 dhpark 옵션추가에 따른 채팅불가 추가. 귓속말수락(에러송신필요), 파티채팅, 친구채팅, 길드채팅
*/

bool CPCMain::SendMsg(CPC* pActor,enum BROADCAST_SCOPE scope,TCHAR* pszMsg,TCHAR* pszReceiverName/* = NULL*/, CHATROOM_INFO *pChatRoomInfo)
{
	if(!pActor) return false;

	GLOBAL_STRING_ID uiGlobalStringID = 0;			// for error or notice string

	TCHAR* pszSenderName = pActor->GetName();
	UINT8 nMsg = (UINT8)min(MAX_CHATMSG_LEN,_tcslen(pszMsg));
	UINT8 uiSender = (UINT8)min(LEN_NAME,_tcslen(pszSenderName));
	UINT8 uiReceiver = 0;
	if(pszReceiverName && pszReceiverName[0] != '\0')
		uiReceiver = (UINT8)min(LEN_NAME,_tcslen(pszReceiverName));

	// OSP Logging
	//{
		if(scope == SCOPE_WHISPER)
		{
			if(uiReceiver < 1)
			{
				return false;
			}

			TCHAR* pszTargetCharName = pszReceiverName;
			TCHAR* pszTargetLoginID = TEXT("-");				// 타겟의 로긴 ID를 검색해야 알 수 있슴. 검색 부하 

			Log_Say(pActor,COSPPacket4Log::LOGTYPE_SAY::WHISPER,pszTargetLoginID,pszTargetCharName,pszMsg,nMsg);
		}
	//}

	// 채팅 메세지 준비
	//{
		UINT8 uiFontColor = 0;		// 기본설정  CHAT_COLOR.LDT::ItemID
		UINT8 uiOptions = 0;

		CPacketComposer packet(CHAT_SC_MSG);
		packet << uiGlobalStringID;
		if(nMsg > 0)
		{
			if((pActor)->GetPermission() >= CPermissionInfo::USER_GM_2)
			{
				uiFontColor = 6;		// 에메랄드색  CHAT_COLOR.LDT::ItemID
			}

			packet << (BROADCAST_SCOPE) scope;
			packet << uiFontColor << uiOptions;
			packet << nMsg;										// 메세지 정보
			packet.PushBack(pszMsg,(USHORT)nMsg);

			packet << pActor->GetGUID();						// 송신자 정보
			packet << uiSender;
			packet.PushBack(pszSenderName,(USHORT)uiSender);
		}
		else
		{
			return false;
		}
	//}

	CPC*	pTarget = NULL;
	UINT8	flagDoReplyToSender = 0;		// MS에게 송신자에게 Reply가 필요함을 알림. 0(무시), >0(reply to Sender)
	int		nSendCount_FriendChat = 0;

	// 타 채널내의 유저에게 전송시 사용 용도
	//{
		UINT8 uiReceiverCount = 0;
		vector<CHARID> vFriendList_MS;
		vFriendList_MS.reserve(MAX_FRIEND_LIST);
	//}

	switch(scope) 
	{
	case SCOPE_AROUNDREGION:	// 일반 메세지. 주위 브로드캐스팅 영역내
		{
			SendPacketToAroundRegions(pActor,packet);
			//SendChattingMsgToAroundRegions(pActor,packet);
		}
		break;
	case SCOPE_FRIENDLIST:		// 친구 목록상의 모든 유저				: 동일 채널내로 한정
		{		
			vector<CHARID> vFriendList;
			vFriendList.reserve(MAX_FRIEND_LIST);

			CFriendList& list = (pActor)->GetFriendList();

			//vFriendList.push_back(pActor->GetCharID());
			list.GetList_CharID(vFriendList);

			flagDoReplyToSender = 1;
			nSendCount_FriendChat = 0;

			// Step 1 : 현 채널상의 친구에게 전송
			//SendPacketToPCs(packet,vFriendList);
			//{
				CPC* pTarget = NULL;
				vector<CHARID>::const_iterator pos;
				for(pos = vFriendList.begin();pos!=vFriendList.end();++pos)
				{
					pTarget = GetPCMgr()->FindByCharID(*pos);
					CLTAutoPtr<CPC> apPC2(pTarget);
					if(pTarget)
					{
						// 차단 목록 체크 : 타켓의 차단 목록상에 송신자가 있는가?
						if(pTarget->GetBlockList().IsBlocked(pActor->GetName()))
						{
#ifdef _DEBUG
							DebugPrint("CHAT : [%s]-->[%s] : BLOCKED\n",pActor->GetName(),pTarget->GetName());
#endif
						}
						else if(!pTarget->ActionRestrict_IsAllowed(SSO_REQ_CHATFRIEND)) // 2007.02.26 dhpark 친구채팅보기 옵션 검사
						{
#ifdef _DEBUG
							DebugPrint("CHAT : [%s]-->[%s] : Disable SSO_REQ_CHATFRIEND \n",pActor->GetName(),pTarget->GetName());
#endif
						}
						else
						{
							SENDPACKET2(pTarget,packet);
						}
						
						flagDoReplyToSender = 0;				// 현 채널상의 수신자가 한명이라도 있으면, MS에서 Reply할 필요 없음
						++nSendCount_FriendChat;
					}
					else
					{
						vFriendList_MS.push_back(*pos);
					}
				}
			//}

			vFriendList.clear();

			//Step 2
			//	현 채널에 한명이라도 전송한 건이 있으면, reply to sender
			// 2007.02.26 dhpark 친구채팅보기 옵션이 켜져있어야 자신에게 보냄.
			if(nSendCount_FriendChat > 0 && pActor->ActionRestrict_IsAllowed(SSO_REQ_CHATFRIEND))
			{
				if(pActor)
					SENDPACKET2(pActor,packet);					// 송신자(for reply)
			}
 
			//Step 3
			//	MS상에서 각 채널별 메세지 중계 요청
			if(vFriendList_MS.size() > 0)
			{
				goto sendToMServer;
			}

			// 2007.02.26 dhpark 대상이 없을때 오류는 자신의 옵션과 무관하게 보여야함.
			if(nSendCount_FriendChat == 0 && vFriendList_MS.size() == 0)
			{
				uiGlobalStringID = 5001000;  			// 대상이 없을 경우 오류 메세지(5001000)를 reply함

				CPacketComposer packet(CHAT_SC_MSG);
				packet << uiGlobalStringID;
				packet << (BROADCAST_SCOPE) scope;
				packet << uiFontColor << uiOptions;
				packet << (UINT8)0;										// 메세지 정보

				if(pActor)
					SENDPACKET2(pActor,packet);					// 송신자(for reply)
			}
		}
		break;
	case SCOPE_TEAM:			// 팀									: 동일 채널내로 한정
		{
#ifdef __ADD_WORLDTEAM
			// 팀원인지 검사
			CTeam* pActTeam = GetTeamMgr()->Find(pActor->GetTeamID());
			if(!pActTeam) return false;

			if(g_Connector2MS.IsConnected())
			{
				flagDoReplyToSender = 1;
				// MS 서버에 메세지 중계 요청
				CPacketComposer packet(GM_CHAT_MSG_ROUTE);
				packet << (BROADCAST_SCOPE) scope;
				packet << uiFontColor << uiOptions;
				packet << nMsg;
				packet.PushBack(pszMsg,nMsg);
				packet << uiSender;							// 송신자 정보
				packet.PushBack(pszSenderName,uiSender);
				packet << flagDoReplyToSender;				// MS에게 Sender에게 Reply할 필요가 있음을 알림
				packet << pActor->GetTeamID();
				packet << pActor->GetCharID();				// 말풍선을 위해서 송신자DB키 추가

				g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
			}
			else 
				return false;
#else
			CTeam* pActTeam = GetTeamMgr()->Find(pActor->GetTeamID());
			if(pActTeam)
			{
				for(int i=0; i<pActTeam->GetMemberCnt(); i++)
				{
					// 채널이 다르면 패스(팀월드화)
					if(g_ServerID != pActTeam->GetMember(i)->wServerID) continue;
					CPC* pSendPC = GetPCMgr()->Find(pActTeam->GetMember(i)->uiInstanceID);
					CLTAutoPtr<CPC> apSendPC(pSendPC);
					if(pSendPC)
					{
						// 2007.02.26 dhpark 파티채팅보기 옵션이 켜져있어야 보냄.
						if(pSendPC->ActionRestrict_IsAllowed(SSO_REQ_CHATTEAM))
						{
							SENDPACKET2(pSendPC,packet);
						}
					}
				}
			}
#endif
		}
		break;
	case SCOPE_BROADCAST:
	case SCOPE_CHANNEL:			// 특정 채널내의 모든 유저				: 채널내
		GetPCMgr()->BroadcastPacket(packet);
		break;
	case SCOPE_WHISPER:			// 특정 유저(귓속말)					: 월드내로 한정
		{
			pTarget = GetPCMgr()->Find(pszReceiverName);
			CLTAutoPtr<CPC> apPC2(pTarget);
			if(pTarget)
			{ 
				// 차단 목록 체크 : 타켓의 차단 목록상에 송신자가 있는가?
				if(pTarget->GetBlockList().IsBlocked(pActor->GetName()) || !pTarget->ActionRestrict_IsAllowed(SSO_REQ_WHISPER))
				{
#ifdef _DEBUG
					DebugPrint("CHAT : [%s]-->[%s] : BLOCKED or Disable SSO_REQ_WHISPER \n",pActor->GetName(),pTarget->GetName());
#endif

#if 1
					if(pTarget->GetBlockList().IsBlocked(pActor->GetName()))
					{
						// 차단된 경우, 귓속말의 경우에는 송신자에게 알림 줌
						uiGlobalStringID = 5013001;				// %s님이 차단했습니다.
					}
					else if(!pTarget->ActionRestrict_IsAllowed(SSO_REQ_WHISPER))
					{
						// 귓속말수락 옵션이 비활성화 되어있는 경우, 귓속말의 경우에는 송신자에게 알림 줌
						uiGlobalStringID = 5017005;				// %s님은 귓속말을 나누고 싶어하지 않습니다. 옵션에서 귓속말을 거부했을 경우
					}
					else // 워...
					{
						// 있을수없는 에러
						uiGlobalStringID = 5013001;				// %s님이 차단했습니다.
					}

					CPacketComposer packet(CHAT_SC_MSG);
					packet << uiGlobalStringID;
					if(nMsg > 0)
					{
						if((pActor)->GetPermission() >= CPermissionInfo::USER_GM_2)
						{
							uiFontColor = 6;		// 에메랄드색  CHAT_COLOR.LDT::ItemID
						}

						packet << (BROADCAST_SCOPE) scope;
						packet << uiFontColor << uiOptions;
						packet << nMsg;										// 메세지 정보
						packet.PushBack(pszMsg,(USHORT)nMsg);

						packet << pActor->GetGUID();						// 송신자 정보
						packet << uiSender;
						packet.PushBack(pszSenderName,(USHORT)uiSender);

						packet << pTarget->GetGUID();						// 수신자 정보
						packet << uiReceiver;
						packet.PushBack(pszReceiverName,uiReceiver);		

						SENDPACKET2(pActor,packet);							// 송신자(for reply)
					}
					else
					{
						return false;
					}
#endif
				}
				else
				{
					packet << pTarget->GetGUID();				// 수신자 정보
					packet << uiReceiver;
					packet.PushBack(pszReceiverName,uiReceiver);		

					SENDPACKET2(pTarget,packet);				// 수신자
					SENDPACKET2(pActor,packet);					// 송신자(for reply)
				}
			}
			else
			{
				if(g_Connector2MS.IsConnected())
				{
					flagDoReplyToSender = 1;

					//GU_ID guidReceiver = 0;
					//// reply
					//packet << guidReceiver;						// 수신자 정보
					//packet << uiReceiver;
					//packet.PushBack(pszReceiverName,uiReceiver);		

					//// MS에서 판단하여 해당 수신자가 off-line이면, 오류 메세지.
					////     on-line이면 다시 송신자에게 reply 하도록 함.
					////SENDPACKET2(pActor,packet);					// 송신자(for reply)

					// MS 서버에 메세지 중계 요청
					CPacketComposer packet(GM_CHAT_MSG_ROUTE);
					packet << (BROADCAST_SCOPE) scope;
					packet << uiFontColor << uiOptions;
					packet << nMsg;
					packet.PushBack(pszMsg,nMsg);
					packet << uiSender;							// 송신자 정보
					packet.PushBack(pszSenderName,uiSender);

					packet << flagDoReplyToSender;				// MS에게 Sender에게 Reply할 필요가 있음을 알림

					packet << uiReceiver;						// 수신자 정보
					packet.PushBack(pszReceiverName,uiReceiver);

					g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
				}
			}
		}
		break;
	case SCOPE_WORLD:			// 특정 월드내의 모든 유저				: 월드내
		{
			if(g_Connector2MS.IsConnected())
			{
				flagDoReplyToSender = 1;
				// MS 서버에 메세지 중계 요청
				CPacketComposer packet(GM_CHAT_MSG_ROUTE);
				packet << (BROADCAST_SCOPE) scope;
				packet << uiFontColor << uiOptions;
				packet << nMsg;
				packet.PushBack(pszMsg,nMsg);
				packet << uiSender;							// 송신자 정보
				packet.PushBack(pszSenderName,uiSender);
				packet << flagDoReplyToSender;				// MS에게 Sender에게 Reply할 필요가 있음을 알림
				packet << g_WorldID;
				packet << g_ServerID;

				g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
			}
			else 
				return false;

		}
		break;
	case SCOPE_WEDDING:
		{
			if(g_Connector2MS.IsConnected())
			{
				flagDoReplyToSender = 1;
				// MS 서버에 메세지 중계 요청
				CPacketComposer packet(GM_CHAT_MSG_ROUTE);
				packet << (BROADCAST_SCOPE) scope;
				packet << uiFontColor << uiOptions;
				packet << nMsg;
				packet.PushBack(pszMsg,nMsg);
				packet << uiSender;							// 송신자 정보
				packet.PushBack(pszSenderName,uiSender);
				packet << flagDoReplyToSender;				// MS에게 Sender에게 Reply할 필요가 있음을 알림
				packet << g_WorldID;
				packet << g_ServerID;

				g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
			}
			else 
				return false;
		}
		break;
#ifdef __ADD_CHATROOM
	case SCOPE_CHATROOM_ADVERT:			// 특정 월드내의 모든 유저				: 월드내
		{
			if(g_Connector2MS.IsConnected() && pChatRoomInfo)
			{
				flagDoReplyToSender = 1;
				// MS 서버에 메세지 중계 요청
				CPacketComposer packet(GM_CHAT_MSG_ROUTE);
				packet << (BROADCAST_SCOPE) scope;
				packet << uiFontColor << uiOptions;
				packet << nMsg;
				packet.PushBack(pszMsg,nMsg);
				packet << uiSender;							// 송신자 정보
				packet.PushBack(pszSenderName,uiSender);
				packet << flagDoReplyToSender;				// MS에게 Sender에게 Reply할 필요가 있음을 알림
				packet << g_WorldID;
				packet << g_ServerID;
				packet.PushBack(pChatRoomInfo, sizeof(CHATROOM_INFO));
				//packet << pChatRoomInfo->uiID;					// 추가 ... 대화방 by Hoony0109
				//packet << pChatRoomInfo->uiRoomNo;				// 추가 ... 대화방 by Hoony0109
				//packet << (UINT8)_tcslen(pChatRoomInfo->szPassword);				// 추가 ... 대화방 by Hoony0109

				g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
			}
			else 
				return false;

		}
		break;
#endif
	case SCOPE_NOTICE:					// 공지사항. 특정 월드내의 모든 유저(GM Only)	: 월드내
		break;
	case SCOPE_SYSTEMMSG:
		SENDPACKET2(pActor,packet);		// actor에게 reply
		break;
	case SCOPE_GUILD:			// 월드내의 길드원에게 송신 
		{
			// 길드원인지 검사
			if(0 == pActor->GetGuild()->iGNum) return false;
			// 

			if(g_Connector2MS.IsConnected())
			{
				flagDoReplyToSender = 1;
				// MS 서버에 메세지 중계 요청
				CPacketComposer packet(GM_CHAT_MSG_ROUTE);
				packet << (BROADCAST_SCOPE) scope;
				packet << uiFontColor << uiOptions;
				packet << nMsg;
				packet.PushBack(pszMsg,nMsg);
				packet << uiSender;							// 송신자 정보
				packet.PushBack(pszSenderName,uiSender);
				packet << flagDoReplyToSender;				// MS에게 Sender에게 Reply할 필요가 있음을 알림
				packet << pActor->GetGuild()->iGNum;
				packet << pActor->GetGUID();				// 2007.08.10 dhpark 길드채팅이 말풍선이 보이게 하기 위해서 GUID를 추가합니다.
				packet << g_ServerID;						// 2007.08.10 dhpark 화자와 같은 채널만 GUID를 보내야합니다.

				g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
			}
			else 
				return false;
		}
		break;
	default:
		break;
	}

	if(vFriendList_MS.size() > 0)
		vFriendList_MS.clear();

	return true;

sendToMServer:

	bool bOK = true;

	// GameServer ==> M Server ==> GameServers
	if(g_Connector2MS.IsConnected() && vFriendList_MS.size() > 0)
	{
		uiReceiverCount = vFriendList_MS.size();

		CPacketComposer packet(GM_CHAT_MSG_ROUTE);
		packet << (BROADCAST_SCOPE) scope;
		packet << uiFontColor << uiOptions;
		packet << nMsg;
		packet.PushBack(pszMsg,nMsg);
		packet << uiSender;							// 송신자 정보
		packet.PushBack(pszSenderName,uiSender);
		
		packet << flagDoReplyToSender;				// MS에게 Sender에게 Reply할 필요가 있음을 알림

		packet << (UINT8) uiReceiverCount;

		vector<CHARID>::const_iterator pos;
		for(pos = vFriendList_MS.begin();pos!=vFriendList_MS.end();++pos)
		{
			packet << (CHARID) *pos;
		}

		g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
	}
	else
	{
		// send "ERROR_MSG"
		bOK = false;
	}

	if(vFriendList_MS.size() > 0)
		vFriendList_MS.clear();

	return bOK;
}
//
//void CPCMain::SendChattingMsgToAroundRegions(CPC* pActor,const CPacketComposer& packet)
//{
//	if(!pActor) return;
//
//	CPC* pTarget = NULL;
//	UINT32 targetID = 0;
//	UINT32 instanceID = pActor->GetID();
//
//	CSynchMap* pSynchMap = NULL;
//	pSynchMap = GetSynchManager()->GetSynchMap(pActor->GetStageID(),pActor->GetMapGroupID());
//	if( pSynchMap == NULL ) return;
//
//	UINT uiCurRegionID = pActor->GetRegionID();
//	SynchRegionSet aroundRegions;
//	OBJECT_LIST	vObjects = {0,};
//	UINT16 pos = 0;
//
//	pSynchMap->CalcAroundRegions(uiCurRegionID,aroundRegions,true);
//	for(register int i=0;i<9;++i)
//	{
//		pSynchMap->GetBelongedObjects(aroundRegions.elements[i],CLASS_ID_AVATAR,vObjects);
//		for(pos = vObjects.begin();pos < vObjects.end();++pos)
//		{
//			targetID = vObjects.uiObjectList[pos];
//			if(targetID < 1)  
//				continue;
//
//			pTarget = GetPCMgr()->Find(targetID);
//			CLTAutoPtr<CPC> apPC2(pTarget);
//			if(pTarget)
//			{
//				// 차단 목록 체크 : 타켓의 차단 목록상에 송신자가 있는가?
//				if(pTarget->GetBlockList().IsBlocked(pActor->GetName()))
//				{
//#ifdef _DEBUG
//					DebugPrint("CHAT : [%s]-->[%s] : BLOCKED\n",pActor->GetName(),pTarget->GetName());
//#endif
//				}
//				else
//				{
//					SENDPACKET2(pTarget,packet);
//				}
//			}
//		}
//		vObjects.clear();
//	}
//}

void CPCMain::SendPacket_GM_Notice(UINT16 worldID, UINT16 serverID, UINT8 displayTime, UINT8 optionFlags, UINT16 uiLen, TCHAR* szMsg)
{
	CPacketComposer packet(GM_NOTICE);
	packet << worldID << serverID;
	packet << displayTime << optionFlags;
	packet << uiLen;
	if(uiLen > 0)
	{
		packet.PushBack(szMsg,uiLen);
	}

	if (g_Connector2MS.IsConnected())
	{
		g_Connector2MS.SendBufferEx(packet.GetBuffer(), packet.GetLength());
	}
}
