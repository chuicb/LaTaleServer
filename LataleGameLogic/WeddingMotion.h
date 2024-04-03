#pragma once

#include "CommandManager.h"
#include "UDFCommand.h"

#define WEDDING_STEP_MAX	20				//결혼식 최대모션값

#define	WEDDING_PRO_REQ			0
#define	WEDDING_PRO_ACCEPT		1
#define	WEDDING_PRO_FAIL		2
#define	WEDDING_PRO_MAX			3

typedef struct _WEDDING_MOTION
{	
	// 0 : 남자, 1 : 여자
	UINT32					iSkillID[2];
	int						iPosX[2];
	int						iPosY[2];
	UINT8					iFace[2];
	int						iDuringTime; //초단위
} WEDDING_MOTION;


class CWeddingMotion
{
public:
	CWeddingMotion(void);
	~CWeddingMotion(void);

	bool Init();

	bool SetWeddingData(UINT8  iStep, WEDDING_MOTION &WeddingMotion);
	bool SetProposeData(UINT8 iSex, UINT8  iStep, WEDDING_MOTION &WeddingMotion);

	bool LoadWeddingMotionLDT(TCHAR* pszDescriptor); 

	UINT32 GetProSkillID(int iStep, int iProSex, int iSex);
	UINT8 GetProFace(int iStep, int iProSex, int iSex);

	UINT32 GetWedSkillID(int iStep, int iSex);
	UINT8 GetWedFace(int iStep, int iSex);
	int	GetWedPosX(int iStep, int iSex);
	int	GetWedPosY(int iStep, int iSex);
	int	GetWedDuringTime(int iStep);
	int GetWedMaxStep()		{return m_iMaxWeddingStep;}


	WEDDING_MOTION		m_WeddingMotion[WEDDING_STEP_MAX]; 
	WEDDING_MOTION		m_ProposeMotion[2][3];

	int					m_iMaxWeddingStep;



private:
	static CWeddingMotion* m_pInstance;

public:
	static CWeddingMotion* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CWeddingMotion;
		}
		return m_pInstance;
	}

};

#define GetWeddingMotion()	(CWeddingMotion::GetInstance())