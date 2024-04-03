// LataleAtzChecker.cpp

#include "LataleAtzChecker.h"


//#define _USING_ATZCHECKER 1



#ifdef _USING_ATZCHECKER
	#include "Actoz/Atz_Checker.h"
	#include "Actoz/Atz_Encrypt.h"

	// Release Build 시 오류LNK2005 유발 가능 -->  build option에 바로 추가할 것.
	//#pragma comment(lib,"atzChecker.lib");
	//#pragma comment(lib,"IPHlpApi.lib");
#endif

bool Latale_AtzCheck()
{

#ifdef _USING_ATZCHECKER
	//Actoz Checker 를 실행
	if (Atz_Checker_V1() == true) 
	{
		_tprintf("Actoz Checker : SUCCESS\n\n");
	}
	else 
	{
		_tprintf("Actoz Checker : FAILED\n\n");
		return false;
	}
#endif
	return true;
}