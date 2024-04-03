// VersionCheckForResourceData.cpp

#include "StdAfx.h"
#include "VersionCheckForResourceData.h"
#include "../LataleMapLoader/LataleVersionDef.h"

CVersionCheckForResourceData::CVersionCheckForResourceData(void) : m_bEnable(false)
{
	m_iMajorHigh = 0;				// 1
	m_iMajorLow = VER_MAJOR;		// 257
	m_iMinorHigh = VER_MINOR;		// 348
	m_iMinorLow = 0;				// 1
}

CVersionCheckForResourceData::~CVersionCheckForResourceData(void)
{
	m_mapVersionInfo.clear();
}

bool CVersionCheckForResourceData::LoadVersionInfo(TCHAR* pszFolder)
{
	if(!pszFolder)
		return false;

	TCHAR szVersionInfoFile[MAX_PATH];
	int iLen = (int)_tcslen(pszFolder);

	if(pszFolder[iLen-1] != '\\' && pszFolder[iLen-1] != '/')
	{
		_stprintf(szVersionInfoFile,"%s\\%s",pszFolder,RESOURCE_VERSION_INFO_FILE);
	}
	else
		_stprintf(szVersionInfoFile,"%s%s",pszFolder,RESOURCE_VERSION_INFO_FILE);

	TCHAR* pszSesion = "Resource";
	TCHAR szEntry_Version[MAX_PATH];
	TCHAR szEntry_FileName[MAX_PATH];

	// resource version information
	//{
		int iResourceCount = 0;

		iResourceCount = GetPrivateProfileInt(pszSesion,"ResourceCount",iResourceCount,szVersionInfoFile);

		if(0 == iResourceCount)
		{
			ErrorLog("NOT FOUND AND INVALID FORMAT : ResourceVersionInfoFilePath=[%s]\n",szVersionInfoFile);
			return false;
		}

		if(MAX_RESOURCE_FILE_COUNT < iResourceCount)
		{
			ErrorLog("MAX_RESOURCE_FILE_COUNT < iResourceCount(%d)\n",iResourceCount);
			return false;
		}

	#ifdef _DEBUG
		DebugPrint("----------------------------------------------------------------------\n");
		DebugPrint("ResourceCount=[%d] : [%s]\n",iResourceCount,szVersionInfoFile);
	#endif

		int iVersion = 0;
		TCHAR szFileName[MAX_PATH];

		for(int i=1;i<=iResourceCount;++i)
		{
			_stprintf(szEntry_Version,"%d_Version",i);
			_stprintf(szEntry_FileName,"%d_FileName",i);

			iVersion = GetPrivateProfileInt(pszSesion,szEntry_Version,-1,szVersionInfoFile);
			if(iVersion < 0)
			{
				ErrorLog("%d/%d : iVersion(%d) < 0\n",i,iResourceCount,iVersion);
				return false;
			}
			GetPrivateProfileString(pszSesion,szEntry_FileName,"",szFileName,MAX_PATH,szVersionInfoFile);

			_tcsupr(szFileName);

			m_mapVersionInfo.insert(pair<string,int>(szFileName,iVersion));
	#ifdef _DEBUG
			DebugPrint(";\n%s=%d\n%s=%s\n",szEntry_Version,iVersion,szEntry_FileName,szFileName);
	#endif

		}

	#ifdef _DEBUG
		DebugPrint("----------------------------------------------------------------------\n");
	#endif

	//}

	// Client version information
	//{
		pszSesion = "LaTaleClient";

		m_iMajorHigh = GetPrivateProfileInt(pszSesion,"VersionMajorHigh",m_iMajorHigh,szVersionInfoFile);
		m_iMajorLow = GetPrivateProfileInt(pszSesion,"VersionMajorLow",m_iMajorLow,szVersionInfoFile);
		m_iMinorHigh = GetPrivateProfileInt(pszSesion,"VersionMinorHigh",m_iMinorHigh,szVersionInfoFile);
		m_iMinorLow = GetPrivateProfileInt(pszSesion,"VersionMinorLow",m_iMinorLow,szVersionInfoFile);
	//}

	m_bEnable = true;

	return true;
}

// 2007-8-21 이전
//		클라이언트버전	>= 서버버전 : OK
//						<			: NEED Patch
//		nCount  불일치				: NEED Patch
//
// 2007-8-21 : greater than 방식에서 equal 방식으로 수정(모든 버전 정보가 일치해야만 통과하는 방식으로)
//
// return value : >=0 (클라이언트가 상위 또는 동일 버전,버전 확인 통과), <0 (패치 필요)
//		-1 : need patch of resource
//		-2 : need patch of client
int CVersionCheckForResourceData::CheckResourceVersion(int nCount,RES_VERSION_INFO* pVersionInfo)
{
	if(!m_bEnable)
	{
		// 리소스 버전 체크 기능 미사용
		return 0;
	}


	// 리소스 버전 정보가 정확히 일치해야만 통과

	if(nCount != (int)m_mapVersionInfo.size())
		return -1;

	mapVersionInfo::iterator pos;

	for(int i=0;i<nCount;++i)
	{
		if(pVersionInfo[i].szFile)
		{
			_tcsupr(pVersionInfo[i].szFile);

			pos = m_mapVersionInfo.find(pVersionInfo[i].szFile);
			if(pos == m_mapVersionInfo.end())
			{
				// not found!!!
				return -1;
			}

			if((*pos).second != pVersionInfo[i].iVersion)
			{
				return -1;
			}
		}
		//else
		//	return -1;
	}

	return 0;
}

// 2007-8-21 : greater than 방식에서 equal 방식으로 수정(모든 버전 정보가 일치해야만 통과하는 방식으로)
//		0 : success
//		-2 : need patch of client
int CVersionCheckForResourceData::CheckClientVersin(int iClientMajor,int iClientMinor)
{
	if(!m_bEnable)
	{
		// 리소스 버전 체크 기능 미사용
		return 0;
	}

	if(iClientMajor != m_iMajorLow || iClientMinor != m_iMinorHigh)
	{	
		return -2;
	}

	return 0;
}

