// OSPPacket4Log.cpp

#include "StdAfx.h"
#include <stdlib.h>
#include <stdio.h>
#include "OSPAPI.h"
#include "OSPPacket4Log.h"


static const TCHAR* g_pszHeader = TEXT("");
static const TCHAR* g_pszTerminator = TEXT("\r\n");
static const TCHAR* g_pszSeparator = TEXT(" ");

TCHAR* g_pszOSPCommandID4Log[MAX_LOG_COMMANDID+1] = 
{
	"0000",		//LOG_NONE
	"1001",		//LOG_CONNECT						
	"2001",		//LOG_ITEM
	"3001",		//LOG_SAY
	"4001",		//LOG_CURRRENT_USERS
	"5001",		//LOG_CHEATKEY
	"6001",		//LOG_CHAR_ETC							// 2006/9/4일자 'Latale 게임 로그 구선.Doc'에 의해 추가 
	//"7001",		//LOG_GARAGE
	//"8001",		//LOG_ADDITIONAL_CHAR_INFO
	"9001",		//LOG_ITEM_CASHSHOP,					// CashShop에서 구매된 아이템에 대한 모든 로그
};

extern const TCHAR* g_cActozStringTable[];

const TCHAR* DEFAULT_PCROOM_NO = "0";

COSPPacket4Log::COSPPacket4Log(void) : m_nLen(0),m_pBuffer(NULL),m_nSeparatorLen(0)
{
}

COSPPacket4Log::~COSPPacket4Log(void)
{
}

void COSPPacket4Log::SetCommand(OSPCommandID4Log commandID)
{
	assert(commandID > LOG_NONE && commandID < MAX_LOG_COMMANDID);

	memset(m_szCommand,0,sizeof(m_szCommand));
	m_pBuffer = m_szCommand;
	m_nSeparatorLen = (int)_tcslen(g_pszSeparator);

	_tcscpy(m_szCommand,g_pszOSPCommandID4Log[commandID]);
	int len = (int)_tcslen(g_pszOSPCommandID4Log[commandID]);
	m_pBuffer += len;
	m_nLen += len;
}

void COSPPacket4Log::PushBack(TCHAR* pszData,int len)
{
	if(MAX_OSPPACKET4LOG_LEN < m_nLen+len + m_nSeparatorLen)
	{
		assert(false && "MAX_OSPPACKET4LOG_LEN < m_nLen+len");
		return;
	}
	memcpy(m_pBuffer,g_pszSeparator,m_nSeparatorLen);  m_pBuffer += m_nSeparatorLen;		// Separator
	m_nLen += m_nSeparatorLen;

	memcpy(m_pBuffer,pszData,len);  m_pBuffer += len;										// data
	m_nLen += len;
}

void COSPPacket4Log::PushBack(TCHAR* pszParam)
{
	TCHAR* pstr = EncodeToActozString(pszParam);
	PushBack(pstr,(int)_tcslen(pstr));
}

void COSPPacket4Log::PushBack(UINT uiParam)
{
	_itot(uiParam,m_szTempBuffer,10);
	PushBack(m_szTempBuffer,(int)_tcslen(m_szTempBuffer));
}

void COSPPacket4Log::PushBack(UINT64 uiParam)
{
	_i64tot(uiParam,m_szTempBuffer,10);
	PushBack(m_szTempBuffer,(int)_tcslen(m_szTempBuffer));
}

void COSPPacket4Log::PushBack(enum LOGTYPE_CONNECT eLogType)
{
	_itot(eLogType,m_szTempBuffer,10);
	PushBack(m_szTempBuffer,(int)_tcslen(m_szTempBuffer));
}

void COSPPacket4Log::PushBack(enum LOGTYPE_ITEM eLogType)
{
	_itot(eLogType,m_szTempBuffer,10);
	PushBack(m_szTempBuffer,(int)_tcslen(m_szTempBuffer));
}

void COSPPacket4Log::PushBack(enum LOGTYPE_SAY eLogType)
{
	_itot(eLogType,m_szTempBuffer,10);
	PushBack(m_szTempBuffer,(int)_tcslen(m_szTempBuffer));
}

void COSPPacket4Log::Finalize()
{
	PushBack((TCHAR*)g_pszTerminator,(int)_tcslen(g_pszTerminator));
}

const TCHAR* COSPPacket4Log::GetActozString(TCHAR c)
{
	int index = 0;
	while(g_cActozStringTable[index])
	{
		if(g_cActozStringTable[index][0] == c)
			return g_cActozStringTable[index+1];
		index +=2;
	}
	return NULL;
}

TCHAR* COSPPacket4Log::EncodeToActozString(TCHAR* pszString)						// ASCII ==> Actoz string
{
	int nProcessed = 0;
	int nTotalBufferLen = sizeof(m_szTempBuffer);
	memset(m_szTempBuffer,0,nTotalBufferLen);

	int len = (int)_tcslen(pszString);
	TCHAR* pstr = m_szTempBuffer;

	for(int i=0;i<len;++i)
	{
		if(IS_CONVERTABLE(pszString[i]))
		{
			if(nProcessed+LEN_ACTOZ_STRING >= nTotalBufferLen) break;

			_tcscat(pstr,GetActozString(pszString[i]));
			pstr += LEN_ACTOZ_STRING;
			nProcessed += LEN_ACTOZ_STRING;
		}
		else if(pszString[i] == '\\')			// "\_"  ==> "\_0"
		{
			if((i+1) < len && pszString[i+1] == '_')
			{
				_tcscat(pstr,"\\_0");
				pstr += LEN_ACTOZ_STRING;
				nProcessed += LEN_ACTOZ_STRING;
				++i;
			}
			else
			{
				if(nProcessed+1 >= nTotalBufferLen) break;

				*pstr = pszString[i];
				++pstr;
				++ nProcessed;
			}
		}
		else
		{
			if(nProcessed+1 >= nTotalBufferLen) break;

			*pstr = pszString[i];
			++pstr;
			++ nProcessed;
		}
	}

	return m_szTempBuffer;
}


#ifdef _DEBUG
void COSPPacket4Log::Dump()
{
	//printf("After : %s",m_szCommand);
	//printf("Before : %s",m_szCommand);
}
#endif

TCHAR* COSPPacket4Log::FormatDate(time_t tms)
{
	struct tm * ptm;
	ptm = localtime(&tms);
	if(!ptm)
	{
		_tcscpy(m_szTempBuffer,"yyyymmddhhnnss");
	}
	else
	{
		_stprintf(m_szTempBuffer,"%04d%02d%02d%02d%02d%02d",ptm->tm_year+1900,ptm->tm_mon+1,ptm->tm_mday,ptm->tm_hour,ptm->tm_min,ptm->tm_sec);
	}
	return m_szTempBuffer;
}