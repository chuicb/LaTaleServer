// DBJobQueue.h

#error "NOT SUPPORT!!!"


/*
	([중요도][갱신빈도])
	중요도 : High,Middle,Low
	발생빈도 : 3(높음),2(중간),1(적음)

	DB 저장 목록

		PC Status	: HP(L1),SP(L1),position(L1),Level(L1),Exp(H3),Ely(H3),SkillPoint(L1)
		Item		: Equip,Consume,Pet,Housing,ETC,
		Skill		: Skill List(H1)
		QuickSlot	: Slot-SkillID/ItemID (L1)
		Quest		: Quest List(L1)
		Effect		: Buff List(L1)
		Emoticon	: Slot-Position Information(L1)
		MapEvent	: SavePoint(L1)

	Item 세분
		장비 장착/탈착			: H1
		인벤상에서 자리 이동	: H1
		인벤상에서 merge		: H1
		인벤상에서 divide		: H1
		버리기(소멸)			: H1
		창고에 저장				: H1
		창고에서 찾기			: H1
		Sell to NPC				: H2
		Buy form NPC			: H1
		Trade (PC vs PC)		: H1
		Using Item(소멸)		: H2
		Looting	(생성)			: H3

 */

#pragma once

#include <map>
#include <queue>

#define MAX_DEFAULE_DBJOBQUEUE_ENTRY	100

using namespace std;
using namespace stdext;

class CLockObject;
class CPCmain;

class CODBC4UserDB;
class CODBC4GameDB;

//namespace latale
//{

typedef void (*DBJOB_CALLBACK)(LPVOID pData);

typedef struct _DBJOBQUEUE_ENTRY
{
	UINT32	uiInstanceID;				// instanceID of Owner
	CHARID	charID;						// CharID of Owner

	int		iDBJobType;	
	DBJOB_CALLBACK lpCallbackProc;		// Callback Function

	DWORD	dwCreateTime;				// 실행 요청 시각
	DWORD	dwExpireTime;				// 실행 시각
	LPVOID	lpData;						// User Data

}DBJOBQUEUE_ENTRY,*PDBJOBQUEUE_ENTRY;

class CDBJobQueue
{
public:

	enum DBJOB_TYPE{										//(PC:rowCount)
		DBJOB_TYPE_NULL,
		WHEN_ENTERWORLD,		// 로긴
		WHEN_LEAVEWORLD,		// 로그아웃

		CHANGED_STATUS,			// 변경된 스탯만 저장
		SAVE_ALL,				// PC 스탯 + Inventroies + skill ...
		SAVE_STATUS_ONLY,		// PC의 모든 스탯 저장

		SAVE_CONTAINERS,		// Inventories(Items)		(1:N)
		SAVE_SKILL_LIST,		// 스킬 목록 저장			(1:N)
		SAVE_QUICKSLOT,			// 퀵스롯 저장				(1:1)
		SAVE_QUEST_LIST,		// 퀘스트 목록 저장			(1:N)
		SAVE_EFFECT,			// 이펙트 저장				(1:N)		
		SAVE_EMOTICON,			// 이모티콘 저장			(1:1)
	
		EXTEND_CONTAINER_INFO,	// 컨테이너 확장 정보 저장.
		UPDATE_WORLD_SHARED,	// 계정 공유 테이블 갱신. (ex. 창고/인벤화장)

		MAX_DBJOB_TYPE};

	CDBJobQueue(void);
	~CDBJobQueue(void);

	bool Init(int nDefaultQueueSize = MAX_DEFAULE_DBJOBQUEUE_ENTRY);
	void Process();

	bool AddDBJob(int iDBJobType,UINT32 uiInstanceID,CHARID charID,DWORD dwElapseTime,LPVOID lpData,DBJOB_CALLBACK lpCallback);

	// CPCMain::OnDBJobProc()에서 사용됨
	//{
		CODBC4UserDB* GetUserDB(){ return m_pUserDB; }
		CODBC4GameDB* GetGameDB(){ return m_pGameDB; }

		void SetUserDB(CODBC4UserDB* pUserDB){m_pUserDB = pUserDB;}
		void SetGameDB(CODBC4GameDB* pGameDB){m_pGameDB = pGameDB;}
	//}

private:

	CODBC4UserDB* m_pUserDB;
	CODBC4GameDB* m_pGameDB;

private:
	CLockObject m_LockObject;
	bool m_bProcessing;

	typedef queue<PDBJOBQUEUE_ENTRY>	queueDirtyList;
	queueDirtyList m_queueDirtyList;

	typedef multimap<DWORD,PDBJOBQUEUE_ENTRY> mmapDBJobList;
	mmapDBJobList m_mmapDBJobList;
	mmapDBJobList::iterator m_pos;

	static CDBJobQueue* m_pInstance;

	CDBJobQueue(const CDBJobQueue&);					// 복사본 생성 방지
	CDBJobQueue& operator=(const CDBJobQueue&);			// 대입에 의한 생성 방지

public:
	static CDBJobQueue* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CDBJobQueue;
		}
		return m_pInstance;
	}

};


//}

#define GetDBJobQueue() (CDBJobQueue::GetInstance())
