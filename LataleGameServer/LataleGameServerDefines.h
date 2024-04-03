// LataleGameServerDefines.h

#pragma once

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// PACKET HANDLER

class CLataleGameLogicThread;

typedef void (*LPPACKET_PROC)(LPVOID pThis,CSessionContext* pSessionContext,CPacketMsg* pPacketMsg);

#define REGISTER_PACKET_PROC(X) g_ProcMgr.Register(##X,(LPPACKET_PROC)CLataleGameLogicThread::Proc_##X)
#define DECLARE_PACKET_PROC(X) static void Proc_##X(LPVOID pThis,CSessionContext* pSessionContext,CPacketMsg* pPacketMsg)

#ifdef _DEBUG
	#define DEFINE_PACKET_PROC(X) \
		void CLataleGameLogicThread::Proc_##X(LPVOID pThis,CSessionContext* pSessionContext,CPacketMsg* pPacketMsg) { \
			CFunctionDebugger funcDebugger(#X); \
			UNREFERENCED_PARAMETER(pThis); \
			UNREFERENCED_PARAMETER(pSessionContext); \
			UNREFERENCED_PARAMETER(pPacketMsg); \
			DebugPrint("PacketID=[%s(%d)] : Len=[%d]\n",#X,pPacketMsg->GetPacketID(),pPacketMsg->GetLength());
#else
	#define DEFINE_PACKET_PROC(X) \
		void CLataleGameLogicThread::Proc_##X(LPVOID pThis,CSessionContext* pSessionContext,CPacketMsg* pPacketMsg) { \
		UNREFERENCED_PARAMETER(pThis); \
		UNREFERENCED_PARAMETER(pSessionContext); \
		UNREFERENCED_PARAMETER(pPacketMsg); 
#endif

#ifdef _DEBUG
	#define DEFINE_PACKET_PROC2(X,pPC) \
		void CLataleGameLogicThread::Proc_##X(LPVOID pThis,CSessionContext* pSessionContext,CPacketMsg* pPacketMsg) { \
			CFunctionDebugger funcDebugger(#X); \
			UNREFERENCED_PARAMETER(pThis); \
			UNREFERENCED_PARAMETER(pPacketMsg); \
			DebugPrint("PacketID=[%s(%d)] : Len=[%d]\n",#X,pPacketMsg->GetPacketID(),pPacketMsg->GetLength()); \
			if(pSessionContext == NULL) return; \
			CPC* pPC = NULL; \
			GETPC_ERROR_RETURN(pPC,#X);
#else
	#define DEFINE_PACKET_PROC2(X,pPC) \
		void CLataleGameLogicThread::Proc_##X(LPVOID pThis,CSessionContext* pSessionContext,CPacketMsg* pPacketMsg) { \
			UNREFERENCED_PARAMETER(pThis); \
			UNREFERENCED_PARAMETER(pPacketMsg); \
			if(pSessionContext == NULL) return; \
			CPC* pPC = NULL; \
			GETPC_ERROR_RETURN(pPC,#X);
#endif

#define REGISTER_RSPACKET_PROC(X) g_ProcMgr.Register(##X,(LPPACKET_PROC)Proc_##X)

#ifdef _DEBUG
	#define DEFINE_PACKET_PROC3(X) \
		void Proc_##X(LPVOID pThis, CSessionContext* pSessionContext,CPacketMsg* pPacketMsg){ \
			CFunctionDebugger funcDebugger(#X); \
			DebugPrint("PacketID=[%s(%d)] : Len=[%d]\n",#X,pPacketMsg->GetPacketID(),pPacketMsg->GetLength()); \
			UNREFERENCED_PARAMETER(pThis); \
			UNREFERENCED_PARAMETER(pSessionContext); 
#else
	#define DEFINE_PACKET_PROC3(X) \
		void Proc_##X(LPVOID pThis, CSessionContext* pSessionContext,CPacketMsg* pPacketMsg) { \
			UNREFERENCED_PARAMETER(pThis); \
			UNREFERENCED_PARAMETER(pSessionContext); 
#endif
#define DEFINE_PACKET_END()		}

#define GETPC() ((CPC*)(pSessionContext->GetUserData()))
#define SETPC(X) if(X){pSessionContext->SetUserData(X); X->SetSocketContext(pSessionContext);}

#define GETPC_ERROR_RETURN(X,MSG) X = GETPC(); if(NULL == X) {SC_ERROR2( MSG,"::GETPC() == NULL\n");return;}

#define SENDPACKET_GS(X,Y)				SENDPACKET_3(pSessionContext,X,Y)
#define SENDPACKET2(pPC,X)				SENDPACKET_3(pPC->GetSocketContext(),X.GetBuffer(),X.GetLength())

#ifdef _DEBUG
	#define GETVALUE(X) if(!pPacketMsg->GetValue((LPVOID)&X,sizeof(X))){ \
		assert(false && "NO more Parameters!!!"); return; }
	#define GETDATA(X,LEN) if(!pPacketMsg->GetValue((LPVOID)X,LEN)){ \
		assert(false && "NO more Parameters!!!"); return; }
#else
	#define GETVALUE(X) if(!pPacketMsg->GetValue((LPVOID)&X,sizeof(X))){ \
		assert(false && "NO more Parameters!!!"); \
		SC_ERROR("NO more Parameters!!!\n"); return; }
	#define GETDATA(X,LEN) if(!pPacketMsg->GetValue((LPVOID)X,LEN)){ \
		assert(false && "NO more Parameters!!!"); \
		SC_ERROR("NO more Parameters!!!\n"); return; }
#endif

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// DISTANCE

#define DISTANCE_WHEN_NPC_TRADE			2000
#define DISTANCE_WHEN_LOOTINGBAG		50
#define DISTANCE2_WHEN_NPC_TRADE		8000000
#define DISTANCE2_WHEN_LOOTINGBAG		2500


#define GETDISTANCE2(x1,y1,x2,y2) ((x2-x1)*(x2-x1)+(y2-y1)*(y2-y1))
#define GETDISTANCE(x1,y1,x2,y2) (sqrt((double)GETDISTANCE2(x1,y1,x2,y2)))

#include <float.h>			// for FLT_EPSILON
struct PrecesionComapreFloat : public binary_function<float,float,bool>
{
	bool operator()(float fData1,float fData2) const
	{
		return (abs(fData1-fData2)<=FLT_EPSILON)?true:false;
	}
};
