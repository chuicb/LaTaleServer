#pragma once 

#include "Item.h"

//////////////////////////////////////////////////////////////////////////
//
// Inventory, Figure, Bank 등의 컨테이너
//
//

enum CONTAINER_TYPE
{
	CONTAINER_INVENTORY,
	CONTAINER_FIGURE,
	CONTAINER_STORAGE,
};


// 인벤토리 카테고리 
enum INVENTORY_TYPE
{
	INVENTORY_EQUIP,
	INVENTORY_CONSUME,
	INVENTORY_ETC,
	INVENTORY_EVENT,
	INVENTORY_PET,
	INVENTORY_HOUSING,
	INVENTORY_TOTAL,
};

// 장비타입
enum EQUIP_TYPE
{


};

//Error
enum CONTAINER_ERR
{
	SUCCESS,
    SLOT_INVALID=1,
	ITEM_LIST_INVALID,
	ADD_ITEM_FAIL,
};

// 컨테이너에 속한 아텝배열 하나의 ELEMENT
class CContainer
{
public:
	CContainer(CONTAINER_TYPE ContainerType, UINT8 iTotalSlot);
	~CContainer();

	//////////////////////////////////////////////////////////////////
	//	아이템 얻기 함수 

	//////////////////////////////////////////////////////////////////
	// 아이템의 입/출력시에 가장 상위에서 호출되는 함수
	//	하위 함수들을 호출한다.
	//
	CONTAINER_ERR AddItem(CItem* pcItem);
	bool DelItem();


	

protected:

	//////////////////////////////////////////////////////////////////////////
	//
	// Member Function
	// 
	//

	/////////////////////////////////////////////////////////////////
	//아이템 지우기 함수 : 
	bool RemoveItem(CItem *pItem);//메모리 소멸

	// Valid Check
	CONTAINER_ERR IsInvalid();
    //virtual bool CheckSlot();

	// 가능한 위치를 얻는다.
	virtual bool GetValidSlot(UINT8 &iSlot, CItem *pItem); // return 값은 슬롯위치.

	// 컨테이너 안에 아이템이 안착 되었을때 효과 발생.
	virtual CONTAINER_ERR AddOn(CItem *pItem); // 어떤 아이템이 컨테이너 안으로 들어왔을때
	virtual int AddOff(){return 0;} // 어떤 아이템이 컨테이너에서 빠져나갔을때


	// 관리 리스트에 아이템 넣기/빼기 함수:
	virtual bool Add(CItem* pcItem);
	virtual bool Del(){return 0;}
	virtual bool Init()=0;




	//////////////////////////////////////////////////////////////////////////
	//
	// Member 
	// 
	//


	// Basic

	CONTAINER_TYPE	m_ContainerType; 
	CItem*			*m_pItemList;
	UINT8			m_iTotalSlot;
	
	// Index Section
	// 빈슬롯관리
	//
};



/*
// 장착

class CFigure : publid CContainer
{
public:
	CFigure();
	~CFigure();

	OnEffect(CItem *pItem);
};

class CInventory : public CContainer
{
public:	
	CInventory();
	~CInventory();

private:
	bool Init();

};
*/