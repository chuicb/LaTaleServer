#pragma once

//#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
//#undef _DEFINE_DEPRECATED_HASH_CLASSES
//#define _DEFINE_DEPRECATED_HASH_CLASSES 0	// .NET2003 전용 해시맵 사용때문에.. 
//#endif

#include <hash_set>
#include <boost/detail/lightweight_mutex.hpp>
#include <boost/shared_ptr.hpp>

using namespace boost;

class CPC;

typedef shared_ptr<CPC> SP_PC;

class CPCManager2
{
public:
	CPCManager2(void);
	virtual ~CPCManager2(void);

	bool Init();
	void Process(const float& fElapsedTime);

	//SP_PC New(UINT uiCharID);
	//void Delete(SP_PC spPC);

protected:
	
	UINT	m_uiTotalCount;

private:
	typedef detail::lightweight_mutex mutex_type;

	mutable mutex_type mtx_;

	hash_set<SP_PC> m_hsetPCs;

	static CPCManager2* m_pInstance;

	CPCManager2(const CPCManager2&);					// 복사본 생성 방지
	CPCManager2& operator=(const CPCManager2&);		// 대입에 의한 생성 방지

public:
	static CPCManager2* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CPCManager2;
		}
		return m_pInstance;
	}

};

#define GetPCManager2() (CPCManager2::GetInstance())
