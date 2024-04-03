// PCMain_OSPLog.cpp
/*
 	 게임 로그 정책

		. 캐쉬아이템은 모두 로깅됨
		. 일반 아이템은 
			- looting,use_item 시 : Item.LDT::logging 플래그에 의해 결정됨
			- 그외의 경우 모두 로깅됨
 */

#include "StdAfx.h"
#include <time.h>

#include "PC.h"
#include "PCMain.h"

#include "../ospapi/OSPPacket4Log.h"
#include "./OSPEventLogConnector.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern WORLD_ID g_WorldID;

bool CPCMain::Log_Connect(CPC* pPC,int eConnectLogType)
{
	if(!pPC) return false;

	if(eConnectLogType == COSPPacket4Log::LOGTYPE_CONNECT::LOGOUT)
	{
		COSPPacket4Log log;
		log.SetCommand(LOG_CONNECT);
		log.PushBack((UINT)g_WorldID);
		log.PushBack((UINT)g_ServerID);
		log.PushBack(pPC->GetLoginID());	
		log.PushBack(pPC->GetName());
		log.PushBack(pPC->GetPeerIPAddress());

		TCHAR szDate[20]={0,};
		TCHAR szTime[20]={0,};
		time_t tmLoginTime = pPC->GetLoginTime();
		if(tmLoginTime > 0)
		{
			struct tm * ptm;

			ptm = ::localtime(&tmLoginTime);
			if(!ptm) return false;

			_stprintf(szDate,"%04d-%02d-%02d",ptm->tm_year+1900,ptm->tm_mon+1,ptm->tm_mday);
			_stprintf(szTime,"%02d:%02d:%02d",ptm->tm_hour,ptm->tm_min,ptm->tm_sec);
		}
		else return false;

		time_t tmCurTime;
		time(&tmCurTime);
		double elapsed_time = difftime( tmCurTime, tmLoginTime ) + 30.f;		// 분단위로 반올림 지원
		int iElaspedTime = max(0,(int)(elapsed_time/60.f));
		DECLARE_VAR(TCHAR,szElaspeTime,10);
		_itot(iElaspedTime,szElaspeTime,10);

		log.PushBack(szDate);						//GetLoginDate());
		log.PushBack(szTime);						//GetLoginTime());
		log.PushBack(szElaspeTime);					//GetPlayTime());		// minute
		log.PushBack((UINT)eConnectLogType);
		log.PushBack(DEFAULT_PCROOM_NO);
		log.Finalize();

		if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
		{
			return false;
		}
	}
	return true;
}

bool CPCMain::Log_Item_Base(CPC* pPC,int iLogType,UINT uiItemID,UINT64 uiSerialNO,int eItemLogType,COSPPacket4Log& log)
{
	if(!pPC) return false;

	log.SetCommand((OSPCommandID4Log)iLogType);
	log.PushBack((UINT)g_WorldID);
	log.PushBack((UINT)g_ServerID);
	log.PushBack(uiItemID);
	log.PushBack(uiSerialNO);

	log.PushBack((UINT)eItemLogType);

	TCHAR szBuf[MAX_PATH] = {0,};

	if(!pPC)
	{
		log.PushBack("-");					// with_account_id
		log.PushBack("-");					// with_char_name
		log.PushBack("-");					// with_ip_addr

		_stprintf(szBuf,"%02d-%02d",0,0);				// "99-99" (StageID-MapGroupID)
		log.PushBack(szBuf);				
		_stprintf(szBuf,"%03d-%06d-%06d",0,0,0);		// "999-999999-999999" (MapID-X-Y)
		log.PushBack(szBuf);
	}
	else
	{
		log.PushBack(pPC->GetLoginID());
		log.PushBack(pPC->GetName());
		log.PushBack(pPC->GetPeerIPAddress());

		_stprintf(szBuf,"%02d-%02d",pPC->GetStageID(),pPC->GetMapGroupID());				// "99-99" (StageID-MapGroupID)
		log.PushBack(szBuf);				
		_stprintf(szBuf,"%03d-%06d-%06d",0,(int)pPC->GetPosX(),(int)pPC->GetPosY());		// "999-999999-999999" (MapID-X-Y)
		log.PushBack(szBuf);
	}

	return true;
}

bool CPCMain::Log_Item(CPC* pPC,UINT uiItemID,UINT64 uiSerialNO,int eItemLogType,int nCount,CPC* pTarget)
{
	COSPPacket4Log log;

	bool bOK = Log_Item_Base(pPC,LOG_ITEM,uiItemID,uiSerialNO,eItemLogType,log);
	if(!bOK) return false;

	if(!pTarget)
	{
		log.PushBack("-");					// with_account_id
		log.PushBack("-");					// with_char_name
		log.PushBack("-");					// with_ip_addr
	}
	else
	{
		log.PushBack(pTarget->GetLoginID());
		log.PushBack(pTarget->GetName());
		log.PushBack(pTarget->GetPeerIPAddress());
	}

	// ETC
	TCHAR szBuf[MAX_PATH] = {0,};
	_stprintf(szBuf,"Count=[%d] Ely=[%I64u]",nCount,(pPC)?pPC->GetMoney():-1);

	log.PushBack(szBuf);

	log.Finalize();

	if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
	{
		return false;
	}
	return true;
}

// Item Upgrade 관련 로그
bool CPCMain::Log_ItemEx(CPC* pPC,int eLogType,UINT uiItemID,UINT64 uiSerialNO,int eItemLogType,CPC* pTarget,TCHAR* pszEtc/* = NULL*/)
{
	COSPPacket4Log log;

	bool bOK = Log_Item_Base(pPC,eLogType,uiItemID,uiSerialNO,eItemLogType,log);
	if(!bOK) return false;

	if(!pTarget)
	{
		log.PushBack("-");					// with_account_id
		log.PushBack("-");					// with_char_name
		log.PushBack("-");					// with_ip_addr
	}
	else
	{
		log.PushBack(pTarget->GetLoginID());
		log.PushBack(pTarget->GetName());
		log.PushBack(pTarget->GetPeerIPAddress());
	}

	if(pszEtc)
	{
		log.PushBack(pszEtc);
	}
	else
	{
		log.PushBack("-");					
	}

	log.Finalize();

	if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
	{
		return false;
	}
	return true;
}

// MailBox에서 사용됨
bool CPCMain::Log_Item2(CPC* pPC,UINT uiItemID,UINT64 uiSerialNO,int eItemLogType,int nCount,TCHAR* pszTargetName)
{
	COSPPacket4Log log;

	bool bOK = Log_Item_Base(pPC,LOG_ITEM,uiItemID,uiSerialNO,eItemLogType,log);
	if(!bOK) return false;

	log.PushBack("-");					// with_account_id

	if(!pszTargetName)
		log.PushBack("-");					// with_char_name
	else
		log.PushBack(pszTargetName);

	log.PushBack("-");					// with_ip_addr

	// ETC
	TCHAR szBuf[MAX_PATH] = {0,};
	_stprintf(szBuf,"Count=[%d] Ely=[%I64u]",nCount,(pPC)?pPC->GetMoney():-1);
	log.PushBack(szBuf);

	log.Finalize();

	if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
	{
		return false;
	}
	return true;
}



bool CPCMain::Log_CashItem(CPC* pPC,UINT uiItemID,UINT64 uiSerialNO,int eItemLogType,int nCount,int iOz, int iMileage, TCHAR* pTargetCharName,TCHAR* pszETC/* = NULL*/)
{
	COSPPacket4Log log;

	bool bOK = Log_Item_Base(pPC,LOG_ITEM_CASHSHOP,uiItemID,uiSerialNO,eItemLogType,log);
	if(!bOK) return false;

	if(!pTargetCharName)
	{
		log.PushBack("-");					// with_char_name
	}
	else
	{
		log.PushBack(pTargetCharName);
	}

	// 2006/9/4일자 'Latale 게임 로그 구선.Doc'에 의해 추가 
	//{
		//Oz_Price,Point_Price
		log.PushBack((UINT)iOz);
		log.PushBack((UINT)iMileage);
	//}

	if(pszETC == NULL)
	{
		// ETC
		TCHAR szBuf[MAX_PATH] = {0,};
		_stprintf(szBuf,"Count=[%d] Ely=[%I64u]",nCount,(pPC)?pPC->GetMoney():-1);

		log.PushBack(szBuf);
	}
	else
	{
		log.PushBack(pszETC);
	}

	log.Finalize();

	if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
	{
		return false;
	}
	return true;
}

// 소모성 캐쉬아이템의 사용로그 (시간제 아이템 연장,뷰티샵의 쿠폰 사용,...등등)
// pszEtc상에 대상 아이템에 대한 부가적인 정보 남김
//		시간제 아이템 연장	: <serialNo>:<itemID>,[<oldTime>]=>[<newTime>]
//		뷰티샵				: <serialNo>:<oldItemID>,<newItemID>[,<serialNo>:<oldItemID>,<newItemID>,...]

bool CPCMain::Log_Use(CPC* pPC,int eLogType,int eSubLogType,UINT uiItemID,UINT64 uiSerialNO,TCHAR* pszEtc)
{
	COSPPacket4Log log;

	bool bOK = Log_Item_Base(pPC,eLogType,uiItemID,uiSerialNO,eSubLogType,log);
	if(!bOK) return false;

	log.PushBack((UINT)0);		//Oz_Price
	log.PushBack((UINT)0);		//Point_Price

	if(pszEtc)
	{
		int len = min((int)_tcslen(pszEtc),64);
		log.PushBack(pszEtc,len);
	}
	else
	{
		log.PushBack("-");					
	}

	log.Finalize();

	if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
	{
		return false;
	}
	return true;
}


bool CPCMain::Log_Ely(CPC* pPC,int eItemLogType,UINT64 nElyAmount,CPC* pTarget)
{
	UINT uiItemID = 0;
	UINT64 uiSerialNO = 0;

	COSPPacket4Log log;

	bool bOK = Log_Item_Base(pPC,LOG_ITEM,uiItemID,uiSerialNO,eItemLogType,log);
	if(!bOK) return false;

	if(!pTarget)
	{
		log.PushBack("-");					// with_account_id
		log.PushBack("-");					// with_char_name
		log.PushBack("-");					// with_ip_addr
	}
	else
	{
		log.PushBack(pTarget->GetLoginID());
		log.PushBack(pTarget->GetName());
		log.PushBack(pTarget->GetPeerIPAddress());
	}

	// ETC
	TCHAR szBuf[MAX_PATH] = {0,};
	_stprintf(szBuf,"Ely=[%I64u] [%I64u]",nElyAmount,(pPC)?pPC->GetMoney():-1);
	log.PushBack(szBuf);

	log.Finalize();

	if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
	{
		return false;
	}
	return true;
}

bool CPCMain::Log_Ely2(CPC* pPC,int eItemLogType,UINT64 nElyAmount,TCHAR* pTargetCharName)
{
	UINT uiItemID = 0;
	UINT64 uiSerialNO = 0;

	COSPPacket4Log log;

	bool bOK = Log_Item_Base(pPC,LOG_ITEM,uiItemID,uiSerialNO,eItemLogType,log);
	if(!bOK) return false;

	log.PushBack("-");						// with_account_id
	if(!pTargetCharName)
		log.PushBack("-");					// with_char_name
	else
		log.PushBack(pTargetCharName);
	log.PushBack("-");						// with_ip_addr

	// ETC
	TCHAR szBuf[MAX_PATH] = {0,};
	_stprintf(szBuf,"Ely=[%I64u] [%I64u]",nElyAmount,(pPC)?pPC->GetMoney():-1);
	log.PushBack(szBuf);

	log.Finalize();

	if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
	{
		return false;
	}
	return true;
}

bool CPCMain::Log_Say(CPC* pPC,int eSayLogType,TCHAR* pszTargetLoginID,TCHAR* pszTargetCharName,TCHAR* pszMsg,int nMsg)
{
	if(!pPC) return false;

	COSPPacket4Log log;
	log.SetCommand(LOG_SAY);
	log.PushBack((UINT)g_WorldID);
	log.PushBack((UINT)g_ServerID);
	log.PushBack((UINT)eSayLogType);
	log.PushBack(pPC->GetLoginID());
	log.PushBack(pPC->GetName());
	log.PushBack(pszTargetLoginID);
	log.PushBack(pszTargetCharName);

	TCHAR szBuf[MAX_PATH] = {0,};
	_stprintf(szBuf,"%02d-%02d",pPC->GetStageID(),pPC->GetMapGroupID());				// "99-99" (StageID-MapGroupID)
	log.PushBack(szBuf);				
	_stprintf(szBuf,"%03d-%06d-%06d",0,(int)pPC->GetPosX(),(int)pPC->GetPosY());		// "999-999999-999999" (MapID-X-Y)
	log.PushBack(szBuf);

	{
		TCHAR szMsg[65] = {0,};
		int len = min(nMsg,64);
		_tcsncpy(szMsg,pszMsg,len);
		log.PushBack(szMsg);
	}
	log.Finalize();

	if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
	{
		return false;
	}
	return true;
}

#ifdef _NEW_LOG_CONN
bool CPCMain::Log_CurrentUsers(UINT uiWorldID, UINT uiServerID, int iCurUsers)
{
	COSPPacket4Log log;
	log.SetCommand(LOG_CURRRENT_USERS);
	log.PushBack(uiWorldID);
	log.PushBack(uiServerID);
	TCHAR szBuf[MAX_PATH] = {0,};
	_stprintf(szBuf,"%02d-%02d-%03d",0,0,0);				// "99-99-999" (StageID-MapGroupID-MapID)
	log.PushBack(szBuf);	
	log.PushBack((UINT)iCurUsers);

	TCHAR szDate[20]={0,};
	TCHAR szTime[20]={0,};
	time_t tms;

	time(&tms);
	{
		struct tm * ptm;

		ptm = ::localtime(&tms);
		if(!ptm) return false;

		_stprintf(szDate,"%04d-%02d-%02d",ptm->tm_year+1900,ptm->tm_mon+1,ptm->tm_mday);
		_stprintf(szTime,"%02d:%02d:00",ptm->tm_hour,ptm->tm_min);
	}
	log.PushBack(szDate);		
	log.PushBack(szTime);		
	log.Finalize();

	if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
	{
		return false;
	}
	return true;
}

#else
// 10분마다 전송
bool CPCMain::Log_CurrentUsers(int iCurUsers)
{
	COSPPacket4Log log;
	log.SetCommand(LOG_CURRRENT_USERS);
	log.PushBack((UINT)g_WorldID);
	log.PushBack((UINT)g_ServerID);
	TCHAR szBuf[MAX_PATH] = {0,};
	_stprintf(szBuf,"%02d-%02d-%03d",0,0,0);				// "99-99-999" (StageID-MapGroupID-MapID)
	log.PushBack(szBuf);	
	log.PushBack((UINT)iCurUsers);

	TCHAR szDate[20]={0,};
	TCHAR szTime[20]={0,};
	time_t tms;

	time(&tms);
	{
		struct tm * ptm;

		ptm = ::localtime(&tms);
		if(!ptm) return false;

		_stprintf(szDate,"%04d-%02d-%02d",ptm->tm_year+1900,ptm->tm_mon+1,ptm->tm_mday);
		_stprintf(szTime,"%02d:%02d:00",ptm->tm_hour,ptm->tm_min);
	}
	log.PushBack(szDate);		
	log.PushBack(szTime);		
	log.Finalize();

	if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
	{
		return false;
	}
	return true;
}

// Provider별 동접자 로그를 위한 함수. 임시처리된것임. Provider증가시 기지팀과 회의요망
bool CPCMain::Log_CurrentUsers(INT32 iProviderNo, int iCurUsers)
{
	UINT uiWorldID = g_WorldID + iProviderNo;
	UINT uiServerID = g_ServerID + iProviderNo*100;

	COSPPacket4Log log;
	log.SetCommand(LOG_CURRRENT_USERS);
	log.PushBack((UINT)uiWorldID);
	log.PushBack((UINT)uiServerID);
	TCHAR szBuf[MAX_PATH] = {0,};
	_stprintf(szBuf,"%02d-%02d-%03d",0,0,0);				// "99-99-999" (StageID-MapGroupID-MapID)
	log.PushBack(szBuf);	
	log.PushBack((UINT)iCurUsers);

	TCHAR szDate[20]={0,};
	TCHAR szTime[20]={0,};
	time_t tms;

	time(&tms);
	{
		struct tm * ptm;

		ptm = ::localtime(&tms);
		if(!ptm) return false;

		_stprintf(szDate,"%04d-%02d-%02d",ptm->tm_year+1900,ptm->tm_mon+1,ptm->tm_mday);
		_stprintf(szTime,"%02d:%02d:00",ptm->tm_hour,ptm->tm_min);
	}
	log.PushBack(szDate);		
	log.PushBack(szTime);		
	log.Finalize();

	if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
	{
		return false;
	}
	return true;
}
#endif

bool CPCMain::Log_AdditionalCharInfo()
{
	COSPPacket4Log log;
	log.SetCommand(LOG_CURRRENT_USERS);
	log.PushBack((UINT)g_WorldID);
	log.PushBack((UINT)g_ServerID);

	//...

	return true;
}


bool CPCMain::Log_CheatKey(CPC* pPC,int eLogType_Cheatkey,CPC* pTarget,TCHAR* pszEtc)
{
	if(!pPC) return false;

	COSPPacket4Log log;
	log.SetCommand(LOG_CHEATKEY);
	log.PushBack((UINT)g_WorldID);
	log.PushBack((UINT)g_ServerID);
	log.PushBack((UINT)eLogType_Cheatkey);
	log.PushBack(pPC->GetLoginID());
	log.PushBack(pPC->GetName());

	log.PushBack(pPC->GetPeerIPAddress());

	TCHAR szBuf[MAX_PATH] = {0,};
	_stprintf(szBuf,"%02d-%02d",pPC->GetStageID(),pPC->GetMapGroupID());				// "99-99" (StageID-MapGroupID)
	log.PushBack(szBuf);				
	_stprintf(szBuf,"%03d-%06d-%06d",0,(int)pPC->GetPosX(),(int)pPC->GetPosY());		// "999-999999-999999" (MapID-X-Y)
	log.PushBack(szBuf);

	if(!pTarget)
	{
		log.PushBack("-");					// with_account_id
		log.PushBack("-");					// with_char_name
		//log.PushBack("-");					// with_ip_addr
	}
	else
	{
		log.PushBack(pTarget->GetLoginID());
		log.PushBack(pTarget->GetName());
		//log.PushBack(pTarget->GetPeerIPAddress());
	}

	log.PushBack(pszEtc);

	log.Finalize();

	if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
	{
		return false;
	}
	return true;
}



bool CPCMain::Log_Char_Etc(CPC* pPC,int eLogType,TCHAR* pszEtc,int iValue)
{
	if(!pPC) return false;

	COSPPacket4Log log;
	log.SetCommand(LOG_CHAR_ETC);
	log.PushBack((UINT)g_WorldID);
	log.PushBack((UINT)g_ServerID);
	log.PushBack((UINT)eLogType);
	log.PushBack(pPC->GetLoginID());
	log.PushBack(pPC->GetName());
	log.PushBack(pPC->GetPeerIPAddress());

	TCHAR szBuf[MAX_PATH] = {0,};
	_stprintf(szBuf,"%02d-%02d",pPC->GetStageID(),pPC->GetMapGroupID());				// "99-99" (StageID-MapGroupID)
	log.PushBack(szBuf);				
	_stprintf(szBuf,"%03d-%06d-%06d",0,(int)pPC->GetPosX(),(int)pPC->GetPosY());		// "999-999999-999999" (MapID-X-Y)
	log.PushBack(szBuf);

	if(pszEtc)
		log.PushBack(pszEtc);
	else
	{
		// ETC
		switch(eLogType) 
		{
			case COSPPacket4Log::LOG_CHAR_ETC::LEVELUP:
				{
					_stprintf(szBuf,"Lv=[%d] [%I64u] Stat=[%d][%d][%d][%d]",pPC->GetLevel(),pPC->GetMoney(),
						pPC->GetBasicValue(ABILITY_ATK), 
						pPC->GetBasicValue(ABILITY_LUK),
						pPC->GetBasicValue(ABILITY_ELE),
						pPC->GetBasicValue(ABILITY_DEF));
				}
				break;
			case COSPPacket4Log::LOG_CHAR_ETC::DIE:
				{
					_stprintf(szBuf,"Reason=[???] [%I64u]",pPC->GetMoney());
				}
				break;
			case COSPPacket4Log::LOG_CHAR_ETC::SKILLUP:
				{
					_stprintf(szBuf,"SkillID=[%d] [%I64u]",iValue,pPC->GetMoney());
				}
				break;
			case COSPPacket4Log::LOG_CHAR_ETC::EVENT_MISSION:
			case COSPPacket4Log::LOG_CHAR_ETC::Q_START:
			case COSPPacket4Log::LOG_CHAR_ETC::Q_GIVEUP:
			case COSPPacket4Log::LOG_CHAR_ETC::Q_SUCCESS:
				{
					_stprintf(szBuf,"Q=[%d] [%I64u]",iValue,pPC->GetMoney());
				}
				break;
			case COSPPacket4Log::LOG_CHAR_ETC::GUILD_CREATE:
			case COSPPacket4Log::LOG_CHAR_ETC::GUILD_DELETE:
				{
					_stprintf(szBuf,"Ely=[%I64u]",pPC->GetMoney());
				}
				break;
			case COSPPacket4Log::LOG_CHAR_ETC::CHANGE_CLASS:
				{
					_stprintf(szBuf,"Class=[%d]",pPC->GetClass());
				}
				break;
			default:
				return false;
		}
		log.PushBack(szBuf);
	}

	log.Finalize();

	if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
	{
		return false;
	}
	return true;
}

// 이벤트 로그
//EventID	int	이벤트번호	
//LogTime	datetime	로그발생시간	yyyy-mm-dd hh:mm:ss
//server_idx	int	서버 인덱스	1-base index 
//game_server_no	int	게임서버번호	9999 (월드정보두자리+ 채널정보두자리)
//log_type	int	로그종류*	
//account_id	varchar(12)	계정 id	
//char_name	varchar(16)	캐릭터 이름	행위 주체
//ip_addr	varchar(15)	아이피주소	행위 주체
//map_group_id	varchar(5)	맵 그룹 ID	‘99-99’
//position	varchar(17)	맵 상의 위치	‘999-999999-999999’
//EventPoint	Int	이벤트처리 포인트	Default - 0
//etc	varchar(64)	기타정보	로그 종류에 따라 기록 정보가 다름


void CPCMain::Logging_Event(CPC *pOwner, CEventCheck* pEventCheck, int iCount /*=1*/, TCHAR* pszEtc /* =NULL */)
{
	if(!pOwner || !pEventCheck || (iCount<0)) return;

	if(pEventCheck->CheckEvent())
	{
		COSPPacket4Log log;
		
		log.SetCommand((OSPCommandID4Log)LOG_CHAR_ETC);
		log.PushBack(pEventCheck->GetEventID());
		TCHAR szTime[40]={0,};
		time_t tms;

		time(&tms);
		{
			struct tm * ptm;

			ptm = ::localtime(&tms);
			if(!ptm) return ;

			_stprintf(szTime,"%04d-%02d-%02d %02d:%02d:00", ptm->tm_year+1900,ptm->tm_mon+1,ptm->tm_mday, ptm->tm_hour,ptm->tm_min);
		}
		log.PushBack(szTime);	
		log.PushBack((UINT)g_WorldID);
		log.PushBack((UINT)g_ServerID);

		if(pEventCheck->IsAddition())
			log.PushBack("601");					// 
		else
			log.PushBack("602");					// 

		log.PushBack(pOwner->GetLoginID());
		log.PushBack(pOwner->GetName());
		log.PushBack(pOwner->GetPeerIPAddress());

		TCHAR szBuf[MAX_PATH] = {0,};
		_stprintf(szBuf,"%02d-%02d",pOwner->GetStageID(),pOwner->GetMapGroupID());				// "99-99" (StageID-MapGroupID)
		log.PushBack(szBuf);				
		_stprintf(szBuf,"%03d-%06d-%06d",0,(int)pOwner->GetPosX(),(int)pOwner->GetPosY());		// "999-999999-999999" (MapID-X-Y)
		log.PushBack(szBuf);		
		log.PushBack(pEventCheck->GetEventPoint()*iCount);					// 

		if(pszEtc)
		{
			log.PushBack(pszEtc);
		}
		else
		{
			log.PushBack("-");					
		}

		log.Finalize();

		GetOSPEventLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength());
	}
}