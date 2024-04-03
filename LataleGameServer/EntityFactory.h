// EntityFactory.h

#pragma  

enum ENTITY_TYPE{ENTITY_NULL,ENTITY_LOOTING_BAG,ENTITY_BULLET,ENTITY_CHATROOM_OBJECT,ENTITY_MSGBOARD_OBJECT, ENTITY_PETSHOP_OBJECT, MAX_ENTITY_TYPE};

//#ifdef __ADD_CHATROOM
enum { DIRTYLIST_FOR_LOOTINGBAG = 0, DIRTYLIST_FOR_CHATROOMOBJECT, DIRTYLIST_FOR_MSGBOARDOBJECT, DIRTYLIST_FOR_PETSHOP, MAX_DIRTYLIST_COUNT, };
//#endif

class CCreator;

class CEntityFactory
{
public:
	CEntityFactory();
	virtual ~CEntityFactory();

	bool Init();

	CBaseEntity* CreateEntity(ENTITY_TYPE type);
	bool Register(ENTITY_TYPE type,CCreator* pCreator);

	void RestoreEntity(ENTITY_TYPE type, CBaseEntity* pObject);
private:

	typedef map<ENTITY_TYPE,CCreator*> mapCreator;
	mapCreator m_mapCreator;

	typedef queue<CBaseEntity*>	queueItem;
	queueItem m_queueDirtyList[MAX_DIRTYLIST_COUNT];					// 루팅백, 대화방오브젝트 각각 관리..

	static CEntityFactory* m_pInstance;

	CEntityFactory(const CEntityFactory&);					// 복사본 생성 방지
	CEntityFactory& operator=(const CEntityFactory&);		// 대입에 의한 생성 방지

public:
	static CEntityFactory* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CEntityFactory;
		}
		return m_pInstance;
	}
};

#define GetEntityFactory() (CEntityFactory::GetInstance())
