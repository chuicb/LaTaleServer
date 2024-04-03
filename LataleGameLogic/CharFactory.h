#pragma once

#define MAX_CHAR_TYPES	4

// tblsCharInfo (캐릭터 생성시 사용되는 캐릭터 기본 스탯 정보)
typedef struct _DBCharInfo
{
	INT8 type;
	INT16 fame;
	INT32 hp;
	INT32 max_hp;
	INT32 sp;
	INT32 max_sp;
	INT32 atk;
	INT32 def;
	INT32 ele;
	INT32 luk;
	float move;
	float jump;
	INT32 earth;
	INT32 water;
	INT32 fire;
	INT32 wind;
}DBCharInfo,*PDBCharInfo;


class CCharFactory
{
public:
	CCharFactory(void);
	virtual ~CCharFactory(void);

	bool Init(void);

	DBCharInfo* GetCharInfoPtr(){return m_CharInfo;}
	int GetCharInfoMaxCount(){return MAX_CHAR_TYPES;}

	DBCharInfo* GetCharInfo(UINT8 type);

private:

	DBCharInfo m_CharInfo[MAX_CHAR_TYPES];

	static CCharFactory* m_pInstance;

	CCharFactory(const CCharFactory&);					// 복사본 생성 방지
	CCharFactory& operator=(const CCharFactory&);		// 대입에 의한 생성 방지

public:
	static CCharFactory* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CCharFactory;
		}
		return m_pInstance;
	}

};

#define GetCharFactory() (CCharFactory::GetInstance())