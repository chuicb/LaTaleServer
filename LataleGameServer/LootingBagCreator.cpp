// EntityFactory.cpp

#include "StdAfx.h"

#include "LootingBagCreator.h"
#include "GeoObject.h"


#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

CBaseEntity* CLootingBagCreator::Create() const
{
#ifdef __TEST_CASTING
	return dynamic_cast<CBaseEntity*>( new CLootingBag );
#else
	return (CBaseEntity*) new CLootingBag;
#endif
}
