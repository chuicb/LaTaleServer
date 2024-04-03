#pragma once

class CMovingParam
{
public:
	friend class CMovingObject;

	CMovingParam(void);
	virtual ~CMovingParam(void);

	float GetDistance(CMovingParam* pParam);
	float GetDistance2(CMovingParam* pParam);

protected:
	float m_fPosX;
	float m_fPosY;
	float m_fVelocityX;
	float m_fVelocityY;
	float m_fAccelX;
	float m_fAccelY;
	int m_iDirection;
	int m_iLayerID;
};
