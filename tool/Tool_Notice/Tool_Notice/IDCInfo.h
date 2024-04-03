#pragma once

class CTreeListCtrl;

#define IDCINFO_MAX_IDC				30
#define IDCINFO_MAX_WORLD			10
#define IDCINFO_MAX_CHANNEL			20

#define IDCINFO_MAX_LEN_NAME		40
#define IDCINFO_MAX_LEN_IP			20

typedef struct _TAG_INFO_CHANNEL 
{
	int				iChannelID;							// 채널 ID
	TCHAR			szName[IDCINFO_MAX_LEN_NAME];		// 채널명
	TCHAR			szIP[IDCINFO_MAX_LEN_IP];			// 채널 ip address
	int				iPort;								// 채널 port
}INFO_CHANNEL;

typedef struct _TAG_INFO_WORLD
{
	int				nChannelCount;							// 월드내의 채널 수
	int				iWorldID;								// 월드 ID
	TCHAR			szWorldName[IDCINFO_MAX_LEN_NAME];		// 월드명
	INFO_CHANNEL	vChannelList[IDCINFO_MAX_CHANNEL];		// 월드 소속 채널 목록
}INFO_WORLD;

typedef struct _TAG_INFO_IDC
{
	int				nWorldCount;							// IDC내의 월드 수
	int				iIDC_ID;								// IDC ID
	TCHAR			szIDCName[IDCINFO_MAX_LEN_NAME];		// IDC 명
	INFO_CHANNEL	vIDCList[IDCINFO_MAX_WORLD];			// IDC내의 월드 목록
	TCHAR			szIP[IDCINFO_MAX_LEN_IP];				// IDC내의 ToolServer정보
	int				iPort;

	HTREEITEM		hTreePos;
}INFO_IDC;


extern int 	g_nIDCCount;
extern INFO_IDC	g_infoIDC[];

class CIDCInfo
{
public:
	CIDCInfo(void);
	~CIDCInfo(void);

	bool Init();
	void Exit();

	bool Load(TCHAR* pszInfoFile);
	bool LoadIniFile(TCHAR* pszInfoFile);

	bool Iterate(CTreeListCtrl* pTreeCtrl);
	void CheckAll(CTreeListCtrl* pTreeCtrl,BOOL bValue = TRUE);
	void InverseAllCheckState(CTreeListCtrl* pTreeCtrl);
};
