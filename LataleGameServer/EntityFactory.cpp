// EntityFactory.cpp

#include "StdAfx.h"
#include "EntityFactory.h"

#include "Creator.h"
#include "LootingBagCreator.h"
#include "ChatRoomObjectCreator.h"

#include "../LataleGameLogic/SystemManager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

CEntityFactory* CEntityFactory::m_pInstance = NULL;


CEntityFactory::CEntityFactory(void)
{
}

CEntityFactory::~CEntityFactory(void)
{
// #ifdef __ADD_CHATROOM
	CBaseEntity* pObject = NULL;
	for (int i = 0; i < MAX_DIRTYLIST_COUNT; i++)
	{
		if(!m_queueDirtyList[i].empty())
		{
			pObject = m_queueDirtyList[i].front();
			while(!m_queueDirtyList[i].empty())
			{
				SAFE_DELETE(pObject);
				/*switch(pObject->GetClassID())
				{
				case CLASS_ID_LOOTING_BAG:
					CLootingBag* pData = dynamic_cast<CLootingBag*>(pObject);
					SAFE_DELETE(pData);
					break;
				case CLASS_ID_CHATROOM_OBJECT:
					CChatRoom_Object* pData = dynamic_cast<CChatRoom_Object*>(pObject);
					SAFE_DELETE(pData);
					break;
				default:
					break;
				}*/
				m_queueDirtyList[i].pop();
				pObject = m_queueDirtyList[i].front();
			}
		}
	}
// #endif

	mapCreator::iterator pos = m_mapCreator.begin();
	while(pos != m_mapCreator.end())
	{
		delete (*pos).second;
		++pos;
	}
	m_mapCreator.clear();
}

bool CEntityFactory::Init()
{
	Register(ENTITY_NULL,new CCreator);
	Register(ENTITY_LOOTING_BAG,new CLootingBagCreator);
	Register(ENTITY_CHATROOM_OBJECT,new CChatRoomObjectCreator);
	Register(ENTITY_MSGBOARD_OBJECT,new CMsgBoardObjectCreator);
	Register(ENTITY_PETSHOP_OBJECT,new CPetShopObjectCreator);

	return true;
}

CBaseEntity* CEntityFactory::CreateEntity(ENTITY_TYPE type)
{
	CBaseEntity* pEntity = NULL;
// #ifdef __ADD_CHATROOM
	switch(type)
	{
	case ENTITY_LOOTING_BAG:
		{
			if(m_queueDirtyList[DIRTYLIST_FOR_LOOTINGBAG].size() > 0)
			{
				pEntity = m_queueDirtyList[DIRTYLIST_FOR_LOOTINGBAG].front();
				m_queueDirtyList[DIRTYLIST_FOR_LOOTINGBAG].pop();

				if(pEntity)
				{
					pEntity->ResetRef(1);
				}
				else return NULL;
			}
		}
		break;
	case ENTITY_CHATROOM_OBJECT:
		{
			if(m_queueDirtyList[DIRTYLIST_FOR_CHATROOMOBJECT].size() > 0)
			{
				pEntity = m_queueDirtyList[DIRTYLIST_FOR_CHATROOMOBJECT].front();
				m_queueDirtyList[DIRTYLIST_FOR_CHATROOMOBJECT].pop();

				if(pEntity)
				{
					pEntity->ResetRef(1);
				}
				else return NULL;
			}
		}
		break;
	case ENTITY_MSGBOARD_OBJECT:
		{
			if(m_queueDirtyList[DIRTYLIST_FOR_MSGBOARDOBJECT].size() > 0)
			{
				pEntity = m_queueDirtyList[DIRTYLIST_FOR_MSGBOARDOBJECT].front();
				m_queueDirtyList[DIRTYLIST_FOR_MSGBOARDOBJECT].pop();

				if(pEntity)
				{
					pEntity->ResetRef(1);
				}
				else return NULL;
			}
		}
		break;
	case ENTITY_PETSHOP_OBJECT:
		{
			if (m_queueDirtyList[DIRTYLIST_FOR_PETSHOP].size() > 0)
			{
				pEntity = m_queueDirtyList[DIRTYLIST_FOR_PETSHOP].front();
				m_queueDirtyList[DIRTYLIST_FOR_PETSHOP].pop();

				if(pEntity)
				{
					pEntity->ResetRef(1);
				}
				else return NULL;
			}
		}
		break;
	default:
		break;
	}

	if(!pEntity)
// #endif
	{
		mapCreator::iterator pos = m_mapCreator.find(type);
		if(pos!=m_mapCreator.end())
		{
			CCreator* pCreator = (*pos).second;
			if(pCreator)
			{
				pEntity = pCreator->Create();
				if(pEntity)
				{
					pEntity->AddRef();
				}
			}
		}
	}

	return pEntity;
}

bool CEntityFactory::Register(ENTITY_TYPE type,CCreator* pCreator)
{
	mapCreator::iterator pos = m_mapCreator.find(type);
	if(pos != m_mapCreator.end())
	{
		delete pCreator;
		return false;
	}
	m_mapCreator.insert(mapCreator::value_type(type,pCreator));
	return true;
}

void CEntityFactory::RestoreEntity(ENTITY_TYPE type, CBaseEntity* pObject)
{
	switch(type)
	{
	case ENTITY_LOOTING_BAG:
		{
			m_queueDirtyList[DIRTYLIST_FOR_LOOTINGBAG].push(pObject);
		}
		break;
	case ENTITY_CHATROOM_OBJECT:
		{
			m_queueDirtyList[DIRTYLIST_FOR_CHATROOMOBJECT].push(pObject);
		}
		break;
	case ENTITY_MSGBOARD_OBJECT:
		{
			m_queueDirtyList[DIRTYLIST_FOR_MSGBOARDOBJECT].push(pObject);
		}
		break;
	case ENTITY_PETSHOP_OBJECT:
		{
			m_queueDirtyList[DIRTYLIST_FOR_PETSHOP].push(pObject);
		}
		break;
	default:
	    break;
	}
}