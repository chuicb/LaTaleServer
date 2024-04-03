
#pragma once

class CMOBAI;
class CMOBAIMelee;
class CMOBAITrap;

class CMOBAITrap2 : public CMOBAITrap
{
public:
	CMOBAITrap2(CMonster* pkMonster);
	virtual ~CMOBAITrap2();

	virtual void Process(float fElapsedTime);

protected:
	virtual void OnStateIdle();
	virtual bool IsEnemyScan();

};