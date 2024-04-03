// ODBC4AccountDB.h

#pragma once

#include "CODBCQuery.h"

class CODBC4AccountDB : public CODBCQuery
{
public:
	CODBC4AccountDB(void);
	virtual ~CODBC4AccountDB(void);

	bool GetData()
	{
		return Fetch();
	}

};
