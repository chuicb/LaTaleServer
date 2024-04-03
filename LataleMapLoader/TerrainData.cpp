#include "stdafx.h"
#include <algorithm>
#include <functional>

#include "SPGameObjectDEF.h"
#include "SPTerrainAttribute.h"
#include "SPresourceDef.h"

#include "terraindata.h"

CTerrainData::CTerrainData(void)
{
}

CTerrainData::~CTerrainData(void)
{
}

bool CTerrainData::LoadMap(UINT uiMapID,TCHAR* pszDir,TCHAR* pszMapFileName,long lGroupWidth,long lGroupHeight)
{
	SPTerrainAttribute* pTerrainAttribute = (SPTerrainAttribute*)new SPTerrainAttribute;
	if(!pTerrainAttribute) 
	{
		SC_ERROR("CTerrainData::LoadMaps() was failed\n");
		return false;
	}
	//if(!pTerrainAttribute->Init())
	//{
	//	SC_ERROR("SPTerrainAttribute::Init() was failed\n");
	//	SAFE_DELETE(m_pTerrainAttribute);
	//	return 0;
	//}
	if(!pTerrainAttribute->Load(pszDir,pszMapFileName,lGroupWidth,lGroupHeight))
	{
		SC_ERROR("SPTerrainAttribute::Load() was failed\n");
		SAFE_DELETE(pTerrainAttribute);
		return false;
	}

	pTerrainAttribute->SetMapID(uiMapID);
	m_vTerrainAttributes.push_back(pTerrainAttribute);

	SC_TRACE3("SPTerrainAttribute::LoadMap(",pszMapFileName,")\n");

	return true;
}

struct _IsEqualID : binary_function<SPTerrainAttribute*, UINT, bool> {
	bool operator() (SPTerrainAttribute* pTerrainAttribute, UINT uiMapID) const
	{
		if(pTerrainAttribute->GetMapID() == uiMapID)
			return true;
		return false;
	}
} IsEqualID;

void CTerrainData::GetMapSize(UINT uiMapID,UINT& uiWidth,UINT& uiHeight)
{
	vSPTerrainAttributes::iterator pos;
	SPTerrainAttribute* pTerrainAttribute = NULL;

	pos = find_if(m_vTerrainAttributes.begin(),m_vTerrainAttributes.end(),bind2nd(IsEqualID,uiMapID));
	if(pos != m_vTerrainAttributes.end())
	{
		pTerrainAttribute = (SPTerrainAttribute*)*pos;
		if(pTerrainAttribute)
		{
			uiWidth = (UINT)pTerrainAttribute->GetWidth();
			uiHeight = (UINT)pTerrainAttribute->GetHeight();
			return;
		}
	}

	//for(pos = m_vTerrainAttributes.begin();pos!=m_vTerrainAttributes.end();++pos)
	//{
	//	pTerrainAttribute = (SPTerrainAttribute*)*pos;
	//	if(pTerrainAttribute && uiMapID == (UINT)pTerrainAttribute->GetMapID())
	//	{
	//		uiWidth = (UINT)pTerrainAttribute->GetWidth();
	//		uiHeight = (UINT)pTerrainAttribute->GetHeight();
	//		return;
	//	}
	//}

	uiWidth = 0;
	uiHeight = 0;
}

#ifdef _DEBUG
void CTerrainData::Dump()
{
	//float maxCol = m_pTerrainAttribute->GetWidth()/TILE_WIDTH;
	//float maxRow = m_pTerrainAttribute->GetHeight()/TILE_HEIGHT;

	//BYTE attr=0;
	//int layer=0;

	//for(int row =0;row<maxRow;++row)
	//{
	//	for(int col=0;col<maxCol;++col)
	//	{
	//		layer = 0;
	//		m_pTerrainAttribute->GetAttrType(col,row,attr,layer);
	//		
	//		DebugPrint(TEXT("%c"),attr+'a');
	//	}
	//	_tprintf(TEXT("\n"));
	//}
}
#endif