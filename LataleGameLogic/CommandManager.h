#pragma once

//////////////////////////////////////////////////////////////////////////
//
//	Status 변경및 체크와 관한 독립적인 단위 모듈
//
//  \\belos\FileServerShare\01_게임 기획문서\02_시스템기획문서\Char\pc status 설정.xls 문서에 관한 구현 모듈이다.
//
//  장비아이템, EffectStatus 등에서 이용 하며 추후 Quest 에서 단위 명령어에도 이용한 예정이다.
// 

#include <vector>
#include <hash_map>
using namespace stdext;

class CCharacter;


typedef struct _COMMAND_PARAM 
{
	int iValue[2];
} COMMAND_PARAM;

enum LT_COMMAND_ERR
{
	LT_COMMAND_NO_ERR		= 1,
	LT_COMMAND_EXE_ERR		= 0,
	LT_COMMAND_NOT_FOUND	= -1,
	LT_COMMAND_TARGET_ERR	= -2,
};

typedef LT_COMMAND_ERR (*COMMAND_PTR)(CCharacter *, COMMAND_PARAM&);

typedef struct _USER_COMMAND
{
	int				uiCommandID;
	COMMAND_PTR		pfnProc;
} USER_COMMAND;

//
// Global Manager
//

#define USER_COMMAND_FUNC(X)				Command_##X


class CCommandManager
{
public:
	CCommandManager(void);
	virtual ~CCommandManager(void);

	bool Init(USER_COMMAND CommandSet[]);
	COMMAND_PTR FindProc(int uiCommandID);
	bool RegisterCommandProc(USER_COMMAND CommandSet[]);

	int ExecuteCommandProc(CCharacter *pChar, int iCommandID, COMMAND_PARAM vParams)
	{
		COMMAND_PTR pCommand = FindProc(iCommandID);	
		if(pCommand)
		{										
			return pCommand(pChar,vParams);
		}
		return LT_COMMAND_NOT_FOUND;
	}

private:

	typedef hash_map<int, COMMAND_PTR> MAP_COMMAND;
	MAP_COMMAND m_mapCommands;

	static CCommandManager* m_pInstance;

	CCommandManager(const CCommandManager&);					// 복사본 생성 방지
	CCommandManager& operator=(const CCommandManager&);			// 대입에 의한 생성 방지

public:
	static CCommandManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CCommandManager;
		}
		return m_pInstance;
	}
};

#define GetCommandManager() (CCommandManager::GetInstance())

#define DECLARE_COMMAND_PROC(X)					LT_COMMAND_ERR USER_COMMAND_FUNC(X)(CCharacter * pChar, COMMAND_PARAM& vParams)
#define EXTERN_COMMAND_PROC(X)					extern LT_COMMAND_ERR USER_COMMAND_FUNC(X)(CCharacter * pChar, COMMAND_PARAM& vParams)
#define DEFINE_COMMAND_PROC(X,PCHAR,Params)		LT_COMMAND_ERR USER_COMMAND_FUNC(X)(CCharacter * pChar, COMMAND_PARAM& Params)

// 개별 핸들러

typedef struct _LT_COMMAND
{
	int CommandID;
	COMMAND_PARAM Param;
} LT_COMMAND, *PLT_COMMAND;

//Reqiuire 항목

typedef LT_COMMAND					REQUIRE_CMD;
typedef LT_COMMAND					STATUS_CMD; // 임시

#define MAX_LT_COMMAND_CNT 8

