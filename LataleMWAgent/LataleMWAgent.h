//LataleMWAgent.cpp

#ifdef LATALEMWAGENT_EXPORTS
	#define LATALEMWAGENT_API __declspec(dllexport)
#else
	#define LATALEMWAGENT_API __declspec(dllimport)
#endif

//class LATALEMWAGENT_API CLataleMWAgent 
//{
//public:
//	CLataleMWAgent(void);
//};
//
//extern LATALEMWAGENT_API int nLataleMWAgent;
//
//LATALEMWAGENT_API int fnLataleMWAgent(void);

//namespace LT
//{
	LATALEMWAGENT_API bool mwa_Init(TCHAR* pszRootPath);
	LATALEMWAGENT_API bool mwa_Exit();


	LATALEMWAGENT_API bool mwa_LoginAuth_Game(TCHAR* pszID,TCHAR* pszPW,TCHAR* pszIP,int& resultCode);
	LATALEMWAGENT_API bool mwa_LoginAuth_GameOut(TCHAR* pszID,TCHAR* pszIP,int iCafeID,int iServerID,TIMESTAMP_STRUCT& tmLogin,int iPlayMinute);
	LATALEMWAGENT_API bool mwa_LoginAuth_GameCafe(TCHAR* pszIP,int& iCafeID);
//}
