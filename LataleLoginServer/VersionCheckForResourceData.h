// VersionCheckForResourceData.h

#pragma once

#define RESOURCE_VERSION_INFO_FILE	"UPDATE.NFO"

class CVersionCheckForResourceData
{
public:
	CVersionCheckForResourceData(void);
	virtual ~CVersionCheckForResourceData(void);

	bool LoadVersionInfo(TCHAR* pszFolder);

	int CheckClientVersin(int iClientMajor,int iClientMinor);
	int CheckResourceVersion(int nCount,RES_VERSION_INFO* pVersionInfo);

	bool IsEnable(){return m_bEnable;}
	int	 GetResourceFileCount(){return (int)m_mapVersionInfo.size();}

	int GetClientVersion_Major(){return m_iMajorLow;}
	int GetClientVersion_Minor(){return m_iMinorHigh;}

private:

	bool m_bEnable;

	typedef map<string,int> mapVersionInfo;
	mapVersionInfo			m_mapVersionInfo;

	int	m_iMajorHigh;		// 1
	int m_iMajorLow;		// 257
	int m_iMinorHigh;		// 348
	int m_iMinorLow;		// 1
};
