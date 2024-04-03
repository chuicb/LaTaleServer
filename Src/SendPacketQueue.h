// SendPacketQueue.h

#pragma once

#include <list>
#include "LockObject.h"
#include "BaseTypes.h"

using namespace std;

/*
 *	
	Step 1 : 전송할 데이터를 Buffer에 Add한다.
	Step 2 : 모아진 Buffer 목록를 WSASend() 하면서, BufferList 관리를 수행한다.
			전송은 BufferList 내용이 빌 때가지, WSASend -> IOCP::IO_WRITE --> WSASend 반복
 */

class CSendPacketQueue
{
public:
	CSendPacketQueue(void);
	virtual ~CSendPacketQueue(void);

	// for Step_1
	//{
		// Current IO_CONTEXT::Buffer에 memcpy한다. 만약 공간 부족시, SessionManager::NewIOContext 호출하여, 새로운 블럭 연결
		int AddToBuffer(TCHAR* pszData,DWORD dwLen);
	//}

	// for Step_2
	//{
		IO_CONTEXT* PopHead();
	//}

private:

	typedef list<IO_CONTEXT*> listSendPacketQueue;
	listSendPacketQueue m_list;

	CLockObject m_LockObject;
};
