#pragma once

struct KNOCK_MOTION
{
	float fMaxDemage;
	float fKnockTime;
	float fDelay;
	float fKnockVelocityX;
	float fKnockVelocityY;

	UINT64 uiMotionType;
};

class CKnockBack
{
public:
	static CKnockBack* GetInstance();
	static void Release();

	bool Init();

	bool AddPCKnockBack(int iType, const KNOCK_MOTION& Src);
	bool AddMOBKnockBack(int iType, const KNOCK_MOTION& Src);

	KNOCK_MOTION* GetKnockMotion(int iType, float fDemage, bool bPC = true);
	
protected:
	CKnockBack();
	~CKnockBack();

	void Clear();

protected:
	static CKnockBack* m_pkInstance;
	
	std::map< int, std::vector< KNOCK_MOTION > > m_mKnockBackPCList;
	std::map< int, std::vector< KNOCK_MOTION > > m_mKnockBackMOBList;
};