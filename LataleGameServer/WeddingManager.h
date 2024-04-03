#pragma once

#define WEDDING_STEP_CHAT	0		//결혼식 첫단계 외치기


class CWeddingManager
{
public:
	CWeddingManager(void);
	virtual ~CWeddingManager(void);

	bool Init();
	bool Process();

	bool GetWedding()				{return m_bWedding; }
	UINT8 GetWeddingStep()			{return m_iWeddingStep; }

	void SetWedding(bool bWedding);
	void SetWeddingStep(UINT8 iWeddingStep);

	void SetWeddingPC(CPC* pPC1, CPC* pPC2)		{ m_pPC1 = pPC1; m_pPC2 = pPC2; }

	void SetWeddingNextStep(DWORD dwNextStepTick)	{ m_dwNextStepTick = dwNextStepTick; }


private:
	bool	m_bWedding;				//	현재 채널에서 결혼식이 진행중인지
	UINT8	m_iWeddingStep;			//	결혼식진행 단계

	DWORD	m_dwNextStepTick;

	//결혼식 쌍
	CPC*	m_pPC1;
	CPC*	m_pPC2;


private:
	static CWeddingManager* m_pInstance;
public:
	static CWeddingManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CWeddingManager;
		}
		return m_pInstance;
	}

};


#define GetWeddingManager() (CWeddingManager::GetInstance())