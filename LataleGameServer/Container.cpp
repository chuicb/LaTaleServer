#include "stdafx.h"
#include "Container.h"


// 생성자
CContainer::CContainer(CONTAINER_TYPE ContainerType, UINT8 iTotalSlot)
{
	
	m_ContainerType = ContainerType;
	m_iTotalSlot = iTotalSlot;

	// 아이템 m_iTotalSlot 크기의 배열 생성
	m_pItemList = new CItem*[m_iTotalSlot];

	// valid check

	if(IsInvalid())
	{
		// 처리해 주라.
	
	}
/*
	if( !m_pItem ) 

*/
}

// 소멸자
CContainer::~CContainer()
{
	delete []m_pItemList;
}

CONTAINER_ERR CContainer::IsInvalid()
{
	if(!m_pItemList) return ITEM_LIST_INVALID;

	// 최종 정상 상태.
	return SUCCESS;
}
/*
bool CContainer::CheckSlot()
{
	// 포지션 체크
	// 위치체크
	return true;
}
*/

CONTAINER_ERR CContainer::AddItem(CItem *pItem)
{
	if(!pItem) return ADD_ITEM_FAIL; // error
	if(!Add(pItem)) return ADD_ITEM_FAIL; // 리스트에 입력 실패
	
	return AddOn(pItem); // 아이템이 입력된자체로 효과. //ex. 장비창
}


CONTAINER_ERR CContainer::AddOn(CItem *pItem)
{
	// 컨테이너의 성향에 따라서 여기를 넣을수도 안넣을 수도 있
	// 예를들어 장비창같은 경우는 AddOn 된 상태에서 효과가 발생. 

	return SUCCESS;
}

bool CContainer::GetValidSlot(UINT8 &iSlot, CItem *pItem)
{
	// 기본으로는 인벤토리용을 기준으로 한다.

	//while()// 돌면서하든 인덱스에서 뽑든
	{
	
	
	
	}
	// 최대로 넣을수 있는지 검증
	
	return 0;
	
}

//////////////////////////////////////////////////////////////////////////
// 메모리 소멸 부분이므로 주의
//

bool CContainer::RemoveItem(CItem *pItem)
{
	delete pItem;
	return true;
}

//
//////////////////////////////////////////////////////////////////////////


// 배열의 인덱스 및 각종 유효성 검사를 하고 추가
bool CContainer::Add(CItem *pItem)
{
	UINT8 iSlot = 0;

	// STACK 아이템인 경우 모든걸 검증한 상태에서  슬롯정보를 가져온다.
	// 
	// 
	if(GetValidSlot(iSlot, pItem))
	{
		if(pItem->GetStackMax() > 1)
		{

			pItem->AddCount(m_pItemList[iSlot]->GetStackNow()); // 아이템 
			RemoveItem(m_pItemList[iSlot]);

		}

		m_pItemList[iSlot] = pItem;	// 무조건 새로운 포인터를 넣고 기존걸 제거한다.

		return true;
	}

	return false;
}
/*
int CContainer::OnAdd(CItem *pItem)
{
	// 아이템 리스트에 삽입
	if(AddItem(pItem))
	{
		OnEffect(); // 효과
	}
}
*/