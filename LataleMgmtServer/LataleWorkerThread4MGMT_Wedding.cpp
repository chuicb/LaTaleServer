// // LataleWorkerThread4MGMT_proc.cpp

#include "stdafx.h"
#include "ServerMainThread.h"
#include "FunctionDebugger.h"
#include "ServerManager.h"

#include "CPacketComposer.h"
#include "SessionManager2.h"
#include "WeddingManager.h"

extern WORLD_ID	g_WorldID;

#ifdef _AS_SUPPORTED
	#include "ConnectorMS2AS.h"	
	extern CConnectorMS2AS g_ConnectorMS2AS;
#endif

#ifdef __ADD_WEDDING

DEFINE_PACKET_PROC(WEDDING_GM_INITIAL)
{
	CWedding*		pWedding		= NULL;
	STL_WeddingList	&lstWedding		= GetWeddingMgr()->GetList();
	UINT8			n				= 0;
	t_WeddingInfo	info[64]		= {0};

	for(STL_WeddingList_i it = lstWedding.begin(); it != lstWedding.end(); ++it)
	{
		pWedding	= (*it).second;
		if (pWedding == NULL)
			continue;

		info[n].uiWeddingID			= pWedding->m_uiWeddingID;
		info[n].uiCharID1			= pWedding->m_uiCharID1;
		info[n].uiCharID2			= pWedding->m_uiCharID2;
		info[n].uiCertificateCode	= pWedding->m_uiCertificateCode;
		info[n].tWeddingTime		= pWedding->m_tWeddingTime;
		info[n].tMarriageTime		= pWedding->m_tMarriageTime;
		++n;

		if (n >= 64)
		{
			CPacketComposer packet(WEDDING_MG_ADD);
			packet	<< n;
			packet.PushBack(info, sizeof(info[0]) * n);

			SENDPACKET_PLAINTEXT(packet);

			n	= 0;
		}
	}
	if (n > 0)
	{
		CPacketComposer packet(WEDDING_MG_ADD);
		packet	<< n;
		packet.PushBack(info, sizeof(info[0]) * n);

		SENDPACKET_PLAINTEXT(packet);

		n	= 0;
	}
}
DEFINE_PACKET_END()
#endif


#include "../LataleGameLogic/TeamManager.h"

#include "PCMain.h"

DEFINE_PACKET_PROC(WEDDING_GM_REQUEST)
{
	char				szActCharName[LEN_NAME+1];		// 요청자캐릭터명
	char				szRcvCharName[LEN_NAME+1];		// 대상자캐릭터명
	INT32				iActCharID;						// 요청자캐릭터DB키
	UINT16				wActServerID;					// 요청자서버아이디
	INSTANCE_ID			ActPCIID;						// 요청자인스턴스아이디
	UINT8				ActGender;						// 요청자성별

	GETDATA(szActCharName, LEN_NAME+1);
	GETDATA(szRcvCharName, LEN_NAME+1);
	GETVALUE(iActCharID);
	GETVALUE(wActServerID);
	GETVALUE(ActPCIID);
	GETVALUE(ActGender);

	CPCMain::Proc_WEDDING_GM_REQUEST(pSessionContext, szActCharName, szRcvCharName, iActCharID, wActServerID, ActPCIID, ActGender);
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(WEDDING_GM_REQUEST_RECV)
{
	UINT16				wActServerID;					// 요청자서버아이디
	INSTANCE_ID			ActPCIID;						// 요청자인스턴스아이디
	char				szRcvCharName[LEN_NAME+1];		// 대상자캐릭터명
	GLOBAL_STRING_ID	ErrorID;						// 에러아이디

	GETVALUE(wActServerID);
	GETVALUE(ActPCIID);
	GETDATA(szRcvCharName, LEN_NAME+1);
	GETVALUE(ErrorID);

	CPCMain::Proc_WEDDING_GM_REQUEST_RECV(pSessionContext, wActServerID, ActPCIID, szRcvCharName, ErrorID);
}
DEFINE_PACKET_END()



DEFINE_PACKET_PROC(WEDDING_GM_RESPONSE)
{
	char				szActCharName[LEN_NAME+1];		// 요청자캐릭터명
	char				szRcvCharName[LEN_NAME+1];		// 대상자캐릭터명
	INT32				iRcvCharID;						// 요청자캐릭터DB키
	UINT16				wRcvServerID;					// 요청자서버아이디
	INSTANCE_ID			RcvPCIID;						// 요청자인스턴스아이디
	UINT8				iAccept;

	GETDATA(szActCharName, LEN_NAME+1);
	GETDATA(szRcvCharName, LEN_NAME+1);
	GETVALUE(iRcvCharID);
	GETVALUE(wRcvServerID);
	GETVALUE(RcvPCIID);
	GETVALUE(iAccept);

	CPCMain::Proc_WEDDING_GM_RESPONSE(pSessionContext, szActCharName, szRcvCharName, iRcvCharID, wRcvServerID, RcvPCIID, iAccept);
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(WEDDING_GM_RESPONSE_RECV)
{
	char				szRcvCharName[LEN_NAME+1];		// 대상자캐릭터명
	char				szActCharName[LEN_NAME+1];		// 요청자캐릭터명
	INT32				iActCharID;						// 요청자자캐릭터DB키
	UINT16				wActServerID;					// 요청자서버아이디
	INSTANCE_ID			ActPCIID;						// 요청자인스턴스아이디
	GLOBAL_STRING_ID	ErrorID;						// 에러아이디
	UINT64				iWeddingID;						// WeddingID


	GETDATA(szRcvCharName, LEN_NAME+1);
	GETDATA(szActCharName, LEN_NAME+1);
	GETVALUE(iActCharID);
	GETVALUE(wActServerID);
	GETVALUE(ActPCIID);
	GETVALUE(ErrorID);
	GETVALUE(iWeddingID);

	CPCMain::Proc_WEDDING_GM_RESPONSE_RECV(pSessionContext, szRcvCharName, szActCharName, iActCharID, wActServerID, ActPCIID, ErrorID, iWeddingID);
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(WEDDING_GM_UPDATEMEMBER)
{
	INSTANCE_ID			PCIID;
	CHARID				PartCharID;

	GETVALUE(PCIID);
	GETVALUE(PartCharID);

	CPCMain::Proc_WEDDING_GM_UPDATEMEMBER(pSessionContext, PCIID, PartCharID);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(WEDDING_GM_PARTING)
{
	CHARID			ActCharID;
	CHARID			PartCharID;
	TIMESTAMP_STRUCT partingTime;

	GETVALUE(ActCharID);
	GETVALUE(PartCharID);
	GETDATA(&partingTime, sizeof(TIMESTAMP_STRUCT));

	CPCMain::Proc_WEDDING_GM_PARTING(pSessionContext, ActCharID, PartCharID, partingTime);
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(WEDDING_GM_PARTLOGIN)
{
	CHARID			ActCharID;
	CHARID			PartCharID;

	GETVALUE(ActCharID);
	GETVALUE(PartCharID);

	CPCMain::Proc_WEDDING_GM_PARTLOGIN(pSessionContext, ActCharID, PartCharID);
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(WEDDING_GM_UPDATE_LPM)
{
	CHARID			ActCharID;
	CHARID			PartCharID;
	UINT8			iLv;
	int				iLPM;

	GETVALUE(ActCharID);
	GETVALUE(PartCharID);
	GETVALUE(iLv);
	GETVALUE(iLPM);

	CPCMain::Proc_WEDDING_GM_UPDATE_LPM(pSessionContext, ActCharID, PartCharID, iLv, iLPM);
}
DEFINE_PACKET_END()