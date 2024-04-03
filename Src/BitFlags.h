// BitFlags.h

#pragma once

//namespace latale
//{

#define FLAG(x) (1<<(x))
#define TEST_BIT(flag, bit) (((flag.m_value) & FLAG((bit))) !=0)
#define TEST_ALL(flag, set) (((flag.m_value) & (set)) == (set))
#define TEST_ANY(flag, set) (((flag.m_value) & (set)) !=0)
#define SET_BIT(flag, bit) ((flag.m_value) |= FLAG((bit)))
#define CLEAR_BIT(flag, bit) ((flag.m_value) &= ~FLAG((bit)))
#define SET_ALL(flag, set) ((flag.m_value) |= (set))
#define CLEAR_ALL(flag, set) ((flag.m_value) &= ~(set))

/*

EX)
	CBitFlags<uint16> flagUint16;
	CBitFlags<uint32> flagUint16;

*/

template <class T>
class CBitFlags
{
public:

	T m_value;

	CBitFlags();
	CBitFlags(T data);
	CBitFlags(const CBitFlags& Src);
	~CBitFlags();

	CBitFlags& operator=( const CBitFlags& Src);
	CBitFlags& operator=( T Src);
	operator T()const {return(m_value);};
	bool operator==(const CBitFlags& Src) const;
	bool operator!=(const CBitFlags& Src) const;

	void set(T settings);
	void clear();
	void setFlags(T settings);
	void clearFlags(T settings);
	void setBit(int bit);
	void clearBit(int bit);
	void setBit(int bit, bool setting);

	bool isEmpty() const;
	bool testBit(int bit) const;
	bool testFlags(T test) const;
	bool testAny(T test) const;

	int	totalBits() const;
	int	totalSet()const;
};

// common flag typedefs
typedef CBitFlags<uint8> u8Flags;	// 8 bits of flags
typedef CBitFlags<uint16> u16Flags; // 16 bits of flags
typedef CBitFlags<uint32> u32Flags; // 32 bits of flags


////////////////////////////////////////////////////////////////////////
template <class T>
inline CBitFlags<T>::CBitFlags() : m_value(0)
{
}

template <class T>
inline CBitFlags<T>::CBitFlags(T settings) : m_value(settings)
{
}

template <class T>
inline CBitFlags<T>::CBitFlags( const CBitFlags& Src) : m_value(Src.m_value)
{
}

template <class T>
inline CBitFlags<T>::~CBitFlags()
{
}

////////////////////////////////////////////////////////////////////////
template <class T>
inline CBitFlags<T>& CBitFlags<T>::operator=( const CBitFlags<T>& Src)
{
	m_value = Src.m_value;
	return(*this);
}

template <class T>
inline CBitFlags<T>& CBitFlags<T>::operator=( T Src)
{
	m_value = Src;
	return(*this);
}

template <class T>
bool CBitFlags<T>::operator==( const CBitFlags& Src)const
{
	return(m_value == Src.m_value);
}

template <class T>
bool CBitFlags<T>::operator!=( const CBitFlags& Src)const
{
	return(m_value != Src.m_value);
}

////////////////////////////////////////////////////////////////////////
template <class T>
inline void CBitFlags<T>::set(T settings)
{
	m_value = settings;
}

template <class T>
inline void CBitFlags<T>::clear()
{
	m_value = 0;
}

template <class T>
inline void CBitFlags<T>::setFlags(T settings)
{
	m_value |= settings;
}

template <class T>
inline void CBitFlags<T>::clearFlags(T settings)
{
	m_value &= ~settings;
}


template <class T>
inline void CBitFlags<T>::setBit(int bit)
{
	m_value |= (1<<bit);
}

template <class T>
inline void CBitFlags<T>::setBit(int bit, bool setting)
{
	if (setting)
	{
		m_value |= (1<<bit);
	}
	else
	{
		clearBit(bit);
	}
}

template <class T>
inline void CBitFlags<T>::clearBit(int bit)
{
	m_value &= (~(1<<bit));
}

////////////////////////////////////////////////////////////////////////
template <class T>
inline bool CBitFlags<T>::isEmpty()const
{
	return(m_value == static_cast<T>(0));
}

template <class T>
inline bool CBitFlags<T>::testBit(int bit)const
{
	return(m_value & (1<<bit));
}


template <class T>
inline bool CBitFlags<T>::testFlags(T test)const
{
	return((m_value & test) == test);
}

template <class T>
inline bool CBitFlags<T>::testAny(T test)const
{
	return(m_value & test);
}

template <class T>
inline int CBitFlags<T>::totalBits()const
{
	return(sizeof(T)<<3);
}

template <class T>
inline int CBitFlags<T>::totalSet()const
{
	int count=0;
	int total = totalBits();
	T TestValue = m_value;
	
	for (int i=total;i;--i)
	{
		count += (TestValue & 1);
		TestValue >>= 1;
	}
	return(count);
}

//} 
