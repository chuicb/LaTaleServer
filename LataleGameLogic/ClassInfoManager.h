#pragma once
#include <hash_map>
#include "ItemStruct.h"
#include "CommandManager.h"

class CClassChangeInfo
{
private:
public:

	CClassChangeInfo();
	~CClassChangeInfo();

	bool IsValid();
	void Init();
	bool SetClassItem(ITEM& stItem);
public:
	int				m_iClassChangeID;
	CLASS_TYPE		m_iClassType;						// 변경될 클래스
	UINT8			m_iItemCount;
	ITEM		m_arrItem[MAX_CLASS_CHANGE_ITEM];	//;
	int				m_iReqCount;
	REQUIRE_CMD		m_ReqCmd[MAX_CLASS_CHANGE_REQUIRES];	//_Require1_Type~_Requie2_Value2

	int				m_iConsumeEly;
	int				m_iConsumeItemID;

};

class CClassChangeInfoManager
{

public:
	CClassChangeInfoManager();
	~CClassChangeInfoManager();

public:	
	void Clear();
	bool Init();
	CClassChangeInfo* GetInfo(int iClassChangeID);
	bool SetData(CClassChangeInfo *pClassChangeInfo);
	bool LoadClassChange(TCHAR* pszDescriptor);

	// 조합테이블
	typedef hash_map<int, CClassChangeInfo* > CLASS_CHANGE_LIST;
	CLASS_CHANGE_LIST	m_ClassChangeInfoList;

private:
	static CClassChangeInfoManager* m_pInstance;

	CClassChangeInfoManager(const CClassChangeInfoManager&);					// 복사본 생성 방지
	CClassChangeInfoManager& operator=(const CClassChangeInfoManager&);			// 대입에 의한 생성 방지

public:
	static CClassChangeInfoManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CClassChangeInfoManager;
		}
		return m_pInstance;
	}
};
#define GetClassChangeManager()	(CClassChangeInfoManager::GetInstance())