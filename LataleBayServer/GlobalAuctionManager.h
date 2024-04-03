#pragma once

#include <map>

using namespace std;

#include "AuctionManager.h"


class CAuctionManager
{

public :
	CAuctionManager();
	~CAuctionManager();

	bool	Init();
	bool	Add(AUCTION_SS* pstAuction);
	void	SetStart(bool bStatus)	{ m_bStarted = bStatus;}
	bool	IsStarted()	{ return  m_bStarted;}
	void	SendPacketBidList(CSessionContext* pSessionContext, INSTANCE_ID iInstanceID, CHARID iCharID);
	void	SendPacketSellList(CSessionContext* pSessionContext, INSTANCE_ID iInstanceID, CHARID iCharID);
	int		GetFinishAuctionWithBlock(const int iMaxOfAuction, AUCTION_SS stAuction[]);
	void	UnsetBlock(short iCategory, __int64 iAuctionID);
	void	SetFail(short iCategory, __int64 iAuctionID);
	void	ProcessFinish();
	bool	CheckFinishProc();

	GLOBAL_STRING_ID	Search(AUCTION_KEY& stAuctionKey, CHARID iCharID, CPacketComposer& packet);
	GLOBAL_STRING_ID	Sorting(AUCTION_KEY& stAuctionKey, CHARID iCharID, CPacketComposer& packet);
	GLOBAL_STRING_ID	GetNext(AUCTION_KEY& stAuctionKey, CHARID iCharID, CPacketComposer& packet);

	CAuctionArchive*	GetArchive(short iCategory);
	CCharAuction*		GetCharAuction(CHARID iCharID);
	CCharAuction*		NewCharAuction(CHARID iCharID);
	void	ClearCache(CHARID iCharID);


private:
	// category, CAuctionArchive
	CAuctionArchive* m_pAuctionArchive[MAX_AUCTION_CATEGORY];
	bool m_bStarted ;

	// 유저별 검색풀
	typedef hash_map<CHARID, CCharAuction*> hmCharAuctionList;
	hmCharAuctionList		m_hmCharAuctionList;

	// 마지막 체크시간
	UINT m_iLastFinishTime ;

	// 검색할때 임시로 이용하는 벡터
	vAuctionPointerSearchCache m_vTempPointerCache;


public:

	static CAuctionManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CAuctionManager;
		}
		return m_pInstance;
	}

private:
	
	static CAuctionManager* m_pInstance;

	CAuctionManager(const CAuctionManager&);					// 복사본 생성 방지
	CAuctionManager& operator=(const CAuctionManager&);		// 대입에 의한 생성 방지

};

#define GetAuctionManager()	(CAuctionManager::GetInstance())

