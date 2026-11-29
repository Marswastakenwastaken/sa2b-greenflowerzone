#include "mz_malloc.h"
#include "malloc.h"


Void* mzMalloc(Uint32 nbytes, const char* file, Uint32 line)
{
	return (Void*)malloc(nbytes);
}

Void* mzCalloc(Uint32 nobj, Uint32 nbytes, const char* file, Uint32 line)
{
	return (Void*)calloc(nobj, nbytes);
}

Void* mzRealloc(Void* mem, Uint32 nbytes, const char* file, Uint32 line)
{
	return (Void*)realloc(mem, nbytes);
}

Void mzFree(Void* mem, const char* file, Uint32 line)
{
	free(mem);
}