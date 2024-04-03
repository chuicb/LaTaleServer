
#pragma once

class CMOBAI;
class CMOBAIMelee;

class CMOBAIDummy : public CMOBAIMelee
{
public:
	CMOBAIDummy(CMonster* pkMonster);
	virtual ~CMOBAIDummy();

	virtual void ChangeState(AI_STATE eState)	{}
	virtual void Process(float fElapsedTime);

protected:
	virtual void OnStateIdle();

};