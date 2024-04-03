#pragma once
#include <hash_map>

#include "DataStructure.h"
#include "CommandManager.h"
#define MAX_ENCHANT_REQUIRES 4

class CEnchantInfo
{
private:
public:

	CEnchantInfo();
	~CEnchantInfo();

	void Init();
public:
	int				m_iEnchantID;
	short			m_iResultOptID;						//_Result
	int				m_iFail;						//_When_Fails

	int				m_iReqCount;
	REQUIRE_CMD		m_ReqCmd[MAX_ENCHANT_REQUIRES];	//_Require1_Type~_Requie2_Value2
	int				m_iItemOptType;					//_Item_OptionType
	int				m_iItemOptClass;				//_Item_OptionClass
	int				m_iItemOptGroup;				//_Item_OptionGroup
	int				m_iItemOptLv;					//_Item_OptionLevel
	int				m_iItemOptGroupCheck;			//_Item_OptionGroup_Check
	ITEMID			m_iMeterialItemID;				//_Enchant_Material
	int				m_iMeterialItemCount;			//_Enchant_Material_Count
	short			m_iConsumeMaxOptPoint;			//_Consumption_OP_Min
	short			m_iConsumeMinOptPoint;			//_Consumption_OP_Max
	int				m_iProbMod;						//_Probability_Modifier
	int				m_iProbMin;						//_Probability_Min
	int				m_iProbMax;						//_Probability_Max

};


class CEnchantInfoManager
{

public:
	CEnchantInfoManager();
	~CEnchantInfoManager();

public:	
	void Clear();
	bool Init();
	CEnchantInfo* GetInfo(int iEnchantID);
	bool SetData(CEnchantInfo *pEnchantInfo);
	//void Test();
	//void Debug();

	typedef hash_map<int, CEnchantInfo* > ENCHANT_INFO_LIST;
	ENCHANT_INFO_LIST	m_EnchantInfoList;

private:
	static CEnchantInfoManager* m_pInstance;

	CEnchantInfoManager(const CEnchantInfoManager&);					// 복사본 생성 방지
	CEnchantInfoManager& operator=(const CEnchantInfoManager&);			// 대입에 의한 생성 방지

public:
	static CEnchantInfoManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CEnchantInfoManager;
		}
		return m_pInstance;
	}
};
#define GetEnchantInfoManager()	(CEnchantInfoManager::GetInstance())