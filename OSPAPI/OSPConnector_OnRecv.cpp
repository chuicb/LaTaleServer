// OSPConnector_OnRecv.cpp

#include "StdAfx.h"
#include <stdlib.h>

#include "OSPAPI.h"
#include "Connector.h"
#include "OSPConnector.h"

#include "OSPPacket.h"

#include "PacketID4GM.h"
#include "CPacketComposer.h"

#include "../Common/ServerLog.h"
#include "LogManager2.h"

extern const TCHAR* g_pszHeader;
extern const TCHAR* g_pszTerminator;
extern const TCHAR* g_pszSeparator;

int COSPConnector::OnReceivedPacket(BYTE* pszBuf,int nReceived,LPVOID /*pThis*/)
{
	TCHAR szBuf[MAX_PACKET_SIZE+1] = {0,};

	int nLen = min(nReceived,sizeof(szBuf));
	memcpy(&szBuf,pszBuf,nLen);

#ifdef _DEBUG
	DebugPrint("OSP return = [%s]\n",szBuf);
#endif	
	Log_WriteToFile(CLogManager2::LOG_TRACE,"OSP Return : [%d] [%s]\n",nReceived,szBuf);

	if(nReceived < 1 || pszBuf[0] == '\0')
		return 0;

	// 수신 패킷 검증 : <Header> <FieldCounts> <Protocol#> <...> <Terminator>
	TCHAR szStringList[MAX_COMMAND_PARAM][LEN_COMMAND];
	int nProcessedBytes = 0;
	int nRemainedBytes = nReceived;
	COSPPacket ospPacket;
	TCHAR* pszPacket = szBuf;

	memset(szStringList,0,sizeof(szStringList));

	while(pszPacket[0] != '\0' && ospPacket.ParseStringEx(pszPacket,nReceived,szStringList,MAX_COMMAND_PARAM,nProcessedBytes))
	{
		nRemainedBytes -= nProcessedBytes;
		if(nRemainedBytes < 0)									// 패킷 길이를 초과
			break;
		
		pszPacket += nProcessedBytes;

		//1. Header 체크
		if(_tcscmp(g_pszHeader,szStringList[0]) != 0)			// <Header>
		{
			assert(false && "OSP::<Header> != '*'");
			SC_ERROR("[OSP return] Invalid Packet Header");
			break;								// 해당 패킷 파시
		}

		//2. FieldCount 값 체크
		int index = 1;
		int nField = _ttoi(szStringList[index++]);				// <FieldCounts>
		if(nField < 3)
		{
			assert(false && "OSP::<FieldCounts> < 3 : Invalid Parameters");
			SC_ERROR("[OSP return] Invalid Packet Parameters");
			break;								// 해당 패킷 파시
		}

		//3. Protocol Value 확인
		//szStringList[index++];
		if( _tcscmp(g_pszOSPCommandID_V21[O2G_AUTNENTICATION],szStringList[index++]) == 0) 
		{
			if('O' == szStringList[index++][0])
				GetOSPConnector()->SetAuthenicated(true);
			else 
				GetOSPConnector()->SetAuthenicated(false);
		}
		else 
		{
			UINT8 lenPacket = (UINT8)min(nProcessedBytes,LEN_COMMAND);

			CPacketComposer packet(O2G_OSP_PACKET);
			packet << lenPacket;
			packet.PushBack(szBuf,(UINT16)nReceived);

			if(!GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength()))
			{
				// 패킷 메세지 큐에 추가 오류

				// 해당 original 패킷 송신자에게 오류 메세지 전송 필요
			}
		}

		memset(szStringList,0,sizeof(szStringList));
	}

	return nReceived - nRemainedBytes;			// totally processedBytes;
}