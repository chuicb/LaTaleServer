// CmyODBC.h: interface for the CmyODBC class.
//
//////////////////////////////////////////////////////////////////////
#pragma once

#include <sql.h>
#include <sqlext.h>

#define MAX_BIND	30

#define SUCCEED_ODBC(X)		((SQL_SUCCESS == X)||(SQL_SUCCESS_WITH_INFO == X))

class CmyODBC  
{
	bool m_bConnected;

	HENV m_henv;
	HDBC m_hdbc;
	HSTMT m_hstmt;
	SQLUSMALLINT m_nBindParam;
	SQLUSMALLINT m_nBindCol;

	SQLRETURN m_retCode;
	SQLINTEGER m_cbValue[MAX_BIND];

public:
	CmyODBC();
	virtual ~CmyODBC();

	void GetError();
	bool IsConnected(){return m_bConnected;};

	HENV GetHEnv(){return m_henv;};
	HSTMT GetHStmt(){return m_hstmt;};
	HDBC GetHDbc(){return m_hdbc;};

	bool Startup();
	bool Connect(LPSTR pszDSN,LPSTR pszID,LPSTR pszPW);
	bool DriverConnect(LPSTR pszDSN);
	void Disconnect();
	void Cleanup();
	
	void ClearMoreResults(bool bCloseCursor = false);

	void InitBindParam();

	inline CmyODBC& operator << ( int arg );
	inline CmyODBC& operator << ( short arg );
	inline CmyODBC& operator << ( unsigned int arg );

	SQLRETURN BindParam(int& nValue,SQLSMALLINT inoutType = SQL_PARAM_INPUT);
	SQLRETURN BindParam(short& nValue,SQLSMALLINT inoutType = SQL_PARAM_INPUT);
	SQLRETURN BindParam(unsigned int& nValue,SQLSMALLINT inoutType = SQL_PARAM_INPUT);
	SQLRETURN BindParam(unsigned short& nValue,SQLSMALLINT inoutType = SQL_PARAM_INPUT);
	SQLRETURN BindParam(char* pstr,int dbColumnLen,SQLSMALLINT inoutType = SQL_PARAM_INPUT);
	SQLRETURN BindParam(float& fValue,SQLSMALLINT inoutType = SQL_PARAM_INPUT);
		
	SQLRETURN BindParam(DATE_STRUCT dsDate,SQLSMALLINT inoutType = SQL_PARAM_INPUT);
	SQLRETURN BindParam(TIME_STRUCT dsTime,SQLSMALLINT inoutType = SQL_PARAM_INPUT);
	SQLRETURN BindParam(TIMESTAMP_STRUCT dsDateTime,SQLSMALLINT inoutType = SQL_PARAM_INPUT);

	void InitBindCol();
	SQLRETURN BindCol(int& nValue);
	SQLRETURN BindCol(short& nValue);
	SQLRETURN BindCol(unsigned int& nValue);
	SQLRETURN BindCol(unsigned short& nValue);
	SQLRETURN BindCol(LPSTR str,int strBufMaxLen);		// strBufMaxLen : str 버퍼의 크기. column length(x)
	SQLRETURN BindCol(float& nValue);

	bool Prepare(LPSTR sql);
	bool Execute();

	bool ExecuteDirect(LPSTR sql);	// single sql문 실행이나 stored procedure 실행시 추천

	bool Fetch();

	void CloseCursor();

};

// mk:@MSITStore:C:\Program%20Files\Microsoft%20Visual%20Studio\MSDN\2001OCT\1033\odbc.chm::/htm/odbcexecuting_a_statement.htm

/*
	Process result sets until SQLFetch or SQLFetchScroll returns SQL_NO_DATA 
		while processing the last result set or until SQLMoreResults returns SQL_NO_DATA. 
		At this point, the variables bound to the return code and output parameters are filled 
		with returned data values.

	Prepared execution should not be used for statements executed a single time. 
		For such statements, it is slightly slower than direct execution because it requires 
		an additional ODBC function call.


  */