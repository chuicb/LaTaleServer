#pragma once

struct SynchRegionSet_
{
	UINT elements[9];

	SynchRegionSet_()
	{
		memset(&elements,0,sizeof(elements));
	}

	struct SynchRegionSet_ operator-(const struct SynchRegionSet_& right)
	{
		int k=0;
		struct SynchRegionSet_ temp;
		memset(&temp.elements,0,sizeof(temp.elements));
		for(register int i= 0;i<9;++i)
		{
			register int j=0;
			for(j;j<9;++j)
			{
				if(this->elements[i] == right.elements[j]) break;
			}
			if(j>=9)	// not found!
				temp.elements[k++] = this->elements[i];
		}
		return temp;
	}
#ifdef _DEBUG
	void Dump()
	{
		TCHAR buf[128];

		_stprintf(buf,TEXT("SynchRegionSet : \n"));
		OutputDebugString(buf);

		for(int i=0;i<9;++i)
		{
			_stprintf(buf,TEXT("%d "), elements[i]);
			OutputDebugString(buf);
			if(i%3 == 2)
				OutputDebugString(TEXT("\n"));
		}
		OutputDebugString(TEXT("\n"));
	}
#endif

};

typedef struct SynchRegionSet_  SynchRegionSet;

//class CSynchRegionSet
//{
//public:
//	CSynchRegionSet(void);
//	virtual ~CSynchRegionSet(void);
//
//	void Init(UINT regionID);
//
//	CSynchRegionSet operator-(const CSynchRegionSet& right);
//
//private:
//	UINT m_uiElements[9];
//};
