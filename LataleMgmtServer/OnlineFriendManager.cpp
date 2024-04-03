// OnlineFriendManager.cpp

#include "StdAfx.h"
#include "OnlineFriendManager.h"

COnlineFriendManager* COnlineFriendManager::m_pInstance = NULL;


COnlineFriendManager::COnlineFriendManager(void)
{
}

COnlineFriendManager::~COnlineFriendManager(void)
{
	Exit();
}

bool COnlineFriendManager::Init()
{
	return true;
}

bool COnlineFriendManager::Exit()
{
	CGuardLock guard(&m_LockObject);

	setCharIDList* pSet = NULL;
	hmOnlineFriendList::iterator pos = m_hmList_CharID.begin();
	while(pos != m_hmList_CharID.end())
	{
		pSet = (*pos).second;
		pSet->clear();
		SAFE_DELETE(pSet);
		++pos;
	}
	m_hmList_CharID.clear();

	setCharIDList* pSet2 = NULL;
	hmOnlineFriendList::iterator pos2 = m_hmList_FriendCharID.begin();
	while(pos2 != m_hmList_FriendCharID.end())
	{
		pSet2 = (*pos2).second;
		pSet2->clear();
		SAFE_DELETE(pSet2);
		++pos2;
	}
	m_hmList_FriendCharID.clear();

	return true;
}

// 1. <charID,friendCharID> 목록에 등록
// 2. <friendCharID,charID>에 등록
int COnlineFriendManager::Register(UINT32 uiCharID,UINT32 friendCharIDs[],int nCount)
{
	CGuardLock guard(&m_LockObject);

	bool bExist = false;
	setCharIDList* pSet = NULL;
	setCharIDList* pSet2 = NULL;
	hmOnlineFriendList::const_iterator pos2;

	hmOnlineFriendList::const_iterator pos = m_hmList_CharID.find(uiCharID);
	if(pos != m_hmList_CharID.end())
	{
		pSet = (*pos).second;

		// 기존 목록 삭제
		//{
			setCharIDList::const_iterator pos = pSet->begin();
			for(;pos != pSet->end();++pos)
			{
				// <friendCharID,charID> 목록에서 charID를 삭제
				pos2 = m_hmList_FriendCharID.find(*pos);
				if(pos2 != m_hmList_FriendCharID.end())
				{
					pSet2 = (*pos2).second;
					if(pSet2)
					{
						pSet2->erase(uiCharID);
					}
				}
			}
		//}

		pSet->clear();

		bExist = true;
	}
	else
	{
		pSet = new setCharIDList;
		if(pSet)
			m_hmList_CharID.insert(hmOnlineFriendList::value_type(uiCharID,pSet));
	}

	for(int i=0;i<nCount;++i)
	{
		pSet->insert(friendCharIDs[i]);

		pSet2 = _FindFrom(m_hmList_FriendCharID,friendCharIDs[i]);
		if(pSet2)
		{
			pSet2->insert(uiCharID);
		}
		else
		{
			SC_ERROR("pSet2 == NULL\n");
			return -1;
		}
	}

	return 0;
}

COnlineFriendManager::setCharIDList* COnlineFriendManager::_FindFrom(hmOnlineFriendList& hmList,UINT32 uiCharID)
{
	setCharIDList* pSet = NULL;

	hmOnlineFriendList::const_iterator pos = hmList.find(uiCharID);
	if(pos == hmList.end())
	{
		pSet = new setCharIDList;
		if(pSet)
		{
			hmList.insert(hmOnlineFriendList::value_type(uiCharID,pSet));
		}
	}
	else
	{
		pSet = (*pos).second;
	}

	return pSet;
}

// 1. <charID,friendCharID> 목록에서 삭제
// 2. <friendCharID,charID>에서 삭제
int COnlineFriendManager::Unregister(UINT32 uiCharID)
{
	CGuardLock guard(&m_LockObject);

	setCharIDList* pSet = NULL;
	setCharIDList* pSet2 = NULL;

	hmOnlineFriendList::iterator pos = m_hmList_CharID.find(uiCharID);
	if(pos != m_hmList_CharID.end())
	{
		pSet = (*pos).second;
		if(pSet)
		{
			hmOnlineFriendList::iterator pos3;

			setCharIDList::const_iterator pos2 = pSet->begin();
			for(;pos2 != pSet->end();++pos2)
			{
				// <friendCharID,charID> 목록에서 charID를 삭제
				pos3 = m_hmList_FriendCharID.find(*pos2);
				if(pos3 != m_hmList_FriendCharID.end())
				{
					pSet2 = (*pos3).second;
					if(pSet2)
					{
						pSet2->erase(uiCharID);
					}
				}
			}

			pSet->clear();
			SAFE_DELETE(pSet);
		}

		m_hmList_CharID.erase(pos);

		return 0;
	}

	return -1;
}

// 친구 추가로 관리 목록상에 추가
int  COnlineFriendManager::Add(UINT32 uiCharID,UINT32 uiFriendCharID)
{
	CGuardLock guard(&m_LockObject);

	setCharIDList* pSet = _FindFrom(m_hmList_CharID,uiCharID);
	if(!pSet)
	{
		SC_ERROR("pSet == NULL\n");
		return -1;
	}

	pSet->insert(uiFriendCharID);

	// <friendCharID,charID> 목록에 charID를 추가
	//{
		pSet = _FindFrom(m_hmList_FriendCharID,uiFriendCharID);
		if(pSet)
		{
			pSet->insert(uiCharID);
		}
		else
		{
			SC_ERROR("pSet2 == NULL\n");
			return -1;
		}
	//}

	return 0;
}

// 친구 삭제로 관리 목록상에서 삭제
int COnlineFriendManager::Delete(UINT32 uiCharID,UINT32 uiFriendCharID)
{
	CGuardLock guard(&m_LockObject);

	setCharIDList* pSet = NULL;
	hmOnlineFriendList::iterator pos = m_hmList_CharID.find(uiCharID);
	if(pos != m_hmList_CharID.end())
	{
		pSet = (*pos).second;
		if(pSet)
			pSet->erase(uiFriendCharID);
	}

	// <friendCharID,charID> 목록에 charID를 삭제
	//{
		pos = m_hmList_FriendCharID.find(uiFriendCharID);
		if(pos != m_hmList_FriendCharID.end())
		{
			pSet = (*pos).second;
			if(pSet)
			{
				pSet->erase(uiCharID);

				if(pSet->empty())
				{
					pSet->clear();
					SAFE_DELETE(pSet);
					m_hmList_FriendCharID.erase(pos);
				}
			}
		}
	//}

	return 0;
}

// uiCharID의 friendCharID 목록을 얻음
COnlineFriendManager::setCharIDList* COnlineFriendManager::GetFriendCharIDs(UINT32 uiCharID)
{
	if(m_hmList_CharID.empty())
		return NULL;

	CGuardLock guard(&m_LockObject);

	setCharIDList* pSet = NULL;
	hmOnlineFriendList::iterator pos = m_hmList_CharID.find(uiCharID);
	if(pos != m_hmList_CharID.end())
	{
		pSet = (*pos).second;
		return pSet;
	}

	return NULL;
}

// uiFriendCharID의 charID 목록을 얻음(해당 uiFriendCharID를 친구로 등록해 놓은 charID 목록으로 NOTI 타켓이됨)
COnlineFriendManager::setCharIDList* COnlineFriendManager::GetCharIDs(UINT32 uiFriendCharID)
{
	if(m_hmList_FriendCharID.empty())
		return NULL;

	CGuardLock guard(&m_LockObject);

	setCharIDList* pSet = NULL;
	hmOnlineFriendList::iterator pos = m_hmList_FriendCharID.find(uiFriendCharID);
	if(pos != m_hmList_FriendCharID.end())
	{
		pSet = (*pos).second;
		return pSet;
	}

	return NULL;
}

// uiCharID_Target이 uiCharID의 친구 목록에 존재하는가?
bool COnlineFriendManager::IsFriend(UINT32 uiCharID_Target,UINT32 uiCharID)
{
	if(m_hmList_CharID.empty())
		return NULL;

	CGuardLock guard(&m_LockObject);

	//1. uiCharID의 친구 목록 얻기
	setCharIDList* pSet = NULL;
	hmOnlineFriendList::iterator pos = m_hmList_CharID.find(uiCharID);
	if(pos == m_hmList_CharID.end())
	{
		return false;
	}

	//2. 친구 목록에 uiCharID_Target이 존재하는가?
	pSet = (*pos).second;
	if(!pSet) return false;

	setCharIDList::iterator pos2 = pSet->find(uiCharID_Target);
	if(pos2 == pSet->end())
	{
		return false;
	}
#ifdef _DEBUG
	if(uiCharID_Target != (*pos2))
	{
		assert(false && "IsFriend() : System Error");
	}
#endif

	return true;
}

void COnlineFriendManager::Dump()
{
#ifdef _DEBUG

	CGuardLock guard(&m_LockObject);

	DebugPrint("==============================================\n");
	{
		setCharIDList* pSet = NULL;
		hmOnlineFriendList::iterator pos = m_hmList_CharID.begin();

		DebugPrint("hmList_CharID [%d] : \n",m_hmList_CharID.size());

		while(pos != m_hmList_CharID.end())
		{
			pSet = (*pos).second;
			if(pSet)
			{
				DebugPrint("\t %d(%d) : (",(*pos).first,pSet->size());

				setCharIDList::const_iterator pos2 = pSet->begin();
				for(;pos2 != pSet->end();++pos2)
				{
					DebugPrint("%d,",(*pos2));
				}
				DebugPrint(")\n");
			}

			++pos;
		}
	}

	{
		setCharIDList* pSet = NULL;
		hmOnlineFriendList::iterator pos = m_hmList_FriendCharID.begin();

		DebugPrint("hmList_FriendCharID [%d] : \n",m_hmList_FriendCharID.size());

		while(pos != m_hmList_FriendCharID.end())
		{
			pSet = (*pos).second;
			if(pSet)
			{
				DebugPrint("\t %d(%d) : (",(*pos).first,pSet->size());

				setCharIDList::const_iterator pos2 = pSet->begin();
				for(;pos2 != pSet->end();++pos2)
				{
					DebugPrint("%d,",(*pos2));
				}
				DebugPrint(")\n");
			}

			++pos;
		}
	}
	DebugPrint("----------------------------------------------\n");

#endif
}