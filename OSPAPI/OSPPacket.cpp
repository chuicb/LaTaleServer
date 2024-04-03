// OSPPacket.cpp

#include "StdAfx.h"
#include <stdlib.h>
#include <stdio.h>
#include "OSPAPI.h"
#include "OSPPacket.h"


const TCHAR* g_pszHeader = TEXT("*");
const TCHAR* g_pszTerminator = TEXT("\n");
const TCHAR* g_pszSeparator = TEXT(" ");
const TCHAR* g_pszSeparators = TEXT(" \r\n");


TCHAR* g_pszOSPCommandID_V21[MAX_COMMAND_ID+1] = 
{
		"000",		//INVALID_COMMAND_ID

		"100",		//G2O_AUTHENTICATION
		"200",		//O2G_AUTHENTICATION

		"101",		//G2O_GAME_LOGIN
		"201",		//O2G_GAME_LOGIN

		"102",		//G2O_GAME_LOGOUT

		"203",		//O2G_ERROR

		"110",		//G2O_GET_MONEY 
		"210",		//O2G_GET_MONEY

		"111",		//G2O_USE_MONEY
		"211",		//O2G_USE_MONEY

		"112",		//G2O_USE_COUPON
		"212",		//O2G_USE_COUPON

		"113",		//G2O_SET_MILE
		"213",		//O2G_SET_MILE

		"121",		//G2O_GET_BILLING
		"221",		//O2G_GET_BILLING

		"103",		//G2O_GAME_KEYLOGIN
		"104",		//G2O_SNDA_EKEYLOGIN		// for SANDA
		"105",		//G2O_SNDA_SNLOGIN			// for SANDA

		"115",		//G2O_USE_TRADE
		"215",		//O2G_USE_TRADE
};

const TCHAR* g_cActozStringTable[]=
{
	"\n",	"\\_1",		// \_1
	"\r",	"\\_2",		// \_2
	" ",	"\\_3",		// \_3

	"\"",	"\\_4",		// \_4					// 큰 따음표
	"'",	"\\_5",		// \_5					// 작은 따음표
	"`",	"\\_6",		// \_6
	":",	"\\_7",		// \_7
	";",	"\\_8",		// \_8

	NULL,	NULL,
};

COSPPacket::COSPPacket(void) : m_byteFieldCount(0)
{
}

COSPPacket::~COSPPacket(void)
{
}

void COSPPacket::SetCommand(OSPCommandID_V21 commandID)
{
	assert(commandID > INVALID_COMMAND_ID && commandID < MAX_COMMAND_ID);

	_tcscpy(m_szCommand,g_pszOSPCommandID_V21[commandID]);

	m_byteFieldCount = 2;						// FieldCount,command
}

void COSPPacket::PushBack(TCHAR* pszParam)
{
	_tcscat(m_szCommand,g_pszSeparator);

	TCHAR* pstr = EncodeToActozString(pszParam);

	_tcscat(m_szCommand,pstr);

	++m_byteFieldCount;
}

void COSPPacket::PushBack_Raw(TCHAR* pszParam)
{
	_tcscat(m_szCommand,g_pszSeparator);

	_tcscat(m_szCommand,pszParam);

	++m_byteFieldCount;
}

void COSPPacket::PushBack(UINT uiParam)
{
	_tcscat(m_szCommand,g_pszSeparator);

	TCHAR szBuf[LEN_COMMAND];
	_itot(uiParam,szBuf,10);
	_tcscat(m_szCommand,szBuf);

	++m_byteFieldCount;
}

void COSPPacket::Finalize()
{
	_tcscat(m_szCommand,g_pszSeparator);
	_tcscat(m_szCommand,g_pszTerminator);

	int nLen = min((int)_tcslen(m_szCommand),LEN_COMMAND);
	TCHAR szBody[LEN_COMMAND+1];
	_tcsncpy(szBody,m_szCommand,nLen);
	szBody[nLen] = '\0';

	// update FIELD COUNT
	_stprintf(m_szCommand,"%s%s%d%s",g_pszHeader,g_pszSeparator,m_byteFieldCount,g_pszSeparator);
	_tcscat(m_szCommand,szBody);

	//// update FIELD COUNT
	//int posFieldCount = (int)_tcslen(g_pszHeader);
	//posFieldCount += (int)_tcslen(g_pszSeparator);
	//posFieldCount = max(0,posFieldCount);
	//
	//assert(m_byteFieldCount<10);

	//m_szCommand[posFieldCount] = '1' + m_byteFieldCount-1;
}

const TCHAR* COSPPacket::GetActozString(TCHAR c)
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

TCHAR* COSPPacket::EncodeToActozString(TCHAR* pszString)						// ASCII ==> Actoz string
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

TCHAR* COSPPacket::DecodeFromActozString(TCHAR* pszActozString)					//	ASCII <== Actoz string
{
	memset(m_szTempBuffer,0,sizeof(m_szTempBuffer));

	int len = (int)_tcslen(pszActozString);
	TCHAR* pstr = m_szTempBuffer;

	for(int i=0;i<len;)
	{
		if((i+2 < len) && pszActozString[i] == '\\' && pszActozString[i+1] == '_')
		{
			switch(pszActozString[i+2])
			{
			case '0':
				*pstr++ = '\\';			// "\_0"   ==>  "\_"
				*pstr++ = '_';
				break;
			case '1':
				*pstr++ = ACTOZCHAR_1;	// "\_1"   ==>  "\n"
				break;
			case '2':
				*pstr++ = ACTOZCHAR_2;	// "\_2"   ==>  "\r"
				break;
			case '3':
				*pstr++ = ACTOZCHAR_3;	// "\_3"   ==>  " "(space)
				break;
			case '4':
				*pstr++ = ACTOZCHAR_4;	// "\_4"  
				break;
			case '5':
				*pstr++ = ACTOZCHAR_5;	// "\_5"  
				break;
			case '6':
				*pstr++ = ACTOZCHAR_6;	// "\_6"  
				break;
			case '7':
				*pstr++ = ACTOZCHAR_7;	// "\_7"  
				break;
			case '8':
				*pstr++ = ACTOZCHAR_8;	// "\_8"  
				break;
			default:
				*pstr++ = pszActozString[i];
				++i;
				continue;
				break;
			}
			i += LEN_ACTOZ_STRING;
		}
		else
		{
			*pstr++ = pszActozString[i];
			++i;
		}
	}
	
	return m_szTempBuffer;
}


#ifdef _DEBUG
void COSPPacket::Dump()
{
	//printf("After : %s",m_szCommand);
	//printf("Before : %s",m_szCommand);

}
#endif

// pszString 내용중에서 타당한 부분 ==> pszStringList[]
// 만약 pszString 선두의 Invalid Header를 갖는 패킷이 있다면 파기됨
bool COSPPacket::ParseStringEx(const TCHAR* pszString,const int nLen,TCHAR pszStringList[][LEN_COMMAND],int nMaxCount,int& nPrecessedBytes)
{
	nPrecessedBytes = 0;

	if(!pszString || pszString[0] == NULL)
		return false;

	int i = 0;
	int iHeaderOffset = 0;
	int iTerminatorOffset = 0;

	//1. 먼저 Header ('*') 검색
	//{
		while(pszString[i] != '*') 
		{
			if(++i > LEN_COMMAND) break;
		}
		if(i> LEN_COMMAND || i >= nLen)
		{
			// Invalid Header ==> 폐기 처리됨(return false)
			SC_ERROR("Invalid Header\n");
			nPrecessedBytes = i;
			return false;
		}
		iHeaderOffset = i;
	//}

	//2. Terminator ('\n') 검색
	//{
		while(pszString[i] != '\r' && pszString[i] != '\n' && pszString[i] != '\0') 
		{
			if(++i > LEN_COMMAND) break;
		}
		if(i> LEN_COMMAND || i >= nLen)
		{
			// 끝(Terminator가)이 없는 경우, LEN_COMMAND보다 큰 명령(오류로 예상되는 경우) ==> 폐기 처리됨(return false)
			ErrorLog("%s(%s,%d) : Invalid Terminator(\\r\\n\\0). szCmd=[%s]",__FILE__,__FUNCTION__,__LINE__,pszString);
			nPrecessedBytes = i;
			return false;
		}
		iTerminatorOffset = i;
	//}

	nPrecessedBytes = i+1;														// 1(for terminator)

	int nCommandLen = min(LEN_COMMAND,iTerminatorOffset-iHeaderOffset+1);		// 1(for terminator)
	_tcsncpy(m_szTempBuffer,(TCHAR*)&pszString[iHeaderOffset],nCommandLen);
	m_szTempBuffer[nCommandLen] = '\0';

	// 현 단계 결과 : m_szTempBuffer : VALID OSP return : "* 7 123 hoshim 123455 \n"
	///////////////////////////////////////////////////////////////////

	int nCount = 0;
	TCHAR* pstr = m_szTempBuffer;
	pstr = _tcstok(m_szTempBuffer,g_pszSeparators);		//" "
	if(!pstr)
		return false;

	while(pstr)
	{
		_tcscpy(pszStringList[nCount++],pstr);

		pstr = _tcstok(NULL,g_pszSeparators);
		if(!pstr) break;

		if(nCount > nMaxCount) break;					// 최대 인자 수 초과면 break
	}

	for(int i=0;i<nCount;++i)
	{
		_tcscpy(pszStringList[i],DecodeFromActozString(pszStringList[i]));
	}

	return true;
}

TCHAR* COSPPacket::FormatDate(time_t tms)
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