//DBJobQueueThread_Connect.cpp

#include "StdAfx.h"

#include "pcmain.h"
#include "PCManager.h"

#include "DBJobQueueThread.h"

extern int g_iOSPMode;

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

//////////////////////////////////////////////////////////////////////////
//
// Desc : 유저가 접속했을 때에 데이타 베이스에서 유정보를 로딩.
//
//
//


DEFINE_DBJOB_PROC(WORLD_SD_ENTER)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	CODBC4UserDB* pUserDB = GetDBJobQueueThread()->GetUserDB();
	if(!pUserDB)
	{
		assert(pUserDB);
	}
	
	INSTANCE_ID iInstanceID		= 0;
	USERID		iUserID			= 0;				// User Account 정보
	USERID		iCharUserID		= 0;				// User Account 정보


	DECLARE_VAR(TCHAR,CharName,MAX_LEN_NAME);
	DECLARE_VAR(TCHAR,szID,MAX_LEN_ID);				// User Account ID From Client
	DECLARE_VAR(TCHAR,szDBID,MAX_LEN_ID);			// User Account ID From DB


	// 2005.10.12 dhpark DB에서 NULL인 필드는 값을 세팅하지 못합니다. 그러므로 변수를 초기화합니다. 
	// 향후 DB의 모든 필드에 NULL을 없애고 초기값을 주거나 NOT NULL로 설정하는 것에 대해서 손대리님과 회의해야합니다.
	DBDataPC PCData = {0,};
	TIMESTAMP_STRUCT CurrTime = {0,};

	UINT32	iWeddingID	= 0;
	TIMESTAMP_STRUCT WeddingPartingTime = {0,};

	GETVALUE2(iInstanceID);
	GETVALUE2(iUserID);
	GETDATA2(CharName, LEN_NAME);
	GETDATA2(szID, MAX_LEN_ID);

	int iResult = -1; // 실패로 초기화합니다.

	//////////////////////////////////////////////////////////////////////////
	// 
	//	Basic
	//

	// CharID 검사 포함
#ifdef _ADD_WEDDING
	//mijin 결혼추가
	if(pGameDB->ExGetPCBasic(CharName, iCharUserID, PCData, CurrTime, WeddingPartingTime) && iCharUserID == iUserID)
#else
	if(pGameDB->ExGetPCBasic(CharName, iCharUserID, PCData, CurrTime) && iCharUserID == iUserID)
#endif
	{
		// Basic Packet 최종
		CPacketComposer BasicPacket(WORLD_DS_ENTER_BASIC);
		BasicPacket << iUserID;
		BasicPacket << iInstanceID;
		BasicPacket.PushBack(CharName, LEN_NAME);
		BasicPacket.PushBack(&PCData, sizeof(DBDataPC));
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)BasicPacket.GetBuffer(),BasicPacket.GetLength());
	}
	else // 실패시 에러송신
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(WORLD_SD_ENTER)() -- if(!pGameDB->ExGetPCBasic())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s, iCharUserID = %d iUserID = %d\n", CharName, iCharUserID, iUserID);
		SC_ERROR(szError);

		CPacketComposer packet(WORLD_DS_ENTER);
		packet << iInstanceID;
		packet << iResult; // 0:성공, -1:실패
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		return;
	}

	// Account ID 검사
	if(!pUserDB->ExGetID(iCharUserID, szDBID) || 0 != stricmp(szDBID, szID))
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(WORLD_SD_ENTER)() -- if(!pUserDB->ExGetID()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s, iCharUserID = %d, szID = %s, szDBID = %s \n", CharName, iCharUserID, szID, szDBID);
		SC_ERROR(szError);

		CPacketComposer packet(WORLD_DS_ENTER);
		packet << iInstanceID;
		packet << iResult; // 0:성공, -1:실패
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		return;
	}

	// 2007.12.14 dhpark 일본 @Games 채널링
#ifdef __ADD_PROVIDER
	if(g_iOSPMode == SITE_GAMEPOT) // 현재는 일본만 Account 채널링이 추가되었습니다.
	{
		INT32 iProviderNo = 0;

		if(!pUserDB->GetProviderNo(iCharUserID, iProviderNo))
		{
			SC_ERROR("if(!pUserDB->GetProviderNo()) \n");
		}

		CPacketComposer packet(WORLD_DS_ENTER_PROVIDERNO);
		packet.PushBack(iInstanceID);
		packet.PushBack(iProviderNo);
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
	}
#endif

	// 추가적인 유료화 정보 로딩
	{
		__int64 iDID = 0;
		int		iGender = 99;
		TCHAR	szSSN[MAX_LEN_NAME] = {0,};
		TCHAR	szRealName[MAX_LEN_NAME] = {0,};
		int		iEnableCashshopFlag = TRUE;

		if(g_iOSPMode == SITE_BUDDYBUDDY || g_iOSPMode == SITE_GAMEPOT)	// for GamePot(SSN(Token))
		{
			if(!pUserDB->GetBirthdayAndGender(iCharUserID,szSSN,iGender))
			{
				iEnableCashshopFlag = FALSE;
				SC_ERROR("SSN & Gender info loading ... : FAILED\n");
			}
		}
		else // 2008.07.07 dhpark SITE_OGP추가에 따라서 위의 경우외에는 모두 iDID를 필요로하게 수정합니다.
		{
			if(!pUserDB->GetDigitID(iCharUserID,iDID))
			{
				iEnableCashshopFlag = FALSE;
				SC_ERROR("DID info loading ... : FAILED\n");
			}
		}

		// Basic Packet 최종
		CPacketComposer packet(WORLD_DS_ENTER_ADDITIONAL_INFO);
		packet << iInstanceID << iEnableCashshopFlag << iDID << iGender;
		packet.PushBack(szSSN, MAX_LEN_NAME);
		packet.PushBack(szRealName, MAX_LEN_NAME);
		packet.PushBack(szDBID, MAX_LEN_ID);
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
	}

#ifdef __USE_PROFESSION

	// 숙련도( 정해진 부분이 없으므로 일단 아이템 조합만 하드코딩)
	ITEMMIX_INFO stItemMix = {1,0,};
	if(pGameDB->ExGetPCProfession(PCData.uiCharID, stItemMix))
	{
		// Basic Packet 최종
		CPacketComposer BasicPacket(WORLD_DS_ENTER_PROFESSION);
		BasicPacket << iInstanceID;
		BasicPacket.PushBack(&stItemMix, sizeof(ITEMMIX_INFO));
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)BasicPacket.GetBuffer(),BasicPacket.GetLength());
	}
	else // 실패시 에러송신
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(WORLD_SD_ENTER)() -- if(!pGameDB->ExGetPCProfession())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s, iCharUserID = %d iUserID = %d\n", CharName, iCharUserID, iUserID);
		SC_ERROR(szError);

		CPacketComposer packet(WORLD_DS_ENTER);
		packet << iInstanceID;
		packet << iResult; // 0:성공, -1:실패
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		return;
	}
#endif
#ifdef __ADD_PVP
	// 
	PVP_STATUS Status = {1,0,0};
	if(pGameDB->ExGetPCPVP(PCData.uiCharID, Status))
	{
		// Basic Packet 최종
		CPacketComposer BasicPacket(WORLD_DS_ENTER_PCPVP);
		BasicPacket << iInstanceID;
		BasicPacket.PushBack(&Status, sizeof(PVP_STATUS));
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)BasicPacket.GetBuffer(),BasicPacket.GetLength());
	}
	else // 실패시 에러송신
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(WORLD_SD_ENTER)() -- if(!pGameDB->ExGetPCPVP())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s, iCharUserID = %d iUserID = %d\n", CharName, iCharUserID, iUserID);
		SC_ERROR(szError);

		CPacketComposer packet(WORLD_DS_ENTER);
		packet << iInstanceID;
		packet << iResult; // 0:성공, -1:실패
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		return;
	}
#endif

	bool bLoop ;
	//////////////////////////////////////////////////////////////////////////
	//
	//  Effect
	
#define __LOAD_EFFECT 1

	EFFECT_DATA tEffectData ={0,};
	EFFECT_DATA tDBPCEffects[20] ={0,};

	int iNumOfDBPCEffect = 0;
	if(pGameDB->ExGetPCEffect(PCData.uiCharID, tEffectData)) 
	{
		bLoop = true;
		while(bLoop)
		{
			iNumOfDBPCEffect = 0;
			ZeroMemory(&tEffectData,sizeof(EFFECT_DATA));
            ZeroMemory(tDBPCEffects,sizeof(EFFECT_DATA)*20);
			while((iNumOfDBPCEffect < 20) && (bLoop = pGameDB->GetData()))
			{
				tDBPCEffects[iNumOfDBPCEffect] = tEffectData;		
				++ iNumOfDBPCEffect ;
				ZeroMemory(&tEffectData,sizeof(EFFECT_DATA));
			}

			// packet 
			if(iNumOfDBPCEffect > 0)
			{
				CPacketComposer packet(WORLD_DS_ENTER_EFFECT);
				packet << iInstanceID;
				packet << iNumOfDBPCEffect ;
				packet.PushBack(&tDBPCEffects, sizeof(EFFECT_DATA)*iNumOfDBPCEffect);

				GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
			}
		}
	}
	else // 실패시 에러송신
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(WORLD_DS_ENTER_EFFECT)() -- if(!pGameDB->ExGetPCEffect())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iUserID = %d\n", CharName, PCData.uiCharID, iUserID);
		SC_ERROR(szError);

		CPacketComposer packet(WORLD_DS_ENTER);
		packet << iInstanceID;
		packet << iResult; // 0:성공, -1:실패
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		return;
	}

	/////////////////////////////////////////////////////////////////////////
	//
	//	CoolTime
	//

#ifdef _USE_COOLTIME_SAVE
	COOLTIME_DATA tDBPCCoolTime[100] = {0,};
	COOLTIME_DATA tPCCoolTime = {0,};

	int iNumOfDBPCCoolTime = 0;

	if(pGameDB->ExGetCoolTime(PCData.uiCharID, tPCCoolTime))
	{
		bLoop = true;
		while(bLoop)
		{
			iNumOfDBPCCoolTime = 0;
			ZeroMemory(&tPCCoolTime,sizeof(COOLTIME_DATA));
            ZeroMemory(tDBPCCoolTime,sizeof(COOLTIME_DATA)*100);

			while(bLoop = pGameDB->GetData() && iNumOfDBPCCoolTime < 100)
			{
				tDBPCCoolTime[iNumOfDBPCCoolTime] = tPCCoolTime;
				++iNumOfDBPCCoolTime;
				ZeroMemory(&tPCCoolTime,sizeof(COOLTIME_DATA));
			}	

			// packet 
			if(iNumOfDBPCCoolTime > 0)
			{
				CPacketComposer packet(WORLD_DS_ENTER_COOLTIME);
				packet << iInstanceID;
				packet << iNumOfDBPCCoolTime ;
				packet.PushBack(&tDBPCCoolTime, sizeof(COOLTIME_DATA)*iNumOfDBPCCoolTime);

				GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
			}

		}
	}
	else // 실패시 에러송신
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(WORLD_DS_ENTER_COOLTIME)() -- if(!pGameDB->ExGetCoolTime())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iUserID = %d\n", CharName, PCData.uiCharID, iUserID);
		SC_ERROR(szError);

		CPacketComposer packet(WORLD_DS_ENTER);
		packet << iInstanceID;
		packet << iResult; // 0:성공, -1:실패
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		return;
	}

#endif


	/////////////////////////////////////////////////////////////////////////
	//
	//	Skill
	//


	CHAR_SKILL tPCSkillList[100] = {0,};
	CHAR_SKILL tPCSkill = {0,};

	int iNumOfDBPCSkill = 0;


	if(pGameDB->ExGetPCSkill(PCData.uiCharID, tPCSkill))
	{
		bLoop = true;
		while(bLoop)
		{
			iNumOfDBPCSkill = 0;
			while( bLoop = pGameDB->GetData() && iNumOfDBPCSkill < 100)
			{
				tPCSkillList[iNumOfDBPCSkill] = tPCSkill;		
				++ iNumOfDBPCSkill ;
			}

			// packet 
			if(iNumOfDBPCSkill > 0)
			{
				CPacketComposer packet(WORLD_DS_ENTER_SKILL);
				packet << iUserID;
				packet.PushBack(CharName, LEN_NAME);
				packet << iNumOfDBPCSkill ;
				packet.PushBack(tPCSkillList, sizeof(CHAR_SKILL)*iNumOfDBPCSkill);

				GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
			}

		}
	}
	else // 실패시 에러송신
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(WORLD_SD_ENTER)() -- if(!pGameDB->ExGetPCSkill())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iUserID = %d\n", CharName, PCData.uiCharID, iUserID);
		SC_ERROR(szError);

		CPacketComposer packet(WORLD_DS_ENTER);
		packet << iInstanceID;
		packet << iResult; // 0:성공, -1:실패
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		return;
	}

	/////////////////////////////////////////////////////////////////////////		//
	//
	//	WorldShared 정보
	//

	UINT64 uiStorageMoney = 0;
	int   iOptionalSlot = 0;
	if(pGameDB->ExGetWorldShared(iUserID, uiStorageMoney, iOptionalSlot))
	{
		CPacketComposer packet(WORLD_DS_ENTER_WORLDSHARED);
		packet << iInstanceID;
		packet << uiStorageMoney;
		packet << iOptionalSlot;
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
	}
	else // 실패시 에러송신
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(WORLD_SD_ENTER)() -- if(!pGameDB->ExGetWorldShared())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iUserID = %d\n", CharName, PCData.uiCharID, iUserID);
		SC_ERROR(szError);

		CPacketComposer packet(WORLD_DS_ENTER);
		packet << iInstanceID;
		packet << iResult; // 0:성공, -1:실패
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		return;
	}

	/////////////////////////////////////////////////////////////////////////		//
	//
	//	Event 정보 : 마케팅에서 하는 이벤트 같은것들
	//

#ifdef __USE_FESTIVAL
	FESTIVAL tFestival ={1,0,};
	if(pGameDB->ExGetFestival(PCData.uiCharID, tFestival))
	{
		CPacketComposer packet(WORLD_DS_ENTER_FESTIVAL);
		packet << iInstanceID;
		packet.PushBack(&tFestival,sizeof(FESTIVAL));
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
	}
	else // 실패시 에러송신
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(WORLD_SD_ENTER)() -- if(!pGameDB->ExGetFestival())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iUserID = %d\n", CharName, PCData.uiCharID, iUserID);
		SC_ERROR(szError);

		CPacketComposer packet(WORLD_DS_ENTER);
		packet << iInstanceID;
		packet << iResult; // 0:성공, -1:실패
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		return;
	}
#endif

	//////////////////////////////////////////////////////////////////////////
	//
	//	Title 정보
	//
	int iCount = 0;

	UINT32 uiTitleID = 0;
	UINT32 arrTitle[TITLE_MAX_PERPACKET];
	if(pGameDB->ExGetPCTitle(PCData.uiCharID, uiTitleID))
	{
		while(pGameDB->GetData())
		{
			arrTitle[iCount++] = uiTitleID;
			if(TITLE_MAX_PERPACKET <= iCount)
			{
				// 패킷당 최대수가 되었을때 송신
				CPacketComposer packet(WORLD_DS_ENTER_TITLE);
				packet.PushBack(iInstanceID);
				packet.PushBack(iCount);
				for(int i=0; i<iCount; i++)
				{
					packet.PushBack(arrTitle[i]);
				}
				GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
				iCount = 0;
			}
		}

		// 남은 데이터를 송신
		if(0 < iCount)
		{
			CPacketComposer packet(WORLD_DS_ENTER_TITLE);
			packet.PushBack(iInstanceID);
			packet.PushBack(iCount);
			for(int i=0; i<iCount; i++)
			{
				packet.PushBack(arrTitle[i]);
			}
			GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		}
	}
	else // 실패시 에러송신
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(WORLD_SD_ENTER)() -- if(!pGameDB->ExGetPCTitle())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iUserID = %d\n", CharName, PCData.uiCharID, iUserID);
		SC_ERROR(szError);

		CPacketComposer packet(WORLD_DS_ENTER);
		packet << iInstanceID;
		packet << iResult; // 0:성공, -1:실패
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		return;
	}

	//////////////////////////////////////////////////////////////////////////
	//
	//	Wish 정보
	//

	iCount = 0;
	int iPackageID = 0;
	int arrWish[CASHSHOP_MAX_WISH];
	if(pGameDB->ExGetWishList(iUserID, iPackageID))
	{
		while(pGameDB->GetData())
		{
			arrWish[iCount++] = iPackageID;
			if(CASHSHOP_MAX_WISH <= iCount) break;
		}

		// 데이터를 송신
		if(0 < iCount)
		{
			CPacketComposer packet(WORLD_DS_ENTER_WISH);
			packet.PushBack(iInstanceID);
			packet.PushBack(iCount);
			for(int i=0; i<iCount; i++)
			{
				packet.PushBack(arrWish[i]);
			}
			GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		}
	}
	else // 실패시 에러송신
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(WORLD_SD_ENTER)() -- if(!pGameDB->ExGetPCWish())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iUserID = %d\n", CharName, PCData.uiCharID, iUserID);
		SC_ERROR(szError);

		CPacketComposer packet(WORLD_DS_ENTER);
		packet << iInstanceID;
		packet << iResult; // 0:성공, -1:실패
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		return;
	}

	//////////////////////////////////////////////////////////////////////////
	//
	//	Quest 정보
	//

	iCount = 0;
	QUEST stQuest = {0,};
	QUEST arrQuest[QUEST_MAX_PERPACKET];
	if(pGameDB->ExGetPCQuest(PCData.uiCharID, stQuest))
	{
		while(pGameDB->GetData())
		{
			arrQuest[iCount++] = stQuest;
			if(QUEST_MAX_PERPACKET <= iCount)
			{
				// 패킷당 최대수가 되었을때 송신
				CPacketComposer packet(WORLD_DS_ENTER_QUEST);
				packet.PushBack(iInstanceID);
				packet.PushBack(iCount);
				for(int i=0; i<iCount; i++)
				{
					packet.PushBack(&arrQuest[i], sizeof(QUEST));
				}
				GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
				iCount = 0;
			}
		}

		// 남은 데이터를 송신
		if(0 < iCount)
		{
			CPacketComposer packet(WORLD_DS_ENTER_QUEST);
			packet.PushBack(iInstanceID);
			packet.PushBack(iCount);
			for(int i=0; i<iCount; i++)
			{
				packet.PushBack(&arrQuest[i], sizeof(QUEST));
			}
			GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		}
	}
	else // 실패시 에러송신
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(WORLD_SD_ENTER)() -- if(!pGameDB->ExGetPCQuest())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iUserID = %d\n", CharName, PCData.uiCharID, iUserID);
		SC_ERROR(szError);

		CPacketComposer packet(WORLD_DS_ENTER);
		packet << iInstanceID;
		packet << iResult; // 0:성공, -1:실패
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		return;
	}

	//////////////////////////////////////////////////////////////////////////
	//
	//	Mission 정보
	//

	iCount = 0;
	MISSION stMission = {0,};
	MISSION arrMission[MISSION_MAX_PERPACKET];
	if(pGameDB->ExGetPCMission(PCData.uiCharID, stMission))
	{
		while(pGameDB->GetData())
		{
			arrMission[iCount++] = stMission;
			if(MISSION_MAX_PERPACKET <= iCount)
			{
				// 패킷당 최대수가 되었을때 송신
				CPacketComposer packet(WORLD_DS_ENTER_MISSION);
				packet.PushBack(iInstanceID);
				packet.PushBack(iCount);
				for(int i=0; i<iCount; i++)
				{
					packet.PushBack(&arrMission[i], sizeof(MISSION));
				}
				GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
				iCount = 0;
			}
		}

		// 남은 데이터를 송신
		if(0 < iCount)
		{
			CPacketComposer packet(WORLD_DS_ENTER_MISSION);
			packet.PushBack(iInstanceID);
			packet.PushBack(iCount);
			for(int i=0; i<iCount; i++)
			{
				packet.PushBack(&arrMission[i], sizeof(MISSION));
			}
			GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		}
	}
	else // 실패시 에러송신
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(WORLD_SD_ENTER)() -- if(!pGameDB->ExGetPCMission())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iUserID = %d\n", CharName, PCData.uiCharID, iUserID);
		SC_ERROR(szError);

		CPacketComposer packet(WORLD_DS_ENTER);
		packet << iInstanceID;
		packet << iResult; // 0:성공, -1:실패
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		return;
	}


	/////////////////////////////////////////////////////////////////////////		//
	//
	//	ContainerSlot 확장 정보
	//
	// 슬롯 확장 정보 : 추가된 슬롯수


	CONTAINER_SLOT_INFO ExtendInfo[DB_MAX_EXTEND_CONTANER_INFO] = {CONTAINER_TYPE_INVALID, 0,0,};
	if(pGameDB->ExGetPCContainer(PCData.uiCharID, ExtendInfo))
	{
		CPacketComposer packet(WORLD_DS_ENTER_SLOT);
		packet.PushBack(CharName, LEN_NAME);
		packet.PushBack(&ExtendInfo, sizeof(CONTAINER_SLOT_INFO)*DB_MAX_EXTEND_CONTANER_INFO);
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
	}
	else // 실패시 에러송신
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(WORLD_SD_ENTER)() -- if(!pGameDB->ExGetPCContainer())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iUserID = %d\n", CharName, PCData.uiCharID, iUserID);
		SC_ERROR(szError);

		CPacketComposer packet(WORLD_DS_ENTER);
		packet << iInstanceID;
		packet << iResult; // 0:성공, -1:실패
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		return;
	}

	/////////////////////////////////////////////////////////////////////////		//
	//
	//	Item 정보
	//

	int	 iNumOfDBPCItem	= 0;
	DBPCItem tPCItem		= {0,};
	DBPCItem tPCItem2[20]	= {0,};
	
	//
	//  1. 창고 아이템을 데이타 베이스에서 로딩.
	//  2. 아이템의 갯수가 많을수 있기 때문에 
	//     단위 갯수(20개)만큼 잘라서 로직큐(Message Q)로 전송한다.

	if(pGameDB->ExGetPCItem2(PCData.uiCharID, tPCItem)) 
	{
		bLoop = true;
		while(bLoop)
		{
			iNumOfDBPCItem = 0;
			ZeroMemory(tPCItem2, sizeof(DBPCItem)*20);
			ZeroMemory(&tPCItem, sizeof(DBPCItem));
			while((iNumOfDBPCItem < 20) && (bLoop = pGameDB->GetData()))
			{
				tPCItem2[iNumOfDBPCItem] = tPCItem;		
				++ iNumOfDBPCItem ;
				ZeroMemory(&tPCItem, sizeof(DBPCItem));
			}

			// packet 
			if(iNumOfDBPCItem > 0)
			{
				CPacketComposer packet(WORLD_DS_ENTER_ITEM);
				packet << iUserID;
				packet.PushBack(CharName, LEN_NAME);
				packet.PushBack(&CurrTime,sizeof(TIMESTAMP_STRUCT));
				packet << iNumOfDBPCItem ;
				packet.PushBack(&tPCItem2, sizeof(DBPCItem)*iNumOfDBPCItem);

				GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
			}
		}
	}
	else // 실패시 에러송신
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(WORLD_SD_ENTER)() -- if(pGameDB->ExGetPCItem2())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iUserID = %d\n", CharName, PCData.uiCharID, iUserID);
		SC_ERROR(szError);

		CPacketComposer packet(WORLD_DS_ENTER);
		packet << iInstanceID;
		packet << iResult; // 0:성공, -1:실패
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		return;
	}

	// 일반 아이템
	if(pGameDB->ExGetUserItem2(iUserID, tPCItem, STORAGE))
	{
		bLoop = true;
		while(bLoop)
		{
			iNumOfDBPCItem = 0;
			ZeroMemory(tPCItem2, sizeof(DBPCItem)*20);
			ZeroMemory(&tPCItem, sizeof(DBPCItem));
			while((iNumOfDBPCItem < 20) && (bLoop = pGameDB->GetData()))
			{
				tPCItem2[iNumOfDBPCItem] = tPCItem;		
				++ iNumOfDBPCItem ;
				ZeroMemory(&tPCItem, sizeof(DBPCItem));
			}

			// packet 
			if(iNumOfDBPCItem > 0)
			{
				CPacketComposer packet(WORLD_DS_ENTER_ITEM);
				packet << iUserID;
				packet.PushBack(CharName, LEN_NAME);
				packet.PushBack(&CurrTime,sizeof(TIMESTAMP_STRUCT));
				packet << iNumOfDBPCItem ;
				packet.PushBack(tPCItem2, sizeof(DBPCItem)*iNumOfDBPCItem);

				GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
			}
		}
	}
	else // 실패시 에러송신
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(WORLD_SD_ENTER)() -- if(pGameDB->ExGetPCItem2(true))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iUserID = %d\n", CharName, PCData.uiCharID, iUserID);
		SC_ERROR(szError);

		CPacketComposer packet(WORLD_DS_ENTER);
		packet << iInstanceID;
		packet << iResult; // 0:성공, -1:실패
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		return;
	}

	//캐쉬 아이템 / 창고
	if(pGameDB->ExGetUserItem2(iUserID, tPCItem,INVENTORY_CASH)) 
	{
		bLoop = true;
		while(bLoop)
		{
			iNumOfDBPCItem = 0;
			ZeroMemory(tPCItem2, sizeof(DBPCItem)*20);
			ZeroMemory(&tPCItem, sizeof(DBPCItem));
			while((iNumOfDBPCItem < 20) && (bLoop = pGameDB->GetData()))
			{
				tPCItem2[iNumOfDBPCItem] = tPCItem;		
				++ iNumOfDBPCItem ;
				ZeroMemory(&tPCItem, sizeof(DBPCItem));
			}

			// packet 
			if(iNumOfDBPCItem > 0)
			{
				//CPacketComposer packet(WORLD_DS_ENTER_CASH_ITEM);
				CPacketComposer packet(WORLD_DS_ENTER_ITEM);
				packet << iUserID;
				packet.PushBack(CharName, LEN_NAME);
				packet.PushBack(&CurrTime,sizeof(TIMESTAMP_STRUCT));
				packet << iNumOfDBPCItem ;
				packet.PushBack(&tPCItem2, sizeof(DBPCItem)*iNumOfDBPCItem);

				GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
			}
		}
	}
	else // 실패시 에러송신
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(WORLD_SD_ENTER)() -- if(pGameDB->ExGetPCItem2())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iUserID = %d\n", CharName, PCData.uiCharID, iUserID);
		SC_ERROR(szError);

		CPacketComposer packet(WORLD_DS_ENTER);
		packet << iInstanceID;
		packet << iResult; // 0:성공, -1:실패
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		return;
	}

	/////////////////////////////////////////////////////////////////////////
	//
	// QuickSlot 
	//

	UINT8 uiTabIndex = 0;
	QUICK_SLOT arrQuickSlot[MAX_QUICKSLOT_DATAPERTAB] = {0,};
	QUICK_SLOT arrQuickSlotPack[MAX_QUICK_SLOT]; // 메모리에서 사용하는 퀵슬롯전체크기와 동일합니다.
	ZeroMemory(arrQuickSlotPack, sizeof(QUICK_SLOT)*MAX_QUICK_SLOT);
	if(pGameDB->ExGetPCQuickSlot2(PCData.uiCharID, uiTabIndex, arrQuickSlot))
	{
		while(pGameDB->GetData())
		{
			if(MAX_QUICKSLOT_TAB <= uiTabIndex) continue;
			memcpy(&arrQuickSlotPack[uiTabIndex*MAX_QUICKSLOT_DATAPERTAB], arrQuickSlot, sizeof(QUICK_SLOT)*MAX_QUICKSLOT_DATAPERTAB);
		}

		CPacketComposer packet(WORLD_DS_ENTER_QUICKSLOT);
		packet.PushBack(iInstanceID);
		packet.PushBack(arrQuickSlotPack, sizeof(QUICK_SLOT)*MAX_QUICK_SLOT);
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
	}
	else // 실패시 에러송신
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(WORLD_SD_ENTER)() -- if(!pGameDB->ExGetPCQuickSlot())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iUserID = %d\n", CharName, PCData.uiCharID, iUserID);
		SC_ERROR(szError);

		CPacketComposer packet(WORLD_DS_ENTER);
		packet << iInstanceID;
		packet << iResult; // 0:성공, -1:실패
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		return;
	}

	//////////////////////////////////////////////////////////////////////////
	//
	//	WayPoint 정보
	//

	int arrWayPoint[WAYPOINT_SIZE_DATA] = {0,};
	if(pGameDB->ExGetWayPoint(PCData.uiCharID, arrWayPoint))
	{
		CPacketComposer packet(WORLD_DS_ENTER_WAYPOINT);
		packet << iInstanceID;
		packet.PushBack(arrWayPoint, sizeof(int)*WAYPOINT_SIZE_DATA);
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
	}
	else // 실패시 에러송신
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(WORLD_SD_ENTER)() -- if(!pGameDB->ExGetWayPoint())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iUserID = %d\n", CharName, PCData.uiCharID, iUserID);
		SC_ERROR(szError);

		CPacketComposer packet(WORLD_DS_ENTER);
		packet << iInstanceID;
		packet << iResult; // 0:성공, -1:실패
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		return;
	}

#ifdef __ADD_GUILD
	//////////////////////////////////////////////////////////////////////////
	//
	//	Guild 정보
	//

	DBPCGUILD stDBPCGuild;
	memset(&stDBPCGuild, 0, sizeof(DBPCGUILD));
	if(pGameDB->ExGetPCGuild(PCData.uiCharID, &stDBPCGuild))
	{
		CPacketComposer packet(WORLD_DS_ENTER_GUILD);
		packet << iInstanceID;
		packet.PushBack(&stDBPCGuild, sizeof(DBPCGUILD));
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
	}
	else // 실패시 에러송신
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(WORLD_SD_ENTER)() -- if(!pGameDB->ExGetPCGuild()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iUserID = %d\n", CharName, PCData.uiCharID, iUserID);
		SC_ERROR(szError);

		CPacketComposer packet(WORLD_DS_ENTER);
		packet << iInstanceID;
		packet << iResult; // 0:성공, -1:실패
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		return;
	}
#endif


	//////////////////////////////////////////////////////////////////////////
	//
	//	Friend & Block List
	//
		CPC* pPC = GetPCMgr()->Find(iInstanceID);
		CLTAutoPtr<CPC> apPC(pPC);
		if(pPC)
		{
			UINT uiCharID = PCData.uiCharID;

			if(pGameDB->FriendList_GetList(uiCharID,pPC->GetFriendList()))
			{
				CPacketComposer packet(FRIEND_DS_GETLIST);
				packet << uiCharID;
				GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
				pPC->GetFriendList().CheckDBLoaded();
			}

			if(pGameDB->BlockList_GetList(uiCharID,pPC->GetBlockList()))
			{
				CPacketComposer packet(BLOCK_DS_GETLIST);
				packet << uiCharID;
				GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
				pPC->GetBlockList().CheckDBLoaded();
			}
		}

	//////////////////////////////////////////////////////////////////////////
	//
	//	EventMission 정보
	//

#ifdef __EVENT_CORE
	int arrEventMission[MAX_EVENT_MISSION_DATA] = {0,};
	if(pGameDB->ExGetEventMission(PCData.uiCharID, arrEventMission))
	{
		CPacketComposer packet(WORLD_DS_ENTER_EVENTMISSION);
		packet << iInstanceID;
		packet.PushBack(arrEventMission, sizeof(int)*MAX_EVENT_MISSION_DATA);
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
	}
	else // 실패시 에러송신
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(WORLD_SD_ENTER)() -- if(!pGameDB->ExGetEventMission())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iUserID = %d\n", CharName, PCData.uiCharID, iUserID);
		SC_ERROR(szError);

		CPacketComposer packet(WORLD_DS_ENTER);
		packet << iInstanceID;
		packet << iResult; // 0:성공, -1:실패
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		return;
	}
#endif

	//////////////////////////////////////////////////////////////////////////
	//
	//	Wedding 써삯鑒앴，add by zjp
	//

#ifdef _ADD_WEDDING

	DBDataPCWedding		PCWeddingData = {0,};

	if(PCData.iWeddingPartingNum > 0) // 이별상태
	{
		PCWeddingData.uiStatus = WEDDING_STATUS_NONE;
		PCWeddingData.uiPartingNum = PCData.iWeddingPartingNum;
		PCWeddingData.tmPartingTime = WeddingPartingTime;

		// Basic Packet 최종
		CPacketComposer BasicPacket(WORLD_DS_ENTER_PCWEDDING);
		BasicPacket << iInstanceID;
		BasicPacket.PushBack(&PCWeddingData, sizeof(DBDataPCWedding));
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)BasicPacket.GetBuffer(),BasicPacket.GetLength());
	}
	else if(PCData.iWeddingID == 0)
	{
		PCWeddingData.uiStatus = WEDDING_STATUS_NONE;

		// Basic Packet 최종
		CPacketComposer BasicPacket(WORLD_DS_ENTER_PCWEDDING);
		BasicPacket << iInstanceID;
		BasicPacket.PushBack(&PCWeddingData, sizeof(DBDataPCWedding));
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)BasicPacket.GetBuffer(),BasicPacket.GetLength());

	}
	else if(PCData.iWeddingID != 0 && PCData.iWeddingPartingNum <= 0) //결혼정보있음
	{
		if(pGameDB->ExGetPCWedding(PCData.iWeddingID, PCWeddingData))
		{
			// Basic Packet 최종
			CPacketComposer BasicPacket(WORLD_DS_ENTER_PCWEDDING);
			BasicPacket << iInstanceID;
			BasicPacket.PushBack(&PCWeddingData, sizeof(DBDataPCWedding));
			GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)BasicPacket.GetBuffer(),BasicPacket.GetLength());
		}
		else // 실패시 에러송신
		{
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_DBJOB_PROC(WORLD_SD_ENTER)() -- if(!pGameDB->ExGetPCWedding())\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s, iCharUserID = %d iUserID = %d\n", CharName, iCharUserID, iUserID);
			SC_ERROR(szError);

			CPacketComposer packet(WORLD_DS_ENTER);
			packet << iInstanceID;
			packet << iResult; // 0:성공, -1:실패
			GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
			return;
		}
	}
#endif

#ifdef __ADD_WEDDING
	// 뗍혤써삯斤口
	DBMARRIAGE			stDBMarriage;
	memset(&stDBMarriage, 0, sizeof(stDBMarriage));
	if (pGameDB->ExGetMarriageInfo(PCData.uiCharID, stDBMarriage))
	{
		// 葵累덤땍
		CPacketComposer packet(WORLD_DS_ENTER_MARRIAGE);
		packet << iInstanceID;
		packet.PushBack(&stDBMarriage, sizeof(stDBMarriage));
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
	}
	else
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(WORLD_SD_ENTER)() -- if(!pGameDB->ExGetMarriageInfo())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iUserID = %d\n", CharName, PCData.uiCharID, iUserID);
		SC_ERROR(szError);

		CPacketComposer packet(WORLD_DS_ENTER);
		packet << iInstanceID;
		packet << iResult; // 0:성공, -1:실패
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		return;
	}
	// 뗍혤잼삯斤口
	int						iNumOfDBDivorce;
	DBDIVORCEINFO			arrDBDivorcePack[MAX_DBDIVORCE_COUNT];
	DBDIVORCEINFO			stDBDivorceInfo;
	
	memset(&stDBDivorceInfo, 0, sizeof(stDBDivorceInfo));
	iNumOfDBDivorce			= 0;

	if (pGameDB->ExGetDivorceInfo(PCData.uiCharID, stDBDivorceInfo))
	{
		while(pGameDB->GetData())
		{
			arrDBDivorcePack[iNumOfDBDivorce]	= stDBDivorceInfo;
			++iNumOfDBDivorce;
			if (iNumOfDBDivorce >= sizeof(arrDBDivorcePack)/sizeof(arrDBDivorcePack[0]))
			{
				CPacketComposer packet(WORLD_DS_ENTER_DIVORCE);
				packet.PushBack(iInstanceID);
				packet.PushBack(iNumOfDBDivorce);
				packet.PushBack(arrDBDivorcePack, sizeof(arrDBDivorcePack[0])*iNumOfDBDivorce);
				GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());

				iNumOfDBDivorce		= 0;
			}
		}
		if (iNumOfDBDivorce > 0)
		{
			CPacketComposer packet(WORLD_DS_ENTER_DIVORCE);
			packet.PushBack(iInstanceID);
			packet.PushBack(iNumOfDBDivorce);
			packet.PushBack(arrDBDivorcePack, sizeof(arrDBDivorcePack[0])*iNumOfDBDivorce);
			GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());

			iNumOfDBDivorce		= 0;
		}
	}
	else
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(WORLD_SD_ENTER)() -- if(!pGameDB->ExGetDivorceInfo())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iUserID = %d\n", CharName, PCData.uiCharID, iUserID);
		SC_ERROR(szError);

		CPacketComposer packet(WORLD_DS_ENTER);
		packet << iInstanceID;
		packet << iResult; // 0:성공, -1:실패
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		return;
	}
#endif

	/////////////////////////////////////////////////////////////////////////
	//
	// 성공시 완료 송신
	//

	// 완료 Packet 최종
	iResult = 0; // 성공으로 설정합니다.
	CPacketComposer packet(WORLD_DS_ENTER);
	packet << iInstanceID;
	packet << iResult; // 0:성공, -1:실패
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}



