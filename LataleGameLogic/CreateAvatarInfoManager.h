// CreateAvatarInfoManager.h

/*
	로비에서 캐릭터 생성시, figure에 관련된 id들에 대한 검증 단계에 사용됨

	GetCreateAvatarInfoManager()->IsWearable(id,gender)

*/

#pragma once
#include "PacketID.h"
#include "ItemStruct.h"

#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	// .NET2003 전용 해시맵 사용때문에.. 
#endif
#include <hash_map>

using namespace stdext;

class SPLDTManager;


typedef struct _CreateAvatarInfo
{
	int id;
	int gender;

}CreateAvatarInfo;

//////////////////////////////////////////////////////////////////////////
// 임시로 잠깐 만 재정의 한다.
/** 미결 */



#define CREATION_INFO_MAX_ITEM 4
#define CREATION_INFO_MAX_SKILL 4
#define CREATION_INFO_MAX_QUICKSLOT 10

typedef struct _CREATION_INFO
{

	DBDataPC	CharInfo;
	DBPCItem	Items[CREATION_INFO_MAX_ITEM];
	CHAR_SKILL	Skills[CREATION_INFO_MAX_SKILL];

	// quick slot
	QUICK_SLOT	QuickSlot[MAX_QUICK_SLOT];

} CREATION_INFO, *PCREATION_INFO;

class CCreateAvatarInfoManager
{
public:
	CCreateAvatarInfoManager(void);
	virtual ~CCreateAvatarInfoManager(void);

	typedef hash_map<UINT,int> hmCreateAvatarInfo;			// <id,gender>

	bool LoadCreationInfoLDT(TCHAR* pszDescriptor);			//RES_FNAME_LDT_CREATION_INFO
	bool LoadCreateAvatarLDT(TCHAR* pszDescriptor);			//RES_FNAME_LDT_CREATEAVATAR	
	

	bool Init();
	void Insert(UINT key,int value);

	// Return value : LT_ERROR_* or LT_NO_ERROR
	int IsWearable(UINT id,int gender);						// 해당 id를 해당 성별 캐릭터가 착용가능한가?

	hmCreateAvatarInfo& GetCreateAvatarInfo(){return m_hmCreateAvatarInfo;}

	int	 GetCharInfo(const CLASS_TYPE Class, const int tGender, DBDataPC *tCharInfo); // 캐릭터 디비 기본 정보 만들기
	int	 MakeChar(const CHARACTER_INFO2& CharInfo, CREATION_INFO& tCreationInfo); // 캐릭터 디비 기본 정보 만들기
	int	 MakeCharFigureItem(const CHAR_FIGURE &CharFigure, DBPCItem PCItem[]);//
	short  GetSkillPoint(const CLASS_TYPE Class, const int tGender) { return m_CharInitInfo[Class][tGender].CharInfo.iSkillFreePoint;}

	void Dump();

private:

	SPLDTManager* m_pLDTManager;

	// 캐릭터 생성 초기화 정보리스트
    CREATION_INFO m_CharInitInfo[CLASS_MAX][FEMALE+1]; // 

	// 옷등 아바타 정보 관련 벨리트 체크용 정보 리스트.
	hmCreateAvatarInfo m_hmCreateAvatarInfo;

	static CCreateAvatarInfoManager* m_pInstance;

	CCreateAvatarInfoManager(const CCreateAvatarInfoManager&);					// 복사본 생성 방지
	CCreateAvatarInfoManager& operator=(const CCreateAvatarInfoManager&);		// 대입에 의한 생성 방지

public:
	static CCreateAvatarInfoManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CCreateAvatarInfoManager;
		}
		return m_pInstance;
	}

};

#define GetCreateAvatarInfoManager() (CCreateAvatarInfoManager::GetInstance())
