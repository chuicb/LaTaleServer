// Connector2OSP.h

#pragma once

#include "ConnectorEx.h"

#include "../ospapi/OSPAPI.h"
#include "../ospapi/OSPPacket.h"

class CConnector2OSP : public CConnectorEx
{
public:
	CConnector2OSP(void);
	virtual ~CConnector2OSP(void);

	virtual bool OnConnect(int iError);
	virtual bool OnReceive(int iError);
	virtual bool OnWritable(int iError);
	virtual bool OnClose(int iError);


	UINT GetNextSequenceID(){return ::InterlockedIncrement(reinterpret_cast<volatile LONG*>(&m_uiNextSequenceID));}

	bool CMD_G2O_AUTHENTICATION(TCHAR* pszGameServiceID, TCHAR* pszProtocolVersion);
	//bool CMD_G2O_GAME_LOGIN(TCHAR* pszIP,TCHAR* pszID,TCHAR* pszPW,UINT uiSequenceID);
	//bool CMD_G2O_GAME_LOGOUT(TCHAR* pszID,TCHAR* pszPCRoomID);

	bool CMD_G2O_GET_MONEY(TCHAR* pszID,UINT uiSequenceID,TCHAR* pszReservedFields);
	
	/*
		SID : Server ID
		RID : Receiver CharName
		CName : CharName
		UDesc : Description
		DCnt : Count
		IList ::=<ItemID>;<ItemName>;<Count>
		
		// for SHANDA
		DID : Digit ID

		// for BuddyBuddy
		Sex : Gender (0,1)
		Birth : YYYYMMDD
		UIP : ip address
	*/
	bool CMD_G2O_USE_MONEY_v21(TCHAR* pszID,UINT uiSequenceID,UINT uiOz,UINT uiMilage,TCHAR* pszReservedFields);

	bool ReservedFields_Start(TCHAR* pszReservedFields,int iWorldID,TCHAR* pszRID,TCHAR* pszCharName,TCHAR* pszDesc);
	bool ReservedFields_Add(TCHAR* pszReservedFields,TCHAR* pszKey,TCHAR* pszValue);
	bool ReservedFields_Add(TCHAR* pszReservedFields,TCHAR* pszKey,int iValue);
	bool ReservedFields_Add(TCHAR* pszReservedFields,TCHAR* pszKey,__int64 iValue);
	void ReservedFields_Add_ValueOnly(TCHAR* pszReservedFields,TCHAR* pszValue);
	void ReservedFields_Add_ValueOnly(TCHAR* pszReservedFields,int iValue);
	void ReservedFields_Add_ValueOnly(TCHAR* pszReservedFields,__int64 iValue);

	//bool CMD_G2O_USE_COUPON_v21(TCHAR* pszID,UINT uiSequenceID,TCHAR* pszCouponCode,TCHAR* pszCharName);
	//bool CMD_G2O_SET_MILE_v21(TCHAR* pszID,UINT uiSequenceID,UINT uiGetMile,TCHAR* pszCharName,TCHAR* pszSetType = "R");		// "E"vent or "R"efund

	bool CMD_G2O_USE_COUPON_v21(TCHAR* pszID,UINT uiSequenceID,TCHAR* pszCouponCode,TCHAR* pszReservedFields);
	bool CMD_G2O_SET_MILE_v21(TCHAR* pszID,UINT uiSequenceID,UINT uiGetMile,TCHAR* pszReservedFields,TCHAR* pszSetType = "R");		// "E"vent or "R"efund

	//20080318 mijin 거래,경매 관련 
	bool CMD_G2O_USE_TRADE(UINT uiSequenceID, OSP_TRADE eOSPTrade, TCHAR* pszID, UINT uiOz, UINT uiMilage, UINT uiFee, UINT uiPeriod, TCHAR* pszReservedFields);

	bool IsAuthenticated() {return m_bAuthenticated;}
	void SetAuthenicated(bool bValue){m_bAuthenticated = bValue;}

private:

	bool m_bAuthenticated;
	UINT m_uiNextSequenceID;

	COSPPacket m_ospEncodingOnly;

};
