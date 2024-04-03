// MapManager.h

#pragma once

class CMapManager;
class CStageSetting;

typedef struct _TimeSeq
{
	UINT32		uiTimeBegin;			// 1810表示18:10
	UINT32		uiTimeEnd;
} t_TimeSeq;

// 地图的设置
class CMapSetting
{
public:
	CMapSetting();
	virtual ~CMapSetting();
	void Clear();
	bool CheckOpenOfTime(UINT32 t);
public:
	UINT32				m_uiCheckTime;			// 是否检查时间
	t_TimeSeq			m_tTime1;				// 时间1
	t_TimeSeq			m_tTime2;
	t_TimeSeq			m_tTime3;
	t_TimeSeq			m_tTime4;
	t_TimeSeq			m_tTime5;
	UINT32				m_uiMaxNum;				// 地图的最大人数限制
	std::string			m_strName;
	UINT32				m_uiJumpStageID;		// 跳转的场景id
	UINT32				m_uiJumpMapGroupID;		// 跳转的mapgroupid
	UINT32				m_uiJumpMapID;			// 时间关系以后，玩家被踢出来地图位置
	UINT32				m_uiJumpMapX;
	UINT32				m_uiJumpMapY;
	UINT32				m_uiNoticeItem;			// 是否发送消息公告道具被玩家得到
	UINT32				m_uiItemPublicFlag;		// 道具是否是全局掉落
	UINT32				m_uiNoticeItemSet;		// 公告消息ID

	UINT32				m_uiStageID;			// 地图的场景id
	UINT32				m_uiMapID;				// 地图的map id

	friend class CMapManager;
	friend class CStageSetting;
};

// 场景的设置
class CStageSetting
{
public:
	CStageSetting();
	virtual ~CStageSetting();
	void Clear();
public:
private:
	std::vector<CMapSetting*>	m_vecMapSettings;
	UINT32						m_uiStageID;
	UINT32						m_uiCheckTime;			// 是否检查时间

	friend class CMapManager;
};

typedef map<UINT, CStageSetting*>				STL_CStageSetting;
typedef map<UINT, CStageSetting*>::iterator		STL_CStageSetting_i;
typedef map<UINT, CStageSetting*>::value_type	STL_CStageSetting_vt;
typedef pair<STL_CStageSetting_i, bool>			STL_CStageSetting_pr;

class CMapManager
{
public:
	CMapManager(void);
	virtual ~CMapManager(void);

	bool Init();
	bool LoadMaps(TCHAR* pszDir,TCHAR* pszStageInfoFile);
	bool LoadStage(TCHAR* pszDir,SPStage* pStage = NULL);
	bool SetInfo(CMapSetting* pMapSetting);
	CStageSetting* FindStage(UINT32 uiStageID);
	CMapSetting* FindMapSetting(UINT32 uiStageID, UINT32 uiMapID);
	bool GetItemPublicFlag(UINT32 uiStageID, UINT32 uiMapGroupID);
	void Process();
private:

	static CMapManager* m_pInstance;

	CMapManager(const CMapManager&);				// 汗荤夯 积己 规瘤
	CMapManager& operator=(const CMapManager&);		// 措涝俊 狼茄 积己 规瘤

public:
	static CMapManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CMapManager;
		}
		return m_pInstance;
	}

	STL_CStageSetting		m_stlStageSetting;
};

#define GetMapManager() (CMapManager::GetInstance())
