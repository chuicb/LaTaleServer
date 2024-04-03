//-----------------------------------------------------------------------------
// 2006.06.21 박대현 Andrew Kirmse의 간단하고 빠른 비트 배열(GPG 1 -- 154page)
//					 기본타입은 long형
//-----------------------------------------------------------------------------

#ifndef _BITARRAY_H
#define _BITARRAY_H

#include <memory.h>
#include <assert.h>

class CBitArray
{
private:
    typedef unsigned long DWORD;
    enum
    {
        BITS_PER_BYTE   = 8,                                // BYTE당 비트크기
        CELL_SIZE       = sizeof(long) * BITS_PER_BYTE,		// long형의 비트크기
    };

    long*				m_pStore;		// 비트정보를 저장할 메모리 공간을 가리키는 포인터
    long				m_lSingle;		// 비트정보가 long으로 표시가능한 크기일때 사용할 변수
    DWORD				m_dwLength;		// 비트정보를 저장할 long형 변수의 수
    DWORD				m_dwBitsCnt;	// 비트정보의 수

    // 비트번호에 해당하는 long형 변수의 인덱스 반환
    static DWORD GetIndex(DWORD dwBitNum)
    {
        return dwBitNum / CELL_SIZE;
    }

    // long형 변수에서 비트번호에 해당하는 순서 반환
    static DWORD GetOffset(DWORD dwBitNum)
    {
        return dwBitNum % CELL_SIZE;
    }

    // 초기화
    void Init(DWORD dwSize)
    {
        m_dwBitsCnt = dwSize;

        if(0 == dwSize)
            m_dwLength = 0;
        else
            m_dwLength = 1 + GetIndex(dwSize - 1);

        if(1 >= m_dwLength)
            m_pStore = &m_lSingle;
        else
            m_pStore = new long[m_dwLength];
    }

    // long형 변수중 사용하지 않는부분을 0으로 세팅
    inline void Trim()
    {
        DWORD dwExtraBits = m_dwBitsCnt % CELL_SIZE;
        if(0 < m_dwLength && 0 != dwExtraBits)
            m_pStore[m_dwLength - 1] &= ~((~(long)0) << dwExtraBits);
    }

public:
    // 생성자 : 비트의 수를 입력받아서 초기화, 모든값을 false로 설정, 남는부분을 0으로 설정
    CBitArray(DWORD dwSize)
    {
        Init(dwSize);
        SetAllBitsFalse();
        Trim();
    }

    // 복사생성자
    CBitArray(const CBitArray & objBitArray)
    {
        m_pStore = NULL;
        *this = objBitArray;
    }

    // 소멸자 : long형 변수의 개수가 1을 초과하면 new로 할당한 것이므로 delete
    virtual ~CBitArray()
    {
        if(1 < m_dwLength) 
            delete [] m_pStore;
    }

    class CBitProxy;

    // 연산자 재정의...

    CBitArray &operator=(const CBitArray & objBitArray)
    {
        if(this != &objBitArray)
        {
            if(1 < m_dwLength)
                delete [] m_pStore;

            Init(objBitArray.m_dwBitsCnt);
            memcpy(m_pStore, objBitArray.m_pStore, m_dwLength * sizeof(long));
        }
        return *this;
    }

    CBitProxy operator[](DWORD dwPos)
    {
        assert(dwPos < m_dwBitsCnt);
        return CBitProxy(*this, dwPos);
    }

    const CBitProxy operator[](DWORD dwPos) const
    {
        assert(dwPos < m_dwBitsCnt);
        return CBitProxy(const_cast<CBitArray &>(*this), dwPos);
    }

    bool operator==(const CBitArray & objBitArray) const
    {
        if(m_dwBitsCnt != objBitArray.m_dwBitsCnt)
            return false;

        for(DWORD i=0; i<m_dwLength; i++)
            if(m_pStore[i] != objBitArray.m_pStore[i])
                return false;

        return true;
    }

    bool operator!=(const CBitArray & objBitArray) const
    {
        return !(*this == objBitArray);
    }

    CBitArray &operator&=(const CBitArray & objBitArray)
    {
        assert(m_dwBitsCnt == objBitArray.m_dwBitsCnt);
        for(DWORD i=0; i<m_dwLength; i++)
            m_pStore[i] &= objBitArray.m_pStore[i];

        return *this;
    }

    CBitArray operator|=(const CBitArray & objBitArray)
    {
        assert(m_dwBitsCnt == objBitArray.m_dwBitsCnt);
        for(DWORD i=0; i<m_dwLength; i++)
            m_pStore[i] |= objBitArray.m_pStore[i];

        return *this;
    }

    CBitArray operator^=(const CBitArray & objBitArray)
    {
        assert(m_dwBitsCnt == objBitArray.m_dwBitsCnt);
        for(DWORD i=0; i<m_dwLength; i++)
            m_pStore[i] ^= objBitArray.m_pStore[i];

        return *this;
    }

    CBitArray operator~() const
    {
        return CBitArray(*this).FlipAllBits();
    }

    friend CBitArray operator&(const CBitArray & objBitArray1, const CBitArray & objBitArray2)
    {
        return CBitArray(objBitArray1) &= objBitArray2;
    }

    friend CBitArray operator|(const CBitArray & objBitArray1, const CBitArray & objBitArray2)
    {
        return CBitArray(objBitArray1) |= objBitArray2;
    }

    friend CBitArray operator^(const CBitArray & objBitArray1, const CBitArray & objBitArray2)
    {
        return CBitArray(objBitArray1) ^= objBitArray2;
    }

    
    // 함수들...
    
    // 모든값을 false로 설정
    void SetAllBitsFalse()
    {
        memset(m_pStore, 0, m_dwLength * sizeof(long));
    }
    
    // 해당하는 비트를 true로 설정
    void SetTrue(DWORD dwPos)
    {
        assert(dwPos < m_dwBitsCnt);
        m_pStore[GetIndex(dwPos)] |= (long)1 << GetOffset(dwPos);
    }

    // 해당하는 비트를 false로 설정
    void SetFalse(DWORD dwPos)
    {
        assert(dwPos < m_dwBitsCnt);
        m_pStore[GetIndex(dwPos)] &= ~((long)1 << GetOffset(dwPos));
    }
    
    // 해당하는 비트를 뒤집음
    void FlipBit(DWORD dwPos)
    {
        assert(dwPos < m_dwBitsCnt);
        m_pStore[GetIndex(dwPos)] ^= (long)1 << GetOffset(dwPos);
    }

    // 해당하는 비트를 주어진값으로 설정
    void Set(DWORD dwPos, bool bValue)
    {
        bValue ? SetTrue(dwPos) : SetFalse(dwPos);
    }

    // 해당하는 비트가 true인지 검사
    bool IsBitTrue(DWORD dwPos) const
    {
        assert(dwPos < m_dwBitsCnt);
        return (m_pStore[GetIndex(dwPos)] & ((long)1 << GetOffset(dwPos))) != (long)0;
    }

    // 모든값이 false인지 검사
    bool IsAllBitsFalse() const
    {
        for(DWORD i=0; i<m_dwLength; i++)
            if((DWORD)0 != m_pStore[i])
                return false;

        return true;
    }

    // 모든값을 뒤집음
    CBitArray & FlipAllBits()
    {
        for(DWORD i=0; i<m_dwLength; i++)
            m_pStore[i] = ~m_pStore[i];
        
        Trim();
        return *this;
    }

	// 데이터의 포인터 반환
	long* GetBaseBuf()
	{
		return (long*)m_pStore;
	}

	// 데이터의 길이(바이트단위) 반환
	int GetLength()
	{
		return m_dwLength * sizeof(long);
	}

	// 데이터반환
	long GetData(int iIndex)
	{
		assert(0 <= iIndex && (int)m_dwLength > iIndex);
		return m_pStore[iIndex];
	}

	// 데이터설정
	void SetData(int iIndex, long lData)
	{
		assert(0 <= iIndex && (int)m_dwLength > iIndex);
		m_pStore[iIndex] = lData;
	}

    friend class CBitProxy;

    // []를 사용하기위해서 프락시 클래스를 추가

    class CBitProxy
    {
    private:
        CBitArray       & m_objBitArray;
        DWORD           m_dwPos;

    public:
        CBitProxy(CBitArray & objBitArray, DWORD dwPos) : m_objBitArray(objBitArray), m_dwPos(dwPos)
        {
        }

        CBitProxy &operator=(bool bValue)
        {
            m_objBitArray.Set(m_dwPos, bValue);
            return *this;
        }

        CBitProxy &operator=(const CBitProxy & objBitProxy)
        {
            m_objBitArray.Set(m_dwPos, objBitProxy.m_objBitArray.IsBitTrue(objBitProxy.m_dwPos));
            return *this;
        }

        operator bool() const
        {
            return m_objBitArray.IsBitTrue(m_dwPos);
        }

        bool Flip()
        {
            m_objBitArray.FlipBit(m_dwPos);
            return m_objBitArray.IsBitTrue(m_dwPos);
        }
    };
};

#endif