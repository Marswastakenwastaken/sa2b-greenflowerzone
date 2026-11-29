#ifndef H_MZ_LIB
#define H_MZ_LIB

//***************INCLUDE***************//

#include "modloader.h"
#include "rfapi.h"

#include "mz_chunk.h"
#include "mz_njdraw.h"
#include "mz_light.h"
#include "mz_font.h"
#include "mz_malloc.h"
#include "mz_shadow.h"

//***************EXTERN***************//

extern const RFAPI_CHUNK* rfCnk;
extern const RFAPI_NINJA* rfNj;
extern const RFAPI_NJDRAW* rfNjDraw;
extern const RFAPI_LIGHT* rfLight;
extern const RFAPI_FONT* rfFont;
extern const RFAPI_SHADER* rfShader;
extern const RFAPI_SHADOW* rfShadow;


//***************MISC***************//

#define CHECKAPI(api)				if(!api) return
#define CHECKAPIERROR(api, error)	if(!api) return error

typedef OBJ_LANDTABLE		SAT_LANDTABLE;

//***************SYSTEM***************//

/*
Init the Mars Ninja functions.
- pApi:			Render Fix API pointer
*/
Void mzRFInit(const RFAPI* pApi);

/*
Print to the game's console.
*/
#define mzPrintDebug(...)	PrintDebug("[" MOD_NAME "] " __VA_ARGS__);

//***************NINJA***************//

/*
Set the current texture list in use.
- pTexlist:		Texture list pointer
*/
Sint32 mzSetTexture(NJS_TEXLIST* pTexlist);

/*
Set the current texture out of the current texlist.
- n:				Texture index
*/
Sint32 mzSetTextureNum(Uint32 n);

/*
Set the current texture in the global index.
- globalIdx:		Texture global index
*/
Sint32 mzSetTextureNumG(Uint32 globalIdx);

/*
Get the currently active texture list.
*/
NJS_TEXLIST* mzGetCurrentTexlist();


//***************LOADING***************//

/*
Load an SA Tools Ninja Basic (SA1MDL) object file.
- fname:		Object filename without extension
*/
NJS_OBJECT* mzLoadBasicObject(const char* fname);

/*
Load an SA Tools Ninja Chunk (SA2MDL) object file.
- fname:		Object filename without extension
*/
NJS_CNK_OBJECT* mzLoadChunkObject(const char* fname);

/*
Load an SA Tools Gamecube Ninja (SA2BMDL) object file.
- fname:		Object filename without extension
*/
GJS_OBJECT* mzLoadGinjaObject(const char* fname);

/*
Load an SA Tools Ninja motion (SAANIM) file.
- fname:		Motion filename without extension
*/
NJS_MOTION* mzLoadMotionFile(const char* fname);


/*
Load an SA Tools landtable file for Sonic Adventure.
- fname:		Landtable filename without extension
*/
SAT_LANDTABLE* mzLoadSADXLandtableFile(const char* fname);

/*
Load an SA Tools landtable file for Sonic Adventure 2.
- fname:		Landtable filename without extension
*/
SAT_LANDTABLE* mzLoadSA2LandtableFile(const char* fname);

/*
Load an SA Tools landtable file for Sonic Adventure 2 Battle.
- fname:		Landtable filename without extension
*/
SAT_LANDTABLE* mzLoadSA2BLandtableFile(const char* fname);

#endif // !H_MZ_LIB