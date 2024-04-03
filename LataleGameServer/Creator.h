// Creator.h

#pragma once

class CBaseEntity;

class CCreator
{
public:

	CCreator(void)
	{
		//		GetDynamicObjectManager()->Register(ENTITY_NULL,this);
	}

	virtual ~CCreator(void)
	{
	}

	virtual CBaseEntity* Create() const
	{
		return new CBaseEntity;
	}
};//tempLootingInstance;		//C++ 초기화 코드가 생성자를 호출하게 하기 위한 static 객체 1개 생성. 


/*
주의 :
. 컴파일러가 사용하지 않는 인스턴스를 자동 삭제하는지 확인 필요
. 초기화 순서가 보장되지 않으므로 다른 생성 객체에 대한 의존 코드 지양

*/