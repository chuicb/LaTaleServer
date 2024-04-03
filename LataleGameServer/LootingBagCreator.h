// LootingBagCreatory.h

#pragma once

#include "Creator.h"

class CLootingBag;

class CLootingBagCreator : public CCreator
{
public:

	CLootingBagCreator(void)
	{
		//		GetDynamicObjectManager()->Register(ENTITY_LOOTING_BAG,this);
	}

	virtual ~CLootingBagCreator(void)
	{
	}

	virtual CBaseEntity* Create() const;
};