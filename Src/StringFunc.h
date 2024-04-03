// StringFunc.h

//void COPYSTRING(TCHAR* pszDest,int nMaxSize,TCHAR* pszSrc,int nLen){}

#define COPYSTRING(DEST,MAX_SIZE,SRC,LEN)	{int len = min(MAX_SIZE-1,LEN); strncpy((char*)DEST,(char*)SRC,len); *(DEST+len) = '\0';}

#define ZEROSET(STR,LEN)	memset(STR,0,LEN)