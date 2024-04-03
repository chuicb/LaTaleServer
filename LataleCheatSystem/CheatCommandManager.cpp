// CCheatCommandManager.cpp

#include "StdAfx.h"

#include "SPCommandDef.h"
#include "CheatCommandManager.h"

CCheatCommandManager* CCheatCommandManager::m_pInstance = NULL;

CheatCommand g_CheatCommand[MAX_CHEAT_COMMANDS];

//string g_sCheatPassword = "1234!@#$";

CCheatCommandManager::CCheatCommandManager(void) : m_nTotalCommands(0)
{

}

CCheatCommandManager::~CCheatCommandManager(void)
{
	//mapCheatCommand::const_iterator pos = m_mapCommands.begin();
	//while(pos != m_mapCommands.end())
	//{
	//	(*pos);
	//	++pos;
	//}
	//m_mapCommands.clear();
}

bool CCheatCommandManager::Init()
{

	return true;
}

bool CCheatCommandManager::RegisterCommandProc(TCHAR* pszCommandName,PFN_CHEAT_COMMAND pfnCommandProc)
{
	//m_mapCommands.insert( mapCheatCommand::value_type(pszCommandName,pfnCommandProc));

	if(m_nTotalCommands >= MAX_CHEAT_COMMANDS)
	{
		SC_ERROR("m_nTotalCommands >= MAX_CHEAT_COMMANDS\n");
		assert(false && "m_nTotalCommands >= MAX_CHEAT_COMMANDS");
		return false;
	}

	g_CheatCommand[m_nTotalCommands].pszCommandName = pszCommandName;
	g_CheatCommand[m_nTotalCommands].pfnProc = pfnCommandProc;

	m_nTotalCommands++;

	return true;
}

PFN_CHEAT_COMMAND CCheatCommandManager::Find(TCHAR* pszCommand)
{
	for(int i=0;i<m_nTotalCommands;++i)
	{
		if(!g_CheatCommand[i].pszCommandName || !pszCommand)
		{
			assert(false && "!g_CheatCommand[i].pszCommandName || !pszCommand");
			break;
		}

		if(_tcsicmp(pszCommand,g_CheatCommand[i].pszCommandName) == 0)
		{
			return g_CheatCommand[i].pfnProc;
		}
	}
	return NULL;
}


// CheatCommand ::= <CommandName>{<whitespace> | <comma>}<valueList>
// valueList ::= <TargetName>,<Value>[,<Value>,...]
//
bool CCheatCommandManager::DispatchCommand(TCHAR* pszCommand,UINT32 uiActor,int iPermission, bool bCheckPermission)
{
	TCHAR szCommandBuf[CHEAT_STRING_MAX+1];
	_tcsncpy(szCommandBuf,pszCommand,_tcslen(pszCommand)+1);

	vector<string> vParams;
	ParseCommand(szCommandBuf,vParams);
	vector<string>::iterator posParam = vParams.begin();
	if(posParam != vParams.end() || false == bCheckPermission) 
	{

// User Permission 도입으로 불필요
//#if 0
//		// PW 처리 부분 추가
//		//{
//			string sCheatPW = *posParam;
//			if(sCheatPW.compare(g_sCheatPassword) != 0 ) 
//			{
//				vParams.clear();
//				return false;
//			}
//			posParam = vParams.erase(posParam);
//			if(posParam == vParams.end())
//			{
//				vParams.clear();
//				return false;
//			}
//		//}
//#endif
		string sCommand = *posParam;
		PFN_CHEAT_COMMAND  pfnCheat= Find((TCHAR*)sCommand.c_str());
		if(pfnCheat) 
		{
			vParams.erase(posParam);
			bool bOK = pfnCheat(uiActor,iPermission,vParams);
			vParams.clear();
			return bOK;
		}
		//mapCheatCommand::const_iterator pos = m_mapCommands.find((TCHAR*)sCommand.c_str());
		//if(pos != m_mapCommands.end())
		//{
		//	vParams.erase(posParam);

		//	bool bOK = (*pos).second(vParams);		// ParameterList
		//	vParams.clear();
		//	return bOK;
		//}
		//mapCheatCommand::const_iterator pos = m_mapCommands.begin();
		//while(pos != m_mapCommands.end())
		//{
		//	if(_tcsicmp((TCHAR*)(*pos).first,(TCHAR*)sCommand.c_str()) ==0)
		//	{
		//		vParams.erase(posParam);

		//		bool bOK = (*pos).second(vParams);		// ParameterList
		//		vParams.clear();
		//		return bOK;
		//	}
		//	++pos;
		//}
	}
	vParams.clear();
	return false;
}

void CCheatCommandManager::ParseCommand(TCHAR* pszCommand,vector<string>& vParams)
{
	TCHAR* pszCommandParam = _tcstok(pszCommand,COMMAND_SEPARATOR);

	while(pszCommandParam)
	{
		vParams.push_back(string(pszCommandParam));
		pszCommandParam = _tcstok(NULL,COMMAND_SEPARATOR);
	}
}