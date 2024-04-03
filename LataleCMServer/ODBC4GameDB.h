// ODBC4GameDB.h

#pragma once

#include "CODBCQuery.h"

class CODBC4GameDB : public CODBCQuery
{
public:
	CODBC4GameDB(void);
	virtual ~CODBC4GameDB(void);

	bool GetData()
	{
		return Fetch();
	}

};
