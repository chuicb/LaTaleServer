// CmyODBC.cpp: implementation of the CmyODBC class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "CmyODBC.h"

#define MAX_ERROR_SIZE 1024

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CmyODBC::CmyODBC() : m_henv(0), m_hdbc(0), m_hstmt(0), m_nBindParam(0), m_nBindCol(0), m_bConnected(false)
{
	memset(&m_cbValue,0,sizeof(m_cbValue));

	Startup();
}

CmyODBC::~CmyODBC()
{
	Disconnect();
	Cleanup();
}

bool CmyODBC::Startup()
{
	// Allocate the ODBC environment and save handle.
	m_retCode = ::SQLAllocHandle (SQL_HANDLE_ENV, NULL, &m_henv);
	if(!SUCCEED_ODBC(m_retCode)) return false;
	// Notify ODBC that this is an ODBC 3.0 app.
	m_retCode = ::SQLSetEnvAttr(m_henv, SQL_ATTR_ODBC_VERSION,(SQLPOINTER) SQL_OV_ODBC3, SQL_IS_INTEGER);
	if(!SUCCEED_ODBC(m_retCode)) return false;
	// Allocate ODBC connection handle and connect.
	m_retCode = ::SQLAllocHandle(SQL_HANDLE_DBC, m_henv, &m_hdbc);
	if(!SUCCEED_ODBC(m_retCode)) return false;
	
	return true;
}

bool CmyODBC::Connect(LPSTR pszDSN,LPSTR pszID,LPSTR pszPW)
{
    m_retCode = ::SQLConnect(m_hdbc, (SQLCHAR*)pszDSN, SQL_NTS,(SQLCHAR*)pszID, SQL_NTS, (SQLCHAR*)pszPW, SQL_NTS);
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

// Example :
//
// 	LPSTR psz = "DRIVER={SQL Server};DSN=(Default);DB=dbShenmueLogin;SYSDB=;SERVER=218.38.52.192;UID=userShenmueLogin;PWD=4*sm;PORT=1433;OPTION=16384;STMT=;";
// 	LPSTR psz = "DRIVER={SQL Server};SERVER=218.38.52.192;UID=userShenmueLogin;PWD=4*sm;";
//
bool CmyODBC::DriverConnect(LPSTR pszDSN)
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

void CmyODBC::Disconnect()
{
	m_bConnected = false;

   if(m_hstmt) SQLFreeHandle(SQL_HANDLE_STMT, m_hstmt);
   if(m_hdbc) SQLDisconnect(m_hdbc);
   m_hstmt = 0;
   m_hdbc = 0;
}

void CmyODBC::Cleanup()
{
   if(m_hdbc) SQLFreeHandle(SQL_HANDLE_DBC, m_hdbc);
   if(m_henv) SQLFreeHandle(SQL_HANDLE_ENV, m_henv);
   m_henv = m_hdbc = 0;
}

void CmyODBC::InitBindParam()
{
	m_nBindParam = 0;
	memset(&m_cbValue,0,sizeof(m_cbValue));

	m_retCode = ::SQLFreeStmt(m_hstmt,SQL_RESET_PARAMS);
}

inline CmyODBC& CmyODBC::operator << ( int arg )
{
    BindParam(arg);
    return *this;
}
inline CmyODBC& CmyODBC::operator << ( short arg )
{
    BindParam(arg);
    return *this;
}
inline CmyODBC& CmyODBC::operator << ( unsigned int arg )
{
    BindParam(arg);
    return *this;
}
SQLRETURN CmyODBC::BindParam(int& nValue,SQLSMALLINT inoutType)
{
	m_cbValue[++m_nBindParam] = 0;
	return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType,SQL_C_SLONG,SQL_INTEGER,0,0,&nValue,0,&m_cbValue[m_nBindParam]);
}
SQLRETURN CmyODBC::BindParam(short& nValue,SQLSMALLINT inoutType)
{
	m_cbValue[++m_nBindParam] = 0;
	return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType,SQL_C_SSHORT,SQL_SMALLINT,0,0,&nValue,0,&m_cbValue[m_nBindParam]);
}
SQLRETURN CmyODBC::BindParam(unsigned int& nValue,SQLSMALLINT inoutType)
{
	m_cbValue[++m_nBindParam] = 0;
	return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType,SQL_C_ULONG,SQL_INTEGER,0,0,&nValue,0,&m_cbValue[m_nBindParam]);
}
SQLRETURN CmyODBC::BindParam(unsigned short& nValue,SQLSMALLINT inoutType)
{
	m_cbValue[++m_nBindParam] = 0;
	return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType,SQL_C_USHORT,SQL_SMALLINT,0,0,&nValue,0,&m_cbValue[m_nBindParam]);
}
SQLRETURN CmyODBC::BindParam(char* pstr,int dbColumnLen,SQLSMALLINT inoutType)
{
	m_cbValue[++m_nBindParam] = SQL_NTS;
	return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType,SQL_C_CHAR,SQL_CHAR,dbColumnLen,0,pstr,0,&m_cbValue[m_nBindParam]);
}
SQLRETURN CmyODBC::BindParam(float& fValue,SQLSMALLINT inoutType)
{
	m_cbValue[++m_nBindParam] = 0;
	return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType,SQL_C_FLOAT,SQL_FLOAT,0,0,&fValue,0,&m_cbValue[m_nBindParam]);
}

/*
sample : 
	dsDate.year = 1996;
	dsDate.month = 3;
	dsDate.day = 8;
*/
SQLRETURN CmyODBC::BindParam(DATE_STRUCT dsDate,SQLSMALLINT inoutType)
{
	m_cbValue[++m_nBindParam] = SQL_NTS;
	return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType, SQL_C_TYPE_DATE,SQL_TYPE_DATE,0,0,&dsDate,0,&m_cbValue[m_nBindParam]); 
}
SQLRETURN CmyODBC::BindParam(TIME_STRUCT dsTime,SQLSMALLINT inoutType)
{
	m_cbValue[++m_nBindParam] = SQL_NTS;
	return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType, SQL_C_TYPE_DATE,SQL_TYPE_TIME,0,0,&dsTime,0,&m_cbValue[m_nBindParam]); 
}

SQLRETURN CmyODBC::BindParam(TIMESTAMP_STRUCT dsDateTime,SQLSMALLINT inoutType)
{
	m_cbValue[++m_nBindParam] = SQL_NTS;
	return ::SQLBindParameter(m_hstmt,m_nBindParam,inoutType, SQL_C_TYPE_DATE,SQL_TYPE_TIMESTAMP,0,0,&dsDateTime,0,&m_cbValue[m_nBindParam]); 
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

void CmyODBC::InitBindCol()
{
	m_nBindCol= 0;
	memset(&m_cbValue,0,sizeof(m_cbValue));

	m_retCode = ::SQLFreeStmt(m_hstmt,SQL_UNBIND);
}

SQLRETURN CmyODBC::BindCol(int& nValue)
{
	m_nBindCol++;
	return ::SQLBindCol(m_hstmt,m_nBindCol,SQL_C_SLONG,&nValue,sizeof(int),&m_cbValue[m_nBindParam]);
}

SQLRETURN CmyODBC::BindCol(unsigned int& nValue)
{
	m_nBindCol++;
	return ::SQLBindCol(m_hstmt,m_nBindCol,SQL_C_ULONG,&nValue,sizeof(unsigned int),&m_cbValue[m_nBindParam]);
}
SQLRETURN CmyODBC::BindCol(short& nValue)
{
	m_nBindCol++;
	return ::SQLBindCol(m_hstmt,m_nBindCol,SQL_C_SSHORT,&nValue,sizeof(short),&m_cbValue[m_nBindParam]);
}
SQLRETURN CmyODBC::BindCol(unsigned short& nValue)
{
	m_nBindCol++;
	return ::SQLBindCol(m_hstmt,m_nBindCol,SQL_C_USHORT,&nValue,sizeof(unsigned short),&m_cbValue[m_nBindParam]);
}
SQLRETURN CmyODBC::BindCol(float& fValue)
{
	m_nBindCol++;
	return ::SQLBindCol(m_hstmt,m_nBindCol,SQL_C_FLOAT,&fValue,sizeof(float),&m_cbValue[m_nBindParam]);
}

SQLRETURN CmyODBC::BindCol(LPSTR str,int strBufMaxLen)
{
	m_nBindCol++;
	return ::SQLBindCol(m_hstmt,m_nBindCol,SQL_C_CHAR,str,strBufMaxLen,&m_cbValue[m_nBindParam]);
}


bool CmyODBC::Prepare(LPSTR sql)
{
	m_retCode = ::SQLPrepare(m_hstmt,(SQLCHAR*)sql,SQL_NTS);
	if(!SUCCEED_ODBC(m_retCode)) return false;
	return true;
}

bool CmyODBC::Execute()
{
	::SQLCloseCursor(m_hstmt);
	if(!SUCCEED_ODBC(::SQLExecute(m_hstmt))) 
	{
		GetError();
		return false;
	}
	return true;
}

bool CmyODBC::ExecuteDirect(LPSTR sql)
{
	::SQLCloseCursor(m_hstmt);
	if(!SUCCEED_ODBC(::SQLExecDirect(m_hstmt,(SQLCHAR*)sql,SQL_NTS)))
	{
		GetError();
		return false;
	}
	return true;
}

bool CmyODBC::Fetch()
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
	}

	return false;
}

void CmyODBC::CloseCursor()
{
	if(!SUCCEED_ODBC(::SQLCloseCursor(m_hstmt)))
	{
		//GetError();
	}
}

void CmyODBC::ClearMoreResults(bool bCloseCursor)
{
	if(bCloseCursor)
	{
		m_retCode = ::SQLCloseCursor(m_hstmt);
		return ;
	}

   // Clear any result sets generated.
   while ( ( m_retCode = SQLMoreResults(m_hstmt) ) != SQL_NO_DATA )
      ;
}

void CmyODBC::GetError()
{
	char buf[MAX_ERROR_SIZE]; 
	char szState[100]; 
	RETCODE rc=SQL_SUCCESS;  

	for(rc = ::SQLError(m_henv, m_hdbc, m_hstmt, (unsigned char *)szState, NULL, (unsigned char *)buf, MAX_ERROR_SIZE, NULL) ;;
		rc = ::SQLError(m_henv, NULL, NULL, (unsigned char*)szState, NULL, (unsigned char *)buf, MAX_ERROR_SIZE, NULL))
	{ 
		strcat(buf,"\n");
		OutputDebugString(buf);
		if (rc==0) break;
	}
}

