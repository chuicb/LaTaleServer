#pragma once

#include <vector>
using namespace std;

class SPTerrainAttribute;

class CTerrainData
{
public:
	CTerrainData(void);
	virtual ~CTerrainData(void);
	bool LoadMap(UINT uiMapID,TCHAR* pszDir,TCHAR* pszMapFileName,long lGroupWidth = 0,long lGroupHeight = 0);

	//BYTE GetTileInfo(UINT mapID,int layer,UINT col,UINT row);

	void GetMapSize(UINT uiMapID,UINT& uiWidth,UINT& uiHeight);

#ifdef _DEBUG
	void Dump();
#endif

private:
	//SPTerrainAttribute*	m_pTerrainAttribute;

	typedef vector<SPTerrainAttribute*>	vSPTerrainAttributes;

	vSPTerrainAttributes m_vTerrainAttributes;
};

