#pragma once

#include <hash_map>
#include <map>

using namespace stdext;
using namespace std;

#include "Auction.h"
#include "CPacketComposer.h"

//------------------------------------------------------------------------------------
class CAuction;
typedef std::vector<__int64> vAuctionSearchCache;
typedef std::vector<CAuction* > vAuctionPointerSearchCache;
class CCharAuction
{
public: 
	CCharAuction();
	~CCharAuction();

	void SetCache(vAuctionPointerSearchCache& vSearchPointerCache);

public:
	int m_iCharID;

	// 검색키, 소트키
	AUCTION_KEY m_stAuctionKey;

	// 검색리스트
	vAuctionSearchCache m_vSearchCache;
};


class CAuctionArchive
{
public : 
	CAuctionArchive();
	~CAuctionArchive();

	virtual bool	Add(CAuction* pAuction) ; // 신규옥션 추가
	virtual CAuction* Get(__int64 iAuctionID) ;
	virtual bool	Del(__int64 iAuctionID);
	virtual bool	Bid(AUCTION_SS* pstAuction);// 입찰자별 옥션 관리가 필요하므로 반드시 해당 인터페이스를 통해야 한다.
	virtual void	Search(AUCTION_KEY& stAuctionKey, vAuctionSearchCache& vSearchCache) = 0;
	virtual void	Search(AUCTION_KEY& stAuctionKey, vAuctionPointerSearchCache& vSearchPointerCache )  = 0;

	virtual bool	IsFullScan(AUCTION_KEY& stAuctionKey) = 0;
	virtual void	SendPacketBidList(CSessionContext* pSessionContext, INSTANCE_ID iInstanceID, CHARID iCharID) = 0;
	virtual void	SendPacketSellList(CSessionContext* pSessionContext, INSTANCE_ID iInstanceID, CHARID iCharID) = 0;
	virtual int		GetFinishAuctionWithBlock(const int iMaxOfAuction, AUCTION_SS stAuction[]);
	virtual void	SendPacketSearchInfo(vAuctionSearchCache& vSearchCache, CPacketComposer& packet, int iStartNumber = 0 )	= 0;
	virtual void	SendPacketSearchInfo(vAuctionPointerSearchCache& vSearchCache, CPacketComposer& packet, int iStartNumber = 0 ) = 0;
	
	void GetPointerCache(vAuctionSearchCache& vSearchCache, vAuctionPointerSearchCache& vSearchPointerCache);

	// Sorting
	void	SortByRemainTime(vAuctionPointerSearchCache& vSearchCache, int iAscend );
	void	SortByBidPrice(vAuctionPointerSearchCache& vSearchCache, int iAscend );
	virtual	void SortByQuality(vAuctionPointerSearchCache& vSearchCache, int iAscend )		= 0;
	virtual void SortByItemLv(vAuctionPointerSearchCache& /*vSearchCache*/, int /*iAscend*/ )		{;}
	virtual void SortByItemOptPoint(vAuctionPointerSearchCache& /*vSearchCache*/, int /*iAscend*/ )	{;}

	void	UnsetBlock(__int64 iAuctionID);
	void	SetFail(__int64 iAuctionID);

protected:

	// 옥션 리스트
	typedef hash_map<__int64, CAuction* > hmAuctionList;
	hmAuctionList		m_hmAuctionList;

	// 옥션 타이머
	typedef multimap<__time64_t, __int64> mmapAuctionTimer; // 종료시간
	mmapAuctionTimer	m_hmAuctionFinishTimer;

	typedef multimap<CHARID, __int64> mmapCharAuction; // 

	// 등록자기준 옥션관리
	mmapCharAuction	m_hmCharAuction;

	// 입찰자기준 옥션관리
	mmapCharAuction	m_hmAuctionBid;
};

//
//------------------------------------------------------------------------------------
class CItemAuctionArchive : public CAuctionArchive
{
public : 
	CItemAuctionArchive();
	~CItemAuctionArchive();

	bool	Add(CAuction* pAuction) ; // 신규옥션 추가
	void	Search(AUCTION_KEY& stAuctionKey, vAuctionSearchCache& vSearchCache);
	void	Search(AUCTION_KEY& stAuctionKey, vAuctionPointerSearchCache& vSearchPointerCache ) ;

	bool	IsFullScan(AUCTION_KEY& stAuctionKey);	// 검색키값이 전체검색인지
	void	SendPacketBidList(CSessionContext* pSessionContext, INSTANCE_ID iInstanceID, CHARID iCharID) ;
	void	SendPacketSellList(CSessionContext* pSessionContext, INSTANCE_ID iInstanceID, CHARID iCharID) ;
	void	SendPacketSearchInfo(vAuctionSearchCache& vSearchCache, CPacketComposer& packet, int iStartNumber = 0 ) ;
	void	SendPacketSearchInfo(vAuctionPointerSearchCache& vSearchCache, CPacketComposer& packet, int iStartNumber = 0 );

	// Sorting
	void SortByQuality(vAuctionPointerSearchCache& vSearchCache, int iAscend )		;
	void SortByItemLv(vAuctionPointerSearchCache& vSearchCache, int iAscend )		;
	void SortByItemOptPoint(vAuctionPointerSearchCache& vSearchCache, int iAscend )	;

private:
	
};

//------------------------------------------------------------------------------------
class CPointAuctionArchive : public CAuctionArchive
{
public : 
	CPointAuctionArchive();
	~CPointAuctionArchive();

	virtual bool Add(CAuction* pAuction) ; // 신규옥션 추가
	bool	IsFullScan(AUCTION_KEY& stAuctionKey);
	void	Search(AUCTION_KEY& stAuctionKey, vAuctionSearchCache& vSearchCache);
	void	Search(AUCTION_KEY& stAuctionKey, vAuctionPointerSearchCache& vSearchPointerCache ) ;
	void	SendPacketBidList(CSessionContext* pSessionContext, INSTANCE_ID iInstanceID, CHARID iCharID);
	void	SendPacketSellList(CSessionContext* pSessionContext, INSTANCE_ID iInstanceID, CHARID iCharID);
	void	SendPacketSearchInfo(vAuctionSearchCache& vSearchCache, CPacketComposer& packet, int iStartNumber = 0 )	;
	void	SendPacketSearchInfo(vAuctionPointerSearchCache& vSearchCache, CPacketComposer& packet, int iStartNumber = 0 );
	
	// Sorting
	void	SortByQuality(vAuctionPointerSearchCache& vSearchCache, int iAscend )		;

private:
	// 각종인덱스	
	
};


