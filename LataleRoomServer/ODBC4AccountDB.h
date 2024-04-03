// ODBC4AccountDB.h

#pragma once

#include "CODBCQuery.h"

class CODBC4UserDB : public CODBCQuery
{
public:
	CODBC4UserDB(void);
	virtual ~CODBC4UserDB(void);

	bool GetData()
	{
		return Fetch();
	}
};
