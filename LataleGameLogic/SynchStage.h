#pragma once

class CSynchMap;

class CSynchStage
{
public:
	CSynchStage(void);
	virtual ~CSynchStage(void);

private:
	int m_nMapGroupCount;
	CSynchMap* m_pSynchMapGroups;

	UINT m_uiStageID;

public:

	bool Init(int nMapGroupCount);
	inline bool IsValidMapID(UINT mapID){return (mapID >= (UINT)0 && mapID < (UINT)m_nMapGroupCount);}		// mapID = (0..m_nMapGroupCount-1)
	inline int GetMapGroupCount(){return m_nMapGroupCount;}

	CSynchMap* GetSynchMap(UINT uiMapGroupID);

	inline void SetStageID(UINT uiStageID){m_uiStageID = uiStageID;}
	inline UINT GetStageID(){return m_uiStageID;}

	int CalcRegion(UINT stageID,UINT uiMapGroupID,UINT posX,UINT posY);

	bool AddMapGroup(UINT stageID,UINT uiMapGroupID,UINT uiWidth,UINT uiHeight,UINT uiRegionCellWidht,UINT uiRegionCellHeight);

	void Delete(UINT uiMapGroupID, UINT regionID, GU_ID guid);
	bool Insert(UINT uiMapGroupID, UINT regionID, GU_ID guid);

	// 원본 스테이지의 구조정보를 복사하여 인던스테이지의 정보를 초기화하는 함수
	bool Copy(UINT uiInstanceStageID, CSynchStage* pSynchOriginStage);
#ifdef _DEBUG
	void Dump();
#endif
};


/*
 *	usage : 
		SetStage(stageID);
		AddMapGroup(stageID,uiMapGroupID,...);
 */