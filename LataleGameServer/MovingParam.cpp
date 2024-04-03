#include "StdAfx.h"
#include <cmath>
#include "movingparam.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

CMovingParam::CMovingParam(void) :
		m_fPosX(0.f),
		m_fPosY(0.f),
		m_fVelocityX(0.f),
		m_fVelocityY(0.f),
		m_fAccelX(0.f),
		m_fAccelY(0.f),
		m_iDirection(0),
		m_iLayerID(0)
{
}

CMovingParam::~CMovingParam(void)
{
}

float CMovingParam::GetDistance(CMovingParam* pParam)
{
	assert(pParam);
	if(!pParam) return 0.f;
	return (float)sqrt(pParam->m_fPosX*m_fPosX + pParam->m_fPosY* m_fPosY);
}

float CMovingParam::GetDistance2(CMovingParam* pParam)
{
	assert(pParam);
	if(!pParam) return 0.f;
	return (float)(pParam->m_fPosX*m_fPosX + pParam->m_fPosY* m_fPosY);
}

