#include "stdafx.h"
#include "MsgBoard.h"

#include "../LataleMapLoader/SPLDTFile.h"
#include "../LataleMapLoader/SPLDTManager.h"
#include "../LataleMapLoader/LDPLoader.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"
#include "EntityFactory.h"

CMsgBoardObject::CMsgBoardObject()
{
	ReSet();
}

CMsgBoardObject::~CMsgBoardObject()
{

}

void CMsgBoardObject::ReSet()
{
	m_iStageID = 0;
	m_iMapGroupID = 0;
	m_iIndunID = 0;
	m_PosX = 0;
	m_PosY = 0;
	m_uiRegionID = 0;

	SetClassID(CLASS_ID_MSGBOARD_OBJECT);

	memset(&m_stInfo, 0, sizeof(STMsgBoardInfo));
	memset(m_szMsg, 0, 256);
	memset(&m_tTime, 0, sizeof(time_t));

	memset(m_szPCName, 0, LEN_NAME);
}

bool CMsgBoardObject::CheckDel(time_t tNow)
{
	if (tNow - m_tTime > m_stInfo.uLastTime)
	{
		return true;
	}
	return false;
}


bool CMsgBoardObject::CheckDelID(ITEMID id)
{
	if (m_stInfo.uDestoryID != id)
	{
		return false;
	}

	return true;
}

bool CMsgBoardObject::Init(CPC *pPC, PSTMSGBOARDINFO pstboardInfo, int iPosX, int iPosY, char * szMsg)
{
	if (NULL == pPC || szMsg == NULL)
	{
		return false;
	}

	ReSet();

	float fPosX = pPC->GetPosX(), fPosY = pPC->GetPosY();
	m_PosX = my_ftol(fPosX);
	m_PosY = my_ftol(fPosY);

	if (abs(m_PosX - iPosX) > 400 || abs(m_PosY - iPosY) > 400)
	{
		return false;
	}

	m_PosX = iPosX;
	m_PosY = iPosY;

	m_iStageID = pPC->GetStageID();
	m_iMapGroupID = pPC->GetMapGroupID();
	m_iIndunID = pPC->GetIndunID();

	memcpy(&m_stInfo, pstboardInfo, sizeof(STMsgBoardInfo));
	strcpy(m_szMsg, szMsg);
	strcpy(m_szPCName, pPC->GetName());

	///记录进入场景时间
	m_tTime = time(NULL);

	return true;
}

bool CMsgBoardObject::EnterMap()
{
	CSynchMap* pSynchMap = GetSynchManager()->GetSynchMap(m_iStageID, m_iMapGroupID, m_iIndunID);
	if(pSynchMap)
	{
		m_uiRegionID = pSynchMap->CalcRegion(m_PosX, m_PosY);
		if(m_uiRegionID > 0)
		{
			CCharacter* pTarget = NULL;
			UINT32 targetID = 0;

			SynchRegionSet aroundRegions;
			OBJECT_LIST	vObjects = {0,};
			UINT16 pos = 0;
			CSessionContext* pSessionContext = NULL;
			GU_ID guid = 0;

			pSynchMap->CalcAroundRegions(m_uiRegionID,aroundRegions,true);
			for(register int i=0;i<9;++i)
			{
				pSynchMap->GetBelongedObjects(aroundRegions.elements[i],CLASS_ID_AVATAR,vObjects);
				for(pos = vObjects.begin();pos < vObjects.end();++pos)
				{
					targetID = vObjects.uiObjectList[pos];

					if(targetID < 1) continue;
					pTarget = GetPCMgr()->Find(targetID);
					CLTAutoPtr<CCharacter> apEvent2(pTarget);
					if(pTarget)
					{
						pSessionContext = pTarget->GetSocketContext();
						if(pSessionContext && pSessionContext->IsValidSocketHandle())
						{
							SendSynchPacket(pTarget->GetSocketContext(), NAV_SC_INSIGHT);
						}
						else
						{
							guid = GetGlobalID(CLASS_ID_AVATAR,targetID);
							pSynchMap->Delete(aroundRegions.elements[i],guid);
						}
					}
					else
					{
						guid = GetGlobalID(CLASS_ID_AVATAR,targetID);
						pSynchMap->Delete(aroundRegions.elements[i],guid);
					}
				}
				vObjects.clear();
			}

			pSynchMap->Insert(m_uiRegionID,GetGUID());

			return true;
		}

		return false;
	}

	return false;
}

void CMsgBoardObject::LeaveMap()
{
	CSynchMap* pSynchMap = GetSynchManager()->GetSynchMap(m_iStageID, m_iMapGroupID, m_iIndunID);
	if(pSynchMap)
	{
		if(m_uiRegionID > 0)
		{
			CCharacter* pTarget = NULL;
			UINT32 targetID = 0;

			SynchRegionSet aroundRegions;
			OBJECT_LIST	vObjects = {0,};
			UINT16 pos = 0;
			CSessionContext* pSessionContext = NULL;
			GU_ID guid = 0;

			pSynchMap->CalcAroundRegions(m_uiRegionID,aroundRegions,true);
			for(register int i=0;i<9;++i)
			{
				pSynchMap->GetBelongedObjects(aroundRegions.elements[i],CLASS_ID_AVATAR,vObjects);
				for(pos = vObjects.begin();pos < vObjects.end();++pos)
				{
					targetID = vObjects.uiObjectList[pos];

					if(targetID < 1) continue;
					pTarget = GetPCMgr()->Find(targetID);
					CLTAutoPtr<CCharacter> apEvent2(pTarget);
					if(pTarget)
					{
						pSessionContext = pTarget->GetSocketContext();
						if(pSessionContext && pSessionContext->IsValidSocketHandle())
						{
							SendSynchPacket(pTarget->GetSocketContext(), NAV_SC_OUTOFSIGHT);
						}
						else
						{
							guid = GetGlobalID(CLASS_ID_AVATAR,targetID);
							pSynchMap->Delete(aroundRegions.elements[i],guid);
						}
					}
					else
					{
						guid = GetGlobalID(CLASS_ID_AVATAR,targetID);
						pSynchMap->Delete(aroundRegions.elements[i],guid);
					}
				}
				vObjects.clear();
			}

			pSynchMap->Delete(m_uiRegionID,GetGUID());
			m_uiRegionID = INVALID_REGIONID;
		}
	}
}

void CMsgBoardObject::SendSynchPacket(CSessionContext* pSessionContext,const PACKETID& packetID)
{
	if(!pSessionContext) return;

	SENDPACKET_WITH_SENDQUEUE_BEGIN(packetID)
		if(!MakePacket(packetID,packet))
			return ;
	SENDPACKET_WITH_SENDQUEUE_END(pSessionContext)
}

bool CMsgBoardObject::MakePacket(PACKETID packetID,CPacketComposer& packet)
{
	if(packetID == NAV_SC_INSIGHT)
	{
		packet << GetGUID();
		packet << m_stInfo.iType;
		packet << m_iStageID;
		packet << m_iMapGroupID;
		packet << m_PosX;
		packet << m_PosY;
		packet.PushBack(m_szPCName, LEN_NAME);
		packet.PushBack(&m_tTime, sizeof(time_t));
		packet << strlen(m_szMsg);
		packet.PushBack(m_szMsg, strlen(m_szMsg));		
	}
	else if(packetID == NAV_SC_OUTOFSIGHT)
	{
		packet << GetGUID();
	}
	else 
	{
		return false;
	}

	return true;
}

void CMsgBoardObject::Process(const float& fElapsedTime)
{
	UNREFERENCED_PARAMETER(fElapsedTime);
}


//////////////////////////////////////////////////////////////////////////

CMsgBoardMgr * CMsgBoardMgr::m_pInstance = NULL;

CMsgBoardMgr::CMsgBoardMgr()
{

}

CMsgBoardMgr::~CMsgBoardMgr()
{

}

bool CMsgBoardMgr::LoadMsgBoardInfoLDT(TCHAR* pszDescriptor, bool bSleep)
{
	CLDPLoader ldtLoader;
	ldtLoader.Init();
	SPLDTManager* pLDTManager =ldtLoader.GetLDTManager();
	if(!pLDTManager) return false;

	assert(pLDTManager && pszDescriptor);
	if(!pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile = NULL;
	pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}

	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 3;
	LDT_Field ldtField[fieldCount];
	const char * FieldList[]=
	{
		"_ItemID",
		"_time",
		"_destroy",
	};

	int	iKey;

	STMsgBoardInfo stMsgBoardInfo = {0};

	for( int record = 0; record < recordCount; record++ )
	{
		iKey = pLDTFile->GetPrimaryKey( record );
		
		int j=0;

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		stMsgBoardInfo.iType		= record+1;
		stMsgBoardInfo.uItemID		= ldtField[j].uData.lValue;
		stMsgBoardInfo.uLastTime	= ldtField[++j].uData.lValue;
		stMsgBoardInfo.uDestoryID	= ldtField[++j].uData.lValue;

		m_hmapMsgBoardInfo[stMsgBoardInfo.iType] = stMsgBoardInfo;
		
		if(bSleep) Sleep(10);

	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

bool CMsgBoardMgr::AddMsgBoard(CPC * pPC, ITEMID id, UINT8 uiType, int iPosX, int iPosY, char * szMsg)
{
	if (NULL == pPC)
	{
		return false;
	}

	STL_MsgBoard_HMAP::iterator it = m_hmapMsgBoardInfo.find(uiType);
	if (it == m_hmapMsgBoardInfo.end())
	{
		return false;
	}

	STMSGBOARDINFO* pstInfo = &(it->second);

	if (pstInfo->uItemID != id )
	{
		return false;
	}

	CBaseEntity *pObject = NULL;
	CMsgBoardObject *pMsgBord = NULL;

	pObject = (CBaseEntity*)GetDynamicObjectManager()->New(ENTITY_MSGBOARD_OBJECT);
	pMsgBord = static_cast<CMsgBoardObject*>(pObject);

	CLTAutoPtr <CMsgBoardObject> apMsgBoardObject(pMsgBord);

	if (NULL == pMsgBord)
	{
		return false;
	}

	if(!pMsgBord->Init(pPC, pstInfo, iPosX, iPosY, szMsg))
	{
		return false;
	}

	if(!pMsgBord->EnterMap())
	{
		return false;
	}

	m_mapMsgBoard[pMsgBord->GetGUID()] = pMsgBord;
	
	return true;
}

bool CMsgBoardMgr::DelMsgBoard(CPC * pPC, ITEMID id, GU_ID guid)
{
	stdext::hash_map<GU_ID, CMsgBoardObject*>::iterator it = m_mapMsgBoard.find(guid);
	if (it != m_mapMsgBoard.end())
	{
		CMsgBoardObject * pMsgBord = it->second;
		if (NULL == pMsgBord)
		{
			m_mapMsgBoard.erase(it);
			return false;
		}
		else
		{
			if (!pMsgBord->CheckDelID(id))
			{
				return false;
			}
			pMsgBord->LeaveMap();
			m_mapMsgBoard.erase(it);
			GetDynamicObjectManager()->Release(pMsgBord);

			return true;
		}
	}

	return false;
}

void CMsgBoardMgr::Process()
{
	stdext::hash_map<GU_ID, CMsgBoardObject*>::iterator it = m_mapMsgBoard.begin();
	while(it != m_mapMsgBoard.end())
	{
		CMsgBoardObject * pMsgBord = it->second;
		if (NULL == pMsgBord)
		{
			it = m_mapMsgBoard.erase(it);
			continue;
		}
		else
		{
			time_t tNow = time(NULL);
			if(pMsgBord->CheckDel(tNow))
			{
				pMsgBord->LeaveMap();
				it = m_mapMsgBoard.erase(it);
				GetDynamicObjectManager()->Release(pMsgBord);
				continue;
			}
		}
		it++;
	}
}



