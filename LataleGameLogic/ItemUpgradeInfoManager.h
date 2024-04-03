#pragma once
#include <hash_map>

#include "DataStructure.h"
#include "CommandManager.h"
#define MAX_ITEM_UPGRADE_REQUIRES 4



class CItemUpgradeInfo
{
private:
public:

	CItemUpgradeInfo();
	~CItemUpgradeInfo();

	bool IsValidMaterialItem(ITEMID iItemID, UINT8 iItemCount, UINT8 iItemRare);
	void Init();
public:
	int				m_iItemUpgradeID;
	ITEMID			m_iResultItemID;						//_Result
	int				m_iFail;						//_When_Fails
	ITEMID			m_iMainItemID;					//"_Main_Item",
	UINT8			m_iMainItemRare;				//"_Rare_Check",
	MATERIAL_ITEM	m_MaterialItem[MAX_ITEM_UPGRADE_MATERIALS];
	int				m_iReqCount;
	REQUIRE_CMD		m_ReqCmd[MAX_ITEM_UPGRADE_REQUIRES];	//_Require1_Type~_Requie2_Value2
	int				m_iConsumeMaxOptPoint;			//_Consumption_OP_Min
	int				m_iConsumeMinOptPoint;			//_Consumption_OP_Max
	int				m_iProbMod;						//_Probability_Modifier
	int				m_iProbMin;						//_Probability_Min
	int				m_iProbMax;						//_Probability_Max

};


class CItemUpgradeInfoManager
{

public:
	CItemUpgradeInfoManager();
	~CItemUpgradeInfoManager();

public:	
	void Clear();
	bool Init();
	CItemUpgradeInfo* GetInfo(int iEnchantID);
	bool SetData(CItemUpgradeInfo *pEnchantInfo);

	typedef hash_map<int, CItemUpgradeInfo* > ITEMUPGRADE_INFO_LIST;
	ITEMUPGRADE_INFO_LIST	m_ItemUpgradeInfoList;

private:
	static CItemUpgradeInfoManager* m_pInstance;

	CItemUpgradeInfoManager(const CItemUpgradeInfoManager&);					// 복사본 생성 방지
	CItemUpgradeInfoManager& operator=(const CItemUpgradeInfoManager&);			// 대입에 의한 생성 방지

public:
	static CItemUpgradeInfoManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CItemUpgradeInfoManager;
		}
		return m_pInstance;
	}
};
#define GetItemUpgradeManager()	(CItemUpgradeInfoManager::GetInstance())