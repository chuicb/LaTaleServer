#pragma  once
#include "PacketID.h"
#include "ItemInfo.h"
#include "BitArray.h"

// alg_random_shuffle.cpp
// compile with: /EHsc
#include <vector>
#include <algorithm>

// 보상품
typedef struct _LOTTERY_REWARD_INFO
{
	UINT16		iRewardID;
	UINT8		iRank;			//_Rank
	ITEM		stItem;			//_ItemXXX
	int			iEly;			//_Ely

	_LOTTERY_REWARD_INFO()
	{
		iRewardID	= 0;
		iRank		= 0;					//_Rank
		ZeroMemory(&stItem, sizeof(ITEM));	//_ItemXXX		
		iEly		= 0;					//_Ely
	}
} LOTTERY_REWARD_INFO, *PLOTTERY_REWARD_INFO;


class CLotteryManager
{
public:

	// 보상품 정보리스트
	typedef map<UINT16, LOTTERY_REWARD_INFO*> LOTTERY_REWARD_INFOS;
	typedef vector<UINT16> LOTTERY_BOARD;

	CLotteryManager();
	virtual ~CLotteryManager();

public:

	bool Init();
	bool InitRankRewardInfo();

	bool IsValid();
	void Destroy();	

	bool LoadRewardInfoListLDT(TCHAR* pszDescriptor );

	void	SetRankCount(UINT8 iCount) { m_iRankCount = iCount; }
	UINT8	GetRankCount() { return m_iRankCount; }

	void	SetLotteryCount(UINT16 iCount)	{ m_iLotteryCount = iCount; }
	UINT16	GetLotteryCount()				{ return m_iLotteryCount;	}

	void	SetStatus(int iStatus )			{ m_iStatus = iStatus;		};
	int		GetStatus()						{ return m_iStatus;			};

	void	SetVersion(UINT32 iVersion )	{ m_iVersion = iVersion;	};
	UINT32	GetVersion()					{ return m_iVersion;		};

	void	SetRepeatCount(int iRepeatCount ){ m_iRepeatCount = iRepeatCount;};
	int		GetRepeatCount()				{ return m_iRepeatCount;		};

	LOTTERY_REWARD*		GetReward()			{ return m_arrReward;			}
	UINT8	GetBoardLength()				{ return m_pLotteryBoard->GetLength()/4;}
	void	SetCell(UINT16 iPos, bool bValue)	{ m_pLotteryBoard->Set(iPos, bValue);	}

    // 해당하는 비트가 true인지 검사
	GLOBAL_STRING_ID  CheckChoice(UINT16 iIndex);
	void SetChoice(UINT16 iIndex);
	bool CheckMakingLotteryBoard();
	bool IsCellTrue(UINT16 iPos)			{ return m_pLotteryBoard->IsBitTrue(iPos);}
   	long*	GetBoard()						{ return m_pLotteryBoard->GetBaseBuf();}
	
	UINT8						GetRank(UINT16 iPos)		{ return m_arrLotteryBoard[iPos];}
	LOTTERY_REWARD*				GetReward(UINT8 iPos)		{ return &m_arrReward[iPos];}
	LOTTERY_REWARD_INFO*		GetRewardInfo(UINT8 iPos, UINT16 iRewardID)	;


	// 판만들기
	void ClearBoard();
	void MakeReward();
	void ShuffleBoard();

	void MakeLotteryBorad();
	void Process();


private:

	int				m_iStatus;				// 0: 판짜기중 1: 정상 2: 횟수가 다해서 게임종료
	UINT32			m_iVersion;				// 버전
	
	UINT8			m_iRankCount;			// 최대 등수
	UINT16			m_iLotteryCount;		// 뽑기 갯수
	UINT16			m_iRemainLotteryCount;

	// 판정보
	UINT8			m_iRepeatCount;	// 판 현재 횟수

	LOTTERY_REWARD	m_arrReward[MAX_LOTTERY_RANK];
	UINT8			m_arrLotteryBoard[MAX_LOTTERY_COUNT];	// 등수기록 1base
	CBitArray*		m_pLotteryBoard;		// 뽑혓는지 여부
	LOTTERY_BOARD	m_stlBoard;
	time_t			m_tmNextStartTime;

	// 상품정보
	LOTTERY_REWARD_INFOS  m_stlRewardInfoList[MAX_LOTTERY_RANK];

	//------------------------------------------------------------------------
	//
	//	Singleton 
	//
	//------------------------------------------------------------------------

public:
	static CLotteryManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CLotteryManager;
		}
		return m_pInstance;
	}

private:
	static CLotteryManager* m_pInstance;

	CLotteryManager(const CLotteryManager&);					// 복사본 생성 방지
	CLotteryManager& operator=(const CLotteryManager&);		// 대입에 의한 생성 방지

};

#define GetLotteryManager()	(CLotteryManager::GetInstance())