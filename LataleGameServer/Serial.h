#pragma once 

/*

# Serial Code Design

1) Length : 64Bit
2) Purpose : 오브젝트의 유니크성 보장 키 생성 클래스. (Item / Log Number)
2) Format 

	.32bit	: time
	.2bit	: time setting toggle num.
		서버 시간동기화시 과거의 시간으로 조정되면 
		시간이 겹쳐 오브젝트 시리얼 유니크 보장이 안되므로 cycle형을 두어 구분 되도록 하였다. 
		구분의 의미이므로 숫자의 크고 작음은 크게 의미 부여 되지 않는다.

	.10bit	: type
			   하부에 따라 쪼개서 디자인 하라.

	.20bit	: cycle number 


//1111111111111111111111111111111100000000000000000000000000000000	//time
//0000000000000000000000000000000011000000000000000000000000000000	//server start up cycle num %4
//0000000000000000000000000000000000111111111100000000000000000000	//type 
//0000000000000000000000000000000000000000000011111111111111111111	//cycle num


*/

#define SN_MODE_SZ		2	// bit
#define SN_TIME_SZ		32	// bit
#define SN_TYPE_SZ		10	// bit
#define SN_CYCLE_SZ		20	// bit

typedef UINT8	SN_MODE;
typedef UINT32	SN_CYCLE;
typedef UINT16	SN_TYPE;


typedef UINT64	SERIAL;

class CSerial
{
protected:
	SN_CYCLE m_cstMaxCycleNum:SN_CYCLE_SZ;
	SN_TYPE m_cstMaxType:SN_TYPE_SZ;

	UINT8 m_iMode:SN_MODE_SZ; 
	SN_CYCLE *m_pCycleNum;

public :
	CSerial();

	~CSerial()
	{
		if(m_pCycleNum != NULL)
		{
			delete []m_pCycleNum;
		}
	}

	void Init();
	bool IsValidType(SN_TYPE iType);
	SERIAL GetSerial(SN_TYPE iType);
	void SetTimeToggle(SN_MODE iTimeMode);
};