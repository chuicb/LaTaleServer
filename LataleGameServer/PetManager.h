#pragma once

class CPC;
class CPet;
#include ".\pet.h"

class CPetManager
{
public:
	CPetManager(void);
	~CPetManager(void);
public:
	void SetPC(CPC* pPC);
	CPC* GetPC(CPC* pPC);
public:
	bool AddPet(t_Pet_Attr& petAttr);
	CPet* GetPet(ITEMNO itemNo);	
	size_t GetPetCount();
	int  RemovePet(CPet* pPet);
	void ClearPet();
	bool GetPetAttr(UINT8 uSlotIndex, t_PetAttr_Info &tpetAttr, ITEMNO& itemNo);
private:
	//	拥有该宠物管理类的玩家
	CPC* m_pParent;	
	map<ITEMNO, CPet*> m_mapPetManager;
};
