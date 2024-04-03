#include <hash_map>
#include "PacketID.h"
#include "ItemStruct.h"

//////////////////////////////////////////////////////////////////////////
//
//


class CLootingItemSet
{
public:
	CLootingItemSet();
	~CLootingItemSet();


	int				m_iSetID;
	int				m_iTotalProb ;

	ITEM_ACC_PROB	m_ItemList[MAX_LOOTING_ITEM_SET];

	bool			SetProbAcc(int i);
	ITEMID			GetItemID();
	bool			SetItemProb(int i, ITEM_PROB tProb);
	int 			GetTotalProb();
	void Init()	;
	bool IsValid();
};

typedef hash_map<int, CLootingItemSet*> ITEM_LOOTING_SET_LIST;
typedef ITEM_LOOTING_SET_LIST::iterator	ITEM_LOOTING_SET_ITR;


//////////////////////////////////////////////////////////////////////////
///
// Looting Info 

class CLootingInfoManager
{
public:
	CLootingInfoManager(){;}
	~CLootingInfoManager();

	void Clear(){;}
	bool Init();
	void Reset();

	// Item Looting Set
	ITEMID		GetItemInLootingSet(int iSetID);
	bool		SetLootingItemSet(CLootingItemSet *pItemSet);

public:
	// 옵션 결정 팩터 정보
	ITEM_LOOTING_SET_LIST	m_ItemLootingSetList;

public:
	static CLootingInfoManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CLootingInfoManager;
		}
		return m_pInstance;
	}

private:
	static CLootingInfoManager* m_pInstance;

	CLootingInfoManager(const CLootingInfoManager&);					// 복사본 생성 방지
	CLootingInfoManager& operator=(const CLootingInfoManager&);		// 대입에 의한 생성 방지

};


#define GetLootingInfoManager()	(CLootingInfoManager::GetInstance())


