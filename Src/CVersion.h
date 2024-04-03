// CVersion.h: interface for the CVersion class.
//
//////////////////////////////////////////////////////////////////////

#pragma once

#pragma warning (disable : 4201)

class CVersion  
{
public:

	union
	{
		struct
		{
			short minor;
			short major;
		};
		int version;
	};

	CVersion(short ma=0,short mi=0){major=ma;minor=mi;};
	int GetVersion(void) const {return version;};
};

#pragma warning (default: 4201)