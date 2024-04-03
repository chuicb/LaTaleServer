#ifndef __ATZ_CHECK_H__
#define __ATZ_CHECK_H__

#include <windows.h>
#include <stdio.h>
#include <tchar.h>
#include "iphlpapi.h"
#include "Atz_Encrypt.h"

#define MAX_NIC_COUNT 4
#define MAX_IP_COUNT (MAX_NIC_COUNT * 10)
#define MAX_IP_LENGTH 15
#define KEYCODE_LENGTH 16
#define ATZ_REGPATH "SOFTWARE\\ACTOZ\\TSAuthen"

int Atz_Net_Init(void);
int Atz_GetMacAddress(char *aMac, char *aIP);
bool Atz_Checker_V1(void);
int Atz_Net_Init(void);
int Atz_GetFingerPrint(char *aFP);
int Atz_GetRegKey(char *aKey);
int Atz_GetMacAddress(char *aMac, char *aIP);
int Atz_GetIpString(char *aIP, DWORD vIP);
int Atz_GetTopGateIP(char *aGIP);
int Atz_GetTopLocalIP(char *aLIP);
int Atz_GetTopValueSorted(char List[][MAX_IP_LENGTH + 1], char *returnValue, int atype);

#endif
