#pragma once

#include "CommandManager.h"
#include "UDFCommand.h"

#define WEDDING_MAX_REQ							3
#define WEDDING_MAX_STATUS						4
#define WEDDING_MAX_LEVEL						10

#define WEDDING_MAX_LP							20

typedef struct _WEDDING_LEVEL
{	
	__int64					iMaxLPM;
} WEDDING_LEVEL;

typedef struct _WEDDING_BUFF
{	
	int						m_iReqCount;
	REQUIRE_CMD				m_stReqCmd[WEDDING_MAX_REQ];

	int						m_iStatusCount;
	STATUS_CMD				m_stStatus[WEDDING_MAX_STATUS];
} WEDDING_BUFF;

typedef struct _WEDDING_LP
{	
	int						iRatio;
	int						iLPoint;
} WEDDING_LP;

class CWeddingLevel
{
public:
	CWeddingLevel(void);
	~CWeddingLevel(void);

	bool Init();

	bool SetWeddingLvData(UINT8  iLv, WEDDING_LEVEL &WeddingLv);
	bool SetWeddingBuffData(UINT8 iLv, UINT8 iStatus, WEDDING_BUFF &WeddingBuff);
	bool SetWeddingLPData(UINT8 iStep, WEDDING_LP &WeddingLP);

	int GetMaxLPM(UINT8 iLv);
	WEDDING_BUFF* GetBuff(UINT8 iLv, UINT8 iStatus);
	int GetLPoint(int iRatio);

	int GetMaxLevel()	{ return m_iMaxWeddingLevel; }

	bool LoadWeddingLevelLDT(TCHAR* pszDescriptor); 
	bool LoadWeddingBuffLDT(TCHAR* pszDescriptor); 
	bool LoadWeddingLPLDT(TCHAR* pszDescriptor); 


	WEDDING_LEVEL		m_WeddingLevel[WEDDING_MAX_LEVEL]; 
	WEDDING_BUFF		m_WeddingBuff[WEDDING_MAX_LEVEL][3];

	WEDDING_LP			m_WeddingLP[WEDDING_MAX_LP];
	int					m_iMaxWeddingLP;

	int					m_iMaxWeddingLevel;



private:
	static CWeddingLevel* m_pInstance;

public:
	static CWeddingLevel* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CWeddingLevel;
		}
		return m_pInstance;
	}

};

#define GetWeddingLevel()	(CWeddingLevel::GetInstance())