// PC_ActionRestrict.cpp

#include "StdAfx.h"
#include "BaseAbility.h"

#include "../LataleGameLogic/GameOptions.h"

#include "PC.h"
#include "PCMain.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

bool CPC::ActionRestrict_IsAllowed(int eGameOption)
{
	// Game Option : 허용 상태인가?
	return m_GameOptions.IsAllowed(eGameOption);
}