// PCMain_Event.cpp

#include "StdAfx.h"

#include <crtdbg.h>

#include "PC.h"
#include "pcmain.h"

#include "MapManager.h"

#include "../LataleGameLogic/SynchManager.h"
#include "../LataleGameLogic/GlobalSys.h"
#include "../LataleGameLogic/PortalInfoManager.h"
#include "../LataleGameLogic/EventMissionManager.h"

//#include "../LataleGameLogic/IndunInfoList.h"
#include "../LataleGameLogic/IndunManager.h"
#include "../LataleGameLogic/ChatRoomIndun.h"

#include "ConnectorGS2MS.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern CConnectorGS2MS g_Connector2MS;
extern int g_iServerType;

bool CPCMain::OnEvent(CPC *pPC, UINT8 iEventType, CEvent* pEvent)
{
	bool bOK = true;
	switch(iEventType)
	{
	case EVENT_NPC:
		break;
	case EVENT_SAVEPOINT:
		bOK = EventSavePoint(pPC, pEvent->m_iTypeID);
		break;
	case EVENT_PORTAL:
		if(!pPC->IsBlock()) 
		{
			// Portal Event Box ≥ªø° ¿÷¥¬¡ˆ √º≈©. rowid 
			if( pEvent->m_fRectLeft < pPC->GetPosX() && pEvent->m_fRectRight > pPC->GetPosX() && 
				pEvent->m_fRectTop < pPC->GetPosY() && pEvent->m_fRectBottom > pPC->GetPosY())
			{
				bOK = EventPortalByPortalInfo(pPC, pEvent->m_iTypeID);
				if(bOK && pEvent->m_iConsumeItemID)
				{
					// æ∆¿Ã≈€ º“∏
					int iTrashItemCnt = 0;
					TRASH_ITEM tTrashItem = {};
					DBPCItem DBTrashItem = {0,};

					CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(pEvent->m_iConsumeItemID);
					if(!pItemInfo)
					{
						char szError[512] = {0,};
						sprintf(szError, "OnEvent() -- if(!pItemInfo)\n");
						SC_ERROR(szError);
						sprintf(szError, "    CharName = %s[%d], iWayPointID = %d, iItemID = %d\n", pPC->GetName(), pPC->GetCharID(), pEvent->m_iEventID, pEvent->m_iConsumeItemID);
						SC_ERROR(szError);
						break;
					}

					// «ÿ¥Á æ∆¿Ã≈€ ¿ßƒ°¡§∫∏ æÚ±‚
					if(!pPC->MakeHaveItem2TrashItem((UINT8)pItemInfo->m_InventoryType, pItemInfo->m_iItemID, 1, &iTrashItemCnt, &tTrashItem,1)) return false;

					// ªË¡¶¿€æ˜
					int iLogType = COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM;
					if(pItemInfo->m_bCash) iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE;
					if(TrashItem(pPC, pItemInfo, &tTrashItem, iLogType, pItemInfo->m_bLog)>0)
					{
						// Client ªË¡¶ ∆–≈∂ ∫∏≥ª±‚ // ¿Ã∫•∆Æø° ¿««ÿº≠ ªË¡¶µ«¥¬¡ˆø° ¥Î«— ±∏∫– « ø‰æ¯¿Ω (±‚»π)
						SendPacket_TRASH(pPC, 1, &tTrashItem);
					}
				}
			}
		} 
		else 
			bOK = false;
		break;
	case EVENT_QUEST:
		break;
	default: 
		break;
	}

	return bOK;
}

GLOBAL_STRING_ID CPCMain::EventRaise(CCharacter* pPC,UINT8 iEventType, int iMapEventID)
{
	CEvent *pEvent = GetEventManager()->GetMapEventInfoByEventID(iMapEventID, pPC->GetIndunID());
	if(pEvent)
	{
		// ¿Ø»ø∞≈∏Æ√º≈© rowid √ﬂ∞°
		if(!CheckPosition(pPC->GetStageID(),pPC->GetMapGroupID(), pPC->GetPosX(),pPC->GetPosY(),
pEvent->GetStageID(), pEvent->GetMapGroupID(), pEvent->GetPosX(), pEvent->GetPosY(),DISTANCE_DEFAULT_X, DISTANCE_DEFAULT_Y)) 
		{
			return DEFAULT_ERROR_ID;
		}

		if(pPC->CheckRequire(pEvent->m_ReqCmd, pEvent->m_iReqCount))
		{
			// 2008.03.19 dhpark ¿¸ø™¿Ã∫•∆Æ±‚¥…√ﬂ∞°ø° µ˚∏• ∆˜≈ªªÁøÎ∞°¥…»∏ºˆ√ﬂ∞°
			if(0 < pEvent->GetMaxUseCnt())
			{
				if(pEvent->GetMaxUseCnt() <= pEvent->GetCurUseCnt())
				{
					return 4100001; // ªÁøÎ»∏ºˆ∏¶ ∏µŒ ªÁøÎ«ﬂ¥Ÿ¥¬ ≥ªøÎ¿« ø°∑Ø∏ﬁºº¡ˆ
				}
				else
				{
					pEvent->SetCurUseCnt(pEvent->GetCurUseCnt()+1);
				}
			}
#if 0
			// 2008-11-19 zjp µÿÕºµ˜◊™»À ˝œﬁ÷∆

			if (!CPCMain::CheckEventMaxPC(pEvent))
			{
				// ∑µªÿµÿÕº¥ÔµΩ»À ˝œﬁ÷∆
				return 14000000;
			}
#else
			
			GLOBAL_STRING_ID	Err	= CPCMain::CheckEventLimit(pEvent);
			if (Err != 0)
			{
				return Err;
			}
#endif

			// 2007.07.04 dhpark ¿Œ¥¯πÃº«√ﬂ∞°
			ApplyIndunMission((CPC*)pPC, INDUNMISSION_TYPE_MAPEVENT, iMapEventID);

			CheckEventMission((CPC*)pPC, iMapEventID);
			if(OnEvent((CPC*)pPC, iEventType, pEvent))
			{
				return 0;
			}
			else
			{
				return DEFAULT_ERROR_ID;
			}
		}
		else 
			return DEFAULT_ERROR_ID;
	}

	return DEFAULT_ERROR_ID;
}


bool CPCMain::EventSavePoint(CCharacter* pPC,UINT iEventTypeID)
{
	if(!pPC) return false;

	CEvent* pEvent = GetEventManager()->GetMapEventInfoByMapEventTypeID(EVENT_SAVEPOINT, iEventTypeID, pPC->GetIndunID());

	if(!pEvent) return false;


	if(pEvent->m_iSubType & (1 << SAVEPOINT_TYPE_TOWN))
		((CPC*)pPC)->SetTownMap((UINT16)iEventTypeID);

	if(pEvent->m_iSubType & (1 << SAVEPOINT_TYPE_SPOT))
		((CPC*)pPC)->SetRevivalMap((UINT16)iEventTypeID);
	
	// 2005.09.30 dhpark PC¡§∫∏¿« Ω«Ω√∞£ ¿˙¿Â
	PCSTATUS_POS stPos;
	((CPC*)pPC)->MakePos(&stPos);

//#ifndef __ADD_CHATROOM
	SendPacket_PCSTATUS_SD_POS(pPC->GetCharID(), &stPos); // Send To DB
//#else
//	SendPacket_PCSTATUS_SD_PREVIOUS_POS((CPC*)pPC, &stPos); // Send To DB
//#endif

	// Client∑Œ ∆–≈∂ ∫∏≥ª±‚
	RESULTCODE resultCode = LT_NO_ERROR;
	CPacketComposer packet(EVENT_SC_RAISE);
	packet << resultCode;
	packet << (UINT8)pEvent->m_iType;
	packet << (UINT32)pEvent->m_iEventID;
	SENDPACKET2(pPC,packet);

	return true;
}

// Event ¿« ∞·∞˙∞° æ∆¥— ∆˜≈ª ∞¯øÎ¿« ¿«πÃ.

bool CPCMain::OnPortalEvent(CPC *pPC, DEST_SPOT *pDest)
{
	// ∆˜≈ª¡ﬂ¿Ã∏È false∏¶ ∏Æ≈œ«œµµ∑œ √ﬂ∞°«’¥œ¥Ÿ.
	if(pPC->CheckDoing(DOING_PORTAL) ) return false;

	// ƒ≥Ω¨º•ø° µÈæÓ∞°¿÷¥¬ ∞ÊøÏ¥¬ ƒ≥Ω¨º• æ∆øÙ√≥∏Æ«‘( ∆˜≈ª¿Ã ±‚∫ª¿˚¿∏∑Œ «„øÎµ«¡ˆ ∏ªæ∆æﬂ «œ≥™.. ¿”Ω√«„øÎ«‘.)
	if(pPC->CheckDoing(DOING_CASHSHOP)) Proc_CASHSHOP_CS_OUT(pPC);

	// 2006.08.21 dhpark ∆˜≈ªªÛ≈¬∑Œ ∫Ø∞Ê«’¥œ¥Ÿ. *** ¡÷¿« : ªÛ≈¬∞ÀªÁ∏¶ «œ¡ˆæ ∞Ì ∆˜≈ª∑Œ ∫Ø∞Ê«œ∞Ì ¿÷¿∏¥œ « ø‰«œ∏È ∞ÀªÁ±‘ƒ¢¿ª ººøˆæﬂ«‘
	// ∫Œ»∞«œ∏Èº≠ ∆˜≈ªΩ√ ¥Ÿ∏• ∆˜≈ªæ∆¿Ã≈€¿ª ªÁøÎ«œ¡ˆ ∏¯«œ∞‘ «œ±‚ ¿ß«ÿº≠ √ﬂ∞°«’¥œ¥Ÿ.
	pPC->SetDoing(DOING_PORTAL);

	pPC->LeaveMap(pPC->GetStageID(),pPC->GetMapGroupID(),(UINT)pPC->GetPosX(),(UINT)pPC->GetPosY(), pPC->GetIndunID());
	
	// 2007.07.12 dhpark ¿Œ¥¯æ∆øÙ¿Œ¡ˆ ∆«¥‹«œ±‚ ¿ß«ÿº≠ ¿Ã¿¸Ω∫≈◊¿Ã¡ˆ∏¶ ¿˙¿Â«’¥œ¥Ÿ.(¿Œ¥¯º≠πˆ¿Œ ∞ÊøÏ Ω∫≈◊¿Ã¡ˆ∞° ¥Ÿ∏£∏È ¿Œ¥¯æ∆øÙ)
	UINT uiOldStageID = pPC->GetStageID();

	// ∏Ò«•¡ˆ¿« ¿ßƒ°¡§∫∏∑Œ º≥¡§
	pPC->SetStageID(pDest->stageID);
	pPC->SetMapGroupID(pDest->mapGroupID);

#if 0
	pPC->GetCoordPhysics()->SetPosX(pDest->posX);
	pPC->GetCoordPhysics()->SetPosY(pDest->posY);
	pPC->GetCoordPhysics()->SetStandLayer((BG_ID)posInfo.bgStandLayer);
#else
	LT_POSITION	posInfo = {0,};

	posInfo.fPosX		= pDest->posX;
	posInfo.fPosY		= pDest->posY;				
	posInfo.fVelocityX	= 0.f;				
	posInfo.fVelocityY = 0.f;				
	posInfo.fAccelX		= 0.f;				
	posInfo.fAccelY		= 0.f;				
	posInfo.eFacing		= pPC->GetFacing();
	posInfo.bgStandLayer	= BG_ID_LAYER_NULL;	

	posInfo.bKnockBack = false;
	posInfo.fKnockTime = 0.0f;
	posInfo.fKnockVelocityX = 0.0f;
	posInfo.fKnockVelocityY = 0.0f;

	pPC->SetPosInfo(posInfo);
#endif
	// 2007.07.12 dhpark ¿Œ¥¯º≠πˆ∏È ∆˜≈ªΩ√ ∏Ò«•¡ˆ∞° ¿⁄Ω≈¿« «ˆ¿ÁΩ∫≈◊¿Ã¡ˆøÕ ∆≤∏Æ∏È ¿Œ¥¯æ∆øÙ¿”. ¿Ã ∑Œ¡˜¿∏∑Œ ∫Ø∞Ê
	if(PEERTYPE_SERVER_IDS == g_iServerType && pPC->GetStageID() != uiOldStageID)
	{
		// 2005.09.30 dhpark PC¡§∫∏¿« Ω«Ω√∞£ ¿˙¿Â
		PCSTATUS_POS stPos;
		((CPC*)pPC)->MakePos(&stPos);
#ifndef __ADD_CHATROOM
		SendPacket_PCSTATUS_SD_POS(pPC->GetCharID(), &stPos); // Send To DB
		SendPacket_INDUN_SC_OUT(pPC);
#else
		SendPacket_PCSTATUS_SD_PREVIOUS_POS(pPC, &stPos); // Send To DB
		CIndun* pIndun = GetIndunMgr()->Find(pPC->GetIndunID());
		if(pIndun && INDUN_TYPE_CHATROOM == pIndun->GetType())
		{
			CChatRoomIndun *pChatRoomIndun = NULL;
#ifdef __TEST_CASTING
			pChatRoomIndun = dynamic_cast<CChatRoomIndun*>(pIndun);
#else
			pChatRoomIndun = static_cast<CChatRoomIndun*>(pIndun);
#endif
			if(pChatRoomIndun)
			{
				CHATROOM_Out_Processing(pPC, 0, pIndun);
			}
		}
		else
		{
			SendPacket_INDUN_SC_OUT(pPC);
		}
#endif	
	}
	else if(PEERTYPE_SERVER_PS == g_iServerType && pPC->GetStageID() != uiOldStageID)
	{
		// 2005.09.30 dhpark PC¡§∫∏¿« Ω«Ω√∞£ ¿˙¿Â
		PCSTATUS_POS stPos;
		((CPC*)pPC)->MakePos(&stPos);
#ifndef __ADD_CHATROOM
		SendPacket_PCSTATUS_SD_POS(pPC->GetCharID(), &stPos); // Send To DB
#else
		SendPacket_PCSTATUS_SD_PREVIOUS_POS(pPC, &stPos); // Send To DB
#endif

		SendPacket_PVP_SC_OUT(pPC);
	}
	else
	{
		pPC->EnterMap(pPC->GetStageID(),pPC->GetMapGroupID(),(UINT)pPC->GetPosX(),(UINT)pPC->GetPosY(),pPC->GetIndunID());
		pPC->SetAction(ACTION_MOVE_DROP);//pPC->SetAction(ACTION_NULL);

		// 2005.09.30 dhpark PC¡§∫∏¿« Ω«Ω√∞£ ¿˙¿Â
		PCSTATUS_POS stPos;
		((CPC*)pPC)->MakePos(&stPos);
#ifndef __ADD_CHATROOM
		SendPacket_PCSTATUS_SD_POS(pPC->GetCharID(), &stPos); // Send To DB
#else
		if(PEERTYPE_SERVER_GS == g_iServerType)
			SendPacket_PCSTATUS_SD_PREVIOUS_POS(pPC, &stPos); // Send To DB
		else
			SendPacket_PCSTATUS_SD_POS(pPC->GetCharID(), &stPos); // Send To DB
#endif

		// 2005.11.16 dhpark ∆¿ø° º”«ÿ¿÷¿∏∏È ∆˜≈ªΩ√ ∆¿ø¯µÈø°∞‘ ¿⁄Ω≈¿« ¡§∫∏∏¶ º€Ω≈«’¥œ¥Ÿ.
		if(0 < ((CPC*)pPC)->GetTeamID()) UpdateMemberForTeam((CPC*)pPC);

		MAP_INFO mapInfo;
		mapInfo.uiStageID = (UINT16)pPC->GetStageID();
		mapInfo.uiMapGroupID = (UINT16)pPC->GetMapGroupID();
		mapInfo.uiMapID = 0;
		RESULTCODE resultCode = LT_NO_ERROR;

		CPacketComposer packet(EVENT_SC_RAISE);
		packet << resultCode;
		packet << (UINT8)EVENT_PORTAL;
		packet << (UINT32)0;
		packet.PushBack(&mapInfo,sizeof(MAP_INFO));
		packet << pPC->GetPosX(); 
		packet << pPC->GetPosY();

		SENDPACKET2(pPC,packet);

		// ƒ≥∏Ø≈Õ ¿ßƒ° ¡§∫∏(Stage,MapGroup)∏¶ MSø° ¡ÔΩ√ π›øµ
		pPC->UpdateUserInfo();

		CPacketComposer packet2(USER_GM_UPDATE_PORTAL);
		packet2 << pPC->GetUserID();
		packet2.PushBack(pPC->GetUser(), sizeof(ONLINE_USER_INFO));
		g_Connector2MS.SendBufferEx(packet2.GetBuffer(),packet2.GetLength());
	}

	return true;
}

bool CPCMain::EventPortalByPortalInfo(CCharacter *pPC, int iMapEventTypeID) // portal ID
{
	DEST_SPOT* pDest= GetPortalInfoManager()->GetSpotInfo(iMapEventTypeID);
	if(!pDest) 
	{
		_ASSERTE(_CrtIsValidPointer( pDest,sizeof(DEST_SPOT),TRUE));
		return false;
	} 

	// ∆˜≈ª
	return OnPortalEvent((CPC*)pPC, pDest);
}

// ¡÷¿ß PCµÈø°∞‘ OutOfSight,inSight ∆–≈∂ ¿¸º€
//bool CPCMain::EventPortal(CCharacter* pPC,int  iMapEventID)
//{
//	if(!pPC) return false; 
//
//	CEvent* pMapEvent = GetEventManager()->GetMapEventInfoByEventID(iMapEventID);
//	if(!pMapEvent) 
//	{
//		// ms-help://MS.MSDNQTR.2003FEB.1042/vsdebug/html/vxconCRTAssertions.htm
//
//		_ASSERTE(_CrtIsValidPointer( pMapEvent ,sizeof(MAPEVENT_INFO),TRUE));
//		return false;
//	}
//
//	return EventPortalByPortalInfo(pPC, pMapEvent->m_iTypeID);
//}


// ∆˜≈– Ω√µµ»ƒ, ≈¨∂Û¿Ãæ∆Æ∞° ªı∑ŒøÓ ∏  ∑Œµ˘ øœ∑·»ƒ ¿¸º€µ .
bool CPCMain::EnterStage(CPC* pPC)
{
	if(!pPC) 
	{
		assert(false && "CPCMain::EnterStage(NULL)");
		return false;
	}

	if(pPC->CheckDoing(DOING_LOGIN))
	{
		// 2007.11.22 dhpark PVPº≠πˆ¿Œ ∞ÊøÏ ∞∞¿∫πÊ¿« ¿Ø¿˙µÈ¿« ∑ŒµÂªÛ≈¬∏¶ æÀ∑¡¡›¥œ¥Ÿ.
		// ∏µŒ ∑Œµ˘¿ª øœ∑·«œø¥¿∏∏È PVPΩ√¿€¿ª æÀ∏≥¥œ¥Ÿ.
		if(PEERTYPE_SERVER_PS == g_iServerType)
		{
			EnterPVPServer(pPC);
			pPC->SetDoing(DOING_PLAY);
			pPC->EnterMap(pPC->GetStageID(),pPC->GetMapGroupID(),(UINT)pPC->GetPosX(),(UINT)pPC->GetPosY(), pPC->GetIndunID());

			//20080506 mijin ∑Œµ˘¿Ã ≥°≥≠»ƒ πŸ∑Œ π´¿˚ªÛ≈¬(GOB_STATE_NULL)ø¥¥¯∞… «ÆæÓ¡ÿ¥Ÿ 
		}
		else
		{
			// 2005.11.01 dhpark Ω√Ω∫≈€ªÛ≈¬∏¶ «√∑π¿Ã¡ﬂ¿∏∑Œ ∫Ø∞Ê
			pPC->SetDoing(DOING_PLAY);
			pPC->EnterMap(pPC->GetStageID(),pPC->GetMapGroupID(),(UINT)pPC->GetPosX(),(UINT)pPC->GetPosY(), pPC->GetIndunID());
			//20080506 mijin ∑Œµ˘¿Ã ≥°≥≠»ƒ πŸ∑Œ π´¿˚ªÛ≈¬(GOB_STATE_NULL)ø¥¥¯∞… «ÆæÓ¡ÿ¥Ÿ 
		}
	}

	if(pPC->CheckDoing(DOING_PORTAL))
	{
		// 2006.08.21 dhpark ∆˜≈ª¿Ã øœ∑·µ«æ˙¿∏π«∑Œ «√∑π¿ÃªÛ≈¬∑Œ ∫Ø∞Ê
		pPC->SetDoing(DOING_PLAY);
		
	}

	unsigned int uiSeqIndex = 0;
	LT_POSITION	posInfo = {0,};
	pPC->GetPosInfo(&posInfo);
	CPacketComposer packet(ACTION_SC_COMMAND);
	packet << (RESULTCODE)LT_NO_ERROR;
	packet << pPC->GetGUID();
	packet << pPC->GetCurAction();
	packet << uiSeqIndex;
	packet.PushBack(&posInfo,sizeof(LT_POSITION));
	SENDPACKET2(pPC,packet);

	pPC->SetAction1(ACTION_STOP, true);

	//5. NAV_SC_INSIGHT : me ==> arround PCs and me <== arround PCs
	//pPC->EnterMap(pPC->GetStageID(),pPC->GetMapGroupID(),(UINT)pPC->GetPosX(),(UINT)pPC->GetPosY());
	// 2006.07.18 dhpark ΩÃ≈©∏ ø° ≥÷¥¬ ¿€æ˜¿∫ ∆˜≈ª ∂«¥¬ √π∑Œ±◊¿ŒΩ√ø° √≥∏Æ«œ∞Ì ø©±‚º≠¥¬ ∫Í∑ŒµÂƒ≥Ω∫∆√∏∏ «’¥œ¥Ÿ.
	pPC->BroadCastInsight(pPC->GetStageID(),pPC->GetMapGroupID(), pPC->GetRegionID(), pPC->GetIndunID());
	
	
	//20080506 mijin ∑Œµ˘¿Ã ≥°≥≠»ƒ πŸ∑Œ π´¿˚ªÛ≈¬(GOB_STATE_NULL)ø¥¥¯∞… «ÆæÓ¡ÿ¥Ÿ 
	//pPC->SetAction(ACTION_STOP); ¿Ã∞ÊøÏ¥¬ √ ±‚»≠∞° ACTION_NULL(0)¿∏∑Œ µ«æÓ¿÷æÓº≠ ACTION_STOP(0)¿∏∑Œ «ÿ¡÷æÓµµ «ˆ¿Á 
	// m_uiCurActionøÕ µø¿œ«œ±‚∂ßπÆø° ∏Æ≈œ«ÿ¡÷∞Ì state¿ª ∫Ø∞Ê«ÿ¡÷¡ˆ æ ¥¬¥Ÿ
	//pPC->SetAction(ACTION_STOP);
	//pPC->CMovingObject::SetAction(ACTION_STOP);


//#ifdef _DEBUG
	//GetSynchManager()->Dump();
//#endif
	return true;
}

// 3∫–µøæ» ¥Î±‚
// ¥Î±‚ √Îº“µ«∏Èº≠, Lastest save point∑Œ ¿Ãµø
bool CPCMain::Revival(CPC* pPC, UINT iEventTypeID, ITEMNO iConsumeItemNO, TRASH_ITEM* pConsumeItem)
{
	if(!pPC->IsDead()) return false;

	pPC->SetRevivalTime(0);

	bool bPenalty = true;

	// ∆–≥Œ∆º æ»∏‘¥¬ æ∆¿Ã≈€¿ª º“∏«ÿæﬂ«œ¥¬¡ˆ √º≈©
	if(iConsumeItemNO && pConsumeItem && GET_GLOBAL_VALUE(LOGIC_VALUE_DEATH_PENALTY_NO_ITEM))
	{
		// æ∆¿Ã≈€ ªË¡¶
		// ø¯∫ª∞°¡Æø¿±‚
		ITEM tItem = {0,};
		if(pPC->MakeItem(pConsumeItem->iContainerSlot.ContainerType, pConsumeItem->iContainerSlot.SlotIndex, tItem))
		{
			if(tItem.iItemID != GET_GLOBAL_VALUE(LOGIC_VALUE_DEATH_PENALTY_NO_ITEM)) return false;
			if(tItem.iItemNo != iConsumeItemNO) return false;

			CItemInfo* pInfo = GetItemInfoManager()->GetInfo(tItem.iItemID);
			if(!pInfo) return false;

			int iLogType = COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM;
			if(pInfo->m_bCash) iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE;
			if(TrashItem(pPC, pInfo, pConsumeItem, iLogType, pInfo->m_bLog)>0)
			{
				SendPacket_TRASH(pPC, 1, pConsumeItem);
				bPenalty = false;
			}
		}
		else // º≠πˆø° æ¯¥¬µ• ≈¨∂Û¿Ãæ∆Æø° ¿÷¥¬ ∞ÊøÏ¿Ãπ«∑Œ ∆–Ω∫
		{
			// ∑Œ±◊
		}
	}

	// ∫Œ»∞¿Ã»ƒ ¥…∑¬ƒ° ¿˚øÎ
	UpdateStatWhenRevival(pPC, bPenalty);

	// portal 
	return PortalSavePoint(pPC, iEventTypeID);
}

void CPCMain::Revival(CPC* pPC)
{
	if(pPC->IsDead() && !pPC->CheckDoing(DOING_CASHSHOP))
	{
		pPC->SetRevivalTime(0);

//A.	PVP_INDUN.LDT ø°º≠ Ind_Mapin_X, Ind_Mapin_Y ∞™¿ª ∑£¥˝¿∏∑Œ º±≈√«œø© «ÿ¥Á ¿ßƒ°ø°º≠ ∫Œ»∞
//B.	∫Œ»∞ ¿Âº“∑Œ ¿Ãµø Ω√ HP, SP ºˆƒ°∏¶ 100% ∫Ø∞Ê
//i.	«ˆ¿Á Hp = √÷¥Î Hp * 1
//ii.	«ˆ¿Á SP = √÷¥Î Sp * 1
//C.	∫Œ»∞ ¿Âº“∑Œ ¿Ãµø Ω√ ¿⁄Ω≈ø°∞‘ π´¿˚ »ø∞˙ πﬂµø 
//i.	EFFECT ID: 
//D.	∫Œ»∞ »ƒ πŸ∑Œ ¿¸≈ı ∞°¥…

		pPC->SetHP(pPC->GetMaxHP());
		pPC->SetSP(pPC->GetMaxSP());

		int iEffectID = GET_GLOBAL_VALUE(LOGIC_VALUE_PVP_REVIVAL);
		CPCMain::Effect(pPC, pPC, 1, &iEffectID, 1, 1);
		PVPINDUN_POS stIndunPos = {0,};
		CPCMain::GetPVPRandomPos(pPC, &stIndunPos);

		DEST_SPOT Dest = 
		{
			0, 
			stIndunPos.iStageID,
			stIndunPos.iMapGroupID,
			0,
			stIndunPos.fPosX,
			stIndunPos.fPosY,
		};

		CPCMain::OnPortalEvent(pPC,  &Dest);

		// ≈¨∂Û¿Ãæ∆Æ ∆–≈∂ µø±‚»≠
		STATUS_CHANGE tStat[2] = {
			{STATUS_HP,			pPC->GetHP()},
			{STATUS_SP,			pPC->GetSP()},
		};
		CPCMain::SendUpdateStat (pPC, 2, tStat,true);
	}
}
bool CPCMain::PortalSavePoint(CPC* pPC, UINT iEventTypeID)
{
	// ºº¿Ã∫Í∆˜¿Œ∆Æ¥¬ ¿Œ¥¯æ∆¿Ãµ 0π¯(¿œπ›√§≥Œ¿« Ω∫≈◊¿Ã¡ˆµÈ)ø°∏∏ ¡∏¿Á«œπ«∑Œ 0π¯ ¿Œ¥¯¿∏∑Œ ∞Àªˆ«’¥œ¥Ÿ.
	CEvent* pSavePointEvent = GetEventManager()->GetMapEventInfoByMapEventTypeID(EVENT_SAVEPOINT, iEventTypeID, 0);
	if(!pSavePointEvent)
	{
		SC_ERROR("INVALID_SAVE_POINT_ID\n");
		assert(false && "Invalid revival position");

		UINT32 uiItemID = 1;	// LDTªÛ¿« ±‚∫ª ¿Ã∏ÆΩ∫ ºÆ≈æ 
		// ºº¿Ã∫Í∆˜¿Œ∆Æ¥¬ ¿Œ¥¯æ∆¿Ãµ 0π¯(¿œπ›√§≥Œ¿« Ω∫≈◊¿Ã¡ˆµÈ)ø°∏∏ ¡∏¿Á«œπ«∑Œ 0π¯ ¿Œ¥¯¿∏∑Œ ∞Àªˆ«’¥œ¥Ÿ.
		pSavePointEvent = GetEventManager()->GetMapEventInfoByEventID(uiItemID, 0);
		if(!pSavePointEvent)
		{
			SC_ERROR("INVALID_DEFAULT_SAVE_POINT_ID\n");
			assert(false && "Invalid default save point ID");
			return false;
		}
	}

	DEST_SPOT Dest = 
	{
		0, 
		pSavePointEvent->m_MapInfo.uiStageID,
		pSavePointEvent->m_MapInfo.uiMapGroupID,
		pSavePointEvent->m_MapInfo.uiMapID,
		pSavePointEvent->m_PosX,
		pSavePointEvent->m_PosY,
	};

	OnPortalEvent(pPC,  &Dest);

	// 2005.11.25 dhpark ∆¿ø° º”«ÿ¿÷¿∏∏È ∆˜≈ªΩ√ ∆¿ø¯µÈø°∞‘ ¿⁄Ω≈¿« ¡§∫∏∏¶ º€Ω≈«’¥œ¥Ÿ.
	//if(0 < pPC->GetTeamID()) UpdateMemberForTeam(pPC);

	return true;
}


////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.10 rowid
// Note		: ªı ¿Ã∫•∆ÆπÃº« πﬂ∞ﬂ
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_EVENTMISSION_CS_RAISE(CPC* pPC, int iMissionID)
{
	// ªÛ≈¬ ∞ÀªÁ
	if(!pPC->CheckDoing(DOING_CUTIN))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_EVENTMISSION_CS_RAISE() -- if(!pPC->CheckDoing(DOING_CUTIN))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);
		
		SendPacket_EVENTMISSION_SC_RAISE(pPC, DEFAULT_ERROR_ID); // Send To Client
		return;
	}

	// ∫Ì∑œ¡ﬂ¿Œ¡ˆ ∞ÀªÁ
	if(pPC->IsBlock() || pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_EVENTMISSION_CS_RAISE() -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d, IsDead() = %d \n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock(), pPC->IsDead() );
		SC_ERROR(szError);
	
		SendPacket_EVENTMISSION_SC_RAISE(pPC, DEFAULT_ERROR_ID); // Send To Client
		return;
	}

	// ¿Ã∫•∆ÆπÃº«¡§∫∏ ∞ÀªÁ
	CEventMissionInfo* pEventMissionInfo = GetEventMissionManager()->GetInfo(iMissionID);
	if(!pEventMissionInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_EVENTMISSION_CS_RAISE() -- if(!pEventMissionInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iMissionID = %d \n", pPC->GetName(), pPC->GetCharID(), iMissionID);
		SC_ERROR(szError);
		
		SendPacket_EVENTMISSION_SC_RAISE(pPC, DEFAULT_ERROR_ID); // Send To Client
		return;
	}

	// ¿ÃπÃ ºº∆√«— ∞Õ¿Œ¡ˆ ∞ÀªÁ. true∏È ¿ÃπÃ º≥¡§µ» ∞Õ¿”.
	if(pPC->CheckMissionFlag(pEventMissionInfo->m_iMissionFlag))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_EVENTMISSION_CS_RAISE() -- if(pPC->CheckEventMission())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iMissionID = %d \n", pPC->GetName(), pPC->GetCharID(), iMissionID);
		SC_ERROR(szError);
		
		SendPacket_EVENTMISSION_SC_RAISE(pPC, DEFAULT_ERROR_ID); // Send To Client
		return;
	}

	// ¿Ã∫•∆ÆπÃº« ∏Æƒ‚∞ÀªÁ
	if(pPC->CheckRequire(pEventMissionInfo->m_ReqCmd, pEventMissionInfo->m_iReqCount) < LT_COMMAND_NO_ERR)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_EVENTMISSION_CS_RAISE() -- if(pPC->CheckRequire() < LT_COMMAND_NO_ERR) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iMissionID = %d \n", pPC->GetName(), pPC->GetCharID(), iMissionID);
		SC_ERROR(szError);
		
		SendPacket_EVENTMISSION_SC_RAISE(pPC, DEFAULT_ERROR_ID); // Send To Client
		return;
	}

	int iItemCnt = 0;
	DBPCItem tPCItem[MAX_EVENT_MISSION_ITEM] = {0,};

	// 1:ƒ˘Ω∫∆Æ 2: ¿œπ›∫∏ªÛ (æ∆¿Ã≈€/»ø∞˙) ±◊ø‹¿« ∞ÊøÏ¥¬ «√∑°±◊∏∏ ¿˙¿Â«œ∞Ì ΩÕ¿ª∂ß(0)
	if(pEventMissionInfo->m_iMissionType == 1)
	{
		// ƒ˘Ω∫∆Æ¿Œ ∞ÊøÏ¥¬ ∫Ì∑œ√≥∏ÆøÕ πÃº««√∑°±◊º≥¡§¿ª ∆–Ω∫«’¥œ¥Ÿ. ∫Ì∑œ¿∫ ƒ˘Ω∫∆Æ∞° æÀæ∆º≠ «ÿ¡Ÿ∞Õ¿”. ƒ˘Ω∫∆Æ«¸¿∫ «√∑°±◊ º≥¡§ æ¯¿Ω.
		if(!Proc_QUEST_CS_ACCEPT2(pPC, (UINT8)QUEST_ACCEPTTYPE_EVENT, 0,  pEventMissionInfo->m_iQuestID, NULL))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_EVENTMISSION_CS_RAISE() -- if(!Proc_QUEST_CS_ACCEPT2()) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iMissionID = %d \n", pPC->GetName(), pPC->GetCharID(), iMissionID);
			SC_ERROR(szError);

			SendPacket_EVENTMISSION_SC_RAISE(pPC, DEFAULT_ERROR_ID); // Send To Client
			return;
		}
		// º∫∞¯
		SendPacket_EVENTMISSION_SC_RAISE(pPC, 0, iMissionID, pEventMissionInfo->m_iMissionType); // Send To Client
		return;
	}
	else if(pEventMissionInfo->m_iMissionType == 2)
	{
		// ∫∏ªÛæ∆¿Ã≈€¿« DB¡§∫∏∏¶ ºº∆√«’¥œ¥Ÿ. æ∆¿Ã≈€∞ÀªÁ, ΩΩ∑‘∞ÀªÁ
		ITEM arrItem[MAX_EVENT_MISSION_ITEM];
		ZeroMemory(arrItem, sizeof(ITEM)*MAX_EVENT_MISSION_ITEM);

		for(int i=0; i<pEventMissionInfo->m_iItemCount; i++)
		{
			if(0 >= pEventMissionInfo->m_arrItem[i].iItemID) continue;
			CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(pEventMissionInfo->m_arrItem[i].iItemID);
			if(!pItemInfo)  continue;
			arrItem[iItemCnt].iItemID = pEventMissionInfo->m_arrItem[i].iItemID;
			arrItem[iItemCnt].iStackCount = pEventMissionInfo->m_arrItem[i].iStackCount;
			arrItem[iItemCnt].iRare = pEventMissionInfo->m_arrItem[i].iRare;
			arrItem[iItemCnt].iOptPoint = pItemInfo->GetOptPoint();
			MakeItemOption(arrItem[iItemCnt].iItemID, arrItem[iItemCnt].iRare, &arrItem[iItemCnt], pItemInfo);
			iItemCnt++;
		}

		// æ∆¿Ã≈€ºˆ ∞ÀªÁ
		if(iItemCnt != pEventMissionInfo->m_iItemCount)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_EVENTMISSION_CS_RAISE() -- if(iItemCnt != pEventMissionInfo->m_iItemCount) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iMissionID = %d \n", pPC->GetName(), pPC->GetCharID(), iMissionID);
			SC_ERROR(szError);
			
			SendPacket_EVENTMISSION_SC_RAISE(pPC, DEFAULT_ERROR_ID); // Send To Client
			return;
		}

		// DBµ•¿Ã≈Õ ª˝º∫. æ∆¿Ã≈€¿Ã ¿÷¥¬ ∞ÊøÏ∏∏
		if(0 < iItemCnt)
		{
			if(pPC->ReserveContainerSlotItem(iItemCnt, arrItem, tPCItem) != iItemCnt)
			{
				char szError[512] = {0,};
				sprintf(szError, "Proc_EVENTMISSION_CS_RAISE() -- if(pPC->ReserveContainerSlotItem() <= 0) \n");
				SC_ERROR(szError);
				sprintf(szError, "    CharName = %s[%d], iMissionID = %d \n", pPC->GetName(), pPC->GetCharID(), iMissionID);
				SC_ERROR(szError);

				SendPacket_EVENTMISSION_SC_RAISE(pPC, DEFAULT_ERROR_ID); // Send To Client
				return;
			}
		}

		// ¿Ã∆Â∆ÆΩ««‡.
		if(!Effect(pPC, pPC, pEventMissionInfo->m_iEffectCount, pEventMissionInfo->m_arrEffectID, 0,1))
		{
			char szError[512] = {0,};
			sprintf(szError, "SendPacket_EVENTMISSION_SC_RAISE() -- if(!Effect())\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iMissionID = %d \n", pPC->GetName(), pPC->GetCharID(), iMissionID);
			SC_ERROR(szError);
		}
	}

	// √£¿∫ πÃº««√∑°±◊∑Œ º≥¡§
	pPC->SetMissionFlag(pEventMissionInfo->m_iMissionFlag);

	// ∫Ì∑œªÛ≈¬∏¶ º≥¡§«’¥œ¥Ÿ.
	pPC->SetBlock();

	int arrMissionFlag[MAX_EVENT_MISSION_DATA] = {0,};
	pPC->GetMissionFlag(arrMissionFlag);

	//¿Ã∫•∆ÆπÃº« ºˆ«‡ ∑Œ±◊∑Œ ≥≤±Ë
	CPCMain::Log_Char_Etc(pPC,COSPPacket4Log::LOG_CHAR_ETC::EVENT_MISSION,NULL, iMissionID);

	// Send To DB   ƒ˘Ω∫∆Æ∏¶ ¡¶ø‹«— Send To Client ¥¬ ds ¿Ã»ƒø° «—¥Ÿ
	SendPacket_EVENTMISSION_SD_RAISE(pPC, iMissionID, pEventMissionInfo->m_iMissionType, pEventMissionInfo->m_iMissionFlag, arrMissionFlag, iItemCnt, tPCItem);
}

void CPCMain::SendPacket_EVENTMISSION_SC_RAISE(CPC* pPC, GLOBAL_STRING_ID iErrorMsg, int iMissionID, UINT8 iMissionType, int iMissionFlag, UINT8 byItemCnt, CONTAINER_ITEM tItem[])
{
	CPacketComposer packet(EVENTMISSION_SC_RAISE);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(iErrorMsg);
	if(iErrorMsg == 0)
	{
		packet.PushBack(iMissionID);
		packet.PushBack(iMissionType);
		packet.PushBack(iMissionFlag);
		packet.PushBack(byItemCnt);
		for(int i=0; i<byItemCnt; i++)
		{
			packet.PushBack(&tItem[i], sizeof(CONTAINER_ITEM));
		}
	}
	SENDPACKET2(pPC, packet);
}

// ¿Ã∫•∆ÆπÃº« πﬂ∞ﬂ(To DB)
//EVENTMISSION_SD_RAISE,
// INSTANCE_ID		InstanceID;			// PC¿« ≈∞
// USERID			UserID;				// User¿« DB≈∞
// CHARID			CharID;				// PC¿« DB≈∞
// int				iMissionID;			// ¿Ã∫•∆ÆπÃº«æ∆¿Ãµ
// UINT8			iMissionType;		// ¿Ã∫•∆ÆπÃº«≈∏¿‘
// int				iMissionFlag;		// ¿Ã∫•∆ÆπÃº««√∑°±◊
// int				arrMissionFlag[];	// ¿Ã∫•∆ÆπÃº«µ•¿Ã≈Õ
// int				iItemCnt;			// ∫∏ªÛøÎ DBæ∆¿Ã≈€ ¡§∫∏ ∞≥ºˆ
// DBPCItem			stDBPCItem;			// ∫∏ªÛøÎ DBæ∆¿Ã≈€ ¡§∫∏
// DBPCItem			stDBPCItem;			// ∫∏ªÛøÎ DBæ∆¿Ã≈€ ¡§∫∏
// DBPCItem			stDBPCItem;			// ∫∏ªÛøÎ DBæ∆¿Ã≈€ ¡§∫∏
// ...									// ∫∏ªÛøÎ DBæ∆¿Ã≈€ ¡§∫∏ ∞≥ºˆ∏∏≈≠
void CPCMain::SendPacket_EVENTMISSION_SD_RAISE(CPC* pPC, int iMissionID, UINT8 iMissionType, int iMissionFlag, int arrMissionFlag[], 
											   int iItemCount,  DBPCItem tPCItem[])
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(EVENTMISSION_SD_RAISE);
	pMsg->PushBack(pPC->GetID());
	pMsg->PushBack(pPC->GetUserID());
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(iMissionID);
	pMsg->PushBack(iMissionType);
	pMsg->PushBack(iMissionFlag);
	pMsg->PushBack(arrMissionFlag, sizeof(int)*MAX_EVENT_MISSION_DATA);
	pMsg->PushBack(iItemCount);
	for(int i=0; i<iItemCount; i++)
	{
		pMsg->PushBack(&tPCItem[i], sizeof(DBPCItem));
	}
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

//  ∏ÆΩ∫∆Æ
// EVENTMISSION_SC_LIST,
// GU_ID			ObjectGUID;		// ∞‘¿”ø¿∫Í¡ß∆Ææ∆¿Ãµ
// int				arrMissionFlag[];	// πÃº««√∑°±◊µ•¿Ã≈Õ
void CPCMain::SendPacket_EVENTMISSION_SC_LIST(CPC* pPC)
{
	int arrMissionFlag[MAX_EVENT_MISSION_DATA] = {0,};
	pPC->GetMissionFlag(arrMissionFlag);

	CPacketComposer packet(EVENTMISSION_SC_LIST);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(arrMissionFlag, sizeof(int)*MAX_EVENT_MISSION_DATA);
	SENDPACKET2(pPC, packet);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.10.07 dhpark
// Note		: ¿Ã∫•∆ÆπÃº« πﬂ∞ﬂ
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_EVENTMISSION_SD_RAISE(INSTANCE_ID InstanceID, USERID UserID, CHARID CharID, int iMissionID, UINT8 iMissionType, int iMissionFlag, int* pEventMission, int iItemCnt, DBPCItem* pDBPCItem)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_EVENTMISSION_SD_RAISE() -- if(!pGameDB)\n");
		SC_ERROR(szError);
		assert(pGameDB);
		return;
	}

	UINT8 uiResult = pGameDB->Ex_EventMission_Raise(UserID, CharID, pEventMission, pDBPCItem);
	if(!uiResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_EVENTMISSION_SD_RAISE() -- if(!uiResult)\n");
		SC_ERROR(szError);
		sprintf(szError, "    InstanceID = %d, UserID = %d, CharID = %d, iMissionID = %d \n", InstanceID, UserID, CharID, iMissionID);
		SC_ERROR(szError);
	}

	SendPacket_EVENTMISSION_DS_RAISE(InstanceID, uiResult, iMissionID, iMissionType, iMissionFlag, iItemCnt, pDBPCItem);
}

// ¿Ã∫•∆ÆπÃº« πﬂ∞ﬂ ∞·∞˙(From DB)
//EVENTMISSION_DS_RAISE,
// INSTANCE_ID		InstanceID;			// PC¿« ≈∞
// UINT8			uiResult;			// º∫∞¯/Ω«∆–
// int				iMissionID;			// ¿Ã∫•∆ÆπÃº«æ∆¿Ãµ
// UINT8			iMissionType;		// ¿Ã∫•∆ÆπÃº«≈∏¿‘
// int				iMissionFlag;		// ¿Ã∫•∆ÆπÃº««√∑°±◊
// int				iItemCnt;			// ∫∏ªÛøÎ DBæ∆¿Ã≈€ ¡§∫∏ ∞≥ºˆ
// DBPCItem			stDBPCItem;			// ∫∏ªÛøÎ DBæ∆¿Ã≈€ ¡§∫∏
// DBPCItem			stDBPCItem;			// ∫∏ªÛøÎ DBæ∆¿Ã≈€ ¡§∫∏
// DBPCItem			stDBPCItem;			// ∫∏ªÛøÎ DBæ∆¿Ã≈€ ¡§∫∏
// ...									// ∫∏ªÛøÎ DBæ∆¿Ã≈€ ¡§∫∏ ∞≥ºˆ∏∏≈≠
void CPCMain::SendPacket_EVENTMISSION_DS_RAISE(INSTANCE_ID InstanceID, UINT8 uiResult, int iMissionID, UINT8 iMissionType, int iMissionFlag, int iItemCnt, DBPCItem* pDBPCItem)
{
	CPacketComposer packet(EVENTMISSION_DS_RAISE);
	packet.PushBack(InstanceID);
	packet.PushBack(uiResult);
	packet.PushBack(iMissionID);
	packet.PushBack(iMissionType);
	packet.PushBack(iMissionFlag);
	packet.PushBack(iItemCnt);
	for(int i=0; i<iItemCnt; i++)
	{
		packet.PushBack(&pDBPCItem[i], sizeof(DBPCItem));
	}
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.10.07 dhpark
// Note		: ¿Ã∫•∆ÆπÃº« πﬂ∞ﬂ ∞·∞˙
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_EVENTMISSION_DS_RAISE(CPC* pPC, UINT8 uiResult, int iMissionID, UINT8 iMissionType, int iMissionFlag, int NumOfItem, DBPCItem tDBPCItem[])
{
	// ∫Ì∑œªÛ≈¬∏¶ «ÿ¡¶«’¥œ¥Ÿ.
	pPC->UnsetBlock();

	if(!uiResult) // Ω«∆–
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_EVENTMISSION_DS_RAISE() -- if(!uiResult) *** Fatal Error ***\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iMissionID = %d\n", pPC->GetName(), pPC->GetCharID(), iMissionID);
		SC_ERROR(szError);
		
		SendPacket_EVENTMISSION_SC_RAISE(pPC, DEFAULT_ERROR_ID);
		return;
	}

	CONTAINER_ITEM		tContainerItem[MAX_EVENT_MISSION_ITEM];
	ZeroMemory(tContainerItem, sizeof(CONTAINER_ITEM)*MAX_EVENT_MISSION_ITEM);

	// æ∆¿Ã≈€ ¡÷±‚
	for(int i = 0; i< NumOfItem ; ++i)
	{
		int iCreateCount = tDBPCItem[i].ItemData.iStackCount;

		CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(tDBPCItem[i].ItemData.iItemID);
		if(pItemInfo)
		{
			CItem *pItem = pPC->GetItem((CONTAINER_TYPE)tDBPCItem[i].ContainerInfo.ContainerType, (UINT8)tDBPCItem[i].ContainerInfo.SlotIndex);
			if(pItem)
			{
				// ∞ªΩ≈.
				if(pItem->GetItemNo() == tDBPCItem[i].ItemData.iItemNo)
				{	
					iCreateCount = iCreateCount - pItem->GetStackNow();
				}
			}

			if(pPC->SetItemInfo(&tDBPCItem[i]))
			{
				if(pItemInfo->m_bCash)
				{
					// *** πÃ∞· ***
					Logging_CashItem(pPC, &tDBPCItem[i].ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_EVENTMISSION_ITEM, iCreateCount, 0,0,NULL);
				}
				else
				{
					// *** πÃ∞· ***
					Logging_Item(pPC, &tDBPCItem[i].ItemData, COSPPacket4Log::LOGTYPE_ITEM::EVENTMISSION_ITEM, iCreateCount);
				}
			}
		}
		pPC->MakeContainerItem((CONTAINER_TYPE)tDBPCItem[i].ContainerInfo.ContainerType, (UINT8)tDBPCItem[i].ContainerInfo.SlotIndex, &tContainerItem[i]);
	}

	SendPacket_EVENTMISSION_SC_RAISE(pPC, 0, iMissionID, iMissionType, iMissionFlag, (UINT8)NumOfItem, tContainerItem);
}


////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.10.11 dhpark
// Note		: ¿Ã∫•∆ÆπÃº««√∑°±◊ º≥¡§ø©∫Œ
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckHaveEventMissionFlag(CPC* pPC, int iMissionFlag)
{
	return pPC->CheckMissionFlag(iMissionFlag);
}

bool CPCMain::CheckEventMaxPC(CEvent* pEvent)
{
	// ≤ª «¥´ÀÕµ„ ¬º˛
	if (pEvent->m_iType != EVENT_PORTAL)
		return true;

	// ’“≤ªµΩƒø±Í
	DEST_SPOT* pDest= GetPortalInfoManager()->GetSpotInfo(pEvent->m_iTypeID);
	if (NULL == pDest) 
		return true;

	// »°…Ë÷√
	CMapSetting* pMapSetting	= GetMapManager()->FindMapSetting((UINT32)pDest->stageID, (UINT32)pDest->mapGroupID);
	if (NULL == pMapSetting)
		return true;
	
	// ≤ªœﬁ÷∆»À ˝
	if (pMapSetting->m_uiMaxNum == 0)
		return true;

	CSynchMap*	pSynchMap		= GetSynchManager()->GetSynchMap((UINT32)pDest->stageID, (UINT32)pDest->mapGroupID, 0);
	if (NULL == pSynchMap)
		return true;

	if (pSynchMap->GetPCCount() < pMapSetting->m_uiMaxNum)
		return true;

	return false;
}

GLOBAL_STRING_ID CPCMain::CheckEventLimit(CEvent* pEvent)
{
	GLOBAL_STRING_ID ErrorID	= DEFAULT_ERROR_ID;

	// ≤ª «¥´ÀÕµ„ ¬º˛
	if (pEvent->m_iType != EVENT_PORTAL)
		return 0;

	// ’“≤ªµΩƒø±Í
	DEST_SPOT* pDest= GetPortalInfoManager()->GetSpotInfo(pEvent->m_iTypeID);
	if (NULL == pDest) 
		return 0;

	// »°…Ë÷√
	CMapSetting* pMapSetting	= GetMapManager()->FindMapSetting((UINT32)pDest->stageID, (UINT32)pDest->mapGroupID);
	if (NULL == pMapSetting)
		return 0;
	
	time_t				tmCurTime			= time(&tmCurTime);
	struct tm*			t					=  localtime(&tmCurTime);
	UINT32				uTime				= t->tm_hour*100 + t->tm_min;

	if (pMapSetting->m_uiCheckTime != 0)
	{
		if (!pMapSetting->CheckOpenOfTime(uTime))
		{
			// ≤ª‘⁄ø™∑≈ ±º‰
			return 14000002;
		}
	}

	CSynchMap*	pSynchMap		= GetSynchManager()->GetSynchMap((UINT32)pDest->stageID, (UINT32)pDest->mapGroupID, 0);

	// ≤ªœﬁ÷∆»À ˝
	if (pMapSetting->m_uiMaxNum > 0 && NULL != pSynchMap)
	{
		if (pSynchMap->GetPCCount() >= pMapSetting->m_uiMaxNum)
		{
			// “—æ≠¥ÔµΩµÿÕº◊Ó¥Û»À ˝
			return 14000000;
		}
	}
	return 0;
}

