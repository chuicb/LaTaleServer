// MonsterAPI.h


/*
 *	
	MONSTER_G2M_STATUS : 211

		<packetID> <게임 서버 UDP port> <ServerStatus> <currentUsers> [<ReservedFields>]

		<ServerStatus> ::= {0(OFF) || 1(ON)}

		서버 실행시 : "211 10005 1 0"
		서버 종료시 : "211 10005 0 0"
		실행중(일정 주기로) : "211 10005 1 n" : n = 1..

		
		<ReservedFields> ::= <PID>;<VER>;<DES>

		<PID> ::= "PID=<pid>"
		<VER> ::= "VER=<ver>"
		<DES> ::= "DES=<des>"

		* null 의미는  "-" 사용

	MONSTER_M2G_COMMAND : 110
		
		<packetID> <subCommandID>

			<SubCommandID> ::= {1(Shutdown) | 2(CurrentUsers Refresh)}
 
 */



enum MONSTER_COMMAND_ID
{
	MONSTER_M2G_COMMAND = 110,			// "110 <UDP port> <{1 || 2}>
	MONSTER_G2M_STATUS	= 211,			// "211" <UDP port> <{0 || 1}> <currentUsers>
};

enum MONSTER_SUBCOMMAND_ID
{
	INVALID_SUBCOMMAND_ID = 0,
	SERVER_SHUTDOWN = 1,
	REFRESH_CURRENT_USERS = 2,
	LATALE_SUBCOMMAND_RECONNECT_TO_MGMT = 100,
	LATALE_SUBCOMMAND_RESEND_ONLINE_USER_LIST = 101
};

extern void Monster_LoadConfig(TCHAR* pszIniFile = NULL);
extern bool Monster_Init(TCHAR* pszMonsterIP,USHORT usPort,DWORD dwPeriod4SendServerStatus = 10000);
extern bool Monster_Exit();
//extern int	Monster_SendServerStatus(int iServerID, int iServerStatus,int iCurrentUsers);

// for BigMonster
extern int BigMonster_SendServerStatus(int iServerStatus,int iCurrentUsers);

// szReservedFields ::= <PID>;<VER>
extern int BigMonster_SetAdditionalInfo(int iPID,int iVer_Major,int iVer_Minor);

// <DES> ::= <Key>=<Value>[:<Key>=<Value>...]
extern void BigMonster_Desc_Init();
extern int BigMonster_Desc_Add(TCHAR* pszKey,TCHAR* pszValue);
extern int BigMonster_Desc_Add(TCHAR* pszKey,int iValue);

extern const int MONSTER_SERVERSTATUS_ON;
extern const int MONSTER_SERVERSTATUS_OFF;

extern int	g_iConnectMonster_Mode;

extern TCHAR	g_szMonsterUDP_IP[30];
extern USHORT	g_usMonsterUDP_Port;
extern DWORD	g_dwMonsterUDP_Period;
extern USHORT	g_usUDPPort4Monster;

#define MONSTER_IS_CONNECT()	(g_iConnectMonster_Mode > 0)
#define MONSTER_INIT()			Monster_Init(g_szMonsterUDP_IP,g_usMonsterUDP_Port,g_dwMonsterUDP_Period)