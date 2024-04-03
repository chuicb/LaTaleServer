// Object_List.h

template<class T>
class COBJECT_LIST
{
private:
	UINT16	m_uiTotalCount;		
	T	m_vObjectList[MAX_OBJECT_LIST];
public:
	COBJECT_LIST(void) : m_uiTotalCount(0){}
	virtual ~COBJECT_LIST(void){}

	void push_back(T value)
	{
		if(m_uiTotalCount >= MAX_OBJECT_LIST)
		{
#ifdef _DEBUG
			assert(false && "m_uiTotalCount >= MAX_OBJECT_LIST");
			raise(SIGABRT);
#endif
			return;
		}
		m_vObjectList[m_uiTotalCount] = value;
		++m_uiTotalCount;
	}
	UINT16 begin(){return 0;}
	UINT16 end(){return m_uiTotalCount;}
	bool empty(){return (m_uiTotalCount==0)?true:false;}
	void clear(){m_uiTotalCount = 0;}
	int size(){return m_uiTotalCount;}

	T GetAt(UINT16 uiIndex){return m_vObjectList[uiIndex];}

	T* GetBufferPtr(){return &m_vObjectList[0];}

	void copy(const T* SrcObjectList, int iCount)
	{
		m_uiTotalCount = iCount;
		memcpy(m_vObjectList, SrcObjectList, sizeof(T) * m_uiTotalCount);
	}
};


template<class T,UINT16 uiMaxSize>
class COBJECT_LIST2
{
private:
	UINT16	m_uiTotalCount;		
	T	m_vObjectList[uiMaxSize];
public:
	COBJECT_LIST2(void) : m_uiTotalCount(0){}
	virtual ~COBJECT_LIST2(void){}

	void push_back(T value)
	{
		if(m_uiTotalCount >= uiMaxSize)
		{
#ifdef _DEBUG
			assert(false && "m_uiTotalCount >= uiMaxSize");
			raise(SIGABRT);
#endif
			return;
		}
		m_vObjectList[m_uiTotalCount] = value;
		++m_uiTotalCount;
	}
	UINT16 begin(){return 0;}
	UINT16 end(){return m_uiTotalCount;}
	bool empty(){return (m_uiTotalCount==0)?true:false;}
	void clear(){m_uiTotalCount = 0;}
	int size(){return m_uiTotalCount;}

	T GetAt(UINT16 uiIndex){return m_vObjectList[uiIndex];}

	T* GetBufferPtr(){return &m_vObjectList[0];}
};

