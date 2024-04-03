#pragma once

#define MAX_PVP_GLORY_LV			10 //명예 레벨 최대값 - 현재 임의값

//pvp 명예 경험치
typedef struct _PVP_GLORY_POINT
{	
	__int64	iMaxPpt;		// 명예 최대 포인트값
} PVP_GLORY_POINT;


//PVP manager
class CPVPGloryManager
{
public:
	CPVPGloryManager(void);
	~CPVPGloryManager(void);

public:
	bool Init();
	// 명예레벨별 최대포인트 LDT 로딩
	bool LoadGloryLevelLDT(TCHAR* pszDescriptor); 
	// 포인트테이블에 LDT로딩한 데이터로 셋팅
	bool SetExpData(UINT8  iLv, PVP_GLORY_POINT &PptInfo);

	__int64 GetMaxGlory(UINT8 iLv);
	__int64 GetMaxGlory();


	// 명예레벨별 최대포인트 테이블
	PVP_GLORY_POINT		m_PptGlory[MAX_PVP_GLORY_LV]; 
	int					m_iMaxLv;

private:
	static CPVPGloryManager* m_pInstance;

public:
	static CPVPGloryManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CPVPGloryManager;
		}
		return m_pInstance;
	}
};

#define GetPvpGloryManager()	(CPVPGloryManager::GetInstance())