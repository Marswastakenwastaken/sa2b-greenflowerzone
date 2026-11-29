#ifndef H_MZ_CHUNK
#define H_MZ_CHUNK

//***************INCLUDE***************//

#include "mz_lib.h"
#include "mz_chunk.h"

//***************ENUM***************//

typedef enum {
	CNK_NORMAL,
	CNK_EASY,
	CNK_SIMPLE,
	CNK_EASYMULTI,
	CNK_SIMPLEMULTI,
	CNK_DIRECT,
	CNK_CHEAP,

	CNKDRAW_NUM
} MZ_CNKDRAW;

#define CNK_FAILURE		1
#define CNK_SUCCESS		0


//***************TYPEDEF/STRUCT***************//

typedef Sint32(__cdecl* CnkDrawFunc)(NJS_CNK_MODEL* model);

// experimental
typedef struct
{
	NJS_TEX* uvaData;		/* UV Animation data	*/
	Uint32 nbFrame;			/* frame count			*/
} MZ_UVANI;


Void SetCnkFunctions(const RFAPI_CHUNK* pChunk);


//***************CHUNK DRAW***************//

/*
Draw a Chunk model.
- model:		Chunk model
- funcType:		Chunk draw emulation type
*/
Sint32 mzDrawModel(NJS_CNK_MODEL* model, Sint8 funcType);

/*
Draw a Chunk object.
- object:		Chunk object
- funcType:		Chunk draw emulation type
*/
Sint32 mzDrawObject(NJS_CNK_OBJECT* object, Sint8 funcType);

/*
Transform a Chunk object with motion data.
- object:		Chunk object
- motion:		Motion data
- frame:		Motion frame
- funcType:		Chunk draw emulation type
*/
Sint32 mzDrawMotion(NJS_CNK_OBJECT* object, NJS_MOTION* motion, Float frame, Sint8 funcType);

/*
Transform a Chunk object with interpolated motion data.
- object:		Chunk object
- motion_link:	Motion link data
- rate:			Motion rate
- funcType:		Chunk draw emulation type
*/
Sint32 mzDrawMotionLink(NJS_CNK_OBJECT* object, NJS_MOTION_LINK* motion_link, Float rate, Sint8 funcType);

/*
Transform a Chunk object with motion data and shape motion data.
- object:		Chunk object
- motion:		Motion data
- shape:		Shape motion data
- frame:		Motion frame
- sframe:		Shape motion frame
- funcType:		Chunk draw emulation type
*/
Sint32 mzDrawShapeMotion(NJS_CNK_OBJECT* object, NJS_MOTION* motion, NJS_MOTION* shape, Float frame, Float sframe, Sint8 funcType);

/*
Transform a Chunk object with interpolated motion data and shape motion data.
- object:		Chunk model
- motion_link:	Motion link data
- shape_link:	Shape motion link data
- rate:			Motion rate
- funcType:		Chunk draw emulation type
*/
Sint32 mzDrawShapeMotionLink(NJS_CNK_OBJECT* object, NJS_MOTION_LINK* motion_link, NJS_MOTION_LINK* shape_link, Float rate, Sint8 funcType);


//***************CHUNK CALLBACK***************//

/*
Set a callback function that is called when a model is drawn
- callback:		Callback function
*/
Void mzSetModelCallback(Void(*callback)(NJS_CNK_MODEL* model));

/*
Set a callback function that is called when an object is drawn
- callback:		Callback function
*/
Void mzSetObjectCallback(Void(*callback)(NJS_CNK_OBJECT* object));

/*
Set a callback function that is called when an object is drawn during animation
- callback:		Callback function
*/
Void mzSetMotionCallback(Void(*callback)(NJS_CNK_OBJECT* object));

/*
Set a callback function that is called when a texture ID is drawn
- callback:		Callback function
*/
Void mzSetTextureCallback(Sint16(*callback)(Sint16 n));

Void mzSetMaterialCallback(Uint32(*callback)(NJS_BGRA dst[RJ_NB_CMC], const NJS_BGRA src[RJ_NB_CMC], Uint32 flag));


//***************CHUNK MODIFY***************//

/*
Set a UV offset for textures while drawing a Chunk model
- u:			(U)V offset
- v:			U(V) offset
*/
Void mzSetUVScroll(Float u, Float v);

/*
Set a UV offset for environment maps while drawing a Chunk model
- u:			(U)V offset
- v:			U(V) offset
*/
Void mzSetEnvUVScroll(Float u, Float v);


//***************CHUNK CONTROL***************//

Void mzSetControl(Uint32 off, Uint32 on);

Uint32 mzGetControl();


#endif // !H_MZ_CHUNK
