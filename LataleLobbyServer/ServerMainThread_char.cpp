// ServerMainThread_Char.cpp

#include "stdafx.h"
#include "ServerMainThread.h"

#include "LT_Error.h"

#include "ODBC4AccountDB.h"
#include "ODBC4GameDB.h"

#include "Util.h"
#include "PacketID.h"

#include <list>
using namespace std;

#include "../LataleGameLogic/ItemStruct.h"
#include "CheckValidation.h"

#include "../LataleGameLogic/CreateAvatarInfoManager.h"

#include "../Common/ServerLog.h"

#include "PacketComposer2.h"

extern SERVER_ID g_ServerID;
extern WORLD_ID	g_WorldID;

extern CConnectorLBS2MS	g_Connector2MS;
extern int g_iOSPMode;


#include "packetID4GM.h"
#include "../Common/OnlineUserInfo.h"
#include "../common/ServerStatistics.h"

#include "../LataleMapLoader/SPLocalizeManager.h"
#include "../LataleGameLogic/Localize.h"

#define ISVALID_USERID(X) (X>0)

bool CServerMainThread::CheckHaveCashItem(CServerMainThread* pThis,CHARID uiCharID)
{
	if(!pThis) return false;

	UINT8 byHaveCashItem = 0;

	pThis->m_GameDB.CheckHaveCashItem(uiCharID, (UINT8)INVENTORY_EQUIP, byHaveCashItem);
	if(byHaveCashItem) return true;

	pThis->m_GameDB.CheckHaveCashItem(uiCharID, (UINT8)INVENTORY_CONSUME, byHaveCashItem);
	if(byHaveCashItem) return true;

	pThis->m_GameDB.CheckHaveCashItem(uiCharID, (UINT8)INVENTORY_ETC, byHaveCashItem);
	if(byHaveCashItem) return true;

	pThis->m_GameDB.CheckHaveCashItem(uiCharID, (UINT8)INVENTORY_EVENT, byHaveCashItem);
	if(byHaveCashItem) return true;

	pThis->m_GameDB.CheckHaveCashItem(uiCharID, (UINT8)INVENTORY_PET, byHaveCashItem);
	if(byHaveCashItem) return true;

	pThis->m_GameDB.CheckHaveCashItem(uiCharID, (UINT8)INVENTORY_HOUSING, byHaveCashItem);
	if(byHaveCashItem) return true;

	pThis->m_GameDB.CheckHaveCashItem(uiCharID, (UINT8)FIGURE_EQUIP, byHaveCashItem);
	if(byHaveCashItem) return true;

	pThis->m_GameDB.CheckHaveCashItem(uiCharID, (UINT8)FIGURE_FASHION, byHaveCashItem);
	if(byHaveCashItem) return true;

	pThis->m_GameDB.CheckHaveCashItem(uiCharID, (UINT8)FIGURE_BASIC, byHaveCashItem);
	if(byHaveCashItem) return true;

	pThis->m_GameDB.CheckHaveCashItem(uiCharID, (UINT8)FIGURE_PET, byHaveCashItem);
	if(byHaveCashItem) return true;

	// 우편으로 수신한 아이템 검사. 현재는 99. 아직 확정되지 않아서 상수를 입력합니다. ^^;
	pThis->m_GameDB.CheckHaveCashItem(uiCharID, (UINT8)99, byHaveCashItem);
	if(byHaveCashItem) return true;

	return false;
}


DEFINE_PACKET_PROC(PROTOCOL_CS_START_RES)
{
	GLOBAL_STRING_ID itemID = DEFAULT_ERROR_ID;
	UINT8	uiStartDataLen = 0;
	GETVALUE(uiStartDataLen);
//
//#ifdef _USING_NPROTECT
//
//	if(g_iCheckNProtectAuthAnswer)
//	{
//		GG_AUTH_DATA authData = {0,};
//
//		itemID = 7000004;
//
//		if(uiStartDataLen == sizeof(GG_AUTH_DATA))
//		{
//			GETDATA(&authData,sizeof(GG_AUTH_DATA));
//#if 0		
//			//if(pSessionContext && pSessionContext->pCSA)
//			//{
//			//	pSessionContext->pCSA->m_AuthAnswer = authData;
//			//	DWORD dwRet = pSessionContext->pCSA->CheckAuthAnswer();
//			//	if(dwRet == 0)
//			//	{
//			//		// success
//			//		itemID = 0;
//			//	}
//			//}
//#else
//			if(pSessionContext)
//			{
//				pSessionContext->csa.m_AuthAnswer = authData;
//				DWORD dwRet = pSessionContext->csa.CheckAuthAnswer();
//				if(dwRet == 0)
//				{
//					// success
//					itemID = 0;
//				}
//			}
//#endif
//
//		}
//	}
//	else
//	{
//		itemID = 0;
//	}
//#else
	itemID = 0;
//#endif

	SENDPACKET_WITH_SENDQUEUE_BEGIN(PROTOCOL_SC_START)
		packet << itemID;
	SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
}
DEFINE_PACKET_END()


// 게임서버에 유저가 로그인한다고 알립니다.(로그인, 로비, 게임)
DEFINE_PACKET_PROC(USER_CS_IN)
{
	UINT32		uiUserID;
	PASSPORT	uiPassport;

	GETVALUE(uiUserID);
	GETVALUE(uiPassport);

	DECLARE_VAR(TCHAR,szIP,LEN_IP);
	GETDATA(szIP,LEN_IP);

	// PLAYSTEP_AUTH 일때만 USERIN_TYPE_CREATE 로 설정합니다. (로그인과정으로 들어온경우)
	UINT8 byType = USERIN_TYPE_UPDATE;
	if(PLAYSTEP_INIT == pSessionContext->GetProcessStep())
	{
		byType = USERIN_TYPE_UPDATE;
	}
	else // 그외의 상태이면 무시합니다.
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_CS_IN) -- if(PLAYSTEP_INIT != pSessionContext->GetProcessStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, uiSessionID = %u\n", uiUserID, pSessionContext->GetSessionID());
		SC_ERROR(szError);
		return;
	}

	// uiSessionID 검사
	ONLINE_USER_INFO* pUser = GetUserManager()->Find(pSessionContext->GetSessionID());
	if(pUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_CS_IN) -- if(pUser) by pSessionContext->GetSessionID()\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, uiSessionID = %u\n", uiUserID, pSessionContext->GetSessionID());
		SC_ERROR(szError);

		// 에러 송신
		GLOBAL_STRING_ID uiErrorID = DEFAULT_ERROR_USERIN;
		SENDPACKET_WITH_SENDQUEUE_BEGIN(USER_SC_IN)
			packet << uiErrorID;
		SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
		return;
	}

	// uiUserID 검사
	pUser = GetUserManager()->FindByUserID(uiUserID);
	if(pUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_CS_IN) -- if(pUser) by uiUserID\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, uiSessionID = %u\n", uiUserID, pSessionContext->GetSessionID());
		SC_ERROR(szError);

		// 에러 송신
		GLOBAL_STRING_ID uiErrorID = DEFAULT_ERROR_USERIN;
		SENDPACKET_WITH_SENDQUEUE_BEGIN(USER_SC_IN)
			packet << uiErrorID;
		SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
		return;
	}

	ONLINE_USER_INFO stUser = {0,};

	stUser.usPeerPort = 0;
	_tcsncpy(stUser.szPeerIPAddress,pSessionContext->GetIP(),LEN_IP);

	stUser.uiWorldID = g_WorldID;
	stUser.uiServerID = g_ServerID;
	stUser.uiUserID = uiUserID;
	time(&stUser.tmConnectDateTime);
	stUser.uiSessionID = pSessionContext->GetSessionID();
	stUser.pSessionContext = pSessionContext;
	stUser.uiPassport = uiPassport;

	CPacketComposer packet(USER_GM_IN);
	//packet << byType; // 삭제됨
	packet.PushBack(&stUser, sizeof(ONLINE_USER_INFO));
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()

// 게임서버에 유저가 이동한다고 알립니다.(로그인->로비, 로비->게임, 게임->게임, 게임->로그인, 로비->로그인)
DEFINE_PACKET_PROC(USER_CS_MOVE)
{
	UINT16 wDstServerID;

	GETVALUE(wDstServerID);

	// PLAYSTEP_MOVE 상태를 검사하여 USER_CS_MOVE패킷이 여러번오는것을 막습니다.
	if(PLAYSTEP_MOVE <= pSessionContext->GetProcessStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_CS_MOVE) -- if(PLAYSTEP_MOVE <= pSessionContext->GetProcessStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiSessionID = %u\n", pSessionContext->GetSessionID());
		SC_ERROR(szError);
		return;
	}

	ONLINE_USER_INFO* pUser = GetUserManager()->Find(pSessionContext->GetSessionID());
	if(!pUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_CS_MOVE) -- if(!pUser) by pSessionContext->GetSessionID()\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiSessionID = %u\n", pSessionContext->GetSessionID());
		SC_ERROR(szError);

		// 에러 송신
		GLOBAL_STRING_ID uiErrorID = DEFAULT_ERROR_USERIN;

		SENDPACKET_WITH_SENDQUEUE_BEGIN(USER_SC_MOVE)
			packet << uiErrorID;
		SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
		return;
	}

	// 이동상태로 설정합니다.
	pSessionContext->SetProcessStep(PLAYSTEP_MOVE);

	// 이동할 서버아이디 설정
	pUser->wDstServerID = wDstServerID;

	// 송신
	CPacketComposer packet(USER_GM_MOVE);
	packet << pUser->uiUserID;
	packet << pUser->uiServerID;
	packet << pUser->uiSessionID;
	packet << pUser->wDstServerID;
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHAR_CS_GETLIST)
{
	RESULTCODE resultCode = LT_NO_ERROR;

	WORLD_ID worldID = 0; // 사용 금지
	USERID	userID = 0;
	DECLARE_VAR(TCHAR,szID,MAX_LEN_ID);

	GETVALUE(userID);
	GETVALUE(worldID); // 사용 금지

	GETDATA(szID,MAX_LEN_ID);
	//Trim(szID);

	DECLARE_VAR(TCHAR,szIDFromDB,MAX_LEN_ID);
	if(!pThis->m_AccountDB.GetMemberID(userID,szIDFromDB,resultCode))
	{
		ErrorLog("CHAR_CS_GETLIST : GetMemberID() failed. : [%u][%s]\n",userID,szID);
		return;
	}

	//Trim(szIDFromDB);
	if(_tcsnicmp(szID,szIDFromDB,MAX_LEN_ID) != 0)
	{
		ErrorLog("CHAR_CS_GETLIST :[%s]!=[%s]\n",szIDFromDB,szID);
		//return;
	}

	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);

	// 접속 로그 남김
	Log_Connect(szID,"-",szIPAddress,true,true);

	// Setting a peer information
	//{
		pSessionContext->SetID(szID);
	//}

	UINT8			numOfChars = 0;
	CHARACTER_INFO2	charInfos[MAX_CHAR_NUM] = {0,};
	CONTAINER_ITEM_LIST tFigureList;
	UINT8 arrNewbi[MAX_CHAR_NUM] = {0,};
	TIMESTAMP_STRUCT CurrTime = {0,	};
	
	SENDPACKET_WITH_SENDQUEUE_BEGIN(CHAR_SC_GETLIST)

	if(ISVALID_USERID(userID) && !pThis->m_GameDB.GetCharList(userID, numOfChars, charInfos, arrNewbi, CurrTime))
	{
		resultCode = LT_ERROR_FAILED;
		packet << resultCode;
	}
	else
	{
		packet << resultCode;

		// Name,Type,Lv + BaseEquip + BaseFashion

		packet << numOfChars;

		for(int i=0;i<numOfChars;++i)
		{
			
			packet.PushBack((TCHAR*)&charInfos[i],sizeof(charInfos[i]));

			//////////////////////////////////////////////////////////////////////////
			//
			// Item Section Start
			//


			// 아이템
			DBPCItem tDBPCItem = {0,};
			CONTAINER_ITEM tContainerItem ;

			//memset(&tDBPCItem, 0, sizeof(tDBPCItem));
			//memset(&tContainerItme, 0, sizeof(tContainerItem));

			
			CLASS_ID classID;
			CHARID uiCharID  = 0;// (charInfos[i].BaseInfo.uiGlobalID & 0xFFFFFFFF );
			GetLocalID(charInfos[i].BaseInfo.uiGlobalID,classID,uiCharID);
			tFigureList.clear();

#ifdef _DEBUG
			DebugPrint("CharName=[%s] CharID=[%u]\n",charInfos[i].BaseInfo.szName,uiCharID);
#endif


			if(pThis->m_GameDB.GetCharFigureInfo2(uiCharID, tDBPCItem))
			{
				while(pThis->m_GameDB.Fetch())
				{
					memset(&tContainerItem, 0, sizeof(tContainerItem));
					tContainerItem.SlotInfo.ContainerType = (CONTAINER_TYPE)tDBPCItem.ContainerInfo.ContainerType;
					tContainerItem.SlotInfo.SlotIndex = (SLOT_INDEX)tDBPCItem.ContainerInfo.SlotIndex;

					tContainerItem.Item.iItemID		= tDBPCItem.ItemData.iItemID;
					tContainerItem.Item.iStackCount	= tDBPCItem.ItemData.iStackCount;
					tContainerItem.Item.iRare		= tDBPCItem.ItemData.iRare;
					//tContainerItem.Item.iDuration	= tDBPCItem.ItemData.iDuration;
					//tContainerItem.Item.iDurability	= tDBPCItem.ItemData.iDurability; // 2005. 8. 1 제거
					//ContainerItem.ITEM.iOpt

					// 2006.11.02 dhpark 유효기간만료아이템에 대한 처리를 위해서 더 많은 정보를 읽어옵니다.
					if(tDBPCItem.ItemData.iTimeType == 1) // 정액제인 경우 남은 시간 제계산
					{
						tm tmStartTime = {
								tDBPCItem.ItemData.StartTime.second,
								tDBPCItem.ItemData.StartTime.minute,
								tDBPCItem.ItemData.StartTime.hour,
								tDBPCItem.ItemData.StartTime.day,
								tDBPCItem.ItemData.StartTime.month-1, // 2008.03.11 dhpark 0 ~ 11까지의 범위를 가지게 수정함.
								tDBPCItem.ItemData.StartTime.year-1900,0,0
						};

						tm tmCurrTime = {
								CurrTime.second,
								CurrTime.minute,
								CurrTime.hour,
								CurrTime.day,
								CurrTime.month-1, // 2008.03.11 dhpark 0 ~ 11까지의 범위를 가지게 수정함.
								CurrTime.year-1900,0,0
						};

						time_t tStartTime = mktime(&tmStartTime);
						time_t tEndTime = tStartTime + tDBPCItem.ItemData.iLifeTime;
						time_t tCurrTime = mktime(&tmCurrTime);

						// 남은 시간재계산
						if(tCurrTime < tEndTime )
							tDBPCItem.ItemData.iLifeTime = tEndTime - tCurrTime;
						else 
							tDBPCItem.ItemData.iLifeTime = 0;
					}
					tContainerItem.Item.iLifeTime		= tDBPCItem.ItemData.iLifeTime;

					tFigureList.push_back(tContainerItem);
				}
			}

	
			// 아이템
			packet.PushBack((UINT16)tFigureList.size());
			if(tFigureList.size() > 0)
			{

				CONTAINER_ITEM_ITOR itrCurr = tFigureList.begin();

				while(itrCurr != tFigureList.end())
				{
					CONTAINER_ITEM tContItem = (*itrCurr);

					packet.PushBack((TCHAR*)&tContItem,sizeof(CONTAINER_ITEM));

					++itrCurr;
				}
			}

			// 2006.05.11 dhpark 인트로동영상을 보여줄때 용합니다.
			// 2006.11.14 dhpark 국가별 프롤로그 사용불가에 따른 처리
			if(GetLocalizationManager()->GetFlag(LOCAL_DEFINE_PROLOG))
			{
				arrNewbi[i] = 0;
			}
			packet << arrNewbi[i];
		}
		// Item Section End
	}
	SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHAR_CS_CREATE)
{
	RESULTCODE resultCode = LT_ERROR_FAILED;

	CHARACTER_INFO2	charInfo = {0,};
	CHAR_FIGURE charFigure = {0,};
	WORLD_ID worldID;	// 사용 금지
	
	GETVALUE(worldID);	// 사용 금지
	GETDATA(&charInfo,sizeof(CHARACTER_INFO2));
	GETDATA(&charFigure,sizeof(CHAR_FIGURE));

	if(!ISVALID_USERID(charInfo.uiUserID))
	{
		goto Error;
		return;
	}

	CHARID	uiCharID = 0;
	DECLARE_VAR(TCHAR,szCharName,MAX_LEN_NAME);
	_tcsncpy(szCharName,charInfo.BaseInfo.szName,LEN_NAME);

	if(CT_KOREA == GetLocalizationManager()->GetFlag(LOCAL_DEFINE_NATION))
	{
		// charName상에 mask된 문자가 있는지 확인
		if(!CheckMaskString(szCharName))
		{
			resultCode = LT_ERROR_INVALID_CHARACTER;
			goto Error;
		}
	}

	if(!CHECK_LEN_CHARNAME(_tcslen(szCharName)))
	{
		resultCode = LT_ERROR_LEN_CHARNAME;
		goto Error;
	}	
	DECLARE_VAR(TCHAR,szID,MAX_LEN_ID);
	if(_tcslen(pSessionContext->GetID()) < 1)
		_stprintf(szID,"%d",charInfo.uiUserID); // *** 주의 : 유저번호를 아이디처럼 사용하고 있음.
	else
		_tcsncpy(szID,pSessionContext->GetID(),MAX_LEN_ID);

	resultCode = LT_ERROR_FAILED;

	pThis->m_AccountDB.CheckAndRegisterCharName(szID,szCharName,resultCode);
	if(resultCode != LT_NO_ERROR)
	{
		goto Error;
		return;
	}

	resultCode = LT_NO_ERROR;

	UINT id = 0;
	int gender = (charInfo.uiSex == 1)?MALE:FEMALE;
	
	for(int i=FIGURE_BASIC_UNDER_SHIRT;i<FIGURE_BASIC_MAX;++i)
	{
		id = (UINT)charFigure.FIGURE[i];

		resultCode = (RESULTCODE)GetCreateAvatarInfoManager()->IsWearable(id,gender);
		if(resultCode != LT_NO_ERROR)
		{
			DebugPrint("IsWearable() == false. ID=[%d] Gender=[%d] \n",id,gender);
			break;
		}
	}

	// 캐릭터 디비 정보 만들기
	CREATION_INFO tCreateInfo;
	memset(&tCreateInfo,0,sizeof(CREATION_INFO));
	int iError = GetCreateAvatarInfoManager()->MakeChar(charInfo, tCreateInfo);
	if(iError)
	{
		char szError[512] = {0,};
		sprintf(szError, "*** CHAR_CS_CREATE : MakeChar() iError = %d, Account = %s, charName = %s\n", iError, szID,szCharName);
		SC_ERROR(szError);
		goto Error;
	}

	// 캐릭터 아이템 디비정보 만들기.
	DBPCItem tDBItem[FIGURE_BASIC_MAX] ;
	ZeroMemory(tDBItem, sizeof(DBPCItem)*FIGURE_BASIC_MAX);
	
	iError = GetCreateAvatarInfoManager()->MakeCharFigureItem(charFigure, tDBItem);
	if(iError)
	{
		/** Logging */
	}

	//////////////////////////////////////////////////////////////////////////
	//
	// DB 작업 하기.

	// Set Default Game Options
	//{
	tCreateInfo.CharInfo.iGameOptions = SSO_DEFAULT;
	//}

	// 캐릭터 기본정보 
	if(resultCode == LT_NO_ERROR && !pThis->m_GameDB.CreateChar(g_WorldID,charInfo.uiUserID, resultCode, &tCreateInfo.CharInfo))
	{
		resultCode = resultCode;	//LT_ERROR_DBERROR;

		ErrorLog("CHAR_CS_CREATE : FAILED : [%s][%s][%d] \n",tCreateInfo.CharInfo.szName,szID,resultCode);

		pThis->m_AccountDB.UnregisterCharName(szCharName);
	}
	
	if(resultCode == LT_NO_ERROR)
	{
		// Increase PC count 
		if(!pThis->m_AccountDB.IncreasePCCount(g_WorldID,charInfo.uiUserID,resultCode))
		{
			//resultCode = LT_ERROR_DBERROR;
			SC_ERROR("IncreasePCCount() failed.\n");
		}

		// dbAccount.dbp.CharInfo에 생성 캐릭터 정보 추가 ==> Web 단에서 참조하게됨
		//if(g_iOSPMode == SITE_ACTOZ || g_iOSPMode == SITE_BUDDYBUDDY)
		{
			if(!pThis->m_AccountDB.CharInfo_InsertChar(charInfo.uiUserID,g_WorldID,tCreateInfo.CharInfo.szName,tCreateInfo.CharInfo.uiClass,tCreateInfo.CharInfo.Sex,resultCode))
			{
				SC_ERROR("CharInfo_InsertChar() failed\n");
			}
		}

		uiCharID = tCreateInfo.CharInfo.uiCharID;

		// 아이템
		for(UINT iSlot = 0 ; FIGURE_BASIC_MAX > iSlot;++iSlot)
		{
			if(tDBItem[iSlot].ItemData.iItemID > 0)
			{
				pThis->m_GameDB.ExAddPCItem2(charInfo.uiUserID, tCreateInfo.CharInfo.uiCharID, tDBItem[iSlot]);	
			}
		}

		for(int i = 0; i < CREATION_INFO_MAX_ITEM ; ++i)
		{
			if(tCreateInfo.Items[i].ItemData.iItemID > 0)
			{
				pThis->m_GameDB.ExAddPCItem2(charInfo.uiUserID, tCreateInfo.CharInfo.uiCharID, tCreateInfo.Items[i]);
			}
		}

		// Skill
		for(int i=0; i<CREATION_INFO_MAX_SKILL; ++i)
		{
			if(tCreateInfo.Skills[i].iSkillID > 0)
			{
				//////////////////////////////////////////////////////////////////////////
				// 2006 1 11 기획팀과 초기데이타 세팅 결정..
				// tCreateInfo.Skills[i].iSkillLv : baseLv
				// 스킬 초기화시 삭제유무 설정: 삭제하지않고 유지(1로 세팅)
	
				pThis->m_GameDB.ExSetPCSkill(
					tCreateInfo.CharInfo.uiCharID, 
					tCreateInfo.Skills[i], 
					tCreateInfo.Skills[i].iSkillLv,
					1,
					tCreateInfo.CharInfo.iSkillFreePoint);
			}

		}

		// appended by hoshim at 2005/10/15
		// 해당 캐릭터의 기본 QuickSlot 정보 설정
		if(!pThis->m_GameDB.ExSetPCQuickSlot(tCreateInfo.CharInfo.uiCharID, tCreateInfo.QuickSlot))
		{
			SC_ERROR("m_GameDB::ExSetPCQuickSlot() failed\n");
		}
	}

	SENDPACKET_WITH_SENDQUEUE_BEGIN(CHAR_SC_CREATE)
	packet.PushBack(resultCode);
	if(resultCode == LT_NO_ERROR)
		packet.PushBack(uiCharID);
	SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
	return;

Error:
	SENDPACKET_WITH_SENDQUEUE_BEGIN(CHAR_SC_CREATE)
		packet.PushBack(resultCode);
	SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
	return;
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(CHAR_CS_CHECK_CHARNAME)
{
	RESULTCODE resultCode = LT_ERROR_FAILED;
	DECLARE_VAR(TCHAR,szID,MAX_LEN_ID);
	DECLARE_VAR(TCHAR,szNewCharName,MAX_LEN_NAME);
	WORLD_ID worldID;// 사용 금지

	GETVALUE(worldID);// 사용 금지
	GETDATA(szID,MAX_LEN_ID);
	GETDATA(szNewCharName,LEN_NAME);

	if(CHECK_LEN_CHARNAME(_tcslen(szNewCharName)))
	{
		pThis->m_AccountDB.CheckAndRegisterCharName(szID,szNewCharName,resultCode);
	}
	else
	{
		resultCode = LT_ERROR_LEN_CHARNAME;
	}

	SENDPACKET_WITH_SENDQUEUE_BEGIN(CHAR_SC_CHECK_CHARNAME)
		packet.PushBack(resultCode);
	SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHAR_CS_DELETE)
{
	GLOBAL_STRING_ID		iErrorMsg = 0;

	RESULTCODE resultCode = LT_ERROR_FAILED;
	USERID	userID = 0;
	CHARID	charID = 0;
	WORLD_ID worldID;	// 미사용

	GETVALUE(worldID);	// 미사용
	GETVALUE(userID);
	GETVALUE(charID);	// 미사용

	DECLARE_VAR(TCHAR,szCharName,MAX_LEN_NAME);
	GETDATA(szCharName,LEN_NAME+1);					// include NULL character.

	if(ISVALID_USERID(userID)) 
	{
		// 캐쉬아이템을 보유하고 있는지 검사
		if(CheckHaveCashItem(pThis,charID))
		{
			iErrorMsg = 9000002;

			SENDPACKET_WITH_SENDQUEUE_BEGIN(CHAR_SC_DELETE)
				packet.PushBack(iErrorMsg);
			SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
			return;
		}
#ifdef _ADD_WEDDING
		//결혼상태일때
		UINT64 uiWeddingID = 0;
		if(!pThis->m_GameDB.CheckWeddingStatus(charID, uiWeddingID) || uiWeddingID != 0)
		{
			iErrorMsg = 5208101;

			SENDPACKET_WITH_SENDQUEUE_BEGIN(CHAR_SC_DELETE)
				packet.PushBack(iErrorMsg);
			SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
			return;
		}
#endif
#ifdef __ADD_GUILD
		// 길드마스터인지 검사
		UINT8 byGuildGrade = 0;
		if(!pThis->m_GameDB.GetGuildGrade(charID, byGuildGrade))
		{
			iErrorMsg = 8000003; // DB Error!!!

			SENDPACKET_WITH_SENDQUEUE_BEGIN(CHAR_SC_DELETE)
				packet.PushBack(iErrorMsg);
			SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
			return;
		}
		if(GUILD_GRADE_MASTER == byGuildGrade)
		{
			// 27000079 : 길드 마스터는 캐릭터를 삭제 할 수 없습니다. 마스터 권한을 위임 또는 길드 해체후에 삭제하시기 바랍니다.
			iErrorMsg = 27000079;

			SENDPACKET_WITH_SENDQUEUE_BEGIN(CHAR_SC_DELETE)
				packet.PushBack(iErrorMsg);
			SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
			return;
		}
#endif

		// Delete a char
		UINT8 iCurCharDel = 0;
		if(!pThis->m_GameDB.DeleteChar(g_WorldID,userID,charID,resultCode, iCurCharDel))
		{
			iErrorMsg = 8000003; // DB Error!!!
			SC_ERROR("DeleteChar() failed.\n");
		}
		else if(resultCode == LT_NO_ERROR)
		{
			// Decrease PC count 
			if(!pThis->m_AccountDB.DecreasePCCount(g_WorldID,userID,resultCode))
			{
				//resultCode = LT_ERROR_DBERROR;
				SC_ERROR("DecreasePCCount() failed.\n");
			}
			
			// dbAccount.dbp.CharInfo에 반영 
			//if(g_iOSPMode == SITE_ACTOZ || g_iOSPMode == SITE_BUDDYBUDDY)
			{
				if(!pThis->m_AccountDB.CharInfo_DeleteChar(g_WorldID,userID,szCharName,resultCode))
				{
					SC_ERROR("CharInfo_DeleteChar() failed\n");
				}
			}
		}
		else
		{
			if(iCurCharDel>= MAX_CHAR_DEL)	iErrorMsg = 60021; // 삭제를 30회이상 한경우.
			else iErrorMsg = DEFAULT_ERROR_ID;
		}
	}

	SENDPACKET_WITH_SENDQUEUE_BEGIN(CHAR_SC_DELETE)
		packet.PushBack(iErrorMsg);
	SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(CHAR_CS_SELECT)
{
	RESULTCODE resultCode = LT_ERROR_FAILED;
	USERID	userID = 0;
	CHARID	charID = 0;
	SERVER_ID channelID = 0;		// 접속할 채널

	GETVALUE(userID);
	GETVALUE(charID);
	GETVALUE(channelID);

	if(ISVALID_USERID(userID)) 
	{

		// SendBookingInfoToGameServer(worldID,channelID,uid,charID,passport);
		// if(OK)
		//{
		//MAP_INFO mapInfo = {0,};

		// GetMapInfo(charID,mapInfo);

		resultCode = LT_NO_ERROR;
	}

	SENDPACKET_WITH_SENDQUEUE_BEGIN(CHAR_SC_SELECT)
		packet.PushBack(resultCode);
	SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
}
DEFINE_PACKET_END()


// OnDisconnect --> MsgQ --> MainLogicThread
DEFINE_PACKET_PROC(WORLD_SS_LEAVE)
{
	// 주의 : 이미 pSessionContext가 삭제되었으므로 절대 사용 금지
	UNREFERENCED_PARAMETER(pSessionContext);

	UINT32 uiInstanceID;
	UINT32 uiSessionID;

	GETVALUE(uiInstanceID);
	GETVALUE(uiSessionID);

	ONLINE_USER_INFO* pUser = GetUserManager()->Find(uiSessionID);
	if(pUser)
	{
		GetUserManager()->Unregister(uiSessionID);

		CPacketComposer packet(USER_GM_OUT);
		packet << pUser->uiUserID;
		packet << pUser->uiServerID;
		packet << pUser->uiSessionID;
		g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
	}
	else
	{
		DebugPrint("GetUserManager()->Find() == NULL\n");
	}
}
DEFINE_PACKET_END()

