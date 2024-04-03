#include "stdafx.h"
#include <time.h>
#include "Serial.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

CSerial::CSerial()
	//:m_cstMaxCycleNum((2^SN_CYCLE_SZ))
	//,m_cstMaxType((2^SN_TYPE_SZ))
	//,m_cstMaxType(1000)

{
	m_cstMaxCycleNum = 0xFFFFFFFF;
	//m_cstMaxType = 2 ^ N_TYPE_SZ;
	m_cstMaxType = 0xFFFF;
	Init();

}

void CSerial::SetTimeToggle(SN_MODE iTimeMode)
{
	m_iMode = iTimeMode;
}

bool CSerial::IsValidType(SN_TYPE iType)
{
	if(iType >= m_cstMaxType) return false;
	return true;
}

void CSerial::Init()
{
	m_pCycleNum = NULL;

	m_pCycleNum = new SN_CYCLE[m_cstMaxType];

	if(m_pCycleNum == NULL)
	{
		DebugPrint(TEXT(" m_pCycleNum == NULL "));
		exit(0);
	}

}

// item 인경우
SERIAL CSerial::GetSerial(SN_TYPE iType)
{

	UINT32 iTemp;
	SERIAL serial;

	if (!IsValidType(iType)) 
	{
		DebugPrint(TEXT("[E] CSerial::getSerial\n"));
		return 0;
	}

	// 시간
	serial=time(0) ; 

	// 시간 사이클링 넘버
	iTemp = m_iMode;
	serial = (serial << SN_TIME_SZ) | (iTemp << SN_MODE_SZ);

	// 생성 타입
	iTemp = iType;
	serial = serial | (iTemp << SN_TYPE_SZ); 		

	// 사이클링 넘버
	m_pCycleNum[iType] = (++ m_pCycleNum[iType])%(m_cstMaxCycleNum);

	return ( serial | m_pCycleNum[iType]);
}
