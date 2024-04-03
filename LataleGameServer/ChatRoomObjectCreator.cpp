// EntityFactory.cpp

#include "StdAfx.h"

#include "ChatRoomObjectCreator.h"
#include "ChatRoom_Object.h"
#include "MsgBoard.h"
#include ".\petshop.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

CBaseEntity* CChatRoomObjectCreator::Create() const
{
#ifdef __TEST_CASTING
	return dynamic_cast<CBaseEntity*>( new CChatRoom_Object );
#else
	return (CBaseEntity*) new CChatRoom_Object;
#endif
}

CBaseEntity* CMsgBoardObjectCreator::Create() const
{
	return (CBaseEntity*) new CMsgBoardObject;
}

CBaseEntity* CPetShopObjectCreator::Create() const
{
	return (CBaseEntity*) new CPetShop;
}

