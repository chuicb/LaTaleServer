#pragma once

#include <vector>
using namespace std;

#include "synchregion.h"

#include "PacketID.h"
#include "SynchRegionSet.h"

//#define MAX_CALCULATE_REGION		16
#define MAX_CALCULATE_REGION		400

class CLockObject;

class CSynchMap
{
public:
	CSynchMap(void);
	virtual ~CSynchMap(void);

	int CalcRegion(UINT posX,UINT posY);		//(posX,posY)가 소속된 regionID 얻기
	inline bool CheckMapID(UINT uiStageID,UINT uiMapID){return (uiStageID == m_uiStageID && uiMapID == m_uiMapID);}	// 현재 맵이 (stageID,mapID)인가?
	void SetMapInfo(UINT uiStageID, UINT uiMapID, UINT uiWidth, UINT uiHeight, UINT uiRegionCellWidth, UINT uiRegionCellHeight);


	// 해당 regionID 주위의 8방향
	void CalcAroundRegions(UINT regionID,SynchRegionSet& set,bool bNearestRegionFirst = false);
	// 해당 rectScanArea와 겹쳐지는 최대 4개의 regions
	//void CalcAroundRegions(const RECT& rectScanArea,UINT resultSet[]);
	// 해당 rectScanArea와 겹쳐지는 regions 다 구함 
	//int CalcRegions(RECT rectScanArea,UINT resultSet[]);
	int CalcRegions2(RECT& rectScanArea,UINT resultSet[]);
	
	inline UINT GetStageID(){return m_uiStageID;}
	inline UINT GetMapID(){return m_uiMapID;}

	void Delete(UINT regionID, GU_ID guid);
	bool Insert(UINT regionID, GU_ID guid);
	void MoveRegion(UINT uiOldRegionID , UINT uiNewRegionID,GU_ID guid);

	// 해당 regionID내의 classID와 일치하는 타입의 객체 목록 얻기
	bool GetBelongedObjects(UINT regionID,CLASS_ID classID,OBJECT_LIST& vObjects);

#ifdef _DEBUG
	void Dump();
#endif

	// 2006.05.19 dhpark 맵의 맵그룹타입을 사용하기 쉬운 SyncMap에 추가합니다.
	inline void SetMapGroupType(int iMapGroupType) { m_iMapGroupType = iMapGroupType; }
	inline bool IsMapGroupType(int iMapGroupType) { return (m_iMapGroupType & iMapGroupType) ? true : false; }

	// 원본 스테이지의 맵그룹 구조정보를 복사하여 인던스테이지의 맵그룹정보를 초기화하는 함수
	bool Copy(UINT uiInstanceStageID, CSynchMap* pSynchOriginMap);
	UINT GetHeight() { return m_uiHeight; }
	UINT GetWidth() { return m_uiWidth; }
	UINT GetRegionCellWidth() { return m_uiRegionCellWidth; }
	UINT GetRegionCellHeight() { return m_uiRegionCellHeight; }
	int GetMapGroupType() { return m_iMapGroupType; }

	void ReviseCoord(RECT& rcRgn);
	UINT GetMaxRegions()	{ return m_uiMaxRegionID;	}
	UINT GetPCCount(UINT uiRegion);
	UINT GetPCCount();
private:
	inline bool IsValidRegionID(UINT regionID){return (regionID > 0 && regionID <= m_uiMaxRegionID );}					// regionID (1..), 0(INVALID_REGIONID)

private:
	CSynchRegion* m_pSynchRegions;

	UINT m_uiStageID;
	UINT m_uiMapID;
	UINT m_uiHeight;			// 맵의 최대 높이
	UINT m_uiWidth;				// Map의 최대 폭
	
	UINT m_uiRegionCellWidth;	// RegionCell의 폭
	UINT m_uiRegionCellHeight;	// RegionCell의 높이

	UINT m_uiMaxRow;
	UINT m_uiMaxCol;

	UINT m_uiMaxRegionID;

	int  m_iMapGroupType;	// 맵의 맵그룹타입을 사용하기 쉬운 SyncMap에 추가합니다.

	CLockObject m_LockObject;
};
