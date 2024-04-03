#pragma  once
#include "PacketID.h"
#include "ItemInfo.h"

// 보상품
typedef struct _GAMBLING_REWARD
{
	UINT16		iRewardID;
	UINT8		iRank;			//_Rank
	ITEM		stItem;			//_ItemXXX
	int			iEly;			//_Ely

	_GAMBLING_REWARD()
	{
		iRewardID	= 0;
		iRank		= 0;					//_Rank
		ZeroMemory(&stItem, sizeof(ITEM));	//_ItemXXX		
		iEly		= 0;					//_Ely
	}
} GAMBLING_REWARD, *PGAMBLING_REWARD;

// 겜블에 대한 보상품목후보리스트 관리및 등수별보상품목 관리.
class CGamblingReward
{
public:

	void Clear();
	bool IsValid();

	// 보상품 후보리스트
	typedef vector<GAMBLING_REWARD*> GAMBLING_INFOS;
	GAMBLING_INFOS  m_stlRewardInfoList[MAX_GAMBLING_RANK];


	void ClearReward(); // 등수별 보상품 초기화.
	void MakeReward(); // 등수별 보상품 뽑기.

	// 등수별 보상품
	GAMBLING_REWARD*  m_arrReward[MAX_GAMBLING_RANK];

	bool Init();
	bool LoadLDT(TCHAR* pszDescriptor, bool bSleep  = false );

	CGamblingReward();
	~CGamblingReward();

private:

};



class CGambleManager
{
public:

	bool Init();
	
	CGambleManager();
	virtual ~CGambleManager();

private:
	 CGamblingReward m_GambleReward;

	//------------------------------------------------------------------------
	//
	//	Singleton 
	//
	//------------------------------------------------------------------------

public:
	static CGambleManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CGambleManager;
		}
		return m_pInstance;
	}

private:
	static CGambleManager* m_pInstance;

	CGambleManager(const CGambleManager&);					// 복사본 생성 방지
	CGambleManager& operator=(const CGambleManager&);		// 대입에 의한 생성 방지

};

#define GetCGambleManager()	(CGambleManager::GetInstance())