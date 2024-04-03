// LataleFDSLib.h

#define USING_EXTERN_C		extern "C" 

#ifdef LATALEFDSLIB_EXPORTS
	#define LATALEFDSLIB_API __declspec(dllexport)
#else
	#define LATALEFDSLIB_API __declspec(dllimport)
#endif


typedef void (*FN_CALLBACK_FATIGUE_NEED_REGISTER)(int iNeedFCM);
typedef int (*FN_CALLBACK_FATIGUE_NOTICE)(const char* pszUserID, const char* pszRoleID,int iOnlineMinutes,int iOfflineMinutes);
typedef void (*FN_CALLBACK_FATIGUE_QUERYSTATE)(const char* pszUserID, const char* pszRoleID,int iState,int iOnlineMinutes,int iOfflineMinutes);

extern "C"
{
	LATALEFDSLIB_API int FDS_Init(FN_CALLBACK_FATIGUE_NEED_REGISTER,FN_CALLBACK_FATIGUE_NOTICE,FN_CALLBACK_FATIGUE_QUERYSTATE,TCHAR* pszIniFile);
	LATALEFDSLIB_API int FDS_Exit(void);

	LATALEFDSLIB_API int FDS_Online(const char* pszUserID, const char* pszRoleID, const char *pszIP);
	LATALEFDSLIB_API int FDS_Offline(const char* pszUserID, const char* pszRoleID, const char *pszIP);

	LATALEFDSLIB_API int FDS_QueryState(const char* pszUserID, const char* pszRoleID, const char *pszIP,int& iOnlineTime,int& iOfflineTime);
	// FDS_QueryState()의 비동기 버전
	LATALEFDSLIB_API int FDS_QueryStateEx(const char* pszUserID, const char* pszRoleID, const char *pszIP);
};

/*


	(Shanda)
	피로도 시스템 : 만 18세 이하의 유저가 적용 대상. 접속 시간이

		3시간 이내  : 경험치,아이템드랍률 100% (1시간 단위로 alert)
		3~5시간 : 50%   (5분단위로 callback 됨) 
		5시간 이상 : 0% (5분단위로 callback 됨)


		3~5시간 혹은 더 초과한 유저가 로그 아웃하고 3시간후면 피로도 초기화됨





설치 방법

	(Shanda)
	
		피로도 시스템 적용 예
		
			1. Bin 폴더에 fcmsdk.dll과 LataleFDS.DAT 파일을 복사해 놓는다.

	
		피로도 시스템 미적용 예

			1. Bin 폴더에서 fcmsdk.dll과 LataleFDS.DAT 파일을 삭제한다.

*/