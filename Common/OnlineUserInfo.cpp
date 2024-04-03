#include "StdAfx.h"
#include ".\onlineuserinfo.h"

COnlineUserInfo::COnlineUserInfo(void)
{
	memset(&m_OnlineUserInfo,0,sizeof(m_OnlineUserInfo));
	memset(&m_szMemberID,0,sizeof(m_szMemberID));
	m_bOnline_FDS = false;
}

COnlineUserInfo::~COnlineUserInfo(void)
{
}
