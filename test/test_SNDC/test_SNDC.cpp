// test_SNDC.cpp : 콘솔 응용 프로그램에 대한 진입점을 정의합니다.
//

// Sample.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include <Windows.h>
#include "SDCltDynCode.h"
#include "SDSvrDynCode.h"

using namespace SGDP;

const char * GetRootPath(void)
{
	static char szPath[MAX_PATH];
	static bool bFirstTime = true;

	if(bFirstTime)
	{
		bFirstTime = false;
		GetModuleFileName(NULL, szPath, sizeof(szPath));
		char *p = strrchr(szPath, '\\');
		*p = '\0';
	}

	return szPath;
}

int _tmain(int argc, _TCHAR* argv[])
{
	ISDSvrDynCode * pSvrDynCode = SDCreateSvrDynCode();
	if(NULL == pSvrDynCode)
	{
		printf("Create SvrDynCode component failed\n");
		goto fail_ret;
	}

	ISDCltDynCode * pCltDynCode = SDCreateCltDynCode();
	if(NULL == pCltDynCode)
	{
		printf("Create CltDynCode component failed\n");
		goto fail_ret;
	}

	char szSvrDir[MAX_PATH];
	char szCltDir[MAX_PATH];

//#ifdef BIT64
//	sprintf(szSvrDir, "%s\\DynCodeBin\\Server64", GetRootPath());
//#else
//	sprintf(szSvrDir, "%s\\DynCodeBin\\Server0", GetRootPath());
//#endif
//
//	sprintf(szCltDir, "%s\\DynCodeBin\\Client0", GetRootPath());

	sprintf(szSvrDir, "..\\..\\bin\\SNDC\\DynCodeBin\\Server0");
	sprintf(szCltDir, "..\\..\\bin\\SNDC\\DynCodeBin\\Client0");

	int nBinCount = pSvrDynCode->LoadBinary(szSvrDir, szCltDir);
	printf("Load Binary: %d binary are loaded\n", nBinCount);

	if(0 == nBinCount)
		goto fail_ret;

	const unsigned char *pCode = NULL;
	int nCodeIdx = pSvrDynCode->GetRandIdx();
	int nCodeLen = pSvrDynCode->GetCltDynCode(nCodeIdx, &pCode);
	if(nCodeLen < 0)
		goto fail_ret;


	pCltDynCode->SetDynCode(pCode, nCodeLen);

	char Data[256];
	strcpy(Data, "Hello World!");
	int nDataLen = (int)strlen(Data) + 1;

	printf("Data Before Encode: %s\n", Data);

#if 0
	if(false == pSvrDynCode->Encode((unsigned char*)Data, nDataLen,nCodeIdx))
	{
		printf("Encode fail\n");
		goto fail_ret;
	}
	printf("Encode Succeed\n");

	if(false == pCltDynCode->Decode((unsigned char*)Data, nDataLen))
	{
		printf("Decode fail\n");
		goto fail_ret;
	}
#else
	if(false == pCltDynCode->Encode((unsigned char*)Data, nDataLen))
	{
		printf("Encode fail\n");
		goto fail_ret;
	}
	printf("Encode Succeed\n");

	if(false == pSvrDynCode->Decode((unsigned char*)Data, nDataLen, nCodeIdx))
	{
		printf("Decode fail\n");
		goto fail_ret;
	}

#endif

	printf("Decode Succeed\n");
	printf("Data after decode: %s\n", Data);

	pSvrDynCode->Release();
	pCltDynCode->Release();

	return 0;

fail_ret:

	if(pSvrDynCode != NULL)
		pSvrDynCode->Release();

	if(pCltDynCode != NULL)
		pCltDynCode->Release();

	return 1;
}
