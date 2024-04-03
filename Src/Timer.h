// Timer.h



#pragma warning(disable:4005)
#include "dxutil/dxutil.h"
#pragma warning(default:4005)

#pragma warning(push,3)
#include <MMSystem.h>
#pragma warning(pop)

#pragma comment(lib,"winmm.lib")

//extern FLOAT __stdcall DXUtil_Timer( TIMER_COMMAND command );

namespace latale
{

	inline DWORD GetTickCount()
	{
		//return (DWORD)DXUtil_Timer(TIMER_GETABSOLUTETIME);			// 속도 느림(???)
		return (DWORD)timeGetTime();									// 속도 ::GetTickCount() 정도. 반드시 시간차 계산에만 사용할것. 0 ~ 2^32 milliseconds(49.71일)간격
	}

	class CElapsedTime_Log
	{
	public:
		CElapsedTime_Log() : m_dwElapsedTime(0)
		{
			m_dwElapsedTime = GetTickCount();
		}
		~CElapsedTime_Log()
		{
			DebugPrint("dwElapsedTime = [%ld]ms\n",GetTickCount() - m_dwElapsedTime);
		}

	private:
		DWORD m_dwElapsedTime;
	};
}

