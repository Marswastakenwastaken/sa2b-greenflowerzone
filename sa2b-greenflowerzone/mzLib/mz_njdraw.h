#ifndef H_MZ_NJDRAW
#define H_MZ_NJDRAW

//***************INCLUDE***************//

#include "mz_lib.h"
#include "mz_njdraw.h"

//***************POLYGON***************//

Void mzDrawPolygon(NJS_POLYGON_VTX* polygon, Int count, Bool trans);
Void mzDrawPolygon2D(NJS_POINT2COL* p, Sint32 n, Float pri, Uint32 attr);
Void mzDrawPolygon3D(NJS_POLYGON_VTX* polygon, Int count, Bool trans);


//***************TEXTURE***************//

Void mzDrawTexture(NJS_TEXTURE_VTX* polygon, Int count, Int tex, Bool trans);
Void mzDrawTextureEx(NJS_TEXTURE_VTX* polygon, Int count, Bool trans);
Void mzDrawTexture3D(NJS_TEXTURE_VTX* polygon, Int count, Bool trans);


//***************TEXTURE HIGHLIGHT***************//

Void mzDrawTextureH(NJS_TEXTUREH_VTX* polygon, Int count, Int tex, Bool trans);
Void mzDrawTextureHEx(NJS_TEXTUREH_VTX* polygon, Int count, Bool trans);
Void mzDrawTexture3DH(NJS_TEXTUREH_VTX* polygon, Int count, Bool trans);


//***************LINE***************//

Void mzDrawLineStrip2D(NJS_POINT2* vtx, Float ooz, Sint32 Count, Float r, Uint32 Color);
Void mzDrawLineList2D(NJS_POINT2* vtx, Float ooz, Sint32 Count, Float r, Uint32 Color);
Void mzDrawLineStrip3D(NJS_POINT3* vtx, Sint32 Count, Float r, Uint32 Color);
Void mzDrawLineList3D(NJS_POINT3* vtx, Sint32 Count, Float r, Uint32 Color);


//***************SPRITE***************//

Void mzDrawSprite2D(NJS_SPRITE* sp, Int n, Float pri, Uint32 attr);
Void mzDrawSprite3D(NJS_SPRITE* sp, Int n, Uint32 attr);


#endif // !H_MZ_NJDRAW