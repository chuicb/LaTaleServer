#pragma once
#pragma warning(disable:4996)

#include <hash_map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

class CSynchMap;
class CSynchStage;

typedef map<UINT, CSynchStage*>				STL_SynchStageList;
typedef map<UINT, CSynchStage*>::iterator	STL_SynchStageList_i;
typedef map<UINT, CSynchStage*>::value_type	STL_SynchStageList_vt;
typedef pair<STL_SynchStageList_i, bool>	STL_SynchStageList_pr;

class CSynchManager
{
public:
	CSynchManager(void);
	virtual ~CSynchManager(void);

private:
	int m_nStageCount;
	CSynchStage* m_pSynchStages;
	STL_SynchStageList m_stlSynchStageList;

	static CSynchManager* m_pInstance;

	CSynchManager(const CSynchManager&);				// 복사본 생성 방지
	CSynchManager& operator=(const CSynchManager&);		// 대입에 의한 생성 방지

public:
	static CSynchManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CSynchManager;
		}
		return m_pInstance;
	}

public:
	void Clear();
	CSynchStage* Find(UINT uiInstanceStageID);

	// 나중에는 사용안할예정
	bool Init(int iStageCount);
	CSynchMap* GetSynchMap(UINT stageID,UINT uiMapGroupID, UINT32 uiIndunID);
	// 나중에는 사용안할예정
	bool IsValidStageID(UINT stageID){return (stageID >= (UINT)0 && stageID < (UINT)m_nStageCount);}		// StageID = (0..m_nStageCount-1)

	bool AddStage(UINT stageID,int nMapGroupCount);
	bool AddMapGroup(UINT stageID,UINT uiMapGroupID,UINT uiWidth,UINT uiHeight,UINT uiRegionCellWidht,UINT uiRegionCellHeight);	// 스테이지에 해당 맵정보를 갖는 맵 추가

	int CalcRegion(UINT stageID,UINT uiMapGroupID,UINT posX,UINT posY, UINT32 uiIndunID);

	bool Insert(UINT stageID,UINT uiMapGroupID,UINT regionID,GU_ID guid, UINT32 uiIndunID);
	void Delete(UINT stageID, UINT uiMapGroupID, UINT regionID, GU_ID guid, UINT32 uiIndunID);
	bool DeleteIndun(UINT32 uiIndunID, UINT uiStageID);

	// for Statistics
	//{
		//int GetCount(CLASS_ID& classID);
	//}

	// 인던 생성
	bool AddIndun(UINT stageID, UINT32 uiIndunID);

	// 싱크맵용 스테이지 키값 만들기(인던 포함)
	UINT GetInstanceStageID(UINT32 uiIndunID, UINT32 uiStageID);

#ifdef _DEBUG
	void Dump(UINT stageID = 0);
#endif
};

#define GetSynchManager() (CSynchManager::GetInstance())
