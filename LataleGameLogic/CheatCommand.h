#pragma once

typedef bool (*PFN_CHEAT_COMMAND)(TCHAR* pszCommand);

typedef struct CheatCommand
{
	TCHAR* pszCommandName;
	PFN_CHEAT_COMMAND pfnProc;
};

class CCheatCommand
{
public:
	CCheatCommand(void);
	virtual ~CCheatCommand(void);

	bool Init();

	bool RegisterCommandProc(TCHAR* pszCommandName,PFN_CHEAT_COMMAND pfnCommandProc);		// ("Warp",procWarp)

	bool DispatchCommand(TCHAR* pszCommand);							// "Warp charID,shageID,mapID,posX,posY"

private:

	typedef map<TCHAR*,PFN_CHEAT_COMMAND> mapCheatCommand;
	mapCheatCommand m_mapCommands;

	static CCheatCommand* m_pInstance;

	CCheatCommand(const CCheatCommand&);					// 복사본 생성 방지
	CCheatCommand& operator=(const CCheatCommand&);			// 대입에 의한 생성 방지

public:
	static CCheatCommand* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CCheatCommand;
		}
		return m_pInstance;
	}

};

#define GetCheatCommand() (CCheatCommand::GetInstance())
