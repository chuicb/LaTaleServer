// LootingBagCreatory.h

#pragma once

#include "Creator.h"

class CChatRoom_Object;
class CMsgBoardObject;

class CChatRoomObjectCreator : public CCreator
{
public:

	CChatRoomObjectCreator(void)
	{
		//		GetDynamicObjectManager()->Register(ENTITY_CHATROOM_OBJECT,this);
	}

	virtual ~CChatRoomObjectCreator(void)
	{
	}

	virtual CBaseEntity* Create() const;
};


class CMsgBoardObjectCreator : public CCreator
{
public:

	CMsgBoardObjectCreator(void)
	{
	}

	virtual ~CMsgBoardObjectCreator(void)
	{
	}

	virtual CBaseEntity* Create() const;
};

class CPetShopObjectCreator : public CCreator
{
public:
	CPetShopObjectCreator(void)
	{
	}
	~CPetShopObjectCreator(void)
	{
	}
	virtual CBaseEntity* Create() const;
};