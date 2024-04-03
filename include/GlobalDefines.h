// GlobalDefines.h

#pragma once

#ifndef SAFE_DELETE
	#define SAFE_CLOSEHANDLE(x)		if(x){::CloseHandle(x); (x)=NULL;}
	#define SAFE_DELETE(x)			if(x){delete (x);		(x)=NULL;}
	#define SAFE_DELETE_ARRAY(x)	if(x){delete[] (x);		(x)=NULL;}
	#define SAFE_RELEASE(x)			if(x){x->Release();		(x)=NULL;}
#endif

// Server Core (SC) definitions

#define SC_IS_EVEN(NUM) (((NUM) & 1) == 0)
#define SC_IS_ODD(NUM) (((NUM) & 1) == 1)
#define SC_BIT_ENABLED(WORD, BIT) (((WORD) & (BIT)) != 0)
#define SC_BIT_DISABLED(WORD, BIT) (((WORD) & (BIT)) == 0)
#define SC_BIT_CMP_MASK(WORD, BIT, MASK) (((WORD) & (BIT)) == MASK)
#define SC_SET_BITS(WORD, BITS) (WORD |= (BITS))
#define SC_CLR_BITS(WORD, BITS) (WORD &= ~(BITS))


#define CHECK_ERROR_RETURN	CHECK_RETURN2

// X = FUN();
// if(val == X) return ret;
#define CHECK_RETURN(X,FUN,val)			if(val == (X = (FUN))) return
#define CHECK_RETURN2(X,FUN,val,ret)	if(val == (X = (FUN))) return ret

#define CHECK_ERROR(FUN,val)			if(val == (FUN)) return
#define CHECK_ERROR2(FUN,val,ret)		if(val == (FUN)) return ret

#define CHECK_READABLE_PTR(X)			if(IsBadReadPtr(X)) return
#define CHECK_WRITEABLE_PTR(X)			if(IsBadWritePtr(X)) return

