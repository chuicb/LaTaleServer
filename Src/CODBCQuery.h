// CODBCQuery.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CODBCQuery
// Comment     : DB Query
//
// Creation    : hoshim 2004-11-24 오전 1:52:00
//***************************************************************************

#pragma once

#include <sql.h>
#include <sqlext.h>

// 2005.10.06 dhpark 퀘스트 완료에서 퀘스트정보, 삭제아이템, 보상아이템을 트랜잭션 처리하기 위해서 100 -> 200으로 변경합니다.
#define MAX_BIND_PARAM	200	// 추천 30개. 30개를 넘기는 경우의 Query는 지양

#define SUCCEED_ODBC(X)		((SQL_SUCCESS == X)||(SQL_SUCCESS_WITH_INFO == X))
#define FAILED_ODBC(X)		((SQL_ERROR == X)||(SQL_INVALID_HANDLE == X))

class CODBCQuery  
{
protected:
	bool m_bConnected;

	HENV m_henv;
	HDBC m_hdbc;
	HSTMT m_hstmt;
	SQLUSMALLINT m_nBindParam;
	SQLUSMALLINT m_nBindCol;

	SQLRETURN m_retCode;
	SQLINTEGER m_cbValue[MAX_BIND_PARAM];

public:
	CODBCQuery();
	virtual ~CODBCQuery();

	void GetError();
	void GetError2(LPSTR sql);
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

	inline CODBCQuery& operator << ( int arg );
	inline CODBCQuery& operator << ( short arg );
	inline CODBCQuery& operator << ( unsigned int arg );

	SQLRETURN BindParam(int& nValue,SQLSMALLINT inoutType = SQL_PARAM_INPUT);
	SQLRETURN BindParam(short& nValue,SQLSMALLINT inoutType = SQL_PARAM_INPUT);
	SQLRETURN BindParam(__int64& nValue,SQLSMALLINT inoutType = SQL_PARAM_INPUT); // by rowid
	
	SQLRETURN BindParam(unsigned int& nValue,SQLSMALLINT inoutType = SQL_PARAM_INPUT);
	SQLRETURN BindParam(unsigned short& nValue,SQLSMALLINT inoutType = SQL_PARAM_INPUT);
	SQLRETURN BindParam(unsigned __int64& nValue,SQLSMALLINT inoutType = SQL_PARAM_INPUT); // by rowid
	SQLRETURN BindParam(char* pstr,int dbColumnLen,SQLSMALLINT inoutType = SQL_PARAM_INPUT);
	SQLRETURN BindParam(float& fValue,SQLSMALLINT inoutType = SQL_PARAM_INPUT);
	
	SQLRETURN BindParamVarChar(char* pstr,int dbColumnLen,SQLSMALLINT inoutType = SQL_PARAM_INPUT);
	SQLRETURN BindParamVarBinary(unsigned char* pBuf,int dbColumnLen,SQLSMALLINT inoutType = SQL_PARAM_INPUT);

	// ERROR : HYC00 (Optional feature not implemented)
	//SQLRETURN BindParam(DATE_STRUCT& dsDate,SQLSMALLINT inoutType = SQL_PARAM_INPUT);
	//SQLRETURN BindParam(TIME_STRUCT& dsTime,SQLSMALLINT inoutType = SQL_PARAM_INPUT);

	// smalldatetime or datetime 입출력 가능
	SQLRETURN BindParam(TIMESTAMP_STRUCT& dsDateTime,SQLSMALLINT inoutType = SQL_PARAM_INPUT);

	SQLRETURN BindParam(INT8& nValue,SQLSMALLINT inoutType = SQL_PARAM_INPUT);
	SQLRETURN BindParam(UINT8& nValue,SQLSMALLINT inoutType = SQL_PARAM_INPUT);

	void InitBindCol();
	SQLRETURN BindCol(INT8& nValue);	// by rowid
	SQLRETURN BindCol(UINT8& nValue);	// by rowid
	SQLRETURN BindCol(bool& nValue);		// by rowid
	SQLRETURN BindCol(int& nValue);
	SQLRETURN BindCol(short& nValue);
	SQLRETURN BindCol(__int64& nValue);
	SQLRETURN BindCol(unsigned int& nValue);
	SQLRETURN BindCol(unsigned short& nValue);
	SQLRETURN BindCol(unsigned __int64& nValue);
	SQLRETURN BindCol(LPSTR str,int strBufMaxLen);		// strBufMaxLen : str 버퍼의 크기. column length(x)
	SQLRETURN BindCol(unsigned char * pbuf, int strBufMaxLen);
	SQLRETURN BindCol(float& nValue);
	SQLRETURN BindCol(DATE_STRUCT &dsDate);				// rowid 추가 12/1
	SQLRETURN BindCol(TIME_STRUCT &dsTime);				// rowid 추가 12/1
	SQLRETURN BindCol(TIMESTAMP_STRUCT &dsDateTime);	// rowid 추가 12/1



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

/*

Using Sample :



////////////////////////////////////////////////////////////////////////////////
// CODBC4GameDB.h

#include "CmyODBC.h"

class CODBC4GameDB : public CmyODBC
{
public:
	CODBC4GameDB() { }
	virtual ~CODBC4GameDB() { }


public:

	
	BOOL QuerySpaceInfo(int wid,int sid);

	BOOL QueryRegionInfo(int wid,int sid);

	// NPC 
	BOOL QueryNPCInfo();
	BOOL QueryNPCArrange(int wid,int sid);

	//...
};




#include "dbGlobal.h"
#include "CmyODBC.h"
#include "CODBC4LoginDB.h"
#include "CODBC4GameDB.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
BOOL InitDB()
{
	BOOL bOK;
	CODBC4LoginDB dbLogin;
	CODBC4GameDB  dbGame;

	// dbLogin::tblSvrInfo에 자신의 정보를 등록한다.
	#if 0
	LPSTR psz = "DRIVER={SQL Server};SERVER=127.0.0.1;UID=userAbio;PWD=1234;";
	bOK = dbLogin.DriverConnect(psz);
	if(!bOK) goto end;
	#else
	bOK = dbLogin.Connect(g_szLoginDSN, g_szLoginDBID, g_szLoginDBPW);
	if(!bOK) goto end;
	#endif

	TraceMsg(TRACEMSG_DB,"InitDB::dbLogin.Connect(%s,%s,%s) : %s\n",g_szLoginDSN, g_szLoginDBID, g_szLoginDBPW,bOK?"OK":"FAILED");

	bOK = dbLogin.Register(g_uiServerID,g_szServerName,SVRTYPE_GAME,g_uiWorldID,g_szServerIPAddr,g_uiServerPort,1000,getpid());
	if(!bOK) goto end;

	bOK = dbGame.Connect(g_szGameDSN, g_szGameDBID, g_szGameDBPW);
	if(!bOK) goto end;

	TraceMsg(TRACEMSG_DB,"InitDB::dbGame.Connect(%s,%s,%s) : %d\n",g_szGameDSN, g_szGameDBID, g_szGameDBPW,bOK);


	bOK = dbLogin.QueryWeaponInfo();
	if(!bOK) goto end;

	bOK = dbGame.QueryNPCInfo();
	if(!bOK) goto end;

	bOK = dbGame.QueryRegionInfo(g_uiWorldID,g_uiServerID);
	if(!bOK) goto end;

	bOK = dbGame.QueryNPCArrange(g_uiWorldID,g_uiServerID);
	if(!bOK) goto end;

	//...

	end:
	dbLogin.Disconnect();
	dbGame.Disconnect();
	//	dbGame.Cleanup();

	return bOK;
}

void ExitDB()
{
	CODBC4LoginDB dbLogin;
	BOOL bOK = dbLogin.Connect(g_szLoginDSN, g_szLoginDBID, g_szLoginDBPW);
	bOK = dbLogin.Unregister(g_uiWorldID,g_uiServerID);
	dbLogin.Disconnect();

	// ...
}



sample 2 : Access Excel 파일


	CODBCQuery   query;

	TCHAR szDir[MAX_PATH] = "d:\\temp";
	TCHAR szDSN[MAX_PATH];

	GetCurrentDir(szDir);


	_stprintf(szDSN,"DRIVER={Microsoft Excel Driver (*.xls)};DBQ=%s\\test.xls",szDir);

	bool bOK = query.DriverConnect(szDSN);
	if(bOK)
	{
		bOK = query.ExecuteDirect("select * from [testSheet$]");
		if(!bOK) return false;

		int field1;
		TCHAR field2[100];
		int field3;

		query.InitBindCol();
		query.BindCol(field1);
		query.BindCol(field2,100);
		query.BindCol(field3);

		while(query.Fetch())
		{
			DebugPrint("%d %s %d\n",field1,field2,field3);

			//query.ClearMoreResults();
		}

		query.CloseCursor(); 
	}

	// this example creates the Excel file d:\DEMO.XLS, puts in a worksheet with two
	// columns (one text the other numeric) an appends three no-sense records.   
	int _tmain(int argc, _TCHAR* argv[])
	{
		CODBCQuery db;

		string sDriver = "MICROSOFT EXCEL DRIVER (*.XLS)"; // exactly the same name as in the ODBC-Manager
		string sExcelFile = "d:\\demo.xls";                // Filename and path for the file to be created
		string sSql;

		try
		{
			TCHAR szBuf[1000];
			sprintf(szBuf,"DRIVER={%s};DSN='';FIRSTROWHASNAMES=1;READONLY=FALSE;CREATE_DB=\"%s\";DBQ=%s",
				sDriver.c_str(), sExcelFile.c_str(), sExcelFile.c_str());

			if(db.DriverConnect(szBuf))
			{
				// Create table structure
				sSql = "CREATE TABLE demo (Name TEXT,Age NUMBER)";
				db.ExecuteDirect((char*)sSql.c_str());

				// Insert data
				sSql = "INSERT INTO demo (Name,Age) VALUES ('Bruno Brutalinsky',45)";
				db.ExecuteDirect((char*)sSql.c_str());

				sSql = "INSERT INTO demo (Name,Age) VALUES ('Fritz Pappenheimer',30)";
				db.ExecuteDirect((char*)sSql.c_str());

				sSql = "INSERT INTO demo (Name,Age) VALUES ('Hella Wahnsinn',28)";
				db.ExecuteDirect((char*)sSql.c_str());

				db.Disconnect();
			}
		}
		catch(...)
		{
			printf("Driver not installed: %s",sDriver);
		}

		return 0;
	}


 */