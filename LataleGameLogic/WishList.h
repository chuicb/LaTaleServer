#pragma once
#pragma warning(disable:4996)

#include <list>
using namespace std;

typedef list<int>				STL_WishList;
typedef list<int>::iterator		STL_WishList_i;

class CWishList
{
private:
	STL_WishList	m_stlWishList;

public:
	CWishList(void);
	~CWishList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(int iPackageID);
	bool Delete(int iPackageID);
	bool Find(int iPackageID);
	void ViewData(int iPackageID);
	void Dump();
	STL_WishList* GetSTL() { return &m_stlWishList; }
	int GetCount() { return (int)m_stlWishList.size(); }

};
