// CCheatCommandManager.h

#pragma once

#include <functional>

#define MAX_CHEAT_COMMANDS	50 // 2007.05.25 dhpark 30->50 으로 늘립니다.

#define COMMAND_SEPARATOR		TEXT(" ,:\t")

typedef bool (*PFN_CHEAT_COMMAND)(UINT32,int,vector<string>&);

typedef struct _CheatCommand
{
	TCHAR* pszCommandName;
	PFN_CHEAT_COMMAND pfnProc;
}CheatCommand;

//struct KeyCompare : public binary_function<TCHAR*,TCHAR*,bool>
//{
//	bool operator()(TCHAR* pszKey,TCHAR* pszStr) const
//	{
//		return _tcsicmp(pszKey,pszStr)==0?true:false;
//	}
//};

class CCheatCommandManager
{
public:
	CCheatCommandManager(void);
	virtual ~CCheatCommandManager(void);

	bool Init();

	bool RegisterCommandProc(TCHAR* pszCommandName,PFN_CHEAT_COMMAND pfnCommandProc);		// ("Warp",procWarp)

	bool DispatchCommand(TCHAR* pszCommand,UINT32 uiActor,int iPermission, bool bCheckPermission=true);					// "Warp charID,shageID,mapID,posX,posY"
	void ParseCommand(TCHAR* pszCommand,vector<string>& vParams);
private:

	//typedef map<TCHAR*,PFN_CHEAT_COMMAND,KeyCompare> mapCheatCommand;
	//mapCheatCommand m_mapCommands;

	int m_nTotalCommands;
	
	PFN_CHEAT_COMMAND Find(TCHAR* pszCommand);

	static CCheatCommandManager* m_pInstance;

	CCheatCommandManager(const CCheatCommandManager&);					// 복사본 생성 방지
	CCheatCommandManager& operator=(const CCheatCommandManager&);			// 대입에 의한 생성 방지

public:
	static CCheatCommandManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CCheatCommandManager;
		}
		return m_pInstance;
	}

};

#define GetCheatCommandManager() (CCheatCommandManager::GetInstance())
