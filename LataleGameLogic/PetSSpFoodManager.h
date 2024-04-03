#pragma once

typedef struct _Pet_Food
{
	ITEMID  itemID;
	int		nCanAddSsp;
	_Pet_Food()
	{
		itemID = 0;
		nCanAddSsp = 0;
	}
}t_Pet_Food;

class CPetSSpFoodManager
{
public:
	CPetSSpFoodManager(void);
	~CPetSSpFoodManager(void);
public:
	static CPetSSpFoodManager* Instance()
	{
		if (g_PetSspFoodManager == NULL)
		{
			g_PetSspFoodManager = new CPetSSpFoodManager;
		}
		return g_PetSspFoodManager;
	}
	bool LoadFromLDT();
public:
	void AddPetFood(t_Pet_Food petFood);
	int GetPetFoodSsp(ITEMID itemID);
private:
	static CPetSSpFoodManager* g_PetSspFoodManager;
	vector<t_Pet_Food> m_vecPetFood;
};
