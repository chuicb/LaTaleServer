// ODBC4GameDB.h

#pragma once

#include "CODBCQuery.h"

#include "GlobalDefines_Share.h"
#include "../LataleGameLogic/AuctionTypes.h"

class CODBC4GameDB : public CODBCQuery
{
public:
	CODBC4GameDB(void);
	virtual ~CODBC4GameDB(void);

	bool GetData()
	{
		return Fetch();
	}

//-----------------------------------------------------------------------------
	bool ExAuctionFinish(AUCTION_SS* pAuction, MAIL_INFO_SS& mailInfo, MAIL_INFO_SS& mailInfo2);
public:
	
	bool ExAuctionGet (AUCTION_SS &szTmpAuction);

};
