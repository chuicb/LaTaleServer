#pragma once

enum ePetType
{
	enum_pet_type_None = 0,	//	没有宠物
	enum_pet_type_Normal,	//	正常宠物
};
enum ePetStatus
{
	enum_pet_none = 0,	//	无状态
	enum_pet_playing,	//	正常状态
	enum_pet_shop,		//	摆摊状态
	enum_pet_shop_closing,	//	宠物的商店正在关闭中
};
typedef struct _Pet_Skill
{
	int nSkillID;
	int nSkillLevel;
	_Pet_Skill()
	{
		nSkillID = 0;
		nSkillLevel = 0;
	}
}t_Pet_Skill;

//	宠物的基本属性
typedef struct _Pet_Attr
{
	//	宠物对应的物品ID
	ITEMNO m_ItemNo;
	//	宠物的类型
	ePetType m_ePetType;
	//	宠物的状态
	ePetStatus m_ePetStatus;
	//	宠物商店所在的服务器的ID
	int m_nShopInServerID;

	//	宠物名称
	char m_szName[LEN_NAME + 1];

	//	宠物的物品ID
	ITEMID m_itemID;
	//	宠物等级
	int m_nLevel;
	
	//	宠物装备在哪个格子
	int m_nSlotIndex;
	////	宠物基本属性
	//int m_nLuck;	//	幸运值
	//int m_nAtk;		//	攻击值
	//int m_nDef;		//	防御值
	//int m_nEle;		//	智力值

	//	宠物的血、魔法、现金魔法
	int m_nHp;
	int m_nSp;
	int m_nSSp;

	//	宠物的经验
	int m_nExp;
	
	//	宠物身上的金钱
	int m_nMoney;	
	_Pet_Attr()
	{
		m_ItemNo			= 0;
		m_ePetType			= enum_pet_type_None;
		m_ePetStatus		= enum_pet_none;
		m_nShopInServerID	= 0;
		memset(m_szName, 0, sizeof(m_szName));
		m_itemID			= 0;
		m_nLevel			= 0;
		//m_nLuck				= 0;		//	幸运值
		//m_nAtk				= 0;		//	攻击值
		//m_nDef				= 0;		//	防御值
		//m_nEle				= 0;		//	智力值
		m_nHp				= 0;
		m_nSp				= 0;
		m_nSSp				= 0;
		m_nExp				= 0;
		m_nMoney			= 0;	
		m_nSlotIndex		= -1;
	}
}t_Pet_Attr;

class CPet
{
public:
	CPet(void);
	~CPet(void);

public:
	//inline int GetSp()
	//{
	//	return m_nSp;
	//}
	//inline void SetSp(int nsp)
	//{
	//	m_nSp = nsp;
	//}
	//inline int GetSSp()
	//{
	//	return m_nSSp;
	//}
	////	宠物的经验
	//inline int GetExp()
	//{
	//	return m_nExp;
	//}

public:		//	宠物基本属性管理
	void SetPetAttr(t_Pet_Attr& petAttr);
	t_Pet_Attr GetPetAttr();
	void UpdatePetAttr(t_Pet_Attr& petAttr);
	size_t GetSkillCount();

public:
	void SetUserID(USERID uID);
	void SetCharID(CHARID charID);
	USERID GetUserID();
	CHARID GetCharID();

public:			//	宠物技能
	bool AddSkill(t_Pet_Skill Skill);
	bool IsLearnedSkill(t_Pet_Skill Skill);
	bool LearnSkill(t_Pet_Skill Skill);
	bool DiscardSkill(t_Pet_Skill Skill);
	bool GetSkill(size_t sIndex, t_Pet_Skill& skill);
private:
	t_Pet_Attr m_petAttr;
	//	宠物主人
	USERID m_userID;
	CHARID m_charID;

	//	宠物技能管理
	vector<t_Pet_Skill> m_vecSkillHandle;	
};
