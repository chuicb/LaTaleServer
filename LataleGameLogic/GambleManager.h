#pragma once

#include <hash_map>

#include "ItemStruct.h"
#include "CommandManager.h"

//#define MAX_GAMBLE_BETTING		3   
//#define MAX_GAMBLE_MATERIALS		2
//#define MAX_GAMBLE_REWARD			24
//
#define MAX_GAMBLE_REWORD_ITEM		5

typedef struct _GAMBLE_REWARD 
{
	int		iRewardID	;
	ITEM	stItem[MAX_GAMBLE_REWORD_ITEM]	;
    int		iEffectID	;
	int		iEly		;
	int		iProb		;
	int		iProbAcc	;
	
	_GAMBLE_REWARD()
	{
		iRewardID	= 0;
		ZeroMemory(&stItem, sizeof(stItem));
		iEffectID	= 0;
		iEly		= 0;
		iProb		= 0;
		iProbAcc	= 0;
	}
} GAMBLE_REWARD;

class CGambleInfo
{
private:
public:

	CGambleInfo();
	~CGambleInfo();

	bool IsValid();
	void Init();
	void Clear();

	bool IsValidMaterialItem(UINT8 iBettingCount, UINT8 iPos, ITEMID iItemID, UINT8 iItemCount);
	bool SetMeterialItem(UINT8 iChance, MATERIAL_ITEM stMeterialItem[]);
	bool SetReward(GAMBLE_REWARD& stResult);
	bool GetReward(UINT8 iCount, GAMBLE_REWARD* pRewardInfo[]);
public:
	int				m_iGambleID;

	UINT8			m_iMaxBattingCount;
	UINT8			m_iNumOfMaterial[MAX_GAMBLE_BETTING];
	MATERIAL_ITEM	m_MaterialItem[MAX_GAMBLE_BETTING][MAX_GAMBLE_MATERIALS];

	UINT8			m_iNumOfReward;
	GAMBLE_REWARD	m_aryReward[MAX_GAMBLE_REWARD];
	UINT8			m_iCheckNumOfEquip;
	UINT8			m_iCheckNumOfConsume;
	UINT8			m_iCheckNumOfEtc;
	UINT8			m_iCheckNumOfQuest;
	UINT8			m_iCheckNumOfPet;
};

class CGambleInfoManager
{

public:
	CGambleInfoManager();
	~CGambleInfoManager();

public:	
	void Clear();
	bool Init();
	CGambleInfo* GetInfo(int iGambleID);
	bool SetData(CGambleInfo *pGambleInfo);
	bool LoadGamble(TCHAR* pszDescriptor);
	bool LoadGambleReward(TCHAR* pszDescriptor);

	typedef hash_map<int, CGambleInfo* > GAMBLE_INFO_LIST;
	GAMBLE_INFO_LIST	m_GambleInfoList;

private:
	static CGambleInfoManager* m_pInstance;

	CGambleInfoManager(const CGambleInfoManager&);					// 복사본 생성 방지
	CGambleInfoManager& operator=(const CGambleInfoManager&);			// 대입에 의한 생성 방지

public:
	static CGambleInfoManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CGambleInfoManager;
		}
		return m_pInstance;
	}
};
#define GetGambleManager()	(CGambleInfoManager::GetInstance())