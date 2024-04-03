
#pragma once

class CMOBAI;
class CMOBAIMelee;

class CMOBAIFly : public CMOBAIMelee
{
public:
	CMOBAIFly(CMonster* pkMonster, bool bFirstAttack = true);
	virtual ~CMOBAIFly();

protected:
	virtual void OnStateIdle();

	virtual void SetIdleAction();
	virtual bool CheckTrace();
	virtual void CheckTraceAction(unsigned int uiDirection);
	virtual bool CheckRetreat();
};