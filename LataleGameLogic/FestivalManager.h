#pragma once 

#include "../LataleGameServer/Character.h"
#include "./ExpManager.h"

// 접속이벤트및 각종 외부 마켓팅 요구나 운영팀쪽 요구에 의하여 만들어 지는 이벤트용 로직매니저
#define MAX_LOGIN_EFFECT 20

class CLoginEventInfo 
{
public:
	CLoginEventInfo();
	~CLoginEventInfo();

	void Clear();
	int GetEffectID(int iLv);
public: // Member

	typedef struct _LOGIN_EFFECT 
	{
		int m_iLv;
		int m_iTotalEffectCount;
		int m_iEffectID[MAX_LOGIN_EFFECT];
		int m_iEffectProb[MAX_LOGIN_EFFECT]; // 확률
		int m_iEffectProbAcc[MAX_LOGIN_EFFECT]; // 확률
	} LOGIN_EFFECT, *PLOGIN_EFFECT;

	int m_iClass;
	int m_iGender;
	LOGIN_EFFECT m_LoginEffect[SZ_LV_POOL]; // 최대 100 개로 임의 설정
	int m_iTotalLoginEffect; 
	
};

class CFestivalManager
{
public:
	CFestivalManager();
	~CFestivalManager();

	
	bool Init();
	bool SetData(int iClassType, int iGender , CLoginEventInfo::LOGIN_EFFECT LoginEffect);
	CLoginEventInfo *GetLoginEventInfo(int iClassType, int iGender) ;

	CLoginEventInfo m_LoginEventInfos[CLASS_MAX][FEMALE+1];

public:
	static CFestivalManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CFestivalManager;
		}
		return m_pInstance;
	}

private:
	static CFestivalManager* m_pInstance;

	CFestivalManager(const CFestivalManager&);					// 복사본 생성 방지
	CFestivalManager& operator=(const CFestivalManager&);		// 대입에 의한 생성 방지

};

#define GetFestivalMgr()	(CFestivalManager::GetInstance())


