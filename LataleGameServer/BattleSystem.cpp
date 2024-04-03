#include "StdAfx.h"

#include <functional>
#include <algorithm>

#include "StringTable.h"
#include "BattleSystem.h"

#include "../LataleBattleSystem/SPBattleCluster.h"
#include "../LataleMapLoader/SPLDTFile.h"
#include "../LataleMapLoader/SPLDTManager.h"
//	2008－8－18속우륩蛟포폘땡醵똑，侊價츰
#include "../LataleBattleSystem/spbattleloaderlocal.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

CBattleSystem* CBattleSystem::m_pInstance = NULL;
extern TCHAR g_szIniFilePath[MAX_PATH];
extern TCHAR g_szRescourceDir[MAX_PATH];


CBattleSystem::CBattleSystem(void) : m_pBattleCluster(NULL)
{
}

CBattleSystem::~CBattleSystem(void)
{
	if(m_pBattleCluster)
		m_pBattleCluster->Release();
}

bool CBattleSystem::Init()
{
	TCHAR szSection[MAX_PATH];
	TCHAR szResDir[MAX_PATH];

	if(g_ServerID == 0)
		_stprintf(szSection,"%s",STRING_SERVERNAME);					// Default Section
	else
		_stprintf(szSection,"%s_%d",STRING_SERVERNAME,g_ServerID);

	GetPrivateProfileString(szSection,STRING_ENTRY_RESOURCEDIR,"",szResDir,MAX_PATH,g_szIniFilePath);
	if(szResDir[0] == '\0')
	{
		_tprintf("\n[ERROR] INVALID SECTION=[%s]::[%s]\n\n",szSection,STRING_ENTRY_RESOURCEDIR);
		return false;
	}

	string sBattleDataDir = szResDir;
	sBattleDataDir.append(STRING_BATTLE_INFO_FILEPATH);

	string sLog = "Loading BattleTable...\n \tBattleLoader(" + sBattleDataDir + ") : ";

	SPBattleCluster::GetInstance();

	if( !LoadLDTFile(sBattleDataDir) )
	{
		Log_WriteToFile(CLogManager2::LOG_START,"%s [LDTFile load failed]\n",(TCHAR*)sLog.c_str());
		return false;
	}

	m_pBattleCluster = g_pBattleCluster;

	return true;
}

//	#define CREATE_BATTLEDATA

bool CBattleSystem::LoadLDTFile(std::string strBattlePath)
{
#ifdef CREATE_BATTLEDATA
	// CharacterBattle Load
	string strLDTFile;
	strLDTFile = "Data/LDT/MOTIONTYPE.LDT";
	SPLDTFile* pkLDTFile = NULL;
	
	SPLDTManager* pkLDTManager = SPLDTManager::Create();
	if(!pkLDTManager)
		return false;

	pkLDTManager->SetResourceDir(g_szRescourceDir);
	if( !pkLDTManager->LoadLDTFileFromFile(strLDTFile.c_str(), &pkLDTFile) )
		return false;

	int iDataNum, iFieldNum, i, j;
	unsigned int uiAniIndex, uiClassID;
	long lItemID;
	LDT_Field Field;
	string strFileName;

	iDataNum = pkLDTFile->GetItemCount();
	iFieldNum = pkLDTFile->GetFieldCount();
	
	for( i = 0; i < iDataNum; i++ )
	{
		lItemID = pkLDTFile->GetPrimaryKey(i);
		for( j = 0; j < iFieldNum; j++ )
		{
			pkLDTFile->GetField(lItemID, j, Field);

			uiAniIndex = GetGOBSeqKey(lItemID, j + 1);
			if( uiAniIndex )
			{
				strFileName = strBattlePath + Field.uData.pValue + "_r" + ".drg";
				m_BattleLoader.LoadBinaryBattleFile(strFileName, true, false, uiAniIndex);

				strFileName = strBattlePath + Field.uData.pValue + "_r" + ".arg";
				m_BattleLoader.LoadBinaryBattleFile(strFileName, true, true, uiAniIndex);
			}
		}
	}

	// skill
	strLDTFile = "Data/LDT/SKILL_MOTION.LDT";
	if( !pkLDTManager->LoadLDTFileFromFile(strLDTFile.c_str(), &pkLDTFile) )
		return false;

	iDataNum = pkLDTFile->GetItemCount();
	iFieldNum = pkLDTFile->GetFieldCount();

	for( i = 0; i < iDataNum; i++ )
	{
		lItemID = pkLDTFile->GetPrimaryKey(i);
		uiAniIndex = lItemID;

		for( j = 0; j < iFieldNum; j++ )
		{
			pkLDTFile->GetField(lItemID, j, Field);
			if( strcmp(Field.pName, "_Motion") == 0 )
			{
				strFileName = strBattlePath + Field.uData.pValue + "_r" + ".drg";
				m_BattleLoader.LoadBinaryBattleFile(strFileName, true, false, uiAniIndex);

				strFileName = strBattlePath + Field.uData.pValue + "_r" + ".arg";
				m_BattleLoader.LoadBinaryBattleFile(strFileName, true, true, uiAniIndex);
				break;
			}
		}
	}

	// Monster
	strLDTFile = "Data/LDT/GLOBAL_MOB.LDT";
	if( !pkLDTManager->LoadLDTFileFromFile(strLDTFile.c_str(), &pkLDTFile) )
		return false;

	iDataNum = pkLDTFile->GetItemCount();
	iFieldNum = pkLDTFile->GetFieldCount();

	string strSeqName;
	for( i = 0; i < iDataNum; i++ )
	{
		lItemID = pkLDTFile->GetPrimaryKey(i);
		uiClassID = lItemID;

		for( j = 0; j < iFieldNum; j++ )
		{
			pkLDTFile->GetField(lItemID, j, Field);
			if( strcmp(Field.pName, "_Sequence") == 0 )
				strSeqName = Field.uData.pValue;
		}
			
		strFileName = strBattlePath + strSeqName + "_r" + ".drg";
		m_BattleLoader.LoadBinaryBattleFile(strFileName, false, false, 0, uiClassID);

		strFileName = strBattlePath + strSeqName + "_r" + ".arg";
		m_BattleLoader.LoadBinaryBattleFile(strFileName, false, true, 0, uiClassID);
	}

	//	2008－8－18속우륩蛟포폘땡醵똑，侊價츰
	SPBattleLoaderLocal loader;
	strBattlePath = strBattlePath + "BattleData";
	loader.WriteBattleToBuffer();
	loader.WriteFileLocal(strBattlePath.c_str());
#else
	SPBattleLoaderLocal loader;
	strBattlePath = strBattlePath + "BattleData";
	if (!loader.LoadBattleFile(strBattlePath.c_str()))
	{
		return false;
	}
#endif

	return true;
}

//////////////////////////////////////////////////////////////////////////

struct _CompareAccumulatedTickTimeForPC : public binary_function<APCBEATTACKEDINFO,float,bool>
{
	bool operator()(APCBEATTACKEDINFO beAttackedInfo,float fAccumulatedTickTime) const
	{
		return (fAccumulatedTickTime < beAttackedInfo.m_fAccumulatedTickTime)?true:false;
	}
}CompareAccumulatedTickTimeForPC;

struct _CompareAccumulatedTickTimeForMOB : public binary_function<BEATTACKEDINFO,float,bool>
{
	bool operator()(BEATTACKEDINFO beAttackedInfo,float fAccumulatedTickTime) const
	{
		return (fAccumulatedTickTime < beAttackedInfo.m_fAccumulatedTickTime)?true:false;
	}
}CompareAccumulatedTickTimeForMOB;

bool CBattleSystem::GetCollisionBoxForPC(unsigned int uiAnimationIndex,const float& fAccumulatedTickTime,
	RECT& rtCollisionBox, int& iBeAttackedType)
{
	SPCharacterBeAttacked* pAttackee;
	if(!m_pBattleCluster->GetAttack(uiAnimationIndex,&pAttackee))		// vRect
		 return false;

	if(pAttackee->m_BeAttackInfo.empty()) return false;

	vector< APCBEATTACKEDINFO >::iterator iter = pAttackee->m_BeAttackInfo.begin();
	rtCollisionBox = (*iter).m_rtRange;

	while( iter != pAttackee->m_BeAttackInfo.end() )
	{
		if( fAccumulatedTickTime < (*iter).m_fAccumulatedTickTime )
		{
			rtCollisionBox = (*iter).m_rtRange;
			iBeAttackedType = (*iter).m_iBeAttackedIndex;
			break;
		}
		++iter;
	}

	return true;
}
bool CBattleSystem::GetCollisionBoxForMOB(ANIMATION_INDEX iAnimationIndex,const float& fAccumulatedTickTime,RECT& rtCollisionBox,
	unsigned int uiClassID, int& iBeAttackedType)
{
	SPMonsterBeAttacked* pAttackee;

	if(!m_pBattleCluster->GetAttack(iAnimationIndex,&pAttackee, uiClassID))		// vRect
	{
		// for testing

		rtCollisionBox.left = 0;
		rtCollisionBox.top = -100;
		rtCollisionBox.right = 100;
		rtCollisionBox.bottom = 0;

		return true;
	}

	if(pAttackee->m_BeAttackInfo.empty()) return false;

	vector< APCBEATTACKEDINFO >::iterator iter = pAttackee->m_BeAttackInfo.begin();
	rtCollisionBox = (*iter).m_rtRange;

	while( iter != pAttackee->m_BeAttackInfo.end() )
	{
		if( fAccumulatedTickTime < (*iter).m_fAccumulatedTickTime )
		{
			rtCollisionBox = (*iter).m_rtRange;
			iBeAttackedType = (*iter).m_iBeAttackedIndex;
			break;
		}
		++iter;
	}
	
	return true;
}

float CBattleSystem::GetAccumulateTimeForPCAttacker(const unsigned int& uiAnimationIndex)
{
	SPCharacterAttack* pAttacker;
	if(!m_pBattleCluster->GetAttack(uiAnimationIndex,&pAttacker))		// vPoints
		return 0.f;
	if(!pAttacker) return 0.f;

	return pAttacker->m_fAccumulateTime;
} 

float CBattleSystem::GetAccumulateTimeForMOBAttacker(
	const ANIMATION_INDEX& iAnimationIndex, unsigned int uiClassID)
{
	SPMonsterAttack* pAttacker;
	if(!m_pBattleCluster->GetAttack(iAnimationIndex, &pAttacker, uiClassID))		// vPoints
		return 0.f;
	if(!pAttacker) return 0.f;

	return pAttacker->m_fAccumulateTime;
} 

float CBattleSystem::GetCallTickTimeForPCAttacker(const unsigned int& uiAnimationIndex)
{
	SPCharacterAttack* pAttacker;
	if(!m_pBattleCluster->GetAttack(uiAnimationIndex,&pAttacker))		// vPoints
		return 0.f;
	if(!pAttacker) return 0.f;

	return pAttacker->m_fCallTickTime;
} 

float CBattleSystem::GetCallTickTimeForMOBAttacker(
	const ANIMATION_INDEX& iAnimationIndex, unsigned int uiClassID)
{
	SPMonsterAttack* pAttacker;
	if(!m_pBattleCluster->GetAttack(iAnimationIndex, &pAttacker, uiClassID))		// vPoints
		return 0.f;
	if(!pAttacker) return 0.f;

	return pAttacker->m_fCallTickTime;
} 

float CBattleSystem::GetAccumulateTimeForPCAttackee(const unsigned int& uiAnimationIndex)
{
	SPCharacterBeAttacked* pAttackee;
	if(!m_pBattleCluster->GetAttack(uiAnimationIndex,&pAttackee))		// vPoints
		return 0.f;
	if(!pAttackee) return 0.f;

	return pAttackee->m_fAccumulateTime;
} 


float CBattleSystem::GetAccumulateTimeForMOBAttackee(
	const ANIMATION_INDEX& iAnimationIndex, unsigned int uiClassID)
{
	SPMonsterBeAttacked* pAttackee;
	if(!m_pBattleCluster->GetAttack(iAnimationIndex, &pAttackee, uiClassID))		// vPoints
		return 0.f;
	if(!pAttackee) return 0.f;

	return pAttackee->m_fAccumulateTime;
} 

//struct _CheckInRect : public binary_function<ATTACKINFO,RECT,bool>
//{
//	bool operator()(ATTACKINFO attackInfo,RECT rect) const
//	{
//		return ( (rect.top<=attackInfo.m_rtRange.top && attackInfo.m_rtRange.top<=rect.bottom) 
//					&& (rect.left<=attackInfo.m_rtRange.left && attackInfo.m_rtRange.left<=rect.right) );
//	}
//}CheckInRect;
//

bool CBattleSystem::CollisionDetect(const RECT& rtAttackee,const vector<ATTACKINFO>& vAttackerPoints,const FACING& facing)
{
	if(vAttackerPoints.empty()) return false;

	//POINT ptAttacker;
	RECT rcAttacker;
	ATTACKINFO* pAttackInfo = NULL;
	vector<ATTACKINFO>::const_iterator pos = vAttackerPoints.begin();
	for(;pos!=vAttackerPoints.end();++pos)
	{
		pAttackInfo = (ATTACKINFO*)&(*pos);
		if(pAttackInfo)
		{
			/*
			if( facing == FACING_RIGHT )
			{
				rcAttacker.left = pAttackInfo->m_rtRange.left - RECT_SIZE / 2;
				rcAttacker.right = rcAttacker.left + RECT_SIZE;
			}
			else
			{
				rcAttacker.left = -pAttackInfo->m_rtRange.left - RECT_SIZE / 2;
				rcAttacker.right = rcAttacker.left + RECT_SIZE;
			}

			rcAttacker.top = pAttackInfo->m_rtRange.top - RECT_SIZE / 2;
			rcAttacker.bottom = pAttackInfo->m_rtRange.top + RECT_SIZE;

			if( InRect(rcAttacker, rtAttackee) )
				return true;
			*/

			int iWidth = pAttackInfo->m_rtRange.right - pAttackInfo->m_rtRange.left;
			//int iHeight = pAttackInfo->m_rtRange.bottom - pAttackInfo->m_rtRange.top;
			if( facing == FACING_RIGHT )
			{
				rcAttacker.left = pAttackInfo->m_rtRange.left;
				rcAttacker.right = pAttackInfo->m_rtRange.right;
			}
			else
			{
				rcAttacker.left = -pAttackInfo->m_rtRange.left - iWidth;
				rcAttacker.right = rcAttacker.left + iWidth;
			}

			rcAttacker.top = pAttackInfo->m_rtRange.top;
			rcAttacker.bottom = pAttackInfo->m_rtRange.bottom;

			if( InRect(rcAttacker, rtAttackee) )
				return true;
		}
	}

	//vector<ATTACKINFO>::const_iterator pos;
	//pos = find_if(vAttackerPoints.begin(),vAttackerPoints.end(),bind2nd(CheckInRect,rtAttackee));
	//if(pos != vAttackerPoints.end())
	//	return true;

	return false;
}

void CBattleSystem::UpdateCoordinate(vector<ATTACKINFO>& vAttackerPoints,const POINT& ptAttacker)
{
	// attacker의 좌표를 맵 절대 좌표로 변환
	if(vAttackerPoints.empty()) return;

	vector<ATTACKINFO>::const_iterator posAttacker = vAttackerPoints.begin();
	ATTACKINFO* pAttackerInfo = NULL;
	for(;posAttacker!=vAttackerPoints.end();++posAttacker)
	{
		pAttackerInfo = (ATTACKINFO*)&(*posAttacker);
		if(pAttackerInfo)
		{
			pAttackerInfo->m_rtRange += ptAttacker;
		}
	}
}

// PC/MOB의 공격 범위(모든 공격 박스들을 포함하는) RECT boundary 얻기
bool CBattleSystem::GetAttackBoundary(ANIMATION_INDEX iAnimationIndex,RECT& rtBoundary,const FACING& facing,CLASS_ID classID, int& iAttackType)
{
	SPAttack* pAttacker = NULL;
	if(classID == CLASS_ID_AVATAR)
	{
		SPCharacterAttack* pPCAttacker = NULL;
		if(!m_pBattleCluster->GetAttack(iAnimationIndex,&pPCAttacker))				// vPoints
			return false;
		pAttacker = pPCAttacker;
	}
	else
	{
		SPMonsterAttack* pMOBAttacker = NULL;
		if(!m_pBattleCluster->GetAttack(iAnimationIndex,&pMOBAttacker,classID))		// vPoints
			return false;
		pAttacker = pMOBAttacker;
	}

	if(pAttacker)
	{
		rtBoundary.top = rtBoundary.left = rtBoundary.right = rtBoundary.bottom = 0;

		vector<ATTACKINFO>& vAttackerPoints = pAttacker->m_AttackInfo;
		if(vAttackerPoints.empty()) return false;

		RECT rcAttacker;
		ATTACKINFO* pAttackInfo = NULL;
		vector<ATTACKINFO>::const_iterator pos = vAttackerPoints.begin();
		for(;pos!=vAttackerPoints.end();++pos)
		{
			pAttackInfo = (ATTACKINFO*)&(*pos);
			if(pAttackInfo)
			{
				/*
				if( facing == FACING_RIGHT )
				{
					rcAttacker.left = pAttackInfo->m_rtRange.left - RECT_SIZE / 2;
					rcAttacker.right = rcAttacker.left + RECT_SIZE;
				}
				else
				{
					rcAttacker.left = -pAttackInfo->m_rtRange.left - RECT_SIZE / 2;
					rcAttacker.right = rcAttacker.left + RECT_SIZE;
				}
				
				rcAttacker.top = pAttackInfo->m_rtRange.top - RECT_SIZE / 2;
				rcAttacker.bottom = pAttackInfo->m_rtRange.top + RECT_SIZE;
				*/

				int iWidth = pAttackInfo->m_rtRange.right - pAttackInfo->m_rtRange.left;
				//int iHeight = pAttackInfo->m_rtRange.bottom - pAttackInfo->m_rtRange.top;
				if( facing == FACING_RIGHT )
				{
					rcAttacker.left = pAttackInfo->m_rtRange.left;
					rcAttacker.right = pAttackInfo->m_rtRange.right;
				}
				else
				{
					rcAttacker.left = -pAttackInfo->m_rtRange.left - iWidth;
					rcAttacker.right = rcAttacker.left + iWidth;
				}
				
				rcAttacker.top = pAttackInfo->m_rtRange.top;
				rcAttacker.bottom = pAttackInfo->m_rtRange.bottom;

				rtBoundary.top  = min(rtBoundary.top,rcAttacker.top);
				rtBoundary.bottom  = max(rtBoundary.bottom,rcAttacker.bottom);
				rtBoundary.left  = min(rtBoundary.left,rcAttacker.left);
				rtBoundary.right  = max(rtBoundary.right,rcAttacker.right);
			}
		}
		
		iAttackType = pAttacker->m_iAttackType;
		return true;
	}
	return false;
}

//////////////////////////////////////////////////////////////////////////

// ptAttackerPos : 공격자의 맵 좌표
// ptAttackeePos : 피격자의 맵 좌표
// rtAttackee : 피격자의 Current Frame에서의 CollitionBox (Frame 절대 좌표계)
bool CBattleSystem::AttackPC2PC(int iAttackType,const POINT& ptAttackerPos,const POINT& ptAttackeePos,const RECT& rtAttackee,const FACING& facing)
{
	// 피격자의 CollistionBox를 공격자의 Frame 절대 좌표계로 변환
	POINT ptRelativeDist = ptAttackeePos - ptAttackerPos;
	RECT rtRelativeRect = rtAttackee;
	rtRelativeRect += ptRelativeDist;		// 공격자 절대 좌표계상의 피격자 CollistionBox 

	SPCharacterAttack* pAttacker;
	if(!m_pBattleCluster->GetAttack(iAttackType,&pAttacker))		// vPoints
		return false;

	return CollisionDetect(rtRelativeRect,pAttacker->m_AttackInfo,facing);
}
bool CBattleSystem::AttackPC2MOB(int iAttackType,const POINT& ptAttackerPos,const POINT& ptAttackeePos,const RECT& rtAttackee,const FACING& facing)
{
	return AttackPC2PC(iAttackType,ptAttackerPos,ptAttackeePos,rtAttackee,facing);
}
bool CBattleSystem::AttackMOB2PC(int iAttackType,const POINT& ptAttackerPos,const POINT& ptAttackeePos,const RECT& rtAttackee,const FACING& facing, unsigned int uiClassID)
{
	// 피격자의 CollistionBox를 공격자의 Frame 절대 좌표계로 변환
	POINT ptRelativeDist = ptAttackeePos - ptAttackerPos;
	RECT rtRelativeRect = rtAttackee;
	rtRelativeRect += ptRelativeDist;		// 공격자 절대 좌표계상의 피격자 CollistionBox 

	SPMonsterAttack* pAttacker;
	if(!m_pBattleCluster->GetAttack((ANIMATION_INDEX)iAttackType,&pAttacker, uiClassID))		// vPoints
		return false;

	return CollisionDetect(rtRelativeRect,pAttacker->m_AttackInfo,facing);
}

//////////////////////////////////////////////////////////////////////////

//#if 0
//
//bool CBattleSystem::AttackPC2PC(const int& iAttackType,const POINT& ptAttacker,const POINT& ptAttackee)
//{
//	SPCharacterAttack* pAttacker;
//	SPCharacterBeAttacked* pAttackee;
//	m_pBattleCluster->GetAttack((ANIMATION_INDEX)iAttackType,&pAttacker);		// vPoints
//	m_pBattleCluster->GetAttack((ANIMATION_INDEX)iAttackType,&pAttackee);		// vRect
//
//	// attackee의 피격 충돌박스를 attacker에 대한 상대 좌표로 변환한 후, 충돌 체크 수행
//	//{
//		// attackee의 좌표 보정
//		vector<APCBEATTACKEDINFO>::iterator posAttackee = pAttackee->m_BeAttackInfo.begin();
//		if(posAttackee == pAttackee->m_BeAttackInfo.end()) return false;
//		APCBEATTACKEDINFO* pAttackeeInfo = (APCBEATTACKEDINFO*)&(*posAttackee);
//		if(!pAttackeeInfo) return false;
//
//		POINT ptRelativeDist = ptAttackee - ptAttacker;
//		RECT rtAttackee = pAttackeeInfo->m_rtRange;
//		rtAttackee += ptRelativeDist;	// Attacker에 대한 상대 좌표로 변환
//
//		if(CollisionDetect(rtAttackee,pAttacker->m_AttackInfo))
//		{
//			return true;
//		}
//	//}
//	return false;
//}
//
//bool CBattleSystem::AttackPC2MOB(const int& iAttackType,const POINT& ptAttacker,const POINT& ptAttackee)
//{
//	SPCharacterAttack attacker;
//	SPMonsterBeAttacked attackee;
//	m_pBattleCluster->GetAttack((ANIMATION_INDEX)iAttackType,attacker);
//	m_pBattleCluster->GetAttack((ANIMATION_INDEX)iAttackType,attackee);
//
//	//{
//		// attacker의 좌표를 맵 절대 좌표로 변환
//		UpdateCoordinate(attacker.m_AttackInfo,ptAttacker);
//
//		vector<BEATTACKEDINFO>::const_iterator posAttackee = attackee.m_BeAttackInfo.begin();
//		if(posAttackee == attackee.m_BeAttackInfo.end()) return false;
//		BEATTACKEDINFO* pAttackeeInfo = (BEATTACKEDINFO*)&(*posAttackee);
//		if(!pAttackeeInfo) return false;
//
//		pAttackeeInfo->m_rtRange += (POINT)ptAttackee;
//
//		if(CollisionDetect( pAttackeeInfo->m_rtRange,attacker.m_AttackInfo))
//		{
//			return true;
//		}
//	//}
//	return false;
//}
//
//bool CBattleSystem::AttackMOB2PC(const int& iAttackType,const POINT& ptAttacker,const POINT& ptAttackee)
//{
//	SPMonsterAttack attacker;
//	SPCharacterBeAttacked attackee;
//	m_pBattleCluster->GetAttack((ANIMATION_INDEX)iAttackType,attacker);
//	m_pBattleCluster->GetAttack((ANIMATION_INDEX)iAttackType,attackee);
//
//	//{
//		// attacker의 좌표를 맵 절대 좌표로 변환
//		UpdateCoordinate(attacker.m_AttackInfo,ptAttacker);
//
//		vector<APCBEATTACKEDINFO>::const_iterator posAttackee = attackee.m_BeAttackInfo.begin();
//		if(posAttackee == attackee.m_BeAttackInfo.end()) return false;
//		APCBEATTACKEDINFO* pAttackeeInfo = (APCBEATTACKEDINFO*)&(*posAttackee);
//		if(!pAttackeeInfo) return false;
//
//		pAttackeeInfo->m_rtRange += (POINT)ptAttackee;
//
//		if(CollisionDetect( pAttackeeInfo->m_rtRange,attacker.m_AttackInfo))
//		{
//			return true;
//		}
//	//}
//	return false;
//}
//
//#endif

//////////////////////////////////////////////////////////////////////////
#ifdef _DEBUG

struct _DumpAttackInfo : unary_function<ATTACKINFO,void>
{
	void operator()(ATTACKINFO attackInfo)
	{
		attackInfo;
	}
}DumpAttackInfo;

void CBattleSystem::Dump()
{
	/*
	vector<SPCharacterAttack>*		pPCAttackerList = m_pBattleCluster->GetPCAttackerList();
	vector<SPCharacterAttack>::const_iterator posPCAttacker = pPCAttackerList->begin();

	DebugPrint("BattleSystem::Dump() ==========PCAttacker================\n");

	SPCharacterAttack* pPCAttacker = NULL;
	while(posPCAttacker != pPCAttackerList->end())
	{
		pPCAttacker = (SPCharacterAttack*)&(*posPCAttacker);
		pPCAttacker->Dump();
 		++posPCAttacker;
	}

	DebugPrint("BattleSystem::Dump() ==========MOBAttaker================\n\n");

	map<UINT,vector<SPMonsterAttack> >*		pMOBAttackerList = m_pBattleCluster->GetMOBAttackerList();
	map<UINT,vector<SPMonsterAttack> >::const_iterator posMOBAttacker = pMOBAttackerList->begin();
	

	//while(posMOBAttacker != pMOBAttackerList->end())
	//{
	//	vector<SPMonsterAttack>* pvMOBAttack = posMOBAttacker->begin();
	//	if(pvMOBAttack)
	//	{
	//		vector<SPMonsterAttack>::const_iterator pos = pvMOBAttack->begin();
	//		while(pos != pvMOBAttack->end())
	//		{
	//			SPMonsterAttack* pMOBAttack = (SPMonsterAttack*)(*pos);
	//			if(pMOBAttack)	
	//				pMOBAttack->Dump();
	//			++pos;
	//		}
	//	}
	//	++posMOBAttacker;
	//}

	//SPMonsterAttack* pMOBAttacker = NULL;
	//while(posMOBAttacker != pMOBAttackerList->end())
	//{
	//	pMOBAttacker = (SPMonsterAttack*)&(posMOBAttacker->second);
	//	if(pMOBAttacker)
	//	{
	//		pMOBAttacker->Dump();
	//	}
	//	++posMOBAttacker;
	//}

	
	DebugPrint("BattleSystem::Dump() ==========PCAttakee================\n\n");
	vector<SPCharacterBeAttacked>*	pPCAttackeeList = m_pBattleCluster->GetPCAttackeeList();
	vector<SPCharacterBeAttacked>::const_iterator posPCAttackee = pPCAttackeeList->begin();

	SPCharacterBeAttacked* pPCAttackee = NULL;
	while(posPCAttackee != pPCAttackeeList->end())
	{
		pPCAttackee = (SPCharacterBeAttacked*)&(*posPCAttackee);
		pPCAttackee->Dump();
		++posPCAttackee;
	}

	//DebugPrint("BattleSystem::Dump() ==========MOBAttakee================\n\n");
	//map<UINT,vector<SPMonsterBeAttacked> >*	pMOBAttackeeList = m_pBattleCluster->GetMOBAttackeeList();
	//map<UINT,vector<SPMonsterBeAttacked> >::const_iterator posMOBAttackee = pMOBAttackeeList->begin();

	//SPMonsterBeAttacked* pMOBAttackee = NULL;
	//while(posMOBAttackee != pMOBAttackeeList->end())
	//{
	//	pMOBAttackee = (SPMonsterBeAttacked*)&(posMOBAttackee->second);
	//	pMOBAttackee->Dump();
	//	++posMOBAttackee;
	//}

	DebugPrint("BattleSystem::Dump() ==========================\n\n");
	*/
}

#endif
//////////////////////////////////////////////////////////////////////////
