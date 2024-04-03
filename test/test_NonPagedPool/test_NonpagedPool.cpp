// test_NonpagedPool.cpp : 콘솔 응용 프로그램에 대한 진입점을 정의합니다.
//

#include "stdafx.h"
#include <windows.h>

#include "psapi.h"

#pragma comment(lib,"psapi.lib");

/*

Memory Performance Information : http://msdn2.microsoft.com/en-gb/library/aa965225.aspx
Memory Limits for Windows Releases : http://msdn2.microsoft.com/en-gb/library/aa366778.aspx

	Paged pool Limited only by kernel mode virtual address space, starting with Windows Vista. 

		Windows Server 2003:  650 MB
		Windows XP:  490 MB
		Windows 2000:  470 MB 

	Non-paged pool Limited only by kernel mode virtual address space and physical memory, starting with Windows Vista. 

		Windows Server 2003 and Windows XP/2000:  256 MB (or 128 MB with /3GB)



*/


int _tmain(int argc, _TCHAR* argv[])
{
	PERFORMANCE_INFORMATION info;
	bool bOK = GetPerformanceInfo(&info,sizeof(info));
	printf("PERFORMANCE_INFORMATION::cb = [%u]\n",info.cb);
	printf("\tCommitTotal = [%u]\n",info.CommitTotal);
	printf("\tCommitLimit = [%u]\n",info.CommitLimit);
	printf("\tCommitPeak = [%u]\n",info.CommitPeak);
	printf("\tPhysicalTotal = [%u]\n",info.PhysicalTotal);
	printf("\tPhysicalAvailable = [%u]\n",info.PhysicalAvailable);
	printf("\tSystemCache = [%u]\n",info.SystemCache);
	printf("\tKernelTotal = [%u]\n",info.KernelTotal);
	printf("\tKernelPaged = [%u]\n",info.KernelPaged);
	printf("\tKernelNonpaged = [%u]\n",info.KernelNonpaged);
	printf("\tPageSize = [%u]\n",info.PageSize);
	printf("\tHandleCount = [%u]\n",info.HandleCount);
	printf("\tProcessCount = [%u]\n",info.ProcessCount);
	printf("\tThreadCount = [%u]\n",info.ThreadCount);

	PROCESS_MEMORY_COUNTERS  memCounter;
	HANDLE hProcess = GetCurrentProcess();
	bOK = GetProcessMemoryInfo((HANDLE)hProcess,&memCounter,sizeof(memCounter));
	printf("PROCESS_MEMORY_COUNTERS::cb = [%u]\n",memCounter.cb);
	printf("\tPageFaultCount = [%u]\n",memCounter.PageFaultCount);
	printf("\tPeakWorkingSetSize = [%u]\n",memCounter.PeakWorkingSetSize);
	printf("\tWorkingSetSize = [%u]\n",memCounter.WorkingSetSize);
	printf("\tQuotaPeakPagedPoolUsage = [%u]\n",memCounter.QuotaPeakPagedPoolUsage);
	printf("\tQuotaPagedPoolUsage = [%u]\n",memCounter.QuotaPagedPoolUsage);
	printf("\tQuotaPeakNonPagedPoolUsage = [%u]\n",memCounter.QuotaPeakNonPagedPoolUsage);
	printf("\tQuotaNonPagedPoolUsage = [%u]\n",memCounter.QuotaNonPagedPoolUsage);
	printf("\tPagefileUsage = [%u]\n",memCounter.PagefileUsage);
	printf("\tPeakPagefileUsage = [%u]\n",memCounter.PeakPagefileUsage);


	MEMORYSTATUSEX statex;
	statex.dwLength = sizeof (statex);

	GlobalMemoryStatusEx (&statex);

#define WIDTH 7
#define DIV 1024
char *divisor = "K";

	printf ("%ld percent of memory is in use.\n",		statex.dwMemoryLoad);
	printf ("There are %*I64d total %sbytes of physical memory.\n",		WIDTH, statex.ullTotalPhys/DIV, divisor);
	printf ("There are %*I64d free %sbytes of physical memory.\n",		WIDTH, statex.ullAvailPhys/DIV, divisor);
	printf ("There are %*I64d total %sbytes of paging file.\n",		WIDTH, statex.ullTotalPageFile/DIV, divisor);
	printf ("There are %*I64d free %sbytes of paging file.\n",		WIDTH, statex.ullAvailPageFile/DIV, divisor);
	printf ("There are %*I64x total %sbytes of virtual memory.\n",		WIDTH, statex.ullTotalVirtual/DIV, divisor);
	printf ("There are %*I64x free %sbytes of virtual memory.\n",		WIDTH, statex.ullAvailVirtual/DIV, divisor);

	// Show the amount of extended memory available.

	printf ("There are %*I64x free %sbytes of extended memory.\n",		WIDTH, statex.ullAvailExtendedVirtual/DIV, divisor);


	getchar();
	return 0;
}

