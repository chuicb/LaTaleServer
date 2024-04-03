// CLataleGameServerExecutionManager.h

#pragma once

#include "ServerExecutionManager.h"

class CLataleGameServerExecutionManager :public CServerExecutionManager
{
public:
	CLataleGameServerExecutionManager(void);
	virtual ~CLataleGameServerExecutionManager(void);


	// CListenSocket으로 부터의 새로운 세션 생성을 방지		
	virtual void BlockNewConnection(){}
	virtual void AllowNewConnection(){}
	virtual bool IsBlockedNewConnection(){return true;}

	// 클라이언트로부터의 모든 수신 패킷이 무시됨			
	virtual void BlockReceivePacket(){}
	virtual void AllowReceivePacket(){}


private:

};
