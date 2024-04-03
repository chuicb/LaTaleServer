// StringTable.h
/**********************************************************************
*       Author   : hunok shim
*       Created  : 6/3/2007 - 15:31
*       Modified : 6/3/2007 - 15:31
*
*       Description :
*         Auth Server for Latale
***********************************************************************/

#pragma once

// version information
extern TCHAR* STRING_VERSION;
extern TCHAR* STRING_COPYRIGHT;
extern TCHAR* STRING_AUTHORS;

// server information
extern TCHAR* STRING_SERVERNAME;

// Configuration File 
extern TCHAR* STRING_INI_FILE;
extern TCHAR* STRING_ENTRY_IP;
extern TCHAR* STRING_ENTRY_PORT;
extern TCHAR* STRING_ENTRY_WORLDID;
extern TCHAR* STRING_ENTRY_SERVERID;
extern TCHAR* STRING_ENTRY_TRACELEVEL;
extern TCHAR* STRING_ENTRY_WORKERTHREADCOUNT;

extern TCHAR* STRING_SECTION_KEEPALIVE;
extern TCHAR* STRING_ENTRY_KEEPALIVE_MODE;
extern TCHAR* STRING_ENTRY_KEEPALIVE_TIMEOUT;

extern TCHAR* STRING_SECTION_DB;
extern TCHAR* STRING_ENTRY_ACCOUNTDB_DSN;
extern TCHAR* STRING_ENTRY_ACCOUNTDB_ID;
extern TCHAR* STRING_ENTRY_ACCOUNTDB_PW;
extern TCHAR* STRING_ENTRY_GAMEDB_DSN;
extern TCHAR* STRING_ENTRY_GAMEDB_ID;
extern TCHAR* STRING_ENTRY_GAMEDB_PW;

// OSP
extern TCHAR* STRING_SECTION_OSP;
extern TCHAR* STRING_ENTRY_OSP_IP;
extern TCHAR* STRING_ENTRY_OSP_PORT;
extern TCHAR* STRING_ENTRY_OSP_OSPMODE;

// OSPLog
extern TCHAR* STRING_SECTION_OSPLOG;
extern TCHAR* STRING_ENTRY_OSPLOG_IP;
extern TCHAR* STRING_ENTRY_OSPLOG_PORT;
extern TCHAR* STRING_ENTRY_OSPLOG_LOGGING;
extern TCHAR* STRING_ENTRY_OSPLOG_PERIOD;

// Application
extern TCHAR* STRING_DELIMITER1;

extern TCHAR* STRING_OK;
extern TCHAR* STRING_FAILED;
extern TCHAR* STRING_ENDL;

#define STRING_NEWLINE	STRING_ENDL
