// WayPoint.h

#pragma once

#define MAX_WAYPOINT_VALUE	16

typedef struct _WAY_POINT 
{
	BYTE	m_WayPoints[MAX_WAYPOINT_VALUE];
}WAY_POINT,*PWAY_POINT;

class CWayPoint : public WAY_POINT
{
public:
	CWayPoint(void);
	virtual ~CWayPoint(void);

	void Set(int iBitPosition);
	void Reset(int iBitPosition);

	bool IsSet();

	void SetWayPoints(const WAY_POINT& wayPoints)
	{
		memcpy(m_WayPoints,&wayPoints,sizeof(wayPoints));
	}
	
	PWAY_POINT GetWayPoints(){return this;}
};
