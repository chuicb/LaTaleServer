// CODBCQuery.cpp: implementation of the CODBCQuery class.
//
//////////////////////////////////////////////////////////////////////

// How to use a statement (ODBC) :	ms-help://MS.MSDNQTR.2003FEB.1042/howtosql/ht_6_odbcht_3mno.htm
// ODBC Error Codes :				ms-help://MS.MSDNQTR.2003FEB.1042/odbc/htm/odappapr.htm
/*
	Debugging :

		. SQLConnect() 에서 IM002 오류 : NT 서비스로 실행할 때는, DSN 등록을 systemDSN에 할것
		. Cursor 관련 오류 : ClearMoreResults(true)로 강제로 이전 결과 비움

*/

#include "stdafx.h"
#include "CODBCQuery.h"
#include "DebugPrint.h"

#pragma comment(lib,"odbc32.lib")

#define MAX_ERROR_SIZE 1024

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CODBCQuery::CODBCQuery() : m_henv(0), m_hdbc(0), m_hstmt(0), m_nBindParam(0), m_nBindCol(0), m_bConnected(false)
{
	memset(&m_cbValue,0,sizeof(m_cbValue));

	Startup();
}

CODBCQuery::~CODBCQuery()
{
	Disconnect();
	Cleanup();
}

bool CODBCQuery::Startup()
{
	// Allocate the ODBC environment and save handle.
	m_retCode = ::SQLAllocHandle (SQL_HANDLE_ENV, NULL, &m_henv);
	if(!SUCCEED_ODBC(m_retCode)) goto return_with_error;

	// Notify ODBC that this is an ODBC 3.0 app.
	m_retCode = ::SQLSetEnvAttr(m_henv, SQL_ATTR_ODBC_VERSION,(SQLPOINTER) SQL_OV_ODBC3, SQL_IS_INTEGER);
	if(!SUCCEED_ODBC(m_retCode)) goto return_with_error;

	// Allocate ODBC connection handle and connect.
	m_retCode = ::SQLAllocHandle(SQL_HANDLE_DBC, m_henv, &m_hdbc);
	if(!SUCCEED_ODBC(m_retCode)) goto return_with_error;


	TCHAR szResult[30];
	SWORD nResult;
	::SQLGetInfo (m_hdbc, SQL_ODBC_VER, szResult, sizeof(szResult), &nResult);
	//DebugPrint("SQL_ODBC_VER = %s\n", szResult);  


	return true;

return_with_error:
	GetError();
	return false;
}

bool CODBCQuery::Connect(LPSTR pszDSN,LPSTR pszID,LPSTR pszPW)
{
	//SQLUINTEGER uiTimeout = 0;

	//m_retCode = ::SQLGetConnectAttr(m_hdbc,SQL_ATTR_CONNECTION_TIMEOUT,&uiTimeout,0,NULL);
	//if(FAILED_ODBC(m_retCode))  goto return_with_error;

	//uiTimeout = 3;
	//m_retCode = ::SQLSetConnectAttr(m_hdbc,SQL_ATTR_CONNECTION_TIMEOUT,&uiTimeout,0);
	//if(FAILED_ODBC(m_retCode))  goto return_with_error;

	m_retCode = ::SQLConnect(m_hdbc, (SQLCHAR*)pszDSN, SQL_NTS,(SQLCHAR*)pszID, SQL_NTS, (SQLCHAR*)pszPW, SQL_NTS);
	if(!SUCCEED_ODBC(m_retCode)) 
	{
		SC_ERROR("SQLConnect() was failed\n");
		goto return_with_error;
	}

	// Allocate statement handle.
	m_retCode = ::SQLAllocHandle(SQL_HANDLE_STMT, m_hdbc, &m_hstmt);
	if(!SUCCEED_ODBC(m_retCode))
	{
		SC_ERROR("SQLAllocHandle() was failed\n");
		goto return_with_error;
	}

	// default : (forward-only, read-only, rowset size of 1)
	//m_retCode = ::SQLSetStmtAttr(m_hstmt, SQL_ATTR_CONCURRENCY,(SQLPOINTER)SQL_CONCUR_READ_ONLY,SQL_IS_INTEGER);
	//m_retCode = ::SQLSetStmtAttr(m_hstmt, SQL_ATTR_CURSOR_TYPE,(SQLPOINTER)SQL_CURSOR_FORWARD_ONLY,SQL_IS_INTEGER);
	//m_retCode = ::SQLSetStmtAttr(m_hstmt, SQL_ATTR_CURSOR_SCROLLABLE,(SQLPOINTER)SQL_CURSOR_DYNAMIC,SQL_IS_INTEGER);
	//m_retCode = ::SQLSetStmtAttr(m_hstmt, SQL_ATTR_CURSOR_SENSITIVITY,(SQLPOINTER)SQL_UNSPECIFIED,SQL_IS_INTEGER);
	//m_retCode = ::SQLSetStmtAttr(m_hstmt, SQL_ATTR_ROW_ARRAY_SIZE,(SQLPOINTER)1,SQL_IS_INTEGER);

	// mk:@MSITStore:C:\Program%20Files\Microsoft%20SQL%20Server\80\Tools\Books\howtosql.chm::/ht_6_odbcht_9ek4.htm
	m_bConnected = true;

	return true;

return_with_error:
	GetError();
	return false;
}

// Example :
//
// 	LPSTR psz = "DRIVER={SQL Server};DSN=(Default);DB=dbLogin;SYSDB=;SERVER=192.0.0.1;UID=userLogin;PWD=1234;PORT=1433;OPTION=16384;STMT=;";
// 	LPSTR psz = "DRIVER={SQL Server};SERVER=192.0.0.1;UID=userLogin;PWD=1234;";
//
bool CODBCQuery::DriverConnect(LPSTR pszDSN)
{
	#define MAX_CONN_OUT 128

	SQLTCHAR szOutConn[MAX_CONN_OUT];
	short cbOutConn;

    m_retCode = ::SQLDriverConnect(m_hdbc, NULL,(SQLCHAR*)pszDSN, SQL_NTS, szOutConn,MAX_CONN_OUT, &cbOutConn, SQL_DRIVER_COMPLETE);
	if(!SUCCEED_ODBC(m_retCode)) 
	{
		GetError();
		return false;
	}

	// Allocate statement handle.
	m_retCode = ::SQLAllocHandle(SQL_HANDLE_STMT, m_hdbc, &m_hstmt);
	if(!SUCCEED_ODBC(m_retCode)) return false;

	// default : (forward-only, read-only, rowset size of 1)
	//m_retCode = ::SQLSetStmtAttr(m_hstmt, SQL_ATTR_CONCURRENCY,(SQLPOINTER)SQL_CONCUR_READ_ONLY,SQL_IS_INTEGER);
	//m_retCode = ::SQLSetStmtAttr(m_hstmt, SQL_ATTR_CURSOR_TYPE,(SQLPOINTER)SQL_CURSOR_FORWARD_ONLY,SQL_IS_INTEGER);
	//m_retCode = ::SQLSetStmtAttr(m_hstmt, SQL_ATTR_CURSOR_SCROLLABLE,(SQLPOINTER)SQL_CURSOR_DYNAMIC,SQL_IS_INTEGER);
	//m_retCode = ::SQLSetStmtAttr(m_hstmt, SQL_ATTR_CURSOR_SENSITIVITY,(SQLPOINTER)SQL_UNSPECIFIED,SQL_IS_INTEGER);
	//m_retCode = ::SQLSetStmtAttr(m_hstmt, SQL_ATTR_ROW_ARRAY_SIZE,(SQLPOINTER)1,SQL_IS_INTEGER);

	// mk:@MSITStore:C:\Program%20Files\Microsoft%20SQL%20Server\80\Tools\Books\howtosql.chm::/ht_6_odbcht_9ek4.htm
	m_bConnected = true;

	return true;
}

void CODBCQuery::Disconnect()
{
	m_bConnected = false;

   if(m_hstmt) SQLFreeHandle(SQL_HANDLE_STMT, m_hstmt);
   if(m_hdbc) SQLDisconnect(m_hdbc);
   m_hstmt = 0;
   m_hdbc = 0;
}

void CODBCQuery::Cleanup()
{
   if(m_hdbc) SQLFreeHandle(SQL_HANDLE_DBC, m_hdbc);
   if(m_henv) SQLFreeHandle(SQL_HANDLE_ENV, m_henv);
   m_henv = m_hdbc = 0;
}

void CODBCQuery::InitBindParam()
{
	m_nBindParam = 0;
	memset(&m_cbValue,0,sizeof(m_cbValue));

#if (ODBCVER < 0x0300)
	m_retCode = ::SQLFreeStmt(m_hstmt,SQL_RESET_PARAMS);
#endif
}

inline CODBCQuery& CODBCQuery::operator << ( int arg )
{
    BindParam(arg);
    return *this;
}
inline CODBCQuery& CODBCQuery::operator << ( short arg )
{
    BindParam(arg);
    return *this;
}
inline CODBCQuery& CODBCQuery::operator << ( unsigned int arg )
{
    BindParam(arg);
    return *this;
}

SQLRETURN CODBCQuery::BindParam(INT8& nValue,SQLSMALLINT inoutType)
{
	m_cbValue[++m_nBindParam] = 0;
	assert(m_nBindParam < MAX_BIND_PARAM);
	return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType,SQL_C_TINYINT,SQL_TINYINT,0,0,&nValue,0,&m_cbValue[m_nBindParam]);
}


SQLRETURN CODBCQuery::BindParam(UINT8& nValue,SQLSMALLINT inoutType)
{
	m_cbValue[++m_nBindParam] = 0;
	assert(m_nBindParam < MAX_BIND_PARAM);
	return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType,SQL_C_UTINYINT,SQL_TINYINT,0,0,&nValue,0,&m_cbValue[m_nBindParam]);
}

SQLRETURN CODBCQuery::BindParam(int& nValue,SQLSMALLINT inoutType)
{
	m_cbValue[++m_nBindParam] = 0;
	assert(m_nBindParam < MAX_BIND_PARAM);
	return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType,SQL_C_SLONG,SQL_INTEGER,0,0,&nValue,0,&m_cbValue[m_nBindParam]);
}
SQLRETURN CODBCQuery::BindParam(short& nValue,SQLSMALLINT inoutType)
{
	m_cbValue[++m_nBindParam] = 0;
	assert(m_nBindParam < MAX_BIND_PARAM);
	return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType,SQL_C_SSHORT,SQL_SMALLINT,0,0,&nValue,0,&m_cbValue[m_nBindParam]);
}
SQLRETURN CODBCQuery::BindParam(__int64& nValue,SQLSMALLINT inoutType)
{
	m_cbValue[++m_nBindParam] = 0;
	assert(m_nBindParam < MAX_BIND_PARAM);
	return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType,SQL_C_SBIGINT,SQL_BIGINT,0,0,&nValue,0,&m_cbValue[m_nBindParam]);
} // add by rowid
SQLRETURN CODBCQuery::BindParam(unsigned int& nValue,SQLSMALLINT inoutType)
{
	m_cbValue[++m_nBindParam] = 0;
	assert(m_nBindParam < MAX_BIND_PARAM);
	return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType,SQL_C_ULONG,SQL_INTEGER,0,0,&nValue,0,&m_cbValue[m_nBindParam]);
}
SQLRETURN CODBCQuery::BindParam(unsigned short& nValue,SQLSMALLINT inoutType)
{
	m_cbValue[++m_nBindParam] = 0;
	assert(m_nBindParam < MAX_BIND_PARAM);
	return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType,SQL_C_USHORT,SQL_SMALLINT,0,0,&nValue,0,&m_cbValue[m_nBindParam]);
}
SQLRETURN CODBCQuery::BindParam(unsigned __int64& nValue,SQLSMALLINT inoutType)
{
	m_cbValue[++m_nBindParam] = 0;
	assert(m_nBindParam < MAX_BIND_PARAM);
	return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType,SQL_C_UBIGINT,SQL_BIGINT,0,0,&nValue,0,&m_cbValue[m_nBindParam]);
} // add by rowid
SQLRETURN CODBCQuery::BindParam(char* pstr,int dbColumnLen,SQLSMALLINT inoutType)
{
	m_cbValue[++m_nBindParam] = SQL_NTS;
	assert(m_nBindParam < MAX_BIND_PARAM);
	return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType,SQL_C_CHAR,SQL_CHAR,dbColumnLen,0,pstr,0,&m_cbValue[m_nBindParam]);
}
SQLRETURN CODBCQuery::BindParamVarChar(char* pstr,int dbColumnLen,SQLSMALLINT inoutType)
{
	m_cbValue[++m_nBindParam] = SQL_NTS;
	assert(m_nBindParam < MAX_BIND_PARAM);
	//return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType,SQL_C_CHAR,SQL_VARCHAR,dbColumnLen,0,pstr,0,&m_cbValue[m_nBindParam]);
	return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType,SQL_C_CHAR,SQL_VARCHAR,dbColumnLen,0,pstr,0,&m_cbValue[m_nBindParam]);
}
SQLRETURN CODBCQuery::BindParamVarBinary(unsigned char* pBuf,int dbColumnLen,SQLSMALLINT inoutType)
{
	m_cbValue[++m_nBindParam] = dbColumnLen;
	assert(m_nBindParam < MAX_BIND_PARAM);
	return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType,SQL_C_BINARY,SQL_LONGVARBINARY,dbColumnLen,0,pBuf,0,&m_cbValue[m_nBindParam]);

}
SQLRETURN CODBCQuery::BindParam(float& fValue,SQLSMALLINT inoutType)
{
	m_cbValue[++m_nBindParam] = 0;
	assert(m_nBindParam < MAX_BIND_PARAM);
	return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType,SQL_C_FLOAT,SQL_FLOAT,0,0,&fValue,0,&m_cbValue[m_nBindParam]);
}


/*
sample : 
	dsDate.year = 1996;
	dsDate.month = 3;
	dsDate.day = 8;
*/

//SQLRETURN CODBCQuery::BindParam(DATE_STRUCT& dsDate,SQLSMALLINT inoutType)
//{
//	m_cbValue[++m_nBindParam] = 0;
//	assert(m_nBindParam < MAX_BIND_PARAM);
//	return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType, SQL_C_TYPE_DATE,SQL_TYPE_DATE,SQL_TIMESTAMP_LEN,0,&dsDate,0,&m_cbValue[m_nBindParam]); 
//}
//SQLRETURN CODBCQuery::BindParam(TIME_STRUCT& dsTime,SQLSMALLINT inoutType)
//{
//	m_cbValue[++m_nBindParam] = 0;
//	assert(m_nBindParam < MAX_BIND_PARAM);
//	return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType, SQL_C_TYPE_TIME,SQL_TYPE_TIME,SQL_TIMESTAMP_LEN,0,&dsTime,0,&m_cbValue[m_nBindParam]); 
//}

SQLRETURN CODBCQuery::BindParam(TIMESTAMP_STRUCT& dsDateTime,SQLSMALLINT inoutType)
{
	m_cbValue[++m_nBindParam] = 0;
	assert(m_nBindParam < MAX_BIND_PARAM);
	return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType, SQL_C_TYPE_TIMESTAMP,SQL_TYPE_TIMESTAMP,SQL_TIMESTAMP_LEN,0,&dsDateTime,0,&m_cbValue[m_nBindParam]); 
}

/*
	CREATE PROCEDURE test @title_id int = 1, @quote char(30)
	AS <blah>

	char szQuote[31];
	//...
	Prepare("{call test(?)}");
	BindParam_Init();
	BindParam(szQuote,30);

	Execute();
*/

void CODBCQuery::InitBindCol()
{
	m_nBindCol= 0;
	memset(&m_cbValue,0,sizeof(m_cbValue));

#if (ODBCVER < 0x0300)
	m_retCode = ::SQLFreeStmt(m_hstmt,SQL_UNBIND);
#endif
}

SQLRETURN CODBCQuery::BindCol(INT8& nValue)
{
	m_nBindCol++;
	return ::SQLBindCol(m_hstmt,m_nBindCol,SQL_C_TINYINT,&nValue,sizeof(INT8),&m_cbValue[m_nBindParam]);
}

SQLRETURN CODBCQuery::BindCol(UINT8 & nValue)
{
	m_nBindCol++;
	return ::SQLBindCol(m_hstmt,m_nBindCol,SQL_C_UTINYINT,&nValue,sizeof(UINT8),&m_cbValue[m_nBindParam]);
}

SQLRETURN CODBCQuery::BindCol(bool& nValue)
{
	m_nBindCol++;
	return ::SQLBindCol(m_hstmt,m_nBindCol,SQL_C_BIT,&nValue,sizeof(SQL_C_BIT),&m_cbValue[m_nBindParam]);
}


SQLRETURN CODBCQuery::BindCol(int& nValue)
{
	m_nBindCol++;
	return ::SQLBindCol(m_hstmt,m_nBindCol,SQL_C_SLONG,&nValue,sizeof(int),&m_cbValue[m_nBindParam]);
}

SQLRETURN CODBCQuery::BindCol(unsigned int& nValue)
{
	m_nBindCol++;
	return ::SQLBindCol(m_hstmt,m_nBindCol,SQL_C_ULONG,&nValue,sizeof(unsigned int),&m_cbValue[m_nBindParam]);
}
SQLRETURN CODBCQuery::BindCol(short& nValue)
{
	m_nBindCol++;
	return ::SQLBindCol(m_hstmt,m_nBindCol,SQL_C_SSHORT,&nValue,sizeof(short),&m_cbValue[m_nBindParam]);
}
SQLRETURN CODBCQuery::BindCol(unsigned short& nValue)
{
	m_nBindCol++;
	return ::SQLBindCol(m_hstmt,m_nBindCol,SQL_C_USHORT,&nValue,sizeof(unsigned short),&m_cbValue[m_nBindParam]);
}
SQLRETURN CODBCQuery::BindCol(__int64& nValue) // by rowid
{
	m_nBindCol++;
	return ::SQLBindCol(m_hstmt,m_nBindCol,SQL_C_SBIGINT,&nValue,sizeof(__int64),&m_cbValue[m_nBindParam]);
}
SQLRETURN CODBCQuery::BindCol(unsigned __int64& nValue) // by rowid
{
	m_nBindCol++;
	return ::SQLBindCol(m_hstmt,m_nBindCol,SQL_C_UBIGINT,&nValue,sizeof(unsigned __int64),&m_cbValue[m_nBindParam]);
}
SQLRETURN CODBCQuery::BindCol(float& fValue)
{
	m_nBindCol++;
	return ::SQLBindCol(m_hstmt,m_nBindCol,SQL_C_FLOAT,&fValue,sizeof(float),&m_cbValue[m_nBindParam]);
}

SQLRETURN CODBCQuery::BindCol(DATE_STRUCT &dsDate)
{
	m_nBindCol++;
	return ::SQLBindCol(m_hstmt,m_nBindCol,SQL_C_TYPE_DATE,&dsDate,sizeof(DATE_STRUCT),&m_cbValue[m_nBindParam]);
}

SQLRETURN CODBCQuery::BindCol(TIME_STRUCT &dsTime)
{
	m_nBindCol++;
	return ::SQLBindCol(m_hstmt,m_nBindCol,SQL_C_TYPE_TIME,&dsTime,sizeof(TIME_STRUCT),&m_cbValue[m_nBindParam]);
}

SQLRETURN CODBCQuery::BindCol(TIMESTAMP_STRUCT &dsDateTime)
{
	m_nBindCol++;
	return ::SQLBindCol(m_hstmt,m_nBindCol,SQL_C_TIMESTAMP,&dsDateTime,sizeof(TIMESTAMP_STRUCT),&m_cbValue[m_nBindParam]);
}


SQLRETURN CODBCQuery::BindCol(LPSTR str,int strBufMaxLen)
{
	m_nBindCol++;
	return ::SQLBindCol(m_hstmt,m_nBindCol,SQL_C_CHAR,str,strBufMaxLen,&m_cbValue[m_nBindParam]);
}

SQLRETURN CODBCQuery::BindCol(unsigned char * pbuf, int strBufMaxLen)
{
	m_nBindCol++;
	return ::SQLBindCol(m_hstmt,m_nBindCol,SQL_C_BINARY,pbuf,strBufMaxLen,&m_cbValue[m_nBindParam]);
}


bool CODBCQuery::Prepare(LPSTR sql)
{
	m_retCode = ::SQLPrepare(m_hstmt,(SQLCHAR*)sql,SQL_NTS);
	if(!SUCCEED_ODBC(m_retCode)) return false;
	return true;
}

bool CODBCQuery::Execute()
{
	// appended by hoshim at 2005/5/3
	// invalid cursor 에러 관련 오류 방지 : 강제로 이전 결과를 모두 비움
	ClearMoreResults(true);

	if(!SUCCEED_ODBC(::SQLExecute(m_hstmt))) 
	{
		GetError();
		ClearMoreResults(true);
		return false;
	}
	return true;
}

bool CODBCQuery::ExecuteDirect(LPSTR sql)
{
	// appended by hoshim at 2005/5/3
	// invalid cursor 에러 관련 오류 방지 : 강제로 이전 결과를 모두 비움
	ClearMoreResults(true);

	SQLRETURN ret;
	ret = ::SQLExecDirect(m_hstmt,(SQLCHAR*)sql,SQL_NTS);
	if(!SUCCEED_ODBC(ret))
	{
		GetError2(sql);
		ClearMoreResults(true);
#if 0		
		// 2005.12.20 dhpark DB연결이 끊어진경우에 Disconnect()합니다.
		if(SQL_ERROR == ret || SQL_INVALID_HANDLE == ret)
		{
			Disconnect();
		}
#endif
		return false;
	}
	return true;
}

bool CODBCQuery::Fetch()
{
	m_retCode = ::SQLFetch(m_hstmt);
	if(SUCCEED_ODBC(m_retCode)) return true;
	else if(m_retCode == SQL_NO_DATA)
	{
		m_retCode = ::SQLMoreResults(m_hstmt);
		if(SUCCEED_ODBC(m_retCode)) return true;
		//else if(m_retCode == SQL_NO_DATA) return false;	// escape while loop !!!
	}
	else
	{
		GetError();
		ClearMoreResults(true);
		return false;
	}

	return false;
}

void CODBCQuery::CloseCursor()
{
	if(!SUCCEED_ODBC(::SQLCloseCursor(m_hstmt)))
	{
		//GetError();
	}
}

void CODBCQuery::ClearMoreResults(bool bCloseCursor)
{
   // Clear any result sets generated.
   while ( ( m_retCode = SQLMoreResults(m_hstmt) ) != SQL_NO_DATA )
      ;

   if(bCloseCursor)
   {
	   m_retCode = ::SQLCloseCursor(m_hstmt);
   }
}

void CODBCQuery::GetError()
{
	char buf[MAX_ERROR_SIZE]; 
	char szState[100]; 
	RETCODE rc=SQL_SUCCESS;  

	int nCount = 0;

	for(rc = ::SQLError(m_henv, m_hdbc, m_hstmt, (unsigned char *)szState, NULL, (unsigned char *)buf, MAX_ERROR_SIZE, NULL) ;;
		rc = ::SQLError(m_henv, NULL, NULL, (unsigned char*)szState, NULL, (unsigned char *)buf, MAX_ERROR_SIZE, NULL))
	{ 
#ifdef _DEBUG
		DebugPrint("Error=[%s] %s\n",szState,buf);
#endif
		ErrorLog("Error=[%s] %s\n",szState,buf);
		if (rc==SQL_SUCCESS || rc == SQL_NO_DATA) break;
		if(++nCount > 10)
		{
			assert(false && "CODBCQuery::GetError() : Infinite loop!!!");
			return;
		}
	}
}


void CODBCQuery::GetError2(LPSTR sql)
{
	char buf[MAX_ERROR_SIZE]; 
	char szState[2048]; 
	RETCODE rc=SQL_SUCCESS;  

	int nCount = 0;

	for(rc = ::SQLError(m_henv, m_hdbc, m_hstmt, (unsigned char *)szState, NULL, (unsigned char *)buf, MAX_ERROR_SIZE, NULL) ;;
		rc = ::SQLError(m_henv, NULL, NULL, (unsigned char*)szState, NULL, (unsigned char *)buf, MAX_ERROR_SIZE, NULL))
	{ 
#ifdef _DEBUG
		DebugPrint("Error=[%s] [%s] sql=[%s]\n",szState,buf,sql);
#endif
		ErrorLog("Error=[%s] [%s] sql=[%s]\n",szState,buf,sql);
		if (rc==SQL_SUCCESS || rc == SQL_NO_DATA) break;
		if(++nCount > 10)
		{
			assert(false && "CODBCQuery::GetError() : Infinite loop!!!");
			return;
		}
	}
}

/*
	Debugging History:

		SQL_ERROR ; 원인 : 해결
		24000(Invalid Cursor State) : Insert,Delete,Update 등의 질의 후 질의 반영 row수가 리턴되는데, 이를 받지 않아서 발생 : SP상의 SQL 문에 'SET NOCOUNT ON' (질의 결과 반영 Row 수를 리턴하지 않게 함)추가로 해결
		07002(지정한 프로토콜 드라이버가 올바르지 않습니다) : MDAC(ODBC Driver 포함) Update로 해결
*/