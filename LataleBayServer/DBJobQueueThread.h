// DBJobQueueThread.h

#pragma once

#include "PacketID.h"

#include "Thread.h"

#include "ODBC4AccountDB.h"
#include "ODBC4GameDB.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Defines

class CDBJobQueueThread;
typedef void (*LPDBJOB_PROC)(SOCKET clientSocket,const TCHAR* pBuffer,const DWORD& dwLen );
#define REGISTER_DBJOB_PROC(X) g_DBJobProcMgr.Register(##X,CDBJobQueueThread::_Proc_##X)

#define DECLARE_DBJOB_PROC(X) static void _Proc_##X(SOCKET clientSocket,const TCHAR* pBuffer,const DWORD& dwLen)
#define DEFINE_DBJOB_PROC(X) void CDBJobQueueThread::_Proc_##X(SOCKET /*clientSocket*/,const TCHAR* pBuffer,const DWORD& dwLen) 


class CDBJobQueueThread : public CThread
{
public:
	CDBJobQueueThread(void);
	virtual ~CDBJobQueueThread(void);

	bool OnStartup();
	bool OnCleanup();


	CODBC4GameDB* GetGameDB(){ return m_pGameDB; }
	void SetGameDB(CODBC4GameDB* pGameDB){m_pGameDB = pGameDB;}

	DWORD WINAPI ThreadProc(LPVOID lpData);
	static void OnReceived(SOCKET s,const TCHAR* pBuffer,const DWORD& dwSize);
	
	void RegistFunction();

	// AUCTION
	DECLARE_DBJOB_PROC(AUCTION_SD_START);
	DECLARE_DBJOB_PROC(AUCTION_SD_CANCEL);
	DECLARE_DBJOB_PROC(AUCTION_SD_FINISH_SELL);
	DECLARE_DBJOB_PROC(AUCTION_SD_FINISH_CANCEL);

private:
	CODBC4UserDB *m_pUserDB;
	CODBC4GameDB *m_pGameDB;

	static CDBJobQueueThread* m_pInstance;

	CDBJobQueueThread(const CDBJobQueueThread&);					// 복사본 생성 방지
	CDBJobQueueThread& operator=(const CDBJobQueueThread&);			// 대입에 의한 생성 방지

public:

	static CDBJobQueueThread* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CDBJobQueueThread;
		}
		return m_pInstance;
	}

};

#define GetDBJobQueueThread() (CDBJobQueueThread::GetInstance())


extern DWORD WINAPI DBJobQueueThreadProc_(LPVOID lpData);

#define GETVALUE2(X) memcpy(&X,pBuffer,sizeof(X)); pBuffer+=sizeof(X)
#define GETDATA2(X,LEN) memcpy(X,pBuffer,LEN); pBuffer+=LEN
