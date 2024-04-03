#pragma once

#include <hash_map>
//////////////////////////////////////////////////////////////////////////
// PC 가 가진 각종 이벤트 관련된 정보

class CFestivalHandler
{

public:
	CFestivalHandler() { Clear(); }
	~CFestivalHandler(){;}

	void Clear()
	{
		m_tmLastLoginTime = 0;
		m_iAppliedLoginEvent = 0;
	}

	time_t m_tmLastLoginTime; // 마지막 로긴 시간
	int		m_iAppliedLoginEvent;
		
};


//////////////////////////////////////////////////////////////////////////
//
// Gift Box
// 

typedef hash_map<__int64, int> GIFT_LIST;

class CGiftBox
{
public:
	CGiftBox() { Clear();}
	~CGiftBox()	{ Clear();}

	GIFT_LIST m_GiftList;

	void Clear()
	{
		m_GiftList.clear();
	}

	void SetList(int iNum, USER_GIFT tmpGift[])
	{
		Clear();
		for(int i = 0; i <iNum; ++i)
		{
#ifdef _DEBUG
			DebugPrint("Gift [%I64d, %d] \n", tmpGift[i].iGiftNO, tmpGift[i].iGiftID);
#endif
			m_GiftList.insert(GIFT_LIST::value_type(tmpGift[i].iGiftNO, tmpGift[i].iGiftID));
		}
	}

	void Remove(__int64 iGiftNO)
	{
		GIFT_LIST::iterator pos = m_GiftList.find(iGiftNO);

		if(pos != m_GiftList.end())
		{
			m_GiftList.erase(pos);
		}
	}

	int GetGiftID(__int64 iGiftNO)
	{
		GIFT_LIST::iterator pos = m_GiftList.find(iGiftNO);
		
		if(pos != m_GiftList.end())
		{
			return (*pos).second;
		}
		return 0;
	}

private:

};
