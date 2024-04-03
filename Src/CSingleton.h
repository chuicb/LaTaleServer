// CSingleton.h: interface for the CSingleton class.
//
//////////////////////////////////////////////////////////////////////

#pragma once

//#include "CLock.h"

class CSingleton  //: public CLock
{
public:
	static CSingleton* GetInstance();
	virtual ~CSingleton();

	static void Create();
	static void Release();

protected:
	CSingleton();								// 새로운 CSingleton 생성 방지

private:
	
	CSingleton(const CSingleton&);				// 복사본 생성 방지
	CSingleton& operator=(const CSingleton&);	// 대입에 의한 생성 방지

	static CSingleton* m_pInstance;				// 유일본 
};

/*
	using :
		CSingleton::Instance()->DoSomething();

  */