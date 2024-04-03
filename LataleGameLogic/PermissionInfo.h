// PermissionInfo.h

/*
 *	
	유저 Permission 관리 클레스
		0 : Normal User
		1 : GM Level 1
		2 : GM Level 2
		3 : Gm Level 3
 */

#pragma once

class CPermissionInfo
{
public:
	CPermissionInfo(void);
	virtual ~CPermissionInfo(void);

	enum USER_PERMISSION{USER_NORMAL,USER_GM_1,USER_GM_2,USER_GM_3,USER_GM_4,USER_SUPERVISOR,MAX_USER_PERMISSION};

	void	Set(int iPermission) {m_iPermission = iPermission;}
	int		Get(){return m_iPermission;}

	// 현재 퍼미션에서 해당 uiAction이 가능한가?
	bool	Check(UINT uiAction);

private:
	int		m_iPermission;
};
