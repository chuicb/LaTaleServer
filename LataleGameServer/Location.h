#pragma once

class CMovingObject;

class CLocation
{
public:
	friend class CMovingObject;

	CLocation(void);
	virtual ~CLocation(void);
private:
	int m_iX;
	int m_iY;
	int m_iDirection;
	int m_iMapID;
	int m_iRegionID;
};
