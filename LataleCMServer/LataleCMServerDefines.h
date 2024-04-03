// LataleToolServerDefines.h

#pragma once

class CSessionContext;
class CIOCPThread2;
class CServerMainThread;

typedef void (*LPPACKET_PROC)(CServerMainThread* pThis,CSessionContext* pSessionContext,const TCHAR* pBuffer,const DWORD& dwLen);

#define REGISTER_PACKET_PROC(X) g_ProcMgr.Register(##X,*&(_Proc_##X))

#define EXTERN_PACKET_PROC(X) extern void _Proc_##X(CServerMainThread* pThis,CSessionContext* pSessionContext,const TCHAR* pBuffer,const DWORD& dwLen)

#define DECLARE_PACKET_PROC(X) void Proc_##X(CSessionContext* pSessionContext,const TCHAR* pBuffer,const DWORD& dwLen)


#ifdef _DEBUG
#define DEFINE_PACKET_PROC(X) \
	void _Proc_##X(CServerMainThread* pThis,CSessionContext* pSessionContext,const TCHAR* pBuffer,const DWORD& dwLen) \
{pThis->Proc_##X(pSessionContext,pBuffer,dwLen);} \
	void CServerMainThread::Proc_##X(CSessionContext* pSessionContext,const TCHAR* pBuffer,const DWORD& dwLen) { \
	CFunctionDebugger funcDebugger(#X); 
#else
#define DEFINE_PACKET_PROC(X) \
	void _Proc_##X(CServerMainThread* pThis,CSessionContext* pSessionContext,const TCHAR* pBuffer,const DWORD& dwLen) \
{pThis->Proc_##X(pSessionContext,pBuffer,dwLen);} \
	void CServerMainThread::Proc_##X(CSessionContext* pSessionContext,const TCHAR* pBuffer,const DWORD& dwLen) { 
#endif

#define DEFINE_PACKET_END()		}		


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// GET DATA

#define DECLARE_VAR(TYPE,VAR,LEN) TYPE VAR[LEN+1]; memset(VAR,0,sizeof(VAR))

#define GETVALUE(X) memcpy(&X,pBuffer,sizeof(X)); pBuffer+=sizeof(X)
#define GETDATA(X,LEN) memcpy(X,pBuffer,LEN); pBuffer+=LEN

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// DISTANCE

#define GETDISTANCE2(x1,y1,x2,y2) ((x2-x1)*(x2-x1)+(y2-y1)*(y2-y1))
#define GETDISTANCE(x1,y1,x2,y2) (sqrt((double)GETDISTANCE2(x1,y1,x2,y2)))
