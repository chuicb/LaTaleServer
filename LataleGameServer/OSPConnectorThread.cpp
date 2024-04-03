// OSPConnectorThread.cpp

#include "StdAfx.h"
#include "OSPConnectorThread.h"

#include "Connector2OSP.h"
#include "../OSPAPI/OSPAPI.h"
#include "../OSPAPI/OSPPacket.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern CConnector2OSP g_Connector2OSP;

// OSP와의 연동이 끊어졌을 때 연결 재시도 주기
#define RECONNECT_RETRY_PERIOD	3000

#define CASHSHOP_DEFAULT_ERROR_ID		9000001				// 캐시샵 이용중 오류 발생 (일반적인 오류)

// Cashshop
//{
	extern string g_sOSPCashServerIP;
	extern SERVER_PORT g_OSPCashServerPort;
//}

int g_OnReceived_OSP(IO_BUFFER* pIOBuffer,LPVOID pThis);
int Test();

COSPConnectorThread::COSPConnectorThread(void)
{
}

COSPConnectorThread::~COSPConnectorThread(void)
{
}

bool COSPConnectorThread::OnStartup()
{
	SetThreadName(-1,"OSP_C_T");

	Log_WriteToFile(CLogManager2::LOG_START,"COSPConnectorThread::OnStartup(%d)\n",GetThreadID());

	SetThreadPriority(THREAD_PRIORITY_NORMAL);

	if(!g_Connector2OSP.Init())
	{
		Log_WriteToFile(CLogManager2::LOG_START,"g_Connector2OSP.Init() failed\n");
		return false;
	}

	g_Connector2OSP.SetCallbackFunc(g_OnReceived_OSP);

	if(!g_Connector2OSP.Connect((TCHAR*)g_sOSPCashServerIP.c_str(),g_OSPCashServerPort))
	{
		ErrorLog("g_Connector2OSP.Connect(%s,%d) failed.\n",(TCHAR*)g_sOSPCashServerIP.c_str(),g_OSPCashServerPort);
		return false;
	}

	return true;
}

bool COSPConnectorThread::OnCleanup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"COSPConnectorThread::OnCleanup(%d)\n",GetThreadID());

	g_Connector2OSP.Exit();

	return true;
}

DWORD WINAPI OSPConnectorThreadProc_(LPVOID lpData)
{
	COSPConnectorThread* pThis = (COSPConnectorThread*)lpData;
	return pThis->ThreadProc(lpData);
}

#pragma warning (disable : 4127)

DWORD WINAPI COSPConnectorThread::ThreadProc(LPVOID /*lpData*/)
{
	if(OnStartup())
	{
		Sleep(500);

		while(true)
		{
			if(WAIT_OBJECT_0 == ::WaitForSingleObject(m_hStopEvent,1)) break;

			if(g_Connector2OSP.CheckEventEx(10))
			{
				g_Connector2OSP.ProcessRecvQueue(100); 
				g_Connector2OSP.SendFromQueue(100);
			}

			if(!g_Connector2OSP.IsConnected())
			{
				Sleep(RECONNECT_RETRY_PERIOD);

				if(!g_Connector2OSP.Connect((TCHAR*)g_sOSPCashServerIP.c_str(),g_OSPCashServerPort))
				{
					ErrorLog("g_Connector2OSP.Connect(%s,%d) failed.\n",(TCHAR*)g_sOSPCashServerIP.c_str(),g_OSPCashServerPort);
				}
			}

//#ifdef _DEBUG
//			Test();
//
//			Sleep(1000);
//#endif
		}
	}

	OnCleanup();

	return 0L;
}

extern const TCHAR* g_pszHeader;
extern const TCHAR* g_pszTerminator;
extern const TCHAR* g_pszSeparator;

enum {PARAM_HEADER,PARAM_FIELDCOUNTS,PARAM_PROTOCOL_ID,PARAM_1,PARAM_2,PARAM_3,PARAM_4,PARAM_5,PARAM_6,PARAM_7,PARAM_8,PARAM_9,PARAM_10,PARAM_11};

int g_OnReceived_OSP(IO_BUFFER* pIOBuffer,LPVOID pThis)
{
	UNREFERENCED_PARAMETER(pThis);

	int nReceived  = pIOBuffer->dwTransfer;
	TCHAR* szBuf2 = pIOBuffer->szBuffer;

#ifdef _DEBUG
	DebugPrint("len=[%d][%s]\n",nReceived,szBuf2);
#endif

	// OSP(CashShop) 리턴 패킷 로깅용
	//Log_WriteToFile(CLogManager2::LOG_TRACE,"g_OnReceived_OSP : [%d] [%s]\n",nReceived,szBuf2);

	// <Header> <FieldCounts> <ProtocolID> <SequenceNO> <PlayerID> ... <Terminator>
	TCHAR szParamters[MAX_COMMAND_PARAM][LEN_COMMAND];
	int nProcessedBytes = 0;
	int nRemainedBytes = nReceived;

	COSPPacket ospPacket;
	TCHAR* pszPacket = szBuf2;

	memset(szParamters,0,sizeof(szParamters));
	while(pszPacket[0] != '\0' && ospPacket.ParseStringEx(pszPacket,nReceived,szParamters,MAX_COMMAND_PARAM,nProcessedBytes))
	{
		nRemainedBytes -= nProcessedBytes;
		if(nRemainedBytes < 0)									// 패킷 길이를 초과
			break;

		pszPacket += nProcessedBytes;

		//1. Header 체크
		if(_tcscmp(g_pszHeader,szParamters[PARAM_HEADER]) != 0)			// <Header>
		{
			assert(false && "OSP::<Header> != '*'");
			SC_ERROR("[OSP return] Invalid Packet Header");
			break;								// 해당 패킷 파시
		}

		//2. FieldCount 값 체크
		int nField = _ttoi(szParamters[PARAM_FIELDCOUNTS]);				// <FieldCounts>
		if(nField < 3)
		{
			assert(false && "OSP::<FieldCounts> < 3 : Invalid Parameters");
			SC_ERROR("[OSP return] Invalid Packet Parameters");
			break;								// 해당 패킷 파시
		}

		int iProtocolID = _ttoi(szParamters[PARAM_PROTOCOL_ID]);
		UINT32 uiSequenceID = 0;
		TCHAR* pszPlayerID = NULL;

		GLOBAL_STRING_ID iErrorMsg = CASHSHOP_DEFAULT_ERROR_ID;

		CPacketComposer packet(0);

		switch(iProtocolID) 
		{
			case OSP_O2G_AUTNENTICATION:
				{
					if('O' == szParamters[PARAM_1][0])
						g_Connector2OSP.SetAuthenicated(true);
					else 
						g_Connector2OSP.SetAuthenicated(false);
				}
				return 0;
			case OSP_O2G_GET_MONEY:
				{
					uiSequenceID = _ttoi(szParamters[PARAM_1]);			//_tcstoul
					pszPlayerID = szParamters[PARAM_2];
					// Param_3 : Oz
					// Param_4 : Milage
					// Param_5 : ReservedFields (ignore)

					int iOz = _ttoi(szParamters[PARAM_3]);
					int iMilage = _ttoi(szParamters[PARAM_4]);

					packet.Init(CASHSHOP_OS_CASHINFO);
					packet << (GLOBAL_STRING_ID)0;
					packet << uiSequenceID << iOz << iMilage;
				}
				break;
			case OSP_O2G_USE_MONEY:
				{
					uiSequenceID = _ttoi(szParamters[PARAM_1]);
					pszPlayerID = szParamters[PARAM_2];
					// Param_3 : RemainOz
					// Param_4 : RemainMilage
					// Param_5 : result
					// Param_6 : ReservedFields

					int iRemainOz = _ttoi(szParamters[PARAM_3]);
					int iRemainMilage = _ttoi(szParamters[PARAM_4]);

					packet.Init(CASHSHOP_OS_BUY);

					if(szParamters[PARAM_5][0] == 'O')
						iErrorMsg = 0;
					else if(szParamters[PARAM_5][0] == 'L')
						iErrorMsg = 9001001;						// 오즈 잔액이 부족합니다. 재충전 하세요
					else if(szParamters[PARAM_5][0] == 'M')
						iErrorMsg = 9001001;
					else if(szParamters[PARAM_5][0] == 'N')
						iErrorMsg = 9001001;
					else if(szParamters[PARAM_5][0] == 'X')
						iErrorMsg = CASHSHOP_DEFAULT_ERROR_ID;		// 캐시샵 이용중 오류가 발생했습니다
					else 
						iErrorMsg = DEFAULT_ERROR_ID;				// 지금은 그 일을 할 수 없습니다

					packet << (GLOBAL_STRING_ID)iErrorMsg;
					packet << uiSequenceID << iRemainOz << iRemainMilage;
				}
				break;
			case OSP_O2G_USE_COUPON:
				{
					uiSequenceID = _ttoi(szParamters[PARAM_1]);
					pszPlayerID = szParamters[PARAM_2];
					// Param_3 : ItemType
					// Param_4 : ItemDesc
					// Param_5 : result
					// Param_6 : ReservedFields (ignore)

					UINT8 uiType = szParamters[PARAM_3][0];			// 'I' (Item) or 'M' (Money) or 'C' (Cash:Oz)

					int iCount = 0;
					int iRemainValue = 0;
					UINT32 uiGiftID = 0;
					int iAdditionalValue = 0;

					UINT32 uiFirstValue = 0;		// of ItemDesc ("firstValue:secondValue")
					int iSecondValue = 0;			// of ItemDesc ("firstValue:secondValue")

					if(szParamters[PARAM_5][0] == 'O')
						iErrorMsg = 0;
					else if(szParamters[PARAM_5][0] == 'X')
						iErrorMsg = CASHSHOP_DEFAULT_ERROR_ID;		// 캐시샵 이용중 오류가 발생했습니다
					else if(szParamters[PARAM_5][0] == 'B')			// 쿠폰 번호 오류
						iErrorMsg = 9002008;						// 유효하지 않은 쿠폰입니다. ...					
					else if(szParamters[PARAM_5][0] == 'D')			// 사용할 수 없는 쿠폰
						iErrorMsg = 9002007;									
					else if(szParamters[PARAM_5][0] == 'A')			// 유효기간 초과
						iErrorMsg = 9002006;							
					else if(szParamters[PARAM_5][0] == 'C')			// 이미 사용됨
						iErrorMsg = 9002002;									
					else if(szParamters[PARAM_5][0] == 'E')			// 쿠폰사용블럭계정입니다.(24시간이후 쿠폰사용이 가능합니다)
						iErrorMsg = 9002012;									
					else if(szParamters[PARAM_5][0] == 'F')			// 잘못발행된 쿠폰입니다. 관리자에게 문의하십시오.
						iErrorMsg = 9002013;									
					else if(szParamters[PARAM_5][0] == 'G')			// 해당 계정은 이미 사용한 쿠폰입니다.
						iErrorMsg = 9002011;									
					else 
						iErrorMsg = DEFAULT_ERROR_ID;

					if(uiType == '-')	// error
					{
					}
					else 
					{
						TCHAR* pszStr = szParamters[PARAM_4];
						if(pszStr)
						{
							// Type == 'I' : giftID:Amount
							// Type == 'M' : RemainAmount:AdditionalValue
							// Type == 'C' : RemainAmount:AdditionalValue
							pszStr = _tcstok(szParamters[PARAM_4],":");
							if(pszStr)
							{
								uiFirstValue = _ttoi(pszStr);			// "firstValue"
								pszStr = _tcstok(NULL,":");
								if(pszStr)
									iSecondValue = _ttoi(pszStr);		// "secondValue"
								else
									iSecondValue = 0;

								iErrorMsg = 0;	// SUCCESS!!!

								if(uiType == 'M' || uiType == 'C')
								{
									iRemainValue = (int)uiFirstValue;		// remainAmount
									iAdditionalValue = iSecondValue;
								}
								else if(uiType == 'I')
								{
									uiGiftID = uiFirstValue;
									iCount = iSecondValue;
								}
								else
									iErrorMsg = CASHSHOP_DEFAULT_ERROR_ID;
							}
						}	
					}

					packet.Init(CASHSHOP_OS_COUPON);
					packet << (GLOBAL_STRING_ID)iErrorMsg;
					packet << uiSequenceID << uiType << iRemainValue << iAdditionalValue << uiGiftID << iCount;
				}
				break;
			case OSP_O2G_SET_MILE:
				{
					uiSequenceID = _ttoi(szParamters[PARAM_1]);
					pszPlayerID = szParamters[PARAM_2];
					// Param_3 : RemainMilage
					// Param_4 : result
					// Param_5 : ReservedFields (ignore)

					int iRemainMilage = _ttoi(szParamters[PARAM_3]);

					packet.Init(CASHSHOP_OS_SELL);

					if(szParamters[PARAM_4][0] == 'O')
						iErrorMsg = 0;
					else if(szParamters[PARAM_4][0] == 'X')
						iErrorMsg = CASHSHOP_DEFAULT_ERROR_ID;							// 캐시샵 이용중 오류가 발생했습니다
					else 
						iErrorMsg = DEFAULT_ERROR_ID;

					packet << (GLOBAL_STRING_ID)iErrorMsg;
					packet << uiSequenceID << iRemainMilage;
				}
				break;
			//case OSP_O2G_GET_BILLING:
			//	{
			//		uiSequenceID = _ttoi(szParamters[PARAM_1]);
			//		pszPlayerID = szParamters[PARAM_2];
			//	}
			//	break;
			case OSP_O2G_USE_TRADE: //20080318 mijin
				{
					uiSequenceID = _ttoi(szParamters[PARAM_1]);
					int iBillingType = _ttoi(szParamters[PARAM_2]);
					//int iBillingKey = _ttoi(szParamters[PARAM_3]);

					UINT32 uiPlayerID = _ttoi(szParamters[PARAM_4]);
					int iRemainOz = _ttoi(szParamters[PARAM_5]);
					int iRemainMilage = _ttoi(szParamters[PARAM_6]);

					UINT32 uiRecvPlayerID = _ttoi(szParamters[PARAM_7]);
					int iRecvRemainOz = _ttoi(szParamters[PARAM_8]);
					int iRecvRemainMilage = _ttoi(szParamters[PARAM_9]);

					
					if(szParamters[PARAM_10][0] == 'O')
						iErrorMsg = 0;
					else if(szParamters[PARAM_10][0] == 'L')
						iErrorMsg = 9001001;						// 오즈 잔액이 부족합니다. 재충전 하세요
					else if(szParamters[PARAM_10][0] == 'N')
						iErrorMsg = 9001001;						// 오즈 잔액이 부족합니다. 재충전 하세요
					else //if(szParamters[PARAM_10][0] == 'X')
						iErrorMsg = DEFAULT_ERROR_ID;

					int iErrorCode = _ttoi(szParamters[PARAM_11]);

					if(szParamters[PARAM_10][0] == 'X')
						ErrorLog("OSP_O2G_USE_TRADE : SequenceID=[%d] ResultCode=['X'] ErrorCode=[%d]\n",uiSequenceID,iErrorCode);

					switch(iBillingType)
					{
						case 1: //직거래
							packet.Init(CASHSHOP_OS_TRADE);
							break;
						case 2://경매등록
							packet.Init(AUCTION_OS_REGISTER);
							break;
						case 3: //캐쉬(마일리지)로 즉시구매
							packet.Init(AUCTION_OS_CASH_BUY);
							break;
						case 4: //아이템(게임머니)로 즉시구매
							packet.Init(AUCTION_OS_ELY_BUY);
							break;
						case 5: //경매입찰
							packet.Init(AUCTION_OS_TENDER);
							break;
						case 6: //경매낙찰
							packet.Init(AUCTION_OS_ACCEPT);
							break;
						case 9: //경매취소
							packet.Init(AUCTION_OS_CANCEL);
							break;
					}
					packet << iErrorMsg;
					packet << uiSequenceID;
					packet.PushBack(szParamters[PARAM_3], LEN_BILLING_KEY); //billingkey
					packet << uiPlayerID << iRemainOz << iRemainMilage << uiRecvPlayerID << iRecvRemainOz << iRecvRemainMilage;

				}
				break;
			case OSP_O2G_ERROR:
				{
					uiSequenceID = _ttoi(szParamters[PARAM_1]);			
					int iErrorCode = _ttoi(szParamters[PARAM_2]);								// ErrorCode

					ErrorLog("OSP_O2G_ERROR : SequenceID=[%d] ErrorCode=[%d]\n",uiSequenceID,iErrorCode);

					iErrorMsg = DEFAULT_ERROR_ID;

					packet.Init(CASHSHOP_OS_ERROR);
					packet << (GLOBAL_STRING_ID)iErrorMsg;
					packet << uiSequenceID;
				}
				break;
			default:
				SC_ERROR("Unknown OSP_PROTOCOL_ID\n");
				return 0;
		}

		memset(szParamters,0,sizeof(szParamters));

		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
	}

	return 0;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//#ifdef _DEBUG
//
//#include "../ospapi/OSPAPI.h"
//#include "../ospapi/OSPPacket.h"
//
//int Test()
//{
//	static TCHAR* pszID = "hoshim";
//	static  int ii = 1;
//
//	if(ii & 0x1)
//	{
//		g_Connector2OSP.CMD_G2O_GET_MONEY(pszID,g_Connector2OSP.GetNextSequenceID(),"-");
//	}
//
//	if( ii & 0x2)
//	{
//		UINT uiOz = 0;
//		UINT uiMilage = 30;
//
//		//g_Connector2OSP.CMD_G2O_USE_MONEY(pszID,g_Connector2OSP.GetNextSequenceID(),uiOz,uiMilage,"test","sword",1);
//	}
//
//	if( ii & 0x4)
//	{
//		TCHAR* pszCouponCode = "1410304030771532";			// 영구 Item coupon
//		TCHAR* pszCharName = "charName";
//
//		g_Connector2OSP.CMD_G2O_USE_COUPON_v21(pszID,g_Connector2OSP.GetNextSequenceID(),pszCouponCode,pszCharName);
//	}
//
//	if( ii & 0x8)
//	{
//		UINT uiGetMile = 100;
//		TCHAR* pszCharName = "charName";
//
//		g_Connector2OSP.CMD_G2O_SET_MILE_v21(pszID,g_Connector2OSP.GetNextSequenceID(),uiGetMile,pszCharName);
//	}
//
//	return 0;
//}
//
//#endif