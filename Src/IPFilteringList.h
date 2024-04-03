// IPFiltering.h

/*
 *	
	지원 와일드 카드 : '*' only


	IPFiltering.ini 형식

	[allowed]
	192.168.2.*
	192.168.74.*

	[deny]
	192.168.2.97


	* 적용 우선 순위 : 우선 모든 ip가 불가 -> [allowed] 만 허용 -> 허용된 것들중 [deny]는 불가
		1. All deny		: 현재 미지원
		2. [allowed]	: 지원
		3. [deny]		: 지원

 */

#pragma once

#include<vector>

class CIPFilteringList
{
public:
	
	CIPFilteringList(void);
	virtual ~CIPFilteringList(void);

	bool Init(TCHAR* pszFilteringFileFullPath);

	bool IsAllowed(TCHAR* pszString);				// 접속 가능 여부 확인	(LS,LBS,GS)
	bool IsCheatAllowed(TCHAR* pszString);			// Cheat Command 허용 IP인지 확인(GS only)

private:
	std::vector<std::string> m_sAllowed;
	std::vector<std::string> m_sDeny;
	std::vector<std::string> m_sCheatAllowed;

	void CIPFilteringList::ParseString(TCHAR* pszString,int nLen,std::vector<std::string>& sList);
	void Dump();

};


/*
 *	
using:

	CIPFilteringList sList;

	if(!sList.Init("d:\\temp\\test.ini"))
		return -1;

	bool bOK = sList.IsAllowed("192.168.2.92");		// true
	bOK = sList.IsAllowed("192.168.3.92");			// false
	bOK = sList.IsAllowed("192.168.74.92");			// true
	bOK = sList.IsAllowed("192.168.0.0");			// false

	bOK = sList.IsAllowed("192.168.2.97");			// false [deny]

 */