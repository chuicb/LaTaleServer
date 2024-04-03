// MemoryAlloc.h

#define HEAPALLOC(SIZE)		HeapAlloc(GetProcessHeap(),HEAP_ZERO_MEMORY,(SIZE))
#define HEAPFREE(PTR)		if(PTR){HeapFree(GetProcessHeap(),0,(PTR));PTR=NULL;}