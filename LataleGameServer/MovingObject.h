#pragma once

#include "baseentity.h"
#include "MovingParam.h"

#include "../LataleGameLogic/SynchRegion.h"
#include "./BaseAbility.h"

enum STATE;
enum GOB_STATE_TYPE;
class SPGOBCoordPhysics;

#include "SessionContext.h"

class CMovingObject : public CBaseEntity
{
public:
	CMovingObject(void);
	virtual ~CMovingObject(void);

protected:
	UINT					m_uiRegionID;
	SPGOBCoordPhysics*		m_pkCoordPhysics;
	GOB_STATE_TYPE			m_State;
	UINT32					m_uiIndunID;

	CSessionContext*			m_pSocketContext;

public:

	DISTANCE GetDistance(CMovingObject* pPC);

	UINT GetStageID()
	{
		if(!m_pkCoordPhysics) 
		{
			assert(m_pkCoordPhysics);
			return 0;
		}
		return m_pkCoordPhysics->GetCurStageID();
	}
	UINT GetMapGroupID()
	{
		if(!m_pkCoordPhysics) 
		{
			assert(m_pkCoordPhysics);
			return 0;
		}
		return m_pkCoordPhysics->GetCurMapGroupID();
	}
	void SetStageID(UINT uiStageID)
	{
		if(!m_pkCoordPhysics) 
		{
			assert(m_pkCoordPhysics);
			return;
		}
		m_pkCoordPhysics->SetCurStageID(uiStageID);
	}
	void SetMapGroupID(UINT uiMapID)
	{
		if(!m_pkCoordPhysics) 
		{
			assert(m_pkCoordPhysics);
			return;
		}
		m_pkCoordPhysics->SetCurMapGroupID(uiMapID);
	}
	
	void SetFirstAction()
	{
		if(!m_pkCoordPhysics) 
		{
			assert(m_pkCoordPhysics);
			return;
		}
		m_pkCoordPhysics->SetFirstAction();
	}

	UINT GetRegionID(){return m_uiRegionID;}
	void SetRegionID(UINT uiRegionID){m_uiRegionID = uiRegionID;}

	virtual float GetPosX() {return m_pkCoordPhysics->GetPosX();}
	virtual float GetPosY() {return m_pkCoordPhysics->GetPosY();}
	//int GetDirection(){return m_pkCoordPhysics->GetDirection();}
	//void SetDirection(int dir){m_pkCoordPhysics->SetDirection((enum FACING)dir);}

	virtual FACING GetFacing(){return m_pkCoordPhysics->GetDirection();}
	virtual void SetFacing(FACING facing){return m_pkCoordPhysics->SetDirection(facing);}
	
	bool IsMoving(){ return (GOB_STATE_WALK <= GetState())?true:false;}

////////////////////////////////////////////////////////////////////////////////////////////////////
//{
	virtual UINT64 GetCurAction()
	{
		if(!m_pkCoordPhysics) 
		{
			assert(m_pkCoordPhysics);
			return 0;
		}
		return m_pkCoordPhysics->GetCurAction();
	}
	virtual bool SetAction(UINT64 uiAction, bool bSendPacket = true)
	{
		//UNREFERENCED_PARAMETER(eSeqIndex);
		UNREFERENCED_PARAMETER(bSendPacket);

		if(!m_pkCoordPhysics) 
		{
			assert(m_pkCoordPhysics);
			return false;
		}
		m_pkCoordPhysics->SetAction(uiAction);
		return true;
	}
	GOB_STATE_TYPE GetState()
	{
		if(!m_pkCoordPhysics) 
		{
			assert(m_pkCoordPhysics);
			return GOB_STATE_NULL;
		}
		return m_pkCoordPhysics->GetCurState();
	}

	virtual bool GetPosInfo(LT_POSITION* pPosInfo);
	virtual void SetPosInfo(const LT_POSITION& posInfo);

	virtual bool Init(void);
	virtual void Exit(void){}

	virtual void Process(const float& fElapsedTime);		// unit = second

	void Synch(UINT uiPosX,UINT uiPosY,bool bMapGroupChanged = false);
	void EnterMap(UINT uiStageID,UINT uiMapGroupID,UINT uiPosX,UINT uiPosY, UINT32 uiIndunID);
	void BroadCastInsight(UINT uiStageID,UINT uiMapGroupID,UINT32 uiRegionID, UINT32 uiIndunID);
	void LeaveMap(UINT uiStageID,UINT uiMapGroupID,UINT uiPosX,UINT uiPosY, UINT32 uiIndunID);

	SPGOBCoordPhysics* GetCoordPhysics() {return m_pkCoordPhysics;}

	virtual void SendSynchPacket(CSessionContext* /*pSessionContext*/,const PACKETID& /*packetID*/){assert(false && "ERROR : Define SendSynchPacket()");}

	UINT32 GetSessionID(){if(!m_pSocketContext) return 0; return m_pSocketContext->GetSessionID();}
	CSessionContext* GetSocketContext() {return m_pSocketContext;}
#pragma warning(disable:4311)
	void SetSocketContext(CSessionContext* pSessionContext){::InterlockedExchange(reinterpret_cast<LPLONG>(&m_pSocketContext),(LONG)pSessionContext);};
#pragma warning(default:4311)

	void SendInsightPacket2(CSessionContext* pSessionContext,OBJECT_LIST& vTemp,UINT32 uiExcludeID);
	void SendOutofsightPacket(CSessionContext* pSessionContext,OBJECT_LIST& vTemp,UINT32 uiExcludeID);

	// 2007.05.21 dhpark 인던아이디 관련. 인던아이디를 싱크맵에 들어가는 모든 객체에 기본으로 넣는 구조로 변경합니다.
	void SetIndunID(UINT32 uiIndunID) { m_uiIndunID = uiIndunID; }
	UINT32 GetIndunID() { return m_uiIndunID; }

	void SetCounter(int iCounterMaskingType);
	void UnsetCounter(int iCounterMaskingType);
	bool IsSetCounter(int iCounterMaskingType);
	void InitCounter(int iCounterMaskingType);
	int	 GetCounter(COUNTER eCounter);

private:
	CCounter		m_CounterStatus;



//}
////////////////////////////////////////////////////////////////////////////////////////////////////
};
