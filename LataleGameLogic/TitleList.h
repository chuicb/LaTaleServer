#pragma once
#pragma warning(disable:4996)

#define TITLE_MAX_PERPACKET	512

#include <list>
using namespace std;

typedef list<UINT32>				STL_TitleList;
typedef list<UINT32>::iterator		STL_TitleList_i;

class CTitleList
{
private:
	STL_TitleList	m_stlTitleList;

public:
	CTitleList(void);
	~CTitleList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiTitleID);
	bool Delete(UINT32 uiTitleID);
	bool Find(UINT32 uiTitleID);
	void ViewData(UINT32 uiTitleID);
	void Dump();
	STL_TitleList* GetSTL() { return &m_stlTitleList; }

};
