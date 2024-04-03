// MapManager.cpp

#include "stdafx.h"

#include "MapManager.h"

#include "../LataleMapLoader/SPStageManager.h"
#include "../LataleMapLoader/SPResourceDef.h"
#include "../LataleMapLoader/LDPLoader.h"
#include "Character.h"
#include "Monster.h"
#include "BattleSystem.h"
#include "LTAutoPtr.h"
#include "PC.h"
#include "PCManager.h"
#include "PCMain.h"
#include "../LataleMapLoader/SPGOBCoordPhysics.h"


#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern int g_iServerType;

CMapManager* CMapManager::m_pInstance = NULL;

CMapManager::CMapManager(void)
{
}

CMapManager::~CMapManager(void)
{
	SPStage* pStage = NULL;
	vector<SPStage*>::iterator posStage = g_StageManager.m_vpStageList.begin();
	SPTerrainAttribute* pAttr;

	while(posStage!= g_StageManager.m_vpStageList.end())
	{
		pStage = (SPStage*)*posStage;
		if(pStage)
		{
			vector<SPTerrainAttribute*>& vpTerrainAttribute = pStage->m_vpTerrainAttribute;
			if(!vpTerrainAttribute.empty())
			{
				vector<SPTerrainAttribute*>::iterator pos;
				for(pos = vpTerrainAttribute.begin();pos!=vpTerrainAttribute.end();++pos)
				{
					pAttr = *pos;
					SAFE_DELETE(pAttr);
				}
				vpTerrainAttribute.clear();
			}
		}
		++posStage;
	}
	g_StageManager.m_vpStageList.clear();

	// É¾³ý
	for(STL_CStageSetting_i it = m_stlStageSetting.begin(); it != m_stlStageSetting.end(); ++it)
	{
		if((*it).second) delete (*it).second;
	}
	m_stlStageSetting.clear();
}

bool CMapManager::Init(void)
{
	CLDPLoader ldtLoader;

	ldtLoader.Init();

	if(!ldtLoader.LoadMapInfo(RES_FNAME_LDT_MAP_INFO))
	{
		/* Loging */
		assert(false && "CMapManager::Init() failed");
		return false;
	}

	return true;
}

bool CMapManager::LoadMaps(TCHAR* pszDir,TCHAR* pszStageInfoFile)
{
	Log_WriteToFile(CLogManager2::LOG_TRACE,"Loading Stage & Map Information :\n");

	SPStageLoader stageLoader;
	
	// 1. Stage Á¤º¸ ÆÄÀÏ ·Îµù
	//if(stageLoader.LoadStageDataText(&g_StageManager.m_vpStageList,pszDir,pszStageInfoFile) < 1) 
	if(stageLoader.LoadStageBinary(&g_StageManager.m_vpStageList,pszDir,pszStageInfoFile) < 1) 
	{
		Log_WriteToFile(CLogManager2::LOG_TRACE,"\tStageFileName=[%s%s] %s",pszDir,pszStageInfoFile,STRING_FAILED);
		return false;
	}
	else
		Log_WriteToFile(CLogManager2::LOG_TRACE,"\tStageFileName=[%s%s] %s",pszDir,pszStageInfoFile,STRING_OK);

	// ÇöÀçÀÇ ½ÃÀÛ ¸Ê, ±×·ì, ½ºÅ×ÀÌÁö¸¦ ÁöÁ¤ÇÑ´Ù //»ç¿ëÀÚ Á¤º¸¸¦ ÀÌ¿ëÇÏ¿© ¼³Á¤ÇØ¾ß ÇÒ°ÍÀÌ´Ù.
	g_StageManager.SetCurMapIndex(1, 0, 0);

	if(!GetSynchManager()->Init(stageLoader.GetStageCount())) 
	{
		Log_WriteToFile(CLogManager2::LOG_TRACE,"SynchManager::Init() : %s",STRING_FAILED);
		return false;
	}

	SPStage* pStage = NULL;
	vector<SPStage*>::iterator posStage;

	// 2. °¢ Stage::Map ÆÄÀÏ ·Îµù
	for(posStage = g_StageManager.m_vpStageList.begin();posStage!= g_StageManager.m_vpStageList.end();posStage++)
	{
		pStage = (SPStage*)*posStage;
		if(pStage)
		{
			if(!LoadStage(pszDir,pStage))
			{
				return false;
			}
		}
		else return false; 
	}

	return true;
}

bool CMapManager::LoadStage( TCHAR* pszDir, SPStage* pStage /*= NULL*/)
{
	if(0 == pStage)
		return false;

	UINT uiStageID,uiMapGroupID,uiSynchRegionWidth,uiSynchRegionHeight;
	UINT uiMapWidth,uiMapHeight;

	uiStageID = (UINT)pStage->m_iStageID;
	uiSynchRegionWidth = pStage->m_iSyncRegionWidth;
	uiSynchRegionHeight = pStage->m_iSyncRegionHeight;

	if(!GetSynchManager()->AddStage(uiStageID,pStage->m_iGroupCount)) 
	{
		Log_WriteToFile(CLogManager2::LOG_TRACE,"\tStageName=[%s] StageID=[%d] MapGroupCount=[%d] : %s",
			pStage->m_strStageName.c_str(),(int)uiStageID, (int)pStage->m_iGroupCount,STRING_FAILED);

		return false;
	}
	else
	{
		Log_WriteToFile(CLogManager2::LOG_TRACE,"\tStageName=[%s] StageID=[%d] MapGroupCount=[%d] SynchRegionSize=[%d,%d]: %s",
			pStage->m_strStageName.c_str(),(int)uiStageID, (int)pStage->m_iGroupCount,
			(int)uiSynchRegionWidth,(int) uiSynchRegionHeight,STRING_OK);
	}

	SPTerrainAttribute*	pTerrainAttribute;
	string strFile = "";

	//
	std::vector<SPMapGroup*>::iterator iterMapGroup;
	std::vector<SPMapInfo*>::iterator iterMap;
	int iCounter = 0;	
	SPMapGroup* pMapGroup = NULL;
	SPMapInfo* pMapInfo = NULL;


	// MapGorup Loading...
	for(iterMapGroup = pStage->m_vpMapGroup.begin(); 
		iterMapGroup != pStage->m_vpMapGroup.end(); 
		++iterMapGroup) 
	{
		iCounter = 0;	
		pMapGroup = *iterMapGroup;
		if(!pMapGroup) 
		{
			Log_WriteToFile(CLogManager2::LOG_TRACE,"\t\tMapGroupName=[%s] MapGroupID=[%d/%d] : %s",
					pMapGroup->m_strGroupName.c_str(),(int)pMapGroup->m_iGroupID , (int)pStage->m_iGroupCount,STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_TRACE,"\t\tMapGroupName=[%s] MapGroupID=[%d/%d]\n",
				pMapGroup->m_strGroupName.c_str(),(int)pMapGroup->m_iGroupID , (int)pStage->m_iGroupCount);

			Log_WriteToFile(CLogManager2::LOG_TRACE,"\t\tMapLink=[%s]\n",((pMapGroup->m_iMapLink == MAP_LINK_HORIZONTAL)? "MAP_LINK_HORIZONTAL" : (pMapGroup->m_iMapLink == MAP_LINK_VERTICAL)?"MAP_LINK_VERTICAL" : "MAP_LINK_NULL"));
		}

		// Map Loading...
		//for(int i=0;i<pMapGroup->m_iMapCount;++i)

		for(iterMap = pMapGroup->m_vpMapInfo.begin(), iCounter = 0;
			iterMap != pMapGroup->m_vpMapInfo.end();
			++iterMap, iCounter++)
		{
			pMapInfo = *iterMap;
			//pMapInfo = &pMapGroup->m_pMapInfo[i];

			if(!pMapInfo)
			{
				return false;
			}

			pTerrainAttribute = NULL;
			pTerrainAttribute = new SPTerrainAttribute;
			if(!pTerrainAttribute)
			{
				assert(false && "new SPTerrainAttribute : FAILED");
				return false;
			}
			pTerrainAttribute->Init();

			strFile = "";		
			strFile = pMapInfo->strAttributeFile;

			Log_WriteToFile(CLogManager2::LOG_TRACE,"\t\t\tMapName=[%s] MapFile=[%s] MapID=[%d/%d]",
				pMapInfo->strMapName.c_str(),pMapInfo->strAttributeFile.c_str(),(int)pMapInfo->iMapID,(int)pMapGroup->m_iMapCount);

//#ifdef _DEBUG
//			{
//				_tprintf("Map = [%s][%d/%d]\n",pMapInfo->strAttributeFile.c_str(),pMapInfo->iMapID,pMapGroup->m_iMapCount );
//			}
//#endif

			if(!pTerrainAttribute->Load(pszDir, strFile, pMapGroup->m_lGroupWidth, pMapGroup->m_lGroupHeight))
			{
				Log_WriteToFile(CLogManager2::LOG_TRACE," : %s%s",STRING_FAILED ,STRING_ENDL);
				// 2005.11.24 dhpark new & delete °Ë»ç¿¡ ÀÇÇØ¼­ Ãß°¡ÇÕ´Ï´Ù.
				delete pTerrainAttribute;
				return false;
			}
			else
			{
				Log_WriteToFile(CLogManager2::LOG_TRACE,"MapSize=[%d,%d] : %s",(int)pMapGroup->m_lGroupWidth ,pMapGroup->m_lGroupHeight,STRING_OK);
			}

			//pTerrainAttribute->SetMapID(pMapInfo->iMapID);

			//ÀüÃ¼ ¸Ê »çÀÌÁî... ·çÆ¾ ³ªÁß¿¡ ¿ÜºÎ·Î »¬°Í
			if(MAP_LINK_HORIZONTAL == pMapGroup->m_iMapLink) {
				pMapInfo->SetMapRect(pMapGroup->m_lGroupWidth,
					0,
					pTerrainAttribute->GetWidth(),
					pTerrainAttribute->GetHeight());

				pMapGroup->m_lGroupWidth += (long)pTerrainAttribute->GetWidth();
				pMapGroup->m_lGroupHeight = (long)pTerrainAttribute->GetHeight();
			}
			else if(MAP_LINK_VERTICAL == pMapGroup->m_iMapLink) {
				pMapInfo->SetMapRect(0,
					pMapGroup->m_lGroupHeight,
					pTerrainAttribute->GetWidth(),
					pTerrainAttribute->GetHeight());

				pMapGroup->m_lGroupWidth = (long)pTerrainAttribute->GetWidth();
				pMapGroup->m_lGroupHeight += (long)pTerrainAttribute->GetHeight(); 
			}
			else if(MAP_LINK_NULL == pMapGroup->m_iMapLink) {
				pMapInfo->SetMapRect(0,
					0,
					pTerrainAttribute->GetWidth(),
					pTerrainAttribute->GetHeight());

				pMapGroup->m_lGroupWidth = (long)pTerrainAttribute->GetWidth();
				pMapGroup->m_lGroupHeight = (long)pTerrainAttribute->GetHeight();
			}

			pStage->m_vpTerrainAttribute.push_back(pTerrainAttribute);
		}		

		// Server-side 
		//{
			uiMapWidth = pMapGroup->m_lGroupWidth;
			uiMapHeight = pMapGroup->m_lGroupHeight;
			uiMapGroupID = pMapGroup->m_iGroupID;

			if(!GetSynchManager()->AddMapGroup(uiStageID,uiMapGroupID,uiMapWidth,uiMapHeight,uiSynchRegionWidth,uiSynchRegionHeight)) 
			{
				return false;
			}

			Log_WriteToFile(CLogManager2::LOG_TRACE,"\t\t\tMapGroupSize=[%d,%d]%s",(int)pMapGroup->m_lGroupWidth,pMapGroup->m_lGroupHeight,STRING_ENDL);

			// Battle Field ¼³Á¤
			//{
				// 2006.05.19 dhpark ¸ÊÀÇ ±×·ìÅ¸ÀÔÀ» SyncMap¿¡ ¼³Á¤ÇÕ´Ï´Ù. ¼­¹ö´Â SyncMapÀ» »ç¿ëÇÕ´Ï´Ù.
				// 2007.05.22 dhpark ±âº»½ºÅ×ÀÌÁö¿©¼­ ÀÎ´ø¾ÆÀÌµð¸¦ 0À¸·Î ¼³Á¤ÇÕ´Ï´Ù.
				CSynchMap* pSynchMap = GetSynchManager()->GetSynchMap(uiStageID,uiMapGroupID,0);
				if(pSynchMap)
				{
					pSynchMap->SetMapGroupType(pMapGroup->GetType());
				}
			//}
		//}
	}

	////ÇöÀçÀÇ ±×·ì¿¡ ÇØ´çÇÏ´Â Å©±â¸¦ ½ÇÁ¦ È­¸é¿¡ Àû¿ëÇØ¾ß ÇÑ´Ù.
	//m_fLenX = m_pParent->GetMapGroup()->m_lGroupWidth;
	//m_fLenY = m_pParent->GetMapGroup()->m_lGroupHeight;
	//m_pParent->SetLength(m_fLenX, m_fLenY);

	return true;
}

CStageSetting* CMapManager::FindStage(UINT32 uiStageID)
{
	STL_CStageSetting_i	it		= m_stlStageSetting.find(uiStageID);
	if (it == m_stlStageSetting.end())
		return NULL;

	return (*it).second;
}

CMapSetting* CMapManager::FindMapSetting(UINT32 uiStageID, UINT32 uiMapID)
{
	CStageSetting*		pStageSetting	= FindStage(uiStageID);
	if (pStageSetting == NULL)
		return NULL;

	CMapSetting*		pMapSetting		= NULL;
	for (std::vector<CMapSetting*>::iterator pos = pStageSetting->m_vecMapSettings.begin(); pos != pStageSetting->m_vecMapSettings.end(); ++pos)
	{
		pMapSetting		= *pos;
		if (pMapSetting == NULL)
			continue;
		if (uiMapID == pMapSetting->m_uiMapID)
			return pMapSetting;
	}
	return NULL;
}

bool CMapManager::SetInfo(CMapSetting* pMapSetting)
{
	if (pMapSetting == NULL)
		return false;

	CStageSetting*		pStageSetting	= FindStage(pMapSetting->m_uiStageID);
	if (pStageSetting == NULL)
	{
		pStageSetting		= new CStageSetting;
		pStageSetting->m_uiStageID		= pMapSetting->m_uiStageID;
		m_stlStageSetting.insert(STL_CStageSetting_vt(pStageSetting->m_uiStageID, pStageSetting));
	}
	if (pMapSetting->m_uiCheckTime > 0 && pStageSetting->m_uiCheckTime == 0)
	{
		// ´æÔÚÒ»¸ömapÐèÒª¼ì²éÊ±¼ä£¬ÔòÕû¸östage¶¼ÐèÒª¼ì²é
		pStageSetting->m_uiCheckTime	= pMapSetting->m_uiCheckTime;
	}

	CMapSetting*		pMapSetting1		= NULL;
	for (std::vector<CMapSetting*>::iterator pos = pStageSetting->m_vecMapSettings.begin(); pos != pStageSetting->m_vecMapSettings.end(); ++pos)
	{
		pMapSetting1		= *pos;
		if (pMapSetting1 == NULL)
			continue;
		if (pMapSetting1->m_uiMapID == pMapSetting->m_uiMapID)
			return false;
	}

	pStageSetting->m_vecMapSettings.push_back(pMapSetting);

	return true;
}

bool CMapManager::GetItemPublicFlag(UINT32 uiStageID, UINT32 uiMapGroupID)
{
	CMapSetting*	pMapSetting	= FindMapSetting(uiStageID, uiMapGroupID);
	if (pMapSetting == NULL)
		return false;
	if (pMapSetting->m_uiItemPublicFlag == 0)
		return false;
	return true;
}

void CMapManager::Process()
{
	CStageSetting*		pStageSetting		= NULL;
	CMapSetting*		pMapSetting			= NULL;
	CSynchMap*			pSynchMap			= NULL;
	OBJECT_LIST			vObjects			= {0,};
	UINT16				pos1				= 0;

	time_t				tmCurTime			= time(&tmCurTime);
	struct tm*			t					=  localtime(&tmCurTime);
	UINT32				uTime				= t->tm_hour*100 + t->tm_min;
	CPC*				pPC					= NULL;
	CHARID				targetID			= 0;

	if (g_iServerType != PEERTYPE_SERVER_GS)
		return;

	// ±éÀúËùÓÐµÄµØÍ¼£¬¼ì²éÊÇ·ñÓ¦¸Ã½«ÈËÊýÌß³öÈ¥
	for(STL_CStageSetting_i it = m_stlStageSetting.begin(); it != m_stlStageSetting.end(); ++it)
	{
		pStageSetting		= (*it).second;
		if (pStageSetting == NULL)
			continue;
		if (pStageSetting->m_uiCheckTime == 0)
			continue;
		for (std::vector<CMapSetting*>::iterator pos = pStageSetting->m_vecMapSettings.begin(); pos != pStageSetting->m_vecMapSettings.end(); ++pos)
		{
			pMapSetting		= *pos;
			if (pMapSetting == NULL)
				continue;
			if (pMapSetting->m_uiCheckTime == 0)
				continue;
			// ¼ì²éÊ±¼äÊÇ·ñ¿ª·Å£¬²»¿ª·¢ÔòÐèÒªÌßµôËùÓÐµÄÍæ¼Ò
			if (pMapSetting->CheckOpenOfTime(uTime) == true)
				continue;
			// ÌßµôµØÍ¼ÉÏµÄËùÓÐÍæ¼Ò
			pSynchMap		= GetSynchManager()->GetSynchMap(pMapSetting->m_uiStageID, pMapSetting->m_uiMapID, 0);
			if (pSynchMap == NULL)
				continue;
			for (UINT n = 0; n < pSynchMap->GetMaxRegions(); ++n)
			{
				if (pSynchMap->GetPCCount(n) == 0)
					continue;

				vObjects.clear();

				pSynchMap->GetBelongedObjects(n+1, CLASS_ID_AVATAR, vObjects);
				for (pos1 = vObjects.begin(); pos1 < vObjects.end(); ++pos1)
				{
					targetID = vObjects.uiObjectList[pos1];

					pPC = GetPCMgr()->Find(targetID);
					CLTAutoPtr<CPC> apPC2(pPC);
					if (NULL == pPC)
						continue;

					// ×ÀÃæ\ÌßÈË.h
					pPC->SetAction(ACTION_STOP);
					// È¡Íæ¼Ò±£´æÎ»ÖÃ

					DEST_SPOT			Dest	= 
					{
						0,
						pMapSetting->m_uiJumpStageID,
						pMapSetting->m_uiJumpMapGroupID,
						pMapSetting->m_uiJumpMapID,
						pMapSetting->m_uiJumpMapX,
						pMapSetting->m_uiJumpMapY,
					};

					if (NULL != GetSynchManager()->GetSynchMap(pMapSetting->m_uiJumpStageID, pMapSetting->m_uiJumpMapGroupID, 0))
					{
						// Ìø×ªµ½Ö¸¶¨µÄµØµã
						CPCMain::OnPortalEvent(pPC, &Dest);
						continue;	
					}

					// Ìø×ªÔÚ±£´æµã³öÉú
					if (false == CPCMain::PortalSavePoint(pPC, pPC->GetRevivalMap()))
					{
						// ... ÈÕÖ¾
					}
				}
			}
		}

	}
}

//////////////////////////////////////////////////////////////////////////////////////////
// class CStageSetting;
CStageSetting::CStageSetting()
{
	m_uiStageID				= 0;
	m_uiCheckTime			= 0;
}

CStageSetting::~CStageSetting()
{
	Clear();
}

void CStageSetting::Clear()
{
	CMapSetting*		pMapSetting;

	for (std::vector<CMapSetting*>::iterator pos = m_vecMapSettings.begin(); pos != m_vecMapSettings.end(); ++pos)
	{
		pMapSetting			= *pos;
		if (pMapSetting == NULL)
			continue;
		delete pMapSetting;
	}
	m_vecMapSettings.clear();
	m_uiStageID		= 0;
	m_uiCheckTime	= 0;
}

//////////////////////////////////////////////////////////////////////////////////////////
// class CMapSetting;
CMapSetting::CMapSetting()
{
	Clear();
}

CMapSetting::~CMapSetting()
{
	Clear();
}

void CMapSetting::Clear()
{
	m_uiCheckTime		= 0;
	memset(&m_tTime1, 0, sizeof(m_tTime1));
	memset(&m_tTime2, 0, sizeof(m_tTime2));
	memset(&m_tTime3, 0, sizeof(m_tTime3));
	memset(&m_tTime4, 0, sizeof(m_tTime4));
	memset(&m_tTime5, 0, sizeof(m_tTime5));
	m_uiMaxNum		= 0;
	m_strName.clear();
	m_uiJumpStageID		= 0;
	m_uiJumpMapGroupID	= 0;
	m_uiJumpMapID		= 0;
	m_uiJumpMapX		= 0;
	m_uiJumpMapY		= 0;
	m_uiNoticeItem		= 0;
	m_uiNoticeItemSet	= 0;
	m_uiStageID			= 0;
	m_uiMapID			= 0;
}

bool CMapSetting::CheckOpenOfTime(UINT32 t)
{
	if (m_tTime1.uiTimeBegin < t && m_tTime1.uiTimeEnd > t)
	{
		return true;
	}

	if (m_tTime2.uiTimeBegin < t && m_tTime2.uiTimeEnd > t)
	{
		return true;
	}

	if (m_tTime3.uiTimeBegin < t && m_tTime3.uiTimeEnd > t)
	{
		return true;
	}

	if (m_tTime4.uiTimeBegin < t && m_tTime4.uiTimeEnd > t)
	{
		return true;
	}

	if (m_tTime5.uiTimeBegin < t && m_tTime5.uiTimeEnd > t)
	{
		return true;
	}


	return false;
}

