#pragma once

#include <vector>
#include <hash_map>

using namespace std;

class SPCharacterAttack;
class SPMonsterAttack;
class SPCharacterBeAttacked;
class SPMonsterBeAttacked;
class SPAttack;

enum OBJECT_TYPE;
enum ANIMATION_INDEX;
enum FACING;
enum MONSTER_INDEX;

typedef struct _File_Header
{
	unsigned int uTotalsize;
	unsigned int uIndexStartOffset;
	unsigned int uDataStartOffset;
	unsigned int uIndexCount;
}t_File_Header;

//	index struct For Write To Buffer
typedef struct _Index_struct
{
	_Index_struct()
	{
		uIndex			= 0;
		uStartOffset	= 0;	//	Data start offset
		uEndOffSet		= 0;	//	data end offset
	}
	unsigned int uIndex;
	unsigned int uStartOffset;
	unsigned int uEndOffSet;
}t_Index_struct;


typedef struct _c_Attack
{
	unsigned int				m_uiAniIndex;
	int							m_nAttackPointNum;
	float						m_fCallTickTime;		
	float						m_fAccumulateTime;
	int							m_iAttackType;
	size_t						m_nVecSize;
}t_c_Attack;

typedef struct _c_Be_Attacked
{
	unsigned int		m_uiAniIndex;  
	int					m_nTotalFrame;	
	float				m_fAccumulateTime;
	size_t				m_nVecSize;
}t_c_Be_Attacked;

typedef struct _m_Be_Attacked
{
	unsigned int		m_uiAniIndex;  
	int					m_nTotalFrame;	
	float				m_fAccumulateTime;
	MONSTER_INDEX		m_nMonsterSizeIndex;
	size_t				m_nVecSize;
}t_m_Be_Attacked;

class SPBattleLoaderLocal
{
public:
	SPBattleLoaderLocal(void);
	~SPBattleLoaderLocal(void);
public:
	bool AllocBuffer();
	void DeAllocBuffer();

	//	write Index Buffer and Data Buffer to theFile
	bool WriteFileLocal(const TCHAR* pszDesFileName);
public:
	bool LoadBattleFile(const TCHAR* pszFileName);

	//	write SPBattleCluster's data to buffer
	bool WriteBattleToBuffer();

protected:	
	bool WriteCharacterAttackToBuffer(BYTE *pBuffer, unsigned int ubufsize,  \
		SPCharacterAttack *pAttackInfo, unsigned int &uCurDataSize);

	bool ReadCharacterAttackToMap(BYTE *pBuffer, unsigned int ubufsize, unsigned int uiAniIndex);

	//	write SPAttack
	bool WriteSPAttackToBuffer(BYTE *pBuffer, unsigned int ubufsize,  \
		SPAttack *pAttackInfo, unsigned int &uCurDataSize);

	bool ReadSpAttackToMap(BYTE *pBuffer, unsigned int ubufsize, SPAttack *pAttackInfo, unsigned int& udatasize);

	//	write SPCharacterBeAttacked
	bool WriteSPCharacterBeAttackedToBuffer(BYTE *pBuffer, unsigned int ubufsize,  \
		SPCharacterBeAttacked *pCBAtk, unsigned int &uCurDataSize);
	bool ReadSPCharacterBeAttackedToMap(BYTE *pBuffer, unsigned int ubufsize, unsigned int uiAniIndex);

	//	write SPMonsterAttack
	bool WriteSPMonsterAttackToBuffer(BYTE *pBuffer, unsigned int ubufsize,  \
		vector< SPMonsterAttack >& vecMonsterAttack, unsigned int &uCurDataSize);
	bool ReadSPMonsterAttackToMap(BYTE *pBuffer, unsigned int ubufsize, unsigned int uiClassID);

	// write SPMonsterBeAttacked
	bool WriteSPMonsterBeAttackedToBuffer(BYTE *pBuffer, unsigned int ubufsize,  \
		vector< SPMonsterBeAttacked >& vecMonsterAttack, unsigned int &uCurDataSize);
	bool ReadSPMonsterBeAttackedToMap(BYTE *pBuffer, unsigned int ubufsize, unsigned int uiClassID);

private:
	BYTE *m_pData;
	unsigned int m_DataOffset;
	unsigned int m_DataTotalSize;

	BYTE *m_pIndex;
	unsigned int m_IndexOffset;
	unsigned int m_IndexTotalSize;
};
