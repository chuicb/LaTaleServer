// DBJobQueueThread.h

#pragma once

#include "PacketID.h"
#include "Thread.h"
#include "ODBCAuthDB.h"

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

	DWORD WINAPI ThreadProc(LPVOID lpData);
	static void OnReceived(SOCKET s,const TCHAR* pBuffer,const DWORD& dwSize);

	DECLARE_DBJOB_PROC(AUTH_SD_LOGIN2);
	DECLARE_DBJOB_PROC(AUTH_SD_LOGOUT);

private:

	CODBCAuthDB	m_dbAuth;
	CODBCAuthDB	m_dbBilling;

	CODBCAuthDB* GetAuthDB() {return &m_dbAuth;}
	CODBCAuthDB* GetBillingDB() {return &m_dbBilling;}

private:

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
