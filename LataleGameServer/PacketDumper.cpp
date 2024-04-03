// PacketDumper.cpp

#include "stdafx.h"

#include "PacketHeader.h"

#ifdef DECLARE_VAR
#undef DECLARE_VAR
#endif
#ifdef GETVALUE
#undef GETVALUE
#endif

#ifdef GETDATA
#undef GETDATA
#endif

#define DECLARE_VAR(TYPE,VAR,LEN) TYPE VAR[LEN+1]; memset(VAR,0,sizeof(VAR))
#define GETVALUE(X) memcpy(&X,pData,sizeof(X)); pData+=sizeof(X)
#define GETDATA(X,LEN) memcpy(X,pData,LEN); pData+=LEN


void PacketDumper(SOCKET sock, const TCHAR* pBuffer,DWORD dwLen)
{
	UINT32 uiReceiverID = 0;

	LPSOCKET_CONTEXT pSocketContext = GetSessionMgr()->FindBySocketHandle(sock);
	if(pSocketContext)
	{
		uiReceiverID = pSocketContext->uiSessionID;
	}

	TCHAR szBuf[4096];
	CPacketHeader header;
	header.ParsePacketHeader((LPBYTE)pBuffer,dwLen);

	_stprintf(szBuf,"Header=[%d,%d,%d] : ",header.GetKey(),header.GetLen(),header.GetPacketID());

	TCHAR* pstr = szBuf + _tcslen(szBuf);

	unsigned char* pData = (unsigned char*)pBuffer + header.GetHeaderSize();

	int packetID = header.GetPacketID();
	switch(packetID)
	{
	case ACTION_SC_COMMAND:		// 281
		{
			RESULTCODE		resultCode;
			GU_ID			globalID;			// classID(CLASS_ID_AVATAR(PC) | CLASS_ID_MONSTER(MOB)) + instanceID
			unsigned int	commandBuf;
			unsigned int	seqIndex;
			LT_POSITION		pos;

			GETVALUE(resultCode);
			if(resultCode == LT_NO_ERROR)
			{
				GETVALUE(globalID);
				GETVALUE(commandBuf);
				GETVALUE(seqIndex);
				GETDATA(&pos,sizeof(pos));

				CLASS_ID classID;
				INSTANCE_ID instanceID;
				GetLocalID(globalID,classID,instanceID);

				_stprintf(pstr,"ACTION_SC_COMMAND: instanceID=[%d(0x%X)] commandBuf=[%d] seqIndex=[%d] pos=[%f,%f] ==> [%d] sock=[%d]",
					instanceID,classID,commandBuf,seqIndex,pos.fPosX,pos.fPosY,uiReceiverID,sock);

			}
		}
		break;
	case NAV_SC_INSIGHT:		// 300
		{
			GU_ID			globalID;			// classID + instanceID
			CHARACTER_INFO2	charInfo;			// if MOB, MONSTER_INFO. if MAP_EVENT, MAPEVENT_INFO
			LT_POSITION		pos;

			GETVALUE(globalID);
			GETDATA(&charInfo,sizeof(charInfo));
			GETDATA(&pos,sizeof(pos));

			CLASS_ID classID;
			INSTANCE_ID instanceID;
			GetLocalID(globalID,classID,instanceID);

			_stprintf(pstr,"NAV_SC_INSIGHT: instanceID=[%d(0x%X)] userID=[%d] charName=[%s] pos=[%f,%f] ==> [%d] sock=[%d]",instanceID,classID,charInfo.uiUserID,charInfo.BaseInfo.szName
				,pos.fPosX,pos.fPosY,uiReceiverID,sock);
		}
		break;
	case NAV_SC_OUTOFSIGHT:		// 302
		{
			GU_ID			globalID;			// classID + instanceID
			GETVALUE(globalID);

			CLASS_ID classID;
			INSTANCE_ID instanceID;
			GetLocalID(globalID,classID,instanceID);

			_stprintf(pstr,"NAV_SC_OUTOFSIGHT: instanceID=[%d(0x%X)] ==> [%d] sock=[%d]",instanceID,classID,uiReceiverID,sock);
		}
		break;
	case ITEM_SC_FIGURE_INFOS:	// 421
		//break;
	default:
		{
			int nLineFeed = 10;
			int nLen = dwLen - header.GetHeaderSize();
			for(register int i=0;i<nLen;++i)
			{
				_stprintf(pstr,"%02X ",pData[i]);		pstr += 3;
				if(((i+1) % nLineFeed) == 0)
				{
					_tcscpy(pstr," | ");
					++pstr;
				}
			}
		}
		break;
	}

	ErrorLog("%s\n",szBuf);
}

// Using :
//
//// for testing and debugging
//if(dwError == WSAENOTSOCK)
//{
//	//static UINT uiErrorCount = 0;

//	//++uiErrorCount;
//	//if(uiErrorCount < 100)
//	//{
//	//	TCHAR szBuf[100];

//	//	CPacketHeader header;
//	//	header.ParsePacketHeader((LPBYTE)pBuffer,dwLen);
//	//
//	//	_stprintf(szBuf,"WSASend_WSAENOTSOCK(%d)::[%d] sock=[%d] Data=[%d,%d,%d]\n",
//	//				dwError,uiErrorCount,sock,header.GetKey(),header.GetLen(),header.GetPacketID());
//	//	SC_ERROR(szBuf);

//	//	::PacketDumper(sock,pBuffer,dwLen);
//	//}
//	//else if((uiErrorCount % 100) == 0)
//	//{
//	//	//CMyStackWalker sw;
//	//	//sw.ShowCallstack();
//	//	//SC_WSAERROR(WSASend_WSAENOTSOCK);
//	//	
//	//	::PacketDumper(sock,pBuffer,dwLen);
//	//}