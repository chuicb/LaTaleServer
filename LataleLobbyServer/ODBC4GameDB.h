// ODBC4GameDB.h

#pragma once

#include "CODBCQuery.h"
#include "../LataleGameLogic/ItemStruct.h"

class CODBC4GameDB : public CODBCQuery
{
public:
	CODBC4GameDB(void);
	virtual ~CODBC4GameDB(void);

	// Character Management
	//{
		// 2006.05.11 dhpark 캐릭터 생성후 최초 접속여부를 알기 위해서 PC의 정보를 보다 많이 가져오도록 수정합니다. 
		// 특정 유저의 캐릭터 정보(기본 Figure 포함) 얻기
		bool GetCharList(USERID iUserID, UINT8& byCharCnt, CHARACTER_INFO2 arrCharInfo[], UINT8 arrNewbi[], TIMESTAMP_STRUCT& CurrTime);
		//bool GetCharList(USERID iUserID, DBDataPC& rDBDataPC);
		//bool GetCharList(WORLD_ID worldID,USERID userID,UINT8& nChar,CHARACTER_INFO2 charInfo[],int nMaxChar);

		// 특정 캐릭터 삭제 (userID,charID,SN(주민번호7자리)
		bool DeleteChar(WORLD_ID worldID,USERID userID,CHARID charID,RESULTCODE& resultCode,UINT8& iCurDelCount);

		// 캐릭터 추가
		// 신버전 2005 10 30 일
		bool CreateChar(WORLD_ID worldID, USERID& UserID, RESULTCODE& resultCode,DBDataPC* pDBDataPC);
		//bool CreateChar(WORLD_ID worldID,const CHARACTER_INFO2& charInfo, const CHAR_FIGURE& charFigure,CHARID& charID,RESULTCODE& resultCode);

		bool GetCharFigureInfo2(const CHARID uiCharID, DBPCItem &tDBPCItem);

		// 캐릭터 생성시 기본 QuickSlot 설정을 위해 사용됨
		bool ExSetPCQuickSlot(CHARID uiCharID, QUICK_SLOT tQuickSlot[]);

		// 스킬을 위해서 사용됨.
		bool ExSetPCSkill(CHARID iCharID, CHAR_SKILL &tSkill, short iBaseLv, UINT8 iInitSave, short iSkillPoint);

	//}

	
	bool ExAddPCItem2(USERID iUserID, CHARID iCharID, DBPCItem &tItemData);

	bool CheckHaveCashItem(CHARID uiCharID, UINT8 byContainerType, UINT8& rHaveCashItem);
	bool GetGuildGrade(CHARID uiCharID, UINT8& rGuildGrade);

	bool CheckWeddingStatus(CHARID uiCharID, UINT64& rWeddingID );

};
