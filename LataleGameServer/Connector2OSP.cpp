// Connector2OSP.cpp


#include "StdAfx.h"
#include "Connector2OSP.h"

#include "../OSPAPI/OSPAPI.h"
#include "../OSPAPI/OSPPacket.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern WORLD_ID g_WorldID;

CConnector2OSP::CConnector2OSP(void) : m_uiNextSequenceID(0),m_bAuthenticated(false)
{
}

CConnector2OSP::~CConnector2OSP(void)
{
}

bool CConnector2OSP::OnConnect(int iError)
{
	if(!CConnectorEx::OnConnect(iError)) 
	{
		return false;
	}

	m_bAuthenticated = false; 
	m_uiNextSequenceID = 0;

	return true;
}

bool CConnector2OSP::OnReceive(int iError)
{
	if(!CConnectorEx::OnReceive(iError))
	{
		return false;
	}
	return true;
}

bool CConnector2OSP::OnWritable(int iError)
{
	if(!CConnectorEx::OnWritable(iError))
	{
		return false;
	}

	if(!m_bAuthenticated)
	{
		CMD_G2O_AUTHENTICATION(OSP_GAMESERCIVEID_LATALE,"PV2.1");
	}

	return true;
}

bool CConnector2OSP::OnClose(int iError)
{
	m_bAuthenticated = false;
	m_uiNextSequenceID = 0;

	if(!CConnectorEx::OnClose(iError))
	{
		return false;
	}

	return true;
}

// 게임 서비스에 대한 프로토콜 인증 절차 수행
bool CConnector2OSP::CMD_G2O_AUTHENTICATION(TCHAR* pszGameServiceID, TCHAR* pszProtocolVersion)
{
	COSPPacket ospPacket;
	ospPacket.SetCommand(G20_AUTHENTICATION);
	ospPacket.PushBack(pszGameServiceID);
	ospPacket.PushBack(pszProtocolVersion);
	ospPacket.Finalize();

	bool bOK = SendBufferEx(ospPacket.GetBuffer(),ospPacket.GetLength());
	if(!bOK)
	{
		DebugPrint("%s(%s,%d) ErrCode=[%ld]\n",__FILE__,__FUNCTION__,__LINE__,::WSAGetLastError());
	}

	return true;
}

//bool CConnector2OSP::CMD_G2O_GAME_LOGIN(TCHAR* pszIP,TCHAR* pszID,TCHAR* pszPW,UINT uiSequenceID)
//{
//	if(!IsAuthenticated())
//		return false;
//
//	if(pszIP[0] == '\0' || pszID[0] == '\0'|| pszPW[0] == '\0')
//	{
//		return false;
//	}
//
//	COSPPacket ospPacket;
//	ospPacket.SetCommand(G2O_GAME_LOGIN);
//	ospPacket.PushBack(uiSequenceID);
//	ospPacket.PushBack(pszIP);
//	ospPacket.PushBack(pszID);
//	ospPacket.PushBack(pszPW);
//	ospPacket.Finalize();
//
//	bool bOK = SendBufferEx(ospPacket.GetBuffer(),ospPacket.GetLength());
//	if(!bOK)
//	{
//		DebugPrint("%s(%s,%d) ErrCode=[%ld]\n",__FILE__,__FUNCTION__,__LINE__,::WSAGetLastError());
//		return false;
//	}
//
//	return true;
//}
//
//bool CConnector2OSP::CMD_G2O_GAME_LOGOUT(TCHAR* pszID,TCHAR* pszPCRoomID)
//{
//	if(!IsAuthenticated())
//		return false;
//
//	COSPPacket ospPacket;
//	ospPacket.SetCommand(G2O_GAME_LOGOUT);
//	ospPacket.PushBack(GetNextSequenceID());
//	ospPacket.PushBack(pszID);
//	ospPacket.PushBack(pszPCRoomID);
//	ospPacket.Finalize();
//
//	bool bOK = SendBufferEx(ospPacket.GetBuffer(),ospPacket.GetLength());
//	if(!bOK)
//	{
//		DebugPrint("%s(%s,%d) ErrCode=[%ld]\n",__FILE__,__FUNCTION__,__LINE__,::WSAGetLastError());
//		return false;
//	}
//	return true;
//}

bool CConnector2OSP::CMD_G2O_GET_MONEY(TCHAR* pszID,UINT uiSequenceID,TCHAR* pszReservedFields)
{
	if(!IsAuthenticated())
		return false;

	COSPPacket ospPacket;
	ospPacket.SetCommand(G2O_GET_MONEY);
	ospPacket.PushBack(uiSequenceID);
	ospPacket.PushBack(pszID);

	if(pszReservedFields)
	{
		ospPacket.PushBack_Raw(pszReservedFields);
	}
	else
	{
		ospPacket.PushBack_Raw("-");
	}

	ospPacket.Finalize();

	bool bOK = SendBufferEx(ospPacket.GetBuffer(),ospPacket.GetLength());
	if(!bOK)
	{
		DebugPrint("%s(%s,%d) ErrCode=[%ld]\n",__FILE__,__FUNCTION__,__LINE__,::WSAGetLastError());
		return false;
	}
	return true;
}

// pszID : encoding된 ID
// pszReservedFields : encoding 된 ReservedFields
//
bool CConnector2OSP::CMD_G2O_USE_MONEY_v21(TCHAR* pszID,UINT uiSequenceID,UINT uiOz,UINT uiMilage,TCHAR* pszReservedFields)
{
	if(!IsAuthenticated())
		return false;

	TCHAR* pszTemp = NULL;
	UINT uiGetServiceMile = 0;			// 유료 서비스를 이용해서 얻어지는 마일리지

	COSPPacket ospPacket;
	ospPacket.SetCommand(G2O_USE_MONEY);
	ospPacket.PushBack(uiSequenceID);
	ospPacket.PushBack(pszID);
	ospPacket.PushBack(uiOz);
	ospPacket.PushBack(uiMilage);
	ospPacket.PushBack(uiGetServiceMile);
	ospPacket.PushBack_Raw(pszReservedFields);
	ospPacket.Finalize();

//#ifdef _DEBUG
	DebugPrint("CMD_G2O_USE_MONEY_v21=[%s]\n",ospPacket.GetBuffer());
//#endif	

	bool bOK = SendBufferEx(ospPacket.GetBuffer(),ospPacket.GetLength());
	if(!bOK)
	{
		DebugPrint("%s(%s,%d) ErrCode=[%ld]\n",__FILE__,__FUNCTION__,__LINE__,::WSAGetLastError());
		return false;
	}
	return true;
}

bool CConnector2OSP::ReservedFields_Start(TCHAR* pszReservedFields,int iWorldID,TCHAR* pszRID,TCHAR* pszCharName,TCHAR* pszDesc)
{
	if(!ReservedFields_Add(pszReservedFields,"SID=",iWorldID)) return false;
	if(!ReservedFields_Add(pszReservedFields,":RID=",pszRID)) return false;
	if(!ReservedFields_Add(pszReservedFields,":CName=",pszCharName)) return false;
	if(!ReservedFields_Add(pszReservedFields,":UDesc=",pszDesc)) return false;

	return true;
}


bool CConnector2OSP::ReservedFields_Add(TCHAR* pszReservedFields,TCHAR* pszKey,TCHAR* pszValue)
{
	if(pszKey == NULL)
	{
		assert(false && "pszKey == NULL");
		return false;
	}

	_tcscat(pszReservedFields,pszKey);			// SID= 형식

	if(pszValue[0] == NULL)
	{
		_tcscat(pszReservedFields,"-");
	}
	else
	{
		//TCHAR szTemp[MAX_PATH] = {0,};
		//COSPPacket ospPacket;
		_tcscat(pszReservedFields,m_ospEncodingOnly.EncodeToActozString(pszValue));
	}
	return true;
}

bool CConnector2OSP::ReservedFields_Add(TCHAR* pszReservedFields,TCHAR* pszKey,int iValue)
{
	if(pszKey == NULL)
	{
		assert(false && "pszKey == NULL");
		return false;
	}

	_tcscat(pszReservedFields,pszKey);			// SID= 형식

	TCHAR szTemp[MAX_PATH] = {0,};
	_itot(iValue,szTemp,10);
	_tcscat(pszReservedFields,szTemp);

	return true;
}

bool CConnector2OSP::ReservedFields_Add(TCHAR* pszReservedFields,TCHAR* pszKey,__int64 iValue)
{
	if(pszKey == NULL)
	{
		assert(false && "pszKey == NULL");
		return false;
	}

	_tcscat(pszReservedFields,pszKey);			// SID= 형식

	TCHAR szTemp[MAX_PATH] = {0,};
	_i64tot(iValue,szTemp,10);
	_tcscat(pszReservedFields,szTemp);

	return true;
}

void CConnector2OSP::ReservedFields_Add_ValueOnly(TCHAR* pszReservedFields,TCHAR* pszValue)
{
	if(pszValue == NULL)
	{
		return ;
	}
	_tcscat(pszReservedFields,m_ospEncodingOnly.EncodeToActozString(pszValue));
}

void CConnector2OSP::ReservedFields_Add_ValueOnly(TCHAR* pszReservedFields,int iValue)
{
	TCHAR szTemp[MAX_PATH] = {0,};
	_itot(iValue,szTemp,10);
	_tcscat(pszReservedFields,szTemp);
}

void CConnector2OSP::ReservedFields_Add_ValueOnly(TCHAR* pszReservedFields,__int64 iValue)
{
	TCHAR szTemp[MAX_PATH] = {0,};
	_i64tot(iValue,szTemp,10);
	_tcscat(pszReservedFields,szTemp);
}

bool CConnector2OSP::CMD_G2O_USE_COUPON_v21(TCHAR* pszID,UINT uiSequenceID,TCHAR* pszCouponCode,TCHAR* pszReservedFields)
{
	if(!IsAuthenticated())
		return false;

	COSPPacket ospPacket;
	ospPacket.SetCommand(G2O_USE_COUPON);
	ospPacket.PushBack(uiSequenceID);
	ospPacket.PushBack(pszID);
	ospPacket.PushBack(pszCouponCode);	
	ospPacket.PushBack_Raw(pszReservedFields);			
	ospPacket.Finalize();

	bool bOK = SendBufferEx(ospPacket.GetBuffer(),ospPacket.GetLength());
	if(!bOK)
	{
		DebugPrint("%s(%s,%d) ErrCode=[%ld]\n",__FILE__,__FUNCTION__,__LINE__,::WSAGetLastError());
		return false;
	}
	return true;
}

bool CConnector2OSP::CMD_G2O_SET_MILE_v21(TCHAR* pszID,UINT uiSequenceID,UINT uiGetMile,TCHAR* pszReservedFields,TCHAR* pszSetType)
{
	if(!IsAuthenticated())
		return false;

	COSPPacket ospPacket;
	ospPacket.SetCommand(G2O_SET_MILE);
	ospPacket.PushBack(uiSequenceID);
	ospPacket.PushBack(pszID);
	ospPacket.PushBack(pszSetType);	
	ospPacket.PushBack(uiGetMile);
	ospPacket.PushBack_Raw(pszReservedFields);				
	ospPacket.Finalize();

	bool bOK = SendBufferEx(ospPacket.GetBuffer(),ospPacket.GetLength());
	if(!bOK)
	{
		DebugPrint("%s(%s,%d) ErrCode=[%ld]\n",__FILE__,__FUNCTION__,__LINE__,::WSAGetLastError());
		return false;
	}
	return true;
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// 20080318 mijin
// 1.직거래, 2:경매등록, 3:캐쉬(마일리지)로 즉시구매, 4:아이템(ely)으로 즉시구매, 5:경매입찰, 6;경매낙찰, 9:경매취소
// 
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool CConnector2OSP::CMD_G2O_USE_TRADE(UINT uiSequenceID, OSP_TRADE eOSPTrade, TCHAR* pszID, UINT uiOz, UINT uiMilage, UINT uiFee, UINT uiPeriod, TCHAR* pszReservedFields)
{
	if(!IsAuthenticated())
		return false;

	COSPPacket ospPacket;
	ospPacket.SetCommand(G2O_USE_TRADE);
	ospPacket.PushBack(uiSequenceID);
	ospPacket.PushBack(eOSPTrade);
	ospPacket.PushBack(pszID);
	ospPacket.PushBack(uiOz);
	ospPacket.PushBack(uiMilage);
	ospPacket.PushBack(uiFee);
	ospPacket.PushBack(uiPeriod);
	ospPacket.PushBack_Raw(pszReservedFields);
	ospPacket.Finalize();

//#ifdef _DEBUG
	DebugPrint("CMD_G2O_USE_TRADE=[%d, %s]\n",ospPacket.GetLength(), ospPacket.GetBuffer());
//#endif	

	bool bOK = SendBufferEx(ospPacket.GetBuffer(),ospPacket.GetLength());
	if(!bOK)
	{
		DebugPrint("%s(%s,%d) ErrCode=[%ld]\n",__FILE__,__FUNCTION__,__LINE__,::WSAGetLastError());
		return false;
	}
	return true;
}
