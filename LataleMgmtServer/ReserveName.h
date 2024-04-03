#pragma once

#include <string>
#include <time.h>

class CReserveName
{
private:
	string	m_strName;
	time_t	m_tmReserveTime;

public:
	CReserveName(void);
	~CReserveName(void);

public:
	string GetName() { return m_strName; }
	void SetName(string strName) { m_strName = strName; }
	time_t GetReserveTime() { return m_tmReserveTime; }
	void SetReserveTime(time_t tmReserveTime) { m_tmReserveTime = tmReserveTime; }

};
