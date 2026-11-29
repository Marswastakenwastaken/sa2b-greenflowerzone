#ifndef H_MZ_MALLOC
#define H_MZ_MALLOC

//***************INCLUDE***************//

#include "mz_lib.h"
#include "mz_malloc.h"

//***************FUNCTIONS***************//

Void* mzMalloc(Uint32 nbytes, const char* file, Uint32 line);
#define	mzMallocEx(nbytes)				mzMalloc(nbytes, __FILE__, __LINE__)

Void* mzCalloc(Uint32 nobj, Uint32 nbytes, const char* file, Uint32 line);
#define	mzCallocEx(nobj, nbytes)		mzCalloc(nobj, nbytes, __FILE__, __LINE__)

Void* mzRealloc(Void* mem, Uint32 nbytes, const char* file, Uint32 line);
#define	mzReallocEx(mem, nbytes)		mzRealloc(mem, nbytes, __FILE__, __LINE__)

Void mzFree(Void* mem, const char* file, Uint32 line);
#define	mzFreeEx(mem)					mzFree(mem, __FILE__, __LINE__)

#endif // !H_MZ_MALLOC
