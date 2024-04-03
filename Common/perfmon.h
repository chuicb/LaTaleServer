// PerfMon.h: interface for the CPerfMon class.
//
//////////////////////////////////////////////////////////////////////
// By Mike Ryan (mike@codexia.com)
// Copyright (c) 2000, portions (c) Allen Denver
// 07.30.2000
//
// Some of the code based on Allen Denver's article "Using the Performance Data Helper Library"
//
// Free usage granted in all applications including commercial.
// Do NOT distribute without permission from me.  I can be reached
// at mike@codexia.com, http://www.codexia.com
// Please feel free to email me about this class.
//
// Compatibility:
//     Windows 98, Windows NT 4.0 SP 3 (Dlls required), Windows 2000
//
// Development Environ:
//     Visual C++ 6.0
//
// Libraries / DLLs:
//     pdh.lib (linked in)
//     pdh.dll (provided with Windows 2000, must copy in for NT 4.0)
//
// URL : http://www.codeguru.com/Cpp/W-P/system/performancestatistics/article.php/c2845/
//
//
//////////////////////////////////////////////////////////////////////

#ifndef _PERFMON_H
#define _PERFMON_H

#include <vector>
using namespace std;

#include <pdh.h>
#include <pdhmsg.h>

#define MAX_RAW_VALUES 20

//// DEFINES FOR COUNTER NAMES ////
#define CNTR_CPU				"\\Processor(_Total)\\% Processor Time" // % of cpu in use
#define CNTR_MEMINUSE_BYTES		"\\Memory\\Committed Bytes" // mem in use measured in bytes
#define CNTR_MEMAVAIL_BYTES		"\\Memory\\Available Bytes" // mem available measured in bytes
#define CNTR_MEMAVAIL_KB		"\\Memory\\Available KBytes" // mem avail in kilobytes
#define CNTR_MEMAVAIL_MB		"\\Memory\\Available MBytes" // mem avail in megabytes
#define CNTR_MEMINUSE_PERCENT	"\\Memory\\% Committed Bytes In Use" // % of mem in use
#define CNTR_MEMLIMIT_BYTES		"\\Memory\\Commit Limit" // commit limit on memory in bytes

// NOTE: Find other counters using the function PdhBrowseCounters() (lookup in MSDN).
// This function was not implemented in this class.

typedef struct _tag_PDHCounterStruct 
{
	int nIndex;									// The index of this counter, returned by AddCounter()
	LONG lValue;								// The current value of this counter
    HCOUNTER hCounter;   						// Handle to the counter - given to use by PDH Library
    int nNextIndex;     						// element to get the next raw value
    int nOldestIndex;							// element containing the oldes raw value
    int nRawCount;       						// number of elements containing raw values
    PDH_RAW_COUNTER a_RawValue[MAX_RAW_VALUES]; // Ring buffer to contain raw values
} PDHCOUNTERSTRUCT, *PPDHCOUNTERSTRUCT;

class CPerfMon
{
public:
	CPerfMon();
	~CPerfMon();

	//// SETUP ////
	BOOL Initialize(void);
	void Uninitialize(void);

	//// COUNTERS ////
	int AddCounter(const char *pszCounterName);
	BOOL RemoveCounter(int nIndex);

	//// DATA ////
	BOOL CollectQueryData(void);
	BOOL GetStatistics(long *nMin, long *nMax, long *nMean, int nIndex);
	long GetCounterValue(int nIndex);

protected:
	//// COUNTERS ////
	PPDHCOUNTERSTRUCT GetCounterStruct(int nIndex);

	//// VALUES ////
	BOOL UpdateValue(PPDHCOUNTERSTRUCT pCounter);
	BOOL UpdateRawValue(PPDHCOUNTERSTRUCT pCounter);

	//// VARIABLES ////
	HQUERY m_hQuery;							// the query to the PDH
	vector<PPDHCOUNTERSTRUCT> m_aCounters;		// the current counters
	int m_nNextIndex;
};

#endif



/*
 *	

 Using:

	CPerfMon pm;

	// OnInit()
	//{
		pm.Initialize();

		//Then we add the counters we want to track. To find new counter names, use the function PdhBrowseCounters(). 

		int nCpuIndex = pm.AddCounter(CNTR_CPU); // we used a predefined name for these counters...
		int nMemIndex = pm.AddCounter(CNTR_MEMINUSE_PERCENT);
	//}

	// OnTimer()
	//{
		// execute the query for our counters
		if (!pm.CollectQueryData())
		{
			AfxMessageBox("Could not collect data.");
			return;
		}

		// grab the current value for our counters
		long lCpu = pm.GetCounterValue(nCpuIndex);				// 현 CPU 사용량 (%)
		long lMem = pm.GetCounterValue(nMemIndex);				// 현 메모리 사용량 (%)

		// -999 is returned on error (hacky I know. Sorry.) ;)
		ASSERT(lCpu != -999L && lMem != -999L);

		//// Is_Need_Stat()
		////{
		//	// grab the statistical values
		//	long lCpuMin, lCpuMax, lCpuAvg;
		//	long lMemMin, lMemMax, lMemAvg;
		//	if (!pm.GetStatistics(&lCpuMin, &lCpuMax, &lCpuAvg, nCpuIndex)
		//	|| !pm.GetStatistics(&lMemMin, &lMemMax, &lMemAvg, nMemIndex))
		//	{
		//		AfxMessageBox("Could not get statistical data.");
		//		return;
		//	}
		////}
	//}

	//Now all the values that you want are contained in lCpu, lMem, lCpuMin, lCpuMax, lCpuAvg, lMemMin, lMemMax, and lMemAvg. 
	//The way the class was intended to work is with a window timer. Set a timer called every 1/2 second or second and call the above functions. 

	pm.Uninitialize();

 */