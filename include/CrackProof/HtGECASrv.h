//
// HtGECASrv.h
//

#ifndef _HTGECASRV_H_
#define _HTGECASRV_H_

#pragma pack(push)
#pragma pack(1)
typedef struct {
	WORD iLen;		// データの実際の長さ
	WORD iMax;		// データの最大の長さ
	BYTE abData[1];	// データ実体（可変長配列）
} HtGECAData, *PHtGECAData;
#pragma pack(pop)

#ifdef __cplusplus
extern "C"{
#endif

BOOL HtGECASetDirectory( PSTR szDir );
BOOL HtGECAQuery( PHtGECAData pDataQ );
int  HtGECAAnswer( PHtGECAData pDataA );

#ifdef __cplusplus
}
#endif

#endif // _HTGECASRV_H_
