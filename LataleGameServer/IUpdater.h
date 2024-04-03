#pragma once

class IUpdater
{
public:

	IUpdater(void)
	{
	}

	virtual ~IUpdater(void)
	{
	}
	
	virtual void OnUpdate(DWORD dwDT) = 0;
};
