
#pragma once

class CMOBAI;
class CMOBAIMelee;

class CMOBAITrap : public CMOBAIMelee
{
public:
	CMOBAITrap(CMonster* pkMonster);
	virtual ~CMOBAITrap();

	virtual void SetMOBAIInfo(MOBAI_INFO& info);
	virtual void Process(float fElapsedTime);

protected:
	virtual void OnStateIdle();
	virtual void OnStateBattle();

protected:
	bool m_bAttackSwap;
};